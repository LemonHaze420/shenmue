#include "shenmue_dc.h"
#include "s1/motion_manager_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/ctrl_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/task/char_hand_dc.h"
#include "s1/task/char_image_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/fight_pose_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/motion_events_dc.h"
#include "s1/motion_model_dc.h"
#include "common/matrix_stack_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include <string.h>

MotionInformationWork *g_pMotion = nullptr;
MotionCubicSequenceScratch *g_motnCubicScratch = nullptr;
uint32_t g_motnBasePoseOnly = 0;
uint32_t g_motnIsRyo = 1;
float g_motnClipAngle = 1.8f;
char g_currentCharacterName[5] = SHEN_ZERO;

void MOTM_Allocate(Character *character, int32_t commonMotion) {
    Vector3i rotation;
    MotionManagerWork *const work =
        ((MotionManagerWork *)(AllocateHeapMemoryMODL(character, SHEN_NAME_VALUE(COMPONENT_MOTM), sizeof(MotionManagerWork), MOTM_Callback)));
    CHAR_SetFigurePoseCallback(character, MOTM_DrawFigure);
    CHAR_SetDrawCallback(character, MOTM_DrawHuman);
    CHAR_SetShadowCallback(character, MOTM_DrawShadow);
    SetHeapMemoryFreeCallback(character, SHEN_NAME_VALUE(COMPONENT_MOTM), MOTM_Cleanup);
    work->flags = 0;
    if (commonMotion) {
        MOTI_InitializeCommon(&(work->motion));
        work->flags |= 2U;
    } else {
        MOTI_InitAndAllocPrimaryBuffers(&(work->motion));
    }
    work->transformSourceCharacter = nullptr;
    work->transformNodeId = 0;

    CHAR_GetWorldRotation(character, &rotation);
    MOTI_SetRootRotation(&work->motion, &rotation);
}

int32_t MOTM_GetChannelState(Character *character, int32_t index, int32_t *value) {
    const MotionManagerWork *const work = ((const MotionManagerWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_MOTM))));
    *value = ((const int32_t *)(work->u.cue20Values + index * 8))[1];
    return ((const int32_t *)(work->u.cue20Values + index * 8))[0];
}

void MOTM_Cleanup(Character *character, void *payload) {
    MotionManagerWork *const work = ((MotionManagerWork *)(payload));
    if (work->flags & 2U) {
        MBST_PrepareMotionManagerCleanup(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->mbstTask, work);
    } else {
        MOTI_Cleanup(&(work->motion));
    }
}

void MOTM_Reinitialize(Character *character) {
    MotionManagerWork *const work = ((MotionManagerWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_MOTM))));
    MOTI_Free(&(work->motion));
}

void MOTM_GetModelNodePosition(Character *character, int32_t nodeId, Vector3 *position) {
    Matrix4x4 transform;
    MOTM_BuildSourceNodeTransform(character, nodeId, &transform);
    position->x = transform.rows[3].x;
    position->y = transform.rows[3].y;
    position->z = transform.rows[3].z;
}

void MOTM_FindModelNodeTransform(Mt5Object *model, int32_t nodeId, Matrix4x4 *matrix) {
    for (;;) {
        if (model->sibling)
            Matrix4x4_Push(nullptr);
        njTranslate(nullptr, model->position.x, model->position.y, model->position.z);
        CHAR_RotateHierarchyXYZ(model->rotation.x, model->rotation.y, model->rotation.z);
        if (model->kind == nodeId)
            GetMatrix(matrix);
        if (model->child)
            MOTM_FindModelNodeTransform(model->child, nodeId, matrix);
        if (!model->sibling)
            break;
        Matrix4x4_Pop(1);
        model = model->sibling;
    }
}

void MOTM_BuildSourceNodeTransform(Character *character, int32_t nodeId, Matrix4x4 *matrix) {
    Mt5Object *model;
    Matrix4x4_Push(nullptr);
    njUnitMatrix(nullptr);
    model = ((Mt5Object *)(character->model));
    if (!model) {
        GetMatrix(matrix);
    } else {
        Vector3i rotation;
        Vector3 position;
        CHAR_GetPosition(character, &position);

        CHAR_GetWorldRotation(character, &rotation);
        njTranslate(nullptr, position.x, position.y, position.z);
        CHAR_RotateHierarchyXYZ(rotation.x, rotation.y, rotation.z);
        GetMatrix(matrix);
        MOTM_FindModelNodeTransform(model, nodeId, matrix);
    }
    Matrix4x4_Pop(1);
}

void MOTM_UpdateChannels(Character *character) {
    uint8_t properties[3];
    MotionManagerWork *const work = ((MotionManagerWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_MOTM))));

    if (!MOTN_GetAnimationProperties(work->motion.currentAnimId, properties)) {
        const int32_t index = ((int8_t)(properties[2]));
        work->u.channels[index].mode = ((int8_t)(properties[0]));
        work->u.channels[index].value = ((int8_t)(properties[1]));
    } else {
        work->u.channels[0].mode = 0;
        work->u.channels[0].value = 0;
    }
}

