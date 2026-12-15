#include "s2/npc_data_dc.hpp"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "s2/file_loader_dc.hpp"
#include "s2/hlib.hpp"
#include "s2/pak_dc.hpp"
#include "s2/startup_assets_dc.hpp"
#include <cstdio>
#include <cstring>
#if SHENMUE_IS_DC && SHENMUE_IS_S2
#include "s2/date_time.hpp"
#include "s2/motion_registry_dc.hpp"
#include "s2/scenario_flags_dc.hpp"
#include "s2/npc_area_route.hpp"
#include "s2/qron_dc.hpp"
#include "s2/map_control_dc.hpp"
#include "s2/scenario_dc.hpp"
#include "s2/texture_dc.hpp"
#include "platform/dc/sdk.hpp"
#endif

#define SHENMUE_NPC_NULL 0
namespace shenmue {
namespace s2 {

void NpcRegistryTask_Nullsub(void *);

void NpcRegistryTask_Callback(void *);

bool InitializeNpcAreaRouteStore();

void ResetNpcScheduleSeeds();

void ClearNpcScheduleSeeds();

#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
void ResetNpcColdState();
#endif

NpcFileState g_npcFileState;

static const char npcDirectoryFormat[] = "scene/%02d/npc";

static const char *npcDefaultBinaryFilenames[5] = {"NPC.BIN", "NPC.BIN", "NPC.BIN", "NPC_YUAN.BIN", "NPC.BIN"};
static const char *npcAreaBinaryFilenames[5] = {"NPC.BIN", "NPC.BIN", "NPC.BIN", "NPC_Q100.BIN", "NPC_KRN1.BIN"};

std::byte *npcHumanIndex = SHENMUE_NPC_NULL;

NpcHumanPakSlot *npcHumanSlots = SHENMUE_NPC_NULL;

std::byte *npcEntryStorage = SHENMUE_NPC_NULL;

std::byte *npcAreaRouteStore = SHENMUE_NPC_NULL;

std::uint32_t npcNewLoadState = 0;

#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
std::int32_t npcWaitBypassActive = 0, npcWaitSawLoadFailure = 0;
std::uint32_t npcWaitFrames = 0;
extern std::uint32_t npcColdResetMode;
extern std::int32_t npcCurrentTimeSimState;
#endif

shen_name npcScheduleSeedNames[2];

#if SHENMUE_IS_DC && SHENMUE_IS_S2
const Matrix4x4 *npcMotionClipFrames[8] = {};
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::uint32_t npcMotionClipBoneCounts[8] = {}, npcMotionClipFrameCounts[8] = {};
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::uint16_t npcMotionClipFallbackAnimations[8] = {};
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
NpcRouteSpline *npcRouteNodes = SHENMUE_NPC_NULL;
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
Vector3 npcRouteOrigin = {};
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::int32_t npcSavedDateTimeFlag = 0;
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
HLib::Task *npcRegistryTask = SHENMUE_NPC_NULL;
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::int32_t npcAuthoredEntryCount = 0, npcRouteEntryCount = 0, npcRouteTableReady = 0;
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::uint32_t npcFrameCount;
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::int32_t npcScheduleRecordCount = 0;
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::byte **npcScheduleRecords = 0;
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
NpcRouteSpline *npcScriptRouteTable;
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::uint16_t npcRouteMovementMask;
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::uint8_t npcUsesMainSchedule;
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::int8_t npcRouteMovementCursor;
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
NpcRouteStateContextPrefix *npcActiveRouteContext;
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
HLib::Task *npcPendingRegistryTask = 0, *npcRegistryRetainedTask = 0;
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::int32_t npcScheduleAreaPointCount = 0, npcScheduleRouteCount = 0;
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
NpcRouteLiveEntry *npcCrowdHead = 0, *npcCrowdBookmark = 0;
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
NpcAreaRestriction npcAreaRestrictions[8];
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::int32_t npcAreaRestrictionCount, npcScheduleFloor = 0;
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::int32_t npcActiveStreamCost = 0;
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::int32_t npcPoolTarget = 0;
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
std::int32_t npcPoolMinimum = 0;
std::int32_t (*npcViewVisibilityCallback)(NpcRouteLiveEntry *entry) = 0;
#endif
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
std::uint8_t npcSlotFlags[0x1b6];
#else
std::uint8_t *npcSlotFlags = 0;
std::int32_t npcEntryCapacity = 0;
#endif
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
NpcRouteResetGroupHeader *npcRouteResetGroup = SHENMUE_NPC_NULL;
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
shen_name npcLoadedArea;
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
NpcTransitionRuntimeSlot npcTransitionRuntimeSlots[4];
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
void PrepareNpcAreaRoutes();
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
void CoreNPCTask();
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
void DrawNpcTransitions();
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
void RegisterAuthoredNpcEntries(std::byte **records, NpcRouteSpline *routes);
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
void RebuildNpcRuntimeAfterReload();
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2 && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
std::int32_t ResetNpcColdStreams();
#endif

#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
extern std::int32_t npcCurrentTimeSimState;
#endif

#if SHENMUE_TARGET_S2_DC_EU
extern std::int32_t g_renderCallbackState;
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
bool AttachScenarioFreeTalkCharacter(Character *character, const std::byte *source);
#endif

namespace {
#if SHENMUE_IS_DC && SHENMUE_IS_S2
char npcHumanFilename[8] = {};

const char *GetNpcHumanFilename(shen_name name);
#endif
} // namespace

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
std::int32_t IsNpcRegistryTaskActive() {
    return npcRegistryTask != SHENMUE_NPC_NULL;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
std::uint32_t GetNpcNewLoadState() {
    return npcNewLoadState;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
std::uint32_t EV_NPC_NewLoadSw(std::uint32_t state) {
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    if (state == 1 && npcNewLoadState == 0) {
        npcWaitBypassActive = 1;
        npcWaitSawLoadFailure = 0;
        npcWaitFrames = 0;
    }
#endif
    npcNewLoadState = state;
    return state;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
std::int32_t npcGetCurrentTimeSimState() {
    return npcCurrentTimeSimState;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
std::int32_t npcSetCurrentTimeSimStateEnabled() {
    npcCurrentTimeSimState = 1;
    return 1;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
std::int32_t ResetCurrentTimeSimState() {
    npcCurrentTimeSimState = 0;
    return 0;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
bool QueryNpcSceneMotionPlaying(shen_name name) {
    return IsNpcRegistryTaskActive() ? IsNpcSceneMotionPlaying(name) : false;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::int32_t NpcRegistryUnusedQueryA() {
    if (IsNpcRegistryTaskActive())
        return 0;
    return 0;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::int32_t NpcRegistryUnusedQueryB() {
    if (IsNpcRegistryTaskActive())
        return 0;
    return 0;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void ResetNpcLoadState() {
#if SHENMUE_IS_DC && SHENMUE_IS_S2
    g_npcFileState.filename[0] = 0;
#else
    npcNewLoadState = 0;
#endif
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
char *GetNpcScheduleFilename() {
    return g_npcFileState.filename;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::uint32_t GetNpcScheduleVersion() {
    NpcFileState *state = &g_npcFileState;
    return state->version;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::byte *GetNpcScheduleEntryData() {
    NpcFileState *state = &g_npcFileState;
    return state->entries;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2 && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void ResetNpcColdState() {
    npcScheduleRecordCount = 0;
    npcScheduleAreaPointCount = 0;
    npcScheduleRouteCount = 0;
    npcLoadedArea = 0;
    npcWaitBypassActive = 0;
    npcWaitSawLoadFailure = 0;
    npcWaitFrames = 0;
    npcColdResetMode = 1;
    npcRegistryTask = 0;
    npcPendingRegistryTask = 0;
    npcHumansReady = 0;
    npcNewLoadState = 0;
    npcCurrentTimeSimState = 0;
    npcHumansInUse = 0;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void npcInitData() {
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    ResetNpcColdState();
#endif
    AllocateNPCH();
    npcInitDataInternal();
    ResetNpcLoadState();
    ClearNpcScheduleSeeds();
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
void ResetNpcScheduleState() {
    ResetNpcLoadState();
    ClearNpcScheduleSeeds();
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2 && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void InitializeNpcFlags() {
    ResetNpcColdState();
    ResetNpcLoadState();
    ClearNpcScheduleSeeds();
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
HLib::Task *npc_Callback_Enqueue(std::int8_t index, std::int32_t act, shen_name area) {
    npcLoadedArea = area;
    npcRegistryTask = 0;
    npcHumansReady = 0;
    EV_NPC_NewLoadSw(0);
    npcPendingRegistryTask = HLib::EnqueueTaskWithoutParameter(NpcRegistryTask_Callback, index, 2, SHEN_NAME4('N', 'P', 'C', 'T'));
    g_npcFileState.act = act;
    g_npcFileState.area = area;
    npcSetupHumans();
    if (area != SHEN_NAME4('0', '0', '1', '5') && area != SHEN_NAME4('0', '1', '3', '8')) {
        switch (area & 0xff) {
        case 'A':
        case 'K':
        case 'Q':
        case 'W':
            break;
        default:
            HLib::AssignCallbackForTask(npcPendingRegistryTask, NpcRegistryTask_Nullsub);
            npcPendingRegistryTask = 0;
        }
    }
    return npcPendingRegistryTask;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
void LoadNpcMotionClipFile(const char *filename, std::int32_t slot, std::uint16_t fallbackMotion) {
#else
void LoadNpcMotionClipFile(const char *filename, std::int32_t slot) {
#endif
    char directory[64];
    std::sprintf(directory, npcDirectoryFormat, static_cast<int>(g_loadedActNumber));
    std::uint32_t *cursor = static_cast<std::uint32_t *>(ReadFile(directory, filename, shen_name(NPC_MOTION_CLIP_MEMORY)));
    if (!cursor)
        return;
    npcMotionClipBoneCounts[slot] = *cursor++;
    npcMotionClipFrameCounts[slot] = *cursor++;
    cursor += sizeof(NpcMotionClipHeader) / sizeof(std::uint32_t) - 2;
    npcMotionClipFrames[slot] = reinterpret_cast<const Matrix4x4 *>(cursor);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    npcMotionClipFallbackAnimations[slot] = fallbackMotion;
#endif
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
std::int32_t MatchNpcAreaSelector(shen_name selector, shen_name area) {
    const char *selectorChars = reinterpret_cast<const char *>(&selector);
    const char *areaChars = reinterpret_cast<const char *>(&area);
    for (char index = 0; index < 4; ++index, ++selectorChars, ++areaChars)
        if (*selectorChars != '*' && *selectorChars != *areaChars)
            return 0;
    return 1;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
std::int32_t ReadNPCArea(shen_name area, std::int32_t loadResources, const char *filename) {
    char directory[64];
    std::int32_t changed;
    NpcAreaProfile *profile = 0;
    std::int32_t selected = 0;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    std::sprintf(directory, npcDirectoryFormat, static_cast<int>(g_loadedActNumber));
#endif
    std::byte *const storage = static_cast<std::byte *>(shenLoadFile("misc", "npcarea.bin", shen_name(NPC_AREA_PROFILE_MEMORY)));
    const std::int32_t version = *reinterpret_cast<const std::int32_t *>(storage);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    if (version == 4 && (profile = reinterpret_cast<NpcAreaProfile *>(storage + 4))->selectorsOffset) {
#else
    if (version >= 6 && version <= 7) {
        profile = reinterpret_cast<NpcAreaProfile *>(storage + 4);
        if (profile->selectorsOffset) {
#endif
        do {
            profile->selectorsOffset += reinterpret_cast<std::uintptr_t>(storage);
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            if (profile->actMask && !((profile->actMask >> g_loadedActNumber) & 1)) {
                ++profile;
                continue;
            }
#endif
            for (; *profile->selectors; ++profile->selectors) {
                if (MatchNpcAreaSelector(*profile->selectors, area)) {
                    if (filename) {
                        profile->filenameOffset += reinterpret_cast<std::uintptr_t>(storage);
                        if (!std::strcmp(filename, profile->filename))
                            selected = 1;
                    } else {
                        const std::int16_t condition = profile->condition;
                        if (condition >= 0) {
                            if (EV_GetPlayerFlag(PlayerFlagReadMode_Internal, condition))
                                selected = 1;
                        } else {
                            selected = 1;
                        }
                    }
                    break;
                }
            }
            if (!selected) {
                ++profile;
            } else {
                if (!filename)
                    profile->filenameOffset += reinterpret_cast<std::uintptr_t>(storage);
                if (profile->motionFilesOffset) {
                    profile->motionFilesOffset += reinterpret_cast<std::uintptr_t>(storage);
                    for (const char **file = profile->motionFiles; *file; ++file)
                        *file = reinterpret_cast<const char *>(reinterpret_cast<std::uintptr_t>(storage) + reinterpret_cast<std::uintptr_t>(*file));
                }
                if (profile->clipFilesOffset) {
                    profile->clipFilesOffset += reinterpret_cast<std::uintptr_t>(storage);
                    for (const char **file = profile->clipFiles; *file; ++file)
                        *file = reinterpret_cast<const char *>(reinterpret_cast<std::uintptr_t>(storage) + reinterpret_cast<std::uintptr_t>(*file));
                }
                break;
            }
        } while (profile->selectorsOffset);
    }
    if (loadResources) {
        if (selected != 1 || !profile->motionMode)
            ReadMoti("misc", "NPC.MOT");
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        if (selected != 1 || profile->motionMode != 2)
#endif
            ReadMoti("misc", "NPC_TBL.MOT");
        RegisterMotionPropBank(ReadFile("misc", "NPC.MPT", shen_name(NPC_BASE_MOTION_PROP_MEMORY)));
    }
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        npcViewVisibilityCallback = selected == 1 && (profile->visibilityFlags & 1U) ? UpdateNpcPositionVisibility : UpdateNpcViewVisibility;
    } else {
        if (loadResources) {
            ReadMoti("misc", "NPC.MOT");
            ReadMoti("misc", "NPC_TBL.MOT");
            RegisterMotionPropBank(ReadFile("misc", "NPC.MPT", shen_name(NPC_BASE_MOTION_PROP_MEMORY)));
        }
        npcViewVisibilityCallback = UpdateNpcViewVisibility;
    }
    std::sprintf(directory, npcDirectoryFormat, static_cast<int>(g_loadedActNumber));
#endif
    changed = 0;
    if (!selected) {
        if (std::strcmp(g_npcFileState.filename, npcAreaBinaryFilenames[g_loadedActNumber])) {
            shenLoadFile(directory, npcAreaBinaryFilenames[g_loadedActNumber], g_npcFileState.binaryStorage, g_npcFileState.capacity);
            std::strcpy(g_npcFileState.filename, npcAreaBinaryFilenames[g_loadedActNumber]);
            changed = 1;
        }
        npcPoolTarget = 32;
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        npcPoolMinimum = -1;
    } else if (version >= 6 && version <= 7) {
#else
    } else if (version == 4) {
#endif
        if (std::strcmp(g_npcFileState.filename, profile->filename)) {
            shenLoadFile(directory, profile->filename, g_npcFileState.binaryStorage, g_npcFileState.capacity);
            std::strcpy(g_npcFileState.filename, profile->filename);
            changed = 1;
        }
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        npcPoolTarget = profile->maximumLiveCount;
#else
        if (version == 7) {
            npcPoolTarget = profile->maximumLiveCount;
            npcPoolMinimum = profile->minimumLiveCount;
        } else {
            npcPoolTarget = profile->maximumLiveCount;
            npcPoolMinimum = -1;
        }
#endif
        if (loadResources) {
            std::int32_t index;
            if (profile->clipFiles)
                for (index = 0; profile->clipFiles[index]; ++index)
                    if (std::strcmp(profile->clipFiles[index], "NONE"))
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                        LoadNpcMotionClipFile(profile->clipFiles[index], index, 0);
#else
                        LoadNpcMotionClipFile(profile->clipFiles[index], index);
#endif
            if (profile->motionFiles) {
                for (index = 0; profile->motionFiles[index]; ++index) {
                    if (std::strstr(profile->motionFiles[index], ".MOT"))
                        ReadMoti(directory, profile->motionFiles[index]);
                    else
                        RegisterMotionPropBank(ReadFile(directory, profile->motionFiles[index], shen_name(NPC_PROFILE_MOTION_PROP_MEMORY)));
                }
            }
        }
    }
    HLib::FreeTaskData(storage);
    return changed;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void ResetNpcRouteOrigin() {
    npcRouteOrigin.x = npcRouteOrigin.z = 0.0f;
    const char *const data = reinterpret_cast<const char *>(g_npcFileState.origins);
    const char area = reinterpret_cast<const char *>(&g_npcFileState.area)[0];
    for (std::int32_t index = 0; index < 8; ++index) {
        if (data[index] == area) {
            const float *const points = reinterpret_cast<const float *>(data + 8);
            npcRouteOrigin.x = points[index * 2];
            npcRouteOrigin.z = points[index * 2 + 1];
            return;
        }
    }
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void LoadCurrentNpcSchedule(const char *filename, std::int32_t loadResources) {
    if (!loadResources)
        EV_ResetFreeTalkFlags();
    npcScheduleFloor = static_cast<std::int32_t>(GetQronNextStream());
    if (ReadNPCArea(g_npcFileState.area, loadResources, filename)) {
        g_npcFileState.version = g_npcFileState.binaryWords[0];
        g_npcFileState.flags = g_npcFileState.binaryWords[1];
        if (g_npcFileState.version == 4) {
            npcScheduleRecordCount = g_npcFileState.binaryWords[2];
            g_npcFileState.records = reinterpret_cast<std::byte **>(
                g_npcFileState.binaryStorage + g_npcFileState.binaryWords[3]);
            npcScheduleAreaPointCount = g_npcFileState.binaryWords[4];
            g_npcFileState.points = reinterpret_cast<NpcAreaPoint *>(
                g_npcFileState.binaryStorage + g_npcFileState.binaryWords[5]);
            npcScheduleRouteCount = g_npcFileState.binaryWords[6];
            g_npcFileState.routes = reinterpret_cast<NpcRouteSpline *>(
                g_npcFileState.binaryStorage + g_npcFileState.binaryWords[7]);
            g_npcFileState.origins = g_npcFileState.binaryStorage + 0x20;
            g_npcFileState.resetGroups = reinterpret_cast<NpcRouteResetGroupHeader *>(
                g_npcFileState.binaryStorage + g_npcFileState.binaryWords[0x1a]);
            g_npcFileState.entries = g_npcFileState.binaryStorage + g_npcFileState.binaryWords[0x1b];
        }
        ResetNpcRouteOrigin();
        InitializeNpcRouteTable(g_npcFileState.routes, g_npcFileState.flags & 1U);
        InitializeNpcAreaPointTable(g_npcFileState.points);
        RegisterAuthoredNpcEntries(g_npcFileState.records, g_npcFileState.routes);
    } else {
        ResetNpcRouteOrigin();
        if ((g_npcFileState.flags & 1U) == 0) {
            ProjectNpcRouteHeights(g_npcFileState.routes);
            RebuildNpcRouteLanes(g_npcFileState.routes, 1, 8);
        }
        RebuildNpcAreaPointGround(g_npcFileState.points);
        RebuildNpcRuntimeAfterReload();
    }
    InitializeNpcRouteResetGroups(g_npcFileState.resetGroups);
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    if (!loadResources)
        RebindNpcRouteCharacters();
#endif
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void NPC_Route_Control() {
    if (!npcPendingRegistryTask)
        return;
    npcRegistryTask = npcPendingRegistryTask;
    for (std::int32_t index = 0; index < 8; ++index)
        npcMotionClipFrames[index] = 0;
    LoadCurrentNpcSchedule(0, 1);
    EV_NPC_NewLoadSw(1);
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void EV_LoadNPCTable(const char *filename) {
    if (!npcPendingRegistryTask)
        return;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    EV_ResetFreeTalkFlags();
#endif
    LoadCurrentNpcSchedule(filename, 0);
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2 && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
std::uint32_t SetNpcColdResetMode(std::uint32_t mode) {
    if (!mode)
        ResetNpcColdStreams();
    npcColdResetMode = mode;
    return mode;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void NpcRegistryTask_Nullsub(void *) {
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void NpcRegistryTask_Callback(void *) {
#if SHENMUE_TARGET_S2_DC_EU
    if (!g_renderCallbackState)
        return;
#endif
    npcHumansInUse = 1;
    npcHasCachedPak = 0;
    PrepareNpcAreaRoutes();
    CoreNPCTask();
    DrawNpcTransitions();
    npcHumansInUse = 0;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void ClearNpcHumanSlots() {
    std::int32_t count = *reinterpret_cast<const std::int32_t *>(npcHumanIndex);
    NpcHumanPakSlot *slot = npcHumanSlots;
    while (--count != -1) {
        slot->state = NpcHumanPakState::Empty;
        slot->pak = SHENMUE_NPC_NULL;
        ++slot;
    }
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void AllocateNPCH() {
    char directory[32];
    std::sprintf(directory, npcDirectoryFormat, g_loadedActNumber);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    npcHumanIndex = static_cast<std::byte *>(ReadFile(directory, "HUMANS.idx", NPC_HUMAN_INDEX_MEMORY));
    HLib::SetTaskDataMotionFlag(npcHumanIndex);
    npcHumanSlots = static_cast<NpcHumanPakSlot *>(
        HLib::AllocateStaticOrDynamicBlock(*reinterpret_cast<const std::uint32_t *>(npcHumanIndex) * sizeof(NpcHumanPakSlot), NPC_HUMAN_SLOT_MEMORY));
#else
    npcHumanIndex = static_cast<std::byte *>(shenLoadFile(directory, "HUMANS.idx", NPC_HUMAN_INDEX_MEMORY));
    HLib::SetTaskDataMotionFlag(npcHumanIndex);
    npcHumanSlots = static_cast<NpcHumanPakSlot *>(
        HLib::AllocateTaskData(*reinterpret_cast<const std::uint32_t *>(npcHumanIndex) * sizeof(NpcHumanPakSlot), NPC_HUMAN_SLOT_MEMORY));
#endif
    HLib::SetTaskDataMotionFlag(npcHumanSlots);
    ClearNpcHumanSlots();
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
bool npcInitDataInternal() {
    char directory[64];
    std::sprintf(directory, npcDirectoryFormat, g_loadedActNumber);
    g_npcFileState.capacity = shenOpenFile(directory, npcDefaultBinaryFilenames[g_loadedActNumber]);
    g_npcFileState.binaryStorage = static_cast<std::byte *>(HLib::AllocateStaticOrDynamicBlock(g_npcFileState.capacity, NPC_BINARY_MEMORY));
    HLib::SetTaskDataMotionFlag(g_npcFileState.binaryStorage);
    InitializeNpcEntryStorage();
    return InitializeNpcAreaRouteStore();
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void npcSetupHumans() {
    char directory[32];
    std::sprintf(directory, npcDirectoryFormat, static_cast<int>(g_loadedActNumber));
    npcHumansAfs = MountPakAfs(directory, "HUMANS.afs");
    SetupPakSpace(1024);
    ClearNpcHumanSlots();
    npcHumansReady = 1;
}
#endif

namespace {
#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
std::int32_t GetNpcHumanTextureSize(std::int32_t index) {
    const std::int32_t *words = reinterpret_cast<const std::int32_t *>(npcHumanIndex);
    const std::int32_t count = *words++;
    return count > index ? words[count + index] + 0xc18 : 0;
}
#endif
} // namespace

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
std::int32_t npcLoadHuman(shen_name packageName, shen_name characterName, std::uint32_t flags) {
    if (!npcHumansReady)
        return 0;
    const std::int32_t index = npcLoadFromPak(packageName);
    if (index < 0)
        return -1;
    KMUINT32 totalTexture, scratch;
    switch (npcHumanSlots[index].state) {
    case NpcHumanPakState::Empty:
        npcHumanSlots[index].state = NpcHumanPakState::Requested;
    case NpcHumanPakState::Requested: {
        if (PakLoadWait())
            return 0;
        const std::int32_t size = GetNpcHumanTextureSize(index);
        if (!size) {
            npcHumanSlots[index].state = NpcHumanPakState::Empty;
            return -2;
        }
        QueryFreeTextureMemory(&totalTexture, &scratch);
        if (size > static_cast<std::int32_t>(totalTexture)) {
            npcHumanSlots[index].state = NpcHumanPakState::Empty;
            return -4;
        }
        if (!npcHumansInUse || !npcHasCachedPak) {
            HLib::AnalyzeFreeList(reinterpret_cast<std::size_t *>(&scratch), &npcLargestSceneBlock, reinterpret_cast<std::size_t *>(&scratch));
            npcLargestSceneBlock -= 0xc800U;
            npcHasCachedPak = 1;
        }
        if (size > static_cast<std::int32_t>(npcLargestSceneBlock)) {
            npcHumanSlots[index].state = NpcHumanPakState::Empty;
            return -3;
        }
        if (flags)
            npcHumanSlots[index].pak = RequestPakFromAfsWithAllocation(npcHumansAfs, index * 2, index * 2 + 1);
        else
            npcHumanSlots[index].pak = RequestPakFromAfs(npcHumansAfs, index * 2, index * 2 + 1);
        if (npcHumanSlots[index].pak) {
            npcHumanSlots[index].state = NpcHumanPakState::Ready;
            npcHasCachedPak = 0;
        }
        return 0;
    }
    case NpcHumanPakState::Ready: {
        scratch = GetPakReadiness(npcHumanSlots[index].pak);
        if (static_cast<std::int32_t>(scratch) < 0) {
            CancelPakSlot(npcHumanSlots[index].pak);
            npcHumanSlots[index].pak = 0;
            npcHumanSlots[index].state = NpcHumanPakState::Empty;
            return -6;
        }
        if (!scratch)
            return 0;
        MapControlData *const control = static_cast<MapControlData *>(HLib::GetTaskParameter(g_mapControlTask));
        Character *const character = scenFindChara(control->scenarioTask, characterName);
        if (!character) {
            CancelPakSlot(npcHumanSlots[index].pak);
            npcHumanSlots[index].pak = 0;
            npcHumanSlots[index].state = NpcHumanPakState::Empty;
            return -5;
        }
        PakGlobalData *const package = npcHumanSlots[index].pak;
        const char *const filename = GetNpcHumanFilename(characterName);
        const std::byte *const source = reinterpret_cast<const std::byte *>(FileLoader(package, filename, PACKAGE_BINARY_EXTENSION));
        AttachScenarioFreeTalkCharacter(character, source);
        npcHumanSlots[index].state = NpcHumanPakState::Attached;
        return 1;
    }
    case NpcHumanPakState::Attached:
        return 1;
    }
    return 0;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
std::int32_t npcReleasePak(shen_name name) {
    const std::int32_t index = npcLoadFromPak(name);
    if (index < 0)
        return 0;
    switch (npcHumanSlots[index].state) {
    case NpcHumanPakState::Empty:
    case NpcHumanPakState::Requested:
        npcHumanSlots[index].state = NpcHumanPakState::Empty;
        return 0;
    case NpcHumanPakState::Ready:
    case NpcHumanPakState::Attached: {
        CancelPakSlot(npcHumanSlots[index].pak);
        NpcHumanPakSlot *const slots = npcHumanSlots;
        slots[index].pak = SHENMUE_NPC_NULL;
        slots[index].state = NpcHumanPakState::Empty;
        return 1;
    }
    }
    return 0;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::int32_t npcCancelHumanPak(shen_name name) {
    const std::int32_t index = npcLoadFromPak(name);
    if (index >= 0) {
        switch (npcHumanSlots[index].state) {
        case NpcHumanPakState::Empty:
        case NpcHumanPakState::Requested:
            break;
        case NpcHumanPakState::Ready:
            CancelPakSlot(npcHumanSlots[index].pak);
            npcHumanSlots[index].pak = SHENMUE_NPC_NULL;
            npcHumanSlots[index].state = NpcHumanPakState::Empty;
            return 1;
        default:
            break;
        }
    }
    return 0;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
std::int32_t npcLoadFromPak(shen_name name) {
    const std::uint32_t *names = reinterpret_cast<const std::uint32_t *>(npcHumanIndex);
    const std::int32_t count = static_cast<std::int32_t>(*names++);
    for (std::int32_t index = 0; index < count; ++index)
        if (name == *names++)
            return index;
    return -1;
}
#endif

namespace {
#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
const char *GetNpcHumanFilename(shen_name name) {
    std::memcpy(npcHumanFilename, &name, sizeof(name));
    return npcHumanFilename;
}
#endif
} // namespace

#if SHENMUE_IS_DC && SHENMUE_IS_S2
PakGlobalData *npcGetHumanPak(std::int32_t index) {
    if (index >= 0 && npcHumanSlots[index].state == NpcHumanPakState::Attached)
        return npcHumanSlots[index].pak;
    return 0;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
void InitializeNpcInterpreterState(NpcRouteLiveEntry *entry, std::int32_t slot) {
    static std::byte npcFallbackScriptRecord[0x38] = {'M', 'O', 'V', 'E', 0, 20, 1, 1};
    std::byte *const record = entry->scriptRecord;
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    NpcRouteLiveEntry *previous = 0, *next = 0;
    if (slot < 0) {
        previous = entry->previous;
        next = entry->next;
    }
#endif
    std::memset(entry, 0, sizeof(*entry));
    entry->scheduleProgress = 0;
    entry->liveState = 0;
    if (slot >= 0) {
        if (!slot)
            entry->previous = 0;
        else
            entry->previous = entry + -1;
        if (slot == npcRouteEntryCount - 1)
            entry->next = 0;
        else
            entry->next = entry + 1;
        entry->poolIndex = slot;
    }
    entry->motionSpeed = 1.0f;
    InitializeNpcRouteContext(entry);
    entry->streamCost = 2;
    if (slot >= npcAuthoredEntryCount) {
        entry->scriptRecord = npcFallbackScriptRecord;
        entry->name = shen_name(SHEN_NAME4('M', 'O', 'V', 'E'));
        entry->humanPackageIndex = static_cast<std::int16_t>(slot);
        entry->flags |= 8U;
        entry->streamSortKey = 1000.0f;
        entry->liveState = 1;
    } else {
        entry->scriptRecord = slot < 0 ? record : npcScheduleRecords[slot];
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        if (slot < 0) {
            entry->previous = previous;
            entry->next = next;
        }
#endif
        entry->name = *reinterpret_cast<const shen_name *>(entry->scriptRecord);
        if (entry->name == SHEN_NAME4('R', 'E', 'N', '_') || entry->name == SHEN_NAME4('S', 'I', 'N', '_') || entry->name == SHEN_NAME4('W', 'O', 'N', '_') ||
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            entry->name == SHEN_NAME4('S', 'A', 'M', '_') || entry->name == SHEN_NAME4('L', 'L', 'Y', '_') ||
#endif
            entry->name == SHEN_NAME4('S', 'Y', 'E', '_') || entry->name == SHEN_NAME4('Y', 'U', 'A', '_'))
            entry->flags |= 0x4000000U;
        entry->humanPackageIndex = static_cast<std::int16_t>(npcLoadFromPak(entry->name));
        entry->currentAreaPoint = *reinterpret_cast<const std::int16_t *>(entry->scriptRecord + 0x0c);
        entry->currentCommand = entry->scriptRecord + 0x38;
    }
    entry->branchCommandStart = entry->currentCommand;
    for (std::int32_t index = 0; index < 4; ++index)
        entry->localBranches[index].packedCondition = 0xffffffffU;
    entry->loadHumanName = entry->name;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    *reinterpret_cast<std::int8_t *>(&entry->retained31c) = -1;
#else
    entry->retained31c = -1;
#endif
    entry->routeMotionState = 23;
    entry->primarySlotIndex = -1;
    entry->ownerRowIndex = -1;
    entry->nextOwnerRowIndex = -1;
    entry->controlRowIndex = -1;
    entry->nextControlRowIndex = -1;
    entry->loadHumanResult = 8;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
NpcRouteLiveEntry *GetNpcRouteEntryByIndex(std::int32_t index);

// @verified - d
void SetNpcRouteMovementCount(std::int32_t count) {
    if (count > 10)
        count = 10;
    else if (count < 1)
        count = 1;
    std::int32_t remaining = count;
    npcRouteMovementMask = npcRouteMovementCursor = 0;
    std::int32_t index;
    for (index = 0; index < 10 && remaining; ++index) {
        if (dc::sdk::RandomFloat() * 10.0f < static_cast<float>(count) || 10 - index == remaining) {
            npcRouteMovementMask |= static_cast<std::uint16_t>(1U << index);
            --remaining;
        }
    }
    NpcRouteLiveEntry *entry = GetNpcRouteEntryByIndex(0);
    for (index = 0; index < npcAuthoredEntryCount; ++index, ++entry)
        entry->flags &= 0xfcffffffU;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
std::uint16_t SelectNpcRunningMotion(const Character *character);
bool mtwkCopyTransition(MotionWork *work, const Vector3 *position, std::int32_t yaw, std::int32_t operation, std::int32_t copyType);
std::uint32_t mtwkSetTimeRelated(MotionWork *work, std::uint32_t mode, std::uint16_t slot, std::uint16_t motionId);

void SetNpcRouteTransitionMotion(NpcRouteLiveEntry *entry, const Vector3 *position, std::int32_t yaw) {
    if (!entry->node)
        return;
    mtwkCopyTransition(entry->motionWork, position, yaw, 6, 3);
    NpcRouteStateContextPrefix *const context = &entry->stateContext;
    std::uint16_t motion;
    if (context->flags & 0x10U)
        motion = SelectNpcRunningMotion(entry->node);
    else
        motion = SelectNpcWalkingMotion(entry->node);
    mtwkSetTimeRelated(entry->motionWork, 1, 5, motion);
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
std::uint32_t SelectNpcRouteMovementSlot() {
    const std::int32_t mask = npcRouteMovementMask;
    const std::int32_t selected = (mask >> npcRouteMovementCursor) & 1;
    npcRouteMovementCursor = static_cast<std::int8_t>(npcRouteMovementCursor + 1);
    if (npcRouteMovementCursor > 10)
        npcRouteMovementCursor = 1;
    else if (npcRouteMovementCursor < 1)
        npcRouteMovementCursor = 10;
    return selected;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
std::int32_t GetNpcSavedDateTimeFlag() {
    return npcSavedDateTimeFlag;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void SetNpcSavedDateTimeFlag() {
    npcSavedDateTimeFlag = 1;
}
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
std::int32_t ClearNpcSavedDateTimeFlag() {
    npcSavedDateTimeFlag = 0;
    return 0;
}
#endif

} // namespace s2
} // namespace shenmue
#undef SHENMUE_NPC_NULL

#if SHENMUE_IS_DC && SHENMUE_IS_S2
extern "C" void __attribute__((renesas)) shenmue_s2_event_npcResetDateTimeIfNeeded() {
    shenmue::s2::SaveNpcDateTime();
}
extern "C" void __attribute__((renesas)) shenmue_s2_event_LoadNPCRoute(const char *filename) {
    shenmue::s2::EV_LoadNPCTable(filename);
}
#endif

#endif
