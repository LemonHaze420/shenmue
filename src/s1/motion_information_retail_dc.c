#include "shenmue_dc.h"
#include "s1/task/char_retail_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/motion_registry_dc.h"
#include "s1/motion_update_dc.h"
#include "s1/initialization_dc.h"
#include <string.h>

int32_t g_motnNodeBytesInUse = SHEN_ZERO;

void MOTI_InitializeCommon(MotionInformationWork *motion) {
    UNFO_Init(&((*motion)));
    motion->motionFlags |= 0x20000000U;
    motion->previousNodes = nullptr;
    motion->activeNodes = nullptr;
    motion->blendTargetNodes = nullptr;
    motion->transitionNodes = nullptr;
    motion->secondaryNodes = nullptr;
    motion->nodeMatrixPool = nullptr;
    motion->activeNodesCookie = 0;
    motion->blendTargetNodesCookie = 0;
    motion->transitionNodesCookie = 0;
    motion->secondaryNodesCookie = 0;
}

void MOTI_Release(MotionInformationWork *motion) {
    if (motion->nodeConstraints)
        HLib_FreeTaskDataDefault(((TaskData *)(motion->nodeConstraints)));
    if (motion->nodeOffsetPairCursor)
        HLib_FreeTaskDataDefault(((TaskData *)(motion->nodeOffsetPairCursor)));
    MOTI_Cleanup(&((*motion)));
}

void MOTI_Free(MotionInformationWork *motion) {
    if (motion->nodeConstraints)
        HLib_FreeTaskDataDefault(((TaskData *)(motion->nodeConstraints)));
    if (motion->nodeOffsetPairCursor)
        HLib_FreeTaskDataDefault(((TaskData *)(motion->nodeOffsetPairCursor)));
    MOTN_FreeNodesAndMatrixPool(&(motion->activeNodes), &(motion->activeNodesCookie), &motion->nodeMatrixPool);
    MOTN_FreeNodesAndMatrixPool(&(motion->blendTargetNodes), &(motion->blendTargetNodesCookie), nullptr);
    MOTN_FreeNodesAndMatrixPool(&(motion->transitionNodes), &(motion->transitionNodesCookie), nullptr);
    MOTN_FreeNodesAndMatrixPool(&(motion->secondaryNodes), &(motion->secondaryNodesCookie), nullptr);
    MOTI_InitAndAllocPrimaryBuffers(motion);
}

void MOTI_TransferPrimaryNodes(MotionInformationWork *source, MotionInformationWork *destination) {
    if (source) {
        MOTN_ClearSecondaryMotion(source);
        MOTN_FreeNodesAndMatrixPool(&(source->transitionNodes), &(source->transitionNodesCookie), nullptr);
        if (destination) {
            destination->nodeMatrixPool = source->nodeMatrixPool;
            destination->activeNodesCookie = source->activeNodesCookie;
            destination->activeNodes = source->activeNodes;
            ((MotionNodeRuntime *)(destination->activeNodes))->nodeId = -1;
            destination->blendTargetNodesCookie = source->blendTargetNodesCookie;
            destination->blendTargetNodes = source->blendTargetNodes;
            ((MotionNodeRuntime *)(destination->blendTargetNodes))->nodeId = -1;
            destination->motionFlags |= 0x10000000U;
            if (!destination->pendingAnimId) {
                if (destination->currentAnimId)
                    destination->pendingAnimId = destination->currentAnimId;
                else
                    destination->pendingAnimId = 89;
            }
        } else {
            MOTN_FreeNodesAndMatrixPool(&(source->activeNodes), &(source->activeNodesCookie), &source->nodeMatrixPool);
            MOTN_FreeNodesAndMatrixPool(&(source->blendTargetNodes), &(source->blendTargetNodesCookie), nullptr);
        }
        source->activeNodesCookie = 0;
        source->blendTargetNodesCookie = 0;
        source->nodeMatrixPool = nullptr;
        source->activeNodes = nullptr;
        source->blendTargetNodes = nullptr;
        source->previousNodes = nullptr;
    } else {
        AllocateMotionNodes_void_intptr_t_void(&(destination->activeNodes), &(destination->activeNodesCookie), &destination->nodeMatrixPool);
        ((MotionNodeRuntime *)(destination->activeNodes))->nodeId = -1;
        AllocateMotionNodes_void_intptr_t_void(&(destination->blendTargetNodes), &(destination->blendTargetNodesCookie), nullptr);
        ((MotionNodeRuntime *)(destination->blendTargetNodes))->nodeId = -1;
        destination->secondaryNodes = nullptr;
        destination->secondaryNodesCookie = 0;
        destination->transitionNodes = nullptr;
        destination->transitionNodesCookie = 0;
        if (!destination->pendingAnimId) {
            if (destination->currentAnimId)
                destination->pendingAnimId = destination->currentAnimId;
            else
                destination->pendingAnimId = 89;
        }
    }
}

