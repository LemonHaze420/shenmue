#include "shenmue_dc.h"
#define ENUM_VALUE(type, name) type##_##name
#include "s1/task/tmex_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "platform/dc/matrix_dc.h"
#include "platform/dc/ninja_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/initialization_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/player_control_dc.h"
#include "s1/render_callbacks_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/char_retail_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/paus_dc.h"
#include "s1/task/scen/flags_retail_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/task/time_dc.h"
#include "s1/ui_state_retail_dc.h"
#include <mathf.h>
#include "s1/task/scen/scen_dc.h"

uint8_t g_tmex_val = 0;
uint32_t g_TMEX_CurrentMode = 0;
uint8_t g_TMEX_Flag = 5;
uint32_t g_tmexRequestFrames = 0;
uint32_t g_tmexTransitionFrames = 0;
uint32_t g_tmexAuthorFrames = 0;
struct TMEXWork g_tmexWork;

void shenRefreshUI();

void Script_TMEXUtilities(ScenarioContext *context, void *params) {
    uint32_t result;
    result = 0;
    switch (((const TMEXUtilitiesParameters *)(*(&params)))->operation) {
    case 0:
        result = TMEXUtilities(((const TMEXUtilitiesParameters *)(*(&params)))->mode);
        break;
    case 1:
        result = ((uint32_t)(TMEX_GetResult()));
        break;
    }
    SCEN_WriteAccumulatorWord(*(&context), result);
}

void EnqueueTMEX() {
    struct TMEXWork *const work = &g_tmexWork;
    if (!work->task && shenGetPlayerGameState()) {
        work->task = HLib_EnqueueTaskWithoutParameter(((TaskCallback)(TMEX_Callback)), 12, 0);
        work->suppressKeepOrRevertPrompt = 1;
        work->phase = ENUM_VALUE(TMEXLifecycleState, Starting);
        work->presentationState = 1;
        work->displayFlag = 1;
    }
}

void DestroyTMEX() {
    struct TMEXWork *const work = &g_tmexWork;
    Task *const task = work->task;
    if (task) {
        HLib_DestroyTask(task);
        work->task = nullptr;
        TMEX_ClosePresentation();
        work->displayFlag = 0;
        work->suppressKeepOrRevertPrompt = 0;
    }
}

int32_t TMEX_GetPresentationState() {
    return ((int8_t)(g_tmexWork.presentationState));
}

