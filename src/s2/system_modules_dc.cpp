#if SHENMUE_DC_HOST
extern "C" __attribute__((noreturn)) void s2_host_reject_sh4_module(const char *);
#endif
#include "s2/system_modules_dc.hpp"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "s2/frame_dc.hpp"
#include "s2/arcade_modules_dc.hpp"
#include "s2/arcade_rankings_dc.hpp"
#include "s2/pause.hpp"
#if SHENMUE_S2_GCC295 && defined(SHENMUE_TARGET_S2_DC_EU)
#include "platform/dc/mt7_display.hpp"
#endif
#include "s2/player_stats_dc.hpp"
#include "s2/scene_data.hpp"
#include "s2/scene_state_dc.hpp"
#include "s2/initialization_dc.hpp"
#include "s2/input_dc.hpp"
#include "platform/dc/weather_texture.hpp"
#include "platform/dc/aica.hpp"
#include "platform/dc/aica_stream.hpp"
#include "platform/dc/ninja.hpp"
#include "platform/dc/sdk.hpp"
#include "s2/file_loader_dc.hpp"
#include "s2/event_overlay.hpp"
#include "platform/dc/am2_vector.hpp"
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#include "s2/legacy_sprite_dc.hpp"
#else
#include "s2/map_load_dc.hpp"
#endif

#include <sg_gd.h>

#include <cstring>

#if SHENMUE_S2_GCC295
#define SHENMUE_SYSTEM_MODULE(name) SystemModule_##name
#define SHENMUE_SYSTEM_MODULE_NULL 0
#else
#define SHENMUE_SYSTEM_MODULE(name) SystemModule::name
#define SHENMUE_SYSTEM_MODULE_NULL nullptr
#endif
#include "s1/arcade_scores.hpp"

