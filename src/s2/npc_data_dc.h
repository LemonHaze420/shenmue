#ifndef SHENMUE_S2_NPC_DATA_DC_H
#define SHENMUE_S2_NPC_DATA_DC_H

typedef unsigned long shen_name;
#ifndef SHEN_NAME4
#define SHEN_NAME4(a, b, c, d) ((shen_name)(a) | (shen_name)(b) << 8 | (shen_name)(c) << 16 | (shen_name)(d) << 24)
#endif
typedef struct Vector3 {
    float x, y, z;
} Vector3;
typedef struct Matrix4x4 Matrix4x4;
typedef struct Task Task;
typedef struct Character Character;
typedef struct MotionWork MotionWork;
typedef struct PakGlobalData PakGlobalData;
typedef struct PakAfsPartition PakAfsPartition;
typedef struct NpcRouteSpline NpcRouteSpline;
typedef struct NpcAreaPoint NpcAreaPoint;
typedef struct NpcRouteResetGroupHeader NpcRouteResetGroupHeader;
typedef void (*TaskCallback)(void *);

enum NpcHumanPakState { NpcHumanPakEmpty, NpcHumanPakRequested, NpcHumanPakReady, NpcHumanPakAttached };
typedef struct NpcHumanPakSlot {
    long state;
    PakGlobalData *pak;
} NpcHumanPakSlot;

typedef struct NpcAreaProfile {
    shen_name *selectors;
    const char *filename;
    const char **motionFiles;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    short maximumLiveCount;
#else
    signed char maximumLiveCount, minimumLiveCount;
#endif
    short condition;
    const char **clipFiles;
    unsigned long reserved;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    unsigned long motionMode;
#else
    signed char motionMode;
    signed char actMask;
    unsigned short visibilityFlags;
#endif
} NpcAreaProfile;

typedef struct NpcMotionClipHeader {
    unsigned long boneCount, frameCount;
    unsigned char reserved[0x38];
} NpcMotionClipHeader;

typedef struct NpcAreaRestriction {
    shen_name name;
    Vector3 center;
    float radius;
} NpcAreaRestriction;

typedef struct NpcTransitionRuntimeSlot {
    shen_name character;
    Vector3 position;
    short yaw, visibility;
    const unsigned short *motionSequence;
    Character *node;
    signed char animationSlot, motionCursor;
    unsigned char retained1e[2];
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    float controllerToggle;
#endif
} NpcTransitionRuntimeSlot;

typedef struct NpcRouteStateContextPrefix {
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    unsigned char retained00[0x74];
#else
    unsigned char retained00[0x78];
#endif
    unsigned long flags;
} NpcRouteStateContextPrefix;

typedef struct NpcRouteLiveEntry {
    shen_name name;
    Character *node;
    MotionWork *motionWork;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    unsigned char retained0c[0x24 - 0x0c];
    NpcRouteStateContextPrefix stateContext;
    unsigned char retained9c[0x300 - 0x9c];
    unsigned long flags;
    unsigned char retained304[0x43c - 0x304];
#else
    unsigned char retained0c[0x20 - 0x0c];
    NpcRouteStateContextPrefix stateContext;
    unsigned char retained9c[0x2d8 - 0x9c];
    unsigned long flags;
    unsigned char retained2dc[0x3b8 - 0x2dc];
#endif
} NpcRouteLiveEntry;

typedef struct MapControlData {
    unsigned char retained00[0x0c];
    Task *scenarioTask;
} MapControlData;

typedef struct NpcFileState {
    unsigned char retained00[4];
    unsigned char *binaryStorage;
    NpcRouteSpline *routes;
    NpcAreaPoint *points;
    unsigned char **records;
    unsigned char *origins;
    NpcRouteResetGroupHeader *resetGroups;
    unsigned char *entries;
    long act;
    shen_name area;
    char filename[32];
    unsigned long capacity;
    unsigned long version;
    unsigned long flags;
} NpcFileState;

