#include "shenmue_dc.h"
#include "s1/task/srch_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/input_dc.h"
#include "s1/player_control_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/scen/retail_dc.h"
#include "s1/task/scnt_dc.h"
#include "s1/task/padc_dc.h"
#include "s1/task/scen/flags_retail_dc.h"
#include "s1/ui_state_retail_dc.h"

uint32_t g_searchLockOnFlags = 0;
const SearchEntry *g_searchEntries = nullptr;
int32_t g_searchCandidateYawConeWidth = 0;
float g_maxCharacterSearchExtent = 0.0f;
float g_fallbackSearchExtent = 0.0f;
float g_searchTargetDistance = 0.0f;
int32_t g_searchPendingExplicitMapInfoId = 0;
int32_t g_searchCameraTransitionActive = 0;
float g_searchAccumulatedOffset = 0.0f;
SearchFocusAction *g_searchFocusedAction = nullptr;
int32_t g_searchCurrentIdentifier = -1;
int32_t g_searchEntrySelectorFilter = -1;
int32_t g_searchFocusPhase = 0;
int16_t g_searchFocusHoldFrames = 0;
int16_t g_searchFocusStickX = 0;
int16_t g_searchFocusStickY = 0;
int16_t g_searchFocusTrigger = 0;
Vector3 g_searchFocusReferencePosition = SHEN_ZERO;
Vector3 g_searchFocusEye = SHEN_ZERO;
Vector3 g_searchFocusTarget = SHEN_ZERO;
int32_t g_currentSearchState = 0;
int32_t g_searchCandidateId = 0;
int32_t g_searchLockCameraPhase = 0;
int32_t g_searchAnyInputPressedLatched = 0;
int32_t g_searchAPressedLatched = 0;
int8_t g_searchPreviousHelpToken = 0;
uint8_t g_searchPreviousHelpButton = 0;
int32_t g_searchTemporaryFocusedCharacter = 0;
int32_t g_searchTickCount = 0;
int32_t g_searchUpdatesThisFrame = 0;
int32_t g_searchCachedResult = 0;
int32_t g_searchCachedFocused = 0;
int32_t g_searchCachedUpdateResult = 0;

void SRCH_SetPrimaryCharacterSearchExtent(float value) {
    g_maxCharacterSearchExtent = value;
}

void SRCH_SetFallbackCharacterSearchExtent(float value) {
    g_fallbackSearchExtent = value;
}

void SRCH_SetTargetDistance(float value) {
    g_searchTargetDistance = value;
}

SearchFocusAction *SRCH_FindFocusAction(int32_t characterId) {
    SearchFocusAction *entry = nullptr;
    switch (g_areaId) {
    case SHEN_NAME4('D', '0', '0', '0'):
        entry = kSearchFocusD000;
        break;
    case SHEN_NAME4('J', 'D', '0', '0'):
        entry = kSearchFocusJD00;
        break;
    case SHEN_NAME4('J', 'U', '0', '0'):
        entry = kSearchFocusJU00;
        break;
    case SHEN_NAME4('J', 'H', 'D', '0'):
        entry = kSearchFocusJHD0;
        break;
    case SHEN_NAME4('J', 'A', 'B', 'E'):
        entry = kSearchFocusJABE;
        break;
    case SHEN_NAME4('D', 'C', 'B', 'N'):
        entry = kSearchFocusDCBN;
        break;
    case SHEN_NAME4('J', 'O', 'M', 'O'):
        entry = kSearchFocusJOMO;
        break;
    case SHEN_NAME4('M', 'K', 'Y', 'U'):
        entry = kSearchFocusMKYU;
        break;
    case SHEN_NAME4('M', 'F', 'S', 'Y'):
        entry = kSearchFocusMFSY;
        break;
    case SHEN_NAME4('D', 'K', 'T', 'Y'):
        entry = kSearchFocusDKTY;
        break;
    }
    if (entry)
        for (; entry->characterId >= 0; ++entry)
            if (entry->characterId == characterId)
                return entry;
    return nullptr;
}

