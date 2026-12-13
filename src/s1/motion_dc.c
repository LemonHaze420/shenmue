#include "s1/motion_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/char_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/motion_registry_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include <mathf.h>

void MOTI_InitializeIdleLook(MotionInformationPrefix *motion) {
    *((int16_t *)(&motion->headLookAngleCommand)) = ((int16_t)(0x8068));
    motion->activeBasePoseAnimationIndex = 5;
    motion->motionFlags &= ~0x100U;
    motion->poseEvaluationStage = 2;
}

uint32_t MOTI_GetSecondaryAnimationEndFlag(MotionInformationPrefix *motion) {
    return motion->motionFlags & 0x200U;
}

int32_t MOTM_GetChannelState(Character *character, int32_t index, int32_t *value) {
    const MotionManagerWork *const work = ((const MotionManagerWork *)(GetHeapMemoryForMODL(character, COMPONENT_MOTM)));
    *value = work->channels[index].value;
    return work->channels[index].mode;
}

float MOTI_GetCameraPresetMetric(MotionInformationPrefix *motion) {
    return motion->cameraPresetMetric;
}

void MOTI_SetCameraPresetMetric(MotionInformationPrefix *motion, float value) {
    motion->cameraPresetMetric = value;
}

int32_t MOTI_GetExtractedYaw(MotionInformationPrefix *motion) {
    return motion->extractedYaw;
}

void MOTI_GetCurrentRootPosition(MotionInformationPrefix *motion, Vector3 *position) {
    *position = motion->currentRootPosition;
}

void MOTI_UpdateRootDisplacement(MotionInformationPrefix *motion) {
    motion->previousRootReferencePosition = motion->rootReferencePosition;
    motion->currentRootPosition.x = motion->cachedNodes->transform->rows[3].x;
    motion->currentRootPosition.y = motion->cachedNodes->transform->rows[3].y;
    motion->currentRootPosition.z = motion->cachedNodes->transform->rows[3].z;
    motion->rootDisplacement.z = 0.0f;
    motion->rootDisplacement.y = 0.0f;
    motion->rootDisplacement.x = 0.0f;
    if (!motion->rootRotation.x && !motion->rootRotation.z && !(motion->motionFlags & 0x1000000U)) {
        if (motion->motionFlags & 0x10U) {
            motion->rootReferencePosition.x = motion->currentRootPosition.x;
            motion->rootReferencePosition.z = motion->currentRootPosition.z;
        } else {
            motion->rootDisplacement.x = motion->currentRootPosition.x - motion->rootReferencePosition.x;
            motion->rootDisplacement.z = motion->currentRootPosition.z - motion->rootReferencePosition.z;
        }
    }
}

float g_maxHandRotationBlend = 0.0f;

void MOTI_SetRootRotation(MotionInformationPrefix *motion, const Vector3i *rotation) {
    motion->rootRotation = *rotation;
}

#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/char_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/motion_registry_dc.h"
#include "s1/motion_constraints_dc.h"
#include "shenmue_dc.h"
#include "s1/motion_primary_dc.h"
#include "s1/motion_manager_dc.h"
#include "s1/motion_keyframes_dc.h"
#include "common/matrix_stack_dc.h"


void MOTM_SequenceConstraintDiagnostic(uint32_t characterId) {
    (void)characterId;
}

MotionNodeRuntime *MOTN_FindBranchNode(int32_t nodeId, MotionNodeRuntime *node) {
    int32_t child;
    if (!node)
        return nullptr;
    if (node->nodeId == nodeId)
        return node;
    child = 0;
    do {
        MotionNodeRuntime *const found = MOTN_FindBranchNode(nodeId, node->children[child]);
        if (found)
            return found;
        ++child;
    } while (child < node->childCount);
    return nullptr;
}

void DecodeSequenceConstraintRecord(const SequenceNodeConstraintRecord *record, MotionNodeConstraintWorkspace *output) {
    output->endpoints[0].sourceId = record->sourceId;
    output->endpoints[1].sourceId = record->sourceId;
    output->endpoints[0].nodeId = kSequenceEndpointNodeMap[record->endpointNode[0]];
    output->endpoints[1].nodeId = kSequenceEndpointNodeMap[record->endpointNode[1]];
    output->endpoints[0].radius = F16ToF32(record->endpointRadius[0]);
    output->endpoints[1].radius = F16ToF32(record->endpointRadius[1]);
    output->states[0].nodeId = kSequenceStateNodeMap[record->stateNode[0]];
    output->states[1].nodeId = kSequenceStateNodeMap[record->stateNode[1]];
    output->states[0].radiusBias = F16ToF32(record->stateRadiusBias[0]);
    output->states[1].radiusBias = F16ToF32(record->stateRadiusBias[1]);
    output->states[0].mode = record->stateMode[0];
    output->states[1].mode = record->stateMode[1];
}

void MOTM_UpdateSequenceNodeConstraints(const SequenceNodeConstraintRecord *records, int32_t count) {
    CharacterIterator iterator;
    const int32_t frame = SCNC_GetFrameIndex();
    if (frame < 0)
        return;

    CHAR_BeginIterator(&iterator, 0);
    while (iterator.current) {
        Character *const character = iterator.current;
        if (MOTM_HasComponent(character) == 1) {
            int32_t index;
#if SHENMUE_IS_S1
            MotionInformationWork *const motion = MOTN_getMOTM(character);
#else
            MotionInformationPrefix *const motion = MOTN_getMOTM(character);
#endif
            motion->nodeOffsetPairCursor = nullptr;
            for (index = 0; index < count; ++index) {
                uint32_t id;
                const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
                id = SCEN_PromoteCharacterIndexNode(control->scenarioTask, character);
                {
                const SequenceNodeConstraintRecord *const record = records + index;
                if (id == record->characterId) {
                    if (frame == record->startFrame) {
                        MOTM_SequenceConstraintDiagnostic(record->characterId);
                        if (!motion->nodeConstraints)
                            motion->nodeConstraints = ((MotionNodeConstraintWorkspace *)(UNFO_AllocateZeroedMemory(sizeof(*motion->nodeConstraints))));
                        DecodeSequenceConstraintRecord(record, motion->nodeConstraints);
                    }
                    if (frame == record->endFrame) {
                        MOTM_SequenceConstraintDiagnostic(record->characterId);
                        UNFO_FreeMemory(motion->nodeConstraints);
                        motion->nodeConstraints = nullptr;
                    }
                }
            }
            }
        }
        CHAR_NextIterator(&iterator);
    }
}

int32_t g_sequenceNodeConstraintsDisabled = 0;

void MOTM_ApplySequenceNodeConstraints(const void *payload) {
    if (payload) {
        const int32_t *const words = ((const int32_t *)(payload));
        MOTM_UpdateSequenceNodeConstraints(((const SequenceNodeConstraintRecord *)(words + 2)), words[1]);
    }
}

void AnimateObjects() {
    const void *const payload = SCNC_GetMovementPayload();
    if (!g_sequenceNodeConstraintsDisabled)
        MOTM_ApplySequenceNodeConstraints(payload);
}

#if SHENMUE_IS_S1
void MOTI_NoOp_0() {
}
#endif

#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const int32_t kSequenceEndpointNodeMap[16] = {0, 5, 7, 9, 10, 12, 13, 15, 16, 18, 24, 25, 27, 31, 32, 34};
#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const int32_t kSequenceStateNodeMap[6] = {3, 6, 11, 17, 26, 33};
#endif
