#include "shenmue_dc.h"
#include "s1/task/mdlm_dc.h"
#include "s1/task/char_image_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/model_loader_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/came_dc.h"

#include <mathf.h>
#include <stdio.h>
#include <strings.h>
#include <string.h>

SHEN_INLINE SHEN_CONSTEXPR const char *kImageAnimationTokens[] = {"Num", "Loop", "Wait", "Kind", nullptr};
SHEN_INLINE SHEN_CONSTEXPR const char *kCharacterBoneTypes[] = {
    "AKI", "BIG", "CHA", "DEB", "KKO", "GEN", "IWA", "JIJ", "KOD", "KOK", "OHS", "REN", "SYP", "YKI", "YUA", "SIN", "CAT", "YAG", "DOG", "PNW",
#if SHENMUE_IS_S1
    "KCT"
#endif
};

Task *MDLM_Init(int16_t queue) {
    volatile int16_t queued = queue;
    Task *const task = HLib_EnqueueTaskWithParameter(MDLM_Callback, queued, 2, sizeof(MdlmTaskData));
    MdlmTaskData *work;
    int32_t rangeIndex;
    work = ((MdlmTaskData *)(HLib_GetTaskDataForTask(task)));
    work->tag = TASK_MMTW;
    work->stringBytes = 0;
    for (rangeIndex = 0; rangeIndex < ((int32_t)(sizeof(work->buckets) / sizeof((work->buckets)[0]))); ++rangeIndex) {
        (work->buckets)[rangeIndex] = nullptr;
    }
    for (rangeIndex = 0; rangeIndex < ((int32_t)(sizeof(work->slots) / sizeof((work->slots)[0]))); ++rangeIndex) {
        (work->slots)[rangeIndex].flags = 0;
    }
    work->flags = 0;
    HLib_DelayTask(task, 0);
    return task;
}

void MDLM_Callback(TaskData *unused0) {
    HLib_DelayCurrentTask(0);
}

uint32_t MDLM_HashName(const char *name) {
    uint32_t sum = 0;
    for (; *name; ++name)
        sum += *((const uint8_t *)(name));
    return sum % 19U;
}

char *MDLM_StoreName(MdlmTaskData *work, const char *name) {
    const size_t length = strlen(name) + 1;
    char *const output = work->strings + work->stringBytes;
    memcpy(output, name, length);
    work->stringBytes += length;
    return output;
}

#if SHENMUE_IS_S1

MdlmRecord *MDLM_FindRecord(Task *task, const char *name) {
    MdlmRecord *record;
    uint32_t bucket;
    PackSlot *pack;
    const MdlmTaskData *work;
    if (PACK_IsCharacterParseActive())
        pack = PACK_GetActiveReader();
    else
        pack = nullptr;
    work = ((const MdlmTaskData *)(HLib_GetTaskDataForTask(task)));
    bucket = MDLM_HashName(name);
    for (record = work->buckets[bucket]; record; record = record->next) {
        if (!strcmp(record->name, name) && (!pack || record->pack == pack))
            return record;
    }
    return nullptr;
}

#else

MdlmRecord *MDLM_FindRecord(Task *task, const char *name) {
    MdlmRecord *record;
    uint32_t bucket;
    const MdlmTaskData *const work = ((const MdlmTaskData *)(HLib_GetTaskDataForTask(task)));
    bucket = MDLM_HashName(name);
    for (record = work->buckets[bucket]; record; record = record->next) {
        if (!strcmp(record->name, name))
            return record;
    }
    return nullptr;
}

#endif

#if SHENMUE_IS_S1

