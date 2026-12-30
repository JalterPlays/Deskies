#pragma once
#include "updates.h"
#include <wchar.h>
#include <windows.h>
#include <winhttp.h>

#define DESKIES_REPO L"/JalterPlays/Deskies"
#define RELEASE_PATH DESKIES_REPO L"/releases"
#define RELEASE_URL L"https://github.com" RELEASE_PATH
#define LATEST_RELEASE RELEASE_URL L"/latest"

// GitHub's latest stable release endpoint redirects straight to the tag.
// Use just this response header. No API token, HTML or release body needed.
static inline int releaseLocation(const WCHAR *url, Release *out) {
  static const WCHAR prefix[] = RELEASE_URL L"/tag/";
  static const WCHAR relative[] = RELEASE_PATH L"/tag/";
  const WCHAR *tag;
  if (!wcsncmp(url, prefix, ARRAYSIZE(prefix) - 1))
    tag = url + ARRAYSIZE(prefix) - 1;
  else if (!wcsncmp(url, relative, ARRAYSIZE(relative) - 1))
    tag = url + ARRAYSIZE(relative) - 1;
  else
    return 0;
  char ascii[sizeof out->tag];
  size_t i = 0;
  while (tag[i]) {
    if (i >= sizeof ascii - 1 || tag[i] > 127)
      return 0;
    ascii[i] = (char)tag[i];
    ++i;
  }
  ascii[i] = 0;
  return releaseFromTag(ascii, out);
}
static inline void tagToWide(const Release *version, WCHAR *tag) {
  for (size_t i = 0; i < sizeof version->tag; ++i)
    tag[i] = (WCHAR)version->tag[i];
}
// Only allow TLS to GitHub's exact release-asset hosts. The server supplies
// the signed path and query, never the local file name or a command line.
static inline const WCHAR *assetHost(const WCHAR *url, const WCHAR **path) {
  static const WCHAR *const hosts[] = {
      L"release-assets.githubusercontent.com", L"objects.githubusercontent.com",
      L"github-releases.githubusercontent.com"};
  if (wcsncmp(url, L"https://", 8))
    return NULL;
  const WCHAR *host = url + 8;
  for (size_t i = 0; i < ARRAYSIZE(hosts); ++i) {
    size_t n = wcslen(hosts[i]);
    if (!wcsncmp(host, hosts[i], n) && host[n] == '/' && host[n + 1] &&
        !wcspbrk(host + n, L"\r\n\t\\#")) {
      *path = host + n;
      return hosts[i];
    }
  }
  return NULL;
}

