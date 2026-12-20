#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "s2/npc_data_dc.h"

NpcFileState g_npcFileState;

static const char npcDirectoryFormat[] = "scene/%02d/npc";

static const char *npcDefaultBinaryFilenames[5] = {"NPC.BIN", "NPC.BIN", "NPC.BIN", "NPC_YUAN.BIN", "NPC.BIN"};
static const char *npcAreaBinaryFilenames[5] = {"NPC.BIN", "NPC.BIN", "NPC.BIN", "NPC_Q100.BIN", "NPC_KRN1.BIN"};

unsigned char *npcHumanIndex = 0;

NpcHumanPakSlot *npcHumanSlots = 0;

unsigned char *npcEntryStorage = 0;

unsigned char *npcAreaRouteStore = 0;

unsigned long npcNewLoadState = 0;

#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
long npcWaitBypassActive = 0, npcWaitSawLoadFailure = 0;
unsigned long npcWaitFrames = 0;
#endif

shen_name npcScheduleSeedNames[2];

const Matrix4x4 *npcMotionClipFrames[8] = {0};

unsigned long npcMotionClipBoneCounts[8] = {0}, npcMotionClipFrameCounts[8] = {0};

unsigned short npcMotionClipFallbackAnimations[8] = {0};

NpcRouteSpline *npcRouteNodes = 0;

Vector3 npcRouteOrigin = {0};

long npcSavedDateTimeFlag = 0;

Task *npcRegistryTask = 0;

long npcAuthoredEntryCount = 0, npcRouteEntryCount = 0, npcRouteTableReady = 0;

unsigned long npcFrameCount;

long npcScheduleRecordCount = 0;

unsigned char **npcScheduleRecords = 0;

NpcRouteSpline *npcScriptRouteTable;

unsigned short npcRouteMovementMask;

unsigned char npcUsesMainSchedule;

signed char npcRouteMovementCursor;

NpcRouteStateContextPrefix *npcActiveRouteContext;

Task *npcPendingRegistryTask = 0, *npcRegistryRetainedTask = 0;

long npcScheduleAreaPointCount = 0, npcScheduleRouteCount = 0;

NpcRouteLiveEntry *npcCrowdHead = 0, *npcCrowdBookmark = 0;

NpcAreaRestriction npcAreaRestrictions[8];

long npcAreaRestrictionCount, npcScheduleFloor = 0;

long npcActiveStreamCost = 0;

long npcPoolTarget = 0;
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
long npcPoolMinimum = 0;
long (*npcViewVisibilityCallback)(NpcRouteLiveEntry *entry) = 0;
#endif

#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
unsigned char npcSlotFlags[0x1b6];
#else
unsigned char *npcSlotFlags = 0;
long npcEntryCapacity = 0;
#endif

NpcRouteResetGroupHeader *npcRouteResetGroup = 0;

shen_name npcLoadedArea;

NpcTransitionRuntimeSlot npcTransitionRuntimeSlots[4];

static char npcHumanFilename[8] = {0, 0, 0, 0, '.', 'b', 'i', 'n'};

static const char *GetNpcHumanFilename(shen_name name);

/* @verified - d */
long IsNpcRegistryTaskActive(void) {
    return npcRegistryTask != 0;
}

/* @verified - d */
unsigned long GetNpcNewLoadState(void) {
    return npcNewLoadState;
}