typedef char NpcDataLayout0[sizeof(NpcAreaProfile) == 0x1c ? 1 : -1];
typedef char NpcDataLayout1[sizeof(NpcMotionClipHeader) == 0x40 ? 1 : -1];
typedef char NpcDataLayout2[sizeof(NpcAreaRestriction) == 0x14 ? 1 : -1];
typedef char NpcDataLayout3[sizeof(NpcFileState) == 0x54 ? 1 : -1];
typedef char NpcDataLayout4[(int)&((NpcFileState *)0)->filename == 0x28 ? 1 : -1];
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
typedef char NpcDataLayout5[sizeof(NpcTransitionRuntimeSlot) == 0x20 ? 1 : -1];
typedef char NpcDataLayout6[sizeof(NpcRouteLiveEntry) == 0x43c ? 1 : -1];
#else
typedef char NpcDataLayout5[sizeof(NpcTransitionRuntimeSlot) == 0x24 ? 1 : -1];
typedef char NpcDataLayout6[sizeof(NpcRouteLiveEntry) == 0x3b8 ? 1 : -1];
#endif
typedef char NpcDataLayout7[(int)&((NpcRouteLiveEntry *)0)->stateContext.flags == 0x98 ? 1 : -1];

#define NPC_HUMAN_INDEX_MEMORY SHEN_NAME4('N', 'P', 'C', 'I')
#define NPC_HUMAN_SLOT_MEMORY SHEN_NAME4('N', 'P', 'C', 'H')
#define NPC_BINARY_MEMORY SHEN_NAME4('N', 'P', 'C', 'B')
#define NPC_AREA_PROFILE_MEMORY SHEN_NAME4('N', 'P', 'C', 'A')
#define NPC_MOTION_CLIP_MEMORY SHEN_NAME4('N', 'P', 'C', 'M')
#define NPC_BASE_MOTION_PROP_MEMORY SHEN_NAME4('N', 'P', 'C', 'P')
#define NPC_PROFILE_MOTION_PROP_MEMORY SHEN_NAME4('N', 'P', 'C', 'p')
#define PACKAGE_BINARY_EXTENSION SHEN_NAME4('B', 'I', 'N', ' ')
#define PlayerFlagReadMode_Internal 0x0b

extern long g_loadedActNumber __asm__("__Q27shenmue2s2.g_loadedActNumber");
extern Task *g_mapControlTask __asm__("__Q27shenmue2s2.g_mapControlTask");
extern PakAfsPartition *npcHumansAfs __asm__("__Q27shenmue2s2.npcHumansAfs");
extern long npcHumansReady __asm__("__Q27shenmue2s2.npcHumansReady");
extern long npcHumansInUse __asm__("__Q27shenmue2s2.npcHumansInUse");
extern long npcHasCachedPak __asm__("__Q27shenmue2s2.npcHasCachedPak");
extern unsigned int npcLargestSceneBlock __asm__("__Q27shenmue2s2.npcLargestSceneBlock");
extern long npcCurrentTimeSimState __asm__("__Q27shenmue2s2.npcCurrentTimeSimState");
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
extern unsigned long npcColdResetMode __asm__("__Q27shenmue2s2.npcColdResetMode");
#endif
#if SHENMUE_TARGET_S2_DC_EU
extern long g_renderCallbackState __asm__("__Q27shenmue2s2.g_renderCallbackState");
#endif

void *AllocateStaticOrDynamicBlock(unsigned int size, shen_name name) __asm__("_AllocateStaticOrDynamicBlock__Q37shenmue2s24HLibUiUl");
void *AllocateTaskData(unsigned int size, shen_name name) __asm__("_AllocateTaskData__Q37shenmue2s24HLibUiUl");
void *AnalyzeFreeList(unsigned int *totalUsable, unsigned int *largestBlock, unsigned int *fragmentation) __asm__("_AnalyzeFreeList__Q37shenmue2s24HLibPUiN21");
void AssignCallbackForTask(Task *task, TaskCallback callback) __asm__("_AssignCallbackForTask__Q37shenmue2s24HLibPQ47shenmue2s24HLib4TaskPFPv_v");
Task *EnqueueTaskWithoutParameter(TaskCallback callback, signed char nextFunctionIndex, signed char taskFlags, long taskToken)
    __asm__("_EnqueueTaskWithoutParameter__Q37shenmue2s24HLibPFPv_vScScl");
