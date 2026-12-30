#pragma once
#include "updates.h"
#include <wchar.h>
#include <windows.h>
#include <bcrypt.h>
#include <winver.h>

// Use the operating system's SHA-256 implementation. GitHub is the trust
// boundary for both downloads. The checksum detects corruption or a mismatch,
// not a compromised publisher.
static inline int matchesChecksum(uint8_t *bytes, DWORD length,
                                  const uint8_t expected[SHA_BYTES]) {
  BCRYPT_ALG_HANDLE algorithm = NULL;
  BCRYPT_HASH_HANDLE hash = NULL;
  uint8_t digest[SHA_BYTES];
  int ok = BCryptOpenAlgorithmProvider(&algorithm, BCRYPT_SHA256_ALGORITHM,
                                       NULL, 0) == 0 &&
           BCryptCreateHash(algorithm, &hash, NULL, 0, NULL, 0, 0) == 0 &&
           BCryptHashData(hash, bytes, length, 0) == 0 &&
           BCryptFinishHash(hash, digest, sizeof digest, 0) == 0 &&
           !memcmp(expected, digest, sizeof digest);
  if (hash)
    BCryptDestroyHash(hash);
  if (algorithm)
    BCryptCloseAlgorithmProvider(algorithm, 0);
  return ok;
}
static inline int deskiesVersion(const WCHAR *path, const Release *expected) {
  DWORD ignored = 0;
  DWORD size = GetFileVersionInfoSizeW(path, &ignored);
  if (!size || size > 65536)
    return 0;
  void *resource = HeapAlloc(GetProcessHeap(), 0, size);
  if (!resource)
    return 0;
  VS_FIXEDFILEINFO *info = NULL;
  UINT count = 0;
  WCHAR *name = NULL;
  int ok = GetFileVersionInfoW(path, 0, size, resource) &&
           VerQueryValueW(resource, L"\\", (void **)&info, &count) &&
           count >= sizeof *info && info->dwSignature == VS_FFI_SIGNATURE &&
           info->dwFileType == VFT_APP &&
           info->dwFileVersionMS ==
               (DWORD)MAKELONG(expected->minor, expected->major) &&
           info->dwFileVersionLS == (DWORD)MAKELONG(0, expected->patch) &&
           VerQueryValueW(resource, L"\\StringFileInfo\\040904b0\\ProductName",
                          (void **)&name, &count) &&
           count == ARRAYSIZE(L"Deskies") &&
           !memcmp(name, L"Deskies", sizeof L"Deskies");
  HeapFree(GetProcessHeap(), 0, resource);
  return ok;
}
static inline int sameBytes(HANDLE file, const uint8_t *bytes, DWORD length) {
  LARGE_INTEGER size;
  if (!GetFileSizeEx(file, &size) || size.QuadPart != length)
    return 0;
  uint8_t chunk[32768];
  for (DWORD at = 0; at < length;) {
    DWORD n = 0;
    if (!ReadFile(file, chunk, sizeof chunk, &n, NULL) || !n ||
        n > length - at || memcmp(bytes + at, chunk, n))
      return 0;
    at += n;
  }
  return 1;
}
static inline int launchReplacement(const WCHAR *path) {
  STARTUPINFOW start = {.cb = sizeof start};
  PROCESS_INFORMATION child = {0};
  WCHAR args[MAX_PATH + 32];
  swprintf(args, ARRAYSIZE(args), L"\"%ls\" --after-update", path);
  if (!CreateProcessW(path, args, NULL, NULL, FALSE, 0, NULL, NULL, &start,
                      &child))
    return 0;
  CloseHandle(child.hThread);
  CloseHandle(child.hProcess);
  return 1;
}

// Only the explicitly requested Save & restart action reaches this code.
// Stage beside the running .exe. No admin prompt, shell, arbitrary command
// line, shared temporary path or overwrite of an existing backup.
static inline UpdateStatus installRelease(const Release *version,
                                          const uint8_t *bytes, DWORD length,
                                          WCHAR backup[MAX_PATH]) {
  WCHAR path[MAX_PATH], stage[MAX_PATH];
  DWORD n = GetModuleFileNameW(NULL, path, ARRAYSIZE(path));
  if (!newerThanThisBuild(*version) || !bytes || !length ||
      length > MAX_UPDATE_SIZE)
    return UPDATE_UNVERIFIED;
  if (!n || n > MAX_PATH - 48)
    return UPDATE_INSTALL_FAILED;
  swprintf(stage, MAX_PATH, L"%ls.%lu.new", path, GetCurrentProcessId());
  WCHAR installed[24];
  MultiByteToWideChar(CP_UTF8, 0, DESKIES_TAG, -1, installed,
                      ARRAYSIZE(installed));
  swprintf(backup, MAX_PATH, L"%ls.%ls.%lu.bak", path, installed,
           GetCurrentProcessId());
  HANDLE file = CreateFileW(stage, GENERIC_WRITE, 0, NULL, CREATE_NEW,
                            FILE_ATTRIBUTE_NORMAL, NULL);
  if (file == INVALID_HANDLE_VALUE)
    return UPDATE_INSTALL_FAILED;
  DWORD written = 0;
  int ok = WriteFile(file, bytes, length, &written, NULL) &&
           written == length && FlushFileBuffers(file);
  CloseHandle(file);
  if (!ok || !deskiesVersion(stage, version)) {
    DeleteFileW(stage);
    return ok ? UPDATE_UNVERIFIED : UPDATE_INSTALL_FAILED;
  }
  if (!MoveFileExW(path, backup, MOVEFILE_WRITE_THROUGH)) {
    DeleteFileW(stage);
    return UPDATE_INSTALL_FAILED;
  }
  int moved = MoveFileExW(stage, path, MOVEFILE_WRITE_THROUGH);
  if (moved) {
    // Re-open with writes and renames denied. Confirm that the file we
    // start is byte-for-byte the one checked in memory, even across moves.
    file = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING,
                       FILE_ATTRIBUTE_NORMAL, NULL);
    if (file != INVALID_HANDLE_VALUE) {
      ok = sameBytes(file, bytes, length) && launchReplacement(path);
      CloseHandle(file);
      if (ok)
        return UPDATE_READY;
    }
    if (!MoveFileExW(path, stage, MOVEFILE_WRITE_THROUGH))
      return UPDATE_RESTORE_FAILED;
  }
  if (!MoveFileExW(backup, path, MOVEFILE_WRITE_THROUGH))
    return UPDATE_RESTORE_FAILED;
  DeleteFileW(stage);
  return UPDATE_INSTALL_FAILED;
}