int32_t TMEX_Callback(TaskData *unused0) {
    struct TMEXWork *work;
    const uint16_t held = ((uint16_t)(UI_GetCachedInput(0)));
    uint16_t pressed = ((uint16_t)(UI_GetCachedInput(1)));
    int32_t result = 0;
    uint32_t paused;
    if (TMEX_IsTimedModeActive())
        pressed &= 0xfdff;
    paused = g_pauseActiveState & 2U;
    if (!paused) {
        work = &g_tmexWork;
        switch (work->phase) {
        case ENUM_VALUE(TMEXLifecycleState, Inactive):
            work->phase = ENUM_VALUE(TMEXLifecycleState, Starting);
            work->presentationState = 1;
            break;
        case ENUM_VALUE(TMEXLifecycleState, Starting): {
            KMUINT32 total;
            KMUINT32 largest;
            kmGetFreeTextureMem(&total, &largest);
            if (!TMEX_LoadModel()) {
                work->phase = ENUM_VALUE(TMEXLifecycleState, DestroyRequested);
                break;
            }
            if (!TMEX_Process()) {
                work->phase = ENUM_VALUE(TMEXLifecycleState, DestroyRequested);
                break;
            }
            work->savedSicnTaskActive = UI_SICNQuery(2);
            work->savedUiState = UI_SICNQuery(0);
            work->savedCurrentSicn = UI_SICNQuery(1);
            work->savedDefaultHelpTokenID = ((uint8_t)(UI_GetDefaultHelp(1)));
            work->savedDButtonID = ((uint8_t)(UI_GetDefaultHelp(0)));
            UI_SetDefaultHelp(0x18, 0);
            if (work->savedSicnTaskActive)
                SICN_SetUiStateBits(3, 1);
            else
                EnqueueSICN(3, 1);
            work->phase = ENUM_VALUE(TMEXLifecycleState, Active);
            if (!work->displayFlag)
                SOND_ExecuteAICACommand(0x400ab, 0, 0);
            break;
        }
        case ENUM_VALUE(TMEXLifecycleState, Active):
            if (!paused) {
                Mt5Object *minute;
                Mt5Object *hour;
                Mt5Object *date;
                if (pressed & 0x200U) {
                    work->phase = ENUM_VALUE(TMEXLifecycleState, DestroyRequested);
                    break;
                }
                minute = shenGetNodeByChildIdx(work->model, 151);
                hour = shenGetNodeByChildIdx(work->model, 150);
                hour->rotation.y = ((uint16_t)(-g_currentDateTime.hours * 0x1555 - g_currentDateTime.minutes * 0x5b - g_currentDateTime.seconds));
                minute->rotation.y = ((uint16_t)(-g_currentDateTime.minutes * 0x444 - g_currentDateTime.seconds * 18));
                date = shenGetNodeByChildIdx(work->model, 162);
                if (work->forceShowWatchNode162 || (held & 0x400U)) {
                    Vector3 *const scale = &date->scale;
                    scale->z = 1.0f;
                    scale->y = 1.0f;
                    scale->x = 1.0f;
                    date->position.y = 0.0f;
                } else {
                    Vector3 *const scale = &date->scale;
                    scale->z = 0.0f;
                    scale->y = 0.0f;
                    scale->x = 0.0f;
                    date->position.y = -0.001f;
                }
                if (held & 0xc000U) {
                    Mt5Object *const auxiliaryMinute = shenGetNodeByChildIdx(work->model, 152);
                    Mt5Object *const auxiliaryHour = shenGetNodeByChildIdx(work->model, 153);
                    auxiliaryMinute->rotation.y = -(work->auxiliaryMinute * 0x444);
                    auxiliaryHour->rotation.y = -(work->auxiliaryHour * 0x1555) - work->auxiliaryMinute * 0x5b;
                }
            }
            break;
        case ENUM_VALUE(TMEXLifecycleState, DestroyRequested):
            TMEX_ClosePresentation();
            result = 1;
            work->displayFlag = 0;
            break;
        }
    }
    SubmitRenderCallback(TMEX_Draw, nullptr);
    return result;
}

void TMEX_SetDateWindowVisible(int32_t visible) {
    struct TMEXWork *const work = &g_tmexWork;
    work->forceShowWatchNode162 = visible ? 1 : 0;
}

void TMEX_Reset() {
    struct TMEXWork *const work = &g_tmexWork;
    work->phase = ENUM_VALUE(TMEXLifecycleState, Inactive);
    work->rotation.x = 0;
    work->rotation.y = 0;
    work->rotation.z = 0;
    work->position.x = 0.0f;
    work->position.y = 0.0f;
    work->position.z = 0.0f;
    work->auxiliaryMinute = 0;
    work->auxiliaryHour = 0;
    work->task = nullptr;
    work->displayFlag = 0;
    work->presentationState = 0;
    work->forceShowWatchNode162 = 0;
    work->model = nullptr;
    work->owner = nullptr;
}

int32_t TMEX_LoadModel() {
    int16_t nodes[5] = {150, 151, 162, 152, 153};
    int32_t index;
    struct TMEXWork *work;
    void *const data = ReadFile("model/item", "YKBT2U2G.MT5", SHEN_NAME_VALUE(WATCH_MODEL_DATA));
    if (!data)
        return 0;
    work = &g_tmexWork;
    work->owner = PAKF_ReadStandalone(((PakChunkHeader *)(data)));
    if (!work->owner) {
        HLib_FreeTaskDataDefault(((TaskData *)(data)));
        return 0;
    }
    work->model = ((Mt5Object *)(work->owner->model));
    for (index = 0; index < 5; ++index) {
        if (!shenGetNodeByChildIdx(work->model, nodes[index]))
            return 0;
    }
    return 1;
}

