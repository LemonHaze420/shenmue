#include "s1/player_control_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/motion_update_dc.h"
#include "s1/task/cach_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/film_dc.h"
#include "s1/task/mmtk_dc.h"
#include "s1/task/moves_state_retail_dc.h"
#include "s1/task/paus_dc.h"
#include "s1/task/ppad_dc.h"
#include "s1/task/save_retail_dc.h"
#include "s1/task/scen/flags_retail_dc.h"
#include "s1/task/scen/retail_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/task/time_dc.h"
#include "s1/task/tmex_dc.h"
#include "s1/ui_state_retail_dc.h"

void navEndTMEXTransition(PlayerControlWork *control) {
    MotionInformationWork *motion;
    ryoBlockControl();
    g_tmexValHigh = 1;
    motion = g_playerMotion;
    if (motion->secondaryAnimId == kWatchMotionAnimation) {
        if (g_tmex_val == 13)
            MOTN_RequestSecondaryMotionStop(motion);
        else
            MOTN_ClearSecondaryMotion(motion);
    }
    SetScenarioFlagOrStat(12, 800, 0);
    SetScenarioFlagOrStat(12, 0xc2, 0);
    g_tmex_val = 0;
    g_TMEX_Flag = 5;
}

int32_t TMEX_IsNightTime() {
    int32_t hour;
    GameDateTime date;
    shenGetCurrentDateTime(&date);
    hour = ((int8_t)(date.hours));
    return hour < 18 && hour > 5 ? 0 : 1;
}

