#include "shenmue_dc.h"
#include "s1/task/lamp_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/file_loader_dc.h"
#include "s1/lighting_dc.h"
#include "s1/model_loader_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include <mathf.h>
#include <string.h>

void LAMP_DrawTask(TaskData *data) {
    LampDrawTaskData *const work = ((LampDrawTaskData *)(data));
    Matrix4x4_Push(nullptr);
    LoadMatrix(&work->transform);
    MT5_DrawTransparent(work->model, work->opacity);
    Matrix4x4_Pop(1);
#if SHENMUE_IS_S1
    work->opacity += work->opacityStep;
#else
    work->opacity -= 0.037499998f;
#endif
    if (!(work->opacity > 0.0f))
        HLib_DestroyCurrentTask();
}

void LAMP_Callback(Character *character, void *payload) {
    LampWork *const work = ((LampWork *)(payload));
    if (work->enabled) {
        Task *const task = HLib_EnqueueTaskWithParameter(LAMP_DrawTask, 12, 0, sizeof(LampDrawTaskData));
        if (task) {
#if SHENMUE_IS_S1
CharacterNode *node;
#endif
#if SHENMUE_IS_S1
#else
CharacterNodePrefix *node;
#endif
#if SHENMUE_IS_S1
#else
const Vector3i *rotation;
#endif
#if SHENMUE_IS_S1
            Vector3i *rotation;
#endif
            const Vector3 *position;
            LampDrawTaskData *const draw = ((LampDrawTaskData *)(HLib_GetTaskDataForTask(task)));
#if SHENMUE_IS_S1
            draw->opacity = SHEN_FMA(0.001953125f, ((float)(work->intensity)), 0.25f);
            draw->opacityStep = -0.037499998f;
#else
            draw->opacity = 0.5f;
#endif
            draw->model = ((Mt5Object *)(work->model->model));
#if SHENMUE_IS_S1
            node = CHAR_GetTransformNode(character);
            position = &(node->position);
            rotation = &(node->rotation);
#else
            node = CHAR_GetTransformNode(character);
            position = &(node->localPosition);
            rotation = &(node->localRotation);
#endif
            Matrix4x4_Push(nullptr);
            njUnitMatrix(nullptr);
#if SHENMUE_IS_S1
            if (node->child)
                TransformCharacterHierarchyZYX(node->child);
#else
            if (node->transformLink)
                TransformCharacterHierarchyZYX(node->transformLink);
#endif
            njTranslate(nullptr, position->x, position->y, position->z);
            if (rotation->z)
                njRotateZ(nullptr, rotation->z);
            if (rotation->y)
                njRotateY(nullptr, rotation->y);
            if (rotation->x)
                njRotateX(nullptr, rotation->x);
            GetMatrix(&draw->transform);
            if (work->light != 33) {
                Vector3 position;
                njTranslate(nullptr, 0.0f, 0.5f, 1.2f);

                GetTranslation(&position);
                SetLightDirectionVectorByIndex(work->light, &position);
                lightSetSlotEnabled(work->light, 1);
            }
            LoadMatrix(g_matrixStack.top.stack - 1);
            Matrix4x4_Multiply(&draw->transform);
            GetMatrix(&draw->transform);
            Matrix4x4_Pop(1);
        }
    } else if (work->light != 33) {
        lightSetSlotEnabled(work->light, 0);
    }
}

void LAMP_Cleanup(Character *unused0, void *payload) {
    LampWork *work;
#if MATCHING
    *(&work) = ((LampWork *)(payload));
#else
    work = ((LampWork *)(payload));
#endif
    lightSetSlotEnabled(work->light, 0);
    PAKF_ReleaseCharacterModel(work->model);
}

void LAMP_SetEnabled(Character *character, int32_t enabled) {
    LampWork *const work = ((LampWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_LAMP))));
    if (work)
        work->enabled = enabled;
}

void LAMP_Initialize(Character *character) {
    LampWork *const work = ((LampWork *)(AllocateHeapMemoryMODL(character, SHEN_NAME_VALUE(COMPONENT_LAMP), sizeof(LampWork), LAMP_Callback)));
    PakChunkHeader *data;
    memset(work, 0, sizeof(*work));
    data = ((PakChunkHeader *)(ReadFile("model/object", "TALS500G.MT5", SHEN_NAME_VALUE(COMPONENT_LAMP))));
    work->model = PAKF_ReadStandalone(data);
#if SHENMUE_IS_S1
    work->intensity = 128;
#endif
    if (g_lightStateMode == 1) {
        work->light = 33;
    } else {
        const Vector4 colour = {1.0f, 1.0f, 0.0f, 0.0f};
        work->light = 29;
        lightResetSlotToDefaults(29);
        SetLightBaseType(work->light, 3);
        SetRGBStruct(work->light, &colour);
        SetLightFalloffRangeByIndex(work->light, 1.4f);
        lightSetSlotEnabled(work->light, 0);
    }
    SetHeapMemoryFreeCallback(character, SHEN_NAME_VALUE(COMPONENT_LAMP), LAMP_Cleanup);
}

#if SHENMUE_IS_S1

void LAMP_SetIntensity(Character *character, int32_t intensity) {
    LampWork *const work = ((LampWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_LAMP))));
    if (work && intensity >= 0 && intensity <= 256)
        work->intensity = intensity;
}
#endif

#endif