bool TMEX_Process() {
    Mt5Object *hour;
    Mt5Object *auxiliaryHour;
    Mt5Object *auxiliaryMinute;
    Mt5Object *minute;
    Vector3 upper;
    Vector3 eye;
    Vector3 target;
    Vector3 position;
    int32_t yaw;
    Mt5Object *date;
    struct TMEXWork *work;
    Character *const player = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo;
    if (!player)
        return false;
    work = &g_tmexWork;
    work->savedMotionVisible = CHAR_HasMotionFlags(player, 3);
    work->savedShadowVisible = CHAR_IsShadowVisible(player);
    CHAR_SetMotionFlags(player, 3, 0);
    CHAR_SetShadowVisible(player, 0);
    hour = shenGetNodeByChildIdx(work->model, 150);
    minute = shenGetNodeByChildIdx(work->model, 151);
    date = shenGetNodeByChildIdx(work->model, 162);
    auxiliaryMinute = shenGetNodeByChildIdx(work->model, 152);
    auxiliaryHour = shenGetNodeByChildIdx(work->model, 153);
    CAME_GetEyePosition(&work->savedEye);
    CAME_GetTargetPosition(&work->savedTarget);
    work->savedBaseFieldOfView = CAME_GetBaseFieldOfView();
    work->savedFieldOfView = CAME_GetFieldOfView();
    work->savedPendingState = CAME_GetPendingGameState();
    if (work->savedPendingState)
        work->savedAuthorState = 0;
    else
        work->savedAuthorState = CAME_GetAuthorGameState();
    {
        Vector3 *const scale = &date->scale;
        scale->z = 0.0f;
        scale->y = 0.0f;
        scale->x = 0.0f;
    }
    date->position.y = -0.001f;
    CHAR_GetPosition(player, &position);
    mtwkGetCharaBonePosition(player, 47, &eye);
    eye.y += 0.12f;
    eye.x = position.x;
    eye.z = position.z;
    ApplyPendingGameState(0);
    SetNewAuthorGameState(9);
    CAME_SetEyePosition(&eye);
    yaw = -charaGetWorldYaw(player);
    mtwkGetCharaBonePosition(player, 1, &upper);
    work->position.y = upper.y;
    work->position.x = SHEN_FMA(0.19999999f, CalculateFixedSine(((uint32_t)(yaw))), position.x);
    work->position.z = position.z - CalculateFixedCosine(((uint32_t)(yaw))) * 0.19999999f;
    work->rotation.x = 0;
    work->rotation.y = -yaw;
    work->rotation.z = 0;
    hour->rotation.y = ((uint16_t)(-g_currentDateTime.hours * 0x1555 - g_currentDateTime.minutes * 0x5b - g_currentDateTime.seconds));
    minute->rotation.y = ((uint16_t)(-g_currentDateTime.minutes * 0x444 - g_currentDateTime.seconds * 18));
    auxiliaryMinute->rotation.y = -(work->auxiliaryMinute * 0x444);
    auxiliaryHour->rotation.y = -(work->auxiliaryHour * 0x1555) - work->auxiliaryMinute * 0x5b;
    work->model->rotation.y = 0x8000;
    target = work->position;
    CAME_SetTargetPosition(&target);
    CAME_SetFieldOfView(0x4fa);
    return true;
}
#elif SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/file_loader_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/ui_inventory_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/paus_dc.h"
#include "s1/task/time_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include <sg_xpt.h>
#include "platform/dc/ninja_dc.h"
#include <mathf.h>

WatchExaminationWork g_watchExaminationWork = SHEN_ZERO;

void TMEX_Reset() {
    WatchExaminationWork *work = &(g_watchExaminationWork);
    work->phase = ENUM_VALUE(TMEXLifecycleState, Inactive);
    work->rotation.y = 0;
    work->rotation.z = 0;
    work->position.z = 0.0f;
    work->rotation.x = 0;
    work->auxiliaryMinute = 0;
    work->auxiliaryHour = 0;
    work->model = nullptr;
    work->owner = nullptr;
    work->position.x = work->position.z;
    work->position.y = work->position.z;
}

