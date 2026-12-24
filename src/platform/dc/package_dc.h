#if !defined(__cplusplus) && !defined(SHENMUE_PLATFORM_DC_PACKAGE_HPP)
#define SHENMUE_PLATFORM_DC_PACKAGE_HPP
#include "shenmue_dc.h"
#if SHENMUE_IS_DC && (SHENMUE_IS_S1 || SHENMUE_IS_S2)
#include "common/legacy_types_dc.h"
#pragma pack(push, 1)
struct PakDirectory {
    uint32_t tag;
    uint32_t size;
    int32_t entryCount;
    uint32_t entriesOffset;
};

struct PakDirectoryEntry {
    char name[8];
    uint32_t tag;
    uint32_t dataOffset;
    uint32_t auxiliary;
};

#pragma pack(pop)
typedef char PakDirectorySizeCheck[sizeof(PakDirectory) == 0x10 ? 1 : -1];
typedef char PakDirectoryEntrySizeCheck[sizeof(PakDirectoryEntry) == 0x14 ? 1 : -1];
int32_t PACK_FindNamedEntry(PakDirectory *directory, const char *filename);
#endif

#endif
