#include "s1/motion_information_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/boot_dc.h"
#include "s1/hlib_dc.h"
#include "s1/motion_registry_dc.h"

uint32_t g_motionNodeAllocationBytes = 0;

void MOTI_Initialize(MotionInformationPrefix *motion) {
    MOTI_InitializeBase(motion);
    AllocateMotionNodes(&(motion->cachedNodes), &(motion->activeNodesCookie), &motion->nodeMatrixPool);
    AllocateMotionNodes(&(motion->blendTargetNodes), &(motion->blendTargetNodesCookie), nullptr);
    motion->transitionNodesCookie = nullptr;
    motion->secondaryNodesCookie = nullptr;
    motion->cachedNodes->nodeId = -1;
    motion->blendTargetNodes->nodeId = -1;
    motion->transitionNodes = nullptr;
    motion->secondaryNodes = nullptr;
    motion->previousNodes = nullptr;
    motion->sourceNodes = nullptr;
}

static void ClearRootPosition(Vector3 *position) {
    position->x = position->y = position->z = 0.0f;
}

static void ClearRootRotation(Vector3i *rotation) {
    rotation->x = rotation->y = rotation->z = 0;
}

void MOTI_InitializeBase(MotionInformationPrefix *motion) {
    int32_t index;
    motion->motionFlags = 0;
    motion->motionStateFlags = 0;
    motion->motionFlags |= 1U;
    motion->motionFlags |= 0x100U;
    motion->motionFlags |= 0x40U;
    motion->motionFlags |= 0x4000U;
    motion->motionFlags |= 0x10000000U;
    motion->blendMode = 1;
    motion->requestedInterpolationMode = 1;
    motion->interpolationMode = 0;
    motion->primaryNodeState = 0;
    motion->secondaryNodeState = 0;
    motion->secondaryBlendCountdown = 0;
    motion->secondaryNodeCount = 0;
    motion->poseEvaluationStage = 1;
    motion->secondaryBlendSeed = 0;
    motion->pendingAnimationId = 0;
    motion->currentAnimationId = 0;
    motion->requestedAnimationId = 0;
    motion->previousAnimationId = 0;
    motion->lookupAnimationId = 0;
    motion->queuedBlendAnimationId = 0;
    motion->secondaryAnimationId = 0;
    motion->secondaryNodeId = 0;
    motion->blendFramesRemaining = 0;
    motion->blendFramesTotal = 0;
    motion->blendFrameCount = 5;
    motion->walkBlendAnimationId = 724;
    motion->queuedSecondaryBlendSeed = 0;
    motion->queuedSecondaryBlendCountdown = 0;
    motion->secondaryBlendFrames = 8;
    motion->secondaryBlendFramesPrevious = 8;
    motion->playbackRate = ((float)(((int32_t)(g_frameVblankInterval)))) * 0.5f;
    motion->previousPlaybackRate = ((float)(((int32_t)(g_frameVblankInterval)))) * 0.5f;
    motion->secondaryPlaybackRate = ((float)(((int32_t)(g_frameVblankInterval)))) * 0.5f;
    motion->smoothedFrameDelta = ((float)(((int32_t)(g_frameVblankInterval)))) * 0.5f;
    motion->handRotationBlend = g_maxHandRotationBlend;
    motion->primaryTimeOffset = 0.0f;
    motion->previousFrameOffset = 0.0f;
    motion->secondaryFrameOffset = 0.0f;
    motion->frameAccumulator = 0.0f;
    motion->endFrame = 0.0f;
    motion->startFrame = -1.0f;
    motion->interpolationAmount = 0.0f;
    motion->handRotationBlendAmount = 0.0f;
    ClearRootPosition(&motion->rootReferencePosition);
    ClearRootPosition(&motion->previousRootReferencePosition);
    ClearRootPosition(&motion->rootBlendScratch);
    ClearRootPosition(&motion->rootDisplacement);
    ClearRootRotation(&motion->rootRotation);
    ClearRootRotation(&motion->nextRootRotation);
    for (index = 0; index < 10; ++index)
        motion->localTargets[index] = nullptr;
    for (index = 0; index < 10; ++index)
        motion->worldTargets[index] = nullptr;
    motion->motionCallback = nullptr;
    motion->motionCallbackUser = nullptr;
    motion->footPlantingCallback = nullptr;
    motion->footPlantingCallbackUser = nullptr;
    motion->basePoseTemplateIndex = 0;
    motion->previousBasePoseTemplateIndex = 0;
    motion->trackedNodeIndex = 10;
    motion->soundCommand = 0;
    motion->nodeConstraints = nullptr;
    motion->nodeOffsetPairCursor = nullptr;
    motion->lookAtState = 0;
    motion->rightHandTwistYaw = 0;
    motion->leftHandTwistYaw = 0;
    motion->pendingTurnPitch = motion->pendingTurnYaw = motion->turnEulerParameters[0] = 0;
    motion->turnEulerParameters[1] = motion->turnEulerParameters[2] = motion->turnEulerParameters[3] = 0;
    motion->turnEulerParameters[7] = motion->turnEulerParameters[8] = motion->turnEulerParameters[9] = 0;
    motion->turnEulerParameters[4] = motion->turnEulerParameters[5] = motion->turnEulerParameters[6] = 0;
    motion->queuedSecondaryAnimationId = 0;
    motion->queuedSecondaryNodeId = 0;
    motion->queuedSecondaryStartFrame = 0.0f;
    motion->queuedSecondaryEndFrame = 0.0f;
    motion->queuedSecondaryFlags = 0;
    motion->headLookModeOverride = 0;
    motion->activeBasePoseAnimationIndex = 0;
    motion->nextBasePoseAnimationIndex = 2;
    motion->headLookAngleCommand = 2048;
    motion->headLookAngleBase = 0;
    motion->lookAtMode = 0;
    motion->headLookScratch[3] = 0;
    motion->savedHeadLookAngles[0] = 0;
    motion->savedHeadLookAngles[1] = 0;
    motion->savedHeadLookAngles[2] = 0;
    motion->headLookTimer = 0;
    motion->headLookScratch[0] = 0;
    motion->headLookScratch[1] = 0;
    motion->headLookScratch[2] = 0;
    motion->headLookScratch[4] = 0;
    motion->headLookScratch[5] = 0;
    motion->headLookScratch[6] = 0;
    motion->headLookScratch[7] = 0;
    motion->headLookScratch[8] = 0;
    motion->headLookScratch[9] = 0;
    motion->headLookAnglePrevious = 0;
    motion->headLookBlendTimer = 0;
    motion->headLookFinalAngle = 0;
    motion->remainingTargetMotionCycles = 0;
    motion->contactFlags = 0;
    motion->headLookScratch[0] = 0;
    motion->clothModelWork = nullptr;
    motion->previousFootContactTargetIndex[0] = -1;
    motion->previousFootContactTargetIndex[1] = -1;
    {
    motion->footTargetCurrent[0].x = 0.0f;
    motion->footTargetCurrent[0].y = 0.0f;
    motion->footTargetCurrent[0].z = 0.0f;
}
    {
    motion->footTargetCurrent[1].x = 0.0f;
    motion->footTargetCurrent[1].y = 0.0f;
    motion->footTargetCurrent[1].z = 0.0f;
}
    {
    motion->footTargetDamping[0].x = 0.0f;
    motion->footTargetDamping[0].y = 0.0f;
    motion->footTargetDamping[0].z = 0.0f;
}
    {
    motion->footTargetDamping[1].x = 0.0f;
    motion->footTargetDamping[1].y = 0.0f;
    motion->footTargetDamping[1].z = 0.0f;
}
    {
    motion->cachedAnklePosition[0].x = 0.0f;
    motion->cachedAnklePosition[0].y = 0.0f;
    motion->cachedAnklePosition[0].z = 0.0f;
}
    {
    motion->cachedAnklePosition[1].x = 0.0f;
    motion->cachedAnklePosition[1].y = 0.0f;
    motion->cachedAnklePosition[1].z = 0.0f;
}
    motion->contactTargetRadiusBias = 0.02f;
    motion->updateMode = 4;
    motion->deferredAnimationId = 0;
    motion->pendingAnimationId = 89;
}