int32_t TMEX_LoadModel() {
    Vector3 playerPosition;
    Vector3 eye;
    int32_t yaw;
    Vector3 upper;
    Vector3 target;
    WatchExaminationWork *work = &(g_watchExaminationWork);
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    Character *const player = control->ryo;
    void *data;
    Mt5Object *hour;
    Mt5Object *minute;
    Mt5Object *date;
    Mt5Object *auxiliaryMinute;
    Mt5Object *auxiliaryHour;
    if (!player)
        return 0;
    data = ReadFile("model/item", "YKBT2U2G.MT5", SHEN_NAME4('W', 'A', 'T', 'C'));
    if (!data)
        return 0;
    work->owner = PAKF_ReadStandalone(((PakChunkHeader *)(data)));
    if (!work->owner)
        return 0;
    work->model = ((Mt5Object *)(work->owner->model));
    hour = shenGetNodeByChildIdx(work->model, 150);
    minute = shenGetNodeByChildIdx(work->model, 151);
    date = shenGetNodeByChildIdx(work->model, 162);
    auxiliaryMinute = shenGetNodeByChildIdx(work->model, 152);
    auxiliaryHour = shenGetNodeByChildIdx(work->model, 153);
    date->scale.z = 0.0f;
    date->scale.y = 0.0f;
    date->scale.x = 0.0f;
    date->position.y = -0.001f;

    CHAR_GetPosition(player, &playerPosition);

    MOTM_GetWorldNodePosition(player, 47, &eye);
    eye.y += 0.12f;
    eye.x = playerPosition.x;
    eye.z = playerPosition.z;
    CAME_SetEyePosition(&eye);
    yaw = ReturnCurrentFixed16Angle();

    MOTM_GetWorldNodePosition(player, 1, &upper);
    work->position.y = upper.y;
    work->position.x = SHEN_FMA(0.19999999f, CalculateFixedSine(((uint32_t)(yaw))), playerPosition.x);
    work->position.z = playerPosition.z - CalculateFixedCosine(((uint32_t)(yaw))) * 0.19999999f;
    work->rotation.x = 0;
    work->rotation.y = -yaw;
    work->rotation.z = 0;
    hour->rotation.y = ((uint16_t)(-((int32_t)(((int8_t)(g_currentDateTime.hours)))) * 0x1555 - ((int32_t)(((int8_t)(g_currentDateTime.minutes)))) * 0x5b -
        ((int8_t)(g_currentDateTime.seconds))));
    minute->rotation.y = ((uint16_t)(-((int32_t)(((int8_t)(g_currentDateTime.minutes)))) * 0x444 - ((int32_t)(((int8_t)(g_currentDateTime.seconds)))) * 14));
    auxiliaryMinute->rotation.y = -work->auxiliaryMinute * 0x444;
    auxiliaryHour->rotation.y = -work->auxiliaryHour * 0x1555 - work->auxiliaryMinute * 0x5b;
    work->model->rotation.y = 0x8000;
    target = work->position;
    CAME_SetTargetPosition(&target);
    return 1;
}
#endif

void TMEX_FreeModel() {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    struct TMEXWork *const work = &g_tmexWork;
    PackModel *const owner = work->owner;
    if (owner)
        PAKF_ReleaseCharacterModel(owner);
#elif SHENMUE_IS_DC && SHENMUE_IS_DEMO
    WatchExaminationWork *work = &(g_watchExaminationWork);
    PAKF_ReleaseCharacterModel(work->owner);
#endif
    work->rotation.x = 0;
    work->rotation.y = 0;
    work->rotation.z = 0;
    work->position.x = 0.0f;
    work->position.y = 0.0f;
    work->position.z = 0.0f;
    work->model = nullptr;
    work->owner = nullptr;
}

#if SHENMUE_IS_DC && SHENMUE_IS_S1
void TMEX_Draw(void *unused0) {
    struct TMEXWork *work;
    if (!g_framePresentationPermission)
        return;
    work = &g_tmexWork;
    if (!work->model)
        return;
    Matrix4x4_Push(nullptr);
    PushGraphicsWorkspace();
    Matrix4x4_preTranslate(work->position.x, work->position.y, work->position.z);
    Matrix4x4_RotateAroundY_Wrapper(work->rotation.y);
    MT5_DrawOrdinaryOpaque(work->model);
    Matrix4x4_Pop(1);
    PopGraphicsWorkspace();
}

void TMEX_ClosePresentation() {
    struct TMEXWork *const work = &g_tmexWork;
    if (work->owner) {
        Character *player;
        TMEX_FreeModel();
        CAME_SetTargetPosition(&work->savedTarget);
        CAME_SetEyePosition(&work->savedEye);
        CAME_SetFieldOfView(work->savedFieldOfView);
        CAME_SetBaseFieldOfView(work->savedBaseFieldOfView);
        SetNewAuthorGameState(work->savedAuthorState);
        ApplyPendingGameState(work->savedPendingState);
        player = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo;
        if (player) {
            CHAR_SetMotionFlags(player, 3, work->savedMotionVisible);
            CHAR_SetShadowVisible(player, work->savedShadowVisible);
        }
        UI_SetDefaultHelp(((int8_t)(work->savedDefaultHelpTokenID)), work->savedDButtonID);
        if (work->savedSicnTaskActive)
            SICN_SetUiStateBits(work->savedUiState, work->savedCurrentSicn);
        else
            UI_SICNClearAll();
    }
    work->presentationState = 0;
    work->forceShowWatchNode162 = 0;
    work->phase = ENUM_VALUE(TMEXLifecycleState, Inactive);
}

