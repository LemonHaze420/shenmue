#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/file_loader_dc.h"
#include "s1/hlib_dc.h"
#include "platform/dc/sdk_dc.h"

#include <sg_gd.h>
#include <string.h>

void ResetDiscFileSystem() {
}

#if SHENMUE_IS_DEMO
#define g_simmStartupData (*(SHEN_BYTE (*)[kSimmStartupBytes])0x0cd00000)
SHEN_ARRAY(SHEN_CONST void *, 2, g_simmRoots) = {(&g_simmStartupData[0]), nullptr};
#else
SHEN_ARRAY(SHEN_CONST void *, 2, g_simmRoots) = {((SHEN_CONST void *)(0x0d000000)), nullptr};
#endif
int32_t g_simmCompressedFileActive = 0;
int32_t g_simmError = 0;
bool g_skipArchiveReadWait = false;
int32_t g_discFileResult = 0;
int32_t g_discDirectoryError = 0;
SHEN_ARRAY(DiscFileLocation, kDiscFileLocationCount, g_discFileLocations) = SHEN_ZERO;
    int32_t
    gdFsSearchName(const char *filename, GDFS_DIRREC directory, int32_t mode);

void decompress(void *, void *, int32_t, int32_t, uint32_t, int32_t, uint32_t);
void CheckDiscTray();
    uint32_t shenmue_dc_loader_sentinel;

#if SHENMUE_IS_S1
uint32_t GetDiscFileReadBytes(const FileState *file) {
    return file->size - file->remaining;
}

uint32_t GetDiscFileSize(const FileState *file) {
    return file->size;
}
#endif

#pragma section ALIGN32
static SHEN_BYTE g_discSectorBuffers[4][GDD_FS_SCTSIZE] = SHEN_ZERO;
#if SHENMUE_IS_DEMO
static SHEN_BYTE g_discDirectoryStorage[GDFS_DIRREC_SIZE(512)] = SHEN_ZERO;
static SHEN_BYTE g_discDirectoryCacheStorage[GDFS_DIRREC_SIZE(512)] = SHEN_ZERO;
#else
static SHEN_BYTE g_discDirectoryStorage[GDFS_DIRREC_SIZE(300)] = SHEN_ZERO;
static SHEN_BYTE g_discDirectoryCacheStorage[GDFS_DIRREC_SIZE(300)] = SHEN_ZERO;
#endif
static SHEN_BYTE g_discWork[GDFS_WORK_SIZE(12)] = SHEN_ZERO;
#pragma section
#if !SHENMUE_IS_DEMO
static SHEN_ARRAY(DiscDirectoryCache *, 16, g_discDirectoryCaches) = SHEN_ZERO;
static GDFS_DIRREC g_defaultDiscDirectory = nullptr;
static char g_discChangedDirectoryPath[128] = SHEN_ZERO;
#endif
static GDFS_DIRREC g_discDirectory = nullptr;
static char g_discDirectoryPath[128] = SHEN_ZERO;

static const GDFS_DIRREC_ENT *FindDiscFile(const char *directory, const char *filename) {
    char name[20];
    uint32_t index;
    int32_t entry;
    if (!SelectDiscDirectory(directory, 0))
        return nullptr;

    index = 0;
    while (filename[index]) {
        name[index] = ((char)(SIMM_UppercaseAscii(filename[index])));
        ++index;
    }
    name[index] = 0;
    for (entry = 0; entry < g_discDirectory->dir_num; ++entry) {
        const GDFS_DIRREC_ENT *const file = ((const GDFS_DIRREC_ENT *)(g_discDirectory->dirrec_tbl)) + entry;
        if (!SIMM_CompareNames(((const char *)(file->fname)), name))
            return file;
    }
    return nullptr;
}

static void NormalizeDiscFilename(char *destination, const char *filename) {
    char *extension;
    strcpy(destination, filename);
    extension = strstr(destination, ".MT3");
    if (extension)
        strcpy(extension, ".MT5");
}