MdlmRecord *MDLM_GetRecord(Task *task, const char *name) {
    uint32_t bucket;
    MdlmRecord *record;
    PackSlot *pack;
    MdlmTaskData *work;
    if (PACK_IsCharacterParseActive())
        pack = PACK_GetActiveReader();
    else
        pack = nullptr;
    work = ((MdlmTaskData *)(HLib_GetTaskDataForTask(task)));
    bucket = MDLM_HashName(name);
    for (record = work->buckets[bucket]; record; record = record->next) {
        if (!strcmp(record->name, name) && (!pack || pack == record->pack))
            return record;
    }
    record = ((MdlmRecord *)(HLib_AllocHeapMemBlock(sizeof(MdlmRecord), SHEN_NAME_VALUE(MODEL_NAME_RECORD))));
    record->name = MDLM_StoreName(work, name);
    record->images = nullptr;
    record->imageCount = 0;
    record->references = 0;
    record->next = work->buckets[bucket];
    work->buckets[bucket] = record;
    return record;
}

void MDLM_UnloadPackImages(Task *task, PackSlot *pack) {
    MdlmTaskData *work;
    int32_t index;
    if (!pack)
        return;
    work = ((MdlmTaskData *)(HLib_GetTaskDataForTask(task)));
    for (index = 0; index < 19; ++index) {
        MdlmRecord *record;
        for (record = work->buckets[index]; record; record = record->next) {
            if (record->pack == pack)
                MDLM_RemoveRecord(task, record->name);
        }
    }
}

#if SHENMUE_IS_S1
void MDLM_NoOp_0(void) {
}
#endif

#else

MdlmRecord *MDLM_GetRecord(Task *task, const char *name) {
    uint32_t bucket;
    MdlmRecord *record;
    MdlmTaskData *const work = ((MdlmTaskData *)(HLib_GetTaskDataForTask(task)));
    bucket = MDLM_HashName(name);
    for (record = work->buckets[bucket]; record; record = record->next) {
        if (!strcmp(record->name, name))
            return record;
    }
    {
MdlmRecord *const record = ((MdlmRecord *)(HLib_AllocHeapMemBlock(sizeof(MdlmRecord), MODEL_NAME_RECORD)));
    record->name = MDLM_StoreName(work, name);
    record->images = nullptr;
    record->imageCount = 0;
    record->references = 0;
    record->next = work->buckets[bucket];
    work->buckets[bucket] = record;
    return record;

}
}

int32_t MDLM_IsPackImage(const MdlmImageEntry *image) {
    if (image->pack && PACK_FindModel(image->pack, image->imageName))
        return 1;
    return 0;
}

void MDLM_QualifyPackName(char *output, const char *name, PackSlot *pack) {
    strcpy(output, name);
    if (pack) {
        const shen_name token = PACK_GetAllocationToken(pack);
        strncat(output, (const char *)&token, 4);
    }
}

#endif

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
#include <ctype.h>
#include "s1/scene_memory_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/character_models_retail_dc.h"
#include "s1/task/mdlm_load_dc.inc"
#endif

#if SHENMUE_IS_S1
#pragma inline(RemoveStoredName)
#endif
static void RemoveStoredName(MdlmTaskData *work, char *name) {
    const uint32_t length = strlen(name) + 1;
    const int32_t remaining = work->stringBytes - ((uint32_t)(name - work->strings)) - length;
    MdlmRecord **bucket;
    int32_t rangeIndex;
    memmove(name, name + length, remaining);
    name += length;
    bucket = work->buckets;
    for (rangeIndex = 0; rangeIndex < 19; ++rangeIndex) {
        MdlmRecord *record;
        for (record = *bucket++; record; record = record->next) {
            int32_t index;
            if (record->name >= name)
                record->name -= length;
            for (index = 0; index < record->imageCount; ++index) {
                if (record->images[index].imageName >= name)
                    record->images[index].imageName -= length;
            }
        }
    }
    work->stringBytes -= length;
}