void TMEX_ForceClosePresentation() {
    struct TMEXWork *const work = &g_tmexWork;
    if (work->model) {
        Task *const task = work->task;
        if (task) {
            HLib_DestroyTask(task);
            work->task = nullptr;
        }
        work->phase = ENUM_VALUE(TMEXLifecycleState, DestroyRequested);
        TMEX_Callback(nullptr);
        work->displayFlag = 0;
    }
    work->phase = ENUM_VALUE(TMEXLifecycleState, Inactive);
}

uint32_t TMEXUtilities(uint32_t mode) {
    if (mode == 3 || mode == 4) {
        if (mode == 4)
            PAUS_SetFreeState();
        DestroyTMEX();
        shenRefreshUI();
        UI_ResetConversationDetailsState();
        shenExecuteAICACommand(0x30bab, 0, 0);
        SetScenarioFlagOrStat(12, 800, 0);
        SetScenarioFlagOrStat(12, 0xc2, 0);
        g_TMEX_Flag = 5;
        g_tmex_val = mode == 4 ? 1 : 0;
        g_TMEX_CurrentMode = 0;
        g_tmexValHigh = 0;
        return 1;
    }
    if (g_TMEX_Flag != 5 || (g_tmex_val != 0 && g_tmex_val != 1))
        return 0;
    SetScenarioFlagOrStat(12, 800, 1);
    g_TMEX_Flag = ((uint8_t)(mode));
    g_tmex_val = 2;
    g_tmexRequestFrames = 0;
    g_tmexTransitionFrames = 0;
    g_TMEX_CurrentMode = mode ? 1 : 0;
    g_tmexAuthorFrames = 0;
    CPCT_FilterPlayerInput(1);
    ProcessTMEXState(g_pControlPadController);
    return 1;
}

int32_t TMEX_GetResult() {
    return ((int8_t)(g_tmex_val));
}

bool TMEX_IsTimedModeActive() {
    return ((int32_t)(g_TMEX_CurrentMode)) > 0;
}

#elif SHENMUE_IS_DC && SHENMUE_IS_DEMO
void TMEX_Draw() {
    const WatchExaminationWork *work = &(g_watchExaminationWork);
    if (!work->model)
        return;
    Matrix4x4_Push(nullptr);
    PushGraphicsWorkspace();
    Matrix4x4_preTranslate(work->position.x, work->position.y, work->position.z);
    Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(work->rotation.y)));
    MT5_DrawOpaque(work->model, 1.0f);
    Matrix4x4_Pop(1);
    PopGraphicsWorkspace();
}

