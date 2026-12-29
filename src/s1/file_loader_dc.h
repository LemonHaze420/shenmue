#if !defined(__cplusplus) && !defined(SHENMUE_S1_FILE_LOADER_HPP)
#define SHENMUE_S1_FILE_LOADER_HPP
#include "s1/file_state_dc.h"
#include "shenmue_dc.h"
#include "platform/dc/simm_dc.h"
#include "common/types_dc.h"

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

extern bool g_skipArchiveReadWait;

#if SHENMUE_IS_DEMO || (SHENMUE_IS_DC && SHENMUE_IS_S1)

enum { kSimmStartupBytes = 0x190000 };
#if SHENMUE_IS_DEMO
extern SHEN_BYTE g_simmStartupData[kSimmStartupBytes];
void SIMM_LoadStartupData();
#endif
extern SHEN_ARRAY(SHEN_CONST void *, 2, g_simmRoots);
void CloseAllFiles();
int32_t SelectDiscDirectory(const char *directory, int32_t mode SHEN_DEFAULT(0));
int32_t ReselectDiscDirectory(const char *directory);

struct DiscFileLocation {
    uint32_t kind;
    uint32_t sectorOrCompression;
    union {
        uint32_t fileSize;
        const SHEN_BYTE *memoryData;
    } source;
    uint32_t memorySize;
    char filename[28];
};



enum { kDiscFileLocationCount = 1 };
extern SHEN_ARRAY(DiscFileLocation, kDiscFileLocationCount, g_discFileLocations);
DiscFileLocation *FindDiscFileLocation(const char *directory, const char *filename);
int32_t IsDiscReadComplete(const FileState *file);
#if SHENMUE_IS_S1
struct DiscDirectoryCache {
    void *work;
    char path[64];
    void *directory;
    int32_t references;
    SHEN_BYTE directoryHeader[16];
};



#define TASK_PDIR ((shen_name)(SHEN_NAME4('P', 'D', 'I', 'R')))
extern const int32_t kDiscDirectoryCapacities[5];
int32_t LookupDirectoryEntry(const char *path, int32_t persistent, int32_t allocateFromEnd);
uint32_t GetDiscFileReadBytes(const FileState *file);
uint32_t GetDiscFileSize(const FileState *file);
#endif
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#define TASK_GZIP ((shen_name)(SHEN_NAME4('G', 'Z', 'I', 'P')))
void *LoadGzippedSpriteIntoHeapMem(const char *directory, const char *filename, shen_name token);
#endif

uint32_t OpenFileInternal(const char *path);
uint32_t OpenFile(FileState *file, void *destination, int32_t size);
void FileStatAndProcessIfExists(FileState *file);
uint32_t shenOpenFile(const char *directory, const char *filename);
int32_t PrepareDirectoryPathForFile(FileState *file, const char *directory, const char *filename);
int32_t shenLoadFile(const char *directory, const char *filename, void *destination, int32_t size);
void *ReadFile(const char *directory, const char *filename, int32_t token);
#if SHENMUE_IS_DC && SHENMUE_IS_S1
void *UI_LoadFile(const char *directory, const char *filename, int32_t token, uint32_t textureBytes);
int32_t UI_FileExceedsMemory(uint32_t textureBytes, uint32_t fileBytes);
#endif
#if SHENMUE_IS_DEMO || SHENMUE_IS_PASSPORT || (SHENMUE_IS_DC && SHENMUE_IS_S1)
void *ReadLooseFile(const char *directory, const char *filename, int32_t token);
#endif

#endif
