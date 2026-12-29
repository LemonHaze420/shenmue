#include "shenmue_dc.h"
#include "s1/name_dc.h"
#include "s1/task/char_hand_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/file_loader_dc.h"
#include "s1/task/cach_dc.h"
#include "s1/task/pack_base_dc.h"
#if SHENMUE_IS_S1
#include "s1/task/pack_retail_dc.h"
#endif
#include <stdio.h>
#include "s1/startup_assets_dc.h"
#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
#include "s1/cold_storage_dc.h"
#endif
#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
#include "s1/hlib_dc.h"
#endif
#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
#include "s1/motion_registry_dc.h"
#endif
#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
#include "s1/motion_dc.h"
#endif
#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
#include "s1/model_loader_dc.h"
#endif

void *g_handNodePoolPrimary = nullptr;
void *g_handCollisionPool = nullptr;
HandMotionAllocation g_handMotionRoot = SHEN_ZERO;


#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
void AllocateHandDatabase() {
    g_hndb = AllocateColdStorageAsset(HandDatabase, 0, ((shen_name)(SHEN_NAME4('H', 'N', 'D', 'B'))));
}
#endif

void AssignHNDP() {
#if SHENMUE_IS_S1
    int16_t index;
#else
    int32_t index;
#endif
    g_handNodeLeft = nullptr;
    g_handNodeRight = nullptr;
#if SHENMUE_IS_S1
    g_handNodePoolPrimary = HLib_AllocMemBlock(0x11c0, SHEN_NAME_VALUE(HAND_MOTION_NODES));
#else
    g_handNodePoolPrimary = HLib_AllocHeapMemBlock(0x11c0, RESOURCE_HAND);
#endif
    g_handMotionRoot.data = nullptr;
    g_handMotionRoot.next = nullptr;
    g_handMotionRoot.previous = nullptr;
#if SHENMUE_IS_S1
    g_handMotionRoot.borrowedPack = nullptr;
#endif
    for (index = 0; g_handMotionTable[index].name[0]; ++index) {
        g_handMotionTable[index].motion = nullptr;
#if SHENMUE_IS_S1
        g_handMotionTable[index].borrowed = 0;
        g_handMotionTable[index].references = 0;
#endif
    }
#if SHENMUE_IS_S1
    g_handCollisionPool = HLib_AllocMemBlock(0x2580, SHEN_NAME_VALUE(HAND_COLLISION_VERTICES));
#else
    g_handCollisionPool = HLib_AllocHeapMemBlock(0x2580, RESOURCE_HAND);
#endif
    CACH_Enqueue();
}

void *HND_RegisterMotion(int32_t scene, shen_name area, const char *filename) {
    HandMotionAllocation *allocation;
    PackSlot *pack;
    uintptr_t *records;
    void *data;
    HandMotionAllocation *previous;
    int32_t range;
#if SHENMUE_IS_S1
    register int32_t count;
    union ShenNameBytes areaName;
#else
    int32_t count;
    char name[4];
#endif
    int32_t index;
    char directory[64];
    if (!g_handNodePoolPrimary || !g_handCollisionPool)
        return nullptr;
#if SHENMUE_IS_S1
    if (PACK_IsCacheEnabled())
        pack = PACK_GetReadyPack();
    else
        pack = nullptr;
    if (pack) {
        data = LoadFileIntoHeapMem(pack, filename, SHEN_NAME_VALUE(PACK_FILE_BIN));
    } else {
        areaName.value = area;
        sprintf(directory, "scene/%02d/%c%c%c%c", scene, areaName.bytes[0], areaName.bytes[1], areaName.bytes[2], areaName.bytes[3]);
        data = ReadFile(directory, filename, SHEN_NAME_VALUE(HAND_MOTION_DATA));
    }
#else
    pack = PACK_IsCacheEnabled() ? PACK_GetReadyPack() : nullptr;
    if (!pack) {
        *((shen_name *)(name)) = area;
        sprintf(directory, "scene/%02d/%c%c%c%c", scene, name[0], name[1], name[2], name[3]);
        data = ReadFile(directory, filename, RESOURCE_HAND);
    } else {
        data = PACK_FindChunk(pack, filename, PACK_BIN);
    }
#endif
    if (!data)
        return nullptr;
    previous = &g_handMotionRoot;
    while (previous->next)
        previous = previous->next;
#if SHENMUE_IS_S1
    allocation = ((HandMotionAllocation *)(HLib_AllocHeapMemBlock(sizeof(HandMotionAllocation), SHEN_NAME_VALUE(HAND_MOTION_DATA))));
#else
    allocation = ((HandMotionAllocation *)(HLib_AllocHeapMemBlock(sizeof(HandMotionAllocation), RESOURCE_HAND)));
#endif
    previous->next = allocation;
    if (!allocation)
        return nullptr;
    allocation->previous = previous;
    allocation->next = nullptr;
    allocation->data = data;
#if SHENMUE_IS_S1
    allocation->borrowedPack = pack;
#endif
    records = ((uintptr_t *)(data));
    range = ((int32_t)(*records++));
    allocation->firstSequence = ((int16_t)(range / 0x10000));
    allocation->lastSequence = ((int16_t)(range % 0x10000));
    count = allocation->lastSequence - allocation->firstSequence + 1;
#if SHENMUE_IS_S1
    if (*records & 0xff000000U)
        return data;
#endif
    for (index = 0; index < count; ++index, ++records) {
        int32_t *curve;
        int32_t *curves;
        int32_t axes;
        int32_t axis;
        *records += ((uintptr_t)(data));
        curve = ((int32_t *)(*records + 36));
        axes = *curve++ * 3;
        curves = curve;
        for (axis = 0; axis < axes; ++axis) {
            if (*curve++ > 0)
                *curve += ((int32_t)(curves));
            ++curve;
        }
    }
    return data;
}

int32_t HND_UnregisterMotion(void *data) {
    if (data) {
        HandMotionAllocation *allocation;
        for (allocation = g_handMotionRoot.next; allocation; allocation = allocation->next)
            if (data == allocation->data)
                break;
        if (!allocation)
            return 0;
#if SHENMUE_IS_S1
        if (!allocation->borrowedPack)
#endif
            HLib_FreeTaskDataDefault(((TaskData *)(allocation->data)));
        {
            HandMotionAllocation *const next = allocation->next;
            if (next)
                next->previous = allocation->previous;
        }
        {
            HandMotionAllocation *const previous = allocation->previous;
            if (previous)
                previous->next = allocation->next;
        }
        HLib_FreeTaskDataDefault(((TaskData *)(allocation)));
    }
    return 1;
}

#if SHENMUE_IS_DEMO

HandMotionAllocation *HND_GetMotionRoot() {
    return &g_handMotionRoot;
}

#endif

#endif