int32_t TMEX_Update() {
    WatchExaminationWork *work = &(g_watchExaminationWork);
    const uint16_t held = g_iconInputCache[0];
    const uint16_t pressed = g_iconInputCache[1];
    int32_t result = 0;
    switch (work->phase) {
    case ENUM_VALUE(TMEXLifecycleState, Inactive): {
        const MapControlData *control;
        work->phase = ENUM_VALUE(TMEXLifecycleState, Starting);
        UI_SetDefaultHelp(26, 0);
        CAME_GetEyePosition(&work->savedEye);
        CAME_GetTargetPosition(&work->savedTarget);
        work->savedBaseFieldOfView = CAME_GetBaseFieldOfView();
        work->savedFieldOfView = CAME_GetFieldOfView();
        work->savedPendingState = CAME_GetPendingGameState();
        work->savedAuthorState = work->savedPendingState ? 0 : CAME_GetAuthorGameState();
        ApplyPendingGameState(0);
        SetNewAuthorGameState(9);
        control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        if (control->ryo) {
            work->savedMotionVisible = CHAR_HasMotionFlags(control->ryo, 3);
            work->savedShadowVisible = CHAR_IsShadowVisible(control->ryo);
            CHAR_SetMotionFlags(control->ryo, 3, 0);
            CHAR_SetShadowVisible(control->ryo, 0);
        }
        UI_SICNSetState(3, 1);
        break;
    }
    case ENUM_VALUE(TMEXLifecycleState, Starting): {
        KMUINT32 total;
        KMUINT32 largest;
        kmGetFreeTextureMem(&total, &largest);
        if (largest < 0x28000U) {
            work->phase = ENUM_VALUE(TMEXLifecycleState, DestroyRequested);
        } else if (TMEX_LoadModel()) {
            work->phase = ENUM_VALUE(TMEXLifecycleState, Loaded);
            CAME_SetFieldOfView(0x4fa);
        } else {
            work->phase = ENUM_VALUE(TMEXLifecycleState, DestroyRequested);
        }
        break;
    }
    case ENUM_VALUE(TMEXLifecycleState, Loaded):
        work->phase = ENUM_VALUE(TMEXLifecycleState, Presenting);
        break;
    case ENUM_VALUE(TMEXLifecycleState, Presenting):
        work->phase = ENUM_VALUE(TMEXLifecycleState, Active);
        break;
    case ENUM_VALUE(TMEXLifecycleState, Active):
        if (!(g_pauseActiveState & 2U)) {
            if (pressed & 0x200U) {
                TMEX_FreeModel();
                work->phase = ENUM_VALUE(TMEXLifecycleState, DestroyRequested);
            } else {
                Mt5Object *const minute = shenGetNodeByChildIdx(work->model, 151);
                Mt5Object *const hour = shenGetNodeByChildIdx(work->model, 150);
                Mt5Object *date;
                hour->rotation.y = ((uint16_t)(-((int32_t)(((int8_t)(g_currentDateTime.hours)))) * 0x1555 -
                    ((int32_t)(((int8_t)(g_currentDateTime.minutes)))) * 0x5b - ((int8_t)(g_currentDateTime.seconds))));
                minute->rotation.y =
                    ((uint16_t)(-((int32_t)(((int8_t)(g_currentDateTime.minutes)))) * 0x444 - ((int32_t)(((int8_t)(g_currentDateTime.seconds)))) * 14));
                date = shenGetNodeByChildIdx(work->model, 162);
                if (held & 0x400U) {
                    date->scale.z = 1.0f;
                    date->scale.y = 1.0f;
                    date->scale.x = 1.0f;
                    date->position.y = 0.0f;
                } else {
                    date->scale.z = 0.0f;
                    date->scale.y = 0.0f;
                    date->scale.x = 0.0f;
                    date->position.y = -0.001f;
                }
                if (held & 0xc000U) {
                    Mt5Object *const auxiliaryMinute = shenGetNodeByChildIdx(work->model, 152);
                    Mt5Object *const auxiliaryHour = shenGetNodeByChildIdx(work->model, 153);
                    auxiliaryMinute->rotation.y = -work->auxiliaryMinute * 0x444;
                    auxiliaryHour->rotation.y = -work->auxiliaryHour * 0x1555 - work->auxiliaryMinute * 0x5b;
                }
            }
        }
        break;
    case ENUM_VALUE(TMEXLifecycleState, Closing):
        work->phase = ENUM_VALUE(TMEXLifecycleState, DestroyRequested);
        break;
    case ENUM_VALUE(TMEXLifecycleState, DestroyRequested): {
        const MapControlData *control;
        CAME_SetTargetPosition(&work->savedTarget);
        CAME_SetEyePosition(&work->savedEye);
        CAME_SetFieldOfView(work->savedFieldOfView);
        CAME_SetBaseFieldOfView(work->savedBaseFieldOfView);
        SetNewAuthorGameState(work->savedAuthorState);
        ApplyPendingGameState(work->savedPendingState);
        work->phase = ENUM_VALUE(TMEXLifecycleState, Inactive);
        control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        if (control->ryo) {
            CHAR_SetMotionFlags(control->ryo, 3, work->savedMotionVisible);
            CHAR_SetShadowVisible(control->ryo, work->savedShadowVisible);
        }
        UI_SetDefaultHelp(18, 0);
        UI_SICNSetState(15, 1);
        result = 1;
        break;
    }
    }
    if (work->phase == ENUM_VALUE(TMEXLifecycleState, Presenting) || work->phase == ENUM_VALUE(TMEXLifecycleState, Active))
        TMEX_Draw();
    return result;
}
#endif

