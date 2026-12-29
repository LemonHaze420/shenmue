#include "shenmue_dc.h"
#include "s1/motion_registry_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/file_loader_dc.h"
#include "s1/motion_keyframes_dc.h"
#include "s1/hlib_dc.h"
#include <stdio.h>
#if SHENMUE_IS_S1
#include "s1/task/motf_dc.h"
#include <string.h>
#endif

#if SHENMUE_IS_S1
float g_maxHandRotationBlend = 0.0f;
#endif

#if SHENMUE_IS_S1
void MOTI_NoOp_0() {
}

BaseMotionFile *MOTN_AllocateFileNode() {
    int32_t index;
    for (index = 1; index < (int32_t)(sizeof(g_baseMotionFiles) / sizeof(g_baseMotionFiles[0])); ++index) {
        if (g_baseMotionFiles[(int16_t)index].handle == 0xffffffffU)
            break;
    }
    if (index == (int32_t)(sizeof(g_baseMotionFiles) / sizeof(g_baseMotionFiles[0])))
        return nullptr;
    return &g_baseMotionFiles[(int16_t)index];
}

void MOTN_FreeFileNode(BaseMotionFile *node) {
    int32_t index;
    for (index = 1; index < (int32_t)(sizeof(g_baseMotionFiles) / sizeof(g_baseMotionFiles[0])); ++index) {
        if (node == &g_baseMotionFiles[(int16_t)index])
            break;
    }
    if (index == (int32_t)(sizeof(g_baseMotionFiles) / sizeof(g_baseMotionFiles[0])))
        return;
    node = &g_baseMotionFiles[(int16_t)index];
    node->handle = 0xffffffffU;
    node->data = nullptr;
    node->firstAnimation = 0;
    node->endAnimation = 0;
    node->previous = nullptr;
    node->next = nullptr;
    node->dataSize = 0;
}
#endif

void MOTN_InitializeMapState() {
#if SHENMUE_IS_S1
    int32_t index;
    for (index = 1; index < ((int32_t)(sizeof(g_baseMotionFiles) / sizeof((g_baseMotionFiles)[0]))); ++index) {
        BaseMotionFile *const node = &g_baseMotionFiles[((int16_t)(index))];
        node->handle = 0xffffffffU;
        node->data = nullptr;
        node->firstAnimation = 0;
        node->endAnimation = 0;
        node->previous = nullptr;
        node->next = nullptr;
        node->dataSize = 0;
    }
#endif
    g_maxHandRotationBlend = 0.5f;
    g_baseMotionFile->next = nullptr;
#if SHENMUE_IS_S1
    g_invalidatedMotionRange = nullptr;
    g_basePoseMotionFrames = 20;
    g_basePoseRootEndMarker = 0;
    g_motionSoundCommandsEnabled = 1;
#endif
}

#if !defined(SHENMUE_S1_SHC) || SHENMUE_IS_DEMO
#include "s1/motion_animation_available_dc.inc"
#endif

int32_t MOTN_FindFileHandleForAnimId(uint16_t animationId) {
    MotnFileNode *node = g_baseMotionFile;
    do {
        const uint16_t first = node->firstAnimation;
        const uint16_t end = node->endAnimation;
        if (animationId > first && animationId < end)
            return ((int32_t)(node->handle));
        node = node->next;
    } while (node);
    return -1;
}

int32_t MOTN_ReadMOTNHeader(void *motionData) {
    MotnFileNode *tail = g_baseMotionFile;
    MotnFileNode *node;
    while (tail->next)
        tail = tail->next;
#if SHENMUE_IS_S1
    node = MOTN_AllocateFileNode();
#else
    node = ((MotnFileNode *)(UNFO_AllocateZeroedMemory(sizeof(MotnFileNode))));
#endif
    tail->next = node;
    node->handle = tail->handle + 1U;
    node->previous = tail;
    node->next = nullptr;
    node->data = motionData;
    node->firstAnimation = ((uint16_t)(((const uint32_t *)(motionData))[5]));
    node->endAnimation = ((uint16_t)(((const uint32_t *)(node->data))[6]));
    node->dataSize = ((const uint32_t *)(node->data))[4];
    g_registeredMotionFileBytes += node->dataSize;
    return ((int32_t)(node->handle));
}

int32_t MOTN_AllocateMOTN(int32_t sceneId, uint32_t areaId, const char *filename) {
    char directory[64];
    const signed char *const area = ((const signed char *)(&areaId));
    sprintf(directory, "scene/%02d/%c%c%c%c", sceneId, area[0], area[1], area[2], area[3]);
    return MOTN_ReadMOTNHeader(ReadFile(directory, filename, SHEN_NAME4('M', 'O', 'T', 'I')));
}

#if SHENMUE_IS_S1

int32_t MOTN_LoadFromDirectory(const char *directory, const char *filename) {
    void *file = ReadFile(directory, filename, SHEN_NAME_VALUE(MOTION_FILE_STORAGE));
    return MOTN_ReadMOTNHeader(file);
}
#endif

int32_t ReallocateUNFO(int32_t handle) {
    MotnFileNode *node;
    MotnFileNode *link;
    if (!handle)
        return 0;
    node = g_baseMotionFile;
    while (node->handle != ((uint32_t)(handle))) {
        if (!node->next)
            return 0;
        node = node->next;
    }
#if SHENMUE_IS_S1
    memset(node->data, 0, node->dataSize);
#endif
    UNFO_FreeMemory(node->data);
    link = node->next;
    if (link)
        link->previous = node->previous;
    link = node->previous;
    if (link)
        link->next = node->next;
    g_registeredMotionFileBytes -= node->dataSize;
#if SHENMUE_IS_S1
    while (g_invalidatedMotionRange)
        g_invalidatedMotionRange = g_invalidatedMotionRange->next;
    g_invalidatedMotionRange = (InvalidatedMotionRange *)UNFO_AllocateZeroedMemory(sizeof(InvalidatedMotionRange));
    g_invalidatedMotionRange->endAnimId = node->endAnimation;
    g_invalidatedMotionRange->firstAnimId = node->firstAnimation;
    g_invalidatedMotionRange->next = nullptr;
    MOTN_FreeFileNode(node);
#else
    UNFO_FreeMemory(node);
#endif
    return 1;
}

int32_t AllocateUNFO_2(int32_t handle) {
    MotnFileNode *node;
    MotnFileNode *link;
    if (!handle)
        return 0;
    node = g_baseMotionFile;
    while (node->handle != ((uint32_t)(handle))) {
        if (!node->next)
            return 0;
        node = node->next;
    }
#if SHENMUE_IS_S1
    memset(node->data, 0, node->dataSize);
#endif
    link = node->next;
    if (link)
        link->previous = node->previous;
    link = node->previous;
    if (link)
        link->next = node->next;
    g_registeredMotionFileBytes -= node->dataSize;
#if SHENMUE_IS_S1
    while (g_invalidatedMotionRange)
        g_invalidatedMotionRange = g_invalidatedMotionRange->next;
    g_invalidatedMotionRange = (InvalidatedMotionRange *)UNFO_AllocateZeroedMemory(sizeof(InvalidatedMotionRange));
    g_invalidatedMotionRange->endAnimId = node->endAnimation;
    g_invalidatedMotionRange->firstAnimId = node->firstAnimation;
    g_invalidatedMotionRange->next = nullptr;
    MOTN_FreeFileNode(node);
#else
    UNFO_FreeMemory(node);
#endif
    return 1;
}

#endif