#if SHENMUE_IS_S1
static void ResetDiscDirectoryCaches() {
    int32_t index;
    for (index = 0; index < 16; ++index)
        g_discDirectoryCaches[index] = nullptr;
}
#endif

void InitializeDiscFileSystem() {
    int32_t attempts;
    uint32_t index;
#if SHENMUE_IS_DEMO
    g_simmRoots[0] = (&g_simmStartupData[0]);
    *((uint32_t *)((&g_simmStartupData[0]))) = 0;
    g_simmRoots[1] = shenmue_dc_loader_sentinel ? ((const void *)(0x0d000000)) : nullptr;
#endif
    attempts = 8;
    do {
#if SHENMUE_IS_S1
        g_discFileResult = gdFsInitOvl(12, g_discWork, 300, g_discDirectoryStorage);
#else
        g_discFileResult = gdFsInit(12, g_discWork, SHENMUE_IS_DEMO ? 512 : 300, g_discDirectoryStorage);
#endif
        if (g_discFileResult == GDD_ERR_TRAYOPEND || g_discFileResult == GDD_ERR_UNITATTENT)
            syBtExit();
        else if (!g_discFileResult)
            break;
    } while (--attempts > 0);
    if (!attempts)
        syBtExit();
    for (index = 0; index < (sizeof(g_files) / sizeof((g_files)[0])); ++index) {
        g_files[index].flags = 0;
        g_files[index].sectorBuffer = g_discSectorBuffers[index];
    }
    g_discDirectory = gdFsCreateDirhn(g_discDirectoryCacheStorage, SHENMUE_IS_DEMO ? 512 : 300);
#if SHENMUE_IS_S1
    g_defaultDiscDirectory = g_discDirectory;
    ResetDiscDirectoryCaches();
    CloseAllFiles();
#else
    g_discDirectoryPath[0] = 0;
    {
    size_t arrayIndex0;
    for (arrayIndex0 = 0; arrayIndex0 < sizeof(g_files) / sizeof(g_files[0]); ++arrayIndex0) {
        FileState *file = &g_files[arrayIndex0];

        if ((*file).flags)
            CloseFile(&(*file));
    
    }
}
    g_simmCompressedFileActive = 0;
#endif
}

void CloseAllFiles() {
    int32_t index;
    g_discFileResult = 0;
    for (index = 0; index < (sizeof(g_files) / sizeof((g_files)[0])); ++index) {
        if (g_files[index].flags)
            CloseFile(&g_files[index]);
    }
    g_simmCompressedFileActive = 0;
#if SHENMUE_IS_S1
    g_discChangedDirectoryPath[0] = 0;
    g_discDirectoryPath[0] = 0;
    g_discFileLocations[0].kind = 0;
    for (index = 0; index < (sizeof(g_discDirectoryCaches) / sizeof((g_discDirectoryCaches)[0])); ++index) {
        if (g_discDirectoryCaches[index] && g_discDirectoryCaches[index]->references) {
            HLib_FreeTaskDataDefault(((TaskData *)(g_discDirectoryCaches[index])));
            g_discDirectoryCaches[index] = nullptr;
        }
    }
#endif
    g_discDirectoryError = 0;
}

static void NormalizeDiscDirectory(const char *path, char *output) {
    *output++ = '/';
    if (path) {
        while (*path) {
            if (*path == '/') {
                ++path;
            } else {
                while (*path && *path != '/')
                    *output++ = ((char)(SIMM_UppercaseAscii(*path++)));
                if (!*path || (*path == '/' && !path[1]))
                    break;
                *output++ = '/';
            }
        }
    }
    *output = 0;
}

