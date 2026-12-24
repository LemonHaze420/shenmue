#pragma once
#if defined(SHENMUE_GFX_OPENGL)
#include "audio_types.hpp"
#else
#include <windows.h>
#endif
#include <cerrno>
#include <cstdio>
#include <cstring>
#include <cstdint>
#include <strings.h>

#define _TRUNCATE (static_cast<std::size_t>(-1))
#define COINIT_MULTITHREADED 0
#define RPC_E_CHANGED_MODE static_cast<HRESULT>(0x80010106L)
typedef long long __int64;

inline int _wfopen_s(FILE **file, const char *path, const wchar_t *mode) {
    char narrow[8] = {};
    for (std::size_t index = 0; index < 7 && mode[index]; ++index)
        narrow[index] = static_cast<char>(mode[index]);
    *file = std::fopen(path, narrow);
    return *file ? 0 : errno;
}
inline int _fseeki64(FILE *file, long long offset, int origin) {
    return fseeko(file, offset, origin);
}
inline long long _ftelli64(FILE *file) {
    return ftello(file);
}
#define sscanf_s std::sscanf
#define _stricmp strcasecmp
inline HRESULT CoInitializeEx(void *, unsigned) {
    return S_OK;
}
