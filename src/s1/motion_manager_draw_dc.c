#include "shenmue_dc.h"
#include "s1/motion_manager_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/boot_dc.h"
#include "s1/initialization_dc.h"
#include "s1/builtin_models_dc.h"
#include "s1/collision_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/motion_model_dc.h"
#include "s1/shadow_volume_dc.h"
#include "s1/task/obje_dc.h"
#include "enhancements/misc_mods_dc.h"
#include "platform/dc/sdk_dc.h"

void MOTM_DrawFigure(Character *character) {
    CharacterDrawCallback draw;
    Mt5Object *model;
#if SHENMUE_IS_S1
    model = ((Mt5Object *)(character->model));
#else
    model = ((Mt5Object *)(character->attachmentControl));
#endif
    if (!model)
        return;
    draw = character->drawCallback;
    CLMD_ApplyMotionPose(model, character);
    OSAG_UpdatePose(model, character);
#if SHENMUE_IS_S1
#if !defined(SHENMUE_TARGET_S1_DC_JP)
    if (!g_framePresentationPermission)
        return;
#endif
    if (OBJE_ShouldReflectCharacter(character)) {
        MotionManagerWork *const work = ((MotionManagerWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_MOTM))));
        if (Shenmue_nPauseState)
            MOTI_PublishModelPose(&work->motion, model);
        draw(model, character->renderOpacity);
        MOTI_PublishReflectedModelPose(&work->motion, model);
        SetModelCullMode(1);
        draw(model, 1.0f);
        SetModelCullMode(0);
        return;
    }
#endif
    draw(model, character->renderOpacity);
#if SHENMUE_IS_DEMO
    if (OBJE_ShouldReflectCharacter(character)) {
        MotionManagerWork *const work = ((MotionManagerWork *)(GetHeapMemoryForMODL(character, COMPONENT_MOTM)));
        MOTI_PublishReflectedModelPose(&work->motion, model);
        g_is_busy_transform = 1;
        draw(model, 1.0f);
        g_is_busy_transform = 0;
    }
#endif
}

