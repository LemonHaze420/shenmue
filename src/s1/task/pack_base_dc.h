#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_PACK_HPP)
#define SHENMUE_S1_TASK_PACK_HPP
#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/hlib_dc.h"
#include "s1/file_state_dc.h"

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

#define TASK_PACK ((shen_name)(SHEN_NAME4('P', 'A', 'C', 'K')))
#define PACK_PAKF ((shen_name)(SHEN_NAME4('P', 'A', 'K', 'F')))
#define PACK_PAKS ((shen_name)(SHEN_NAME4('P', 'A', 'K', 'S')))
#define PACK_PAKT ((shen_name)(SHEN_NAME4('P', 'A', 'K', 'T')))
#define PACK_PAKM ((shen_name)(SHEN_NAME4('P', 'A', 'K', 'M')))
#define PACK_PAKC ((shen_name)(SHEN_NAME4('P', 'A', 'K', 'C')))
#define PACK_MOTN ((shen_name)(SHEN_NAME4('M', 'O', 'T', 'N')))
#define PACK_CHRT ((shen_name)(SHEN_NAME4('C', 'H', 'R', 'T')))
#define PACK_AUTH ((shen_name)(SHEN_NAME4('A', 'U', 'T', 'H')))
#define PACK_COLI ((shen_name)(SHEN_NAME4('C', 'O', 'L', 'I')))
#define PACK_DYNM ((shen_name)(SHEN_NAME4('D', 'Y', 'N', 'M')))
SHEN_INLINE constexpr shen_name PACK_DYNA = SHEN_NAME4('D', 'Y', 'N', 'A');
#define PACK_MAPM ((shen_name)(SHEN_NAME4('M', 'A', 'P', 'M')))
#define PACK_CHRM ((shen_name)(SHEN_NAME4('C', 'H', 'R', 'M')))
#define PACK_BIN ((shen_name)(SHEN_NAME4('B', 'I', 'N', ' ')))
#define PACK_ALL ((shen_name)(SHEN_NAME4('*', '*', '*', '*')))
enum { kPackSlotCount = 32 };
enum { kPackOwnerCount = 8 };
SHEN_INLINE constexpr float kPackTimerTicksPerMicrosecond = 12.5f;

struct PakChunkHeader {
    shen_name tag;
    uint32_t size;
};

struct PakFileHeader {
    shen_name tag;
    uint32_t directoryOffset;
    uint32_t retained08;
    int32_t count;
};

struct PakDirectory {
    shen_name tag;
    uint32_t size;
    int32_t entryCount;
    uint32_t entriesOffset;
};

struct PakDirectoryEntry {
    char name[8];
    shen_name tag;
    uint32_t dataOffset;
    uint32_t size;
};
#else
#include "s1/d3t/namespace_dc.h"
#include "s1/hlib_dc.h"
#include "platform/dc/package_dc.h"
#include "common/math_dc.h"

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

#define PACK_FILE_BIN SHEN_NAME4('B', 'I', 'N', ' ')

enum PackSlotFlags SHEN_ENUM_BASE(uint32_t) {
    PackSlotAsyncCachedRead = 0x80000000,
    PackSlotHasChrt = 0x40000000,
    PackSlotPaksPhase = 0x20000000,
    PackSlotGzip = 0x10000000,
    PackSlotSpecialAllocation = 0x08000000,
    PackSlotFlags_EnumEnd
};

enum PackDataFlags SHEN_ENUM_BASE(uint32_t) { PackDataSkipPksFollowup = 0x2, PackDataLoadPksDirect = 0x4 };

#pragma pack(push, 1)
struct PackTaskData {
    uint32_t tag;
    uint32_t chidParseGuard;
    uint32_t usePackCache;
    char rootDirectory[(SHENMUE_IS_DC && SHENMUE_IS_S1) ? 0x20 : 0x24];
    void *chrtData;
    uint32_t chrtSize;
    PackSlot *readyPack;
    PackSlot *loadingSlot;
    PackSlot *pendingPakf;
    PackSlot *activeReader;
    uint32_t flags;
    int32_t callbackBudget;
    int32_t adfsRetryCount;
};