void MDLM_RemoveRecord(Task *task, const char *name) {
    int32_t index;
    MdlmRecord *const record = MDLM_FindRecord(task, name);
    MdlmTaskData *work;
    int32_t rangeIndex;
    if (!record)
        return;
    for (index = 0; index < record->imageCount; ++index) {
        MdlmImageEntry *image = &(record->images[index]);
        if (image->model) {
#if SHENMUE_IS_S1
            if (!PACK_FindModelOwner(image->model))
#else
            if (!MDLM_IsPackImage(&(*image)))
#endif
                PAKF_ReleaseCharacterModel(image->model);
            image->model = nullptr;
        }
    }
    work = ((MdlmTaskData *)(HLib_GetTaskDataForTask(task)));
    RemoveStoredName(work, record->name);
    for (index = 0; index < record->imageCount; ++index)
        RemoveStoredName(work, record->images[index].imageName);
    for (rangeIndex = 0; rangeIndex < 19; ++rangeIndex) {
        MdlmRecord **link = &(work->buckets)[rangeIndex];
        while (*link) {
            if (*link == record) {
                *link = record->next;
                goto unlinked;
            }
            link = &(*link)->next;
        }
    }
unlinked:
    if (record->images)
        HLib_FreeTaskDataDefault(((TaskData *)(record->images)));
    HLib_FreeTaskDataDefault(((TaskData *)(record)));
}

void MDLM_RequestCommandNullsub(Task *unused0, uint32_t unused1) {
}

#if SHENMUE_IS_S1

static void MDLM_SetSelectionMetric(MdlmImageSlot *slot, int32_t metric) {
    slot->selectionMetric = metric;
}

void MDLM_UpdateSelectionMetric(Task *task, MdlmImageSlot *slot, Vector3 *position) {
    (void)task;
    if (position) {
        int32_t metric;
        float squaredDistance;
        Vector3 cameraPosition;
        Vector3 *const camera = &cameraPosition;
        CAME_GetEyePosition(camera);
        position->x -= camera->x;
        position->y -= camera->y;
        position->z -= camera->z;
        position->x *= position->x;
        position->y *= position->y;
        position->z *= position->z;
        squaredDistance = (position->x + position->y) + position->z;
        if (SHEN_FABS(squaredDistance) < 1.1920929e-07f) {
            metric = 0;
        } else {
            const float scaledDistance = 1000000.0f / SHEN_SQRT(squaredDistance);
            metric = scaledDistance > 2147483520.0f ? 0x7fffffff : ((int32_t)(scaledDistance));
        }
        MDLM_SetSelectionMetric(slot, metric);
    } else {
        MDLM_SetSelectionMetric(slot, 0);
    }
}

