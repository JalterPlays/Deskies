"""Offline GitHub release tests. Never send a network request."""

import hashlib
import json
import os
import tempfile
import unittest
from pathlib import Path
from unittest.mock import Mock, patch

from scripts.release import CHECKSUM, EXE, assets, publish, push_title, stamp, version


class ReleaseTests(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        self.folder = Path(temp.name)
        self.header = self.folder / "version.h"
        self.header.write_text("#define DESKIES_MAJOR 0\n#define DESKIES_MINOR 12\n"
                               "#define DESKIES_PATCH 0\n")
        binary = b"MZ test data"
        (self.folder / EXE).write_bytes(binary)
        (self.folder / CHECKSUM).write_text(hashlib.sha256(binary).hexdigest() +
                                            "  Deskies.exe\n")
        self.files = assets(self.folder)
        self.tag = "v0.12.1"
        self.sha = "a" * 40

    def test_stamp_and_boundaries(self):
        self.assertEqual(stamp(1, self.header), self.tag)
        self.assertIn("#define DESKIES_PATCH 1\n", self.header.read_text())
        self.assertEqual(version("v0.12.65535"), (0, 12, 65535))
        for tag in ("0.12.1", "v00.12.0", "v1.2.3-beta", "v0.12.１", "v1.2.65536"):
            with self.assertRaises(ValueError):
                version(tag)
        for number in (0, -1, 65535):
            with self.assertRaises(ValueError):
                stamp(number, self.header)

    def test_reject_shadowed_or_damaged_build(self):
        (self.folder / "dist").mkdir()
        (self.folder / "dist" / CHECKSUM).touch()
        with self.assertRaises(ValueError):
            stamp(1, self.header)
        (self.folder / EXE).write_bytes(b"MZ altered")
        with self.assertRaises(ValueError):
            assets(self.folder)

    def simulate(self, latest="v0.12.0", broken=False, draft=None):
        def upload(name):
            content = self.files[name]
            digest = hashlib.sha256(content).hexdigest()
            return dict(state="uploaded", size=len(content), name=name,
                        digest="sha256:" + digest)

        exe, checksum = upload(EXE), upload(CHECKSUM)
        if broken:
            checksum["digest"] = "wrong"
        result = dict(tag_name=self.tag, html_url="https://github.com/JalterPlays/Deskies",
                      draft=False, prerelease=False)
        calls = [None, None, [draft] if draft else [], {"tag_name": latest}]
        calls.append(None if draft else dict(draft=True, id=81, assets=[]))
        return Mock(side_effect=calls + [exe, checksum, result])

    def test_verify_both_files_before_publication(self):
        for latest, expected in [("v0.12.0", "true"), ("v0.12.10", "false")]:
            api = self.simulate(latest)
            publish(self.tag, self.sha, self.files, api)
            create, binary, checksum, final = [c.args for c in api.call_args_list[-4:]]
            self.assertEqual(create[:2], ("releases", "POST"))
            self.assertTrue(create[2]["draft"])
            self.assertEqual(create[2]["target_commitish"], self.sha)
            self.assertEqual(binary, ("releases/81/assets?name=" + EXE, "POST", self.files[EXE]))
            self.assertEqual(checksum, ("releases/81/assets?name=" + CHECKSUM,
                                        "POST", self.files[CHECKSUM]))
            self.assertEqual(final[:2], ("releases/81", "PATCH"))
            self.assertFalse(final[2]["draft"])
            self.assertEqual(final[2]["make_latest"], expected)
            self.assertIn(f"/blob/{self.tag}/README.md#play-together)", final[2]["body"])
            for guide in ("field-guide", "pet-kits", "home-guide"):
                self.assertIn(f"/blob/{self.tag}/docs/{guide}.md)", final[2]["body"])

    def test_push_title_is_plain_text_from_this_commit_only(self):
        path = self.folder / "push.json"
        message = "Pick a friend @user [link](url)!\nSecond line"
        path.write_text(json.dumps(dict(head_commit=dict(id=self.sha, message=message))))
        with patch.dict(os.environ, GITHUB_EVENT_PATH=str(path)):
            self.assertEqual(push_title("another"), "")
            subject = push_title(self.sha)
            self.assertEqual(subject, "Pick a friend user link (url)!")
            api = self.simulate()
            publish(self.tag, self.sha, self.files, api, subject)
            self.assertTrue(api.call_args.args[2]["body"].startswith(f"**{subject}**\n\n"))

    def test_failed_upload_stays_draft(self):
        api = self.simulate(broken=True)
        with self.assertRaises(ValueError):
            publish(self.tag, self.sha, self.files, api)
        self.assertEqual(api.call_args.args[1], "POST")

    def test_retry_own_partial_draft(self):
        draft = dict(draft=True, prerelease=False, id=81, name="Deskies 0.12.1 for Windows x64",
                     tag_name=self.tag, target_commitish=self.sha, assets=[dict(id=7, name=EXE)])
        api = self.simulate(draft=draft)
        publish(self.tag, self.sha, self.files, api)
        self.assertEqual(api.call_args_list[4].args, ("releases/assets/7", "DELETE"))
        draft["target_commitish"] = "different"
        api = self.simulate(draft=draft)
        with self.assertRaises(ValueError):
            publish(self.tag, self.sha, self.files, api)
        self.assertEqual(api.call_count, 4)

    def test_never_overwrite_tags_or_rerun_a_public_release(self):
        ref = dict(object=dict(sha=self.sha))
        api = Mock(side_effect=[ref, dict(draft=False, prerelease=False)])
        publish(self.tag, self.sha, self.files, api)
        self.assertEqual(api.call_count, 2)
        api = Mock(return_value=ref)
        with self.assertRaises(ValueError):
            publish(self.tag, "other", self.files, api)
        self.assertEqual(api.call_count, 1)