/* @verified - d */
unsigned long EV_NPC_NewLoadSw(unsigned long state) {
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

/* @verified - d */
long npcGetCurrentTimeSimState(void) {
    return npcCurrentTimeSimState;
}

/* @verified - d */
long npcSetCurrentTimeSimStateEnabled(void) {
    npcCurrentTimeSimState = 1;
    return 1;
}

/* @verified - d */
long ResetCurrentTimeSimState(void) {
    npcCurrentTimeSimState = 0;
    return 0;
}

/* @verified - d */
unsigned char QueryNpcSceneMotionPlaying(shen_name name) {
    return IsNpcRegistryTaskActive() ? IsNpcSceneMotionPlaying(name) : 0;
}

long NpcRegistryUnusedQueryA(void) {
    if (IsNpcRegistryTaskActive())
        return 0;
    return 0;
}

long NpcRegistryUnusedQueryB(void) {
    if (IsNpcRegistryTaskActive())
        return 0;
    return 0;
}

/* @verified - d */
void ResetNpcLoadState(void) {
    g_npcFileState.filename[0] = 0;
}

char *GetNpcScheduleFilename(void) {
    return g_npcFileState.filename;
}

unsigned long GetNpcScheduleVersion(void) {
    NpcFileState *state = &g_npcFileState;
    return state->version;
}

unsigned char *GetNpcScheduleEntryData(void) {
    NpcFileState *state = &g_npcFileState;
    return state->entries;
}

#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
void ResetNpcColdState(void) {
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

/* @verified - d */
void npcInitData(void) {
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    ResetNpcColdState();
#endif
    AllocateNPCH();
    npcInitDataInternal();
    ResetNpcLoadState();
    ClearNpcScheduleSeeds();
}

void ResetNpcScheduleState(void) {
    ResetNpcLoadState();
    ClearNpcScheduleSeeds();
}

#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
void InitializeNpcFlags(void) {
    ResetNpcColdState();
    ResetNpcLoadState();
    ClearNpcScheduleSeeds();
}
#endif

/* @verified - d */
Task *npc_Callback_Enqueue(signed char index, long act, shen_name area) {
    npcLoadedArea = area;
    npcRegistryTask = 0;
    npcHumansReady = 0;
    EV_NPC_NewLoadSw(0);
    npcPendingRegistryTask = EnqueueTaskWithoutParameter(NpcRegistryTask_Callback, index, 2, SHEN_NAME4('N', 'P', 'C', 'T'));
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
            AssignCallbackForTask(npcPendingRegistryTask, NpcRegistryTask_Nullsub);
            npcPendingRegistryTask = 0;
        }
    }
    return npcPendingRegistryTask;
}