int FreeTaskData(void *taskData) __asm__("_FreeTaskData__Q37shenmue2s24HLibPv");
void *GetTaskParameter(Task *task) __asm__("_GetTaskParameter__Q37shenmue2s24HLibPQ47shenmue2s24HLib4Task");
void SetTaskDataMotionFlag(void *taskData) __asm__("_SetTaskDataMotionFlag__Q37shenmue2s24HLibPv");
unsigned char AttachScenarioFreeTalkCharacter(Character *character, const unsigned char *source)
    __asm__("_AttachScenarioFreeTalkCharacter__Q27shenmue2s2PQ37shenmue2s29CharacterPCUc");
long CancelPakSlot(PakGlobalData *package) __asm__("_CancelPakSlot__Q27shenmue2s2PQ37shenmue2s213PakGlobalData");
void ClearNpcScheduleSeeds(void) __asm__("_ClearNpcScheduleSeeds__Q27shenmue2s2v");
void CoreNPCTask(void) __asm__("_CoreNPCTask__Q27shenmue2s2v");
void DrawNpcTransitions(void) __asm__("_DrawNpcTransitions__Q27shenmue2s2v");
long EV_GetPlayerFlag(long mode, long flag) __asm__("_EV_GetPlayerFlag__Q27shenmue2s2ll");
long EV_ResetFreeTalkFlags(void) __asm__("_EV_ResetFreeTalkFlags__Q27shenmue2s2v");
void *FileLoader(PakGlobalData *package, const char *filename, shen_name extension) __asm__("_FileLoader__Q27shenmue2s2PQ37shenmue2s213PakGlobalDataPCcUl");
NpcRouteLiveEntry *GetNpcRouteEntryByIndex(long index) __asm__("_GetNpcRouteEntryByIndex__Q27shenmue2s2l");
long GetPakReadiness(PakGlobalData *package) __asm__("_GetPakReadiness__Q27shenmue2s2PQ37shenmue2s213PakGlobalData");
long GetQronNextStream(void) __asm__("_GetQronNextStream__Q27shenmue2s2v");
void InitializeNpcAreaPointTable(NpcAreaPoint *points) __asm__("_InitializeNpcAreaPointTable__Q27shenmue2s2PQ37shenmue2s212NpcAreaPoint");
unsigned char InitializeNpcAreaRouteStore(void) __asm__("_InitializeNpcAreaRouteStore__Q27shenmue2s2v");
void InitializeNpcEntryStorage(void) __asm__("_InitializeNpcEntryStorage__Q27shenmue2s2v");
void InitializeNpcRouteResetGroups(NpcRouteResetGroupHeader *groups)
    __asm__("_InitializeNpcRouteResetGroups__Q27shenmue2s2PQ37shenmue2s224NpcRouteResetGroupHeader");