DiscFileLocation *FindDiscFileLocation(const char *directory, const char *filename) {
    int32_t length;
    DiscFileLocation *location;
    int32_t index;
    int32_t type;
    size_t rootIndex;
    uint32_t size;
    char name[16];
    char path[128];
    strcpy(path, directory);
    length = 0;
    while (path[length])
        ++length;
    if (length && path[length - 1] == '/')
        path[length - 1] = 0;
    location = (&g_discFileLocations[0]);
    for (index = 0; index < kDiscFileLocationCount; ++index) {
        if (!location->kind)
            break;
        ++location;
    }
    index = 0;
    while (filename[index]) {
        name[index] = ((char)(SIMM_UppercaseAscii(filename[index])));
        ++index;
    }
    name[index] = 0;
#if SHENMUE_IS_S1
    if (shenmue_dc_loader_sentinel == 1)
#endif
        for (rootIndex = 0; rootIndex < (sizeof(g_simmRoots) / sizeof((g_simmRoots)[0])); ++rootIndex) {
            if (g_simmRoots[rootIndex]) {
                type = SIMM_GetEntrySize(g_simmRoots[rootIndex], path, name, &size);
                if (type == 2) {
                    location->kind = 3;
                    location->sectorOrCompression = 0;
                    location->source.memoryData = SIMM_GetEntryData(g_simmRoots[rootIndex], path, name);
                    location->memorySize = size;
                    strcpy(location->filename, name);
                    return location;
                } else if (type == 3) {
                    location->kind = 3;
                    location->sectorOrCompression = 1;
                    location->source.memoryData = SIMM_GetEntryData(g_simmRoots[rootIndex], path, name);
                    location->memorySize = size;
                    strcpy(location->filename, name);
                    return location;
                }
            }
        }
    if (SelectDiscDirectory(path, 0)) {
        const GDFS_DIRREC_ENT *const entries = ((const GDFS_DIRREC_ENT *)(g_discDirectory->dirrec_tbl));
        const int32_t file = gdFsSearchName(name, g_discDirectory, 0);
        if (!file) {
            SelectDiscDirectory(path, 1);
            return nullptr;
        }
        location->sectorOrCompression = ((uint32_t)(entries[file - 1].fad)) + 150U;
        location->source.fileSize = ((uint32_t)(entries[file - 1].fsize));
        strcpy(location->filename, name);
        location->kind = 1;
        return location;
    }
    return nullptr;
}

#if SHENMUE_IS_S1
char g_discOpenFilename[20];

int32_t OpenDiscFileLocation(FileState *file, DiscFileLocation *location, uint32_t sector, uint32_t limit) {
    uint32_t size;
    if (shenmue_dc_loader_sentinel == 1 && (location->kind & 2U)) {
        size = location->memorySize - sector * 2048U;
        if (limit < size)
            size = limit;
        if (location->sectorOrCompression) {
            g_simmCompressedFileActive = 1;
            file->flags |= DiscFileInUse | DiscFileMemory | DiscFileCompressed;
            file->size = size;
            file->remaining = size;
            decompress(((SHEN_BYTE *)(location->source.memoryData)), ((SHEN_BYTE *)(0x0dc04000)), 0x0dc00000, 0x0dc04000, location->memorySize + 4U, 0, 0);
            file->handle = ((SHEN_BYTE *)(0x0dc04000)) + sector * 2048U;
        } else {
            file->flags |= DiscFileInUse | DiscFileMemory;
            file->size = size;
            file->remaining = size;
            file->handle = ((SHEN_BYTE *)(location->source.memoryData)) + sector * 2048U;
        }
    } else {
        size = location->source.fileSize - sector * 2048U;
        if (limit < size)
            size = limit;
        file->handle = gdFsOpen(location->filename, g_discDirectory);
        if (!file->handle) {
            for (;;) {
                const int32_t status = gdFsGetDrvStat();
                if (status == 6)
                    syBtExit();
                if (status == 2)
                    break;
                gdFsOpen(location->filename, g_discDirectory);
            }
        }
        file->flags |= DiscFileInUse;
        file->size = size;
        file->remaining = size;
    }
    return 1;
}
#endif