/* @verified - d */
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
void LoadNpcMotionClipFile(const char *filename, long slot, unsigned short fallbackMotion) {
#else
void LoadNpcMotionClipFile(const char *filename, long slot) {
#endif
    char directory[64];
    unsigned long *cursor;
    sprintf(directory, npcDirectoryFormat, (int)g_loadedActNumber);
    cursor = (unsigned long *)ReadFile(directory, filename, NPC_MOTION_CLIP_MEMORY);
    if (!cursor)
        return;
    npcMotionClipBoneCounts[slot] = *cursor++;
    npcMotionClipFrameCounts[slot] = *cursor++;
    cursor += sizeof(NpcMotionClipHeader) / sizeof(unsigned long) - 2;
    npcMotionClipFrames[slot] = (const Matrix4x4 *)cursor;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    npcMotionClipFallbackAnimations[slot] = fallbackMotion;
#endif
}

/* @verified - d */
long MatchNpcAreaSelector(shen_name selector, shen_name area) {
    const char *selectorChars = (const char *)&selector;
    const char *areaChars = (const char *)&area;
    char index;
    for (index = 0; index < 4; ++index, ++selectorChars, ++areaChars)
        if (*selectorChars != '*' && *selectorChars != *areaChars)
            return 0;
    return 1;
}

/* @verified - d */
long ReadNPCArea(shen_name area, long loadResources, const char *filename) {
    char directory[64];
    long changed;
    NpcAreaProfile *profile = 0;
    long selected = 0;
    unsigned char *storage;
    long version;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    sprintf(directory, npcDirectoryFormat, (int)g_loadedActNumber);
#endif
    storage = (unsigned char *)shenLoadFile("misc", "npcarea.bin", NPC_AREA_PROFILE_MEMORY);
    version = *(const long *)storage;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    if (version == 4 && (profile = (NpcAreaProfile *)(storage + 4))->selectors) {
#else
    switch (version) {
    case 6:
    case 7: {
        profile = (NpcAreaProfile *)(storage + 4);
        if (profile->selectors) {
#endif
        do {
            profile->selectors = (shen_name *)((unsigned long)profile->selectors + (unsigned long)storage);
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            if (profile->actMask && ((profile->actMask >> g_loadedActNumber) & 1) == 0) {
                ++profile;
                continue;
            }
#endif
            for (; *profile->selectors; ++profile->selectors) {
                if (MatchNpcAreaSelector(*profile->selectors, area)) {
                    if (filename) {
                        profile->filename = (const char *)((unsigned long)profile->filename + (unsigned long)storage);
                        if (!strcmp(filename, profile->filename))
                            selected = 1;
                    } else {
                        short condition = profile->condition;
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
                    profile->filename = (const char *)((unsigned long)profile->filename + (unsigned long)storage);
                if (profile->motionFiles) {
                    const char **file;
                    profile->motionFiles = (const char **)((unsigned long)profile->motionFiles + (unsigned long)storage);
                    for (file = profile->motionFiles; *file; ++file)
                        *file = (const char *)((unsigned long)storage + (unsigned long)*file);
                }
                if (profile->clipFiles) {
                    const char **file;
                    profile->clipFiles = (const char **)((unsigned long)profile->clipFiles + (unsigned long)storage);
                    for (file = profile->clipFiles; *file; ++file)
                        *file = (const char *)((unsigned long)storage + (unsigned long)*file);
                }
                break;
            }
        } while (profile->selectors);
    }
    if (loadResources) {
        if (selected != 1 || !profile->motionMode)
            ReadMoti("misc", "NPC.MOT");
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        if (selected != 1 || profile->motionMode != 2)
#endif
            ReadMoti("misc", "NPC_TBL.MOT");
        RegisterMotionPropBank(ReadFile("misc", "NPC.MPT", NPC_BASE_MOTION_PROP_MEMORY));
    }
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        if (selected == 1 && (profile->visibilityFlags & 1U))
            npcViewVisibilityCallback = UpdateNpcPositionVisibility;
        else
            npcViewVisibilityCallback = UpdateNpcViewVisibility;
    } break;
    default:
        if (loadResources) {
            ReadMoti("misc", "NPC.MOT");
            ReadMoti("misc", "NPC_TBL.MOT");
            RegisterMotionPropBank(ReadFile("misc", "NPC.MPT", NPC_BASE_MOTION_PROP_MEMORY));
        }
        npcViewVisibilityCallback = UpdateNpcViewVisibility;
    }
    sprintf(directory, npcDirectoryFormat, (int)g_loadedActNumber);
#endif
    changed = 0;
    if (!selected) {
        if (strcmp(g_npcFileState.filename, npcAreaBinaryFilenames[g_loadedActNumber])) {
            shenLoadFileInto(directory, npcAreaBinaryFilenames[g_loadedActNumber], g_npcFileState.binaryStorage, g_npcFileState.capacity);
            strcpy(g_npcFileState.filename, npcAreaBinaryFilenames[g_loadedActNumber]);
            changed = 1;
        }
        npcPoolTarget = 32;
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        npcPoolMinimum = -1;
    } else switch (version) {
    case 6:
    case 7:
#else
    } else if (version == 4) {
#endif
        if (strcmp(g_npcFileState.filename, profile->filename)) {
            shenLoadFileInto(directory, profile->filename, g_npcFileState.binaryStorage, g_npcFileState.capacity);
            strcpy(g_npcFileState.filename, profile->filename);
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
            long index;
            if (profile->clipFiles)
                for (index = 0; profile->clipFiles[index]; ++index)
                    if (strcmp(profile->clipFiles[index], "NONE"))
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
                        LoadNpcMotionClipFile(profile->clipFiles[index], index, 0);
#else
                        LoadNpcMotionClipFile(profile->clipFiles[index], index);
#endif
            if (profile->motionFiles) {
                for (index = 0; profile->motionFiles[index]; ++index) {
                    if (strstr(profile->motionFiles[index], ".MOT"))
                        ReadMoti(directory, profile->motionFiles[index]);
                    else
                        RegisterMotionPropBank(ReadFile(directory, profile->motionFiles[index], NPC_PROFILE_MOTION_PROP_MEMORY));
                }
            }
        }
    }
    FreeTaskData(storage);
    return changed;
}

/* @verified - d */
void ResetNpcRouteOrigin(void) {
    long index;
    const char *data;
    npcRouteOrigin.x = npcRouteOrigin.z = 0.0f;
    index = 0;
    data = (const char *)g_npcFileState.origins;
    do {
        for (; index < 8; ++index)
            if (data[index] == ((const char *)&g_npcFileState.area)[0]) {
                const float *points;
                long odd;
                npcRouteOrigin.x = (points = (const float *)(data + 8))[index * 2];
                odd = index * 2 + 1;
                npcRouteOrigin.z = points[odd];
                return;
            }
    } while (0);
}

/* @verified - d */
void LoadCurrentNpcSchedule(const char *filename, long loadResources) {
    if (!loadResources)
        EV_ResetFreeTalkFlags();
    npcScheduleFloor = (long)GetQronNextStream();
    if (ReadNPCArea(g_npcFileState.area, loadResources, filename)) {
        g_npcFileState.version = ((unsigned long *)g_npcFileState.binaryStorage)[0];
        g_npcFileState.flags = ((unsigned long *)g_npcFileState.binaryStorage)[1];
        if (g_npcFileState.version == 4) {
            npcScheduleRecordCount = ((unsigned long *)g_npcFileState.binaryStorage)[2];
            g_npcFileState.records = (unsigned char **)(g_npcFileState.binaryStorage + ((unsigned long *)g_npcFileState.binaryStorage)[3]);
            npcScheduleAreaPointCount = ((unsigned long *)g_npcFileState.binaryStorage)[4];
            g_npcFileState.points = (NpcAreaPoint *)(g_npcFileState.binaryStorage + ((unsigned long *)g_npcFileState.binaryStorage)[5]);
            npcScheduleRouteCount = ((unsigned long *)g_npcFileState.binaryStorage)[6];
            g_npcFileState.routes = (NpcRouteSpline *)(g_npcFileState.binaryStorage + ((unsigned long *)g_npcFileState.binaryStorage)[7]);
            g_npcFileState.origins = g_npcFileState.binaryStorage + 0x20;
            g_npcFileState.resetGroups = (NpcRouteResetGroupHeader *)(g_npcFileState.binaryStorage + ((unsigned long *)g_npcFileState.binaryStorage)[0x1a]);
            g_npcFileState.entries = g_npcFileState.binaryStorage + ((unsigned long *)g_npcFileState.binaryStorage)[0x1b];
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

/* @verified - d */
void NPC_Route_Control(void) {
    long index;
    if (!npcPendingRegistryTask)
        return;
    npcRegistryTask = npcPendingRegistryTask;
    for (index = 0; index < 8; ++index)
        npcMotionClipFrames[index] = 0;
    LoadCurrentNpcSchedule(0, 1);
    EV_NPC_NewLoadSw(1);
}

/* @verified - d */
void EV_LoadNPCTable(const char *filename) {
    if (!npcPendingRegistryTask)
        return;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    EV_ResetFreeTalkFlags();
#endif
    LoadCurrentNpcSchedule(filename, 0);
}

#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
unsigned long SetNpcColdResetMode(unsigned long mode) {
    if (!mode)
        ResetNpcColdStreams();
    npcColdResetMode = mode;
    return mode;
}
#endif

/* @verified - d */
void NpcRegistryTask_Nullsub(void *data) {
}

/* @verified - d */
void NpcRegistryTask_Callback(void *data) {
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

/* @verified - d */
void ClearNpcHumanSlots(void) {
    long count = *(const long *)npcHumanIndex;
    NpcHumanPakSlot *slot = npcHumanSlots;
    while (--count != -1) {
        slot->state = NpcHumanPakEmpty;
        slot->pak = 0;
        ++slot;
    }
}

/* @verified - d */
void AllocateNPCH(void) {
    char directory[32];
    sprintf(directory, npcDirectoryFormat, g_loadedActNumber);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    npcHumanIndex = (unsigned char *)ReadFile(directory, "HUMANS.idx", NPC_HUMAN_INDEX_MEMORY);
    SetTaskDataMotionFlag(npcHumanIndex);
    npcHumanSlots = (NpcHumanPakSlot *)AllocateStaticOrDynamicBlock(*(const unsigned long *)npcHumanIndex * sizeof(NpcHumanPakSlot), NPC_HUMAN_SLOT_MEMORY);
#else
    npcHumanIndex = (unsigned char *)shenLoadFile(directory, "HUMANS.idx", NPC_HUMAN_INDEX_MEMORY);
    SetTaskDataMotionFlag(npcHumanIndex);
    npcHumanSlots = (NpcHumanPakSlot *)AllocateTaskData(*(const unsigned long *)npcHumanIndex * sizeof(NpcHumanPakSlot), NPC_HUMAN_SLOT_MEMORY);
#endif
    SetTaskDataMotionFlag(npcHumanSlots);
    ClearNpcHumanSlots();
}

/* @verified - d */
unsigned char npcInitDataInternal(void) {
    char directory[64];
    sprintf(directory, npcDirectoryFormat, g_loadedActNumber);
    g_npcFileState.capacity = shenOpenFile(directory, npcDefaultBinaryFilenames[g_loadedActNumber]);
    g_npcFileState.binaryStorage = (unsigned char *)AllocateStaticOrDynamicBlock(g_npcFileState.capacity, NPC_BINARY_MEMORY);
    SetTaskDataMotionFlag(g_npcFileState.binaryStorage);
    InitializeNpcEntryStorage();
    return InitializeNpcAreaRouteStore();
}

/* @verified - d */
void npcSetupHumans(void) {
    char directory[32];
    sprintf(directory, npcDirectoryFormat, (int)g_loadedActNumber);
    npcHumansAfs = MountPakAfs(directory, "HUMANS.afs");
    SetupPakSpace(1024);
    ClearNpcHumanSlots();
    npcHumansReady = 1;
}

/* @verified - d */
static long GetNpcHumanTextureSize(long index) {
    const long *words = (const long *)npcHumanIndex;
    const long count = *words++;
    return count > index ? words[count + index] + 0xc18 : 0;
}

/* @verified - d */
long npcLoadHuman(shen_name packageName, shen_name characterName, unsigned long flags) {
    long index;
    unsigned int totalTexture, scratch;
    if (!npcHumansReady)
        return 0;
    index = npcLoadFromPak(packageName);
    if (index < 0)
        return -1;
    switch (npcHumanSlots[index].state) {
    case NpcHumanPakEmpty:
        npcHumanSlots[index].state = NpcHumanPakRequested;
    case NpcHumanPakRequested: {
        long size;
        if (PakLoadWait())
            return 0;
        size = GetNpcHumanTextureSize(index);
        if (!size) {
            npcHumanSlots[index].state = NpcHumanPakEmpty;
            return -2;
        }
        QueryFreeTextureMemory(&totalTexture, &scratch);
        if (size > (long)totalTexture) {
            npcHumanSlots[index].state = NpcHumanPakEmpty;
            return -4;
        }
        if (!npcHumansInUse || !npcHasCachedPak) {
            AnalyzeFreeList(&scratch, &npcLargestSceneBlock, &scratch);
            npcLargestSceneBlock -= 0xc800U;
            npcHasCachedPak = 1;
        }
        if (size > (long)npcLargestSceneBlock) {
            npcHumanSlots[index].state = NpcHumanPakEmpty;
            return -3;
        }
        if (flags)
            npcHumanSlots[index].pak = RequestPakFromAfsWithAllocation(npcHumansAfs, index * 2, index * 2 + 1);
        else
            npcHumanSlots[index].pak = RequestPakFromAfs(npcHumansAfs, index * 2, index * 2 + 1);
        if (npcHumanSlots[index].pak) {
            npcHumanSlots[index].state = NpcHumanPakReady;
            npcHasCachedPak = 0;
        }
        return 0;
    }
    case NpcHumanPakReady: {
        MapControlData *control;
        Character *character;
        PakGlobalData *package;
        const char *filename;
        const unsigned char *source;
        scratch = GetPakReadiness(npcHumanSlots[index].pak);
        if ((long)scratch < 0) {
            CancelPakSlot(npcHumanSlots[index].pak);
            npcHumanSlots[index].pak = 0;
            npcHumanSlots[index].state = NpcHumanPakEmpty;
            return -6;
        }
        if (!scratch)
            return 0;
        control = (MapControlData *)GetTaskParameter(g_mapControlTask);
        character = scenFindChara(control->scenarioTask, characterName);
        if (!character) {
            CancelPakSlot(npcHumanSlots[index].pak);
            npcHumanSlots[index].pak = 0;
            npcHumanSlots[index].state = NpcHumanPakEmpty;
            return -5;
        }
        package = npcHumanSlots[index].pak;
        filename = GetNpcHumanFilename(characterName);
        source = (const unsigned char *)FileLoader(package, filename, PACKAGE_BINARY_EXTENSION);
        AttachScenarioFreeTalkCharacter(character, source);
        npcHumanSlots[index].state = NpcHumanPakAttached;
        return 1;
    }
    case NpcHumanPakAttached:
        return 1;
    }
    return 0;
}

/* @verified - d */
long npcReleasePak(shen_name name) {
    long index = npcLoadFromPak(name);
    if (index < 0)
        return 0;
    switch (npcHumanSlots[index].state) {
    case NpcHumanPakEmpty:
    case NpcHumanPakRequested:
        npcHumanSlots[index].state = NpcHumanPakEmpty;
        return 0;
    case NpcHumanPakReady:
    case NpcHumanPakAttached: {
        NpcHumanPakSlot *slot;
        CancelPakSlot(npcHumanSlots[index].pak);
        slot = &npcHumanSlots[index];
        slot->pak = 0;
        slot->state = NpcHumanPakEmpty;
        return 1;
    }
    }
    return 0;
}

long npcCancelHumanPak(shen_name name) {
    long index = npcLoadFromPak(name);
    if (index >= 0) {
        switch (npcHumanSlots[index].state) {
        case NpcHumanPakEmpty:
        case NpcHumanPakRequested:
            break;
        case NpcHumanPakReady:
            CancelPakSlot(npcHumanSlots[index].pak);
            npcHumanSlots[index].pak = 0;
            npcHumanSlots[index].state = NpcHumanPakEmpty;
            return 1;
        default:
            break;
        }
    }
    return 0;
}

/* @verified - d */
long npcLoadFromPak(shen_name name) {
    const unsigned long *names = (const unsigned long *)npcHumanIndex;
    long count = (long)*names++;
    long index;
    for (index = 0; index < count; ++index)
        if (name == *names++)
            return index;
    return -1;
}

/* @verified - d */
static const char *GetNpcHumanFilename(shen_name name) {
    memcpy(npcHumanFilename, &name, sizeof(name));
    return npcHumanFilename;
}

PakGlobalData *npcGetHumanPak(long index) {
    if (index >= 0 && npcHumanSlots[index].state == NpcHumanPakAttached)
        return npcHumanSlots[index].pak;
    return 0;
}

/* @verified - d */
void SetNpcRouteMovementCount(long count) {
    long remaining;
    long index;
    NpcRouteLiveEntry *entry;
    if (count > 10)
        count = 10;
    else if (count < 1)
        count = 1;
    remaining = count;
    npcRouteMovementMask = npcRouteMovementCursor = 0;
    for (index = 0; index < 10 && remaining; ++index) {
        if (RandomFloat() * 10.0f < (float)count || 10 - index == remaining) {
            npcRouteMovementMask |= (unsigned short)(1U << index);
            --remaining;
        }
    }
    entry = GetNpcRouteEntryByIndex(0);
    for (index = 0; index < npcAuthoredEntryCount; ++index, ++entry)
        entry->flags &= 0xfcffffffU;
}

void SetNpcRouteTransitionMotion(NpcRouteLiveEntry *entry, const Vector3 *position, long yaw) {
    NpcRouteStateContextPrefix *context;
    unsigned short motion;
    if (!entry->node)
        return;
    mtwkCopyTransition(entry->motionWork, position, yaw, 6, 3);
    context = &entry->stateContext;
    if (context->flags & 0x10U)
        motion = SelectNpcRunningMotion(entry->node);
    else
        motion = SelectNpcWalkingMotion(entry->node);
    mtwkSetTimeRelated(entry->motionWork, 1, 5, motion);
}

/* @verified - d */
unsigned long SelectNpcRouteMovementSlot(void) {
    const long mask = npcRouteMovementMask;
    const long selected = (mask >> npcRouteMovementCursor) & 1;
    npcRouteMovementCursor = (signed char)(npcRouteMovementCursor + 1);
    if (npcRouteMovementCursor > 10)
        npcRouteMovementCursor = 1;
    else if (npcRouteMovementCursor < 1)
        npcRouteMovementCursor = 10;
    return selected;
}

/* @verified - d */
long GetNpcSavedDateTimeFlag(void) {
    return npcSavedDateTimeFlag;
}

/* @verified - d */
void SetNpcSavedDateTimeFlag(void) {
    npcSavedDateTimeFlag = 1;
}

/* @verified - d */
long ClearNpcSavedDateTimeFlag(void) {
    npcSavedDateTimeFlag = 0;
    return 0;
}

#endif
