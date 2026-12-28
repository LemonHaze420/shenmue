#include "s2/scene_data.hpp"

#if SHENMUE_IS_DC && SHENMUE_IS_S2
#include "platform/dc/am2_vector.hpp"
#include "s2/file_loader_dc.hpp"
#include "s2/hlib.hpp"
#include <string.h>
#endif

#if SHENMUE_IS_DC
#include "s2/scene_state_dc.hpp"
#define SHENMUE_SCENE_DIRECTORY "/SCENE"
#else
#include "s2/map_control.hpp"
#define SHENMUE_SCENE_DIRECTORY "SCENE"
#endif

#if SHENMUE_S2_GCC295
#include <stdio.h>
#include <string.h>
#define SHENMUE_PATH_DATA directory
#define SHENMUE_PATH_CAPACITY sizeof(directory)
#define SHENMUE_PATH_SNPRINTF(buffer, capacity, args...) ::sprintf(buffer, args)
#define SHENMUE_PATH_NULL 0
#else
#include <array>
#include <cstdio>
#define SHENMUE_PATH_DATA directory.data()
#define SHENMUE_PATH_CAPACITY directory.size()
#define SHENMUE_PATH_SNPRINTF std::snprintf
#define SHENMUE_PATH_NULL nullptr
#endif

