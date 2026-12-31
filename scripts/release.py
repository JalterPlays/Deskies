"""Stamp a clean build or publish its two verified Deskies assets on GitHub."""

import hashlib
import json
import os
import re
import sys
from pathlib import Path
from urllib.error import HTTPError
from urllib.request import Request, urlopen

REPO = "JalterPlays/Deskies"
EXE = "Deskies.exe"
CHECKSUM = EXE + ".sha256"
HEADER = Path("version.h")
FIELDS = ("MAJOR", "MINOR", "PATCH")


def version(tag):
    # Same grammar and WORD limits as releaseFromTag in updates.h.
    component = r"(?:0|[1-9][0-9]{0,4})"
    if re.fullmatch(rf"v{component}\.{component}\.{component}", tag):
        parts = tuple(map(int, tag[1:].split(".")))
        if max(parts) <= 65535:
            return parts
    raise ValueError(f"Invalid Deskies version {tag!r}")


def stamp(number, header=HEADER):
    # A GitHub workflow rerun keeps its original run number. Only a new push
    # increments it. Change the runner's checkout, never push back to main.
    if number < 1:
        raise ValueError("Expected a positive build number")
    text = header.read_text()
    parts = []
    for field in FIELDS:
        (value,) = re.findall(rf"^#define DESKIES_{field} ([0-9]+)$", text, re.M)
        parts.append(value)
    major, minor, base = version("v" + ".".join(parts))
    tag = f"v{major}.{minor}.{base + number}"
    version(tag)
    if (header.parent / "dist" / CHECKSUM).exists():
        raise ValueError("A tagged checksum would hide the release attachments")
    header.write_text(re.sub(r"^#define DESKIES_PATCH [0-9]+$",
                             f"#define DESKIES_PATCH {base + number}", text, flags=re.M))
    return tag


def assets(folder):
    exe = (folder / EXE).read_bytes()
    if not exe.startswith(b"MZ") or len(exe) > 16 * 1024 * 1024:
        raise ValueError("Invalid executable or larger than the updater limit")
    checksum = (folder / CHECKSUM).read_bytes()
    if checksum != f"{hashlib.sha256(exe).hexdigest()}  {EXE}\n".encode():
        raise ValueError("Invalid or mismatched checksum file")
    return {EXE: exe, CHECKSUM: checksum}


def github(path, method="GET", data=None, *, missing_ok=False):
    upload = isinstance(data, bytes)
    host = "uploads.github.com" if upload else "api.github.com"
    headers = {
        "Authorization": f"Bearer {os.environ['GH_TOKEN']}",
        "Accept": "application/vnd.github+json",
        "Content-Type": "application/octet-stream" if upload else "application/json",
        "X-GitHub-Api-Version": "2022-11-28",
    }
    if data is not None and not upload:
        data = json.dumps(data).encode()
    request = Request(f"https://{host}/repos/{REPO}/{path}", data, headers, method=method)
    try:
        with urlopen(request, timeout=60) as response:
            return None if response.status == 204 else json.load(response)
    except HTTPError as error:
        if missing_ok and error.code == 404:
            return None
        raise


def push_title(sha):
    # Only use a single, plain-text subject from this push. Never expand
    # commit contents in the workflow shell, Markdown links, HTML or mentions.
    path = os.environ.get("GITHUB_EVENT_PATH")
    if not path:
        return ""
    event = json.loads(Path(path).read_text(encoding="utf-8"))
    commit = event.get("head_commit") or {}
    if commit.get("id") != sha:
        return ""
    subject = commit.get("message", "").partition("\n")[0][:160]
    return " ".join(re.sub(r"[^\w',!?. +()–—-]", " ", subject).split())


