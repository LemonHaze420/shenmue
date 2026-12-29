#include "shenmue_dc.h"
#define ENUM_VALUE(type, name) name
#include "s1/modules/harrier_retail_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "platform/dc/aica_dc.h"
#include "platform/dc/aica_stream_dc.h"
#include "platform/dc/ninja_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/arcade_scores_dc.h"
#include "s1/boot_dc.h"
#include "s1/character_models_retail_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/gzip_decode_dc.h"
#include "s1/input_dc.h"
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
#include "s1/initialization_dc.h"
#endif
#include "s1/player_stats_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/task/time_dc.h"
#include <sg_gd.h>
#include <string.h>

int32_t kmStartVertexStrip(KMVERTEXBUFFDESC *buffer);
int32_t kmSetVertex(KMVERTEXBUFFDESC *buffer, const void *vertices, int32_t type, int32_t bytes);
int32_t kmSetPaletteMode(uint32_t mode);
int32_t kmSetPaletteData(const uint32_t *colours);
int32_t kmSetPixelClipping(int32_t left, int32_t top, int32_t right, int32_t bottom);
int32_t kmSetEORCallback(void (*callback)(void *), void *parameter);
int32_t kmRenderTexture(KMSURFACEDESC *surface);
int32_t kmSetGlobalClipping(int32_t width, int32_t height);
int32_t kmChangeDisplayFilterMode(uint32_t format, uint32_t dither, uint32_t antiAlias);
int32_t kmSetDisplayMode(uint32_t mode, int32_t format, uint32_t dither, uint32_t antiAlias);
int32_t kmSetUserClipping(KMVERTEXBUFFDESC *buffer, int32_t type, int32_t left, int32_t top, int32_t right, int32_t bottom);
int32_t kmSetAutoSortMode(int32_t enabled);
int32_t kmSetHSyncCallback(void (*callback)(void *), void *parameter);
int32_t kmSetHSyncLine(int32_t line);
int32_t kmGetCurrentScanline(int32_t *line);
int32_t kmSetEndOfVertexCallback(void (*callback)(void *), void *parameter);
int32_t kmResetRenderer();
int32_t syCblCheck();

void ReleaseWeatherTextureSurfaces();

const SHEN_ARRAY(uintptr_t, kHarrierHostImportCount, g_harrierHostImports) = {((uintptr_t)(kmRender)), ((uintptr_t)(kmFlipFrameBuffer)),
    ((uintptr_t)(&g_renderSubmissionActive)), ((uintptr_t)(kmProcessVertexRenderState)), ((uintptr_t)(kmSetVertexRenderState)),
    ((uintptr_t)(&g_ninjaCurrentContext)), ((uintptr_t)(kmStartVertexStrip)), ((uintptr_t)(kmSetVertex)), ((uintptr_t)(kmSetPaletteMode)),
    ((uintptr_t)(kmSetPaletteData)), ((uintptr_t)(ExecutePeripheralServer)), ((uintptr_t)(g_packedPeripheralState)), ((uintptr_t)(kmSetPixelClipping)),
    ((uintptr_t)(kmSetEORCallback)), ((uintptr_t)(kmRenderTexture)), ((uintptr_t)(kmSetGlobalClipping)), ((uintptr_t)(kmChangeDisplayFilterMode)),
    ((uintptr_t)(kmSetDisplayMode)), ((uintptr_t)(syCblCheckCable)), ((uintptr_t)(InitializeSystem)), ((uintptr_t)(g_systemConfiguration)),
    ((uintptr_t)(kmSetSystemConfiguration)), ((uintptr_t)(kmSetUserClipping)), ((uintptr_t)(kmSetAutoSortMode)), ((uintptr_t)(kmSetHSyncCallback)),
    ((uintptr_t)(kmSetHSyncLine)), ((uintptr_t)(kmGetCurrentScanline)), 0, 0, 0, 0, 0, ((uintptr_t)(SOND_UploadBank)),
    ((uintptr_t)(SOND_ExecuteRawAicaCommand)), ((uintptr_t)(ExecuteAicaCommand)), ((uintptr_t)(SOND_ConfigureStreamSlots)), ((uintptr_t)(nlsndStreamOpen)),
    ((uintptr_t)(nlsndStreamClose)), ((uintptr_t)(nlsndStreamPlay)), ((uintptr_t)(nlsndStreamGetPlayPosition)), ((uintptr_t)(nlsndStreamConfigurationInit)),
    ((uintptr_t)(nlsndStreamGetBuffer)), ((uintptr_t)(nlsndStreamConfigurationSetBitsPerSample)), ((uintptr_t)(nlsndStreamConfigurationSetChannels)),
    ((uintptr_t)(nlsndStreamConfigurationSetEffects)), ((uintptr_t)(nlsndStreamConfigurationSetDirectLevel)), ((uintptr_t)(nlsndStreamConfigure)),
    ((uintptr_t)(nlsndStreamConfigurationSetPitch)), ((uintptr_t)(nlsndStreamConfigurationSetPan)), ((uintptr_t)(nlsndStreamConfigurationSetVolume)), 0,
    ((uintptr_t)(kmSetEndOfVertexCallback)), ((uintptr_t)(kmResetRenderer)), ((uintptr_t)(SubmitFrame)), 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    ((uintptr_t)(gdFsGetToc)), ((uintptr_t)(gdFsClose)), ((uintptr_t)(gdFsRead)), ((uintptr_t)(gdFsSeek)), ((uintptr_t)(gdFsReqRd32)),
    ((uintptr_t)(gdFsGetStat)), ((uintptr_t)(gdFsGetErrStat)), ((uintptr_t)(gdFsDaGetInfo)), ((uintptr_t)(gdFsIsTrayOpen)), ((uintptr_t)(gdFsDaPlaySct))};