void InitializeNpcRouteTable(NpcRouteSpline *routes, long storedClearance) __asm__("_InitializeNpcRouteTable__Q27shenmue2s2PQ37shenmue2s214NpcRouteSplinel");
unsigned char IsNpcSceneMotionPlaying(shen_name name) __asm__("_IsNpcSceneMotionPlaying__Q27shenmue2s2Ul");
PakAfsPartition *MountPakAfs(const char *directory, const char *filename) __asm__("_MountPakAfs__Q27shenmue2s2PCcT1");
long PakLoadWait(void) __asm__("_PakLoadWait__Q27shenmue2s2v");
void PrepareNpcAreaRoutes(void) __asm__("_PrepareNpcAreaRoutes__Q27shenmue2s2v");
void ProjectNpcRouteHeights(NpcRouteSpline *routes) __asm__("_ProjectNpcRouteHeights__Q27shenmue2s2PQ37shenmue2s214NpcRouteSpline");
void QueryFreeTextureMemory(unsigned int *total, unsigned int *largest) __asm__("_QueryFreeTextureMemory__Q27shenmue2s2PUiT1");
float RandomFloat(void) __asm__("_RandomFloat__Q37shenmue2dc3sdkv");
void *ReadFile(const char *directory, const char *filename, shen_name allocationName) __asm__("_ReadFile__Q27shenmue2s2PCcT1Ul");
unsigned long ReadMoti(const char *directory, const char *filename) __asm__("_ReadMoti__Q27shenmue2s2PCcT1");
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
void RebindNpcRouteCharacters(void) __asm__("_RebindNpcRouteCharacters__Q27shenmue2s2v");
long ResetNpcColdStreams(void) __asm__("_ResetNpcColdStreams__Q27shenmue2s2v");
long UpdateNpcPositionVisibility(NpcRouteLiveEntry *entry) __asm__("_UpdateNpcPositionVisibility__Q27shenmue2s2PQ37shenmue2s217NpcRouteLiveEntry");
long UpdateNpcViewVisibility(NpcRouteLiveEntry *entry) __asm__("_UpdateNpcViewVisibility__Q27shenmue2s2PQ37shenmue2s217NpcRouteLiveEntry");
#endif
void RebuildNpcAreaPointGround(NpcAreaPoint *points) __asm__("_RebuildNpcAreaPointGround__Q27shenmue2s2PQ37shenmue2s212NpcAreaPoint");
void RebuildNpcRouteLanes(NpcRouteSpline *routes, long measure, long sampleStep)
    __asm__("_RebuildNpcRouteLanes__Q27shenmue2s2PQ37shenmue2s214NpcRouteSplinell");
void RebuildNpcRuntimeAfterReload(void) __asm__("_RebuildNpcRuntimeAfterReload__Q27shenmue2s2v");
void RegisterAuthoredNpcEntries(unsigned char **records, NpcRouteSpline *routes)
    __asm__("_RegisterAuthoredNpcEntries__Q27shenmue2s2PPUcPQ37shenmue2s214NpcRouteSpline");
unsigned long RegisterMotionPropBank(void *data) __asm__("_RegisterMotionPropBank__Q27shenmue2s2Pv");
PakGlobalData *RequestPakFromAfsWithAllocation(PakAfsPartition *partition, long firstIndex, long secondIndex)
    __asm__("_RequestPakFromAfsWithAllocation__Q27shenmue2s2PQ37shenmue2s215PakAfsPartitionll");
PakGlobalData *RequestPakFromAfs(PakAfsPartition *partition, long firstIndex, long secondIndex)
    __asm__("_RequestPakFromAfs__Q27shenmue2s2PQ37shenmue2s215PakAfsPartitionll");
unsigned short SelectNpcRunningMotion(const Character *character) __asm__("_SelectNpcRunningMotion__Q27shenmue2s2PCQ37shenmue2s29Character");
unsigned short SelectNpcWalkingMotion(const Character *character) __asm__("_SelectNpcWalkingMotion__Q27shenmue2s2PCQ37shenmue2s29Character");
void SetupPakSpace(long budget) __asm__("_SetupPakSpace__Q27shenmue2s2l");
unsigned char mtwkCopyTransition(MotionWork *work, const Vector3 *position, long yaw, long operation, long copyType)
    __asm__("_mtwkCopyTransition__Q27shenmue2s2PQ37shenmue2s210MotionWorkPCQ27shenmuet8Vector3T1Zflll");
unsigned long mtwkSetTimeRelated(MotionWork *work, unsigned long mode, unsigned short slot, unsigned short motionId)
    __asm__("_mtwkSetTimeRelated__Q27shenmue2s2PQ37shenmue2s210MotionWorkUlUsUs");
Character *scenFindChara(Task *scenarioTask, shen_name name) __asm__("_scenFindChara__Q27shenmue2s2PQ47shenmue2s24HLib4TaskUl");
long shenLoadFileInto(const char *directory, const char *filename, void *destination, unsigned long size) __asm__("_shenLoadFile__Q27shenmue2s2PCcT1PvUl");
void *shenLoadFile(const char *directory, const char *filename, shen_name allocationName) __asm__("_shenLoadFile__Q27shenmue2s2PCcT1Ul");
unsigned long shenOpenFile(const char *directory, const char *filename) __asm__("_shenOpenFile__Q27shenmue2s2PCcT1");
int sprintf(char *buffer, const char *format, ...);
int strcmp(const char *first, const char *second);
char *strcpy(char *destination, const char *source);
char *strstr(const char *text, const char *pattern);
void *memcpy(void *destination, const void *source, unsigned int size);