void SRCH_InitEx(SHEN_CONST SearchEntry *entries) {
    volatile uint8_t *const flags = ((volatile uint8_t *)(&g_searchLockOnFlags)) + 3;
    *flags = ((uint8_t)(*flags & 0x7fU));
    *flags = ((uint8_t)(*flags & 0xbfU));
    *flags = ((uint8_t)(*flags & 0xdfU));
    g_searchEntries = entries;
    g_searchLockSelection.pendingSelectedIdentifier = -1;
    g_searchCandidateId = -1;
    g_searchCandidateYawConeWidth = 0x6aaa;
    g_maxCharacterSearchExtent = 2.5f;
    g_fallbackSearchExtent = 2.5f;
    g_searchTargetDistance = 0.59999997f;
    g_searchAnyInputPressedLatched = 0;
    g_searchAPressedLatched = 0;
    g_currentSearchState = 0;
    g_searchCurrentIdentifier = -1;
    g_searchEntrySelectorFilter = -1;
    g_searchPendingExplicitMapInfoId = 0;
    g_searchCameraTransitionActive = 0;
    g_searchAccumulatedOffset = 0.0f;
    g_searchTemporaryFocusedCharacter = 0;
    g_searchFocusedAction = nullptr;
    g_searchFocusPhase = 0;
    SetScenarioFlagOrStat(15, 7, 0);
}

void SRCH_SetPendingSelectedIdentifier(int32_t identifier) {
    g_searchLockSelection.pendingSelectedIdentifier = identifier;
}

void SRCH_SetPendingExplicitMapInfoId(int32_t identifier) {
    g_searchPendingExplicitMapInfoId = identifier;
}

void SRCH_ReleaseLockOnCamera() {
    volatile uint8_t *const flags = ((volatile uint8_t *)(&g_searchLockOnFlags)) + 3;
    if (*flags & 0x80U) {
        *flags = ((uint8_t)(*flags & 0x7fU));
        *flags = ((uint8_t)(*flags & 0x7fU));
        *flags = ((uint8_t)(*flags & 0xbfU));
        *flags = ((uint8_t)(*flags & 0xdfU));
        SRCH_ExecuteCommand(2);
    }
    g_searchAnyInputPressedLatched = 0;
    g_searchAPressedLatched = 0;
}

