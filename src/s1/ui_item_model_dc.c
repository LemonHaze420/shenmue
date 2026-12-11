#include "s1/ui_item_menu_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/lighting_dc.h"
#include "s1/reference_board_dc.h"
#include "s1/task/came_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"

void UI_AimItemPreviewLight(const Vector3 *position, uint32_t light) {
    Vector3 target;
    Vector3 eye;
    Vector3 direction;
    GetLightDirection(light, &g_refBoardSavedDirection);
    GetLightColour(light, &g_refBoardSavedColour);
    target = *position;

    CAME_GetEyePosition(&eye);
    {
    direction.x = target.x - eye.x;
    direction.y = target.y - eye.y;
    direction.z = target.z - eye.z;
}
    Vector3_NormalizeInPlace(&(direction));
    SetEffectTransformByIndex(light, &direction);
    SetRGBStruct(light, &g_refBoardDefaultColour);
    UpdateEffectLightsForCamera();
}

void UI_DrawItemPreviewModel(ItemPreviewDraw *object) {
    Matrix4x4_Push(nullptr);
    PushGraphicsWorkspace();
    Matrix4x4_preTranslate(object->position.x, object->position.y, object->position.z);
    Matrix4x4_RotateAroundZ_Wrapper(((uint16_t)(object->rotation.z)));
    Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(object->rotation.y)));
    Matrix4x4_RotateAroundX_Wrapper(((uint16_t)(object->rotation.x)));
    Matrix4x4_Scale(object->scale, object->scale, object->scale);
    MT5_DrawOpaque(object->model, 1.0f);
    Matrix4x4_Pop(1);
    PopGraphicsWorkspace();
    DrawMiddleOfScreenStretchedAdjusted(0x76000000U, -0.5f);
}

void UI_DrawItemPreview(void *data) {
    Vector4 savedColour;
    int32_t previousMode;
    ItemPreviewDraw *const object = ((ItemPreviewDraw *)(data));
    savedColour = g_refBoardDefaultColour;
    {
    g_refBoardDefaultColour.x = 2.0f;
    g_refBoardDefaultColour.y = 2.0f;
    g_refBoardDefaultColour.z = 2.0f;
    g_refBoardDefaultColour.w = 2.0f;
}
    previousMode = LGHT_GetMode();
    if (previousMode != 2)
        SetLightProcessingMode(2);
    if (!GetLightEnabled(31)) {
        lightResetSlotToDefaults(31);
        SetLightBaseType(31, 2);
        lightSetSlotEnabled(31, 1);
        UI_AimItemPreviewLight(&object->position, 31);
        UI_DrawItemPreviewModel(object);
        lightSetSlotEnabled(31, 0);
        REFB_RestoreLight(31);
    } else {
        UI_DrawItemPreviewModel(object);
    }
    if (previousMode != 2)
        SetLightProcessingMode(previousMode);
    g_refBoardDefaultColour = savedColour;
}

#endif
