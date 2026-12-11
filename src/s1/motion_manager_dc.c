#include "s1/motion_manager_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "platform/dc/matrix_dc.h"
#include "s1/builtin_models_dc.h"
#include "s1/collision_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/motion_information_dc.h"
#include "s1/motion_registry_dc.h"
#include "s1/motion_model_dc.h"
#include "s1/shadow_volume_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/mbst_dc.h"
#include "s1/task/obje_dc.h"

void CHAR_AddAccumulatedDisplacement(Character *character, const Vector3 *displacement) {
    Vector3 local;
    if (!character)
        return;
    local = *displacement;
    if (character->transformLink)
        WorldToEntityLocalPoint(character->transformLink, &local);
    character->accumulatedDisplacement.x += local.x;
    character->accumulatedDisplacement.y += local.y;
    character->accumulatedDisplacement.z += local.z;
}

void MOTM_Reinitialize(Character *character) {
    MotionInformationPrefix *motion;
    MotionManagerWork *const work = ((MotionManagerWork *)(GetHeapMemoryForMODL(character, COMPONENT_MOTM)));
    motion = &(work->motion);
    if (motion->nodeConstraints)
        UNFO_FreeMemory(motion->nodeConstraints);
    if (motion->nodeOffsetPairCursor)
        UNFO_FreeMemory(motion->nodeOffsetPairCursor);
    MOTN_FreeNodesAndMatrixPool(&(motion->cachedNodes), &(motion->activeNodesCookie), &motion->nodeMatrixPool);
    MOTN_FreeNodesAndMatrixPool(&(motion->blendTargetNodes), &(motion->blendTargetNodesCookie), nullptr);
    MOTN_FreeNodesAndMatrixPool(&(motion->transitionNodes), &(motion->transitionNodesCookie), nullptr);
    MOTN_FreeNodesAndMatrixPool(&(motion->secondaryNodes), &(motion->secondaryNodesCookie), nullptr);
    MOTI_Initialize(&(*motion));
}

void MOTM_Allocate(Character *character, int32_t commonMotion) {
    Vector3i rotation;
    MotionManagerWork *const work = ((MotionManagerWork *)(AllocateHeapMemoryMODL(character, COMPONENT_MOTM, sizeof(MotionManagerWork), MOTM_Callback)));
    CHAR_SetFigurePoseCallback(character, MOTM_DrawFigure);
    CHAR_SetDrawCallback(character, MOTM_DrawHuman);
    CHAR_SetShadowCallback(character, MOTM_DrawShadow);
    SetHeapMemoryFreeCallback(character, COMPONENT_MOTM, MOTM_Cleanup);
    work->flags = 0;
    if (commonMotion) {
        MOTI_InitializeCommon(&work->motion);
        work->flags |= 2U;
    } else {
        MOTI_Initialize(&work->motion);
    }

    CHAR_GetWorldRotation(character, &rotation);
    MOTI_SetRootRotation(&work->motion, &rotation);
}

void MOTM_Cleanup(Character * unused, void *payload) {
    MotionManagerWork *const work = ((MotionManagerWork *)(payload));
    if (work->flags & 2U) {
        const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        MBST_PrepareMotionManagerCleanup(control->mbstTask, work);
    } else {
        MOTI_Cleanup(&work->motion);
    }
}

void MOTM_UpdateChannels(Character *character) {
    uint8_t properties[3];
    MotionManagerWork *const work = ((MotionManagerWork *)(GetHeapMemoryForMODL(character, COMPONENT_MOTM)));

    if (!MOTN_GetAnimationProperties(work->motion.currentAnimationId, properties)) {
        const int32_t index = ((int8_t)(properties[2]));
        work->channels[index].mode = ((int8_t)(properties[0]));
        work->channels[index].value = ((int8_t)(properties[1]));
    } else {
        work->channels[0].mode = 0;
        work->channels[0].value = 0;
    }
}

#endif
