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

SHEN_INLINE constexpr HandPoseRecord kHandPoses[10][2] = {{{{0, 0, 0, 3640, 0, 910, 0, 0, 64626, 0}}, {{0, 0, 0, 3640, 0, 910, 0, 0, 64626, 0}}},
    {{{0, 0, 0, 3185, 1601, 800, 1601, 1601, 64736, 1601}}, {{0, 0, 0, 3185, 63935, 800, 63935, 63935, 64736, 63935}}},
    {{{0, 0, 0, 2730, 3185, 691, 3185, 3185, 64845, 3185}}, {{0, 0, 0, 2730, 62351, 691, 62351, 62351, 64845, 62351}}},
    {{{0, 0, 0, 2275, 4787, 564, 4787, 4787, 64972, 4787}}, {{0, 0, 0, 2275, 60749, 564, 60749, 60749, 64972, 60749}}},
    {{{0, 0, 0, 1820, 6371, 455, 6371, 6371, 65081, 6371}}, {{0, 0, 0, 1820, 59165, 455, 59165, 59165, 65081, 59165}}},
    {{{0, 0, 0, 1365, 7973, 345, 7973, 7973, 65191, 7973}}, {{0, 0, 0, 1365, 57563, 345, 57563, 57563, 65191, 57563}}},
    {{{0, 0, 0, 910, 9557, 236, 9557, 9557, 65300, 9557}}, {{0, 0, 0, 910, 55979, 236, 55979, 55979, 65300, 55979}}},
    {{{0, 0, 0, 455, 11159, 127, 11159, 11159, 65409, 11159}}, {{0, 0, 0, 455, 54377, 127, 54377, 54377, 65409, 54377}}},
    {{{0, 0, 0, 0, 12743, 0, 12743, 12743, 0, 12743}}, {{0, 0, 0, 0, 52793, 0, 52793, 52793, 0, 52793}}},
    {{{0, 0, 0, 0, 2912, 0, 5461, 12743, 0, 12743}}, {{0, 0, 0, 0, 62624, 0, 60075, 52793, 0, 52793}}}};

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

void MOTM_UpdateChannels(Character *character) {
    uint8_t properties[3];
    MotionManagerWork *const work = ((MotionManagerWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_MOTM))));
#if defined(SHENMUE_S1_SHC)
    const int32_t animation = work->motion.currentAnimId;
    if (!MOTN_GetAnimationProperties(animation, properties)) {
        work->u.channels[(int8_t)properties[2]].mode = (int8_t)properties[0];
        work->u.channels[(int8_t)properties[2]].value = (int8_t)properties[1];
#else
    if (!MOTN_GetAnimationProperties(work->motion.currentAnimId, properties)) {
        const int32_t index = ((int8_t)(properties[2]));
        work->u.channels[index].mode = ((int8_t)(properties[0]));
        work->u.channels[index].value = ((int8_t)(properties[1]));
#endif
    } else {
        work->u.channels[0].mode = 0;
        work->u.channels[0].value = 0;
    }
}

int32_t MOTM_GetChannelState(Character *character, int32_t index, int32_t *value) {
    const MotionManagerWork *const work = ((const MotionManagerWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_MOTM))));
    *value = work->u.channels[index].value;
    return work->u.channels[index].mode;
}

void MOTM_GetModelNodePosition(Character *character, int32_t nodeId, Vector3 *position) {
    Matrix4x4 transform;
    MOTM_BuildSourceNodeTransform(character, nodeId, &transform);
    position->x = transform.rows[3].x;
    position->y = transform.rows[3].y;
    position->z = transform.rows[3].z;
}

const Matrix4x4 *GetTransformForFACE_ForSpecificChara(Character *character, int32_t boneId) {
    const MotionManagerWork *const work = (const MotionManagerWork *)GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_MOTM));
    if (!work)
        return nullptr;
    return MOTN_GetNodeTransform(boneId, (MotionNodeRuntime *)work->motion.previousNodes);
}