MdlmImageSlot *MDLM_AcquireImageSlot(Task *task, const char *name) {
    MdlmImageSlot *slot;
    int32_t index;
    MdlmRecord *record;
    MdlmTaskData *const work = ((MdlmTaskData *)(HLib_GetTaskDataForTask(task)));
    slot = work->slots;
#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
    for (index = 0; index < 512; ++index, ++slot) {
#else
    for (index = 0; index < 256; ++index, ++slot) {
#endif
        if (!(slot->flags & 1U))
            break;
    }
    record = MDLM_FindRecord(task, name);
    if (!record)
        record = MDLM_GetRecord(task, name);
    slot->flags = 1;
    slot->selectionMetric = 0;
    slot->record = record;
    ++record->references;
    slot->activeModel = nullptr;
    slot->selectedModel = nullptr;
    slot->childIndex = 0;
    slot->nodeKind = -1;
    slot->occurrence = 0;
    return slot;
}

void MDLM_ReleaseImageSlot(Task *task, MdlmImageSlot *slot) {
    HLib_GetTaskDataForTask(task);
    if (slot->record) {
        --slot->record->references;
        if (PACK_IsCharacterParseActive()) {
            const MdlmRecord *const record = slot->record;
            if (record->pack && !record->references)
                MDLM_RemoveRecord(task, slot->record->name);
        }
    }
    if (slot->activeModel) {
        PAKF_ReleaseModelInstance(slot->activeModel);
        slot->activeModel = nullptr;
    }
    slot->flags = 0;
}

#else

void MDLM_UpdateSelectionMetric(Task *unused0, MdlmImageSlot *slot, const Vector3 *position) {
    int32_t metric = 0;
    if (position) {
        float x;
        float z;
        float scaledDistance;
        Vector3 camera;
        CAME_GetEyePosition(&camera);
        x = position->x - camera.x;
        z = position->z - camera.z;
        scaledDistance = 1000000.0f / (x * x + z * z);
        metric = scaledDistance > 2.1474835e+09f ? 0x7fffffff : ((int32_t)(scaledDistance));
    }
    slot->selectionMetric = metric;
}

MdlmImageSlot *MDLM_AcquireImageSlot(Task *task, const char *name) {
    MdlmImageSlot *slot;
    int32_t index;
    MdlmRecord *record;
    char qualifiedName[256];
    MdlmTaskData *work;
    if (PACK_IsCharacterParseActive()) {
        PackSlot *const pack = PACK_GetActiveReader();
        if (pack) {
            MDLM_QualifyPackName(qualifiedName, name, pack);
            name = qualifiedName;
        }
    }
    work = ((MdlmTaskData *)(HLib_GetTaskDataForTask(task)));
    slot = work->slots;
    for (index = 0; index < 512; ++index, ++slot) {
        if (!(slot->flags & 1U))
            break;
    }
    record = MDLM_FindRecord(task, name);
    if (!record)
        record = MDLM_GetRecord(task, name);
    slot->flags = 1;
    slot->selectionMetric = 0;
    slot->record = record;
    ++record->references;
    slot->activeModel = nullptr;
    slot->selectedModel = nullptr;
    slot->childIndex = 0;
    slot->nodeKind = -1;
    slot->occurrence = 0;
    return slot;
}

void MDLM_ReleaseImageSlot(Task *task, MdlmImageSlot *slot) {
    HLib_GetTaskDataForTask(task);
    if (slot->record) {
        int32_t index;
        int32_t hasPackImage;
        hasPackImage = 0;
        --slot->record->references;
        for (index = 0; index < slot->record->imageCount; ++index) {
            if (slot->record->images[index].model) {
                if (MDLM_IsPackImage(&slot->record->images[index])) {
                    hasPackImage = 1;
                    break;
                }
            }
        }
        if (hasPackImage && !slot->record->references)
            MDLM_RemoveRecord(task, slot->record->name);
    }
    if (slot->activeModel) {
        PAKF_ReleaseModelInstance(slot->activeModel);
        slot->activeModel = nullptr;
    }
    slot->flags = 0;
}

#endif

PackModel *MDLM_SelectImage(Task *unused0, const MdlmImageSlot *slot) {
    const MdlmImageEntry *selected;
    const MdlmImageEntry *image;
    int32_t index;
    const MdlmRecord *const record = slot->record;
    if (!record)
        return nullptr;
    image = record->images;
    if (!image)
        return nullptr;
    selected = image;
    for (index = 0; index < record->imageCount; ++index, ++image) {
        if (!image->model || slot->selectionMetric < image->selector)
            break;
        selected = image;
    }
    return selected->model;
}

void *MDLM_CreateAssignedImage(Task *task, MdlmImageSlot *slot) {
    PackModel *const model = MDLM_SelectImage(task, slot);
    if ((slot->flags & 2U) || model != slot->selectedModel) {
        if (slot->activeModel) {
            PAKF_ReleaseModelInstance(slot->activeModel);
            slot->activeModel = nullptr;
        }
        if (model)
            slot->activeModel = PAKF_CreateModelInstance(model, slot->childIndex, slot->nodeKind, slot->occurrence);
        slot->selectedModel = model;
        slot->flags &= ~2U;
    }
    return slot->activeModel;
}

void MDLM_SetImagePart(MdlmImageSlot *slot, int32_t childIndex, int32_t kind, int32_t occurrence) {
    if (slot->childIndex != childIndex || slot->nodeKind != kind || slot->occurrence != occurrence) {
        slot->childIndex = childIndex;
        slot->nodeKind = kind;
        slot->occurrence = occurrence;
        slot->flags |= 2U;
    }
}

#if SHENMUE_IS_S1

int32_t MDLM_RegisterStandaloneModel(Task *task, const char *name, const char *directory, const char *filename) {
    MdlmTaskData *const work = ((MdlmTaskData *)(HLib_GetTaskDataForTask(task)));
    MdlmRecord *const record = MDLM_GetRecord(task, name);
    if (!record->imageCount) {
        record->imageCount = 1;
        record->images = ((MdlmImageEntry *)(HLib_AllocHeapMemBlock(sizeof(MdlmImageEntry), SHEN_NAME_VALUE(MODEL_IMAGE_RECORDS))));
        record->images[0].imageName = MDLM_StoreName(work, filename);
    }
    record->images[0].selector = 1;
    record->images[0].model = PAKF_LoadCharacterModel(directory, record->images[0].imageName);
    return 1;
}

#endif

void IMGM_InitializeWork(ImageModuleWork *work) {
    work->modelLoaderTask = nullptr;
    work->images = nullptr;
    work->imageCount = 0;
    work->requestedImage = 0;
#if SHENMUE_IS_S1
    work->previousImage = 0;
#endif
    work->cycleMode = ICM_Stopped;
    work->cycleFlags = 0;
    work->repeatCount = 0;
    work->frameDelay = 0;
    work->frameCounter = 0;
}

#if SHENMUE_IS_S1
void *IMGM_UpdateInstances(ImageModuleWork *work, Vector3 *position) {
#else
void *IMGM_UpdateInstances(ImageModuleWork *work, const Vector3 *position) {
#endif
    int32_t index;
    void *result;
    if (!work->images)
        return nullptr;
    if (!(work->cycleFlags & ICF_Finished) && work->imageCount > 1 && ++work->frameCounter >= work->frameDelay) {
        work->frameCounter = 0;
        switch (work->cycleMode) {
        case 0:
            break;
        case ICM_Forward:
            if (++work->requestedImage >= work->imageCount) {
                if (!--work->repeatCount) {
                    --work->requestedImage;
                    work->cycleFlags |= ICF_Finished;
                } else {
                    work->requestedImage = 0;
                }
            }
            break;
        case ICM_PingPong:
            if (!(work->cycleFlags & ICF_Reverse)) {
                if (++work->requestedImage >= work->imageCount) {
                    work->cycleFlags |= ICF_Reverse;
                    work->requestedImage -= 2;
                }
            } else if (!work->requestedImage--) {
                work->cycleFlags &= ~ICF_Reverse;
                work->requestedImage = 1;
                if (!--work->repeatCount) {
                    work->requestedImage = 0;
                    work->cycleFlags |= ICF_Finished;
                }
            }
            break;
        }
    }
    for (index = 0; index < work->imageCount; ++index)
        MDLM_UpdateSelectionMetric(work->modelLoaderTask, work->images[index], position);
    result = MDLM_CreateAssignedImage(work->modelLoaderTask, work->images[work->requestedImage]);
    if (!work->images[work->requestedImage]->selectedModel)
        work->basePoseId = 0;
    else
        work->basePoseId = work->images[work->requestedImage]->selectedModel->characterType;
    return result;
}

void IMGM_ReleaseImages(ImageModuleWork *work) {
    if (work->images) {
        int32_t index;
        for (index = 0; index < work->imageCount; ++index)
            MDLM_ReleaseImageSlot(work->modelLoaderTask, work->images[index]);
        HLib_FreeTaskDataDefault(((TaskData *)(work->images)));
        work->images = nullptr;
        work->imageCount = 0;
        work->requestedImage = 0;
#if SHENMUE_IS_S1
        work->previousImage = 0;
#endif
        work->cycleMode = ICM_Stopped;
        work->cycleFlags = 0;
        work->repeatCount = 0;
        work->frameDelay = 0;
        work->frameCounter = 0;
    }
}

void IMGM_CreateImages(ImageModuleWork *work, Task *loader, const char *name, int32_t count) {
    IMGM_ReleaseImages(work);
    work->modelLoaderTask = loader;
    if (!count) {
        work->imageCount = 1;
        work->images = ((MdlmImageSlot **)(HLib_AllocHeapMemBlock(sizeof(MdlmImageSlot *), SHEN_NAME_VALUE(IMAGE_SLOT_TABLE))));
        work->images[0] = MDLM_AcquireImageSlot(loader, name);
        MDLM_SetImagePart(work->images[0], 0, 63, 0);
        work->images[0]->selectionMetric = 1;
    } else {
        int32_t index;
        work->imageCount = ((uint8_t)(count));
        work->images = ((MdlmImageSlot **)(HLib_AllocHeapMemBlock(((uint32_t)(count)) * sizeof(MdlmImageSlot *), SHEN_NAME_VALUE(IMAGE_SLOT_TABLE))));
        for (index = 0; index < count; ++index) {
            work->images[index] = MDLM_AcquireImageSlot(loader, name);
            MDLM_SetImagePart(work->images[index], index + 1, 63, 0);
            work->images[index]->selectionMetric = 1;
        }
    }
    work->requestedImage = 0;
}

void IMGM_SetAnimation(ImageModuleWork *work, int32_t mode, int32_t repeats, int32_t delay) {
    work->cycleMode = mode;
    work->cycleFlags = 0;
    work->repeatCount = repeats;
    work->frameDelay = delay;
    work->frameCounter = 0;
}

void IMGM_Allocate(Character *character) {
    ImageModuleWork *const work =
        ((ImageModuleWork *)(AllocateHeapMemoryMODL(character, SHEN_NAME_VALUE(COMPONENT_IMGM), sizeof(ImageModuleWork), IMGM_Callback)));
    IMGM_InitializeWork(work);
    SetHeapMemoryFreeCallback(character, SHEN_NAME_VALUE(COMPONENT_IMGM), IMGM_Cleanup);
}

#if SHENMUE_IS_S1

void IMGM_UpdateCharacterModel(Character *character, ImageModuleWork *work) {
    Vector3 position;
    Vector3 *source;
    if (CHAR_HasMotionFlags(character, 0)) {
        CHAR_GetPosition(character, &position);
        source = &position;
    } else {
        source = nullptr;
    }
    character->model = IMGM_UpdateInstances(work, source);
}

void IMGM_Callback(Character *character, void *data) {
    Vector3 position;
    Vector3 *source;
    void *model;
    ImageModuleWork *const work = ((ImageModuleWork *)(data));

    if (CHAR_HasMotionFlags(character, 0)) {
        CHAR_GetPosition(character, &position);
        source = &position;
    } else {
        source = nullptr;
    }
    model = IMGM_UpdateInstances(work, source);
    if (work->previousImage != work->requestedImage)
        character->model = model;
    work->previousImage = work->requestedImage;
}

#else

void IMGM_Callback(Character *character, void *data) {
    Vector3 position;
    const Vector3 *source;
    if (CHAR_HasMotionFlags(character, 0)) {
        CHAR_GetPosition(character, &position);
        source = &position;
    } else {
        source = nullptr;
    }
    character->attachmentControl = ((CharacterAttachmentControl *)(IMGM_UpdateInstances(((ImageModuleWork *)(data)), source)));
}

void IMGM_Cleanup(Character *character, void *data) {
    IMGM_ReleaseImages(((ImageModuleWork *)(data)));
    *((uint32_t *)(((uintptr_t)(character)) + offsetof(Character, attachmentControl))) = 0;
}

#endif

void IMGM_ApplyDefinition(Character *character, Task *loader, SHEN_CONST SceneTokenArgument *arguments, int32_t count) {
    int32_t repeats = 0;
    int32_t delay = 0;
    int32_t images = 0;
    int32_t mode = ICM_Stopped;
    if (count == 2) {
        const uint32_t *cursor = arguments[1].source + 1;
        const uint32_t *const end = cursor + arguments[1].value.integer;
        while (cursor < end) {
            SceneToken token;
            cursor = CHRD_DecodeToken(&token, kImageAnimationTokens, cursor);
            switch (token.index) {
            case 0:
                images = ((int32_t)(token.arguments[0].value.number));
                break;
            case 1:
                repeats = ((int32_t)(token.arguments[0].value.number));
                break;
            case 2:
                delay = ((int32_t)(token.arguments[0].value.number));
                break;
            case 3:
                if (!strcasecmp(token.arguments[0].value.string, "NONE"))
                    mode = ICM_Stopped;
                else if (!strcasecmp(token.arguments[0].value.string, "REPEAT"))
                    mode = ICM_Forward;
                else
                    mode = ICM_PingPong;
                break;
            }
        }
    }
    IMGM_SetCycleParameters(character, mode, repeats, delay);
    IMGM_Create(character, loader, arguments[0].value.string, images);
}

void IMGM_Release(Character *character) {
    ImageModuleWork *const work = ((ImageModuleWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_IMGM))));
    IMGM_Cleanup(character, work);
}