int32_t SRCH_ExecuteCommand(int32_t command) {
    int32_t result = -1;
    if (command == 2) {
        switch (g_currentSearchState) {
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            UI_SetDefaultHelp(g_searchPreviousHelpToken, g_searchPreviousHelpButton);
            break;
        }
        g_currentSearchState = 0;
        g_searchCandidateId = -1;
        g_searchTemporaryFocusedCharacter = 0;
        g_searchAnyInputPressedLatched = 0;
        g_searchAPressedLatched = 0;
        return 0;
    }
    if (command == 3) {
        int32_t candidate = g_searchCandidateId;
        if (candidate < 0) {
            switch (g_currentSearchState) {
            case 2:
            case 3:
            case 5:
                candidate = -1 - candidate;
                break;
            default:
                candidate = -1;
                break;
            }
        }
        return candidate;
    }
    if (command == 6)
        return g_searchTemporaryFocusedCharacter;
    if (command != -1 && command != 1)
        return 0;

    g_searchTickCount = ((int32_t)(((uint32_t)(g_searchTickCount)) + 1U));
    if (command == 1)
        g_searchUpdatesThisFrame = ((int32_t)(((uint32_t)(g_searchUpdatesThisFrame)) + 1U));
    if (!(((const uint8_t *)(&g_searchLockOnFlags))[3] & 0x80U)) {
        if (g_searchTickCount > 1) {
            if (command == 1) {
                if (g_searchUpdatesThisFrame > 1) {
                    command = 0;
                    result = g_searchCachedFocused;
                }
            } else if (((int32_t)(((uint32_t)(g_searchTickCount)) - g_searchUpdatesThisFrame)) > 1) {
                command = 0;
                result = g_searchCachedUpdateResult;
            }
        } else {
            switch (g_currentSearchState) {
            case 2:
            case 3:
            case 5:
                srchUpdateForCurrentDetected();
                break;
            default:
                g_searchAnyInputPressedLatched = 0;
                g_searchAPressedLatched = 0;
                break;
            }
            srchUpdate();
        }
        if (command) {
            if ((command == 1 || g_searchAPressedLatched) && SRCH_CanSelectTarget(0) && srchUpdateLockOnCamTargetPosRot()) {
                if (command != 1) {
                    PlayerStatsPages *const pages = &g_playerStats.pages;
                    g_searchAnyInputPressedLatched = 0;
                    g_searchAPressedLatched = 0;
                    ++pages->searchSelectCount;
                    if (!pages->searchSelectCount)
                        --pages->searchSelectCount;
                }
                if (g_searchLockSelection.selectedEntryType == 1 || g_searchLockSelection.selectedEntryType == -2) {
                    srchComputeCameraForLockOnObject();
                } else {
                    result = g_searchLockSelection.pendingSelectedIdentifier;
                    g_searchLockSelection.pendingSelectedIdentifier = -1;
                }
            }
            if (command == 1)
                g_searchCachedFocused = result;
            else
                g_searchCachedUpdateResult = result;
        }
    } else if (g_searchTickCount > 1) {
        result = g_searchCachedResult;
    } else {
        srchUpdateForCurrentDetected();
        switch (g_searchLockCameraPhase) {
        case 0:
            if (srchUpdateLockOnCam())
                ++g_searchLockCameraPhase;
            break;
        case 1: {
            volatile uint8_t *const flags = ((volatile uint8_t *)(&g_searchLockOnFlags)) + 3;
            *flags = ((uint8_t)(*flags | 0x40U));
            result = g_searchLockSelection.pendingSelectedIdentifier;
            g_searchLockSelection.pendingSelectedIdentifier = -1;
            ++g_searchLockCameraPhase;
            break;
        }
        case 2:
            if (g_searchAnyInputPressedLatched)
                ++g_searchLockCameraPhase;
            break;
        case 3: {
            volatile uint8_t *const flags = ((volatile uint8_t *)(&g_searchLockOnFlags)) + 3;
            *flags = ((uint8_t)(*flags & 0x7fU));
            g_currentSearchState = 5;
            *flags = ((uint8_t)(*flags & 0x7fU));
            *flags = ((uint8_t)(*flags & 0xbfU));
            *flags = ((uint8_t)(*flags & 0xdfU));
            g_searchAnyInputPressedLatched = 0;
            g_searchAPressedLatched = 0;
            break;
        }
        }
        g_searchCachedResult = result;
    }
    return result;
}

void srchUpdateForCurrentDetected() {
    const InputSlot *const input = PADC_GetInput(MAPCTRL_GetPadCaptureEntry());
    if (input) {
        if (input->pressedPriority & 0x400U)
            g_searchAPressedLatched = 1;
        if (input->pressedPriority & 0xf6c6U)
            g_searchAnyInputPressedLatched = 1;
    }
}

int32_t SRCH_CanSelectTarget(int32_t scripted) {
    int32_t state;
    int32_t token;
    state = CAME_GetAuthorGameState();
    token = HLib_GetTaskDataForTask(g_mapControlTask)->taskToken;
    if (!scripted) {
        if (state == 0 || state == 17 || state == 9) {
            if (token)
                return 1;
        }
    } else if (state == 17 && ShouldRun() && token) {
        return 1;
    }
    return 0;
}

int32_t SRCH_GetScriptedFocusIdentifier() {
    int32_t identifier;
    switch (g_areaId) {
    case SHEN_NAME_VALUE(SEARCH_AREA_JABE):
    case SHEN_NAME_VALUE(SEARCH_AREA_DCBN):
    case SHEN_NAME_VALUE(SEARCH_AREA_MKYU):
        identifier = GetScenarioFlagOrStat(15, 7);
        if (!identifier)
            identifier = -1;
        break;
    default:
        identifier = -1;
        break;
    }
    return identifier;
}