int32_t PrepareDirectoryPathForFile(FileState *file, const char *directory, const char *filename) {
    DiscFileLocation *location;
    int32_t result;
    WaitForDiscFileReads();
#if SHENMUE_IS_S1
    strcpy(g_discOpenFilename, filename);
    location = FindDiscFileLocation(directory, filename);
    if (!location)
        return 0;
    result = OpenDiscFileLocation(file, location, 0, 0xffffffffU);
    location->kind = 0;
    return result;
#else
    {
    size_t arrayIndex1;
    for (arrayIndex1 = 0; arrayIndex1 < sizeof(g_simmRoots) / sizeof(g_simmRoots[0]); ++arrayIndex1) {
        const void *const root = g_simmRoots[arrayIndex1];

        uint32_t size;
        const int32_t type = root ? SIMM_GetEntrySize(root, directory, filename, &size) : 0;
        if (!type)
            continue;
        {
const SHEN_BYTE *source = SIMM_GetEntryData(root, directory, filename);
        file->flags |= DiscFileInUse | DiscFileMemory;
        file->size = size;
        file->remaining = size;
        if (type == 3) {
            g_simmCompressedFileActive = 1;
            file->flags |= DiscFileCompressed;
            {
const SimmEntry *const entry = SIMM_ResolveFile(SIMM_GetRoot(root), directory, filename);
            SHEN_BYTE *const output = ((SHEN_BYTE *)(0x0dc04000));
            decompress(((SHEN_BYTE *)(source)), output, 0, 0, size, 0, entry->size);
            source = output;
        
}
}
        file->handle = ((SHEN_BYTE *)(source));
        return 1;
    
    
}
}
}
    {
const GDFS_DIRREC_ENT *const entry = FindDiscFile(directory, filename);
    if (!entry)
        return 0;
    file->handle = gdFsOpen(((const char *)(entry->fname)), g_discDirectory);
    if (!file->handle) {
        while (gdFsGetDrvStat() != 2) {
            CheckDiscTray();
            gdFsOpen(((const char *)(entry->fname)), g_discDirectory);
        }
    }
    file->flags |= DiscFileInUse;
    file->size = entry->fsize;
    file->remaining = entry->fsize;
    return 1;
#endif

#if SHENMUE_IS_S1
#else
}
#endif
}

void CopyMemoryFileData(void *destination, const SHEN_BYTE *source, uint32_t offset, uint32_t bytes, FileState *file) {
    memcpy(destination, source + offset, bytes);
    file->flags &= ~DiscFileReading;
}

uint32_t OpenFile(FileState *file, void *destination, int32_t requested) {
    uint32_t offset;
    uint32_t pending;
    WaitForDiscFileReads();
    if (((uint32_t)(requested)) > file->remaining)
        requested = ((int32_t)(file->remaining));
    if (!requested)
        return 0;
    file->flags |= DiscFileReading;
    if (file->flags & (DiscFileUnknown01 | DiscFileMemory)) {
        CopyMemoryFileData(destination, ((const SHEN_BYTE *)(file->handle)), file->size - file->remaining, ((uint32_t)(requested)), file);
        file->remaining -= ((uint32_t)(requested));
        return ((uint32_t)(requested));
    }
    offset = (file->size - file->remaining) & 0x7ff;
    pending = ((uint32_t)(requested));
    if (offset)
        file->flags |= DiscFileUnalignedStart;
    if ((((uint32_t)(requested)) + offset) & 0x7ff)
        file->flags |= DiscFileUnalignedEnd;
    if (file->flags & DiscFileBuffered) {
        uint32_t copied = 0x800 - offset;
        if (copied > pending)
            copied = pending;
        else {
            file->flags &= ~DiscFileBuffered;
            file->flags &= ~DiscFileUnalignedStart;
        }
        memcpy(destination, file->sectorBuffer + offset, copied);
        pending -= copied;
        destination = ((SHEN_BYTE *)(destination)) + copied;
    }
    file->remaining -= ((uint32_t)(requested));
    if (!pending) {
        file->flags &= ~DiscFileReading;
        file->flags &= ~DiscFileUnalignedStart;
        file->flags &= ~DiscFileUnalignedEnd;
    } else {
        RequestDiscRead(file, destination, pending);
        if (g_discDirectoryError)
            file->flags &= ~DiscFileReading;
    }
    return ((uint32_t)(requested));
}