namespace shenmue {
namespace s2 {

#if SHENMUE_IS_DC
std::int32_t g_actNumber __attribute__((section(".data.dc_scene_act"))) = 0;
#if SHENMUE_S2_GCC295
shen_name g_currentMap __attribute__((section(".data.dc_scene_area")));
#else
shen_name g_currentMap __attribute__((section(".data.dc_scene_area"))){};
#endif
std::int32_t g_entryPoint __attribute__((section(".data.dc_scene_entry"))) = 0;
#endif

#if SHENMUE_S2_GCC295
static char directory[0x40] = {};
#endif

// @verified - d
#if SHENMUE_S2_GCC295
const char *Filepath_Gen(FilepathGenMode::Type mode) {
#else
const char *Filepath_Gen(FilepathGenMode mode) {
#endif
#if SHENMUE_S2_GCC295
    shen_name area[2];
    switch (mode) {
    case FilepathGenMode::SceneDirectory:
        area[0] = g_currentMap;
        area[1] = 0;
        ::sprintf(directory, SHENMUE_SCENE_DIRECTORY "/%02d/%s", g_actNumber, reinterpret_cast<char *>(area));
        break;
    case FilepathGenMode::MiscDirectory:
        ::strcpy(directory, "MISC");
        break;
    case FilepathGenMode::SoundDirectory:
        ::sprintf(directory, SHENMUE_SCENE_DIRECTORY "/%02d/SOUND", g_actNumber);
        break;
    case FilepathGenMode::StreamDirectory:
        ::sprintf(directory, SHENMUE_SCENE_DIRECTORY "/%02d/STREAM", g_actNumber);
        break;
    case FilepathGenMode::SpriteDirectory:
        ::strcpy(directory, "SPRITE");
        break;
    case FilepathGenMode::ItemDirectory:
        ::strcpy(directory, "MODEL/ITEM");
        break;
    case FilepathGenMode::CharaDirectory:
        ::sprintf(directory, SHENMUE_SCENE_DIRECTORY "/%02d/MODEL/CHARA", g_actNumber);
        break;
    case FilepathGenMode::PackDirectory:
        ::sprintf(directory, SHENMUE_SCENE_DIRECTORY "/%02d/PACK", g_actNumber);
        break;
    default:
        return 0;
    }
    return directory;
#else
    static std::array<char, 0x40> directory{};
    const char *area = reinterpret_cast<const char *>(&g_currentMap.name);
    switch (mode) {
    case FilepathGenMode::SceneDirectory:
        SHENMUE_PATH_SNPRINTF(SHENMUE_PATH_DATA, SHENMUE_PATH_CAPACITY, SHENMUE_SCENE_DIRECTORY "/%02d/%.4s", g_actNumber, area);
        return SHENMUE_PATH_DATA;
    case FilepathGenMode::MiscDirectory:
        SHENMUE_PATH_SNPRINTF(SHENMUE_PATH_DATA, SHENMUE_PATH_CAPACITY, "MISC");
        return SHENMUE_PATH_DATA;
    case FilepathGenMode::SoundDirectory:
        SHENMUE_PATH_SNPRINTF(SHENMUE_PATH_DATA, SHENMUE_PATH_CAPACITY, SHENMUE_SCENE_DIRECTORY "/%02d/SOUND", g_actNumber);
        return SHENMUE_PATH_DATA;
    case FilepathGenMode::StreamDirectory:
        SHENMUE_PATH_SNPRINTF(SHENMUE_PATH_DATA, SHENMUE_PATH_CAPACITY, SHENMUE_SCENE_DIRECTORY "/%02d/STREAM", g_actNumber);
        return SHENMUE_PATH_DATA;
    case FilepathGenMode::SpriteDirectory:
        SHENMUE_PATH_SNPRINTF(SHENMUE_PATH_DATA, SHENMUE_PATH_CAPACITY, "SPRITE");
        return SHENMUE_PATH_DATA;
    case FilepathGenMode::ItemDirectory:
        SHENMUE_PATH_SNPRINTF(SHENMUE_PATH_DATA, SHENMUE_PATH_CAPACITY, "MODEL/ITEM");
        return SHENMUE_PATH_DATA;
    case FilepathGenMode::CharaDirectory:
        SHENMUE_PATH_SNPRINTF(SHENMUE_PATH_DATA, SHENMUE_PATH_CAPACITY, SHENMUE_SCENE_DIRECTORY "/%02d/MODEL/CHARA", g_actNumber);
        return SHENMUE_PATH_DATA;
    case FilepathGenMode::PackDirectory:
        SHENMUE_PATH_SNPRINTF(SHENMUE_PATH_DATA, SHENMUE_PATH_CAPACITY, SHENMUE_SCENE_DIRECTORY "/%02d/PACK", g_actNumber);
        return SHENMUE_PATH_DATA;
    }
    return SHENMUE_PATH_NULL;
#endif
}

#if defined(SHENMUE_TARGET_S2_DC_EU)
std::int32_t GetGameLanguage();

#if defined(__sh__) || defined(__SH4__)
static char spriteDirectory[12] = {};
#endif

const char *GetLocalizedSpriteDirectory() {
#if !defined(__sh__) && !defined(__SH4__)
    char *const spriteDirectory = directory;
#endif
    switch (GetGameLanguage()) {
    case 1:
        ::sprintf(spriteDirectory, "GERMAN");
        break;
    case 2:
        ::sprintf(spriteDirectory, "FRENCH");
        break;
    case 3:
        ::sprintf(spriteDirectory, "SPANISH");
        break;
    default:
        ::sprintf(spriteDirectory, "SPRITE");
        break;
    }
    return spriteDirectory;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
namespace {
const char legacyModelExtension[] = ".MT5";
const char convertedModelExtension[] = ".MT7";
} // namespace

// @verified - d
std::int32_t shenLoadFile(const char *directory, const char *filename, void *destination, std::uint32_t size) {
    char normalized[16];
    ::strcpy(normalized, filename);
    if (char *const extension = ::strstr(normalized, legacyModelExtension))
        ::memcpy(extension, convertedModelExtension, 5);
    FileState *const file = Archive_GetNextUnusedFileState();
    if (!file || !OpenFile(file, directory, normalized))
        return 0;
    CopyFileToHLibMemory(file, destination, size);
    FileStatAndProcessIfExists(file);
    CloseFile(file);
    return 1;
}

// @verified - d
void *shenLoadFile(const char *directory, const char *filename, shen_name allocationName) {
    char normalized[16];
    void *memory = 0;
    ::strcpy(normalized, filename);
    if (char *const extension = ::strstr(normalized, legacyModelExtension))
        ::memcpy(extension, convertedModelExtension, 5);
    const std::uint32_t size = shenOpenFile(directory, normalized);
    if (size && (memory = HLib::AllocateTaskData(size, allocationName)) != 0) {
        FileState *const file = Archive_GetNextUnusedFileState();
        if (!file || !OpenFile(file, directory, normalized)) {
            HLib::FreeTaskData(memory);
            return 0;
        } else {
            CopyFileToHLibMemory(file, memory, size);
            FileStatAndProcessIfExists(file);
            CloseFile(file);
        }
    }
    return memory;
}

// @verified - d
void *ReadFile(const char *directory, const char *filename, shen_name allocationName) {
    char normalized[16];
    ::strcpy(normalized, filename);
    if (char *const extension = ::strstr(normalized, legacyModelExtension))
        ::memcpy(extension, convertedModelExtension, 5);
    const std::uint32_t size = shenOpenFile(directory, normalized);
    if (!size)
        return 0;
    void *const memory = HLib::AllocateStaticOrDynamicBlock(size, allocationName);
    if (!memory)
        return 0;
    if (!shenLoadFile(directory, normalized, memory, size)) {
        HLib::FreeTaskData(memory);
        return 0;
    }
    return memory;
}

void *shenLoadCompressedFile(const char *directory, const char *filename, shen_name allocationName) {
    char normalized[16];
    ::strcpy(normalized, filename);
    if (char *const extension = ::strstr(normalized, legacyModelExtension))
        ::memcpy(extension, convertedModelExtension, 5);
    const std::uint32_t size = shenOpenFile(directory, normalized);
    void *const compressed = HLib::AllocateStaticOrDynamicBlock(size, allocationName);
    if (compressed) {
        void *const scratch = HLib::AllocateStaticOrDynamicBlock(0x4000, COMPRESSED_FILE_WORK);
        if (scratch) {
            std::byte *const scratchEnd = static_cast<std::byte *>(scratch) + 0x4000;
            if (shenLoadFile(directory, normalized, compressed, size)) {
                const std::uint32_t outputBytes = am2ReadUnalignedLe32(compressed, static_cast<std::int32_t>(size));
                if (outputBytes != 0) {
                    void *const output = HLib::AllocateTaskData(outputBytes, allocationName);
                    if (output) {
                        am2Inflate(compressed, output, scratch, scratchEnd, outputBytes);
                        HLib::FreeTaskData(compressed);
                        HLib::FreeTaskData(scratch);
                        return output;
                    }
                }
            }
            HLib::FreeTaskData(scratch);
        }
        HLib::FreeTaskData(compressed);
    }
    return 0;
}
#endif

} // namespace s2
} // namespace shenmue

#undef SHENMUE_SCENE_DIRECTORY

#undef SHENMUE_PATH_DATA
#undef SHENMUE_PATH_CAPACITY
#undef SHENMUE_PATH_SNPRINTF
#undef SHENMUE_PATH_NULL