void SRCH_UpdateFocusedItem() {
    int32_t previousIdentifier;
    bool scripted;
    SearchFocusAction *const previousAction = g_searchFocusedAction;
    previousIdentifier = g_searchCurrentIdentifier;
    scripted = false;
    switch (g_searchFocusPhase) {
    case 0: {
        SearchFocusAction *action;
        if (previousIdentifier < 0) {
            if ((g_searchCurrentIdentifier = SRCH_GetScriptedFocusIdentifier()) < 0) {
                if ((g_searchFocusStickX < 0 ? -g_searchFocusStickX : g_searchFocusStickX) > 10 || (g_searchFocusStickY < 0 ? -g_searchFocusStickY : g_searchFocusStickY) > 10 || g_searchFocusTrigger > 10)
                    g_searchCurrentIdentifier = SRCH_FindWorldFocusTarget(&g_searchFocusReferencePosition, &g_searchFocusEye, &g_searchFocusTarget);
            } else {
                scripted = true;
            }
        } else if (previousIdentifier < 10000) {
            g_searchCurrentIdentifier = ((int32_t)(g_searchEntries[previousIdentifier].name));
        } else {
            g_searchCurrentIdentifier = -1;
        }
        if (!scripted) {
            if (SCNF_GetConversationBusyFlags())
                g_searchCurrentIdentifier = -1;
            if (!ShouldRun())
                g_searchCurrentIdentifier = -1;
        }
        action = SRCH_FindFocusAction(g_searchCurrentIdentifier);
        if (action) {
            g_searchFocusedAction = action;
            ++g_searchFocusPhase;
        }
        break;
    }
    case 1:
        if (previousAction->text) {
            SCNT_ShowSubtitleText(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, 1, previousAction->text, 3);
        }
        ++g_searchFocusPhase;
        break;
    default: {
    SearchFocusAction *action;
    if (previousIdentifier < 0) {
        if ((g_searchCurrentIdentifier = SRCH_GetScriptedFocusIdentifier()) < 0) {
            if ((g_searchFocusStickX < 0 ? -g_searchFocusStickX : g_searchFocusStickX) > 10 || (g_searchFocusStickY < 0 ? -g_searchFocusStickY : g_searchFocusStickY) > 10 || g_searchFocusTrigger > 10)
                g_searchCurrentIdentifier = SRCH_FindWorldFocusTarget(&g_searchFocusReferencePosition, &g_searchFocusEye, &g_searchFocusTarget);
        } else {
            scripted = true;
        }
        action = SRCH_FindFocusAction(g_searchCurrentIdentifier);
    } else {
        action = previousIdentifier < 10000 ? SRCH_FindFocusAction(((int32_t)(g_searchEntries[previousIdentifier].name))) : nullptr;
        if (!action)
            action = ((SearchFocusAction *)(8));
    }
    if (action)
        g_searchFocusHoldFrames = action == g_searchFocusedAction ? 90 : 0;
    if (!scripted) {
        if (SCNF_GetConversationBusyFlags())
            g_searchFocusHoldFrames = 0;
        if (!ShouldRun())
            g_searchFocusHoldFrames = 0;
    }
    if (--g_searchFocusHoldFrames <= 0) {
        const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        SCNT_DisableSubtitles(control->scenarioTask);
        g_searchFocusedAction = nullptr;
        g_searchFocusPhase = 0;
    }
    break;
    }
    }
    g_searchCurrentIdentifier = -1;
}

void SRCH_Callback(TaskData *unused) {
    g_searchUpdatesThisFrame = 0;
    g_searchTickCount = 0;
    g_searchCachedResult = -1;
    g_searchCachedFocused = -1;
    g_searchCachedUpdateResult = -1;
    SRCH_UpdateFocusedItem();
}

void SRCH_Init() {
    SRCH_InitEx(nullptr);
    g_searchUpdatesThisFrame = 0;
    g_searchTickCount = 0;
    g_searchCachedResult = -1;
    g_searchCachedFocused = -1;
    g_searchCachedUpdateResult = -1;
    HLib_EnqueueTaskWithoutParameter(SRCH_Callback, 8, 2);
}

#endif