void AllocateMotionNodes_void_intptr_t_void(void **nodes, intptr_t *cookie, void **matrices) {
    g_motnNodeBytesInUse += 0x1630;
    if (matrices) {
        g_motnNodeBytesInUse += 0xb40;
        *matrices = UNFO_AllocateZeroedMemory(0xb40);
    }
    (*nodes) = UNFO_AllocateZeroedMemory(0x1630);
    (*cookie) = ((intptr_t)(((SHEN_BYTE *)((*nodes))) + 0xcac));
}

void MOTN_FreeNodesAndMatrixPool(void **nodes, intptr_t *cookie, void **matrices) {
    if (matrices && *matrices) {
        g_motnNodeBytesInUse -= 0xb40;
        HLib_FreeTaskDataDefault(((TaskData *)(*matrices)));
        *matrices = nullptr;
    }
    if ((*nodes)) {
        g_motnNodeBytesInUse -= 0x1630;
        HLib_FreeTaskDataDefault(((TaskData *)((*nodes))));
    }
    (*nodes) = nullptr;
    (*cookie) = 0;
}

float MOTI_GetTransitionFrame(MotionInformationWork *motion) {
    float ratio;
    if (!motion->lookupAnimId)
        return -1.0f;
    ratio = ((float)(MOTN_GetFrameCountFromAnimId(motion->lookupAnimId) - motnGetRootMotionEndMarker(motion->lookupAnimId)));
    ratio /= ((float)(MOTN_GetFrameCountFromAnimId(motion->currentAnimId) - motnGetRootMotionEndMarker(motion->currentAnimId)));
    return motion->frameTimer * ratio;
}

void MOTI_GetCurrentRootPosition(MotionInformationWork *motion, Vector3 *position) {
    *position = motion->rootWorldPosition;
}

void MOTI_SetRootReferencePosition(MotionInformationWork *motion, const Vector3 *position) {
    motion->rootPreTranslate.x = position->x;
    motion->rootPreTranslate.y = position->y;
    motion->rootPreTranslate.z = position->z;
}

void MOTI_GetRootDisplacement(MotionInformationWork *motion, Vector3 *displacement) {
    displacement->x = motion->rootMotionDelta.x;
    displacement->y = motion->rootMotionDelta.y;
    displacement->z = motion->rootMotionDelta.z;
}

int32_t MOTI_GetExtractedYaw(MotionInformationWork *motion) {
    return motion->extractedYaw;
}

float MOTI_GetCameraPresetMetric(MotionInformationWork *motion) {
    float rate;
    float frame = motion->frameTimer;
    const int32_t presentation = g_framePresentationPermission;
    if (presentation < 0)
        return frame;
    rate = motion->playbackRate;
    if (rate > 0.98999995f && rate < 1.01f) {
        const int32_t remainder = ((int32_t)(frame * 100.0f)) % 100;
        frame = ((float)(((int32_t)(frame + 0.01f))));
        if (remainder && !((remainder / 10) & 1))
            frame += 1.0f;
        return frame;
    }
    if (presentation != 1) {
        int32_t frames = presentation - 1;
        if (frames < 0)
            frames = 5;
        frame -= rate * ((float)(frames)) * 0.1875f;
    }
    return frame;
}

void MOTI_SetRootRotation(MotionInformationWork *motion, const Vector3i *rotation) {
    motion->entityEuler.x = rotation->x;
    motion->entityEuler.y = rotation->y;
    motion->entityEuler.z = rotation->z;
}

#endif