def notes(tag, sha, latest, checksum, subject=""):
    url = f"https://github.com/{REPO}"
    download = f"{url}/releases/download/{tag}"
    changes = f"[Source]({url}/commit/{sha})"
    if version(tag) > version(latest):
        changes += f" · [Changes since {latest}]({url}/compare/{latest}...{sha})"
    title = f"**{subject}**\n\n" if subject else ""
    return (
        f"{title}[**Download Deskies for Windows x64**]({download}/{EXE}) · "
        f"[SHA-256 checksum]({download}/{CHECKSUM})\n\n"
        f"[Play together and adjust the pet limit]({url}/blob/{tag}/README.md#play-together) · "
        f"[Meet the pets]({url}/blob/{tag}/docs/field-guide.md) · "
        f"[See the toys, beds and lures]({url}/blob/{tag}/docs/pet-kits.md) · "
        f"[Build and decorate a Home]({url}/blob/{tag}/docs/home-guide.md)\n\n"
        "**If Updates shows repeated Later or Back buttons**, press **Esc**, choose **Save & quit**, "
        "then replace your old `Deskies.exe` with the download above and reopen it. "
        "Your pets and Home are saved separately.\n\n"
        "To update in Deskies, open **Updates**, choose **Download update**, "
        "then **Save & restart** when you're ready.\n\n"
        "For a new install, save the standalone executable in a folder you can write to. "
        "This build is unsigned, so Windows may show an unknown-publisher warning.\n\n"
        f"{changes}\n\n```text\n{checksum.decode()}```\n"
    )


def publish(tag, sha, files, api=github, subject=""):
    current = version(tag)
    ref = api(f"git/ref/tags/{tag}", missing_ok=True)
    if ref and ref["object"]["sha"] != sha:
        raise ValueError(f"{tag} already points to another commit")
    release = api(f"releases/tags/{tag}", missing_ok=True)
    if release and not release["draft"]:
        if not ref or release["prerelease"]:
            raise ValueError(f"Conflicting release for {tag}")
        print(f"{tag} already published for {sha}")
        return

    # The tag endpoint may omit drafts. Recover an interrupted upload, but
    # never replace someone else's draft or any published file.
    if not release:
        release = next((r for r in api("releases?per_page=100")
                        if r["tag_name"] == tag), None)
    title = f"Deskies {tag[1:]} for Windows x64"
    latest = api("releases/latest")["tag_name"]
    promote = current > version(latest)
    payload = dict(tag_name=tag, name=title, target_commitish=sha,
                   body=notes(tag, sha, latest, files[CHECKSUM], subject))
    if release:
        if (not release["draft"] or release["prerelease"] or
                release["target_commitish"] != sha or release["name"] != title):
            raise ValueError(f"Conflicting draft for {tag}")
    else:
        release = api("releases", "POST", dict(payload, draft=True))
    path = f"releases/{release['id']}"
    if not release["draft"] or any(a["name"] not in files for a in release["assets"]):
        raise ValueError("Unexpected release or draft assets")
    for asset in release["assets"]:
        api(f"releases/assets/{asset['id']}", "DELETE")
    for name, content in files.items():
        uploaded = api(f"{path}/assets?name={name}", "POST", content)
        digest = "sha256:" + hashlib.sha256(content).hexdigest()
        if (uploaded["state"] != "uploaded" or uploaded["name"] != name or
                uploaded["size"] != len(content) or uploaded["digest"] != digest):
            raise ValueError(f"GitHub could not verify {name} on the draft")

    # Publishing is the last operation. A late build must not downgrade latest.
    result = api(path, "PATCH", dict(payload, draft=False, prerelease=False,
                                     make_latest="true" if promote else "false"))
    if result["draft"] or result["prerelease"] or result["tag_name"] != tag:
        raise ValueError("Unexpected GitHub release state")
    print(result["html_url"])


if __name__ == "__main__":
    command, value = sys.argv[1:]
    if command == "stamp":
        print(stamp(int(value)))
    elif command == "publish":
        if os.environ["GITHUB_REPOSITORY"] != REPO or os.environ["GITHUB_REF"] != "refs/heads/main":
            sys.exit("Only main in the Deskies repository may publish")
        sha = os.environ["GITHUB_SHA"]
        publish(value, sha, assets(Path("build")), subject=push_title(sha))
    else:
        sys.exit("Expected stamp NUMBER or publish TAG")
