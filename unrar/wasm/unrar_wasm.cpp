#include <cstdio>
#include <cstring>

#include "dll.hpp"

#ifdef __EMSCRIPTEN__
#include <emscripten/emscripten.h>
#else
#define EMSCRIPTEN_KEEPALIVE
#endif

static int rar_open(const char *archivePath, int openMode, HANDLE *outHandle) {
  RAROpenArchiveDataEx data{};
  data.ArcName = const_cast<char *>(archivePath);
  data.OpenMode = openMode;
  data.OpFlags = 0;
  HANDLE h = RAROpenArchiveEx(&data);
  if (data.OpenResult != ERAR_SUCCESS || !h) {
    return data.OpenResult != 0 ? -static_cast<int>(data.OpenResult) : -ERAR_UNKNOWN;
  }
  *outHandle = h;
  return ERAR_SUCCESS;
}

static int rar_close(HANDLE h) {
  if (!h) return ERAR_SUCCESS;
  return RARCloseArchive(h);
}

static int rar_skip_current(HANDLE h) {
  return RARProcessFile(h, RAR_SKIP, nullptr, nullptr);
}

extern "C" {

EMSCRIPTEN_KEEPALIVE
int rar_list(const char *archivePath, const char *listPath) {
  if (!archivePath || !listPath) return -ERAR_EOPEN;

  HANDLE h = nullptr;
  int openRes = rar_open(archivePath, RAR_OM_LIST, &h);
  if (openRes != ERAR_SUCCESS) return openRes;

  std::FILE *out = std::fopen(listPath, "wb");
  if (!out) {
    rar_close(h);
    return -ERAR_ECREATE;
  }

  int count = 0;
  RARHeaderDataEx header{};
  while (true) {
    int res = RARReadHeaderEx(h, &header);
    if (res == ERAR_END_ARCHIVE) break;
    if (res != ERAR_SUCCESS) {
      std::fclose(out);
      rar_close(h);
      return -res;
    }

    const bool isDir = (header.Flags & RHDF_DIRECTORY) != 0;
    const char *name = header.FileName;
    if (!isDir && name && *name) {
      std::fwrite(name, 1, std::strlen(name), out);
      std::fwrite("\n", 1, 1, out);
      count++;
    }

    rar_skip_current(h);
  }

  std::fclose(out);
  rar_close(h);
  return count;
}

EMSCRIPTEN_KEEPALIVE
int rar_extract_all(const char *archivePath, const char *outDir) {
  if (!archivePath || !outDir) return -ERAR_EOPEN;

  HANDLE h = nullptr;
  int openRes = rar_open(archivePath, RAR_OM_EXTRACT, &h);
  if (openRes != ERAR_SUCCESS) return openRes;

  int count = 0;
  RARHeaderDataEx header{};
  while (true) {
    int res = RARReadHeaderEx(h, &header);
    if (res == ERAR_END_ARCHIVE) break;
    if (res != ERAR_SUCCESS) {
      rar_close(h);
      return -res;
    }

    const bool isDir = (header.Flags & RHDF_DIRECTORY) != 0;
    if (isDir) {
      rar_skip_current(h);
      continue;
    }

    res = RARProcessFile(h, RAR_EXTRACT, const_cast<char *>(outDir), nullptr);
    if (res != ERAR_SUCCESS) {
      rar_close(h);
      return -res;
    }
    count++;
  }

  rar_close(h);
  return count;
}

} // extern "C"