void MOTI_InitializeFlagged(MotionInformationPrefix *motion) {
    MOTI_Initialize(motion);
    motion->motionFlags |= 0x20000000U;
}

void MOTI_InitializeCommon(MotionInformationPrefix *motion) {
    MOTI_InitializeBase(motion);
    motion->motionFlags |= 0x20000000U;
    motion->previousNodes = nullptr;
    motion->cachedNodes = nullptr;
    motion->blendTargetNodes = nullptr;
    motion->transitionNodes = nullptr;
    motion->secondaryNodes = nullptr;
    motion->nodeMatrixPool = nullptr;
    motion->activeNodesCookie = nullptr;
    motion->blendTargetNodesCookie = nullptr;
    motion->transitionNodesCookie = nullptr;
    motion->secondaryNodesCookie = nullptr;
}

void MOTI_Cleanup(MotionInformationPrefix *motion) {
    if (motion->nodeConstraints)
        UNFO_FreeMemory(motion->nodeConstraints);
    if (motion->nodeOffsetPairCursor)
        UNFO_FreeMemory(motion->nodeOffsetPairCursor);
    MOTN_FreeNodesAndMatrixPool(&(motion->cachedNodes), &(motion->activeNodesCookie), &motion->nodeMatrixPool);
    MOTN_FreeNodesAndMatrixPool(&(motion->blendTargetNodes), &(motion->blendTargetNodesCookie), nullptr);
    MOTN_FreeNodesAndMatrixPool(&(motion->transitionNodes), &(motion->transitionNodesCookie), nullptr);
    MOTN_FreeNodesAndMatrixPool(&(motion->secondaryNodes), &(motion->secondaryNodesCookie), nullptr);
    motion->primaryNodeState = 0;
    motion->secondaryNodeState = 0;
    motion->secondaryBlendCountdown = 0;
    motion->secondaryNodeCount = 0;
}