#include <smachine.h>
typedef void (*ModuleEntry)(HarrierModuleWork *, EmulatorSessionContext *);

#if defined(SHENMUE_S1_SHC) && !defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void PurgeAndDisableCpuCache(void);
void EnableCpuCache(uint32_t flags);
uint32_t GetGzipUnpackedSize(const SHEN_BYTE *source, uint32_t bytes);
void CopyLongwords(volatile uint32_t *destination, const uint32_t *source, uint32_t bytes);
#else
void ShcPurgeCacheLine(uintptr_t address);
void ShcNop8(void);
void ShcNop9(void);
#define HARRIER_NOINLINE
typedef void (*CachePurger)();
typedef void (*CacheEnabler)(uint32_t);


static HARRIER_NOINLINE void PurgeAndDisableCpuCacheUncached() {
    uintptr_t address;
    for (address = 0x0c000000; address < 0x0d000000; address += 32)
        ShcPurgeCacheLine(address);
    *((volatile uint32_t *)(0xff00001c)) = 0;
    ShcNop9();
}

static void PurgeAndDisableCpuCache() {
    uint32_t masked;
    uint32_t status;
    CachePurger purge;
    status = get_cr();
    masked = status | 0xe0U;
    set_cr(masked);
#if MATCHING
    purge = ((CachePurger)(((uintptr_t)(PurgeAndDisableCpuCacheUncached)) | 0xa0000000U));
#else
    purge = PurgeAndDisableCpuCacheUncached;
#endif
    purge();
    set_cr(status);
}

static HARRIER_NOINLINE void EnableCpuCacheUncached(uint32_t flags) {
    volatile uint32_t *const control = ((volatile uint32_t *)(0xff00001c));
    *control = *control | flags;
    ShcNop8();
}

static void EnableCpuCache(uint32_t flags) {
    uint32_t masked;
    uint32_t status;
    CacheEnabler enable;
    status = get_cr();
    masked = status | 0xe0U;
    set_cr(masked);
#if MATCHING
    enable = ((CacheEnabler)(((uintptr_t)(EnableCpuCacheUncached)) | 0xa0000000U));
#else
    enable = EnableCpuCacheUncached;
#endif
    enable(flags);
    set_cr(status);
}
#endif

#if defined(SHENMUE_S1_SHC)
extern ArcadeScoreEntry *g_spaceHarrierScoreTable;

void Arcade_InitDefaultSpaceHarrierRanking() {
    int32_t i;
    for (i = 0; i < 20; ++i) {
        g_spaceHarrierScoreTable[i].score = DecodeArcadeScoreBcd(kSpaceHarrierDefaultRanking[i]);
        g_spaceHarrierScoreTable[i].initials[0] = kSpaceHarrierDefaultRanking[i][4];
        g_spaceHarrierScoreTable[i].initials[1] = kSpaceHarrierDefaultRanking[i][5];
        g_spaceHarrierScoreTable[i].initials[2] = kSpaceHarrierDefaultRanking[i][6];
        g_spaceHarrierScoreTable[i].reserved[0] = kSpaceHarrierDefaultRanking[i][7];
    }
}
#endif

