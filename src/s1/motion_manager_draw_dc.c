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

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
#define MOTM_CHARACTER_MODEL(owner, member) ((Mt5Object *)*(void *const *)((const SHEN_BYTE *)(owner) + offsetof(Character, member)))
#endif

#if !defined(SHENMUE_S1_SHC) || !defined(SHENMUE_TARGET_S1_DC_JP)
#include "s1/motion_manager_figure_dc.inc"
#endif

#if SHENMUE_IS_S1
#if defined(SHENMUE_S1_SHC)
void MOTM_DrawShadow(register Character *character) {
    register Mt5Object *model;
#else
void MOTM_DrawShadow(Character *character) {
    Mt5Object *model;
#endif
    register float height;
    const MotionInformationWork *motion;
    Vector3 position;
    Vector3 offset;
    Vector3 scale;
    Vector3i rotation;
#if defined(SHENMUE_S1_SHC)
    Vector3i *angles;
    BuiltInModel *shadow;
    Mt5Object *projectedModel;
    int32_t tilt;
#else
    BuiltInModel *shadow;
#endif
    if (!g_framePresentationPermission)
        return;
#if defined(SHENMUE_S1_SHC)
    model = MOTM_CHARACTER_MODEL(character, model);
#else
    model = ((Mt5Object *)(character->model));
#endif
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
#if defined(SHENMUE_S1_SHC)
    angles = &rotation;
    tilt = 0;
#endif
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
#if defined(SHENMUE_S1_SHC)
        angles->z = tilt;
        angles->x = tilt;
        angles->y = CHAR_GetLocalYaw(character) + CHAR_GetShadowYaw(character);
        DrawProjectedBuiltInShadow(&position, angles, &scale, shadow, character, height, -1.0f);
#else
        rotation.z = 0;
        rotation.x = 0;
        rotation.y = CHAR_GetLocalYaw(character) + CHAR_GetShadowYaw(character);
        DrawProjectedBuiltInShadow(&position, &rotation, &scale, shadow, character, height, -1.0f);
#endif
        break;
    case 9:
        shadow = GetBuiltInModel(5);
        CHAR_GetShadowPosition(character, &offset);
        CHAR_GetShadowScale(character, &scale);
        position.x += offset.x;
        position.y += offset.y;
        position.z += offset.z;
#if defined(SHENMUE_S1_SHC)
        angles->z = tilt;
        angles->x = tilt;
        angles->y = CHAR_GetLocalYaw(character) + CHAR_GetShadowYaw(character);
        DrawProjectedBuiltInShadow(&position, angles, &scale, shadow, character, height, 1.0f);
#else
        rotation.z = 0;
        rotation.x = 0;
        rotation.y = CHAR_GetLocalYaw(character) + CHAR_GetShadowYaw(character);
        DrawProjectedBuiltInShadow(&position, &rotation, &scale, shadow, character, height, 1.0f);
#endif
        break;
    case 3:
        shadow = GetBuiltInModel(4);
        CHAR_GetShadowPosition(character, &offset);
        CHAR_GetShadowScale(character, &scale);
        position.x += offset.x;
        position.y += offset.y;
        position.z += offset.z;
#if defined(SHENMUE_S1_SHC)
        angles->z = tilt;
        angles->x = tilt;
        angles->y = CHAR_GetLocalYaw(character) + CHAR_GetShadowYaw(character);
        DrawProjectedBuiltInShadow(&position, angles, &scale, shadow, character, height, -1.0f);
#else
        rotation.z = 0;
        rotation.x = 0;
        rotation.y = CHAR_GetLocalYaw(character) + CHAR_GetShadowYaw(character);
        DrawProjectedBuiltInShadow(&position, &rotation, &scale, shadow, character, height, -1.0f);
#endif
        break;
    case 1:
#if defined(SHENMUE_S1_SHC)
        projectedModel = MOTM_CHARACTER_MODEL(character, shadowModel);
        DrawProjectedMotionShadow(&position, model, projectedModel, character, height, 1.0f);
#else
        DrawProjectedMotionShadow(&position, model, ((Mt5Object *)(character->shadowModel)), character, height, 1.0f);
#endif
        break;
    case 10:
#if defined(SHENMUE_S1_SHC)
        projectedModel = MOTM_CHARACTER_MODEL(character, shadowModel);
        DrawProjectedMotionShadow(&position, model, projectedModel, character, height, -1.0f);
#else
        DrawProjectedMotionShadow(&position, model, ((Mt5Object *)(character->shadowModel)), character, height, -1.0f);
#endif
        break;
    case 4:
        UpdateStencilShadowVolumesForParts(&position, model, ((void *)(0)), character);
        break;
    case 5:
        UpdateStencilShadowVolumesForParts(&position, model, ((void *)(1)), character);
        break;
    case 6:
#if defined(SHENMUE_S1_SHC)
        projectedModel = MOTM_CHARACTER_MODEL(character, shadowModel);
        DrawProjectedMotionShadow(&position, model, projectedModel, character, height, 0.5f);
#else
        DrawProjectedMotionShadow(&position, model, ((Mt5Object *)(character->shadowModel)), character, height, 0.5f);
#endif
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
#if defined(SHENMUE_S1_SHC)
        projectedModel = MOTM_CHARACTER_MODEL(character, shadowModel);
        DrawProjectedMotionShadow(&position, model, projectedModel, character, height, -1.0f);
#else
        DrawProjectedMotionShadow(&position, model, ((Mt5Object *)(character->shadowModel)), character, height, -1.0f);
#endif
        break;
    }
}

#if defined(SHENMUE_S1_SHC)
#undef MOTM_CHARACTER_MODEL

MotionInformationWork *MOTN_getMOTM(Character *character) {
    MotionManagerWork *const manager = ((MotionManagerWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_MOTM))));
    return manager ? &manager->motion : nullptr;
}
#endif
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