void MOTI_FreeNodes(MotionInformationPrefix *motion) {
    MOTN_FreeNodesAndMatrixPool(&(motion->cachedNodes), &(motion->activeNodesCookie), &motion->nodeMatrixPool);
    MOTN_FreeNodesAndMatrixPool(&(motion->blendTargetNodes), &(motion->blendTargetNodesCookie), nullptr);
    MOTN_FreeNodesAndMatrixPool(&(motion->transitionNodes), &(motion->transitionNodesCookie), nullptr);
    MOTN_FreeNodesAndMatrixPool(&(motion->secondaryNodes), &(motion->secondaryNodesCookie), nullptr);
    motion->primaryNodeState = 0;
    motion->secondaryNodeState = 0;
    motion->secondaryBlendCountdown = 0;
    motion->secondaryNodeCount = 0;
}

void MOTI_Reset(MotionInformationPrefix *motion) {
    if (motion->nodeConstraints)
        UNFO_FreeMemory(motion->nodeConstraints);
    if (motion->nodeOffsetPairCursor)
        UNFO_FreeMemory(motion->nodeOffsetPairCursor);
    MOTN_FreeNodesAndMatrixPool(&(motion->cachedNodes), &(motion->activeNodesCookie), &motion->nodeMatrixPool);
    MOTN_FreeNodesAndMatrixPool(&(motion->blendTargetNodes), &(motion->blendTargetNodesCookie), nullptr);
    MOTN_FreeNodesAndMatrixPool(&(motion->transitionNodes), &(motion->transitionNodesCookie), nullptr);
    MOTN_FreeNodesAndMatrixPool(&(motion->secondaryNodes), &(motion->secondaryNodesCookie), nullptr);
    MOTI_Initialize(motion);
}