void HarrierModule(TaskData *parameter) {
    GameDateTime current;
    HarrierModuleWork storage;
    HarrierModuleWork *work;
    HarrierModuleRanking *rankings;
    bool play;
    int32_t statistics;
    int32_t previousCredits;
    EmulatorSessionContext *session;
    const ModuleTaskData *module;
    shenExecuteAICACommand(0x100a0, 0, 0);
    work = &storage;
    rankings = storage.rankings;
    play = true;
    memset(&storage, 0, sizeof(storage));
    session = GetEmulatorSession();
    session->result = -1;
    session->mode = 2;
    session->deadlinePacked = 0;
    session->systemSoundMode = SOND_GetSystemOutputMode();
    session->lastScoreBcd = 0;
    session->flags = 0;
    session->elapsedFrames = 0;
#if defined(SHENMUE_S1_SHC) && !defined(SHENMUE_TARGET_S1_DC_PASSPORT)
    statistics = 0;
#endif
    module = ((const ModuleTaskData *)(parameter));
    if (module->previousModule == ENUM_VALUE(SystemModule, Map)) {
        const GameDateTime *deadline;
        shenGetCurrentDateTime(&current);
        session->currentTimePacked = (current.hours << 16) | (current.minutes << 8) | current.seconds;
        deadline = GetArcadeDeadline();
        if (deadline) {
            if (CompareDates(&current, deadline) == ENUM_VALUE(DateComparisonResult, lessThan) && session->currentTimePacked >= 0x20000U) {
                session->deadlinePacked = (deadline->hours << 16) | (deadline->minutes << 8) | deadline->seconds;
                if (current.day != deadline->day)
                    session->deadlinePacked |= 0x1000000U;
            } else {
                play = false;
            }
        }
        if (session->credits == -1) {
            memcpy(rankings, kHarrierPracticeRankings, sizeof(kHarrierPracticeRankings));
            statistics = 2;
        } else {
            statistics = 1;
        }
    } else {
        session->credits = -1;
        session->currentTimePacked = 0;
#if !defined(SHENMUE_S1_SHC) || defined(SHENMUE_TARGET_S1_DC_PASSPORT)
        statistics = 0;
#endif
    }
    previousCredits = session->credits;
    if (play) {
        ReleaseBuiltInCharacterModels();
        if (module->previousModule == ENUM_VALUE(SystemModule, Map))
            ReleaseWeatherTextureSurfaces();
        if (HLib_ReserveMemBlock(kArcadeWorkAddress, kArcadeWorkBytes, TASK_HARR)) {
            int32_t frames;
            uint32_t driverBytes;
#if !defined(SHENMUE_S1_SHC) || defined(SHENMUE_TARGET_S1_DC_PASSPORT)
            uint32_t index;
#endif
            uint32_t bestScore;
            SHEN_BYTE *archive;
            SHEN_BYTE *source;
            const HarrierArchiveEntry *entry;
            const uint32_t *driver;
            volatile uint32_t *aicaDriver;
            memset(((void *)(kArcadeWorkAddress)), 0, kArcadeWorkBytes);
            SubmitFrame();
            ExecutePeripheralServer();
            RegisterWeatherTaskCallback(nullptr);
            RegisterInterruptCallback(nullptr);
            SubmitFrame();
            SubmitFrame();
            for (frames = 10; frames; frames -= 2) {
                SubmitFrame();
                SubmitFrame();
            }
            set_imask(14);
            PurgeAndDisableCpuCache();
            EnableCpuCache(0x105);
            set_imask(0);
            kmResetRenderer();
            set_imask(15);
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_JP)
            switch (syCblCheckCable()) {
            case 0:
                kmSetDisplayMode(1, 0, 0, 0);
                break;
            case 3:
#elif defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
            switch ((int8_t)GetVideoMode()) {
            case 'V':
                kmSetDisplayMode(1, 0, 0, 0);
                break;
            case 'P':
                kmSetDisplayMode(2, 0, 0, 0);
                break;
#else
            switch (syCblCheck()) {
            case 1:
                kmSetDisplayMode(1, 0, 0, 0);
                break;
            case 2:
                kmSetDisplayMode(2, 0, 0, 0);
                break;
            case 0:
#endif
            default:
                kmSetDisplayMode(0, 0, 0, 0);
                break;
            }
            EnableCpuCache(0x105);
            set_imask(0);
            SubmitFrame();
            shenLoadFile("harrier", "HARRIER.PKS", ((void *)(kHarrierArchiveAddress)), -1);
            archive = ((SHEN_BYTE *)(kHarrierArchiveAddress + 0x10));
            entry = ((const HarrierArchiveEntry *)(archive + ((const HarrierArchiveHeader *)(archive))->entriesOffset));
            source = archive + entry->dataOffset;
#if defined(SHENMUE_S1_SHC) && !defined(SHENMUE_TARGET_S1_DC_PASSPORT)
            driverBytes = GetGzipUnpackedSize(source, entry->compressedBytes);
#else
            memcpy(&driverBytes, source + entry->compressedBytes - 4, sizeof(driverBytes));
#endif
            GZIP_DECOMPRESS(source, ((void *)(kHarrierBootDriverAddress)), kHarrierInflateWindowAddress, kHarrierInflateScratchAddress, driverBytes,
                entry->compressedBytes);
            set_imask(15);
            driver = ((const uint32_t *)(kHarrierBootDriverAddress));
            aicaDriver = ((volatile uint32_t *)(kHarrierAicaBootDriverAddress));
#if defined(SHENMUE_S1_SHC) && !defined(SHENMUE_TARGET_S1_DC_PASSPORT)
            CopyLongwords(aicaDriver, driver, driverBytes);
#else
            for (index = 0; index < (driverBytes + 3) >> 2; ++index)
                aicaDriver[index] = driver[index];
#endif
            set_imask(0);
            ++entry;
            GZIP_DECOMPRESS(archive + entry->dataOffset, ((void *)(kHarrierEntryAddress)), kHarrierInflateWindowAddress, kHarrierInflateScratchAddress, 0x80000,
                entry->compressedBytes);
            ++entry;
            GZIP_DECOMPRESS(archive + entry->dataOffset, ((void *)(kHarrierSoundDriverAddress)), kHarrierInflateWindowAddress, kHarrierInflateScratchAddress,
                0x10000, entry->compressedBytes);
            ++entry;
            GZIP_DECOMPRESS(archive + entry->dataOffset, ((void *)(kHarrierSoundBankAddress)), kHarrierInflateWindowAddress, kHarrierInflateScratchAddress,
                0x200000, entry->compressedBytes);
            SOND_InitializeAicaDriver(((const uint32_t *)(kHarrierSoundDriverAddress)), 0);
            SOND_UploadBank(((const uint32_t *)(kHarrierSoundBankAddress)), 0);
            memcpy(((void *)(kArcadeWorkAddress)), (&g_harrierHostImports[0]), sizeof(g_harrierHostImports));
            if (module->previousModule == ENUM_VALUE(SystemModule, Map) && session->credits == -1) {
                play = false;
            } else {
                int32_t slot;
#if defined(SHENMUE_S1_SHC) && !defined(SHENMUE_TARGET_S1_DC_PASSPORT)
                HarrierModuleRanking *row = rankings;
#endif
                for (slot = 0; slot < 20; ++slot) {
                    const ArcadeScoreEntry *source = &(g_spaceHarrierScores[slot]);
#if defined(SHENMUE_S1_SHC) && !defined(SHENMUE_TARGET_S1_DC_PASSPORT)
                    HarrierModuleRanking *entry = row;
                    ++row;
#else
                    HarrierModuleRanking *entry = &rankings[slot];
#endif
                    EncodeArcadeScoreBcd(((int32_t)(source->score)), entry->scoreBcd);
                    entry->initials[0] = source->initials[0];
                    entry->initials[1] = source->initials[1];
                    entry->initials[2] = source->initials[2];
                    entry->initials[3] = ((char)(source->reserved[0]));
                }
                play = true;
            }
            work->credits = session->credits;
            ((ModuleEntry)(kHarrierEntryAddress))(&storage, session);
            session->credits = previousCredits - work->creditsUsed;
            bestScore = DecodeArcadeScoreBcd(work->lastScoreBcd);
            if (module->previousModule == ENUM_VALUE(SystemModule, Map)) {
                current.hours = ((int8_t)(session->currentTimePacked >> 16));
                current.minutes = ((int8_t)(session->currentTimePacked >> 8));
                if (session->currentTimePacked & 0xff000000U) {
                    ++current.day;
                    if (current.hours >= 7) {
                        current.hours = 7;
                        current.minutes = 0;
                    }
                }
                SetNewDateTime(&current);
            }
            if (play) {
                int32_t slot;
#if defined(SHENMUE_S1_SHC) && !defined(SHENMUE_TARGET_S1_DC_PASSPORT)
                HarrierModuleRanking *row = rankings;
#endif
                for (slot = 0; slot < 20; ++slot) {
                    ArcadeScoreEntry *destination = &(g_spaceHarrierScores[slot]);
#if defined(SHENMUE_S1_SHC) && !defined(SHENMUE_TARGET_S1_DC_PASSPORT)
                    const HarrierModuleRanking *entry = row;
                    ++row;
#else
                    const HarrierModuleRanking *entry = &rankings[slot];
#endif
                    destination->score = DecodeArcadeScoreBcd(entry->scoreBcd);
                    destination->initials[0] = entry->initials[0];
                    destination->initials[1] = entry->initials[1];
                    destination->initials[2] = entry->initials[2];
                    destination->reserved[0] = ((uint8_t)(entry->initials[3]));
                }
            }
            if (statistics) {
                uint32_t sessionScore;
                sessionScore = DecodeArcadeScoreBcd((const uint8_t *)&session->lastScoreBcd);
                if (sessionScore > bestScore)
                    bestScore = sessionScore;
                if (bestScore > g_playerStatShadowRecords[statistics - 1].bestValue)
                    g_playerStatShadowRecords[statistics - 1].bestValue = bestScore;
                g_playerStatShadowRecords[statistics - 1].count += ((uint32_t)(work->creditsUsed));
                g_playerStatShadowRecords[statistics - 1].accumulatedValue += session->elapsedFrames >> 1;
                RecordArcadeFrames(session->elapsedFrames >> 1);
            }
            SubmitFrame();
            SubmitFrame();
            SubmitFrame();
            set_imask(14);
            PurgeAndDisableCpuCache();
            EnableCpuCache(0x105);
            set_imask(0);
            kmResetRenderer();
            set_imask(15);
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_JP)
            switch (syCblCheckCable()) {
            case 0:
                kmSetDisplayMode(1, 0, 1, 0);
                break;
            case 3:
#elif defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
            switch ((int8_t)GetVideoMode()) {
            case 'V':
                kmSetDisplayMode(1, 0, 1, 0);
                break;
            case 'P':
                kmSetDisplayMode(0x3a, 0, 1, 0);
                kmSetGlobalClipping(0x14, 0xf);
                break;
#else
            switch (syCblCheck()) {
            case 1:
                kmSetDisplayMode(1, 0, 1, 0);
                break;
            case 2:
                kmSetDisplayMode(0x3a, 0, 0, 0);
                kmSetGlobalClipping(0x14, 0xf);
                break;
            case 0:
#endif
            default:
                kmSetDisplayMode(0x38, 0, 1, 0);
                kmSetGlobalClipping(0x14, 0xf);
                break;
            }
            EnableCpuCache(0x105);
            set_imask(0);
            HLib_FreeTaskDataDefault(((TaskData *)(kArcadeWorkAddress)));
        }
        SubmitFrame();
        Reinit_Shenmue();
    }
    HLib_UpdateTaskQueue(module->previousModule, 0);
}

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
extern uint16_t g_iconDeferredAction;
void SetIconDeferredAction(uint16_t value) {
    g_iconDeferredAction = value;
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
extern uint16_t g_iconDeferredAction;
int16_t GetIconDeferredAction(void) {
    return (int16_t)g_iconDeferredAction;
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
extern uint8_t g_iconItemMenuPhase;
void SetIconItemMenuPhase(uint8_t value) {
    g_iconItemMenuPhase = value;
}
#endif





#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
const HarrierModuleRanking kHarrierPracticeRankings[7] = {{{0x01, 0, 0, 0}, {'K', 'A', 'N', ' '}, SHEN_ZERO},
    {{0, 0x90, 0, 0}, {'Y', 'U', '.', ' '}, SHEN_ZERO}, {{0, 0x80, 0, 0}, {'K', 'A', 'W', ' '}, SHEN_ZERO}, {{0, 0x70, 0, 0}, {'B', 'I', 'N', ' '}, SHEN_ZERO},
    {{0, 0x60, 0, 0}, {'T', 'U', 'D', ' '}, SHEN_ZERO}, {{0, 0x50, 0, 0}, {'N', 'A', 'G', ' '}, SHEN_ZERO}, {{0, 0x40, 0, 0}, {'A', 'S', 'O', ' '}, SHEN_ZERO}};
#endif