void MOTM_FindModelNodeTransform(Mt5Object *model, int32_t nodeId, Matrix4x4 *matrix) {
    if (model->sibling)
        Matrix4x4_Push(nullptr);
    {
        const Vector3 *const position = &model->position;
#if defined(SHENMUE_S1_SHC)
        Matrix4x4_preTranslate(position->x, position->y, position->z);
#else
        njTranslate(nullptr, position->x, position->y, position->z);
#endif
    }
    {
        const Vector3i *const rotation = &model->rotation;
        Matrix4x4_SetViewMatrixFromEuler(rotation->x, rotation->y, rotation->z);
    }
    if (model->kind == nodeId)
        GetMatrix(matrix);
    if (model->child)
        MOTM_FindModelNodeTransform(model->child, nodeId, matrix);
    if (model->sibling) {
        Matrix4x4_Pop(1);
        MOTM_FindModelNodeTransform(model->sibling, nodeId, matrix);
    }
}

void MOTM_BuildSourceNodeTransform(Character *character, int32_t nodeId, Matrix4x4 *matrix) {
    Mt5Object *model;
    Matrix4x4_Push(nullptr);
#if defined(SHENMUE_S1_SHC)
    UnitCurrentMatrix();
#else
    njUnitMatrix(nullptr);
#endif
    model = ((Mt5Object *)(character->model));
    if (model) {
        Vector3 position;
        Vector3i rotation;
        const Vector3i *angles = &rotation;
        CHAR_GetPosition(character, &position);
        CHAR_GetWorldRotation(character, &rotation);
#if defined(SHENMUE_S1_SHC)
        Matrix4x4_preTranslate(position.x, position.y, position.z);
#else
        TranslateCurrent(position.x, position.y, position.z);
#endif
        Matrix4x4_SetViewMatrixFromEuler(angles->x, angles->y, angles->z);
        GetMatrix(matrix);
        MOTM_FindModelNodeTransform(model, nodeId, matrix);
    } else {
        GetMatrix(matrix);
    }
    Matrix4x4_Pop(1);
}