void FileStatAndProcessIfExists(FileState *file) {
    while (file->flags & DiscFileReading)
        ProcessDiscFileReads();
}

int32_t IsDiscReadComplete(const FileState *file) {
    return (file->flags & DiscFileReading) ? 0 : 1;
}

uint32_t shenOpenFile(const char *directory, const char *filename) {
    const GDFS_DIRREC_ENT *entry;
    size_t rootIndex;
    for (rootIndex = 0; rootIndex < (sizeof(g_simmRoots) / sizeof((g_simmRoots)[0])); ++rootIndex) {
        const void *const root = g_simmRoots[rootIndex];
        uint32_t size;
#if SHENMUE_IS_S1
        if (shenmue_dc_loader_sentinel != 1)
            break;
#endif

        if (root && SIMM_GetEntrySize(root, directory, filename, &size))
            return size;
    }
    entry = FindDiscFile(directory, filename);
    return entry ? entry->fsize : 0;
}

#if SHENMUE_IS_DEMO
void SHEN_NoOp_2() {
}
#endif

#if SHENMUE_IS_DEMO
void SHEN_NoOp_3() {
}
#endif

#if SHENMUE_IS_DEMO
void SHEN_NoOp_4() {
}
#endif

#if SHENMUE_IS_S1
void *FileLoader_LookupResidentFile(int32_t mode, int32_t index, const char *directory, const char *filename, uint32_t tag) {
    return nullptr;
}

#if SHENMUE_IS_S1
int32_t FileLoader_ReturnZero_0() {
    return 0;
}
#endif

#endif
int32_t shenLoadFile(const char *directory, const char *filename, void *destination, int32_t size) {
#if SHENMUE_IS_S1
    char normalized[16];
    char *name;
    char *extension;
    FileState *const file = Archive_GetNextUnusedFileState();
    if (!file)
        return 0;
    name = normalized;
    strcpy(name, filename);
    extension = strstr(name, ".MT3");
    if (extension)
        strcpy(extension, ".MT5");
    if (FileLoader_LookupResidentFile(((int32_t)(destination)), size, directory, filename, 0xd24e494cU))
        return 1;
    if (!PrepareDirectoryPathForFile(file, directory, name))
        return 0;
#else
    char normalized[20];
    FileState *const file = Archive_GetNextUnusedFileState();
    if (!file)
        return 0;

    NormalizeDiscFilename(normalized, filename);
    if (!PrepareDirectoryPathForFile(file, directory, normalized))
        return 0;
#endif
    OpenFile(file, destination, size);
    FileStatAndProcessIfExists(file);
    CloseFile(file);
    return 1;
}

#if SHENMUE_IS_S1
void *ReadFile(const char *directory, const char *filename, int32_t token) {
    void *data;
    FileState *file;
    uint32_t size;
    char normalized[16];
    data = FileLoader_LookupResidentFile(0, -1, directory, filename, 0x524e494cU);
    if (data)
        return data;
    size = ((uint32_t)(shenOpenFile(directory, filename)));
    if (!size)
        return data;
    data = HLib_AllocHeapMemBlock(size, token);
    if (!data)
        return data;
    file = Archive_GetNextUnusedFileState();
    if (file) {
        NormalizeDiscFilename(normalized, filename);
        if (PrepareDirectoryPathForFile(file, directory, normalized)) {
            OpenFile(file, data, size);
            FileStatAndProcessIfExists(file);
            CloseFile(file);
            return data;
        }
    }
    HLib_FreeTaskDataDefault(((TaskData *)(data)));
    return nullptr;
}
#else
void *ReadFile(const char *directory, const char *filename, int32_t token) {
    void *data;
    FileState *file;
    uint32_t size;
    char normalized[20];
    NormalizeDiscFilename(normalized, filename);
    size = ((uint32_t)(shenOpenFile(directory, normalized)));
    if (!size)
        return nullptr;
    data = HLib_AllocHeapMemBlock(size, token);
    if (!data)
        return nullptr;
    file = Archive_GetNextUnusedFileState();
    if (file && PrepareDirectoryPathForFile(file, directory, normalized)) {
        OpenFile(file, data, size);
        FileStatAndProcessIfExists(file);
        CloseFile(file);
        return data;
    }
    HLib_FreeTaskDataDefault(((TaskData *)(data)));
    return nullptr;
}
#endif