extern NpcFileState g_npcFileState __asm__("__Q27shenmue2s2.g_npcFileState");
extern unsigned char *npcHumanIndex __asm__("__Q27shenmue2s2.npcHumanIndex");
extern NpcHumanPakSlot *npcHumanSlots __asm__("__Q27shenmue2s2.npcHumanSlots");
extern unsigned char *npcEntryStorage __asm__("__Q27shenmue2s2.npcEntryStorage");
extern unsigned char *npcAreaRouteStore __asm__("__Q27shenmue2s2.npcAreaRouteStore");
extern unsigned long npcNewLoadState __asm__("__Q27shenmue2s2.npcNewLoadState");
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
extern long npcWaitBypassActive __asm__("__Q27shenmue2s2.npcWaitBypassActive");
extern long npcWaitSawLoadFailure __asm__("__Q27shenmue2s2.npcWaitSawLoadFailure");
extern unsigned long npcWaitFrames __asm__("__Q27shenmue2s2.npcWaitFrames");
#endif
extern shen_name npcScheduleSeedNames[2] __asm__("__Q27shenmue2s2.npcScheduleSeedNames");
extern const Matrix4x4 *npcMotionClipFrames[8] __asm__("__Q27shenmue2s2.npcMotionClipFrames");
extern unsigned long npcMotionClipBoneCounts[8] __asm__("__Q27shenmue2s2.npcMotionClipBoneCounts");
extern unsigned long npcMotionClipFrameCounts[8] __asm__("__Q27shenmue2s2.npcMotionClipFrameCounts");
extern unsigned short npcMotionClipFallbackAnimations[8] __asm__("__Q27shenmue2s2.npcMotionClipFallbackAnimations");
extern NpcRouteSpline *npcRouteNodes __asm__("__Q27shenmue2s2.npcRouteNodes");
extern Vector3 npcRouteOrigin __asm__("__Q27shenmue2s2.npcRouteOrigin");
extern long npcSavedDateTimeFlag __asm__("__Q27shenmue2s2.npcSavedDateTimeFlag");
extern Task *npcRegistryTask __asm__("__Q27shenmue2s2.npcRegistryTask");
extern long npcAuthoredEntryCount __asm__("__Q27shenmue2s2.npcAuthoredEntryCount");
extern long npcRouteEntryCount __asm__("__Q27shenmue2s2.npcRouteEntryCount");
extern long npcRouteTableReady __asm__("__Q27shenmue2s2.npcRouteTableReady");
extern unsigned long npcFrameCount __asm__("__Q27shenmue2s2.npcFrameCount");
extern long npcScheduleRecordCount __asm__("__Q27shenmue2s2.npcScheduleRecordCount");
extern unsigned char **npcScheduleRecords __asm__("__Q27shenmue2s2.npcScheduleRecords");
extern NpcRouteSpline *npcScriptRouteTable __asm__("__Q27shenmue2s2.npcScriptRouteTable");
extern unsigned short npcRouteMovementMask __asm__("__Q27shenmue2s2.npcRouteMovementMask");
extern unsigned char npcUsesMainSchedule __asm__("__Q27shenmue2s2.npcUsesMainSchedule");
extern signed char npcRouteMovementCursor __asm__("__Q27shenmue2s2.npcRouteMovementCursor");
extern NpcRouteStateContextPrefix *npcActiveRouteContext __asm__("__Q27shenmue2s2.npcActiveRouteContext");
extern Task *npcPendingRegistryTask __asm__("__Q27shenmue2s2.npcPendingRegistryTask");
extern Task *npcRegistryRetainedTask __asm__("__Q27shenmue2s2.npcRegistryRetainedTask");
extern long npcScheduleAreaPointCount __asm__("__Q27shenmue2s2.npcScheduleAreaPointCount");
extern long npcScheduleRouteCount __asm__("__Q27shenmue2s2.npcScheduleRouteCount");
extern NpcRouteLiveEntry *npcCrowdHead __asm__("__Q27shenmue2s2.npcCrowdHead");
extern NpcRouteLiveEntry *npcCrowdBookmark __asm__("__Q27shenmue2s2.npcCrowdBookmark");
extern NpcAreaRestriction npcAreaRestrictions[8] __asm__("__Q27shenmue2s2.npcAreaRestrictions");
extern long npcAreaRestrictionCount __asm__("__Q27shenmue2s2.npcAreaRestrictionCount");
extern long npcScheduleFloor __asm__("__Q27shenmue2s2.npcScheduleFloor");
extern long npcActiveStreamCost __asm__("__Q27shenmue2s2.npcActiveStreamCost");
extern long npcPoolTarget __asm__("__Q27shenmue2s2.npcPoolTarget");
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
extern unsigned char npcSlotFlags[0x1b6] __asm__("__Q27shenmue2s2.npcSlotFlags");
#else
extern long npcPoolMinimum __asm__("__Q27shenmue2s2.npcPoolMinimum");
extern long (*npcViewVisibilityCallback)(NpcRouteLiveEntry *entry) __asm__("__Q27shenmue2s2.npcViewVisibilityCallback");
extern unsigned char *npcSlotFlags __asm__("__Q27shenmue2s2.npcSlotFlags");
extern long npcEntryCapacity __asm__("__Q27shenmue2s2.npcEntryCapacity");
#endif
extern NpcRouteResetGroupHeader *npcRouteResetGroup __asm__("__Q27shenmue2s2.npcRouteResetGroup");
extern shen_name npcLoadedArea __asm__("__Q27shenmue2s2.npcLoadedArea");
extern NpcTransitionRuntimeSlot npcTransitionRuntimeSlots[4] __asm__("__Q27shenmue2s2.npcTransitionRuntimeSlots");