struct PackOwner {
    PackAdfsWrapper *adfsWrapper;
    char directory[0x20];
    char filename[0x10];
    int32_t referenceCount;
};

struct PackAdfsWrapper {
    int32_t status;
    TaskData *taskData;
};

extern SHEN_ARRAY(PackAdfsWrapper, (SHENMUE_IS_DC && SHENMUE_IS_S1) ? 32 : 12, g_adfsWrappers);

struct PackOpenFile {
    char path[0x104];
    uint32_t fileId;
    int32_t field_108;
};

struct PakFileHeader {
    uint32_t magic;
    uint32_t directoryOffset;
    uint32_t field_08;
    uint32_t count;
};

struct PakChunkHeader {
    uint32_t tag;
    uint32_t size;
};
#endif

struct PackModel {
    PakChunkHeader *pakf;
    void *model;
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
    int32_t textureCount;
#else
    uint32_t textureCount;
#endif
    int32_t characterType;
};

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
struct PackOwner {
    int32_t *archivePartitionId;
    char directory[128];
    char filename[16];
    int32_t referenceCount;
};

struct PackSlot {
    uint32_t state;
    PakFileHeader *pakData;
    int32_t loadingPks;
    char name[24];
    PackOwner *owner;
    int32_t pkfInnerIndex;
    int32_t pksInnerIndex;
    int32_t chunkIndex;
    int32_t *textureIds;
    PakChunkHeader *textureCursor;
    int32_t textureIndex;
    void *collisionData;
    int32_t motionIndex;
    int32_t *motionHandles;
    void *dynamicMapData;
    void *authorData;
    int32_t motionProperty;
    PackModel **models;
    int32_t modelIndex;
    int32_t *mapIndices;
    int32_t chrtLoaded;
    int32_t afsRead;
    void *file;
};

struct PackTaskData {
    shen_name tag;
    uint32_t chidParseGuard;
    uint32_t usePackCache;
    char rootDirectory[128];
    void *chrtData;
    uint32_t chrtSize;
    PackSlot *readyPack;
    PackSlot *loadingSlot;
    PackSlot *pendingPakf;
    PackSlot *activeReader;
    int32_t callbackBudget;
};

extern Task *g_packTask;
extern PackSlot g_packSlots[kPackSlotCount];
extern PackOwner g_packOwners[kPackOwnerCount];
extern char g_packFilename[16];
extern char g_packChunkName[8];
extern int32_t g_packSearchIndex;
extern shen_name g_packSearchTag;