void IMGM_Create(Character *character, Task *loader, const char *name, int32_t count) {
    ImageModuleWork *const work = ((ImageModuleWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_IMGM))));
    IMGM_CreateImages(work, loader, name, count);
#if SHENMUE_IS_DEMO
    IMGM_Callback(character, work);
#else
    IMGM_UpdateCharacterModel(character, work);
#endif
}

void IMGM_CreateSingle(Character *character, Task *loader, const char *name) {
    IMGM_Create(character, loader, name, 0);
}

#if SHENMUE_IS_S1
void IMGM_SetRequestedImage(Character *character, int32_t image) {
    ImageModuleWork *work;
    int32_t requested;
    *(&work) = ((ImageModuleWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_IMGM))));
    requested = image;
    work->requestedImage = ((uint8_t)(requested));
}
#endif

void IMGM_SetCycleParameters(Character *character, int32_t mode, int32_t repeats, int32_t delay) {
    ImageModuleWork *const work = ((ImageModuleWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_IMGM))));
    IMGM_SetAnimation(work, mode, repeats, delay);
}

int32_t IMGM_GetBasePoseId(Character *character) {
    const ImageModuleWork *const work = ((const ImageModuleWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_IMGM))));
#if SHENMUE_IS_S1
    if (work)
        return ((int16_t)(work->basePoseId));
    return 0;
