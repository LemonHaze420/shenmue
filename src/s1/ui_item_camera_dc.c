#include "shenmue_dc.h"
#include "s1/ui_item_menu_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/player_control_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/ctrl_dc.h"
#include <mathf.h>
#if SHENMUE_IS_S1
#include "s1/task/srch_dc.h"
#endif

IconCameraTransition g_iconCameraTransition = SHEN_ZERO;

void UI_BeginIconCameraTransition(IconCameraTransition *work) {
#if SHENMUE_IS_S1
    Character *ryo;
    int32_t yaw;
#else
    MapControlData *control;
#endif
    Vector3 position;
#if SHENMUE_IS_S1
    ryo = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo;
    if (!ryo)
        return;
#endif
    work->frames = 8;
    work->frame = 0;
    work->mode = 2;
    CAME_GetEyePosition(&work->savedEye);
    CAME_GetTargetPosition(&work->savedTarget);
#if SHENMUE_IS_S1
    g_iconCameraTransition.savedAlpha = ryo->renderOpacity;
    work->eye.x = work->savedEye.x;
    work->eye.y = work->savedEye.y;
    work->eye.z = work->savedEye.z;
    work->target.x = work->savedTarget.x;
    work->target.y = work->savedTarget.y;
    work->target.z = work->savedTarget.z;
    yaw = -charaGetWorldYaw(ryo);
#else
    control = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    work->savedAlpha = control->ryo->renderOpacity;
    work->eye = work->savedEye;
    work->target = work->savedTarget;
    {
const int32_t yaw = -CHAR_GetLocalYaw(control->ryo);
#endif

#if SHENMUE_IS_S1
    CHAR_GetPosition(ryo, &position);
#else
    navGetPlayerPosition(&position);
#endif
    position.y += 1.6f;
    work->targetEye.x = position.x;
    work->targetEye.y = position.y;
    work->targetEye.z = position.z;
    work->targetTarget.x = position.x;
    work->targetTarget.y = position.y;
    work->targetTarget.z = position.z;
#if SHENMUE_IS_S1
    work->targetTarget.x += 0.19999999f * CalculateFixedSine(yaw);
#else
    work->targetTarget.x = SHEN_FMA(0.19999999f, CalculateFixedSine(yaw), work->targetTarget.x);
#endif
    work->targetTarget.z += -(0.19999999f * CalculateFixedCosine(yaw));
    work->eyeStep.x = (work->targetEye.x - work->eye.x) / ((float)(work->frames));
    work->eyeStep.y = (work->targetEye.y - work->eye.y) / ((float)(work->frames));
    work->eyeStep.z = (work->targetEye.z - work->eye.z) / ((float)(work->frames));
    work->targetStep.x = (work->targetTarget.x - work->target.x) / ((float)(work->frames));
    work->targetStep.y = (work->targetTarget.y - work->target.y) / ((float)(work->frames));
    work->targetStep.z = (work->targetTarget.z - work->target.z) / ((float)(work->frames));
    CAME_SetEyePosition(&work->eye);
    CAME_SetTargetPosition(&work->target);
    work->alpha = work->savedAlpha;
    work->alphaStep = -(work->alpha / ((float)(work->frames / 2)) * 1.0f);
#if SHENMUE_IS_S1
    ryo->renderOpacity = work->alpha;
#else
    control->ryo->renderOpacity = work->alpha;
#endif

#if SHENMUE_IS_S1
#else
}
#endif
}

void UI_RestoreIconCameraTransition(IconCameraTransition *work) {
#if SHENMUE_IS_S1
    Character *const ryo = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo;
    if (!ryo)
        return;
#endif
    work->frames = 8;
    work->frame = 0;
    work->mode = 3;
    work->targetEye.x = work->savedEye.x;
    work->targetEye.y = work->savedEye.y;
    work->targetEye.z = work->savedEye.z;
    work->targetTarget.x = work->savedTarget.x;
    work->targetTarget.y = work->savedTarget.y;
    work->targetTarget.z = work->savedTarget.z;
    work->eyeStep.x = (work->targetEye.x - work->eye.x) / ((float)(work->frames));
    work->eyeStep.y = (work->targetEye.y - work->eye.y) / ((float)(work->frames));
    work->eyeStep.z = (work->targetEye.z - work->eye.z) / ((float)(work->frames));
    work->targetStep.x = (work->targetTarget.x - work->target.x) / ((float)(work->frames));
    work->targetStep.y = (work->targetTarget.y - work->target.y) / ((float)(work->frames));
    work->targetStep.z = (work->targetTarget.z - work->target.z) / ((float)(work->frames));
    CAME_SetEyePosition(&work->eye);
    CAME_SetTargetPosition(&work->target);
#if SHENMUE_IS_S1
    g_iconCameraTransition.alphaStep = work->savedAlpha / ((float)(work->frames / 2));
    *((float *)(((uintptr_t)(ryo)) + offsetof(Character, renderOpacity))) = work->alpha;
#else
    g_iconCameraTransition.alphaStep = work->savedAlpha / ((float)(work->frames / 2));
    *((float *)(((uintptr_t)(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo)) + offsetof(Character, renderOpacity))) = work->alpha;
#endif
}