void PACK_Init(int16_t queue);
void PACK_Callback(TaskData *parameter);
void PACK_ResetSlot(PackSlot *slot);
void PACK_ResetOwner(PackOwner *owner);
int32_t PACK_GetSlotIndex(PackSlot *slot);
const char *PACK_MakeFilename(const char *name, const char *extension);
int32_t PACK_FindDirectoryEntry(PakDirectory *directory, shen_name tag);
void PACK_OpenLooseRead(PackTaskData *pack, PackSlot *slot, const char *directory, const char *filename);
void PACK_OpenAfsRead(PackTaskData *pack, PackSlot *slot, int32_t fileId);
void PACK_CloseRead(PackTaskData *pack, PackSlot *slot, int32_t releaseBuffer);
int32_t PACK_CancelLoadingRead();
int32_t PACK_ReadTextures(PackTaskData *pack, PackSlot *slot);
int32_t PACK_ReadContents(PackTaskData *pack, PackSlot *slot);
PackModel *PACK_ReadCharacterModel(PakChunkHeader *chunk, const char *name);
PackModel *PACK_ReadMapModel(PackSlot *slot, PakChunkHeader *chunk);
void PACK_ParseCharacterCache(void *data, shen_name allocationToken);
PackSlot *PACK_GetActiveReader();
PackSlot *PACK_GetLoadingSlot();
int32_t PACK_IsCharacterParseActive();
int32_t PACK_IsCacheEnabled();
PackSlot *PACK_GetReadyPack();
shen_name PACK_GetAllocationToken(PackSlot *slot);
int32_t PACK_CompareNamePrefix(const char *left, const char *right);
PackSlot *PACK_FindSlotByName(const char *name);
void *PACK_GetScenarioTrackData(PackSlot *slot, int32_t index);
int32_t PACK_FindNamedEntry(PakDirectory *directory, const char *name);
PackModel *PACK_FindModel(PackSlot *slot, const char *name);
int32_t PACK_IsReady(PackSlot *slot);
void *PACK_GetCollisionData(PackSlot *slot);
void *PACK_GetDynamicMapData(PackSlot *slot);
int32_t *PACK_GetMapIndices(PackSlot *slot);
void PACK_SetReadyPack(PackSlot *slot);
void PACK_SetCallbackBudget(int32_t budget);
int32_t PACK_GetCallbackBudget();
void PACK_SetCacheEnabled(int32_t enabled);
void PACK_Drain();
const SHEN_BYTE *PACK_GetCurrentDYNAChunk();
int32_t PACK_HasValidPack();
PackSlot *PACK_AllocateSlot(const char *name, PackOwner *owner, int32_t pkfIndex, int32_t pksIndex);
void PACK_FormatDecimalIndex(uint32_t index, char *output);
void PACK_FormatAfsPairName(const char *filename, uint32_t pkfIndex, uint32_t pksIndex, char *output);
PackOwner *PACK_ReadAFS(const char *directory, const char *filename);
int32_t PACK_FreeOwnerADFSData(void *owner);
PackSlot *PACK_FindAfsEntrySlot(PackOwner *owner, int32_t pkfIndex, int32_t pksIndex);
PackSlot *PACK_LoadHumanByIndex(PackOwner *owner, uint32_t pkfIndex, uint32_t pksIndex);
PackSlot *PACK_QueueFile(const char *directory, const char *name, uint32_t flags);
void *PACK_FindChunk(PackSlot *slot, const char *name, shen_name tag);
void PACK_FreeSlot(PackSlot *slot);
void PACK_ReleaseTextures(PackSlot *slot);
void PACK_ReleaseContents(PackSlot *slot);
void PACK_FreeBuffers(PackSlot *slot);
void PACK_FreeMapModel(PackModel *model);
PackSlot *PACK_FindOwnerForAddress(const void *data);
PackSlot *PACK_FindModelOwner(PackModel *model);
#else
struct PackSlot {
    uint32_t tag;
    PakFileHeader *pakData;
    uint32_t pakSize;
    char name[(SHENMUE_IS_DC && SHENMUE_IS_S1) ? 24 : 28];
    PackOwner *ownerOrHumans;
    int32_t *textureIds;
    PakChunkHeader *textureIterator;
    void *collisionData;
    int32_t *motionHeaders;
    void *dynamicMapData;
    PackModel **pakfResults;
    int32_t *mapIndices;
    void *asyncFile;
    int16_t pkfInnerIndex;
    int16_t pksInnerIndex;
    int16_t chunkIndex;
    int16_t textureIndex;
    int16_t motionIndex;
    int16_t pakfResultIndex;
    uint32_t asyncCachedRead : 1;
    uint32_t hasChrt : 1;
    uint32_t paksPhase : 1;
    uint32_t gzip : 1;
    uint32_t specialAllocation : 1;
    uint32_t : 27;
};
#pragma pack(pop)

extern PackTaskData *g_packTaskData;
extern Task *g_packTask;
extern PackOwner g_packOwners[(SHENMUE_IS_DC && SHENMUE_IS_S1) ? 4 : 8];
extern PackSlot g_packSlots[32];
extern uint32_t g_currentPak[3];
extern char *g_globalEntityName;

extern bool g_packBudgetIgnored;