#else
    return ((int16_t)(work->basePoseId));
#endif
}

PackModel *IMGM_GetSelectedModel(Character *character) {
    ImageModuleWork *const work = ((ImageModuleWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_IMGM))));
    if (work) {
        MdlmImageSlot *const slot = work->images[work->requestedImage];
        if (slot)
            return slot->selectedModel;
    }
    return nullptr;
}

uint32_t IMGM_GetSelectedModelName(Character *character) {
    const PackModel *const model = IMGM_GetSelectedModel(character);
    if (model) {
        const Mt5Object *const object = (const Mt5Object *)model->model;
        if (object)
            return (uint32_t)(uintptr_t)object->transform;
    }
    return 0;
}

void BONE_Allocate(Character *character, const char *name) {
    uint32_t index;
    PackModel *const model = IMGM_GetSelectedModel(character);
    for (index = 0; index < sizeof(kCharacterBoneTypes) / sizeof(kCharacterBoneTypes[0]); ++index) {
        if (!strcmp(name, kCharacterBoneTypes[index]))
            break;
    }
    if (index < sizeof(kCharacterBoneTypes) / sizeof(kCharacterBoneTypes[0]))
        model->characterType = index;
}

#if SHENMUE_IS_DEMO
extern int8_t g_inventorySelectedItem;
int8_t BONE_GetInventorySelectedItem(void) {
    return g_inventorySelectedItem;
}
#endif

#if SHENMUE_IS_DEMO
extern uint16_t g_iconCollectionAction;
int16_t BONE_GetIconCollectionAction(void) {
    return (int16_t)g_iconCollectionAction;
}
#endif

void BONE_NoOp_0(void) {
}

extern uint16_t g_iconDeferredAction;
void BONE_SetIconDeferredAction(uint16_t value) {
    g_iconDeferredAction = value;
}

extern uint16_t g_iconDeferredAction;
int16_t BONE_GetIconDeferredAction(void) {
    return (int16_t)g_iconDeferredAction;
}

#if defined(SHENMUE_TARGET_S1_DC_JP)
extern uint8_t g_iconItemMenuPhase;
void BONE_SetIconItemMenuPhase(uint8_t value) {
    g_iconItemMenuPhase = value;
}
#endif

#endif
