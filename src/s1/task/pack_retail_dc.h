#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_PACK_RETAIL_DC_HPP)
#define SHENMUE_S1_TASK_PACK_RETAIL_DC_HPP
#include "shenmue_dc.h"
#include "s1/task/pack_base_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1

#define TASK_PACK ((shen_name)(SHEN_NAME4('P', 'A', 'C', 'K')))
#define PACK_FILE_ALL ((shen_name)(SHEN_NAME4('*', '*', '*', '*')))
#define PACK_TEXTURES ((shen_name)(SHEN_NAME4('P', 'A', 'K', 'T')))
#define PACK_MODELS ((shen_name)(SHEN_NAME4('P', 'A', 'K', 'M')))
#define PACK_CHARACTER_CACHE ((shen_name)(SHEN_NAME4('P', 'A', 'K', 'C')))
SHEN_INLINE constexpr shen_name PACK_DYNA = SHEN_NAME4('D', 'Y', 'N', 'A');
SHEN_INLINE constexpr float kPackTimerTicksPerMicrosecond = 12.5f;
enum { kPackFilenameBytes = 28 };

struct PackReadState {
    char name[24];
    int32_t sourceSize;
    uint32_t headerWord;
    PakFileHeader *data;
    uint32_t allocationSize;
    int32_t readBytes;
};


extern PackReadState g_packReadState;

bool PACK_CopyDirectoryName(PackSlot *slot, uint32_t tag, char *output);
PakFileHeader *PACK_GetPakData(PackSlot *slot);
PackSlot *PACK_FindOwnerForAddress(const void *data);
void *PACK_GetScenarioTrackData(PackSlot *slot, int32_t index);
int32_t *PACK_GetTextureIds(PackSlot *slot);
uint32_t PACK_IsCharacterParseActive();
PackSlot *PACK_GetActiveReader();

void *PACK_GetDynamicMapData(PackSlot *slot);
void *PACK_GetCollisionData(PackSlot *slot);
int32_t *PACK_GetMapIndices(PackSlot *slot);
void PACK_SetCallbackBudget(int32_t budget);
int32_t PACK_GetCallbackBudget();
void PACK_SetCacheEnabled(int32_t enabled);
PackSlot *PACK_GetLoadingSlot();
int32_t PACK_CancelLoadingRead();
int32_t PACK_IsCacheEnabled();
void PACK_ResetOwner(PackOwner *owner);
int32_t PACK_GetSlotIndex(PackSlot *slot);
#if defined(SHENMUE_S1_SHC)
PackSlot *PACK_AllocateSlot(const char *name, PackOwner *owner, int32_t pkfIndex, int32_t pksIndex);
#else
PackSlot *PACK_AllocateSlot(const char *name, PackOwner *owner, int16_t pkfIndex, int16_t pksIndex);
#endif
int32_t PACK_CompareNamePrefix(const char *left, const char *right);
int32_t PACK_CompareNameCaseless(const char *left, const char *right, int32_t count);
PackSlot *PACK_QueueLoosePackage(const char *directory, const char *name);
const char *PACK_GetSlotName(PackSlot *slot);
shen_name PACK_GetAllocationToken(PackSlot *slot);
void PACK_Nop();
uint32_t PACK_FindFileSize(PackSlot *slot, const char *filename, uint32_t tag);
void PACK_OpenLooseRead(PackTaskData *pack, PackSlot *slot, const char *directory, const char *filename);
void PACK_OpenAfsRead(PackTaskData *pack, PackSlot *slot, int32_t fileId);
void PACK_CloseRead(PackTaskData *pack, PackSlot *slot, int32_t releaseBuffer);
const char *PACK_MakeFilename(const char *name, const char *extension);
PackSlot *PACK_LoadLoosePackage(const char *directory, const char *name);
int32_t PACK_ReadTextures(PackTaskData *pack, PackSlot *slot);
void PACK_ReleaseTextures(PackSlot *slot);
void PACK_FreeBuffers(PackSlot *slot);
int32_t PACK_FindDirectoryEntry(PakDirectory *directory, uint32_t tag);
int32_t PACK_ReadContents(PackTaskData *pack, PackSlot *slot);
PackModel *PACK_ReadCharacterModel(PakChunkHeader *chunk, const char *name, PackSlot *slot);
PackModel *PACK_ReadMapModel(PackSlot *slot, PakChunkHeader *chunk, int32_t staticScene);
void PACK_FreeMapModel(PackModel *model);
void PACK_ReleaseContents(PackSlot *slot);
void PACK_ReleaseSlotCharacters(PackSlot *slot);
void PACK_ParseCharacterCache(void *data, shen_name token);

#endif

#endif