#if SHENMUE_IS_S1
void MOTM_DrawShadow(Character *character) {
    Mt5Object *model;
    float height;
    const MotionInformationWork *motion;
    Vector3 position;
    Vector3 offset;
    Vector3 scale;
    Vector3i rotation;
    BuiltInModel *shadow;
    if (!g_framePresentationPermission)
        return;
    model = ((Mt5Object *)(character->model));
    if (!model)
        return;
    if (!CHAR_IsStoredShadowHeightEnabled(character)) {
        COLS_SelectCharacterMapQuery(CHAR_GetTransformNode(character));
        CHAR_GetLocalPosition(character, &position);
        height = mapUpdateIntersectionStateAtLocalPoint(&position);
    } else {
        height = CHAR_GetShadowHeight(character);
    }
    motion = MOTN_getMOTM(character);
    position.x = motion->rootWorldPosition.x;
    position.y = motion->rootWorldPosition.y;
    position.z = motion->rootWorldPosition.z;
    switch (MOD_SHADOW_MODE(CHAR_GetShadowMode(character))) {
    case 2:
        shadow = GetBuiltInModel(5);
        CHAR_GetShadowPosition(character, &offset);
        CHAR_GetShadowScale(character, &scale);
        position.x += offset.x;
        position.y += offset.y;
        position.z += offset.z;
        rotation.z = 0;
        rotation.x = 0;
        rotation.y = CHAR_GetLocalYaw(character) + CHAR_GetShadowYaw(character);
        DrawProjectedBuiltInShadow(&position, &rotation, &scale, shadow, character, height, -1.0f);
        break;
    case 9:
        shadow = GetBuiltInModel(5);
        CHAR_GetShadowPosition(character, &offset);
        CHAR_GetShadowScale(character, &scale);
        position.x += offset.x;
        position.y += offset.y;
        position.z += offset.z;
        rotation.z = 0;
        rotation.x = 0;
        rotation.y = CHAR_GetLocalYaw(character) + CHAR_GetShadowYaw(character);
        DrawProjectedBuiltInShadow(&position, &rotation, &scale, shadow, character, height, 1.0f);
        break;
    case 3:
        shadow = GetBuiltInModel(4);
        CHAR_GetShadowPosition(character, &offset);
        CHAR_GetShadowScale(character, &scale);
        position.x += offset.x;
        position.y += offset.y;
        position.z += offset.z;
        rotation.z = 0;
        rotation.x = 0;
        rotation.y = CHAR_GetLocalYaw(character) + CHAR_GetShadowYaw(character);
        DrawProjectedBuiltInShadow(&position, &rotation, &scale, shadow, character, height, -1.0f);
        break;
    case 1:
        DrawProjectedMotionShadow(&position, model, ((Mt5Object *)(character->shadowModel)), character, height, 1.0f);
        break;
    case 10:
        DrawProjectedMotionShadow(&position, model, ((Mt5Object *)(character->shadowModel)), character, height, -1.0f);
        break;
    case 4:
        UpdateStencilShadowVolumesForParts(&position, model, ((void *)(0)), character);
        break;
    case 5:
        UpdateStencilShadowVolumesForParts(&position, model, ((void *)(1)), character);
        break;
    case 6:
        DrawProjectedMotionShadow(&position, model, ((Mt5Object *)(character->shadowModel)), character, height, 0.5f);
        break;
    case 7:
        DrawProjectedMotionShadow(&position, model, model, character, height, -1.0f);
        break;
    case 8:
        DrawProjectedMotionShadow(&position, model, model, character, height, 1.0f);
        break;
    case 11:
        DrawProjectedMotionShadow(&position, model, model, character, height, -2.0f);
        break;
    case 0:
    default:
        DrawProjectedMotionShadow(&position, model, ((Mt5Object *)(character->shadowModel)), character, height, -1.0f);
        break;
    }
}
#else
void MOTM_DrawShadow(Character *character) {
    Mt5Object *shadow;
    const MotionInformationPrefix *motion;
    Vector3 position;
    Mt5Object *model;
    float height;
    float opacity;
    model = ((Mt5Object *)(character->attachmentControl));
    if (!model)
        return;

    if (!(character->flags.value & 0x100U)) {
        Vector3 localPosition;
        COLS_SelectCharacterMapQuery(CHAR_GetTransformNode(character));

        CHAR_GetLocalPosition(character, &localPosition);
        height = MapProbe_UpdateIntersectionStateAtPoint(&localPosition);
    } else {
        height = character->shadowHeight;
    }
    motion = MOTN_getMOTM(character);
    position = motion->currentRootPosition;
    if (character->shadowMode == 2 || character->shadowMode == 3
    ) {
        Vector3 offset;
        Vector3 scale;
        Vector3i rotation;
        BuiltInModel *const shadow = GetBuiltInModel(character->shadowMode == 2 ? 5 : 4);
        offset = character->shadowPosition;
        scale = character->shadowScale;
        position.x += offset.x;
        position.y += offset.y;
        position.z += offset.z;
        {
const int32_t yaw = ((int32_t)(((uint32_t)(character->shadowParameter)) + ((uint32_t)(CHAR_GetLocalYaw(character)))));
        rotation.x = 0;
        rotation.y = yaw;
        rotation.z = 0;
        DrawProjectedBuiltInShadow(&position, &rotation, &scale, shadow, character, height);
        return;
    
}
}
    if (character->shadowMode == 4 || character->shadowMode == 5) {
        UpdateStencilShadowVolumesForParts(&position, model, ((void *)(((uintptr_t)(character->shadowMode == 5)))), character);
        return;
    }
    shadow = ((Mt5Object *)(character->shadowObject));
    opacity = -1.0f;
    if (character->shadowMode == 1)
        opacity = 1.0f;
    else if (character->shadowMode == 6)
        opacity = 0.5f;
    else if (character->shadowMode == 7)
        shadow = model;
    DrawProjectedMotionShadow(&position, model, shadow, character, height, opacity);
}

#endif
#endif
