#include "shenmue_dc.h"
#define SHENMUE_FIGP_OWNER
#include "s1/fight_pose_dc.h"
#undef SHENMUE_FIGP_OWNER

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/motion_events_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/paus_dc.h"
#include "s1/task/scen/arguments_dc.h"
#include "s1/task/scen/scen_dc.h"
#if SHENMUE_IS_S1
#include "s1/task/pack_retail_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/vfma_base_dc.h"
#include "s1/initialization_dc.h"
#include "s1/lighting_dc.h"
#include <stdio.h>
#include <string.h>
#endif
#include <mathf.h>

#if SHENMUE_IS_S1
int32_t g_fightMotionBlurEnabled = 1;
#endif

void FIGP_SetDefaultTrail(Character *character) {
    FightPoseWork *work;
    if ((work = ((FightPoseWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_FIGP))))) != nullptr) {
        work->cacheColumns = 5;
        work->cacheRows = 2;
    }
}

#if SHENMUE_IS_S1
void FIGP_SetMode(Character *character, uint8_t mode) {
    FightPoseWork *work;
    if ((work = ((FightPoseWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_FIGP))))) != nullptr)
        work->mode = mode;
}
#endif

void FIGP_SetCacheDimensions(Character *character, uint8_t columns, uint8_t rows) {
    FightPoseWork *work;
    if ((work = ((FightPoseWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_FIGP))))) != nullptr) {
        work->cacheColumns = columns;
        work->cacheRows = rows;
    }
}

#if SHENMUE_IS_S1
void FIGP_LoadBlurModel(Character *character, const char *filename) {
    FightPoseWork *work;
    if ((work = (FightPoseWork *)GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_FIGP))))
        LoadFightPoseBlurModel(work, filename);
}
#endif

#if SHENMUE_IS_DEMO
void FIGP_UpdateFromMotion(Character *character, MotionInformationPrefix *motion) {
#else
void FIGP_UpdateFromMotion(Character *character, MotionInformationWork *motion) {
#endif
    const SHEN_BYTE *event;
    uint8_t mode;
    FightPoseWork *work;
    if (!(work = ((FightPoseWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_FIGP))))))
        return;
#if SHENMUE_IS_DEMO
    event =
        MOTN_FindFrameEvent(24, motion->currentAnimationId, motion->cameraPresetMetric, motion->cameraPresetMetric + motion->playbackRate, 1);
#else
    event = MOTN_FindFrameEvent(24, motion->currentAnimId, motion->frameTimer, motion->frameTimer + motion->playbackRate, 1);
#endif
    if (!event)
        return;
    mode = ((uint8_t)(event[3]));
    if (motion->motionFlags & 0x80U) {
        switch (mode) {
        case 4:
            mode = 5;
            break;
        case 5:
            mode = 4;
            break;
        case 6:
            mode = 7;
            break;
        case 7:
            mode = 6;
            break;
        }
    }
    if (mode) {
        work->cacheColumns = ((uint8_t)(event[4]));
        work->cacheRows = ((uint8_t)(event[5]));
    }
    work->mode = mode;
}

