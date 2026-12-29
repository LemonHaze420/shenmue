#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/mmtk_dc.h"
#include "s1/lighting_dc.h"
#include "s1/initialization_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/reference_board_dc.h"
#include "s1/screen_space_dc.h"
#include "s1/task/came_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"

#define UIINV_MATRIX(name) Matrix4x4_##name

void UI_AimObjectLight(UIDrawObject *object, uint32_t light) {
    Vector3 eye;
    Vector3 position;
    GetLightDirection(light, &g_refBoardSavedDirection);
    GetLightColour(light, &g_refBoardSavedColour);
    position.x = object->position.x;
    position.y = object->position.y;
    position.z = object->position.z;

    CAME_GetEyePosition(&eye);
    REFB_AimOrbitLight(&position, &eye, object->lightYaw, light);
    SetRGBStruct(light, &g_refBoardDefaultColour);
    UpdateEffectLightsForCamera();
}

void UI_DrawObjectModel(UIDrawObject *object) {
    Matrix4x4_Push(nullptr);
    PushGraphicsWorkspace();
    UIINV_MATRIX(preTranslate)(object->position.x, object->position.y, object->position.z);
    UIINV_MATRIX(RotateAroundZ_Wrapper)(object->rotation.z);
    UIINV_MATRIX(RotateAroundY_Wrapper)(object->rotation.y);
    UIINV_MATRIX(RotateAroundX_Wrapper)(object->rotation.x);
    UIINV_MATRIX(Scale)(object->scale, object->scale, object->scale);
    SetModelScale(object->scale);
    MT5_DrawAnimatedSingleOpaque(object->model);
    SetModelScale(1.0f);
    UIINV_MATRIX(Pop)(1);
    PopGraphicsWorkspace();
    DrawMiddleOfScreenStretchedAdjusted(0x76000000U, -0.5f);
}

void DrawObjectForUI(void *data) {
    Vector4 savedColour;
    int32_t mode;
    UIDrawObject *object;
    if (!g_framePresentationPermission)
        return;
    object = ((UIDrawObject *)(data));
    savedColour = g_refBoardDefaultColour;
    g_refBoardDefaultColour = object->lightColour;
    mode = LGHT_GetMode();
    if (mode == 1)
        SetLightProcessingMode(2);
    if (!GetLightEnabled(31)) {
        lightResetSlotToDefaults(31);
        SetLightBaseType(31, 2);
        lightSetSlotEnabled(31, 1);
        UI_AimObjectLight(object, 31);
        UI_DrawObjectModel(object);
        lightSetSlotEnabled(31, 0);
        REFB_RestoreLight(31);
    } else {
        UI_DrawObjectModel(object);
    }
    if (mode == 1)
        SetLightProcessingMode(mode);
    g_refBoardDefaultColour = savedColour;
}

#endif