long IsNpcRegistryTaskActive(void) __asm__("_IsNpcRegistryTaskActive__Q27shenmue2s2v");
unsigned long GetNpcNewLoadState(void) __asm__("_GetNpcNewLoadState__Q27shenmue2s2v");
unsigned long EV_NPC_NewLoadSw(unsigned long state) __asm__("_EV_NPC_NewLoadSw__Q27shenmue2s2Ul");
long npcGetCurrentTimeSimState(void) __asm__("_npcGetCurrentTimeSimState__Q27shenmue2s2v");
long npcSetCurrentTimeSimStateEnabled(void) __asm__("_npcSetCurrentTimeSimStateEnabled__Q27shenmue2s2v");
long ResetCurrentTimeSimState(void) __asm__("_ResetCurrentTimeSimState__Q27shenmue2s2v");
unsigned char QueryNpcSceneMotionPlaying(shen_name name) __asm__("_QueryNpcSceneMotionPlaying__Q27shenmue2s2Ul");
long NpcRegistryUnusedQueryA(void) __asm__("_NpcRegistryUnusedQueryA__Q27shenmue2s2v");
long NpcRegistryUnusedQueryB(void) __asm__("_NpcRegistryUnusedQueryB__Q27shenmue2s2v");
void ResetNpcLoadState(void) __asm__("_ResetNpcLoadState__Q27shenmue2s2v");
char *GetNpcScheduleFilename(void) __asm__("_GetNpcScheduleFilename__Q27shenmue2s2v");
unsigned long GetNpcScheduleVersion(void) __asm__("_GetNpcScheduleVersion__Q27shenmue2s2v");
unsigned char *GetNpcScheduleEntryData(void) __asm__("_GetNpcScheduleEntryData__Q27shenmue2s2v");
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
void ResetNpcColdState(void) __asm__("_ResetNpcColdState__Q27shenmue2s2v");
void InitializeNpcFlags(void) __asm__("_InitializeNpcFlags__Q27shenmue2s2v");
unsigned long SetNpcColdResetMode(unsigned long mode) __asm__("_SetNpcColdResetMode__Q27shenmue2s2Ul");
#endif
void npcInitData(void) __asm__("_npcInitData__Q27shenmue2s2v");
void ResetNpcScheduleState(void) __asm__("_ResetNpcScheduleState__Q27shenmue2s2v");
Task *npc_Callback_Enqueue(signed char index, long act, shen_name area) __asm__("_npc_Callback_Enqueue__Q27shenmue2s2SclUl");
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
void LoadNpcMotionClipFile(const char *filename, long slot, unsigned short fallbackMotion) __asm__("_LoadNpcMotionClipFile__Q27shenmue2s2PCclUs");
#else
void LoadNpcMotionClipFile(const char *filename, long slot) __asm__("_LoadNpcMotionClipFile__Q27shenmue2s2PCcl");
#endif
long MatchNpcAreaSelector(shen_name selector, shen_name area) __asm__("_MatchNpcAreaSelector__Q27shenmue2s2UlUl");
long ReadNPCArea(shen_name area, long loadResources, const char *filename) __asm__("_ReadNPCArea__Q27shenmue2s2UllPCc");
void ResetNpcRouteOrigin(void) __asm__("_ResetNpcRouteOrigin__Q27shenmue2s2v");
void LoadCurrentNpcSchedule(const char *filename, long loadResources) __asm__("_LoadCurrentNpcSchedule__Q27shenmue2s2PCcl");
void NPC_Route_Control(void) __asm__("_NPC_Route_Control__Q27shenmue2s2v");
void EV_LoadNPCTable(const char *filename) __asm__("_EV_LoadNPCTable__Q27shenmue2s2PCc");
void NpcRegistryTask_Nullsub(void *data) __asm__("_NpcRegistryTask_Nullsub__Q27shenmue2s2Pv");
void NpcRegistryTask_Callback(void *data) __asm__("_NpcRegistryTask_Callback__Q27shenmue2s2Pv");
void ClearNpcHumanSlots(void) __asm__("_ClearNpcHumanSlots__Q27shenmue2s2v");
void AllocateNPCH(void) __asm__("_AllocateNPCH__Q27shenmue2s2v");
unsigned char npcInitDataInternal(void) __asm__("_npcInitDataInternal__Q27shenmue2s2v");
void npcSetupHumans(void) __asm__("_npcSetupHumans__Q27shenmue2s2v");
long npcLoadHuman(shen_name packageName, shen_name characterName, unsigned long flags) __asm__("_npcLoadHuman__Q27shenmue2s2UlUlUl");
long npcReleasePak(shen_name name) __asm__("_npcReleasePak__Q27shenmue2s2Ul");
long npcCancelHumanPak(shen_name name) __asm__("_npcCancelHumanPak__Q27shenmue2s2Ul");
long npcLoadFromPak(shen_name name) __asm__("_npcLoadFromPak__Q27shenmue2s2Ul");
PakGlobalData *npcGetHumanPak(long index) __asm__("_npcGetHumanPak__Q27shenmue2s2l");
void SetNpcRouteMovementCount(long count) __asm__("_SetNpcRouteMovementCount__Q27shenmue2s2l");
void SetNpcRouteTransitionMotion(NpcRouteLiveEntry *entry, const Vector3 *position, long yaw)
    __asm__("_SetNpcRouteTransitionMotion__Q27shenmue2s2PQ37shenmue2s217NpcRouteLiveEntryPCQ27shenmuet8Vector3T1Zfl");
unsigned long SelectNpcRouteMovementSlot(void) __asm__("_SelectNpcRouteMovementSlot__Q27shenmue2s2v");
long GetNpcSavedDateTimeFlag(void) __asm__("_GetNpcSavedDateTimeFlag__Q27shenmue2s2v");
void SetNpcSavedDateTimeFlag(void) __asm__("_SetNpcSavedDateTimeFlag__Q27shenmue2s2v");
long ClearNpcSavedDateTimeFlag(void) __asm__("_ClearNpcSavedDateTimeFlag__Q27shenmue2s2v");

#endif