void MOTI_TransferPrimaryNodes(MotionInformationPrefix *source, MotionInformationPrefix *destination) {
    if (source) {
        MOTI_ClearSecondaryNodes(source);
        MOTN_FreeNodesAndMatrixPool(&(source->transitionNodes), &(source->transitionNodesCookie), nullptr);
        if (destination) {
            destination->activeNodesCookie = source->activeNodesCookie;
            destination->blendTargetNodesCookie = source->blendTargetNodesCookie;
            destination->nodeMatrixPool = source->nodeMatrixPool;
            destination->cachedNodes = source->cachedNodes;
            destination->blendTargetNodes = source->blendTargetNodes;
            destination->motionFlags |= 0x10000000U;
            if (!destination->pendingAnimationId) {
                if (destination->currentAnimationId)
                    destination->pendingAnimationId = destination->currentAnimationId;
                else
                    destination->pendingAnimationId = 89;
            }
        } else {
            MOTN_FreeNodesAndMatrixPool(&(source->cachedNodes), &(source->activeNodesCookie), &source->nodeMatrixPool);
            MOTN_FreeNodesAndMatrixPool(&(source->blendTargetNodes), &(source->blendTargetNodesCookie), nullptr);
        }
        source->activeNodesCookie = nullptr;
        source->blendTargetNodesCookie = nullptr;
        source->nodeMatrixPool = nullptr;
        source->cachedNodes = nullptr;
        source->blendTargetNodes = nullptr;
        source->previousNodes = nullptr;
        source->primaryNodeState = 0;
        source->secondaryNodeState = 0;
    } else {
        AllocateMotionNodes(&(destination->cachedNodes), &(destination->activeNodesCookie), &destination->nodeMatrixPool);
        AllocateMotionNodes(&(destination->blendTargetNodes), &(destination->blendTargetNodesCookie), nullptr);
        destination->cachedNodes->nodeId = -1;
        destination->blendTargetNodes->nodeId = -1;
        destination->primaryNodeState = 0;
        destination->secondaryNodeState = 0;
        destination->transitionNodes = nullptr;
        destination->secondaryNodes = nullptr;
        destination->transitionNodesCookie = nullptr;
        destination->secondaryNodesCookie = nullptr;
        if (!destination->pendingAnimationId) {
            if (destination->currentAnimationId)
                destination->pendingAnimationId = destination->currentAnimationId;
            else
                destination->pendingAnimationId = 89;
        }
    }
}

void AllocateMotionNodes(MotionNodeRuntime **nodes, void **cookie, Matrix4x4 **matrices) {
    g_motionNodeAllocationBytes += 0x157c;
    if (matrices) {
        g_motionNodeAllocationBytes += 0xb40;
        *matrices = ((Matrix4x4 *)(UNFO_AllocateZeroedMemory(0xb40)));
    }
    (*nodes) = ((MotionNodeRuntime *)(UNFO_AllocateZeroedMemory(0x157c)));
    (*cookie) = ((SHEN_BYTE *)((*nodes))) + 0xbf8;
}

void MOTN_FreeNodesAndMatrixPool(MotionNodeRuntime **nodes, void **cookie, Matrix4x4 **matrices) {
    if (matrices && *matrices) {
        g_motionNodeAllocationBytes -= 0xb40;
        UNFO_FreeMemory(*matrices);
        *matrices = nullptr;
    }
    if ((*nodes)) {
        g_motionNodeAllocationBytes -= 0x157c;
        UNFO_FreeMemory(*nodes);
    }
    (*nodes) = nullptr;
    (*cookie) = nullptr;
}

#if SHENMUE_IS_DEMO
void MOTN_NoOp_8(void) {
}
#endif

#endif
