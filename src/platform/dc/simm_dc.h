#if !defined(__cplusplus) && !defined(SHENMUE_PLATFORM_DC_SIMM_HPP)
#define SHENMUE_PLATFORM_DC_SIMM_HPP

#include "shenmue_dc.h"
#include "common/legacy_types_dc.h"

struct SimmEntry {
    uint8_t type;
    char name[15];
    uint32_t offset;
    uint32_t size;
};

typedef char SimmEntrySizeCheck[sizeof(SimmEntry) == 0x18 ? 1 : -1];


extern int32_t g_simmError;
int32_t SIMM_UppercaseAscii(int32_t value);
int32_t SIMM_CompareNames(const char *left, const char *right);
const SHEN_BYTE *SIMM_GetRoot(const void *buffer);
const SimmEntry *SIMM_FindEntry(const SHEN_BYTE *table, const char *name);
const SHEN_BYTE *SIMM_FindDirectory(const SHEN_BYTE *root, const char *path);
const SimmEntry *SIMM_ResolveFile(const SHEN_BYTE *root, const char *directory, const char *filename);
int32_t SIMM_GetEntrySize(const void *buffer, const char *directory, const char *filename, uint32_t *size);
const SHEN_BYTE *SIMM_GetEntryData(const void *buffer, const char *directory, const char *filename);


#endif