void MOTM_Callback(Character *character, void *payload) {
    const MapControlData *control;
    uint32_t characterId;
    Vector3 previousRootWorld;
    Vector3 previousWorld;
    Vector3 position;
    Vector3i rotation;
    int32_t evaluated;
    int32_t index;
    int32_t occurrence;
    const SHEN_BYTE *event;
    Vector3 view;
    float distance;
    MotionManagerWork *const work = ((MotionManagerWork *)(payload));
    MotionInformationWork *const motion = &work->motion;
    g_motnCubicScratch = nullptr;
    control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    characterId = ((uint32_t)(SCEN_PromoteCharacterIndexNode(control->scenarioTask, character)));
    memcpy(g_currentCharacterName, &characterId, sizeof(characterId));
    g_currentCharacterName[4] = 0;
    previousRootWorld = motion->rootWorldPosition;

    CHAR_GetPosition(character, &previousWorld);
    ManageMotionAnimations(character);

    CHAR_GetPosition(character, &position);
    MOTI_SetRootReferencePosition(motion, &position);

    CHAR_GetWorldRotation(character, &rotation);
    MOTI_SetRootRotation(motion, &rotation);
    if (work->transformSourceCharacter) {
        MOTM_BuildSourceNodeTransform(work->transformSourceCharacter, ((int32_t)(work->transformNodeId)), &work->transformMatrixCache);
        Matrix4x4_Push(nullptr);
        LoadMatrix(&work->transformMatrixCache);
        njTranslate(nullptr, work->transformTranslationOffset.x, work->transformTranslationOffset.y, work->transformTranslationOffset.z);
        CHAR_RotateHierarchyXYZ(work->transformEulerOffset.x, work->transformEulerOffset.y, work->transformEulerOffset.z);
        GetMatrix(&work->transformMatrixCache);
        Matrix4x4_Pop(1);
    }
    evaluated = 0;
    if (character->model) {
        uint32_t imageName;
        motion->basePoseTemplateIndex = IMGM_GetBasePoseId(character);
        motion->frameContactOverlay = ((uintptr_t)(CHAR_GetModelCycleData(character)));
        g_motnClipAngle = CHAR_GetClipAngle(character);
        g_pMotion = motion;
        g_motnBasePoseOnly = 0;
        g_motnIsRyo = 0;
        imageName = IMGM_GetSelectedModelName(character);
        {
            const shen_name *name;
            for (name = &kRyoMotionModels[0]; name != &kRyoMotionModels[0] + sizeof(kRyoMotionModels) / sizeof(kRyoMotionModels[0]); ++name) {
                if (imageName == SHEN_NAME_VALUE((*name))) {
                    g_motnIsRyo = 1;
                    break;
                }
            }
        }
        evaluated = MOTI_Update(motion);
    }
    CHAR_SetMotionFlags(character, 5, evaluated);
    FIGP_UpdateFromMotion(character, motion);
    MOTM_UpdateChannels(character);
    for (index = 0; index < 10; ++index) {
        motion->localTargets[index] = nullptr;
        motion->worldTargets[index] = nullptr;
    }
    if (MOTM_IsActive(character)) {
        Vector3 delta;
        MOTI_GetRootDisplacement(motion, &delta);
        if (motion->interpolationMode == 11 || motion->interpolationMode == 7) {
            delta.x = motion->rootWorldPosition.x - previousRootWorld.x;
            delta.z = motion->rootWorldPosition.z - previousRootWorld.z;
            CHAR_SetWorldPosition(character, &previousWorld);
        }
        CHAR_AddAccumulatedDisplacement(character, &delta);
    }
    if (motion->soundCommand)
        SNDWrapper(((uint32_t)(motion->soundCommand)), ((uint32_t)(g_motionSoundMode)), character);
    occurrence = 1;
    while ((event = MOTN_FindHandCommand(motion, occurrence++)) != nullptr) {
        const int32_t encodedSide = ((int8_t)(event[3]));
        const int32_t side = motion->motionFlags & 0x80U ? encodedSide : 1 - encodedSide;
        const int32_t pose = ((int8_t)(event[4]));
        const int32_t frames = ((int8_t)(event[7])) * 256 + ((int8_t)(event[6]));
        const SHEN_BYTE *const poses = ((const SHEN_BYTE *)(kHandPoses));
        const HandPoseRecord *const target = ((const HandPoseRecord *)(poses + pose * 80 + ((int8_t)(side * 40))));
        mhndApplyCharaHandTarget(character, side, target, frames);
    }
    MOTI_PublishModelPose(motion, ((Mt5Object *)(character->model)));

    njCalcPoint(nullptr, &motion->rootWorldPosition, &view);
    character->viewPosition = view;
    distance = Vector3_CalcMagnitude(&view);
    character->viewDistance = distance < 0.00001f ? 0.0f : distance;
}

static const Vector3 kMotmZeroTranslation = SHEN_ZERO;
static const Vector3i kMotmZeroEuler = SHEN_ZERO;

void SetupTransformMatrixForMotionTask(
    Character *character, int32_t anchorNode, Character *source, int32_t sourceNode, const Vector3 *translation, const Vector3i *rotation) {
    MotionManagerWork *const work = ((MotionManagerWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_MOTM))));
    work->transformSourceCharacter = source;
    work->transformNodeId = ((uint32_t)(sourceNode));
    if (!source) {
        work->motion.externalTransform = nullptr;
        work->motion.externalTransformAnchorNodeId = 0;
    } else {
        MOTM_BuildSourceNodeTransform(source, sourceNode, &work->transformMatrixCache);
        work->transformTranslationOffset = translation ? *translation : kMotmZeroTranslation;
        work->transformEulerOffset = rotation ? *rotation : kMotmZeroEuler;
        work->motion.externalTransform = &work->transformMatrixCache;
        work->motion.externalTransformAnchorNodeId = anchorNode;
    }
}

#if SHENMUE_IS_S1
void MOTM_NoOp_1(void) {
}
#endif

#endif