void ProcessTMEXState(PlayerControlWork *control) {
    MotionInformationWork *const motion = g_playerMotion;
    if (g_TMEX_Flag == 3 || g_TMEX_Flag == 5 || !g_tmex_val)
        return;
    if (MAPCTRL_HasPendingModuleTransition() || SAVE_GetDisplayModuleState())
        return;
    PAUS_SetFreeState();
    if (CPCT_IsSearchOrInteractionInputActive()) {
        if (!((uint8_t)(UI_GetInputMode()))) {
            shenRefreshUI();
            UI_ResetConversationDetailsState();
        }
        CPCT_FilterPlayerInput(2);
        PPAD_RequestSetup();
        if (g_tmex_val != 7) {
            if (camCtrlGetState() > 0) {
                g_tmex_val = 14;
            } else {
                if (g_TMEX_Flag == 2)
                    shenExecuteAICACommand(0x20bab, 0, 0);
                g_tmex_val = 7;
            }
        }
    } else if (TMEX_GetPresentationState()) {
        if (!g_TMEX_Flag) {
            TMEXUtilities(3);
        } else {
            if (g_TMEX_Flag != 1 && g_TMEX_Flag != 2)
                goto advance;
            if (g_tmex_val == 2) {
                if (g_TMEX_Flag == 2)
                    shenExecuteAICACommand(0x20bab, 0, 0);
                g_tmex_val = 9;
                ryoBlockControl();
            }
            if (motion->secondaryAnimId == kWatchMotionAnimation) {
                if (g_tmex_val == 13)
                    MOTN_RequestSecondaryMotionStop(motion);
                else
                    MOTN_ClearSecondaryMotion(motion);
            }
        }
    } else if (!((uint8_t)(UI_GetInputMode()))) {
        shenRefreshUI();
        UI_ResetConversationDetailsState();
        if (g_tmex_val == 2 && g_TMEX_Flag == 2)
            shenExecuteAICACommand(0x20bab, 0, 0);
        g_tmex_val = 8;
    } else if (control->blockedCanControl == 1 && ((uint8_t)(GetNotebookHelpOverrideActive()))) {
        CloseNotebook();
        UI_SICNClearAll();
        if (g_tmex_val == 2 && g_TMEX_Flag == 2)
            shenExecuteAICACommand(0x20bab, 0, 0);
        g_tmex_val = 10;
    } else if (UI_ICMCIsOpen()) {
        CPCT_FilterPlayerInput(2);
        PPAD_RequestSetup();
        if (g_tmex_val == 2 && g_TMEX_Flag == 2)
            shenExecuteAICACommand(0x20bab, 0, 0);
        g_tmex_val = 7;
    } else if (control->blockedCanControl == 1 && PADC_IsEntryCaptured(MAPCTRL_GetPadCaptureEntry()) && !SCNF_GetConversationBusyFlags()) {
        if (g_tmex_val == 2 || g_tmex_val == 3 || g_tmex_val == 4 || g_tmex_val == 7 || g_tmex_val == 14) {
            if (!GetScenarioFlagOrStat(11, 0xc2)) {
                const MapControlData *const map = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
                if (FILM_IsUncovered(map->filmTask)) {
                    if (control->controlGate >= 0) {
                        if (g_TMEX_Flag == 2 && g_tmex_val != 3 && g_tmex_val != 7 && ((int32_t)(g_tmexRequestFrames)) < 360)
                            shenExecuteAICACommand(0x20bab, 0, 0);
                        ryoRequestNewMode(1);
                        ryoBlockControl();
                        g_tmex_val = 5;
                    }
                    goto route;
                }
            }
            CPCT_FilterPlayerInput(2);
            PPAD_RequestSetup();
        }
    } else if (g_tmex_val == 2 && !control->blockedCanControl && g_tmexValHigh) {
        g_tmex_val = 15;
    } else if ((g_TMEX_Flag == 2 || g_TMEX_Flag == 1) && g_tmex_val == 2) {
        if (g_TMEX_Flag == 2 && SCNF_HasConversationRequest()) {
            shenExecuteAICACommand(0x20bab, 0, 0);
            g_tmex_val = 3;
        } else {
            g_tmex_val = 4;
        }
    }

route:
    if (!g_TMEX_Flag) {
        switch (g_tmex_val) {
        case 0:
        case 1:
            break;
        case 5:
            if (!(g_pControlPadController ? g_pControlPadController->modeState != 0 : 0))
                navEndTMEXTransition(control);
            break;
        case 7:
        case 14:
            if (control->blockedCanControl == 1 && PADC_IsEntryCaptured(MAPCTRL_GetPadCaptureEntry()) && CAME_GetAuthorGameState() != 9 &&
                ((int32_t)(g_tmexAuthorFrames)) >= 25)
                navEndTMEXTransition(control);
            break;
        case 8:
            if (control->blockedCanControl == 1)
                navEndTMEXTransition(control);
            break;
        case 10:
            if (PADC_IsEntryCaptured(MAPCTRL_GetPadCaptureEntry()))
                navEndTMEXTransition(control);
            break;
        case 15:
            navEndTMEXTransition(control);
            break;
        default:
            if (control->blockedCanControl == 1 && PADC_IsEntryCaptured(MAPCTRL_GetPadCaptureEntry()) && !CAME_GetAuthorGameState() &&
                !SCNF_GetConversationBusyFlags())
                navEndTMEXTransition(control);
            break;
        }
    } else if (g_TMEX_Flag == 1 || g_TMEX_Flag == 2) {
        const MapControlData *map;
        if ((g_tmex_val == 5 && !navIsSpecialControlActive() && ((int32_t)(g_tmexRequestFrames)) >= 25) ||
            ((g_tmex_val == 7 || g_tmex_val == 14) && control->blockedCanControl == 1 && PADC_IsEntryCaptured(MAPCTRL_GetPadCaptureEntry()) &&
             CAME_GetAuthorGameState() != 9 && ((int32_t)(g_tmexAuthorFrames)) >= 25) ||
            (g_tmex_val == 6 && (map = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask))), FILM_IsUncovered(map->filmTask)) &&
             !motion->secondaryAnimId) ||
            g_tmex_val == 15) {
            g_tmexTransitionFrames = 1;
            if (motion->secondaryAnimId)
                g_tmex_val = 11;
            else
                g_tmex_val = MOTN_TryPlaySecondaryMotion(motion, kWatchMotionAnimation, 1, 0.0f, 0) ? 6 : 11;
        } else if ((g_tmex_val == 10 && PADC_IsEntryCaptured(MAPCTRL_GetPadCaptureEntry())) ||
                   (g_tmex_val == 8 && control->blockedCanControl == 1 && PADC_IsEntryCaptured(MAPCTRL_GetPadCaptureEntry())) ||
                   (g_tmex_val == 11 && ((float)(((int32_t)(g_tmexTransitionFrames)))) > 60.0f) ||
                   (g_tmex_val == 9 && ((int32_t)(g_tmexRequestFrames)) >= 60) ||
                   (g_tmex_val == 6 && (motion->secondaryFrameTimer > 35.0f || ((int32_t)(g_tmexTransitionFrames)) > 85)) || g_tmex_val == 12) {
            if (g_tmex_val != 12) {
                if (g_tmex_val != 9)
                    EnqueueTMEX();
                g_tmex_val = 12;
            }
            if (TMEX_IsNightTime()) {
                if (((int32_t)(g_TMEX_CurrentMode)) > 68)
                    navEndTMEXTransition(control);
                else if (((int32_t)(g_TMEX_CurrentMode)) > 42)
                    TMEX_SetDateWindowVisible(1);
            } else if (((int32_t)(g_TMEX_CurrentMode)) > 42) {
                navEndTMEXTransition(control);
            }
        }
    }

advance:
    if (((int32_t)(g_tmexTransitionFrames)) > 0)
        ++g_tmexTransitionFrames;
    ++g_tmexRequestFrames;
    if (((int32_t)(g_TMEX_CurrentMode)) > 0 && TMEX_GetPresentationState())
        ++g_TMEX_CurrentMode;
    if (!CAME_GetAuthorGameState())
        ++g_tmexAuthorFrames;
    else
        g_tmexAuthorFrames = 0;
}

#endif