void *ReadLooseFile(const char *directory, const char *filename, int32_t token) {
    void *data;
    const uint32_t bytes = ((uint32_t)(shenOpenFile(directory, filename)));
    if (!bytes)
        return nullptr;
    data = HLib_AllocMemBlock(bytes, token);
    if (!data)
        return nullptr;
    if (shenLoadFile(directory, filename, data, bytes))
        return data;
    HLib_FreeTaskDataDefault(((TaskData *)(data)));
    return nullptr;
}

#if SHENMUE_IS_DEMO

int32_t SelectDiscDirectory(const char *directory, int32_t mode) {
    char normalized[260];
    WaitForDiscFileReads();

    NormalizeDiscDirectory(directory, normalized);
    if (!mode) {
        if (!strcmp(g_discDirectoryPath, normalized))
            return 1;
        strcpy(g_discDirectoryPath, normalized);
        if (!gdFsLoadDir(g_discDirectoryPath, g_discDirectory)) {
            if (!gdFsSetDir(g_discDirectory))
                return 1;
            g_discDirectoryError = 1;
            return 0;
        }
        for (;;) {
            const int32_t status = gdFsGetDrvStat();
            if (status == 6)
                CheckDiscTray();
            if (status == 2)
                break;
            gdFsLoadDir(g_discDirectoryPath, g_discDirectory);
        }
    } else {
        if (!gdFsChangeDir(normalized))
            return 1;
        for (;;) {
            const int32_t status = gdFsGetDrvStat();
            if (status == 6)
                CheckDiscTray();
            if (status == 2)
                break;
            gdFsChangeDir(normalized);
        }
    }
    gdFsGetDrvStat();
    g_discDirectoryError = 1;
    return 0;
}
#else

int32_t LookupDirectoryEntry(const char *path, int32_t persistent, int32_t allocateFromEnd) {
    int32_t slot;
    int32_t capacityIndex;
    int32_t result;
    char normalized[64];
    NormalizeDiscDirectory(path, normalized);
    for (slot = 0; slot < (int32_t)(sizeof(g_discDirectoryCaches) / sizeof((g_discDirectoryCaches)[0])); ++slot) {
        DiscDirectoryCache *const cache = g_discDirectoryCaches[slot];
        if (cache && !SIMM_CompareNames(cache->path, normalized)) {
            if (g_discDirectoryCaches[slot]->references < 1)
                return 1;
            if (persistent) {
                g_discDirectoryCaches[slot]->references = 0;
                HLib_KeepMemBlockOnReset(g_discDirectoryCaches[slot]);
            } else
                ++g_discDirectoryCaches[slot]->references;
            return 1;
        }
        if (!g_discDirectoryCaches[slot])
            break;
    }
    if (slot >= (int32_t)(sizeof(g_discDirectoryCaches) / sizeof((g_discDirectoryCaches)[0])))
        return 0;
    capacityIndex = 0;
    do {
        int32_t attempts;
        const int32_t capacity = kDiscDirectoryCapacities[capacityIndex];
        DiscDirectoryCache *const cache = ((DiscDirectoryCache *)(allocateFromEnd ? HLib_AllocMemBlock(capacity * 0x2c + sizeof(DiscDirectoryCache), SHEN_NAME_VALUE(TASK_PDIR)) :
                                                                                    HLib_AllocHeapMemBlock(capacity * 0x2c + sizeof(DiscDirectoryCache), SHEN_NAME_VALUE(TASK_PDIR))));
        if (!cache)
            return 0;
        g_discDirectoryCaches[slot] = cache;
        cache->work = cache->directoryHeader;
        strcpy(cache->path, normalized);
        if (persistent) {
            cache->references = 0;
            HLib_KeepMemBlockOnReset(cache);
        } else
            cache->references = 1;
        WaitForDiscFileReads();
        cache->directory = gdFsCreateDirhn(cache->work, capacity);
        attempts = 3;
        g_discDirectoryError = 0;
        do {
            result = gdFsLoadDir(cache->path, ((GDFS_DIRREC)(cache->directory)));
            if ((result == -8 || result == -11 || (result == -12 && capacity == 300)) && attempts-- < 1) {
                cache->directory = nullptr;
                g_discDirectoryError = 1;
                return 0;
            }
            if (result && result != -12)
                WaitForDiscCommand();
        } while (result && result != -12);
        if (result) {
            HLib_FreeTaskDataDefault(((TaskData *)(cache)));
            ++capacityIndex;
        }
    } while (result);
    return 1;
}

