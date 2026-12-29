#pragma once
#include "save.h"
#include <wchar.h>
#include <windows.h>

typedef struct {
  WCHAR directory[MAX_PATH], primary[MAX_PATH], backup[MAX_PATH],
      pending[MAX_PATH];
  int readOnly;
} SaveFiles;
typedef enum {
  FIRST_RUN,
  RESTORED,
  RECOVERED,
  DAMAGED,
  UNAVAILABLE
} LoadResult;

static int savePaths(SaveFiles *files) {
  WCHAR root[MAX_PATH];
  DWORD n = GetEnvironmentVariableW(L"LOCALAPPDATA", root, MAX_PATH);
  // Never fall back to a relative path, the install directory or a public
  // folder.
  if (n < 3 || n > MAX_PATH - 32 ||
      !((root[1] == L':' && root[2] == L'\\') ||
        (root[0] == L'\\' && root[1] == L'\\')))
    return 0;
  return swprintf(files->directory, MAX_PATH, L"%ls\\Deskies", root) > 0 &&
         swprintf(files->primary, MAX_PATH, L"%ls\\Mochi.sav",
                  files->directory) > 0 &&
         swprintf(files->backup, MAX_PATH, L"%ls\\Mochi.bak",
                  files->directory) > 0 &&
         swprintf(files->pending, MAX_PATH, L"%ls\\Mochi.tmp",
                  files->directory) > 0;
}
static RecordStatus readRecord(const WCHAR *path, World *w, Pet *p, Toys *t) {
  HANDLE f = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ, NULL,
                         OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
  if (f == INVALID_HANDLE_VALUE) {
    DWORD e = GetLastError();
    return (e == ERROR_FILE_NOT_FOUND || e == ERROR_PATH_NOT_FOUND)
               ? RECORD_MISSING
               : RECORD_IO_ERROR;
  }
  uint8_t data[SAVE_SIZE + 1];
  DWORD n = 0;
  BOOL ok = ReadFile(f, data, sizeof data, &n, NULL);
  CloseHandle(f);
  return ok ? restoreRecord(data, n, w, p, t) : RECORD_IO_ERROR;
}
static LoadResult loadSession(SaveFiles *files, World *w, Pet *p, Toys *t) {
  *files = (SaveFiles){.readOnly = 1};
  if (!savePaths(files))
    return UNAVAILABLE;
  RecordStatus first = readRecord(files->primary, w, p, t);
  // Do not replace a newer file or one that is temporarily unreadable.
  if (first == RECORD_NEWER || first == RECORD_IO_ERROR)
    return UNAVAILABLE;
  if (first == RECORD_OK) {
    files->readOnly = 0;
    return RESTORED;
  }
  RecordStatus second = readRecord(files->backup, w, p, t);
  if (second == RECORD_NEWER || second == RECORD_IO_ERROR)
    return UNAVAILABLE;
  files->readOnly = 0;
  if (second == RECORD_OK)
    return RECOVERED;
  return first == RECORD_MISSING && second == RECORD_MISSING ? FIRST_RUN
                                                             : DAMAGED;
}
static int replaceRecord(const SaveFiles *files, const WCHAR *target,
                         const SaveRecord *record) {
  HANDLE f = CreateFileW(files->pending, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS,
                         FILE_ATTRIBUTE_NORMAL, NULL);
  if (f == INVALID_HANDLE_VALUE)
    return 0;
  DWORD written = 0;
  BOOL ok = WriteFile(f, record->bytes, SAVE_SIZE, &written, NULL) &&
            written == SAVE_SIZE && FlushFileBuffers(f);
  if (!CloseHandle(f))
    ok = FALSE;
  if (ok && MoveFileExW(files->pending, target,
                        MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
    return 1;
  DeleteFileW(files->pending);
  return 0;
}
static int saveSession(const SaveFiles *files, const World *w, const Pet *p,
                       const Toys *t) {
  SaveRecord record;
  if (files->readOnly || !saveRecord(&record, w, p, t))
    return 0;
  if (!CreateDirectoryW(files->directory, NULL) &&
      GetLastError() != ERROR_ALREADY_EXISTS)
    return 0;
  if (!replaceRecord(files, files->primary, &record))
    return 0;
  // Refresh the recovery copy only after the main file is safely committed.
  // If the second write fails, the primary is valid and the old copy survives.
  replaceRecord(files, files->backup, &record);
  return 1;
}