#if SHENMUE_IS_S1
void FIGP_DrawMotionBlur(Character *character) {
    FightPoseWork *work;
    Mt5Object *model;
    MotionInformationWork *motion;
    const VFMAData *fight;
    int32_t count;
    int32_t rows;
    uint8_t part;
    uint8_t frame;
    int32_t previousDrawMode;
    int32_t savedLightMode;
    work = ((FightPoseWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_FIGP))));
    work->figurePoseCallback(character);
    model = work->model;
    if (!model)
        return;
    motion = MOTN_getMOTM(character);
    if (!motion)
        return;
    if (!work->mode) {
        work->previousMode = work->mode;
        return;
    }
    if (((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo == character && !g_fightMotionBlurEnabled)
        return;
    if (work->cacheColumns > 8)
        work->cacheColumns = 8;
    if (work->cacheRows > 4)
        work->cacheRows = 4;
    rows = work->cacheRows;
    count = (uint8_t)((rows + 1) * (work->cacheColumns + 1));
    if (!work->previousMode) {
        for (part = 0; part < 15; ++part) {
            MotionNodeRuntime *const node = MOTN_FindNode(kFightBlurMotionNodes[part], ((MotionNodeRuntime *)(motion->previousNodes)));
            if (node) {
                for (frame = 0; frame < count; ++frame)
                    memcpy(&work->history[frame][part], node->transform, sizeof(Matrix4x4));
            }
        }
    }
    work->previousMode = work->mode;
    if (!PAUS_GetMenuPauseState()) {
        const float weightScale = (float)(int8_t)(rows + 1);
        const uint16_t samples = rows + 1;
        for (part = 0; part < 15; ++part) {
            uint8_t column;
            MotionNodeRuntime *const node = MOTN_FindNode(kFightBlurMotionNodes[part], ((MotionNodeRuntime *)(motion->previousNodes)));
            if (!node)
                continue;
            for (column = work->cacheColumns + 1; column > 1; --column)
                memcpy(&work->history[column * samples - 1][part], &work->history[(column - 1) * samples - 1][part], sizeof(Matrix4x4));
            memcpy(&work->history[rows][part], node->transform, sizeof(Matrix4x4));
            for (column = 0; column < (uint8_t)(work->cacheColumns + 1); ++column) {
                uint8_t sample;
                const float *first = column ? (const float *)&work->history[column * samples - 1][part] : (const float *)node->transform;
                const float *next = (const float *)&work->history[(column + 1) * samples - 1][part];
                const uint16_t base = samples * column;
                for (sample = 0; sample < rows; ++sample) {
                    uint8_t i;
                    float *output = (float *)&work->history[sample + base][part];
                    const float weight = ((float)(int8_t)(rows - sample)) / weightScale;
                    for (i = 0; i < 16; ++i)
                        output[i] = SHEN_FMA(weight, first[i] - next[i], next[i]);
                }
            }
        }
    }
    if (!g_framePresentationPermission)
        return;
    if (((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo == character) {
        previousDrawMode = SetCharacterDrawMode(0, 1);
        SetCharacterDrawMode(0, previousDrawMode);
    } else {
        previousDrawMode = SetCharacterDrawMode(1, 1);
        SetCharacterDrawMode(1, previousDrawMode);
    }
    fight = (const VFMAData *)VFMA_GetActiveTaskData();
    if (fight && fight->battleType == 6)
        previousDrawMode = 0;
    if (!previousDrawMode) {
        savedLightMode = LGHT_GetMode();
        SetLightProcessingMode(1);
        UpdateEffectLightsForCamera();
    }
    for (frame = 1; frame < count; ++frame) {
        for (part = 0; part < 15; ++part) {
            Mt5Object *const node = shenGetNodeByChildIdx(model, kFightBlurModelNodes[part]);
            if (node)
                node->transform = &work->history[frame][part];
        }
        if (work->mode == 8) {
            Mt5Object *node = shenGetNodeByChildIdx(model, 5);
            if (node)
                node = shenGetNodeByChildIdx(model, 5);
            FIGP_DrawSelectedSubtree(node, -1);
            node = shenGetNodeByChildIdx(model, 10);
            if (node)
                node = shenGetNodeByChildIdx(model, 10);
            FIGP_DrawSelectedSubtree(node, -1);
        } else {
            Mt5Object *const node = shenGetNodeByChildIdx(model, kFightBlurSubtrees[work->mode].root);
            if (node)
                FIGP_DrawSelectedSubtree(node, kFightBlurSubtrees[work->mode].excluded);
        }
    }
    if (!previousDrawMode) {
        SetLightProcessingMode(savedLightMode);
        UpdateEffectLightsForCamera();
    }
}
#else
void FIGP_DrawMotionBlur(Character *character) {
    FightPoseWork *work;
    MotionInformationPrefix *motion;
    Mt5Object *model;
    uint8_t frame;
    int32_t samples;
    uint8_t count;
    enum { parts = 55 };
    work = ((FightPoseWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_FIGP))));
    work->figurePoseCallback(character);
    model = work->model;
    if (!model)
        return;
    motion = MOTN_getMOTM(character);
    if (!motion)
        return;
    if (!work->mode) {
        work->previousMode = work->mode;
        return;
    }
    if (work->cacheColumns > 8)
        work->cacheColumns = 8;
    if (work->cacheRows > 4)
        work->cacheRows = 4;
    samples = work->cacheRows + 1;
    count = ((uint8_t)(samples * (work->cacheColumns + 1)));
    if (!work->previousMode) {
        uint8_t part;
        for (part = 0; part < parts; ++part) {
            MotionNodeRuntime *const node = MOTN_FindNode(kFightBlurMotionNodes[part], ((MotionNodeRuntime *)(motion->previousNodes)));
            if (node) {
                uint8_t frame;
                for (frame = 0; frame < count; ++frame)
                    work->history[frame][part] = *node->transform;
            }
        }
    }
    work->previousMode = work->mode;
    if (!PAUS_GetMenuPauseState()) {
        uint8_t part;
        for (part = 0; part < parts; ++part) {
            uint8_t column;
            MotionNodeRuntime *const node = MOTN_FindNode(kFightBlurMotionNodes[part], ((MotionNodeRuntime *)(motion->previousNodes)));
            if (!node)
                continue;
            for (column = work->cacheColumns + 1; column > 1; --column)
                work->history[column * samples - 1][part] = work->history[(column - 1) * samples - 1][part];
            work->history[work->cacheRows][part] = *node->transform;
            for (column = 0; column < work->cacheColumns + 1; ++column) {
                uint8_t sample;
                const Matrix4x4 *first = column ? &(work->history[column * samples - 1][part]) : &(*node->transform);
                const Matrix4x4 *next = &(work->history[(column + 1) * samples - 1][part]);
                for (sample = 0; sample < work->cacheRows; ++sample) {
                    int32_t row;
                    Matrix4x4 *output = &(work->history[column * samples + sample][part]);
                    const float weight = ((float)(((int8_t)(work->cacheRows - sample)))) / ((float)(samples));
                    for (row = 0; row < 4; ++row) {
                        int32_t axis;
                        for (axis = 0; axis < 4; ++axis)
                            (&output->rows[row].x)[axis] = SHEN_FMA(weight, (&first->rows[row].x)[axis] - (&next->rows[row].x)[axis], (&next->rows[row].x)[axis]);
                    }
                }
            }
        }
    }
    for (frame = 1; frame < count; ++frame) {
        uint8_t part;
        for (part = 0; part < parts; ++part) {
            Mt5Object *const node = shenGetNodeByChildIdx(model, part);
            if (!node)
                continue;
            if (kFightBlurMotionNodes[part] == -1) {
                Matrix4x4_Push(nullptr);
                LoadMatrix(&work->history[frame - 1][part]);
                njTranslate(nullptr, node->position.x, node->position.y, node->position.z);
                GetMatrix(&work->history[frame][part]);
                Matrix4x4_Pop(1);
            }
            node->transform = &work->history[frame][part];
        }
        if (work->mode == 8) {
            Mt5Object *node = shenGetNodeByChildIdx(model, 5);
            if (node)
                node = shenGetNodeByChildIdx(model, 5);
            FIGP_DrawSelectedSubtree(node, -1);
            node = shenGetNodeByChildIdx(model, 10);
            if (node)
                node = shenGetNodeByChildIdx(model, 10);
            FIGP_DrawSelectedSubtree(node, -1);
        } else {
            Mt5Object *const node = shenGetNodeByChildIdx(model, kFightBlurSubtrees[work->mode].root);
            if (node)
                FIGP_DrawSelectedSubtree(node, kFightBlurSubtrees[work->mode].excluded);
        }
    }
}
#endif

void Script_GetDataFromFightProgram(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    Character *character;
    character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(rawParams)));
