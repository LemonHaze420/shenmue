#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
#include "s1/startup_assets_dc.h"

void *FileLoader_LookupResidentFile(int32_t mode, int32_t index, const char *directory, const char *filename, uint32_t tag);

void ReadDiscNumber() {
    int32_t *data = ReadFile("", "DISCNUM.BIN", SHEN_NAME4('D', 'I', 'S', 'C'));
    g_actNumber = *data;
    HLib_FreeTaskDataDefault(((TaskData *)(data)));
}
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
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
        char *extension;
        strcpy(normalized, filename);
        extension = strstr(normalized, ".MT3");
        if (extension)
            strcpy(extension, ".MT5");
#else
        NormalizeDiscFilename(normalized, filename);
#endif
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
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    int32_t loaded;
#endif
    const uint32_t bytes = ((uint32_t)(shenOpenFile(directory, filename)));
    if (!bytes)
        return nullptr;
    data = HLib_AllocMemBlock(bytes, token);
    if (!data)
        return nullptr;
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    loaded = shenLoadFile(directory, filename, data, bytes);
    if (loaded)
#else
    if (shenLoadFile(directory, filename, data, bytes))
#endif
        return data;
    HLib_FreeTaskDataDefault(((TaskData *)(data)));
    return nullptr;
}
