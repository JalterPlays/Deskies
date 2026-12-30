// Real Deskies windows and real file replacement in a disposable directory.
// The "old" program receives its test release via windows_update_app.c.
#include "window_fixture.h"

#include "../resources.h"
#include "../win_install.h"
#include "../win_release.h"
#include <shellapi.h>

enum { UPDATES = 215, PRIMARY = 517, NOTES = 518, BACK = 519 };
static int waitForTitle(const WCHAR *part) {
  WCHAR title[180] = {0};
  for (int i = 0; i < 400; ++i) {
    GetWindowTextW(panel, title, ARRAYSIZE(title));
    if (wcsstr(title, part))
      return 1;
    Sleep(15);
  }
  fprintf(stderr, "Missing '%ls' in '%ls'\n", part, title);
  return 0;
}
static int events(const char *expected) {
  char observed[80] = {0};
  for (int i = 0; i < 300; ++i) {
    HANDLE f = CreateFileW(L"events.txt", GENERIC_READ,
                           FILE_SHARE_READ | FILE_SHARE_WRITE, NULL,
                           OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (f != INVALID_HANDLE_VALUE) {
      DWORD n;
      if (ReadFile(f, observed, sizeof observed - 1, &n, NULL))
        observed[n] = 0;
      CloseHandle(f);
      if (!strcmp(observed, expected))
        return 1;
      if (strlen(observed) >= strlen(expected))
        break;
    }
    Sleep(10);
  }
  fprintf(stderr, "Expected events %s, observed %s\n", expected, observed);
  return 0;
}
static int awaitRestart(void) {
  if (WaitForSingleObject(child.hProcess, 6000) != WAIT_OBJECT_0)
    return 0;
  CloseHandle(child.hProcess);
  child.hProcess = NULL;
  for (int i = 0; i < 500; ++i) {
    Sleep(15);
    panel = FindWindowW(L"DeskiesPanel", NULL);
    if (!panel || !IsWindowVisible(panel))
      continue;
    DWORD id = 0;
    GetWindowThreadProcessId(panel, &id);
    if (!id || id == child.dwProcessId)
      continue;
    child.dwProcessId = id;
    child.hProcess = OpenProcess(SYNCHRONIZE | PROCESS_TERMINATE, FALSE, id);
    return !!child.hProcess;
  }
  return 0;
}
static int filesMatch(const WCHAR *a, const WCHAR *b) {
  HANDLE left = CreateFileW(
      a, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
      NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
  if (left == INVALID_HANDLE_VALUE)
    return 0;
  HANDLE right = CreateFileW(
      b, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
      NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
  DWORD length = GetFileSize(left, NULL), n = 0;
  uint8_t *bytes = length < MAX_UPDATE_SIZE ? malloc(length) : NULL;
  int ok = right != INVALID_HANDLE_VALUE && bytes &&
           ReadFile(left, bytes, length, &n, NULL) && n == length &&
           sameBytes(right, bytes, length);
  free(bytes);
  CloseHandle(left);
  if (right != INVALID_HANDLE_VALUE)
    CloseHandle(right);
  return ok;
}
static int validateSources(void) {
  Release r;
  const WCHAR *path;
  uint8_t digest[SHA_BYTES], abc[] = "abc";
  const uint8_t line[] = "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410f"
                         "f61f20015ad  Deskies.exe\n";
  if (!parseChecksum(line, sizeof line - 1, digest) ||
      !matchesChecksum(abc, 3, digest) || matchesChecksum(abc, 2, digest))
    return 0;
  if (!releaseLocation(RELEASE_URL L"/tag/v1.0.1", &r) ||
      !releaseLocation(RELEASE_PATH L"/tag/v1.0.1", &r) ||
      releaseLocation(L"http://github.com" RELEASE_PATH L"/tag/v1.0.1", &r) ||
      releaseLocation(RELEASE_URL L"/tag/v1.0.1?a=1", &r) ||
      releaseLocation(RELEASE_URL L"/tag/v1.0.1-rc", &r) ||
      releaseLocation(L"https://github.com/some/other/releases/tag/v1.0.1", &r))
    return 0;
  if (!assetHost(L"https://release-assets.githubusercontent.com/file?x=2",
                 &path) ||
      wcscmp(path, L"/file?x=2") ||
      assetHost(L"http://release-assets.githubusercontent.com/file", &path) ||
      assetHost(
          L"https://release-assets.githubusercontent.com.bad.example/file",
          &path) ||
      assetHost(
          L"https://release-assets.githubusercontent.com@bad.example/file",
          &path) ||
      assetHost(L"https://release-assets.githubusercontent.com:80/file",
                &path) ||
      assetHost(L"https://github.com/a/file", &path))
    return 0;
  return 1;
}
// Check the packaged executable, not a loose .ico beside the build.
// The shell should find exactly one icon group and both native sizes.
static int packagedIcon(const WCHAR *path) {
  HICON big = NULL, small = NULL;
  int ok = ExtractIconExW(path, -1, NULL, NULL, 0) == 1 &&
           ExtractIconExW(path, 0, &big, &small, 1) > 0 && big && small;
  if (big)
    DestroyIcon(big);
  if (small)
    DestroyIcon(small);
  if (!ok)
    return 0;
  HMODULE module = LoadLibraryExW(path, NULL, LOAD_LIBRARY_AS_DATAFILE);
  if (!module)
    return 0;
  HRSRC group =
      FindResourceW(module, MAKEINTRESOURCEW(IDI_DESKIES), RT_GROUP_ICON);
  const BYTE *dir = group ? LockResource(LoadResource(module, group)) : NULL;
  static const int sizes[] = {16, 20, 24, 28, 32, 40, 48, 64, 96, 128, 256};
  // A GRPICONDIR is a six-byte header followed by 14 bytes per entry.
  ok = dir && SizeofResource(module, group) >= 6 + 14 * ARRAYSIZE(sizes) &&
       dir[2] == 1 && dir[4] == ARRAYSIZE(sizes);
  for (unsigned i = 0; ok && i < ARRAYSIZE(sizes); ++i) {
    const BYTE *entry = dir + 6 + i * 14;
    int size = entry[0] ? entry[0] : 256;
    WORD id = entry[12] | ((WORD)entry[13] << 8);
    ok = size == sizes[i] && entry[0] == entry[1] && entry[6] == 32 &&
         FindResourceW(module, MAKEINTRESOURCEW(id), RT_ICON);
  }
  FreeLibrary(module);
  return ok;
}
int main(void) {
  int rc = 1, inside = 0;
  WCHAR original[MAX_PATH], source[MAX_PATH], asset[MAX_PATH],
      checksum[MAX_PATH];
  WCHAR installed[MAX_PATH];
  WCHAR backup[MAX_PATH] = {0}, stage[MAX_PATH] = {0};
  Release expected, wrong;
  CHECK(validateSources());
  CHECK(releaseFromTag(DESKIES_TAG, &expected));
  CHECK(releaseFromTag("v0.0.1", &wrong));
  CHECK(GetCurrentDirectoryW(MAX_PATH, original));
  CHECK(GetFullPathNameW(L"update-fixture.exe", MAX_PATH, source, NULL));
  CHECK(GetFullPathNameW(L"Deskies.exe", MAX_PATH, asset, NULL));
  CHECK(GetFullPathNameW(L"Deskies.exe.sha256", MAX_PATH, checksum, NULL));
  CHECK(packagedIcon(asset));
  puts("PASS Windows shell extracted the app icon with 11 embedded sizes from "
       "16 to 256 pixels");
  CHECK(deskiesVersion(asset, &expected));
  CHECK(!deskiesVersion(asset, &wrong));
  puts("PASS Windows SHA-256, build metadata and trusted HTTPS redirect rules");
  CHECK(isolatedHome(&files) && seedFamily(&files, 1) &&
        SetCurrentDirectoryW(files.root));
  inside = 1;
  CHECK(GetFullPathNameW(L"Deskies.exe", MAX_PATH, installed, NULL));
  CHECK(CopyFileW(source, installed, TRUE));
  CHECK(filesMatch(source, installed) && !deskiesVersion(installed, &expected));
  CHECK(CopyFileW(asset, L"current.exe", TRUE));
  CHECK(CopyFileW(checksum, L"current.exe.sha256", TRUE));

  CHECK(SetEnvironmentVariableW(L"DESKIES_TEST_SCENARIO", L"S") && launch(1));
  CHECK(events("C"));
  click(panel, UPDATES);
  CHECK(waitForTitle(L"Checking GitHub"));
  CHECK(!IsWindowEnabled(GetDlgItem(panel, PRIMARY)));
  CHECK(IsWindowVisible(GetDlgItem(panel, NOTES)));
  click(panel, PRIMARY);
  click(panel, BACK);
  click(panel, UPDATES);
  CHECK(events("C"));
  PostMessageW(panel, WM_KEYDOWN, VK_ESCAPE, 1);
  CHECK(waitForTitle(L"Fullness"));
  ULONGLONG start = GetTickCount64();
  CHECK(quit() && GetTickCount64() - start < 3000);
  puts("PASS one launch request, responsive panel, Esc and fast exit during a "
       "stalled check");

  CHECK(DeleteFileW(L"events.txt"));
  CHECK(SetEnvironmentVariableW(L"DESKIES_TEST_SCENARIO", L"O") && launch(1));
  click(panel, UPDATES);
  CHECK(waitForTitle(L"Check failed") && events("C"));
  CHECK(label(panel, PRIMARY, L"Try again"));
  click(panel, PRIMARY);
  CHECK(waitForTitle(L"Up to date") && events("CC"));
  CHECK(label(panel, PRIMARY, L"Check again"));
  click(panel, BACK);
  CHECK(label(panel, UPDATES, L"Check for updates"));
  CHECK(quit());
  puts("PASS offline failure, user retry and current build without any "
       "spurious alerts");

  CHECK(DeleteFileW(L"events.txt"));
  CHECK(SetEnvironmentVariableW(L"DESKIES_TEST_SCENARIO", L"F") && launch(1));
  swprintf(backup, MAX_PATH, L"Deskies.exe.v0.0.1.%lu.bak", child.dwProcessId);
  swprintf(stage, MAX_PATH, L"Deskies.exe.%lu.new", child.dwProcessId);
  CHECK(events("C"));
  SendMessageW(panel, WM_CLOSE, 0, 0);
  CHECK(events("CAN") && !IsWindowVisible(panel));
  puts("PASS both icon sizes on Home and the control panel, plus a tray icon");
  PostMessageW(cat, WM_APP + 8, 1, NIN_BALLOONUSERCLICK);
  CHECK(waitForTitle(L"Update available!") && IsWindowVisible(panel));
  CHECK(label(panel, PRIMARY, L"Download update") && events("CANX"));
  click(panel, BACK);
  CHECK(label(panel, UPDATES, L"Update available"));
  click(panel, PRIMARY); // Hidden page must not initiate a download.
  CHECK(events("CANX"));
  click(panel, 213); // Pets
  click(panel, 502); // Biscuit
  CHECK(waitForTitle(L"Biscuit"));
  click(panel, SET_OUT);
  click(panel, UPDATES);
  CHECK(waitForTitle(L"Update available!"));
  puts("PASS one silent notification with the panel hidden, click-through and "
       "Later, no automatic download");

  click(panel, PRIMARY);
  CHECK(waitForTitle(L"Download failed") && events("CANXH"));
  click(panel, PRIMARY);
  CHECK(waitForTitle(L"Verification failed") && events("CANXHHD"));
  CHECK(GetFileAttributesW(stage) == INVALID_FILE_ATTRIBUTES);
  click(panel, PRIMARY);
  CHECK(waitForTitle(L"Downloading"));
  CHECK(!IsWindowEnabled(GetDlgItem(panel, PRIMARY)));
  click(panel, BACK);
  CHECK(waitForTitle(L"Biscuit"));
  click(panel, UPDATES);
  CHECK(waitForTitle(L"Ready to install") && events("CANXHHDHD"));
  CHECK(GetFileAttributesW(stage) == INVALID_FILE_ATTRIBUTES);
  CHECK(label(panel, PRIMARY, L"Save & restart"));
  puts("PASS unavailable asset, bad checksum, retry, background download and "
       "explicit restart");

  CHECK(CreateDirectoryW(files.pending, NULL));
  click(panel, PRIMARY);
  CHECK(waitForTitle(L"Could not save") && events("CANXHHDHD"));
  CHECK(RemoveDirectoryW(files.pending));
  CHECK(CreateDirectoryW(backup, NULL));
  click(panel, PRIMARY);
  CHECK(waitForTitle(L"Could not install") && events("CANXHHDHD"));
  CHECK(RemoveDirectoryW(backup));
  click(panel, PRIMARY);
  CHECK(waitForTitle(L"Could not install") && events("CANXHHDHDL"));
  CHECK(filesMatch(installed, source));
  CHECK(!deskiesVersion(installed, &expected));
  CHECK(GetFileAttributesW(backup) == INVALID_FILE_ATTRIBUTES);
  CHECK(GetFileAttributesW(stage) == INVALID_FILE_ATTRIBUTES);
  puts("PASS refused unsaved update, preserved existing backup and rolled back "
       "failed launch");

  click(panel, PRIMARY);
  CHECK(awaitRestart());
  CHECK(waitForTitle(L"Biscuit") && events("CANXHHDHDLL"));
  CHECK(label(panel, SET_OUT, L"All set"));
  CHECK(GetFileAttributesW(backup) != INVALID_FILE_ATTRIBUTES);
  CHECK(GetFileAttributesW(stage) == INVALID_FILE_ATTRIBUTES);
  CHECK(filesMatch(installed, asset) && filesMatch(backup, source));
  CHECK(deskiesVersion(installed, &expected));
  CHECK(quit());
  puts("PASS the new Windows executable actually restarted with the selected "
       "pet and toys restored");
  rc = 0;
cleanup:
  if (child.hProcess) {
    TerminateProcess(child.hProcess, 1);
    WaitForSingleObject(child.hProcess, 3000);
    CloseHandle(child.hProcess);
  }
  if (inside) {
    RemoveDirectoryW(files.pending);
    if (backup[0]) {
      RemoveDirectoryW(backup);
      DeleteFileW(backup);
      DeleteFileW(stage);
    }
    DeleteFileW(L"events.txt");
    DeleteFileW(L"current.exe");
    DeleteFileW(L"current.exe.sha256");
    DeleteFileW(L"Deskies.exe");
    SetCurrentDirectoryW(original);
  }
  releaseHome(&files);
  return rc;
}
