#include "s1/task/compass_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/film_dc.h"
#include "s1/task/paus_dc.h"
#include "s1/task/scen/scen_dc.h"

Task *Compass_Init(int16_t queue) {
    Task *const task = HLib_EnqueueTaskWithParameter(Compass_Callback, queue, 2, sizeof(CompassWork));
    CompassWork *const work = ((CompassWork *)(HLib_GetTaskDataForTask(task)));
    work->yaw = ((int32_t)(MAPCTRL_GetDirection()));
    work->retained10 = 0.0f;
    HLib_DelayTask(task, 0);
    work->enabled = 0;
    work->transitionDirection = 1;
    work->offset = kCompassMaximumOffset;
    work->model = nullptr;
    work->modelPinned = 0;
    return task;
}

void Compass_LoadModel(CompassWork *work) {
    if (!work->model)
        work->model = PAKF_LoadCharacterModel("MODEL/OBJECT", "COMPASS.MT5");
}

void Compass_ReleaseModel(CompassWork *work) {
    if (work->model) {
        PAKF_ReleaseCharacterModel(work->model);
        work->model = nullptr;
    }
}

void Compass_Enable() {
    const MapControlData *const map = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    CompassWork *const work = ((CompassWork *)(HLib_GetTaskDataForTask(map->effectTask)));
    if (!work->enabled) {
        Compass_LoadModel(work);
        {
const MapControlData *const current = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        SetMainCallbackToInitForCleanup(current->effectTask);
        work->enabled = 1;
    
}
}
}

void Compass_Disable() {
    const MapControlData *const map = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    CompassWork *const work = ((CompassWork *)(HLib_GetTaskDataForTask(map->effectTask)));
    if (work->enabled) {
        if (!work->modelPinned)
            Compass_ReleaseModel(work);
        {
const MapControlData *const current = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        HLib_DelayTask(current->effectTask, 0);
        work->enabled = 0;
    
}
}
}

int32_t Compass_IsEnabled() {
    const MapControlData *const map = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    const CompassWork *const work = ((const CompassWork *)(HLib_GetTaskDataForTask(map->effectTask)));
    return work->enabled ? 1 : 0;
}

void Compass_PinModel(int32_t pinned) {
    const MapControlData *const map = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    CompassWork *const work = ((CompassWork *)(HLib_GetTaskDataForTask(map->effectTask)));
    if (pinned) {
        Compass_LoadModel(work);
        work->modelPinned = 1;
    } else {
        Compass_ReleaseModel(work);
        work->modelPinned = 0;
    }
}

int32_t SCNF_AllowsCompassTransition() {
    const ScenRuntimeObject *const object = g_scenarioFunctionWork->activeObject;
    return object && object->runtimeState != 2 && object->runtimeState != 3 ? 0 : 1;
}

int32_t Compass_CheckTransition() {
    if (SCNC_GetCurrentActionType())
        return 0;
    {
const MapControlData *const map = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    if (((int32_t)(FILM_GetExtent(map->filmTask))))
        return 0;
    return SCNF_AllowsCompassTransition() ? 1 : 0;

}
}

void Compass_Draw(CompassWork *work) {
    Matrix4x4 transform;
    float scale;
    Vector3 position = {0};
    position.x = 0.648f + work->offset;
    position.y = -0.413f;
    position.z = -1.39f;
    Matrix4x4_Push(nullptr);
    njUnitMatrix(nullptr);
    njTranslate(nullptr, position.x, position.y, position.z);
    njRotateZ(nullptr, 0x425);
    njRotateX(nullptr, 0x3ae);

    GetMatrix(&transform);
    Matrix4x4_Pop(1);
    Matrix4x4_Push(nullptr);
    njUnitMatrix(nullptr);
    Matrix4x4_Multiply(&transform);
    scale = 0.11f;
    njScale(nullptr, scale, scale, scale);
    {
Mt5Object *const model = ((Mt5Object *)(work->model->model));
    DrawBuiltInModel(model->mesh);
    njRotateY(nullptr, ((int16_t)(work->yaw)) + 0xef70);
    DrawBuiltInModel(model->child->mesh);
    Matrix4x4_Pop(1);

}
}

void Compass_Callback(TaskData *data) {
    uint32_t yaw;
    CompassWork *const work = ((CompassWork *)(data));
    if (!Compass_IsEnabled()) {
        const MapControlData *const map = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        HLib_DelayTask(map->effectTask, 0);
    }
    if (work->transitionDirection) {
        if (!Compass_CheckTransition())
            work->transitionDirection = 0;
    } else if (work->offset == kCompassMaximumOffset) {
        if (Compass_CheckTransition())
            work->transitionDirection = 1;
    }
    Compass_Draw(work);
    if (PAUS_GetMenuPauseState())
        return;
    yaw = ((uint32_t)(ReturnCurrentFixed16Angle())) + MAPCTRL_GetDirection();
    work->yaw = ((int16_t)(yaw));
    if (work->transitionDirection) {
        work->offset -= kCompassOffsetStep;
        if (work->offset < 0.0f)
            work->offset = 0.0f;
    } else {
        work->offset += kCompassOffsetStep;
        if (!(kCompassMaximumOffset > work->offset))
            work->offset = kCompassMaximumOffset;
    }
}

#endif