uint8_t UI_UpdateIconCameraTransition(IconCameraTransition *work) {
    uint8_t finished;
#if SHENMUE_IS_S1
    Character *const ryo = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo;
    if (!ryo || SRCH_ExecuteCommand(3) >= 0)
        return 1;
#else
    MapControlData *control;
#endif
    finished = 0;
    if (++work->frame > work->frames) {
#if SHENMUE_IS_S1
        work->eye.x = work->targetEye.x;
        work->eye.y = work->targetEye.y;
        work->eye.z = work->targetEye.z;
        work->target.x = work->targetTarget.x;
        work->target.y = work->targetTarget.y;
        work->target.z = work->targetTarget.z;
#else
        work->eye = work->targetEye;
        work->target = work->targetTarget;
#endif
        finished = 1;
        work->alpha = work->mode ? 0.0f : work->savedAlpha;
    } else {
        if (work->mode == 2) {
#if SHENMUE_IS_S1
            int32_t yaw;
#endif
            Vector3 position;
            int16_t frames;
            float divisor;
#if SHENMUE_IS_S1
            yaw = -charaGetWorldYaw(ryo);
#else
            MapControlData *const control = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
            const int32_t yaw = -CHAR_GetLocalYaw(control->ryo);
#endif

#if SHENMUE_IS_S1
            CHAR_GetPosition(ryo, &position);
#else
            navGetPlayerPosition(&position);
#endif
            position.y += 1.6f;
            work->targetEye.x = position.x;
            work->targetEye.y = position.y;
            work->targetEye.z = position.z;
            work->targetTarget.x = position.x;
            work->targetTarget.y = position.y;
            work->targetTarget.z = position.z;
#if SHENMUE_IS_S1
            work->targetTarget.x += 0.19999999f * CalculateFixedSine(yaw);
#else
            work->targetTarget.x = SHEN_FMA(0.19999999f, CalculateFixedSine(yaw), work->targetTarget.x);
#endif
            work->targetTarget.z += -(0.19999999f * CalculateFixedCosine(yaw));
            frames = ((int16_t)(((int16_t)(work->frames)) - ((int16_t)(work->frame))));
            if (frames <= 0)
                frames = 1;
            divisor = ((float)(frames));
            work->eyeStep.x = (work->targetEye.x - work->eye.x) / divisor;
            work->eyeStep.y = (work->targetEye.y - work->eye.y) / divisor;
            work->eyeStep.z = (work->targetEye.z - work->eye.z) / divisor;
            work->targetStep.x = (work->targetTarget.x - work->target.x) / divisor;
            work->targetStep.y = (work->targetTarget.y - work->target.y) / divisor;
            work->targetStep.z = (work->targetTarget.z - work->target.z) / divisor;
        }
        work->eye.x += work->eyeStep.x;
        work->eye.y += work->eyeStep.y;
        work->eye.z += work->eyeStep.z;
        work->target.x += work->targetStep.x;
        work->target.y += work->targetStep.y;
        work->target.z += work->targetStep.z;
        work->alpha += work->alphaStep;
        if (work->alpha < 0.0f)
            work->alpha = 0.0f;
        else if (work->alpha > 1.0f)
            work->alpha = 1.0f;
    }
    CAME_SetEyePosition(&work->eye);
    CAME_SetTargetPosition(&work->target);
#if SHENMUE_IS_S1
    ryo->renderOpacity = work->alpha;
#else
    control = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    control->ryo->renderOpacity = work->alpha;
#endif
    return finished;
}

#endif