void PACK_Init(int16_t queue, int32_t transientStorage);
void PACK_Callback(TaskData *taskData);
void PACK_Drain();
void PACK_Shutdown();
int32_t PACK_HasValidPack();
PackSlot *PACK_FindSlotByName(const char *name);
void PACK_SetReadyPack(PackSlot *slot);
int32_t PACK_MarkFree();
bool PACK_IsValidSlot(PackSlot *slot);
void PACK_LoadFile(PackSlot *slot);
PackOwner *PACK_ReadAFS(const char *rootDirectory, const char *filename);
PackSlot *PACK_FindAfsEntrySlot(PackOwner *owner, int32_t pkfEntryIndex, int32_t pksEntryIndex);
PackSlot *PACK_LoadHumanByIndex(PackOwner *owner, uint32_t pkfEntryIndex, uint32_t pksEntryIndex);
int32_t PACK_FreeOwnerADFSData(void *owner);
PackSlot *PACK_GetReadyPack();
PackSlot *PACK_QueueFile(const char *rootDirectory, const char *packageName, uint32_t flags);
void FreePVR(void *modelPointer);
void Shenmue_FileRead_ALL(int32_t model, char *formattedPath, uint32_t readMode, int16_t flags);
PackSlot *PACK_QueueAFSPair(const char *rootDirectory, const char *afsFilename, int32_t pkfEntryIndex, int32_t pksEntryIndex, const char *packageName);
PackModel *PACK_FindCharacterModel(PackSlot *slot, const char *filename);
PackSlot *PACK_FindModelOwner(PackModel *model);
void *PACK_FindFileData(PackSlot *slot, const char *filename, uint32_t tag);
void *LoadFileIntoHeapMem(PackSlot *slot, const char *filename, uint32_t tag);
uint32_t PACK_FindBinFileSize(PackSlot *slot, const char *filename);
SHEN_BYTE *MT5_ModelBase();
SHEN_BYTE *MT5_SetModelBaseOverride(SHEN_BYTE *modelBase);
SHEN_BYTE *MT5_ModelBaseForNode(const void *node);
void *MT5_SceneBindingForNode(const void *node, SHEN_BYTE **modelBase);
void hmdlNormalizeCommandHeader(void *binding, SHEN_BYTE *modelBase);
void hmdlNormalizeNodeCommandHeaders_void(void *model);
void MT5_ResetModelOwnershipRegistry();
bool MT5_IsRegisteredModelNode(const void *node);
void MT5_UnregisterModelAllocation(const void *payload);
bool hmdlNodeOffsetsUseTaskData(const void *node);
void hmdlSetTemporaryTaskRelativeOffsets(const void *node, bool enabled);
void *hmdlCycleDataForNode(const void *node);
bool hmdlSetCycleDataForNode(void *node, void *cycleData);
const Matrix4x4 *hmdlTransformForNode(const void *node, int32_t transformOffset);
int32_t hmdlTransformOffsetForNode(const void *node, const Matrix4x4 *transform);
void hmdlClearPreparationFlagRecursive(void *node);
void *hmdlAssignFor(PackModel *sourceModel, int32_t childIndex SHEN_DEFAULT(0), int32_t nodeKind SHEN_DEFAULT(-1), int32_t occurrence SHEN_DEFAULT(0));
void hmdlFreeAssignedModel(void *model);
void *hmdlCloneNodeTree(const void *sourceNode);
bool MT5_LoadRawModel(const char *rootDirectory, const char *filename, const int32_t *textureIds);
bool MT5_LoadRawModelPlaced(const char *rootDirectory, const char *filename, const int32_t *textureIds, float x, float y, float z, int16_t yaw);
bool MT5_LoadCharacterModel(Character *character, const char *rootDirectory, const char *filename, const int32_t *textureIds);
PackModel *MT5_LoadPackModel(const char *rootDirectory, const char *filename);
PackModel *MT5_InitRawModelAndTextures(void *fileData, const char *entityName, const char *remapContext);
PackModel *ModelLoad_FBX_Replace(const char *rootDirectory, const char *filename);

void MT5_PrepareStaticCharacterModel(void *model);

void LoadMapModels(int32_t totalMapPacks, const char *rootDirectory);
void ReadMAPR(const char *rootDirectory, const char *filename, int32_t mapIndex);
void PACK_EnsureMapPreparationStorage(int32_t mapIndex);
void PACK_EnsureAllMapPreparationStorage();
void *PACK_GetReadyCollisionData();
void FreeClip_PREP(int32_t mapIndex);
const SHEN_BYTE *PACK_GetCurrentDYNAChunk();
#endif

#endif
