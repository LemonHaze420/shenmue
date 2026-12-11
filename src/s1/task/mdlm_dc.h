#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_MDLM_DC_HPP)
#define SHENMUE_S1_TASK_MDLM_DC_HPP

#include "shenmue_dc.h"

#include "s1/hlib_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/chrd_dc.h"
#include "s1/task/pack_base_dc.h"

#define TASK_MMTW ((shen_name)(SHEN_NAME4('M', 'M', 'T', 'W')))
#define MODEL_NAME_RECORD ((shen_name)(SHEN_NAME4('M', 'A', 'I', 'X')))
#define MODEL_IMAGE_RECORDS ((shen_name)(SHEN_NAME4('M', 'A', 'I', 'L')))
SHEN_INLINE SHEN_CONSTEXPR const char *kImageDefinitionTokens[] = {"Image", "Avail", "NotAvail", "Dynamic", "Avail_Ext", nullptr};
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/pack_retail_dc.h"
#include "s1/chrd_base_dc.h"

void MDLM_RequestCommandNullsub(Task *task, uint32_t command);

#define TASK_MMTW ((shen_name)(SHEN_NAME4('M', 'M', 'T', 'W')))
#define MODEL_NAME_RECORD ((shen_name)(SHEN_NAME4('M', 'A', 'I', 'X')))
#define MODEL_IMAGE_RECORDS ((shen_name)(SHEN_NAME4('M', 'A', 'I', 'L')))
#endif

struct MdlmImageEntry {
    PackModel *model;
    char *imageName;
    int32_t selector;
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
    PackSlot *pack;
#endif
};

struct MdlmRecord {
    MdlmRecord *next;
    char *name;
    int32_t imageCount;
    MdlmImageEntry *images;
    int32_t references;
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    PackSlot *pack;
#endif
};

struct MdlmImageSlot {
    uint32_t flags;
    int32_t selectionMetric;
    MdlmRecord *record;
    void *activeModel;
    PackModel *selectedModel;
    int32_t childIndex;
    int32_t nodeKind;
    int32_t occurrence;
};

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
struct MdlmTaskData {
    shen_name tag;
    uint32_t flags;
    char strings[4096];
    uint32_t stringBytes;
    MdlmRecord *buckets[19];
    MdlmImageSlot slots[512];
};

Task *MDLM_Init(int16_t queue);
void MDLM_Callback(TaskData *data);
void MDLM_RequestCommandNullsub(Task *task, uint32_t command);
uint32_t MDLM_HashName(const char *name);
char *MDLM_StoreName(MdlmTaskData *work, const char *name);
MdlmRecord *MDLM_GetRecord(Task *task, const char *name);
void MDLM_QualifyPackName(char *output, const char *name, PackSlot *pack);
void MDLM_ParseDefinition(Task *task, SceneTokenArgument *arguments, int32_t count, uint32_t entry);
MdlmRecord *MDLM_FindRecord(Task *task, const char *name);
MdlmImageSlot *MDLM_AcquireImageSlot(Task *task, const char *name);
int32_t MDLM_IsPackImage(const MdlmImageEntry *image);
void MDLM_RemoveRecord(Task *task, const char *name);
void MDLM_ReleaseImageSlot(Task *task, MdlmImageSlot *slot);
void MDLM_UpdateSelectionMetric(Task *task, MdlmImageSlot *slot, const Vector3 *position);
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
struct MdlmTaskData {
    shen_name tag;
    uint32_t flags;
#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
    char strings[4096];
#else
    char strings[0xc78];
#endif
    uint32_t stringBytes;
    MdlmRecord *buckets[19];
#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
    MdlmImageSlot slots[512];
#else
    MdlmImageSlot slots[256];
#endif
};
#define MODEL_READ_DATA ((shen_name)(SHEN_NAME4('M', 'D', 'L', ' ')))
struct MdlmModelRead {
    PackModel **destination;
    char directory[64];
    char filename[16];
};

SHEN_INLINE SHEN_CONSTEXPR const char *kImageDefinitionTokens[] = {"Image", "Avail", "NotAvail", "Dynamic", "Avail_Ext", nullptr};
void MDLM_BeginModelPreload();
void MDLM_QueueModelPreload(PackModel **destination, const char *directory, const char *filename);
void MDLM_FinishModelPreload();
void MDLM_ParseDefinition(Task *task, SceneTokenArgument *arguments, uint32_t entry);

Task *MDLM_Init(int16_t queue);
void MDLM_Callback(TaskData *data);
uint32_t MDLM_HashName(const char *name);
char *MDLM_StoreName(MdlmTaskData *work, const char *name);
MdlmRecord *MDLM_GetRecord(Task *task, const char *name);
int32_t MDLM_RegisterStandaloneModel(Task *task, const char *name, const char *directory, const char *filename);
void MDLM_UnloadPackImages(Task *task, PackSlot *pack);
MdlmRecord *MDLM_FindRecord(Task *task, const char *name);
void MDLM_RemoveRecord(Task *task, const char *name);
MdlmImageSlot *MDLM_AcquireImageSlot(Task *task, const char *name);
void MDLM_ReleaseImageSlot(Task *task, MdlmImageSlot *slot);
void MDLM_UpdateSelectionMetric(Task *task, MdlmImageSlot *slot, Vector3 *position);
#endif

PackModel *MDLM_SelectImage(Task *task, const MdlmImageSlot *slot);
void *MDLM_CreateAssignedImage(Task *task, MdlmImageSlot *slot);
void MDLM_SetImagePart(MdlmImageSlot *slot, int32_t childIndex, int32_t kind, int32_t occurrence);

#endif
