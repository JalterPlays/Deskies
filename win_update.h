#pragma once
#include "win_install.h"
#include "win_release.h"
#include <shellapi.h>

typedef struct {
  Release release;
  UpdateStatus result;
  uint8_t *bytes;
  DWORD length;
  volatile LONG percent;
} UpdateJob;
static struct {
  HANDLE thread;
  UpdateJob job;
  int automatic;
  NOTIFYICONDATAW tray;
} updater;

static UpdateStatus downloadRelease(UpdateJob *job) {
  uint8_t text[128], expected[SHA_BYTES];
  DWORD length = 0;
  ReleaseSource source = TAGGED_BUILD;
  if (!newerThanThisBuild(job->release))
    return UPDATE_UNVERIFIED;
  if (!releaseAsset(&job->release, &source, 1, text, sizeof text, &length,
                    NULL))
    return UPDATE_INTERRUPTED;
  if (!parseChecksum(text, length, expected))
    return UPDATE_UNVERIFIED;
  job->bytes = HeapAlloc(GetProcessHeap(), 0, MAX_UPDATE_SIZE);
  if (!job->bytes ||
      !releaseAsset(&job->release, &source, 0, job->bytes, MAX_UPDATE_SIZE,
                    &job->length, &job->percent))
    return UPDATE_INTERRUPTED;
  if (!matchesChecksum(job->bytes, job->length, expected))
    return UPDATE_UNVERIFIED;
  // A player may choose Later and keep this download for the whole session.
  uint8_t *exact = HeapReAlloc(GetProcessHeap(), 0, job->bytes, job->length);
  if (exact)
    job->bytes = exact;
  return UPDATE_READY;
}
// This worker owns only memory and short-lived HTTP handles, never windows,
// save data or files on disk. Quitting doesn't wait for a stalled connection.
static DWORD WINAPI runUpdate(void *context) {
  UpdateJob *job = context;
  if (job->release.tag[0])
    job->result = downloadRelease(job);
  else if (!latestRelease(&job->release))
    job->result = UPDATE_UNREACHABLE;
  else
    job->result =
        newerThanThisBuild(job->release) ? UPDATE_AVAILABLE : UPDATE_CURRENT;
  return 0;
}
static void discardDownload(void) {
  if (updater.job.bytes)
    HeapFree(GetProcessHeap(), 0, updater.job.bytes);
  updater.job.bytes = NULL;
  updater.job.length = 0;
}
static void startUpdate(UpdateInfo *info, int download, int automatic) {
  if (updater.thread || updateVerified(info->status) ||
      info->status == UPDATE_RESTORE_FAILED)
    return;
  discardDownload();
  updater.job = (UpdateJob){.percent = -1};
  updater.automatic = automatic;
  if (download) {
    updater.job.release = info->release;
    info->status = UPDATE_DOWNLOADING;
  } else {
    info->release = (Release){0};
    info->status = UPDATE_CHECKING;
  }
  info->percent = -1;
  updater.thread = CreateThread(NULL, 0, runUpdate, &updater.job, 0, NULL);
  if (!updater.thread)
    info->status = download ? UPDATE_INTERRUPTED : UPDATE_UNREACHABLE;
}
// The UI thread reads results only after the worker terminates. Progress is
// the sole exception, published with an interlocked operation.
static int pollUpdate(UpdateInfo *info) {
  if (!updater.thread)
    return 0;
  if (WaitForSingleObject(updater.thread, 0) != WAIT_OBJECT_0) {
    info->percent = (int)InterlockedCompareExchange(&updater.job.percent, 0, 0);
    return 0;
  }
  CloseHandle(updater.thread);
  updater.thread = NULL;
  info->status = updater.job.result;
  info->release = updater.job.release;
  if (info->status != UPDATE_READY)
    discardDownload();
  return 1;
}

enum { WM_DESKIES_UPDATE = WM_APP + 8 };
static void dismissUpdate(void) {
  if (updater.tray.hWnd) {
    Shell_NotifyIconW(NIM_DELETE, &updater.tray);
    updater.tray.hWnd = NULL;
  }
}
static void notifyUpdate(HWND owner, HICON icon, const Release *release) {
  NOTIFYICONDATAW *tray = &updater.tray;
  WCHAR tag[sizeof release->tag];
  tagToWide(release, tag);
  *tray = (NOTIFYICONDATAW){.cbSize = sizeof *tray,
                            .hWnd = owner,
                            .uID = 1,
                            .uFlags = NIF_ICON | NIF_MESSAGE | NIF_TIP,
                            .uCallbackMessage = WM_DESKIES_UPDATE,
                            .hIcon = icon};
  swprintf(tray->szTip, ARRAYSIZE(tray->szTip), L"Deskies %ls is available",
           tag);
  if (!Shell_NotifyIconW(NIM_ADD, tray)) {
    tray->hWnd = NULL;
    return;
  }
  tray->uFlags = NIF_INFO;
  tray->dwInfoFlags = NIIF_INFO | NIIF_NOSOUND | NIIF_RESPECT_QUIET_TIME;
  wcscpy(tray->szInfoTitle, tray->szTip);
  wcscpy(tray->szInfo, L"See what's new and choose when to update.");
  Shell_NotifyIconW(NIM_MODIFY, tray);
}
static void openRelease(HWND owner, const Release *version) {
  WCHAR url[192] = LATEST_RELEASE;
  Release validated;
  if (releaseFromTag(version->tag, &validated)) {
    WCHAR tag[sizeof validated.tag];
    tagToWide(&validated, tag);
    swprintf(url, ARRAYSIZE(url), RELEASE_URL L"/tag/%ls", tag);
  }
  if ((INT_PTR)ShellExecuteW(owner, L"open", url, NULL, NULL, SW_SHOWNORMAL) <=
      32)
    MessageBoxW(owner, url, L"Deskies - Open this page in your browser", MB_OK);
}
static void closeUpdater(void) {
  dismissUpdate();
  if (updater.thread)
    CloseHandle(updater.thread);
  else
    discardDownload();
}