#if !SHENMUE_IS_S1
    if (character)
#endif
        FIGP_SetMode(character, ((uint8_t)(*((const uint32_t *)((const uint32_t *)(rawParams) + 1)))));
#endif
}

void Script_SetFightProgramStateBytes(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    const uint32_t *const params = ((const uint32_t *)(rawParams));
    Character *const character = SCEN_FindCharacterByFunctionId(context, params[0]);
#if SHENMUE_IS_S1
    FIGP_SetCacheDimensions(character, ((uint8_t)(params[1])), ((uint8_t)(params[2])));
#else
    if (character)
        FIGP_SetCacheDimensions(character, ((uint8_t)(params[1])), ((uint8_t)(params[2])));
#endif
#endif
}

#if SHENMUE_IS_S1
void Script_GetBlurModel(ScenarioContext *context, void *params) {
    Character *const character = SCEN_FindCharacterByFunctionId(context, *((const uint32_t *)(params)));
    FIGP_LoadBlurModel(character, *((const char **)((const uint32_t *)(params) + 1)));
}
#endif

#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)) && !(SHENMUE_IS_DEMO)
const int32_t kFightBlurModelNodes[15] = {1, 3, 5, 6, 8, 10, 11, 13, 14, 16, 17, 18, 21, 22, 23};
#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const FightBlurSubtree kFightBlurSubtrees[9] = {{0, 0}, {1, -1}, {1, 14}, {14, -1}, {5, -1}, {10, -1}, {16, -1}, {21, -1}, {1, 14}};
#endif