int32_t SelectDiscDirectory(const char *directory, int32_t mode) {
    char normalized[260];
    int32_t attempts;
    size_t cacheIndex;
    WaitForDiscFileReads();

    NormalizeDiscDirectory(directory, normalized);
    if (!mode) {
        if (!strcmp(g_discDirectoryPath, normalized)) {
            g_discDirectory = g_defaultDiscDirectory;
            return 1;
        }
        g_discDirectoryError = 0;
        for (cacheIndex = 0; cacheIndex < (sizeof(g_discDirectoryCaches) / sizeof((g_discDirectoryCaches)[0])); ++cacheIndex) {
            DiscDirectoryCache *const cache = g_discDirectoryCaches[cacheIndex];
            if (cache && cache->directory && !strcmp(cache->path, normalized)) {
                if (!gdFsSetDir(((GDFS_DIRREC)(cache->directory)))) {
                    g_discDirectory = ((GDFS_DIRREC)(cache->directory));
                    return 1;
                }
                g_discDirectoryError = 1;
                return 0;
            }
        }
    } else if (!strcmp(g_discChangedDirectoryPath, normalized)) {
        return 1;
    }
    attempts = 3;
    g_discDirectoryError = 0;
    for (;;) {
        const int32_t result = mode ? gdFsChangeDir(normalized) : gdFsLoadDir(normalized, g_defaultDiscDirectory);
        if ((result == -8 || result == -11 || result == -12) && attempts < 1) {
            g_discDirectoryError = 1;
            return 0;
        }
        --attempts;
        if (!result)
            break;
        WaitForDiscCommand();
    }
    if (mode) {
        strcpy(g_discChangedDirectoryPath, normalized);
    } else {
        if (gdFsSetDir(g_defaultDiscDirectory)) {
            g_discDirectoryError = 1;
            return 0;
        }
        g_discDirectory = g_defaultDiscDirectory;
        strcpy(g_discDirectoryPath, normalized);
    }
    return 1;
}
#endif

#if SHENMUE_IS_DEMO
void SIMM_LoadStartupData() {
    uint32_t size;
    memset((&g_simmStartupData[0]), 0, (sizeof(g_simmStartupData) / sizeof((g_simmStartupData)[0])));
    size = ((uint32_t)(shenOpenFile("scene/80", "SIMMDATA.BIN")));
    shenLoadFile("scene/80", "SIMMDATA.BIN", (&g_simmStartupData[0]), size);
}
#endif

void SCEN_PrepareCharacterArgumentNullsub(const uint32_t *unused) {
}

#if SHENMUE_IS_S1
void SCEN_NoOp_0() {
}
#endif

int32_t SCEN_ReturnZero_0() {
    return 0;
}

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void SCEN_NoOp_1() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
int32_t SCEN_ReturnZero_1() {
    return 0;
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
int32_t SCEN_ReturnZero_2() {
    return 0;
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
int32_t SCEN_ReturnZero_3() {
    return 0;
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void SCEN_NoOp_2() {
}
#endif
#endif

#if (SHENMUE_IS_DEMO || (SHENMUE_IS_DC && SHENMUE_IS_S1)) && (SHENMUE_IS_S1)
const int32_t kDiscDirectoryCapacities[] = {100, 138, 210, 254, 300};

#endif