typedef struct {
  HINTERNET session, connection, request;
  DWORD code;
} HttpGet;
static inline void finishGet(HttpGet *get) {
  if (get->request)
    WinHttpCloseHandle(get->request);
  if (get->connection)
    WinHttpCloseHandle(get->connection);
  if (get->session)
    WinHttpCloseHandle(get->session);
  *get = (HttpGet){0};
}
static inline int startGet(HttpGet *g, const WCHAR *host, const WCHAR *path) {
  // Honor the default WinHTTP proxy without collecting login credentials.
  g->session = WinHttpOpen(L"Deskies", WINHTTP_ACCESS_TYPE_DEFAULT_PROXY,
                           WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
  if (!g->session || !WinHttpSetTimeouts(g->session, 4000, 5000, 5000, 8000))
    return 0;
  g->connection =
      WinHttpConnect(g->session, host, INTERNET_DEFAULT_HTTPS_PORT, 0);
  if (!g->connection)
    return 0;
  g->request = WinHttpOpenRequest(
      g->connection, L"GET", path, NULL, WINHTTP_NO_REFERER,
      WINHTTP_DEFAULT_ACCEPT_TYPES, WINHTTP_FLAG_SECURE | WINHTTP_FLAG_REFRESH);
  DWORD disable = WINHTTP_DISABLE_COOKIES | WINHTTP_DISABLE_REDIRECTS |
                  WINHTTP_DISABLE_AUTHENTICATION;
  DWORD size = sizeof g->code;
  return g->request &&
         WinHttpSetOption(g->request, WINHTTP_OPTION_DISABLE_FEATURE, &disable,
                          sizeof disable) &&
         WinHttpSendRequest(g->request, WINHTTP_NO_ADDITIONAL_HEADERS, 0,
                            WINHTTP_NO_REQUEST_DATA, 0, 0, 0) &&
         WinHttpReceiveResponse(g->request, NULL) &&
         WinHttpQueryHeaders(
             g->request, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
             WINHTTP_HEADER_NAME_BY_INDEX, &g->code, &size,
             WINHTTP_NO_HEADER_INDEX);
}
static inline int redirectTo(const HttpGet *g, WCHAR *url, DWORD bytes) {
  if (g->code != 302 && g->code != 301 && g->code != 303 && g->code != 307 &&
      g->code != 308)
    return 0;
  return WinHttpQueryHeaders(g->request, WINHTTP_QUERY_LOCATION,
                             WINHTTP_HEADER_NAME_BY_INDEX, url, &bytes,
                             WINHTTP_NO_HEADER_INDEX);
}
static inline int latestRelease(Release *result) {
  HttpGet g = {0};
  WCHAR url[256];
  int ok = startGet(&g, L"github.com", RELEASE_PATH L"/latest") &&
           redirectTo(&g, url, sizeof url) && releaseLocation(url, result);
  finishGet(&g);
  return ok;
}
static inline int readAsset(HINTERNET request, uint8_t *bytes, DWORD limit,
                            DWORD *length, volatile LONG *percent) {
  DWORD total = 0, field = sizeof total;
  if (!WinHttpQueryHeaders(
          request, WINHTTP_QUERY_CONTENT_LENGTH | WINHTTP_QUERY_FLAG_NUMBER,
          WINHTTP_HEADER_NAME_BY_INDEX, &total, &field,
          WINHTTP_NO_HEADER_INDEX))
    total = 0; // Transfer may be chunked. Still enforce the same hard limit.
  if (total > limit)
    return 0;
  DWORD used = 0;
  ULONGLONG deadline = GetTickCount64() + 90000;
  while (GetTickCount64() < deadline) {
    DWORD n = 0, room = limit - used;
    uint8_t extra;
    if (!WinHttpReadData(request, room ? bytes + used : &extra,
                         room ? (room > 65536 ? 65536 : room) : 1, &n))
      return 0;
    if (!n) {
      *length = used;
      return used != 0 && (!total || used == total);
    }
    if (n > room || (total && used + n > total))
      return 0;
    used += n;
    if (percent && total)
      InterlockedExchange(percent, (LONG)(used * 100 / total));
  }
  return 0;
}
// Some releases carry their Windows build in dist/ on the release tag.
// Only a missing checksum (404) selects conventional GitHub attachments.
// Never mix sources, retry an invalid hash elsewhere, or read from main.
typedef enum { TAGGED_BUILD, RELEASE_ATTACHMENT } ReleaseSource;
static inline int releaseAsset(const Release *version, ReleaseSource *source,
                               int checksum, uint8_t *bytes, DWORD limit,
                               DWORD *length, volatile LONG *percent) {
  WCHAR path[160], url[8192], tag[sizeof version->tag];
  tagToWide(version, tag);
  const WCHAR *ext = checksum ? L".sha256" : L"";
  HttpGet g = {0};
  int ok = 0;
  if (*source == TAGGED_BUILD) {
    swprintf(path, ARRAYSIZE(path),
             DESKIES_REPO L"/refs/tags/%ls/dist/Deskies.exe%ls", tag, ext);
    ok = startGet(&g, L"raw.githubusercontent.com", path);
    if (ok && checksum && g.code == 404) {
      finishGet(&g);
      *source = RELEASE_ATTACHMENT;
    }
  }
  if (*source == RELEASE_ATTACHMENT) {
    swprintf(path, ARRAYSIZE(path),
             RELEASE_PATH L"/download/%ls/Deskies.exe%ls", tag, ext);
    ok = startGet(&g, L"github.com", path);
  }
  if (ok && *source == RELEASE_ATTACHMENT && g.code != 200) {
    const WCHAR *assetPath = NULL;
    const WCHAR *host =
        redirectTo(&g, url, sizeof url) ? assetHost(url, &assetPath) : NULL;
    finishGet(&g);
    ok = host && startGet(&g, host, assetPath);
  }
  ok = ok && g.code == 200 &&
       readAsset(g.request, bytes, limit, length, percent);
  finishGet(&g);
  return ok;
}
