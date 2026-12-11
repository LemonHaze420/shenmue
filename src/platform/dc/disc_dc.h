#if !defined(__cplusplus) && !defined(SHENMUE_PLATFORM_DC_DISC_HPP)
#define SHENMUE_PLATFORM_DC_DISC_HPP

#include "shenmue_dc.h"
#include "common/legacy_types_dc.h"
enum DiscFileFlag {
    DiscFileUnknown01 = 0x01,
    DiscFileInUse = 0x02,
    DiscFileMemory = 0x04,
    DiscFileReading = 0x08,
    DiscFileCompressed = 0x10,
    DiscFileBuffered = 0x20,
    DiscFileUnalignedStart = 0x40,
    DiscFileUnalignedEnd = 0x80,
    DiscFileFlag_EnumEnd
};

struct FileState {
    volatile uint32_t flags;
    uint32_t size;
    uint32_t remaining;
    void *handle;
    uint32_t pendingBytes;
    SHEN_BYTE *destination;
    SHEN_BYTE *sectorBuffer;
};

typedef char DiscFileStateSizeCheck[sizeof(FileState) == 0x1c ? 1 : -1];


extern FileState g_files[4];
extern int32_t g_discDirectoryError;
extern int32_t g_discFileResult;
extern int32_t g_simmCompressedFileActive;
FileState *Archive_GetNextUnusedFileState();
void CloseFile(FileState *file);
void RequestDiscRead(FileState *file, SHEN_BYTE *destination, uint32_t bytes);
void ProcessDiscFileReads();
void WaitForDiscCommand();
void WaitForDiscFileReads();


#endif