namespace shenmue {
namespace s2 {

bool ChangeSystemModule(SystemModule module, std::int32_t entry);
std::uint32_t DecodeArcadeRankingScore(const std::uint8_t *digits);

void ResetHangOnRankings();
void ResetSpaceHarrierRankings();
void HangOnVblankNullsub();
#if SHENMUE_IS_DC && SHENMUE_IS_S2
void HarrierVblankNullsub();
#endif
void ResetOutRunRankings();
void ResetAfterBurnerRankings();
void AfterBurnerVblankNullsub();
void ChangeModuleTask_Init(void *);
void ChangeModuleTask_Init(void *);
std::int32_t g_gamePauseState = 0;
NativeArcadeSession g_arcadeSession;
#if SHENMUE_DC_HOST
static const std::uint32_t s2_after_burner_imports[1024] = {};
#else
extern "C" const std::uint32_t s2_after_burner_imports[];
#endif
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
NativeHangOnBuffers g_hangOnModuleBuffers = {0, 0, 0x00ab0000, 0x100, s2_after_burner_imports + 74};
#else
NativeHangOnBuffers g_hangOnModuleBuffers = {0, 0, 0x00ab0000, 0x100, s2_after_burner_imports + 94};
#endif
std::int32_t GetSystemAudioOutputMode();
std::int32_t ExecuteAicaCommand(std::uint32_t command, std::uint32_t bank, std::int32_t value);
void shenQueueChangeModuleAndScene(SystemModule module, std::int32_t act, shen_name area, std::int32_t entry);
void PrepareArcadeModule(SystemModuleTaskData *module);
void AddFrameCount(std::int32_t count);
#if defined(SHENMUE_TARGET_S2_DC_EU)
std::int32_t GetVideoMode();
#if SHENMUE_S2_GCC295
extern std::int8_t g_videoMode;
void PalDisplayModule(void *);
void ResetPalPresentationOverride();
#endif
#endif
#if SHENMUE_S2_GCC295 && !SHENMUE_DC_HOST
extern "C" void ClearArcadeMemory(void *destination, std::uint32_t size) asm("s2_dc_clear_aligned");
extern "C" char _dc_segment[];
extern "C" char *const unusedMemoryLimit = _dc_segment + 0x1fcffe0;
#else
inline void ClearArcadeMemory(void *destination, std::uint32_t size) {
    std::memset(destination, 0, size);
}
#endif
#if SHENMUE_S2_GCC295 && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void RestoreArcadeRenderer();
#endif
std::int32_t shenLoadFile(const char *directory, const char *filename, void *destination, std::uint32_t size);
extern "C" void njExitSystem();
extern "C" void njSetWaitVSyncFunction(void (*callback)(), void *parameter);
extern "C" void syCachePurgeAll();
extern "C" void ConfigureArcadeCpuCache(std::uint32_t control) asm("_shenmue_dc_configure_cpu_cache");
void ReloadModelResourcesNullsub();

extern "C" {
std::int32_t kmStartVertexStrip(KMVERTEXBUFFDESC *buffer);
std::int32_t kmSetVertex(KMVERTEXBUFFDESC *buffer, const void *vertices, std::int32_t type, std::int32_t bytes);
std::int32_t kmSetPaletteMode(std::uint32_t mode);
std::int32_t kmSetPaletteData(const std::uint32_t *colours);
std::int32_t kmSetPixelClipping(std::int32_t left, std::int32_t top, std::int32_t right, std::int32_t bottom);
std::int32_t kmSetEORCallback(void (*callback)(void *), void *parameter);
std::int32_t kmRenderTexture(KMSURFACEDESC *surface);
std::int32_t kmSetGlobalClipping(std::int32_t width, std::int32_t height);
std::int32_t kmChangeDisplayFilterMode(std::uint32_t format, std::uint32_t dither, std::uint32_t antiAlias);
#if !(SHENMUE_DC_HOST && defined(SHENMUE_TARGET_S2_DC_EU))
std::int32_t kmSetDisplayMode(std::uint32_t mode, std::int32_t format, std::uint32_t dither, std::uint32_t antiAlias);
#else
using dc::sdk::kmSetDisplayMode;
#endif
#if !(SHENMUE_DC_HOST && defined(SHENMUE_TARGET_S2_DC_EU))
std::int32_t kmSetSystemConfiguration(void *configuration);
#else
using dc::sdk::kmSetSystemConfiguration;
#endif
std::int32_t kmSetUserClipping(KMVERTEXBUFFDESC *buffer, std::int32_t type, std::int32_t left, std::int32_t top, std::int32_t right, std::int32_t bottom);
std::int32_t kmSetAutoSortMode(std::int32_t enabled);
std::int32_t kmSetHSyncCallback(void (*callback)(void *), void *parameter);
std::int32_t kmSetHSyncLine(std::int32_t line);
std::int32_t kmGetCurrentScanline(std::int32_t *line);
std::int32_t kmSetEndOfVertexCallback(void (*callback)(void *), void *parameter);
std::int32_t kmResetRenderer();
#if SHENMUE_DC_HOST
static void CopyBytes(void *destination, const void *source, std::int32_t bytes) {
    std::memcpy(destination, source, bytes);
}
#else
void CopyBytes(void *destination, const void *source, std::int32_t bytes) asm("s2_dc_copy_bytes");
#endif
std::int32_t syCblCheck();
extern std::uint8_t kmiDeviceExtension[];
}

// @verified - d
void PrepareArcadeModule(SystemModuleTaskData *module) {
    const shen_name area = g_currentMap;
    ReloadModelResourcesNullsub();
    if (static_cast<std::int32_t>(module->previousModule) == SHENMUE_SYSTEM_MODULE(Game))
        ReleaseWeatherTextureSurfaces();
    g_currentMap = shen_name(SHEN_NAME(TITL));
    InitializeSprites(1, 0);
    g_currentMap = area;
}

// @verified - d
NativeArcadeSession *GetArcadeSessionContext() {
    return &g_arcadeSession;
}

// @verified - d
void EncodeArcadeRankingScore(std::int32_t score, std::uint8_t *digits) {
    const std::int32_t weights[8] = {10000000, 1000000, 100000, 10000, 1000, 100, 10, 1};
    for (std::int32_t index = 0; index < 4; ++index) {
        std::int32_t count = -1;
        while (score >= 0) {
            score -= weights[index * 2];
            ++count;
        }
        score += weights[index * 2];
        const std::uint8_t upper = static_cast<std::uint8_t>(count << 4);
        count = -1;
        while (score >= 0) {
            score -= weights[index * 2 + 1];
            ++count;
        }
        score += weights[index * 2 + 1];
        digits[index] = static_cast<std::uint8_t>(upper | count);
    }
}

#if SHENMUE_IS_DC && SHENMUE_IS_S2
namespace {

static const NativeArcadeRanking kArcadeSessionRankings[7] = {
#include "s2/arcade_session_rankings.inl"
};
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
static const NativeArcadeRanking kAfterBurnerSessionRankings[7] = {
#include "s2/arcade_session_rankings.inl"
};
static const NativeArcadeRanking kOutRunSessionRankings[7] = {
#include "s2/arcade_session_rankings.inl"
};
#else
static const NativeLongArcadeRanking kAfterBurnerSessionRankings[20] = {
    {{0x00, 0x70, 0x00, 0x00}, {'Y', 'U', '.', ' '}, {0x10, 0x00, 0x00, 0x05, 0x00, 0x00}},
    {{0x00, 0x65, 0x00, 0x00}, {'K', 'I', 'M', ' '}, {0x09, 0x00, 0x00, 0x04, 0x00, 0x00}},
    {{0x00, 0x60, 0x00, 0x00}, {'B', 'I', 'N', ' '}, {0x08, 0x00, 0x00, 0x03, 0x00, 0x00}},
    {{0x00, 0x55, 0x00, 0x00}, {'S', 'A', 'D', ' '}, {0x07, 0x00, 0x00, 0x02, 0x00, 0x00}},
    {{0x00, 0x50, 0x00, 0x00}, {'K', 'E', 'Y', ' '}, {0x06, 0x00, 0x00, 0x01, 0x00, 0x00}},
    {{0x00, 0x45, 0x00, 0x00}, {'H', 'I', 'R', ' '}, {0x05, 0x00, 0x00, 0x00, 0x00, 0x00}},
    {{0x00, 0x40, 0x00, 0x00}, {'Y', '.', 'N', ' '}, {0x04, 0x00, 0x00, 0x00, 0x00, 0x00}},
    {{0x00, 0x35, 0x00, 0x00}, {'P', 'I', 'G', ' '}, {0x03, 0x00, 0x00, 0x00, 0x00, 0x00}},
    {{0x00, 0x25, 0x00, 0x00}, {'M', 'O', 'N', ' '}, {0x02, 0x00, 0x00, 0x00, 0x00, 0x00}},
    {{0x00, 0x20, 0x00, 0x00}, {'T', 'O', '3', ' '}, {0x01, 0x00, 0x00, 0x00, 0x00, 0x00}},
    {{0x00, 0x19, 0x00, 0x00}, {'L', 'U', '4', ' '}, {0x00, 0x90, 0x00, 0x00, 0x00, 0x00}},
    {{0x00, 0x18, 0x00, 0x00}, {'K', 'E', 'N', ' '}, {0x00, 0x80, 0x00, 0x00, 0x00, 0x00}},
    {{0x00, 0x17, 0x00, 0x00}, {'N', 'A', 'O', ' '}, {0x00, 0x70, 0x00, 0x00, 0x00, 0x00}},
    {{0x00, 0x16, 0x00, 0x00}, {'Y', 'A', 'S', ' '}, {0x00, 0x60, 0x00, 0x00, 0x00, 0x00}},
    {{0x00, 0x15, 0x00, 0x00}, {'K', 'T', 'G', ' '}, {0x00, 0x50, 0x00, 0x00, 0x00, 0x00}},
    {{0x00, 0x14, 0x00, 0x00}, {'M', 'A', 'C', ' '}, {0x00, 0x40, 0x00, 0x00, 0x00, 0x00}},
    {{0x00, 0x13, 0x00, 0x00}, {'U', 'S', 'A', ' '}, {0x00, 0x30, 0x00, 0x00, 0x00, 0x00}},
    {{0x00, 0x12, 0x00, 0x00}, {'P', ' ', ' ', ' '}, {0x00, 0x20, 0x00, 0x00, 0x00, 0x00}},
    {{0x00, 0x11, 0x00, 0x00}, {'H', 'O', 'B', ' '}, {0x00, 0x10, 0x00, 0x00, 0x00, 0x00}},
    {{0x00, 0x10, 0x00, 0x00}, {'G', 'O', 'K', ' '}, {0x00, 0x00, 0x00, 0x00, 0x00, 0x00}},
};
static const NativeLongArcadeRanking kOutRunSessionRankings[20] = {
    {{0x05, 0x00, 0x00, 0x00}, {'Y', 'U', '[', ' '}, {0x00, 0x00, 0x20, 0x20, 0x20, 0x20}},
    {{0x04, 0x80, 0x00, 0x00}, {'B', 'I', 'N', ' '}, {0x00, 0x00, 0x20, 0x20, 0x20, 0x20}},
    {{0x04, 0x60, 0x00, 0x00}, {'K', 'A', 'G', ' '}, {0x00, 0x00, 0x20, 0x20, 0x20, 0x20}},
    {{0x04, 0x40, 0x00, 0x00}, {'M', 'I', 'Y', ' '}, {0x00, 0x00, 0x20, 0x20, 0x20, 0x20}},
    {{0x04, 0x20, 0x00, 0x00}, {'M', 'A', 'T', ' '}, {0x00, 0x00, 0x20, 0x20, 0x20, 0x20}},
    {{0x04, 0x00, 0x00, 0x00}, {'I', 'K', 'A', ' '}, {0x00, 0x00, 0x20, 0x20, 0x20, 0x20}},
    {{0x03, 0x80, 0x00, 0x00}, {'A', '[', 'O', ' '}, {0x00, 0x00, 0x20, 0x20, 0x20, 0x20}},
    {{0x03, 0x60, 0x00, 0x00}, {' ', ' ', ' ', ' '}, {0x00, 0x00, 0x20, 0x20, 0x20, 0x20}},
    {{0x03, 0x40, 0x00, 0x00}, {' ', ' ', ' ', ' '}, {0x00, 0x00, 0x20, 0x20, 0x20, 0x20}},
    {{0x03, 0x20, 0x00, 0x00}, {' ', ' ', ' ', ' '}, {0x00, 0x00, 0x20, 0x20, 0x20, 0x20}},
    {{0x03, 0x00, 0x00, 0x00}, {' ', ' ', ' ', ' '}, {0x00, 0x00, 0x20, 0x20, 0x20, 0x20}},
    {{0x02, 0x80, 0x00, 0x00}, {' ', ' ', ' ', ' '}, {0x00, 0x00, 0x20, 0x20, 0x20, 0x20}},
    {{0x02, 0x60, 0x00, 0x00}, {' ', ' ', ' ', ' '}, {0x00, 0x00, 0x20, 0x20, 0x20, 0x20}},
    {{0x02, 0x40, 0x00, 0x00}, {' ', ' ', ' ', ' '}, {0x00, 0x00, 0x20, 0x20, 0x20, 0x20}},
    {{0x02, 0x20, 0x00, 0x00}, {' ', ' ', ' ', ' '}, {0x00, 0x00, 0x20, 0x20, 0x20, 0x20}},
    {{0x02, 0x00, 0x00, 0x00}, {' ', ' ', ' ', ' '}, {0x00, 0x00, 0x20, 0x20, 0x20, 0x20}},
    {{0x01, 0x80, 0x00, 0x00}, {' ', ' ', ' ', ' '}, {0x00, 0x00, 0x20, 0x20, 0x20, 0x20}},
    {{0x01, 0x60, 0x00, 0x00}, {' ', ' ', ' ', ' '}, {0x00, 0x00, 0x20, 0x20, 0x20, 0x20}},
    {{0x01, 0x30, 0x00, 0x00}, {' ', ' ', ' ', ' '}, {0x00, 0x00, 0x20, 0x20, 0x20, 0x20}},
    {{0x01, 0x00, 0x00, 0x00}, {' ', ' ', ' ', ' '}, {0x00, 0x00, 0x20, 0x20, 0x20, 0x20}},
};
#endif

// @verified - d
void OutRunVblankNullsub() {
}

#if SHENMUE_S2_GCC295 && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
struct NativeOutRunWork {
    std::int32_t result;
    std::int32_t audioBootrom;
    std::int32_t credits;
    std::uint32_t scoreBcd;
    std::uint8_t initials[4];
    std::uint32_t flags[2];
    NativeLongArcadeRanking rankings[20];
};
typedef char NativeOutRunWorkSizeCheck[sizeof(NativeOutRunWork) == 0x134 ? 1 : -1];
typedef char NativeOutRunWorkRankingCheck[offsetof(NativeOutRunWork, rankings) == 0x1c ? 1 : -1];
#else
// @verified - d
void OutRunInterruptNullsub() {
    std::int8_t *const outRunCounter = reinterpret_cast<std::int8_t *>(0xac4b0861);
    if (*outRunCounter <= 0)
        *outRunCounter = 16;
}
#endif


#if SHENMUE_S2_GCC295 && !SHENMUE_DC_HOST
extern "C" const std::uint32_t s2_out_run_imports[];
extern "C" const std::uint32_t s2_harrier_imports[];
extern "C" void s2_arcade_initialize_aica(const std::uint32_t *, std::uint32_t);
#else
void BindArcadeHostImports(bool outRun) {
#if SHENMUE_DC_HOST
    s2_host_reject_sh4_module(outRun ? "OutRun" : "Space Harrier");
#endif
    typedef std::int32_t (*UploadBank)(const std::uint32_t *, std::int32_t);
    const std::uintptr_t imports[kArcadeHostImportCount] = {reinterpret_cast<std::uintptr_t>(dc::sdk::kmRender),
        reinterpret_cast<std::uintptr_t>(dc::sdk::kmFlipFrameBuffer), reinterpret_cast<std::uintptr_t>(&dc::sdk::g_renderSubmissionActive),
        reinterpret_cast<std::uintptr_t>(kmProcessVertexRenderState), reinterpret_cast<std::uintptr_t>(kmSetVertexRenderState),
        reinterpret_cast<std::uintptr_t>(&g_ninjaCurrentContext), reinterpret_cast<std::uintptr_t>(kmStartVertexStrip),
        reinterpret_cast<std::uintptr_t>(kmSetVertex), reinterpret_cast<std::uintptr_t>(kmSetPaletteMode), reinterpret_cast<std::uintptr_t>(kmSetPaletteData),
        reinterpret_cast<std::uintptr_t>(SnapshotPeripheralInputs), reinterpret_cast<std::uintptr_t>(g_peripheralInputSnapshots),
        reinterpret_cast<std::uintptr_t>(kmSetPixelClipping), reinterpret_cast<std::uintptr_t>(kmSetEORCallback),
        reinterpret_cast<std::uintptr_t>(kmRenderTexture), reinterpret_cast<std::uintptr_t>(kmSetGlobalClipping),
        reinterpret_cast<std::uintptr_t>(kmChangeDisplayFilterMode), reinterpret_cast<std::uintptr_t>(kmSetDisplayMode),
        reinterpret_cast<std::uintptr_t>(dc::sdk::syCblCheckCable), reinterpret_cast<std::uintptr_t>(dc::sdk::InitializeSystem),
        reinterpret_cast<std::uintptr_t>(dc::sdk::g_systemConfiguration), reinterpret_cast<std::uintptr_t>(kmSetSystemConfiguration),
        reinterpret_cast<std::uintptr_t>(kmSetUserClipping), reinterpret_cast<std::uintptr_t>(kmSetAutoSortMode),
        reinterpret_cast<std::uintptr_t>(kmSetHSyncCallback), reinterpret_cast<std::uintptr_t>(kmSetHSyncLine),
        reinterpret_cast<std::uintptr_t>(kmGetCurrentScanline), 0, 0, 0, 0, 0, reinterpret_cast<std::uintptr_t>(static_cast<UploadBank>(SOND_UploadBank)),
        reinterpret_cast<std::uintptr_t>(SOND_ExecuteRawAicaCommand), reinterpret_cast<std::uintptr_t>(nlsndExecuteAicaCommand),
        reinterpret_cast<std::uintptr_t>(SOND_ConfigureStreamSlots), reinterpret_cast<std::uintptr_t>(nlsndStreamOpen),
        reinterpret_cast<std::uintptr_t>(nlsndStreamClose), reinterpret_cast<std::uintptr_t>(nlsndStreamPlay),
        reinterpret_cast<std::uintptr_t>(nlsndStreamGetPlayPosition), reinterpret_cast<std::uintptr_t>(nlsndStreamConfigurationInit),
        reinterpret_cast<std::uintptr_t>(nlsndStreamGetBuffer), reinterpret_cast<std::uintptr_t>(nlsndStreamConfigurationSetBitsPerSample),
        reinterpret_cast<std::uintptr_t>(nlsndStreamConfigurationSetChannels), reinterpret_cast<std::uintptr_t>(nlsndStreamConfigurationSetEffects),
        reinterpret_cast<std::uintptr_t>(nlsndStreamConfigurationSetDirectLevel), reinterpret_cast<std::uintptr_t>(nlsndStreamConfigure),
        reinterpret_cast<std::uintptr_t>(nlsndStreamConfigurationSetPitch), reinterpret_cast<std::uintptr_t>(nlsndStreamConfigurationSetPan),
        reinterpret_cast<std::uintptr_t>(nlsndStreamConfigurationSetVolume), 0, reinterpret_cast<std::uintptr_t>(kmSetEndOfVertexCallback),
        reinterpret_cast<std::uintptr_t>(kmResetRenderer), reinterpret_cast<std::uintptr_t>(dc::sdk::SubmitFrame), 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        reinterpret_cast<std::uintptr_t>(gdFsOpen), reinterpret_cast<std::uintptr_t>(gdFsClose), reinterpret_cast<std::uintptr_t>(gdFsRead),
        reinterpret_cast<std::uintptr_t>(gdFsSeek), reinterpret_cast<std::uintptr_t>(gdFsReqRd32), reinterpret_cast<std::uintptr_t>(gdFsGetStat),
        reinterpret_cast<std::uintptr_t>(gdFsGetErrStat), reinterpret_cast<std::uintptr_t>(gdFsGetDrvStat), reinterpret_cast<std::uintptr_t>(gdFsReqDrvStat),
        reinterpret_cast<std::uintptr_t>(gdFsGetSysHn)};
    std::uintptr_t *const destination = reinterpret_cast<std::uintptr_t *>(kArcadeExecutionRegion);
    std::memcpy(destination, imports, sizeof(imports));
    if (outRun) {
        destination[27] = reinterpret_cast<std::uintptr_t>(kmSetEndOfVertexCallback);
        destination[31] = reinterpret_cast<std::uintptr_t>(kmiDeviceExtension);
        destination[50] = reinterpret_cast<std::uintptr_t>(SOND_ReleaseBank);
        destination[51] = reinterpret_cast<std::uintptr_t>(nlsndExecuteEnvironmentAicaCommand);
    }
}
#endif

} // namespace

// Each module owns a separate filename pool. Explicit element addresses keep
// GCC 2.95 from folding the arrays back into the shared string literals.
#if SHENMUE_S2_GCC295
#define MODULE_FILES(module) __attribute__((section(".rodata." #module "Files")))
#else
#define MODULE_FILES(module)
#endif

void GameOutRunModuleCallback(void *taskData) {
    static const char directory[] MODULE_FILES(outRun) = "outrun";
    static const char ichiData[] MODULE_FILES(outRun) = "ichidata.dc";
    static const char fixData[] MODULE_FILES(outRun) = "fixdata.dc";
    static const char backgroundData[] MODULE_FILES(outRun) = "bgdata.dc";
    static const char cgData[] MODULE_FILES(outRun) = "cgdata.dc";
    static const char programFile[] MODULE_FILES(outRun) = "outrun.bin";
    static const char audioDriver[] MODULE_FILES(outRun) = "aicadrv.bin";
    static const char soundEffects[] MODULE_FILES(outRun) = "se.bin";
    static const char passing[] MODULE_FILES(outRun) = "passing.bin";
    static const char sprash[] MODULE_FILES(outRun) = "sprash.bin";
    static const char magical[] MODULE_FILES(outRun) = "magical.bin";
    static const char lastWave[] MODULE_FILES(outRun) = "lastwave.bin";

    SystemModuleTaskData *const module = static_cast<SystemModuleTaskData *>(taskData);
#if !SHENMUE_S2_GCC295 || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    std::int32_t launchEmulator = 1;
#endif
    ExecuteAicaCommand(0x100a0, 0, 0);
#if SHENMUE_S2_GCC295 && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    std::int32_t saveRankings;
#endif
#if SHENMUE_S2_GCC295 && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    NativeOutRunWork work;
    NativeOutRunWork *const arcadeWork = &work;
#else
    NativeLongArcadeWork work;
    NativeLongArcadeWork *const arcadeWork = &work;
#endif
    NativeLongArcadeRanking *const rankings = work.rankings;
    std::memset(&work, 0, sizeof(work));
#if SHENMUE_S2_GCC295 && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    CopyBytes(rankings, kOutRunDefaultRankings, sizeof(kOutRunDefaultRankings));
#endif
    NativeArcadeSession *const session = GetArcadeSessionContext();
    session->result = -1;
    session->mode[0] = 2;
    session->mode[1] = 0;
    session->field0c = 0;
    session->audioBootrom = GetSystemAudioOutputMode();
    session->scoreBcd = 0;
    session->flags[0] = 0;
    session->flags[1] = 0;
#if SHENMUE_S2_GCC295 && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (static_cast<std::int32_t>(module->previousModule) != SHENMUE_SYSTEM_MODULE(Game))
        session->entryId = -1;
    saveRankings = 1;
    if (session->entryId < 0) {
        CopyBytes(rankings, kOutRunSessionRankings, sizeof(kOutRunSessionRankings));
        saveRankings = 0;
    }
    {
#else
    std::int32_t previousCredits;
    std::int32_t statisticsMode;
    if (static_cast<std::int32_t>(module->previousModule) == SHENMUE_SYSTEM_MODULE(Game)) {
        if (session->entryId == -1) {
            CopyBytes(rankings, kOutRunSessionRankings, sizeof(kOutRunSessionRankings));
            statisticsMode = 2;
        } else {
            statisticsMode = 1;
        }
    } else {
        session->entryId = -1;
        statisticsMode = 0;
    }
    previousCredits = session->entryId;
    if (launchEmulator) {
#endif
        PrepareArcadeModule(module);
        HLib::ValidateOrResetHeap();
        void *const arena = reinterpret_cast<void *>(kArcadeExecutionRegion);
#if SHENMUE_S2_GCC295 && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        if (HLib::AllocateHeapSpace(arena, 0x750000, shen_name(SHEN_NAME(OUTR)))) {
            ClearArcadeMemory(arena, 0x800000);
#else
        if (HLib::AllocateHeapSpace(arena, 0x760000, shen_name(SHEN_NAME(HARR)))) {
            ClearArcadeMemory(arena, 0x800000);
#endif
            dc::sdk::SubmitFrame();
            SnapshotPeripheralInputs();
            dc::sdk::RegisterWeatherTaskCallback(OutRunVblankNullsub);
#if SHENMUE_S2_GCC295 && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            SetFrameInterruptCallback(OutRunVblankNullsub);
#else
            SetFrameInterruptCallback(OutRunInterruptNullsub);
#endif
            dc::sdk::SubmitFrame();
            dc::sdk::SubmitFrame();
            for (std::int32_t frame = 0; frame < 10; ++frame)
                dc::sdk::SubmitFrame();
#if SHENMUE_S2_GCC295 && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            SetArcadeInterruptMask(0xe0);
            FlushEventOperandCache();
            SetEventCacheControl(0x105);
            SetArcadeInterruptMask(0);
            kmResetRenderer();
            SetArcadeInterruptMask(0xf0);
#if defined(SHENMUE_TARGET_S2_DC_EU)
            switch (GetVideoMode()) {
            case 'V':
#else
            switch (static_cast<std::uint32_t>(syCblCheck())) {
            case 1:
#endif
                kmSetDisplayMode(0, 0, 0, 0);
                // OutRun uses its own VGA scan timing.
                *reinterpret_cast<volatile std::uint32_t *>(0xa05f8044) = 0x00800006;
                *reinterpret_cast<volatile std::uint32_t *>(0xa05f80cc) = 0x00150208;
                *reinterpret_cast<volatile std::uint32_t *>(0xa05f80d0) = 0x100;
                *reinterpret_cast<volatile std::uint32_t *>(0xa05f80d8) = 0x020c0359;
                *reinterpret_cast<volatile std::uint32_t *>(0xa05f80e8) = 0x00160108;
                *reinterpret_cast<volatile std::uint32_t *>(0xa05f80ec) = 0xa8;
                *reinterpret_cast<volatile std::uint32_t *>(0xa05f80f0) = 0x00280028;
                break;
#if defined(SHENMUE_TARGET_S2_DC_EU)
            case 'P':
#else
            case 2:
#endif
                kmSetDisplayMode(2, 0, 0, 0);
                break;
#if !defined(SHENMUE_TARGET_S2_DC_EU)
            case 0:
#endif
            default:
                kmSetDisplayMode(0, 0, 0, 0);
                break;
            }
            SetEventCacheControl(0x105);
            SetArcadeInterruptMask(0);
#else
            SetArcadeInterruptMask(0xe0);
            FlushEventOperandCache();
            SetEventCacheControl(0x105);
            SetArcadeInterruptMask(0);
            kmResetRenderer();
            SetArcadeInterruptMask(0xf0);
            switch (static_cast<std::uint32_t>(syCblCheck())) {
            case 1:
                kmSetDisplayMode(1, 0, 0, 0);
                break;
            case 2:
                kmSetDisplayMode(2, 0, 0, 0);
                break;
            case 0:
            default:
                kmSetDisplayMode(0, 0, 0, 0);
                break;
            }
            SetEventCacheControl(0x105);
            SetArcadeInterruptMask(0);
#endif
            dc::sdk::SubmitFrame();
#if SHENMUE_S2_GCC295 && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            static const std::uintptr_t videoRam = 0xa4500000;
#else
            static const std::uintptr_t videoRam = 0xa4900000;
#endif
            shenLoadFile(&directory[0], &ichiData[0], reinterpret_cast<void *>(videoRam + 0x2c000), 0xffffffffU);
            shenLoadFile(&directory[0], &fixData[0], reinterpret_cast<void *>(videoRam + 0x4c000), 0xffffffffU);
            shenLoadFile(&directory[0], &backgroundData[0], reinterpret_cast<void *>(videoRam + 0x54000), 0xffffffffU);
            shenLoadFile(&directory[0], &cgData[0], reinterpret_cast<void *>(kArcadeRam + 0x500000), 0xffffffffU);
            shenLoadFile(&directory[0], &programFile[0], reinterpret_cast<void *>(kArcadeProgramRegion), 0xffffffffU);
            shenLoadFile(&directory[0], &audioDriver[0], reinterpret_cast<void *>(kArcadeRam + 0xa80000), 0xffffffffU);
            shenLoadFile(&directory[0], &soundEffects[0], reinterpret_cast<void *>(kArcadeRam + 0xa90000), 0xffffffffU);
            shenLoadFile(&directory[0], &passing[0], reinterpret_cast<void *>(kArcadeRam + 0x900000), 0xffffffffU);
            shenLoadFile(&directory[0], &sprash[0], reinterpret_cast<void *>(kArcadeRam + 0x980000), 0xffffffffU);
            shenLoadFile(&directory[0], &magical[0], reinterpret_cast<void *>(kArcadeRam + 0x9f0000), 0xffffffffU);
            shenLoadFile(&directory[0], &lastWave[0], reinterpret_cast<void *>(kArcadeRam + 0xb30000), 0xffffffffU);
#if SHENMUE_S2_GCC295 && !SHENMUE_DC_HOST
            std::memcpy(arena, s2_out_run_imports, 0x1000);
#else
            BindArcadeHostImports(true);
#endif
            SOND_FinishAicaDriver();
#if SHENMUE_S2_GCC295 && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM) && !SHENMUE_DC_HOST
            s2_arcade_initialize_aica(reinterpret_cast<const std::uint32_t *>(kArcadeRam + 0xa80000), 0);
#else
            SOND_InitializeAicaDriver(reinterpret_cast<const std::uint32_t *>(kArcadeRam + 0xa80000), 0);
#endif
            SOND_UploadBank(reinterpret_cast<const std::uint32_t *>(kArcadeRam + 0xa90000), 0);
#if SHENMUE_S2_GCC295 && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            nlsndExecuteEnvironmentAicaCommand(0, 0x50a5, 0);
            nlsndExecuteEnvironmentAicaCommand(1, 0x50a5, 1);
            nlsndExecuteEnvironmentAicaCommand(2, 0x50a5, 2);
            nlsndExecuteEnvironmentAicaCommand(3, 0x50a5, 3);
            nlsndExecuteEnvironmentAicaCommand(4, 0x50a5, 4);
            nlsndExecuteEnvironmentAicaCommand(0, 0xa5, 0);
            nlsndExecuteEnvironmentAicaCommand(1, 0xa5, 1);
            nlsndExecuteEnvironmentAicaCommand(2, 0xa5, 1);
            nlsndExecuteEnvironmentAicaCommand(3, 0xa5, 1);
            nlsndExecuteEnvironmentAicaCommand(4, 0xa5, 1);
#endif
            SOND_UploadBank(reinterpret_cast<const std::uint32_t *>(kArcadeRam + 0xb30000), 1);
            SOND_UploadBank(reinterpret_cast<const std::uint32_t *>(kArcadeRam + 0x900000), 2);
#if SHENMUE_S2_GCC295 && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            if (saveRankings) {
#else
            bool saveRankings;
            if (static_cast<std::int32_t>(module->previousModule) != SHENMUE_SYSTEM_MODULE(Game) || session->entryId != -1) {
#endif
                for (std::int32_t index = 0; index < 20; ++index) {
                    EncodeArcadeRankingScore(static_cast<std::int32_t>(g_outRunRankings[index].score), rankings[index].scoreBcd);
                    rankings[index].initials[0] = reinterpret_cast<const std::uint8_t *>(&g_outRunRankings[index].initials)[0];
                    rankings[index].initials[1] = reinterpret_cast<const std::uint8_t *>(&g_outRunRankings[index].initials)[1];
                    rankings[index].initials[2] = reinterpret_cast<const std::uint8_t *>(&g_outRunRankings[index].initials)[2];
                    rankings[index].initials[3] = reinterpret_cast<const std::uint8_t *>(&g_outRunRankings[index].initials)[3];
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                    WriteOutRunRankingExtra(g_outRunRankings[index].extra, &rankings[index].extra[2]);
                    WriteOutRunSharedExtra(g_harrierRankings[index].extra, rankings[index].extra);
#endif
                }
#if !SHENMUE_S2_GCC295 || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
                saveRankings = true;
            } else {
                saveRankings = false;
#endif
            }
#if SHENMUE_S2_GCC295 && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            arcadeWork->result = session->result;
            arcadeWork->audioBootrom = session->audioBootrom;
            arcadeWork->credits = session->entryId;
            arcadeWork->scoreBcd = session->scoreBcd;
            arcadeWork->initials[0] = reinterpret_cast<std::uint8_t *>(&session->initials)[0];
            arcadeWork->initials[1] = reinterpret_cast<std::uint8_t *>(&session->initials)[1];
            arcadeWork->initials[2] = reinterpret_cast<std::uint8_t *>(&session->initials)[2];
            arcadeWork->initials[3] = reinterpret_cast<std::uint8_t *>(&session->initials)[3];
            arcadeWork->flags[0] = session->flags[0];
            arcadeWork->flags[1] = session->flags[1];
            typedef void (*ArcadeEntry)(NativeOutRunWork *, NativeLongArcadeRanking *);
            reinterpret_cast<ArcadeEntry>(kArcadeProgramRegion)(arcadeWork, rankings);
            session->result = arcadeWork->result;
            session->entryId = arcadeWork->credits;
            session->scoreBcd = arcadeWork->scoreBcd;
            reinterpret_cast<std::uint8_t *>(&session->initials)[0] = arcadeWork->initials[0];
            session->flags[0] = arcadeWork->flags[0];
            session->flags[1] = arcadeWork->flags[1];
#else
            arcadeWork->credits = session->entryId;
            typedef void (*ArcadeEntry)(NativeLongArcadeWork *, NativeArcadeSession *);
            reinterpret_cast<ArcadeEntry>(kArcadeProgramRegion)(&work, session);
            session->entryId = previousCredits - arcadeWork->creditsUsed;
            std::uint32_t score = DecodeArcadeRankingScore(arcadeWork->lastScoreBcd);
#endif
            if (saveRankings) {
                for (std::int32_t index = 0; index < 20; ++index) {
                    g_outRunRankings[index].score = DecodeArcadeRankingScore(rankings[index].scoreBcd);
                    reinterpret_cast<std::uint8_t *>(&g_outRunRankings[index].initials)[0] = rankings[index].initials[0];
                    reinterpret_cast<std::uint8_t *>(&g_outRunRankings[index].initials)[1] = rankings[index].initials[1];
                    reinterpret_cast<std::uint8_t *>(&g_outRunRankings[index].initials)[2] = rankings[index].initials[2];
                    reinterpret_cast<std::uint8_t *>(&g_outRunRankings[index].initials)[3] = rankings[index].initials[3];
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                    g_outRunRankings[index].extra = ReadOutRunRankingExtra(&rankings[index].extra[2]);
                    g_harrierRankings[index].extra = ReadOutRunSharedExtra(rankings[index].extra);
#endif
                }
            }
#if !SHENMUE_S2_GCC295 || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            if (statisticsMode) {
                const std::uint32_t finalScore = DecodeArcadeRankingScore(reinterpret_cast<const std::uint8_t *>(&session->scoreBcd));
                if (finalScore > score)
                    score = finalScore;
                if (score > g_arcadeStatistics[statisticsMode - 1].highScore)
                    g_arcadeStatistics[statisticsMode - 1].highScore = score;
                g_arcadeStatistics[statisticsMode - 1].games += arcadeWork->creditsUsed;
                g_arcadeStatistics[statisticsMode - 1].time += session->flags[1] >> 1;
                AddFrameCount(static_cast<std::int32_t>(session->flags[1] >> 1));
            }
            dc::sdk::SubmitFrame();
            dc::sdk::SubmitFrame();
            dc::sdk::SubmitFrame();
            SetArcadeInterruptMask(0xe0);
            FlushEventOperandCache();
            SetEventCacheControl(0x105);
            SetArcadeInterruptMask(0);
            kmResetRenderer();
            SetArcadeInterruptMask(0xf0);
            switch (static_cast<std::uint32_t>(syCblCheck())) {
            case 1:
                kmSetDisplayMode(1, 0, 1, 0);
                break;
            case 2:
                kmSetDisplayMode(0x3a, 0, 0, 0);
                kmSetGlobalClipping(0x14, 0xf);
                break;
            case 0:
            default:
                kmSetDisplayMode(0x38, 0, 1, 0);
                kmSetGlobalClipping(0x14, 0xf);
                break;
            }
            SetEventCacheControl(0x105);
            SetArcadeInterruptMask(0);
#else
            RestoreArcadeRenderer();
#endif
            HLib::ValidateOrResetHeap();
        }
        dc::sdk::SubmitFrame();
        Initialization();
    }
    ChangeSystemModule(module->previousModule, 0);
}

void GameSpaceHarrierModuleCallback(void *taskData) {
    static const char directory[] MODULE_FILES(spaceHarrier) = "harrier";
    static const char archiveFile[] MODULE_FILES(spaceHarrier) = "HARRIER.PKS";

    SystemModuleTaskData *const module = static_cast<SystemModuleTaskData *>(taskData);
#if !SHENMUE_S2_GCC295 || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    std::int32_t launchEmulator = 1;
#endif
    ExecuteAicaCommand(0x100a0, 0, 0);
#if SHENMUE_S2_GCC295 && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    std::int32_t saveRankings;
#else
    bool saveRankings;
#endif
    NativeArcadeSession *session;
    NativeArcadeWork work;
    NativeArcadeWork *const arcadeWork = &work;
    NativeArcadeRanking *const rankings = work.rankings;
    std::memset(&work, 0, sizeof(work));
    session = GetArcadeSessionContext();
    session->result = -1;
    session->mode[0] = 2;
    session->mode[1] = 0;
    session->field0c = 0;
    session->audioBootrom = GetSystemAudioOutputMode();
    session->scoreBcd = 0;
    session->flags[0] = 0;
    session->flags[1] = 0;
    std::int32_t previousCredits;
#if SHENMUE_S2_GCC295 && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (static_cast<std::int32_t>(module->previousModule) != SHENMUE_SYSTEM_MODULE(Game))
        session->entryId = -1;
    saveRankings = 1;
    if (session->entryId < 0) {
        CopyBytes(rankings, kArcadeSessionRankings, sizeof(kArcadeSessionRankings));
        saveRankings = 0;
    }
#else
    std::int32_t statisticsMode;
    if (static_cast<std::int32_t>(module->previousModule) == SHENMUE_SYSTEM_MODULE(Game)) {
        if (session->entryId == -1) {
            CopyBytes(rankings, kArcadeSessionRankings, sizeof(kArcadeSessionRankings));
            statisticsMode = 2;
        } else {
            statisticsMode = 1;
        }
    } else {
        session->entryId = -1;
        statisticsMode = 0;
    }
#endif
    previousCredits = session->entryId;
#if !SHENMUE_S2_GCC295 || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (launchEmulator)
#endif
    {
        PrepareArcadeModule(module);
        HLib::ValidateOrResetHeap();
        void *const arena = reinterpret_cast<void *>(kArcadeExecutionRegion);
#if SHENMUE_S2_GCC295 && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        if (HLib::AllocateHeapSpace(arena, 0x750000, shen_name(SHEN_NAME(HARR)))) {
            ClearArcadeMemory(arena, 0x800000);
            if (saveRankings) {
#else
        if (HLib::AllocateHeapSpace(arena, 0x760000, shen_name(SHEN_NAME(HARR)))) {
            ClearArcadeMemory(arena, 0x800000);
            if (static_cast<std::int32_t>(module->previousModule) != SHENMUE_SYSTEM_MODULE(Game) || session->entryId != -1) {
#endif
                for (std::int32_t index = 0; index < 20; ++index) {
                    EncodeArcadeRankingScore(static_cast<std::int32_t>(g_harrierRankings[index].score), rankings[index].scoreBcd);
                    rankings[index].initials[0] = reinterpret_cast<const std::uint8_t *>(&g_harrierRankings[index].initials)[0];
                    rankings[index].initials[1] = reinterpret_cast<const std::uint8_t *>(&g_harrierRankings[index].initials)[1];
                    rankings[index].initials[2] = reinterpret_cast<const std::uint8_t *>(&g_harrierRankings[index].initials)[2];
                    rankings[index].initials[3] = reinterpret_cast<const std::uint8_t *>(&g_harrierRankings[index].initials)[3];
                }
#if !SHENMUE_S2_GCC295 || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
                saveRankings = true;
            } else {
                saveRankings = false;
#endif
            }
            arcadeWork->credits = session->entryId;
            dc::sdk::SubmitFrame();
            SnapshotPeripheralInputs();
            dc::sdk::RegisterWeatherTaskCallback(HarrierVblankNullsub);
            SetFrameInterruptCallback(HarrierVblankNullsub);
            dc::sdk::SubmitFrame();
            dc::sdk::SubmitFrame();
            for (std::int32_t frame = 0; frame < 10; ++frame)
                dc::sdk::SubmitFrame();
            SetArcadeInterruptMask(0xe0);
            FlushEventOperandCache();
            SetEventCacheControl(0x105);
            SetArcadeInterruptMask(0);
            kmResetRenderer();
            SetArcadeInterruptMask(0xf0);
#if SHENMUE_S2_GCC295 && defined(SHENMUE_TARGET_S2_DC_EU)
            switch (GetVideoMode()) {
            case 'V':
#else
            switch (static_cast<std::uint32_t>(syCblCheck())) {
            case 1:
#endif
                kmSetDisplayMode(1, 0, 0, 0);
                break;
#if SHENMUE_S2_GCC295 && defined(SHENMUE_TARGET_S2_DC_EU)
            case 'P':
#else
            case 2:
#endif
                kmSetDisplayMode(2, 0, 0, 0);
                break;
#if !defined(SHENMUE_TARGET_S2_DC_EU)
            case 0:
#endif
            default:
                kmSetDisplayMode(0, 0, 0, 0);
                break;
            }
            SetEventCacheControl(0x105);
            SetArcadeInterruptMask(0);
            dc::sdk::SubmitFrame();
            const char *filename = &archiveFile[0];
            std::uint8_t *archive = reinterpret_cast<std::uint8_t *>(kArcadeRam + 0x508000);
            shenLoadFile(&directory[0], filename, archive, 0xffffffffU);
            archive += 16;
            const NativeArcadeArchiveEntry *entry =
                reinterpret_cast<const NativeArcadeArchiveEntry *>(archive + reinterpret_cast<const NativeArcadeArchiveHeader *>(archive)->entriesOffset);
            std::uint32_t bootBytes;
            const std::uint8_t *const compressed = archive + entry->dataOffset;
            bootBytes = am2ReadUnalignedLe32(compressed, static_cast<std::int32_t>(entry->compressedBytes));
            am2Inflate(compressed, reinterpret_cast<void *>(kArcadeRam + 0x800000), reinterpret_cast<void *>(kArcadeRam + 0x500000), reinterpret_cast<void *>(kArcadeRam + 0x504000), bootBytes);
            SetArcadeInterruptMask(0xf0);
            CopyEventOverlayWords(reinterpret_cast<void *>(0xa452c000), reinterpret_cast<const void *>(kArcadeRam + 0x800000), bootBytes);
            SetArcadeInterruptMask(0);
            ++entry;
            const std::uint8_t *program = archive + entry->dataOffset;
            am2Inflate(program, reinterpret_cast<void *>(kArcadeProgramRegion), reinterpret_cast<void *>(kArcadeRam + 0x500000), reinterpret_cast<void *>(kArcadeRam + 0x504000), 0x80000);
            ++entry;
            am2Inflate(archive + entry->dataOffset, reinterpret_cast<void *>(kArcadeRam + 0x810000), reinterpret_cast<void *>(kArcadeRam + 0x500000), reinterpret_cast<void *>(kArcadeRam + 0x504000), 0x10000);
            am2Inflate(archive + entry[1].dataOffset, reinterpret_cast<void *>(kArcadeRam + 0x820000), reinterpret_cast<void *>(kArcadeRam + 0x500000), reinterpret_cast<void *>(kArcadeRam + 0x504000), 0x200000);
#if SHENMUE_S2_GCC295 && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM) && !SHENMUE_DC_HOST
            SOND_FinishAicaDriver();
            dc::sdk::SubmitFrame();
            s2_arcade_initialize_aica(reinterpret_cast<const std::uint32_t *>(kArcadeRam + 0x810000), 0);
#else
            SOND_InitializeAicaDriver(reinterpret_cast<const std::uint32_t *>(kArcadeRam + 0x810000), 0);
#endif
            SOND_UploadBank(reinterpret_cast<const std::uint32_t *>(kArcadeRam + 0x820000), 0);
#if SHENMUE_S2_GCC295 && !SHENMUE_DC_HOST
            std::memcpy(arena, s2_harrier_imports, kArcadeHostImportCount * sizeof(std::uintptr_t));
#else
            BindArcadeHostImports(false);
#endif
#if SHENMUE_S2_GCC295 && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            dc::sdk::SubmitFrame();
#endif
            typedef void (*ArcadeEntry)(NativeArcadeWork *, NativeArcadeSession *);
            reinterpret_cast<ArcadeEntry>(kArcadeProgramRegion)(&work, session);
#if SHENMUE_S2_GCC295 && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            dc::sdk::SubmitFrame();
#endif
            session->entryId = previousCredits - arcadeWork->creditsUsed;
#if !SHENMUE_S2_GCC295 || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            std::uint32_t score = DecodeArcadeRankingScore(arcadeWork->lastScoreBcd);
#endif
            if (saveRankings) {
                for (std::int32_t index = 0; index < 20; ++index) {
                    g_harrierRankings[index].score = DecodeArcadeRankingScore(rankings[index].scoreBcd);
                    reinterpret_cast<std::uint8_t *>(&g_harrierRankings[index].initials)[0] = rankings[index].initials[0];
                    reinterpret_cast<std::uint8_t *>(&g_harrierRankings[index].initials)[1] = rankings[index].initials[1];
                    reinterpret_cast<std::uint8_t *>(&g_harrierRankings[index].initials)[2] = rankings[index].initials[2];
                    reinterpret_cast<std::uint8_t *>(&g_harrierRankings[index].initials)[3] = rankings[index].initials[3];
                }
            }
#if SHENMUE_S2_GCC295 && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            RestoreArcadeRenderer();
#else
            if (statisticsMode) {
                const std::uint32_t finalScore = DecodeArcadeRankingScore(reinterpret_cast<const std::uint8_t *>(&session->scoreBcd));
                if (finalScore > score)
                    score = finalScore;
                if (score > g_arcadeStatistics[statisticsMode - 1].highScore)
                    g_arcadeStatistics[statisticsMode - 1].highScore = score;
                g_arcadeStatistics[statisticsMode - 1].games += arcadeWork->creditsUsed;
                g_arcadeStatistics[statisticsMode - 1].time += session->flags[1] >> 1;
                AddFrameCount(static_cast<std::int32_t>(session->flags[1] >> 1));
            }
            dc::sdk::SubmitFrame();
            dc::sdk::SubmitFrame();
            dc::sdk::SubmitFrame();
            SetArcadeInterruptMask(0xe0);
            FlushEventOperandCache();
            SetEventCacheControl(0x105);
            SetArcadeInterruptMask(0);
            kmResetRenderer();
            SetArcadeInterruptMask(0xf0);
#if SHENMUE_S2_GCC295 && defined(SHENMUE_TARGET_S2_DC_EU)
            switch (GetVideoMode()) {
            case 'V':
#else
            switch (static_cast<std::uint32_t>(syCblCheck())) {
            case 1:
#endif
                kmSetDisplayMode(1, 0, 1, 0);
                break;
            case 2:
                kmSetDisplayMode(0x3a, 0, 0, 0);
                kmSetGlobalClipping(0x14, 0xf);
                break;
            case 0:
            default:
                kmSetDisplayMode(0x38, 0, 1, 0);
                kmSetGlobalClipping(0x14, 0xf);
                break;
            }
            SetEventCacheControl(0x105);
            SetArcadeInterruptMask(0);
#endif
            HLib::ValidateOrResetHeap();
        }
        dc::sdk::SubmitFrame();
        Initialization();
    }
    ChangeSystemModule(module->previousModule, 0);
}

namespace {
struct HangOnRankingTable {
    ArcadeRankingRecord records[20];
};
} // namespace

#if SHENMUE_S2_GCC295 && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void SampleModuleNoOp(void *);

namespace {
void ArcadeIdleCallback() {
}
} // namespace

void RestoreArcadeRenderer() {
    dc::sdk::SubmitFrame();
    dc::sdk::RegisterWeatherTaskCallback(ArcadeIdleCallback);
    SetFrameInterruptCallback(ArcadeIdleCallback);
    dc::sdk::SubmitFrame();
    dc::sdk::SubmitFrame();
    SetArcadeInterruptMask(0xe0);
    FlushEventOperandCache();
    SetEventCacheControl(0x105);
    SetArcadeInterruptMask(0);
    kmResetRenderer();
    SetArcadeInterruptMask(0xf0);
#if defined(SHENMUE_TARGET_S2_DC_EU)
    switch (GetVideoMode()) {
    case 'V':
#else
    switch (static_cast<std::uint32_t>(syCblCheck())) {
    case 1:
#endif
        kmSetDisplayMode(1, 0, 1, 0);
        break;
#if defined(SHENMUE_TARGET_S2_DC_EU)
    case 'P':
#else
    case 2:
#endif
        kmSetDisplayMode(0x3a, 0, 1, 0);
        break;
    default:
        kmSetDisplayMode(0x38, 0, 1, 0);
        break;
    }
    kmSetGlobalClipping(20, 15);
    SetEventCacheControl(0x105);
    SetArcadeInterruptMask(0);
    dc::sdk::SubmitFrame();
    dc::sdk::SubmitFrame();
}
#endif

#if SHENMUE_S2_GCC295 && defined(SHENMUE_TARGET_S2_DC_EU)
void ReinitializeVideoMode() {
    dc::sdk::SubmitFrame();
    dc::sdk::SubmitFrame();
    dc::sdk::SubmitFrame();
    SetArcadeInterruptMask(0xe0);
    FlushEventOperandCache();
    SetEventCacheControl(0x105);
    SetArcadeInterruptMask(0);
    kmResetRenderer();
    SetArcadeInterruptMask(0xf0);
    switch (g_videoMode) {
    case 'V':
        kmSetDisplayMode(1, 0, 1, 0);
        break;
    case 'P':
        kmSetDisplayMode(0x3a, 0, 1, 0);
        break;
    default:
        kmSetDisplayMode(0x38, 0, 1, 0);
        break;
    }
    kmSetGlobalClipping(20, 15);
    SetEventCacheControl(0x105);
    SetArcadeInterruptMask(0);
    dc::sdk::SubmitFrame();
    kmResetRenderer();
    dc::sdk::SubmitFrame();
    dc::sdk::SubmitFrame();
    dc::sdk::InitializeRenderingMode();
    dc::sdk::InitializeMT7Materials();
    dc::sdk::SetBackgroundColours(0xff000000U, 0xff000000U, 0xff000000U);
    dc::sdk::SubmitFrame();
    dc::sdk::SubmitFrame();
    InitializeSprites(0, 1);
    dc::sdk::SubmitFrame();
    dc::sdk::SubmitFrame();
    dc::sdk::SubmitFrame();
}
#endif

void GameHangOnModuleCallback(void *taskData) {
    static const char directory[] MODULE_FILES(hangOn) = "hangon";
    static const char emulatorFile[] MODULE_FILES(hangOn) = "hangon.emu";
    static const char programFile[] MODULE_FILES(hangOn) = "HANGON.BIN";

    SystemModuleTaskData *const module = static_cast<SystemModuleTaskData *>(taskData);
#if !SHENMUE_S2_GCC295 || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    std::int32_t launchEmulator = 1;
#endif
    std::uint32_t configuration[0x44 / 4];
    std::uint32_t shared[0x4b4 / 4];
    std::int32_t index;
    std::memset(shared, 0, sizeof(shared));
    {
        std::size_t size = sizeof(configuration);
        std::memset(configuration, 0, size);
    }
    NativeArcadeSession *const session = GetArcadeSessionContext();
    session->result = -1;
    session->mode[0] = 2;
    session->mode[1] = 0;
    session->field0c = 0;
    session->audioBootrom = GetSystemAudioOutputMode();
    session->scoreBcd = 0;
    session->flags[0] = 0;
    session->flags[1] = 0;
#if SHENMUE_S2_GCC295 && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (static_cast<std::int32_t>(module->previousModule) != SHENMUE_SYSTEM_MODULE(Game))
        session->entryId = -1;
    std::int32_t saveRankings = 1;
    if (session->entryId < 0) {
        shared[0] = saveRankings;
        saveRankings = 0;
    }
    {
#else
    std::int32_t previousEntry;
    std::int32_t statisticsMode;
    if (static_cast<std::int32_t>(module->previousModule) == SHENMUE_SYSTEM_MODULE(Game)) {
        if (session->entryId == -1) {
            shared[0] = launchEmulator;
            statisticsMode = 2;
        } else {
            statisticsMode = 1;
        }
    } else {
        session->entryId = -1;
        statisticsMode = 0;
    }
    previousEntry = session->entryId;
    if (launchEmulator) {
#endif
        PrepareArcadeModule(module);
        HLib::ValidateOrResetHeap();
        void *const arena = reinterpret_cast<void *>(kHangOnExecutionRegion);
#if SHENMUE_S2_GCC295 && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        if (HLib::AllocateHeapSpace(arena, 0x750000, ARCADE_HANGON_STORAGE)) {
            ClearArcadeMemory(arena, 0x800000);
#else
        if (HLib::AllocateHeapSpace(arena, 0x760000, ARCADE_HANGON_STORAGE)) {
            ClearArcadeMemory(arena, 0x800000);
#endif
            index = 0;
            dc::sdk::SubmitFrame();
            SnapshotPeripheralInputs();
            SetFrameInterruptCallback(HangOnVblankNullsub);
            dc::sdk::RegisterWeatherTaskCallback(HangOnVblankNullsub);
            dc::sdk::SubmitFrame();
            dc::sdk::SubmitFrame();
            for (; index < 10; ++index)
                dc::sdk::SubmitFrame();
            SetArcadeInterruptMask(0xe0);
            FlushEventOperandCache();
            SetEventCacheControl(0x105);
            SetArcadeInterruptMask(0);
            kmResetRenderer();
            SetArcadeInterruptMask(0xf0);
            SetEventCacheControl(0x105);
            SetArcadeInterruptMask(0);
            dc::sdk::SubmitFrame();
            shenLoadFile(&directory[0], &emulatorFile[0], arena, 0xffffffffU);
            shenLoadFile(&directory[0], &programFile[0], reinterpret_cast<void *>(kHangOnProgramRegion), 0xffffffffU);
#if SHENMUE_S2_GCC295 && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            SOND_FinishAicaDriver();
            if (saveRankings) {
#else
            bool saveRankings;
            if (static_cast<std::int32_t>(module->previousModule) != 7 || session->entryId != -1) {
#endif
                const ArcadeRankingRecord *record = &g_hangOnRankings[0];
                for (index = 0; index < 20; ++index, ++record) {
                    std::uint8_t *const entry = reinterpret_cast<std::uint8_t *>(shared) + (index * 12 + 4);
                    EncodeArcadeRankingScore(static_cast<std::int32_t>(record->score), entry);
                    const std::uint8_t *const initials = reinterpret_cast<const std::uint8_t *>(&record->initials);
#if SHENMUE_S2_GCC295 && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
                    std::uint8_t *dst = entry + 4;
                    *dst++ = initials[0];
                    *dst++ = initials[1];
                    *dst++ = initials[2];
                    *dst = initials[3];
#else
                    entry[4] = initials[0];
                    entry[5] = initials[1];
                    entry[6] = initials[2];
                    entry[7] = initials[3];
#endif
                    *reinterpret_cast<std::uint32_t *>(entry + 8) = record->extra;
                }
#if !SHENMUE_S2_GCC295 || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
                saveRankings = true;
            } else {
                saveRankings = false;
#endif
            }
            g_hangOnModuleBuffers.configuration = configuration;
            g_hangOnModuleBuffers.shared = shared;
            typedef void (*HangOnEntry)(NativeHangOnBuffers *, NativeArcadeSession *);
            reinterpret_cast<HangOnEntry>(kHangOnExecutionRegion + 10)(&g_hangOnModuleBuffers, session);
            const std::uint32_t score = session->scoreBcd;
            session->scoreBcd = (score << 24) | (((score >> 8) & 0xff) << 16) | ((score & 0xff0000U) >> 8) | (score >> 24);
#if !SHENMUE_S2_GCC295 || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            const std::uint32_t decodedScore = DecodeArcadeRankingScore(reinterpret_cast<const std::uint8_t *>(&session->scoreBcd));
#endif
            if (saveRankings) {
                *reinterpret_cast<HangOnRankingTable *>(&g_hangOnRankings[0]) = *reinterpret_cast<const HangOnRankingTable *>(shared + 1);
                for (index = 0; index < 20; ++index)
                    g_hangOnRankings[index].score = DecodeArcadeRankingScore(reinterpret_cast<std::uint8_t *>(shared) + (index * 12 + 4));
            }
#if SHENMUE_S2_GCC295 && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            RestoreArcadeRenderer();
#else
            if (statisticsMode) {
                if (decodedScore > g_arcadeStatistics[statisticsMode + 1].highScore)
                    g_arcadeStatistics[statisticsMode + 1].highScore = decodedScore;
                previousEntry -= session->entryId;
                g_arcadeStatistics[statisticsMode + 1].games += previousEntry;
                g_arcadeStatistics[statisticsMode + 1].time += session->flags[1] >> 1;
                AddFrameCount(static_cast<std::int32_t>(session->flags[1] >> 1));
            }
            dc::sdk::SubmitFrame();
            dc::sdk::SubmitFrame();
            dc::sdk::SubmitFrame();
            SetArcadeInterruptMask(0xe0);
            FlushEventOperandCache();
            SetEventCacheControl(0x105);
            SetArcadeInterruptMask(0);
            kmResetRenderer();
            SetArcadeInterruptMask(0xf0);
            SetEventCacheControl(0x105);
            SetArcadeInterruptMask(0);
            dc::sdk::SubmitFrame();
#endif
            HLib::ValidateOrResetHeap();
        }
        dc::sdk::SubmitFrame();
        Initialization();
    }
    ChangeSystemModule(module->previousModule, 0);
}

#if SHENMUE_IS_DC && SHENMUE_IS_S2
#if SHENMUE_S2_GCC295 && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
static std::int32_t arcadeGameIndex = 0;
#endif

#if SHENMUE_S2_GCC295 && defined(SHENMUE_TARGET_S2_DC_EU)
extern "C" std::int32_t s2_arcade_cable() {
    switch (GetVideoMode()) {
    case 'V':
        return 1;
    case 'P':
        return 2;
    default:
        return 0;
    }
}
#endif

std::int32_t emuSetNextState(std::int32_t state, std::int32_t argument) {
#if SHENMUE_S2_GCC295 && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    const SystemModule modules[4] = {
        SHENMUE_SYSTEM_MODULE(OutRun), SHENMUE_SYSTEM_MODULE(AfterBurner), SHENMUE_SYSTEM_MODULE(HangOn), SHENMUE_SYSTEM_MODULE(SpaceHarrier)};
    const std::int32_t targetScores[4] = {5000000, 500000, 10000000, 10000000};
#else
    const SystemModule modules[4] = {
        SHENMUE_SYSTEM_MODULE(HangOn), SHENMUE_SYSTEM_MODULE(SpaceHarrier), SHENMUE_SYSTEM_MODULE(HangOn), SHENMUE_SYSTEM_MODULE(SpaceHarrier)};
#endif
    std::int32_t result = 0;
    switch (state) {
    case 0:
    case 1:
    case 2:
    case 3:
#if SHENMUE_S2_GCC295 && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        arcadeGameIndex = state;
#endif
        shenQueueChangeModuleAndScene(modules[state], g_actNumber, g_currentMap, argument);
        break;
    case 10:
        g_arcadeSession.entryId = argument;
        result = argument;
        break;
    case 11:
        result = g_arcadeSession.entryId;
        break;
    case 20:
#if SHENMUE_S2_GCC295 && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        result = static_cast<std::int32_t>(DecodeArcadeRankingScore(reinterpret_cast<const std::uint8_t *>(&g_arcadeSession.scoreBcd))) >=
                 targetScores[arcadeGameIndex];
#else
        result = static_cast<std::int32_t>(DecodeArcadeRankingScore(reinterpret_cast<const std::uint8_t *>(&g_arcadeSession.scoreBcd)));
#endif
        break;
    case 21:
        result = static_cast<std::int32_t>(g_arcadeSession.flags[0]);
        break;
    }
    return result;
}
#else
// @verified - d
std::int32_t emuSetNextState(std::int32_t state, std::int32_t argument) {
    const SystemModule modules[4] = {
        SHENMUE_SYSTEM_MODULE(HangOn), SHENMUE_SYSTEM_MODULE(SpaceHarrier), SHENMUE_SYSTEM_MODULE(HangOn), SHENMUE_SYSTEM_MODULE(SpaceHarrier)};
    switch (state) {
    case 0:
    case 1:
    case 2:
    case 3:
        shenQueueChangeModuleAndScene(modules[state], g_actNumber, g_currentMap, argument);
        return 0;
    case 10:
        g_arcadeSession.entryId = argument;
        return argument;
    case 11:
        return g_arcadeSession.entryId;
    case 20:
        return static_cast<std::int32_t>(DecodeArcadeRankingScore(reinterpret_cast<const std::uint8_t *>(&g_arcadeSession.scoreBcd)));
    case 21:
        return static_cast<std::int32_t>(g_arcadeSession.flags[0]);
    default:
        return 0;
    }
}
#endif

void GameAfterBurnerModuleCallback(void *taskData) {
#if SHENMUE_S2_GCC295 && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    static const char directory[] MODULE_FILES(afterBurner) = "burner";
    static const char programFile[] MODULE_FILES(afterBurner) = "ab2.bin";
    static const char romFile[] MODULE_FILES(afterBurner) = "prog.bin";
    static const char textures[] MODULE_FILES(afterBurner) = "ab2_tex.bin";
    static const char soundFile[] MODULE_FILES(afterBurner) = "ab2.snd";
    static const std::uintptr_t programRegion = kArcadeRam + 0xb80000;
#else
    static const char directory[] MODULE_FILES(afterBurner) = "outrun";
    static const char ichiData[] MODULE_FILES(afterBurner) = "ICHIDATA.DC";
    static const char fixData[] MODULE_FILES(afterBurner) = "FIXDATA.DC";
    static const char backgroundData[] MODULE_FILES(afterBurner) = "BGDATA.DC";
    static const char cgData[] MODULE_FILES(afterBurner) = "CGDATA.DC";
    static const char programFile[] MODULE_FILES(afterBurner) = "MAIN.BIN";
#endif

    SystemModuleTaskData *const module = static_cast<SystemModuleTaskData *>(taskData);
    ExecuteAicaCommand(0x100a0, 0, 0);
#if SHENMUE_S2_GCC295 && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    std::int32_t saveRankings;
#endif
#if !SHENMUE_S2_GCC295 || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    std::int32_t launchEmulator = 0;
#endif
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    ArcadeRankingExtra extra;
#endif
    NativeLongArcadeWork work;
    NativeLongArcadeWork *const arcadeWork = &work;
    NativeLongArcadeRanking *const rankings = work.rankings;
    std::memset(&work, 0, sizeof(work));
#if SHENMUE_S2_GCC295 && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    CopyBytes(rankings, kAfterBurnerDefaultRankings, sizeof(kAfterBurnerDefaultRankings));
#endif
    NativeArcadeSession *const session = GetArcadeSessionContext();
    session->result = -1;
    session->mode[0] = 2;
    session->mode[1] = 0;
    session->field0c = 0;
    session->audioBootrom = GetSystemAudioOutputMode();
    session->scoreBcd = 0;
    session->flags[0] = 0;
    session->flags[1] = 0;
#if SHENMUE_S2_GCC295 && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (static_cast<std::int32_t>(module->previousModule) != SHENMUE_SYSTEM_MODULE(Game))
        session->entryId = -1;
    saveRankings = 1;
    if (session->entryId < 0) {
        CopyBytes(rankings, kAfterBurnerSessionRankings, sizeof(kAfterBurnerSessionRankings));
        saveRankings = 0;
    }
    {
#else
    std::int32_t previousCredits;
    std::int32_t statisticsMode;
    if (static_cast<std::int32_t>(module->previousModule) == SHENMUE_SYSTEM_MODULE(Game)) {
        if (session->entryId == -1) {
            CopyBytes(rankings, kAfterBurnerSessionRankings, sizeof(kAfterBurnerSessionRankings));
            statisticsMode = 2;
        } else {
            statisticsMode = 1;
        }
    } else {
        session->entryId = -1;
        statisticsMode = 0;
    }
    previousCredits = session->entryId;
    if (launchEmulator) {
#endif
        PrepareArcadeModule(module);
        HLib::ValidateOrResetHeap();
        void *const arena = reinterpret_cast<void *>(kArcadeExecutionRegion);
#if SHENMUE_S2_GCC295 && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        if (HLib::AllocateHeapSpace(arena, 0x7a0000, shen_name(SHEN_NAME(BURN)))) {
            ClearArcadeMemory(arena, 0x840000);
#else
        if (HLib::AllocateHeapSpace(arena, 0x760000, shen_name(SHEN_NAME(HARR)))) {
            ClearArcadeMemory(arena, 0x800000);
#endif
            dc::sdk::SubmitFrame();
            SnapshotPeripheralInputs();
            dc::sdk::RegisterWeatherTaskCallback(AfterBurnerVblankNullsub);
            SetFrameInterruptCallback(AfterBurnerVblankNullsub);
            dc::sdk::SubmitFrame();
            dc::sdk::SubmitFrame();
            for (std::int32_t frame = 0; frame < 10; ++frame)
                dc::sdk::SubmitFrame();
#if SHENMUE_S2_GCC295 && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            SetArcadeInterruptMask(0xe0);
            FlushEventOperandCache();
            SetEventCacheControl(0x105);
            SetArcadeInterruptMask(0);
            kmResetRenderer();
            SetArcadeInterruptMask(0xf0);
#if defined(SHENMUE_TARGET_S2_DC_EU)
            switch (GetVideoMode()) {
            case 'V':
#else
            switch (static_cast<std::uint32_t>(syCblCheck())) {
            case 1:
#endif
                kmSetDisplayMode(1, 0, 0, 0);
                kmSetGlobalClipping(20, 15);
                break;
#if defined(SHENMUE_TARGET_S2_DC_EU)
            case 'P':
#else
            case 2:
#endif
                kmSetDisplayMode(2, 0, 0, 0);
                kmSetGlobalClipping(10, 7);
                break;
#if !defined(SHENMUE_TARGET_S2_DC_EU)
            case 0:
#endif
            default:
                kmSetDisplayMode(0, 0, 0, 0);
                kmSetGlobalClipping(10, 7);
                break;
            }
            SetEventCacheControl(0x105);
            SetArcadeInterruptMask(0);
#else
            SetArcadeInterruptMask(0xe0);
            FlushEventOperandCache();
            SetEventCacheControl(0x105);
            SetArcadeInterruptMask(0);
            kmResetRenderer();
            SetArcadeInterruptMask(0xf0);
            switch (static_cast<std::uint32_t>(syCblCheck())) {
            case 1:
                kmSetDisplayMode(1, 0, 0, 0);
                break;
            case 2:
                kmSetDisplayMode(2, 0, 0, 0);
                break;
            case 0:
            default:
                kmSetDisplayMode(0, 0, 0, 0);
                break;
            }
            SetEventCacheControl(0x105);
            SetArcadeInterruptMask(0);
#endif
            dc::sdk::SubmitFrame();
#if SHENMUE_S2_GCC295 && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            shenLoadFile(&directory[0], &programFile[0], reinterpret_cast<void *>(programRegion), 0xffffffffU);
            shenLoadFile(&directory[0], &romFile[0], reinterpret_cast<void *>(kArcadeRam + 0xa80000), 0xffffffffU);
            shenLoadFile(&directory[0], &textures[0], reinterpret_cast<void *>(kArcadeRam + 0x600000), 0xffffffffU);
            shenLoadFile(&directory[0], &soundFile[0], reinterpret_cast<void *>(kArcadeProgramRegion), 0xffffffffU);
#else
            shenLoadFile(&directory[0], &ichiData[0], reinterpret_cast<void *>(0xa492c000), 0xffffffffU);
            shenLoadFile(&directory[0], &fixData[0], reinterpret_cast<void *>(0xa494c000), 0xffffffffU);
            shenLoadFile(&directory[0], &backgroundData[0], reinterpret_cast<void *>(0xa4954000), 0xffffffffU);
            shenLoadFile(&directory[0], &cgData[0], reinterpret_cast<void *>(0x0c500000), 0xffffffffU);
            shenLoadFile(&directory[0], &programFile[0], reinterpret_cast<void *>(kArcadeProgramRegion), 0xffffffffU);
#endif
#if SHENMUE_S2_GCC295 && !SHENMUE_DC_HOST
            std::memcpy(arena, s2_after_burner_imports, 0x1000);
#else
            BindArcadeHostImports(false);
#endif
#if SHENMUE_S2_GCC295 && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            SOND_FinishAicaDriver();
            if (saveRankings) {
#else
            bool saveRankings;
            if (static_cast<std::int32_t>(module->previousModule) != SHENMUE_SYSTEM_MODULE(Game) || session->entryId != -1) {
#endif
                for (std::int32_t index = 0; index < 20; ++index) {
                    EncodeArcadeRankingScore(static_cast<std::int32_t>(g_afterBurnerRankings[index].score), rankings[index].scoreBcd);
                    rankings[index].initials[0] = reinterpret_cast<const std::uint8_t *>(&g_afterBurnerRankings[index].initials)[0];
                    rankings[index].initials[1] = reinterpret_cast<const std::uint8_t *>(&g_afterBurnerRankings[index].initials)[1];
                    rankings[index].initials[2] = reinterpret_cast<const std::uint8_t *>(&g_afterBurnerRankings[index].initials)[2];
                    rankings[index].initials[3] = reinterpret_cast<const std::uint8_t *>(&g_afterBurnerRankings[index].initials)[3];
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                    extra.value = g_afterBurnerRankings[index].extra;
                    rankings[index].extra[0] = extra.bytes[0];
                    rankings[index].extra[1] = extra.bytes[1];
                    rankings[index].extra[2] = extra.bytes[2];
                    rankings[index].extra[3] = extra.bytes[3];
#endif
                }
#if !SHENMUE_S2_GCC295 || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
                saveRankings = true;
            } else {
                saveRankings = false;
#endif
            }
#if SHENMUE_S2_GCC295 && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            arcadeWork->credits = session->entryId;
            SetEventCacheControl(0x800);
            // Reset both SH-4 user break channels before starting the module.
            *reinterpret_cast<volatile std::uint32_t *>(0xff200000) = 0;
            *reinterpret_cast<volatile std::uint8_t *>(0xff200004) = 0;
            *reinterpret_cast<volatile std::uint16_t *>(0xff200008) = 0;
            *reinterpret_cast<volatile std::uint8_t *>(0xff000014) = 0;
            *reinterpret_cast<volatile std::uint32_t *>(0xff20000c) = 0;
            *reinterpret_cast<volatile std::uint8_t *>(0xff200010) = 0;
            *reinterpret_cast<volatile std::uint16_t *>(0xff200014) = 0;
            *reinterpret_cast<volatile std::uint8_t *>(0xff000018) = 0;
            *reinterpret_cast<volatile std::uint32_t *>(0xff200018) = 0;
            *reinterpret_cast<volatile std::uint32_t *>(0xff20001c) = 0;
            *reinterpret_cast<volatile std::uint16_t *>(0xff200020) = 0;
            typedef void (*ArcadeEntry)(NativeLongArcadeWork *, NativeArcadeSession *);
            reinterpret_cast<ArcadeEntry>(programRegion)(&work, session);
            const std::uint32_t score = session->scoreBcd;
            session->scoreBcd = (score << 24) | (((score >> 8) & 0xff) << 16) | ((score & 0xff0000) >> 8) | (score >> 24);
#else
            arcadeWork->credits = session->entryId;
            typedef void (*ArcadeEntry)(NativeLongArcadeWork *, NativeArcadeSession *);
            reinterpret_cast<ArcadeEntry>(kArcadeProgramRegion)(&work, session);
            session->entryId = previousCredits - arcadeWork->creditsUsed;
            std::uint32_t score = DecodeArcadeRankingScore(arcadeWork->lastScoreBcd);
#endif
            if (saveRankings) {
                for (std::int32_t index = 0; index < 20; ++index) {
                    g_afterBurnerRankings[index].score = DecodeArcadeRankingScore(rankings[index].scoreBcd);
                    reinterpret_cast<std::uint8_t *>(&g_afterBurnerRankings[index].initials)[0] = rankings[index].initials[0];
                    reinterpret_cast<std::uint8_t *>(&g_afterBurnerRankings[index].initials)[1] = rankings[index].initials[1];
                    reinterpret_cast<std::uint8_t *>(&g_afterBurnerRankings[index].initials)[2] = rankings[index].initials[2];
                    reinterpret_cast<std::uint8_t *>(&g_afterBurnerRankings[index].initials)[3] = rankings[index].initials[3];
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                    extra.bytes[0] = rankings[index].extra[0];
                    extra.bytes[1] = rankings[index].extra[1];
                    extra.bytes[2] = rankings[index].extra[2];
                    extra.bytes[3] = rankings[index].extra[3];
                    g_afterBurnerRankings[index].extra = extra.value;
#endif
                }
            }
#if !SHENMUE_S2_GCC295 || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            if (statisticsMode) {
                const std::uint32_t finalScore = DecodeArcadeRankingScore(reinterpret_cast<const std::uint8_t *>(&session->scoreBcd));
                if (finalScore > score)
                    score = finalScore;
                if (score > g_arcadeStatistics[statisticsMode - 1].highScore)
                    g_arcadeStatistics[statisticsMode - 1].highScore = score;
                g_arcadeStatistics[statisticsMode - 1].games += arcadeWork->creditsUsed;
                g_arcadeStatistics[statisticsMode - 1].time += session->flags[1] >> 1;
                AddFrameCount(static_cast<std::int32_t>(session->flags[1] >> 1));
            }
            dc::sdk::SubmitFrame();
            dc::sdk::SubmitFrame();
            dc::sdk::SubmitFrame();
            SetArcadeInterruptMask(0xe0);
            FlushEventOperandCache();
            SetEventCacheControl(0x105);
            SetArcadeInterruptMask(0);
            kmResetRenderer();
            SetArcadeInterruptMask(0xf0);
            switch (static_cast<std::uint32_t>(syCblCheck())) {
            case 1:
                kmSetDisplayMode(1, 0, 1, 0);
                break;
            case 2:
                kmSetDisplayMode(0x3a, 0, 0, 0);
                kmSetGlobalClipping(0x14, 0xf);
                break;
            case 0:
            default:
                kmSetDisplayMode(0x38, 0, 1, 0);
                kmSetGlobalClipping(0x14, 0xf);
                break;
            }
            SetEventCacheControl(0x105);
            SetArcadeInterruptMask(0);
#else
            RestoreArcadeRenderer();
#endif
            HLib::ValidateOrResetHeap();
        }
        dc::sdk::SubmitFrame();
        Initialization();
    }
    ChangeSystemModule(module->previousModule, 0);
}
#endif

#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM) && (SHENMUE_S2_GCC295 || !defined(SHENMUE_TARGET_S2_DC_EU))
extern std::int32_t g_discChangeCompleted;
extern std::int32_t g_titleMovieDiscRequested;
void ChangeToMovieTask(std::int32_t movie);
void RestoreSavedGameState();
#endif

namespace {
extern "C" void njSetBackColor(std::uint32_t first, std::uint32_t second, std::uint32_t third);

// @verified - d
void ModuleNoOp(void *) {
}

#if !SHENMUE_S2_GCC295 || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
// @verified - d
void SampleModuleNoOp(void *) {
}
#endif

// @verified - d
void DiagnosticBackgroundNoOp(void *) {
}

// @verified - d
void DiagnosticBackgroundModule(void *) {
    njSetBackColor(0xff00af00, 0xffaf0000, 0xff0000af);
    HLib::SetCurrentTaskTo(DiagnosticBackgroundNoOp);
}

// @verified - d
void ChangeToTitleControlTask(void *) {
    ChangeSystemModule(SHENMUE_SYSTEM_MODULE(Title), 0);
}

void ChangeModuleTask_Hot(void *taskData) {
    InitializeShenmue();
#if SHENMUE_S2_GCC295 && defined(SHENMUE_TARGET_S2_DC_EU)
    ResetPalPresentationOverride();
#endif
    const SystemModuleTaskData *const module = static_cast<SystemModuleTaskData *>(taskData);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM) || (defined(SHENMUE_TARGET_S2_DC_EU) && !SHENMUE_S2_GCC295)
    if (module->previousModule == SHENMUE_SYSTEM_MODULE(Cold))
        ChangeSystemModule(SHENMUE_SYSTEM_MODULE(Logo), 0);
    else
        ChangeSystemModule(SHENMUE_SYSTEM_MODULE(Title), 0);
#else
    if (module->previousModule == SHENMUE_SYSTEM_MODULE(Cold)) {
        if (g_discChangeCompleted) {
            if (g_titleMovieDiscRequested) {
                g_titleMovieDiscRequested = 0;
                ChangeToMovieTask(0);
            } else {
                RestoreSavedGameState();
                g_gamePauseState = 0;
                ChangeSystemModule(SHENMUE_SYSTEM_MODULE(Game), 0);
            }
        } else {
#if SHENMUE_S2_GCC295 && defined(SHENMUE_TARGET_S2_DC_EU)
            ChangeSystemModule(SystemModule_PalDisplay, 0);
#else
            ChangeSystemModule(SHENMUE_SYSTEM_MODULE(Logo), 0);
#endif
        }
    } else {
        ChangeSystemModule(SHENMUE_SYSTEM_MODULE(Title), 0);
    }
    g_discChangeCompleted = 0;
    g_titleMovieDiscRequested = 0;
#endif
}

} // namespace

#if SHENMUE_S2_GCC295
const SystemModuleDefinition systemModuleDefinitions[SystemModule_Count] = {
#else
const std::array<SystemModuleDefinition, static_cast<std::size_t>(SystemModule::Count)> systemModuleDefinitions {{
#endif
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    {COLB_Module, SHENMUE_SYSTEM_MODULE_NULL, reinterpret_cast<void *>(kModuleExecutionRegion)},
#else
    {SHENMUE_SYSTEM_MODULE_NULL, SHENMUE_SYSTEM_MODULE_NULL, reinterpret_cast<void *>(kModuleExecutionRegion)},
#endif
    {ChangeModuleTask_Init, SHENMUE_SYSTEM_MODULE_NULL, reinterpret_cast<void *>(kModuleExecutionRegion)},
    {ChangeToTitleControlTask, SHENMUE_SYSTEM_MODULE_NULL, reinterpret_cast<void *>(kModuleExecutionRegion)},
    {ChangeModuleTask_Hot, SHENMUE_SYSTEM_MODULE_NULL, reinterpret_cast<void *>(kModuleExecutionRegion)},
    {TitleModule, SHENMUE_SYSTEM_MODULE_NULL, reinterpret_cast<void *>(kModuleExecutionRegion)},
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    {DiagnosticBackgroundModule, SHENMUE_SYSTEM_MODULE_NULL, reinterpret_cast<void *>(kModuleExecutionRegion)},
    {ModuleNoOp, SHENMUE_SYSTEM_MODULE_NULL, reinterpret_cast<void *>(kModuleExecutionRegion)},
#else
    {SHENMUE_SYSTEM_MODULE_NULL, SHENMUE_SYSTEM_MODULE_NULL, reinterpret_cast<void *>(kModuleExecutionRegion)},
#endif
    {GameSys, SHENMUE_SYSTEM_MODULE_NULL, reinterpret_cast<void *>(kModuleExecutionRegion)},
    {SampleModuleNoOp, SHENMUE_SYSTEM_MODULE_NULL, reinterpret_cast<void *>(kModuleExecutionRegion)},
    {GameOutRunModuleCallback, SHENMUE_SYSTEM_MODULE_NULL, reinterpret_cast<void *>(kModuleExecutionRegion)},
    {GameAfterBurnerModuleCallback, SHENMUE_SYSTEM_MODULE_NULL, reinterpret_cast<void *>(kModuleExecutionRegion)},
    {GameHangOnModuleCallback, SHENMUE_SYSTEM_MODULE_NULL, reinterpret_cast<void *>(kModuleExecutionRegion)},
    {GameSpaceHarrierModuleCallback, SHENMUE_SYSTEM_MODULE_NULL, reinterpret_cast<void *>(kModuleExecutionRegion)},
    {StaffRoll, SHENMUE_SYSTEM_MODULE_NULL, reinterpret_cast<void *>(kModuleExecutionRegion)},
    {reinterpret_cast<HLib::TaskCallback>(kExternalModuleExecutionRegion), SHENMUE_SYSTEM_MODULE_NULL,
        reinterpret_cast<void *>(kExternalModuleExecutionRegion)},
    {reinterpret_cast<HLib::TaskCallback>(kExternalModuleExecutionRegion), SHENMUE_SYSTEM_MODULE_NULL,
        reinterpret_cast<void *>(kExternalModuleExecutionRegion)},
    {reinterpret_cast<HLib::TaskCallback>(kExternalModuleExecutionRegion), SHENMUE_SYSTEM_MODULE_NULL,
        reinterpret_cast<void *>(kExternalModuleExecutionRegion)},
    {reinterpret_cast<HLib::TaskCallback>(kExternalModuleExecutionRegion), SHENMUE_SYSTEM_MODULE_NULL,
        reinterpret_cast<void *>(kExternalModuleExecutionRegion)},
    {reinterpret_cast<HLib::TaskCallback>(kExternalModuleExecutionRegion), SHENMUE_SYSTEM_MODULE_NULL,
        reinterpret_cast<void *>(kExternalModuleExecutionRegion)},
    {reinterpret_cast<HLib::TaskCallback>(kExternalModuleExecutionRegion), SHENMUE_SYSTEM_MODULE_NULL,
        reinterpret_cast<void *>(kExternalModuleExecutionRegion)},
    {reinterpret_cast<HLib::TaskCallback>(kExternalModuleExecutionRegion), SHENMUE_SYSTEM_MODULE_NULL,
        reinterpret_cast<void *>(kExternalModuleExecutionRegion)},
    {reinterpret_cast<HLib::TaskCallback>(kExternalModuleExecutionRegion), SHENMUE_SYSTEM_MODULE_NULL,
        reinterpret_cast<void *>(kExternalModuleExecutionRegion)},
    {reinterpret_cast<HLib::TaskCallback>(kExternalModuleExecutionRegion), SHENMUE_SYSTEM_MODULE_NULL,
        reinterpret_cast<void *>(kExternalModuleExecutionRegion)},
    {reinterpret_cast<HLib::TaskCallback>(kExternalModuleExecutionRegion), SHENMUE_SYSTEM_MODULE_NULL,
        reinterpret_cast<void *>(kExternalModuleExecutionRegion)},
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    {ModuleNoOp, SHENMUE_SYSTEM_MODULE_NULL, reinterpret_cast<void *>(kModuleExecutionRegion)},
    {DiscChangeModule, SHENMUE_SYSTEM_MODULE_NULL, reinterpret_cast<void *>(kModuleExecutionRegion)},
#if SHENMUE_S2_GCC295 && defined(SHENMUE_TARGET_S2_DC_EU)
    {PalDisplayModule, SHENMUE_SYSTEM_MODULE_NULL, reinterpret_cast<void *>(kModuleExecutionRegion)},
#endif
#else
    {reinterpret_cast<HLib::TaskCallback>(MapVertexCacheNullsub), SHENMUE_SYSTEM_MODULE_NULL, reinterpret_cast<void *>(kModuleExecutionRegion)},
#endif
#if SHENMUE_S2_GCC295
};
#else
}};

#endif
void ResetHangOnRankings();
void ResetSpaceHarrierRankings();
void ResetOutRunRankings();
void ResetAfterBurnerRankings();

// @verified - d
void ResetArcadeRankings() {
    ResetHangOnRankings();
    ResetSpaceHarrierRankings();
    ResetOutRunRankings();
    ResetAfterBurnerRankings();
}

// @verified - d
std::uint32_t DecodeArcadeRankingScore(const std::uint8_t *digits) {
    const std::int32_t weights[8] = {10000000, 1000000, 100000, 10000, 1000, 100, 10, 1};
    std::uint32_t score = 0;
    for (std::int32_t index = 0; index < 4; ++index) {
        score += (digits[index] >> 4) * weights[index * 2];
        score += (digits[index] & 15) * weights[index * 2 + 1];
    }
    return score;
}

#if SHENMUE_IS_DC && SHENMUE_IS_S2 && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void FinishStreamingAudio();
void RestartDiscFileSystem();
void InitSceneEffects();
void ResetMapRenderState();
HLib::Task *QueueWindowTask(std::uint8_t nextFunctionIndex);
HLib::Task *Queue_SCF_Callback_ScreenFilmTaskEntry(std::uint8_t nextFunctionIndex);
void WaitForNextTask_0(HLib::Task *filmTask, std::int32_t mode, std::uint32_t durationFrames);
std::int32_t ReadTitleSpriteTextures(const void *source, std::uint32_t size, std::int32_t *textures);

std::int8_t kDiscChangeDigits[5][4] = {{0, -2, -1, 2}, {5, -1, -1, 1}, {6, 0, -2, 3}, {9, 10, 11, 3}, {7, 8, -1, 2}};
static const char discChange4[] MODULE_FILES(discChange) = "DISCCHG4.GZ";
static const char discChange3[] MODULE_FILES(discChange) = "DISCCHG3.GZ";
static const char discChange2[] MODULE_FILES(discChange) = "DISCCHG2.GZ";
static const char discChange1[] MODULE_FILES(discChange) = "DISCCHG1.GZ";
const char *kDiscChangeFiles[4] = {&discChange1[0], &discChange2[0], &discChange3[0], &discChange4[0]};
std::int32_t g_discChangeCompleted = 0;
#if !SHENMUE_S2_GCC295
std::int32_t g_discChangeActive;
#endif

void DiscChangeInitTask(void *taskData);
void DiscChangeWaitTask(void *taskData);
void DiscChangeDrawTask(void *parameter);
void LoadDiscChangeTextures(DiscChangeDraw *draw, std::uint32_t disc);
void SetDiscChangeState(HLib::Task **work, std::int32_t state);

void DiscChangeModule(void *) {
    g_frameRateVblankInterval = 1;
    ExecuteAicaCommand(0x100a0, 0, 0);
    dc::sdk::njSetBackColor(0xff000000U, 0xff000000U, 0xff000000U);
    InitSceneEffects();
    const shen_name map = g_currentMap;
    g_currentMap = SHEN_NAME4('D', 'S', 'C', 'C');
    ResetMapRenderState();
    g_currentMap = map;
    HLib::SetCurrentTaskTo(DiscChangeInitTask);
}

void SetDiscChangeActive(std::int32_t active) {
#if SHENMUE_S2_GCC295
    g_gamePauseState = active;
#else
    g_discChangeActive = active;
#endif
}

void DiscChangeInitTask(void *taskData) {
    HLib::Task **const work = static_cast<HLib::Task **>(static_cast<SystemModuleTaskData *>(taskData)->work);
    work[1] = HLib::EnqueueTaskWithParameter(DiscChangeDrawTask, 8, 0, sizeof(DiscChangeDraw), SHEN_NAME4('D', 'C', 'H', 'G'));
    DiscChangeDraw *const draw = static_cast<DiscChangeDraw *>(HLib::GetTaskParameter(work[1]));
    draw->screen = 0;
    draw->fade = 1.0f;
    HLib::SetupTimedTask(work[1], 1);
    work[2] = QueueWindowTask(2);
    work[0] = Queue_SCF_Callback_ScreenFilmTaskEntry(8);
    WaitForNextTask_0(work[0], 0, 30);
    LoadDiscChangeTextures(draw, GetDiscChangeNumber() - 1);
    SetDiscChangeState(work, 0);
    SetDiscTrayCheckDisabled(1);
    SetDiscChangeActive(0);
    HLib::SetCurrentTaskTo(DiscChangeWaitTask);
    HLib::SetupTaskDelay(30);
}

void DiscChangeTrayTask(void *taskData);

void DiscChangeWaitTask(void *taskData) {
    HLib::Task **const work = static_cast<HLib::Task **>(static_cast<SystemModuleTaskData *>(taskData)->work);
    DiscChangeDraw *const draw = static_cast<DiscChangeDraw *>(HLib::GetTaskParameter(work[1]));
    const std::int32_t status = GetDiscErrorStatus();
    if ((g_inputBuffer[0].pressedPriority & 0x80U) && !(draw->fade < 1.0f)) {
        draw->fade = 0.0f;
        if (--draw->screen < 0)
            draw->screen = 2;
    }
    switch (status) {
    case GDD_ERR_TRAYOPEND:
        SetDiscChangeActive(1);
        break;
    case GDD_ERR_CHECKBUSY:
        HLib::SetCurrentTaskTo(DiscChangeTrayTask);
        break;
    }
}

void DiscChangeCheckTask(void *taskData);
void DiscChangeVerifyTask(void *taskData);

void DiscChangeTrayTask(void *taskData) {
    SystemModuleTaskData *const module = static_cast<SystemModuleTaskData *>(taskData);
    const std::int32_t status = GetDiscErrorStatus();
    SetDiscChangeState(static_cast<HLib::Task **>(module->work), 1);
    switch (status) {
    case GDD_ERR_UNITATTENT:
        HLib::SetCurrentTaskTo(DiscChangeVerifyTask);
        break;
    case GDD_ERR_TRAYOPEND:
        SetDiscChangeActive(1);
        SetDiscChangeState(static_cast<HLib::Task **>(module->work), 0);
        HLib::SetCurrentTaskTo(DiscChangeWaitTask);
        break;
    case GDD_ERR_NOREADABLE:
    case GDD_ERR_PROTECT:
    case GDD_ERR_ILLREQ:
    case GDD_ERR_MEDIA:
    case GDD_ERR_NOTREADY:
        HLib::SetCurrentTaskTo(DiscChangeCheckTask);
        break;
    }
}

void DiscChangeCheckTask(void *taskData) {
    SystemModuleTaskData *const module = static_cast<SystemModuleTaskData *>(taskData);
    const std::int32_t status = GetDiscErrorStatus();
    SetDiscChangeState(static_cast<HLib::Task **>(module->work), 3);
    if (status == GDD_ERR_TRAYOPEND) {
        SetDiscChangeState(static_cast<HLib::Task **>(module->work), 0);
        HLib::SetCurrentTaskTo(DiscChangeWaitTask);
    }
}

void DiscChangeCompleteTask(void *taskData);

void DiscChangeVerifyTask(void *taskData) {
    SystemModuleTaskData *const module = static_cast<SystemModuleTaskData *>(taskData);
    const std::int32_t disc = CheckInsertedDisc();
    if (disc < 0)
        SetDiscChangeState(static_cast<HLib::Task **>(module->work), 1);
    else if (disc > 0 && GetDiscChangeNumber() == disc)
        HLib::SetCurrentTaskTo(DiscChangeCompleteTask);
    else {
        SetDiscChangeState(static_cast<HLib::Task **>(module->work), 2);
        GetDiscErrorStatus();
        HLib::SetCurrentTaskTo(DiscChangeWaitTask);
    }
}

void DiscChangeCompleteTask(void *) {
    FinishStreamingAudio();
    FinishAica();
    HLib::InitializeAllocator();
    RestartDiscFileSystem();
    g_discChangeCompleted = 1;
    SetDiscChangeActive(0);
    ChangeSystemModule(SHENMUE_SYSTEM_MODULE(Cold), 0);
}

void LoadDiscChangeTextures(DiscChangeDraw *draw, std::uint32_t disc) {
    for (std::int32_t index = 0; index < 4; ++index)
        draw->textures[index] = -1;
    if (disc > 3)
        disc = 0;
#if defined(SHENMUE_TARGET_S2_DC_EU)
    void *const file = shenLoadCompressedFile(GetLocalizedSpriteDirectory(), kDiscChangeFiles[disc], SHEN_NAME4('D', 'I', 'C', 'G'));
#else
    void *const file = shenLoadCompressedFile(Filepath_Gen(FilepathGenMode::SpriteDirectory), kDiscChangeFiles[disc], SHEN_NAME4('D', 'I', 'C', 'G'));
#endif
    if (file) {
        ReadTitleSpriteTextures(file, HLib::GetTaskDataSize(file), draw->textures);
        HLib::FreeTaskData(file);
    }
}

void SetDiscChangeState(HLib::Task **work, std::int32_t state) {
    static_cast<DiscChangeDraw *>(HLib::GetTaskParameter(work[1]))->state = state;
}

// @verified - d
void DrawDiscChangeDigit(std::int32_t digit, float y, DiscChangeDraw *draw) {
    LegacySpritePacket packet;
    INIT_LEGACY_SPRITE_PACKET(packet);
    packet.quad.flags |= 0x400U;
    const float bottom = (17 - digit) * 30.0f / 512.0f;
    const float top = (16 - digit) * 30.0f / 512.0f;
    AdjustScreenAspectRatio(packet.quad, static_cast<ScreenAlignment>(5), 320, static_cast<std::int32_t>(y), 512, 30);
    packet.uv[0] = 0.0f;
    packet.uv[1] = top;
    packet.uv[2] = 1.0f;
    packet.uv[3] = bottom;
    DrawLegacySpritePacket(packet, static_cast<std::uint32_t>(draw->textures[1]), -1.9f);
}

void DrawDiscChangeScreen(DiscChangeDraw *draw) {
    LegacySpritePacket packet;
    std::int32_t front;
    std::int32_t back;
    if (draw->fade < 1.0f)
        draw->fade += 0.005f;
    if (!(draw->fade < 1.0f))
        draw->fade = 1.0f;
    const std::uint8_t alpha = static_cast<std::uint8_t>(draw->fade * 255.0f);
    switch (draw->screen) {
    case 0:
        front = draw->textures[0];
        back = draw->textures[2];
        break;
    case 1:
        front = draw->textures[2];
        back = draw->textures[3];
        break;
    case 2:
        front = draw->textures[3];
        back = draw->textures[0];
        break;
    default:
        front = back = -1;
        break;
    }
    if (front >= 0) {
        INIT_LEGACY_SPRITE_PACKET(packet);
        packet.colour = (static_cast<std::uint32_t>(alpha) << 24) | 0xffffffU;
        packet.quad.flags |= 0x400U;
        AdjustScreenAspectRatio(packet.quad, static_cast<ScreenAlignment>(5), 320, 240, 1024, 512);
        DrawLegacySpritePacket(packet, static_cast<std::uint32_t>(front), -2.9f);
        if (back >= 0 && draw->fade < 1.0f) {
            packet.colour = (static_cast<std::uint32_t>(static_cast<std::uint8_t>((1.0f - draw->fade) * 255.0f)) << 24) | 0xffffffU;
            DrawLegacySpritePacket(packet, static_cast<std::uint32_t>(back), -3.0f);
        }
    }
}

// @verified - d
void DiscChangeDrawTask(void *parameter) {
    DiscChangeDraw *const draw = static_cast<DiscChangeDraw *>(parameter);
    DrawDiscChangeScreen(draw);
    const std::int8_t *const digits = kDiscChangeDigits[draw->state];
    float y = 400 - (digits[3] - 1) * 15;
    for (std::int32_t index = 0; index < 3; ++index, y += 30.0f) {
        if (digits[index] == -1)
            continue;
        if (digits[index] == -2) {
            if (GetDiscChangeNumber() > 0 && GetDiscChangeNumber() <= 4)
                DrawDiscChangeDigit(GetDiscChangeNumber(), y, draw);
            else
                DrawDiscChangeDigit(1, y, draw);
        } else {
            DrawDiscChangeDigit(digits[index], y, draw);
        }
    }
}

#endif

#undef MODULE_FILES

} // namespace s2
} // namespace shenmue

#endif