void MOTM_Callback(Character *character, void *payload) {
#if !defined(SHENMUE_S1_SHC)
    const MapControlData *control;
#endif
    uint32_t characterId;
    float *previousX;
    float *previousZ;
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
    void *const *modelSlot;
    MotionManagerWork *const work = ((MotionManagerWork *)(payload));
    MotionInformationWork *const motion = &work->motion;
    g_motnCubicScratch = nullptr;
#if defined(SHENMUE_S1_SHC)
    characterId = (uint32_t)SCEN_PromoteCharacterIndexNode(
        ((const MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->scenarioTask, character);
    g_currentCharacterName[0] = (char)characterId;
    g_currentCharacterName[1] = (char)(characterId >> 8);
    g_currentCharacterName[2] = (char)(characterId >> 16);
    g_currentCharacterName[3] = (char)(characterId >> 24);
#else
    control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    characterId = ((uint32_t)(SCEN_PromoteCharacterIndexNode(control->scenarioTask, character)));
    memcpy(g_currentCharacterName, &characterId, sizeof(characterId));
#endif
    g_currentCharacterName[4] = 0;
    *(previousX = &previousRootWorld.x) = motion->rootWorldPosition.x;
    previousRootWorld.y = motion->rootWorldPosition.y;
    *(previousZ = &previousRootWorld.z) = motion->rootWorldPosition.z;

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
        TranslateCurrent(work->transformTranslationOffset.x, work->transformTranslationOffset.y, work->transformTranslationOffset.z);
        {
            const Vector3i *angles = &work->transformEulerOffset;
            CHAR_RotateHierarchyXYZ(angles->x, angles->y, angles->z);
        }
        GetMatrix(&work->transformMatrixCache);
        Matrix4x4_Pop(1);
    }
    evaluated = 0;
    modelSlot = &character->model;
    if (*modelSlot) {
        uint32_t imageName;
        motion->basePoseTemplateIndex = IMGM_GetBasePoseId(character);
        motion->frameContactOverlay = ((uintptr_t)(CHAR_GetModelCycleData(character)));
        g_motnClipAngle = CHAR_GetClipAngle(character);
        g_pMotion = motion;
        g_motnBasePoseOnly = 0;
        g_motnIsRyo = 0;
        imageName = IMGM_GetSelectedModelName(character);
#if defined(SHENMUE_S1_SHC)
        if (imageName == SHEN_NAME4('Y', 'K', 'A', 'M') ||
            imageName == SHEN_NAME4('Y', 'K', 'B', 'M') ||
            imageName == SHEN_NAME4('Y', 'K', 'C', 'M') ||
            imageName == SHEN_NAME4('Y', 'K', 'D', 'M') ||
            imageName == SHEN_NAME4('Y', 'K', 'E', 'M') ||
            imageName == SHEN_NAME4('Y', 'K', 'F', 'M'))
            g_motnIsRyo = 1;
#else
        {
            const shen_name *name;
            for (name = &kRyoMotionModels[0]; name != &kRyoMotionModels[0] + sizeof(kRyoMotionModels) / sizeof(kRyoMotionModels[0]); ++name) {
                if (imageName == SHEN_NAME_VALUE((*name))) {
                    g_motnIsRyo = 1;
                    break;
                }
            }
        }
#endif
        evaluated = MOTI_Update(motion);
    }
    CHAR_SetMotionFlags(character, 5, evaluated);
    FIGP_UpdateFromMotion(character, motion);
    MOTM_UpdateChannels(character);
    for (index = 0; index < 10; ++index) {
        work->motion.localTargets[index] = nullptr;
        work->motion.worldTargets[index] = nullptr;
    }
    if (MOTM_IsActive(character)) {
        Vector3 delta;
        MOTI_GetRootDisplacement(motion, &delta);
        if (motion->interpolationMode == 11 || motion->interpolationMode == 7) {
            delta.x = motion->rootWorldPosition.x - *previousX;
            delta.z = motion->rootWorldPosition.z - *previousZ;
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

    TransformCurrentPoint(&motion->rootWorldPosition, &view);
#if defined(SHENMUE_S1_SHC)
    character->viewPosition.x = view.x;
    character->viewPosition.y = view.y;
    character->viewPosition.z = view.z;
#else
    character->viewPosition = view;
#endif
    distance = Vector3_CalcMagnitude(&view);
    character->viewDistance = distance < 0.00001f ? 0.0f : distance;
}

#if !defined(SHENMUE_S1_SHC)
static const Vector3 kMotmZeroTranslation = SHEN_ZERO;
static const Vector3i kMotmZeroEuler = SHEN_ZERO;
#endif

void SetupTransformMatrixForMotionTask(
    Character *character, int32_t anchorNode, Character *source, int32_t sourceNode, const Vector3 *translation, const Vector3i *rotation) {
    MotionManagerWork *const work = ((MotionManagerWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_MOTM))));
    work->transformSourceCharacter = source;
    work->transformNodeId = ((uint32_t)(sourceNode));
#if defined(SHENMUE_S1_SHC)
    if (source) {
        MOTM_BuildSourceNodeTransform(source, sourceNode, &work->transformMatrixCache);
        if (translation) {
            work->transformTranslationOffset = *translation;
        } else {
            work->transformTranslationOffset.x = work->transformTranslationOffset.y = work->transformTranslationOffset.z = 0.0f;
        }
        if (rotation) {
            work->transformEulerOffset.x = rotation->x;
            work->transformEulerOffset.y = rotation->y;
            work->transformEulerOffset.z = rotation->z;
        } else {
            Vector3i *const offset = &work->transformEulerOffset;
            offset->x = offset->y = offset->z = 0;
        }
        work->motion.externalTransform = &work->transformMatrixCache;
        work->motion.externalTransformAnchorNodeId = anchorNode;
    } else {
        work->motion.externalTransform = nullptr;
        work->motion.externalTransformAnchorNodeId = 0;
    }
#else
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
#endif
}

#if SHENMUE_IS_S1
void MOTM_NoOp_1(void) {
}
#endif

#endif
