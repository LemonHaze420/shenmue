#include "shenmue_dc.h"
#include "s1/telephone_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/input_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/ui_dc.h"
#include "platform/dc/sdk_dc.h"
#include <mathf.h>
#include <string.h>
#if SHENMUE_IS_S1
#include "s1/ui_state_retail_dc.h"
#include "s1/task/mmtk_dc.h"
#include "s1/task/metk_dc.h"
#include "s1/task/scnt_dc.h"
#endif

const char kTelephoneDialStrings[12][2] = {"0", "9", "8", "7", "6", "5", "4", "3", "2", "1", " ", " "};
const char kTelephoneDialGlyphs[12][3] = {
    "\xa3\xb0", "\xa3\xb1", "\xa3\xb2", "\xa3\xb3", "\xa3\xb4", "\xa3\xb5", "\xa3\xb6", "\xa3\xb7", "\xa3\xb8", "\xa3\xb9",
    TELEPHONE_DIAL_BLANK, TELEPHONE_DIAL_BLANK
};
const int32_t kTelephoneHandCueTable[10] = {587, 15, -1, -1, -1, 584, 24, -1, -1, -1};

#if SHENMUE_IS_S1

#if defined(SHENMUE_S1_SHC)
#include "s1/task/char_hand_dc.h"
#include "platform/dc/matrix_dc.h"
#include "s1/player_control_dc.h"
#include "s1/task/cach_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/task/scen/retail_dc.h"

#include "s1/telephone_hand_update_dc.inc"
#include "s1/telephone_display_dc.inc"
#endif

void TELM_Main(Character *character, TelephoneWork *work) {
    int32_t state;
    int32_t frame;
    int32_t handFollow;
    int32_t cancelEnabled;
    int32_t ownerMoving;
    int32_t cameraMoving;
    int32_t ranLastFrame;
    Vector3 phonePosition;
    Vector3 ownerPosition;
    Vector3 cameraPosition;
    Vector3 ownerStart;
    Vector3 cameraStart;
    Vector3 cachedEye;
    Vector3 cachedTarget;
    Vector3i phoneRotation;
    Vector3i ownerRotation;
    Vector3i cameraRotation;
    Mt5Object *receiver;
    ranLastFrame = work->mainRanLastFrame;
    work->mainRanLastFrame = 0;
    if (!shenGetPlayerGameState() || (uint8_t)GetNotebookHelpOverrideActive()) {
        SCNT_DisableSubtitles(work->scenarioTask);
        return;
    }
    if (!ranLastFrame && work->audioResetLatched) {
        SOND_ExecuteAICACommand(0x605ab, 0, 0);
        work->audioResetLatched = 1;
    }
    state = work->state;
    frame = work->stateFrame;
    if (state != work->previousFrameState) {
        frame = 1;
        work->previousState = work->previousFrameState;
        work->previousFrameState = state;
        work->stateTimer = 0;
    }
    TELM_UpdateHandSequence(work, &work->ownerSequence);
    ownerMoving = !work->ownerSequence.channelDone[0] || !work->ownerSequence.channelDone[1] || !work->ownerSequence.channelDone[2];
    TELM_UpdateHandSequence(work, &work->cameraSequence);
    cameraMoving = !work->cameraSequence.channelDone[0] || !work->cameraSequence.channelDone[1] || !work->cameraSequence.channelDone[2];
    CHAR_GetLocalPosition(character, &phonePosition);
    CHAR_GetLocalRotation(character, &phoneRotation);
    CHAR_GetLocalPosition(work->ownerNode, &ownerPosition);
    CHAR_GetLocalRotation(work->ownerNode, &ownerRotation);
    CHAR_GetLocalPosition(work->cameraNode, &cameraPosition);
    CHAR_GetLocalRotation(work->cameraNode, &cameraRotation);
    work->dialCurrentYaw += work->dialYawVelocity;
    work->dialCurrentYaw &= 0xffff;
    work->dialTargetYaw += work->dialTargetYawVelocity;
    work->dialTargetYaw &= 0xffff;
    handFollow = 1;
    cancelEnabled = 0;
    work->mainRanLastFrame = 1;
    SHEN_DEBUG_NOP();
    switch (state) {
    case 0:
        SHEN_DEBUG_NOP();
        if (TELM_IsCameraSettled(work)) {
            CHAR_SetMotionFlags(work->ownerNode, 0, 1);
            if (work->phoneVariant) {
                ownerStart.x = -0.34899998f;
                ownerStart.y = 0.62999994f;
            } else {
                ownerStart.x = -0.34899998f;
                ownerStart.y = 0.3f;
            }
            ownerStart.z = 0.325f;
            ownerPosition = work->ownerSplinePosition;
            TELM_StartHandSequence(
                &work->ownerSequence, work->ownerNode, &ownerStart, &ownerPosition, 30.0f, nullptr, nullptr, 0.0f, 588, 0.0f, 0.0f, 0.5f, 30.0f, 30.0f, 0, 1);
            state = 1;
        }
        handFollow = 0;
        break;
    case 1:
        SHEN_DEBUG_NOP();
        if (!work->ownerSequence.state) {
            work->currentPeerNode = work->ownerNode;
            work->currentPeerMode = -1;
            CHAR_SetMotionFlags(work->cameraNode, 0, 1);
            cameraStart.x = 0.34899998f;
            cameraStart.y = 0.3f;
            cameraStart.z = 0.325f;
            if (work->phoneVariant) {
                cameraPosition = work->alternateReceiverPosition;
                CHAR_GetLocalRotation(work->cameraNode, &cameraRotation);
                cameraRotation.x = 0x4000;
                TELM_StartHandSequence(&work->cameraSequence, work->cameraNode, &cameraStart, &cameraPosition, 30.0f, nullptr, &cameraRotation, 30.0f, 587,
                    0.0f, 24.0f, 0.5f, 30.0f, 30.0f, 0, 1);
                TELM_StartCameraSequence(work, &work->dialAuthStartPosition, &work->dialAuthEndPosition, 1.25f);
            } else {
                TELM_GetDialFollowPosition(work, &cameraPosition, &work->dialFollowPosition, work->dialCurrentYaw);
                TELM_StartHandSequence(&work->cameraSequence, work->cameraNode, &cameraStart, &cameraPosition, 30.0f, nullptr, nullptr, 0.0f, 582, 0.0f, 0.0f,
                    0.5f, 30.0f, 30.0f, 1, 1);
                SOND_ExecuteAICACommand(0x705ab, 0, 0);
                work->audioResetLatched = 0;
            }
            SOND_ExecuteAICACommand(0x6ab, 0, 0);
            work->audioResetLatched = 0;
            state = 2;
            if (frame >= 43) {
                ownerRotation.x -= 36;
                ownerRotation.z -= 36;
                CHAR_SetLocalRotation(work->ownerNode, &ownerRotation);
            }
        }
        handFollow = 0;
        break;
    case 2:
        SHEN_DEBUG_NOP();
        if (work->phoneVariant != 2) {
            ownerRotation.x -= 546;
            ownerRotation.z += 819;
        }
        CHAR_SetLocalRotation(work->ownerNode, &ownerRotation);
        if (!work->ownerSequence.state) {
            if (work->phoneVariant) {
                ownerPosition.x = -0.34899998f;
                ownerPosition.y = 0.62999994f;
                ownerPosition.z = 0.325f;
                TELM_StartCameraSequence(work, &work->callAuthStartPosition, &work->callAuthEndPosition, 1.25f);
            } else {
                ownerPosition.x = -0.34899998f;
                ownerPosition.y = 0.3f;
                ownerPosition.z = 0.325f;
                TELM_StartCameraSequence(work, &work->callAuthStartPosition, &work->callAuthEndPosition, 1.25f);
            }
            ownerStart = work->ownerSplinePosition;
            TELM_StartHandSequence(
                &work->ownerSequence, work->ownerNode, &ownerStart, &ownerPosition, 30.0f, nullptr, nullptr, 0.0f, 588, 0.0f, 0.0f, 0.5f, 30.0f, 30.0f, 0, 1);
        }
        if (frame < 13) {
            ownerRotation.x += 36;
            ownerRotation.z += 36;
            CHAR_SetLocalRotation(work->ownerNode, &ownerRotation);
        }
        if (frame == 30) {
            if (UI_SICNQuery(2))
                SICN_SetUiStateBits(0x24, 1);
            else
                EnqueueSICN(0x24, 1);
            if (work->phoneVariant) {
                state = 18;
            } else {
                state = 12;
                TELM_EnterDialSelection();
                SOND_ExecuteAICACommand(0x605ab, 0, 0);
                work->audioResetLatched = 1;
            }
        }
        handFollow = 0;
        break;
    case 18:
        SHEN_DEBUG_NOP();
        if (!work->cameraSequence.state) {
            cameraStart = work->alternateReceiverPosition;
            TELM_GetDialFollowPosition(work, &cameraPosition, &work->dialFollowPosition, work->dialCurrentYaw);
            CHAR_GetLocalRotation(work->cameraNode, &cameraRotation);
            cameraRotation.x = work->savedCameraRot.x;
            TELM_StartHandSequence(&work->cameraSequence, work->cameraNode, &cameraStart, &cameraPosition, 30.0f, nullptr, &cameraRotation, 30.0f, 582, 0.0f,
                0.0f, 0.5f, 30.0f, 30.0f, 1, 1);
            state = 12;
            SOND_ExecuteAICACommand(0x206ab, 0, 0);
            work->audioResetLatched = 0;
            SOND_ExecuteAICACommand(0x605ab, 0, 0);
            work->audioResetLatched = 1;
            TELM_StartCameraSequence(work, &work->callAuthStartPosition, &work->callAuthEndPosition, 1.25f);
            if (!work->coinChargeApplied) {
                UI_ICMoRequest(-10, 1);
                work->coinChargeApplied = 1;
            }
        }
        handFollow = 0;
        break;
    case 3:
        SHEN_DEBUG_NOP();
        if (work->dialDisplayDirty) {
            TELM_RequestDialDisplayRefresh(work);
            TELM_UpdateDialDisplay(work);
            work->dialDisplayDirty = 0;
        }
        if (!ownerMoving) {
            TELM_GetDialFollowPosition(work, &cameraStart, &work->dialFollowPosition, work->dialCurrentYaw);
            cameraPosition.x = 0.34899998f;
            cameraPosition.y = 0.3f;
            cameraPosition.z = 0.325f;
            TELM_StartHandSequence(&work->cameraSequence, work->cameraNode, &cameraStart, &cameraPosition, 30.0f, nullptr, nullptr, 0.0f, 582, 0.0f, 0.0f, 0.5f,
                30.0f, 30.0f, 0, 1);
            work->currentPeerNode = nullptr;
            work->currentPeerMode = -1;
            SOND_ExecuteAICACommand(0x705ab, 0, 0);
            work->audioResetLatched = 0;
            SOND_ExecuteAICACommand(0x106ab, 0, 0);
            work->audioResetLatched = 0;
            state = 4;
        }
        if (frame >= 43) {
            ownerRotation.x -= 36;
            ownerRotation.z -= 36;
            CHAR_SetLocalRotation(work->ownerNode, &ownerRotation);
        }
        handFollow = 0;
        break;
    case 4:
        SHEN_DEBUG_NOP();
        if (!work->ownerSequence.state) {
            if (work->phoneVariant) {
                ownerPosition.x = -0.34899998f;
                ownerPosition.y = 0.62999994f;
                ownerPosition.z = 0.325f;
                if (work->coinChargeApplied == 1)
                    UI_ICMoRequest(10, 1);
            } else {
                ownerPosition.x = -0.34899998f;
                ownerPosition.y = 0.3f;
                ownerPosition.z = 0.325f;
            }
            ownerStart = work->ownerSplinePosition;
            TELM_StartHandSequence(
                &work->ownerSequence, work->ownerNode, &ownerStart, &ownerPosition, 30.0f, nullptr, nullptr, 0.0f, 582, 0.0f, 0.0f, 0.5f, 30.0f, 30.0f, 0, 1);
        }
        if (frame < 13) {
            ownerRotation.x += 36;
            ownerRotation.z += 36;
            CHAR_SetLocalRotation(work->ownerNode, &ownerRotation);
        }
        if (frame == 60)
            work->cleanup = 1;
        handFollow = 0;
        break;
    case 12:
        SHEN_DEBUG_NOP();
        if (!work->dialYawVelocity && !cameraMoving && !(uint8_t)GetNotebookHelpOverrideActive() && (work->padInput->pressedPriority & 4))
            shenBeginNotebook(0);
        if (UI_SICNQuery(2))
            SICN_SetUiStateBits(0x24, 1);
        else
            EnqueueSICN(0x24, 1);
        if (((((int16_t)(work->dialCurrentYaw)) - ((int16_t)(((int32_t)(((float)(work->dialDigitIndex)) * 196608.0f / 45.0f)) & 0xffff))) < 0 ?
                    -(((int16_t)(work->dialCurrentYaw)) - ((int16_t)(((int32_t)(((float)(work->dialDigitIndex)) * 196608.0f / 45.0f)) & 0xffff))) :
                    (((int16_t)(work->dialCurrentYaw)) - ((int16_t)(((int32_t)(((float)(work->dialDigitIndex)) * 196608.0f / 45.0f)) & 0xffff)))) <
            (((int16_t)(work->dialYawVelocity)) < 0 ? -((int16_t)(work->dialYawVelocity)) : ((int16_t)(work->dialYawVelocity)))) {
            work->dialYawVelocity = 0;
            work->dialCurrentYaw = (((int32_t)(((float)(work->dialDigitIndex)) * 196608.0f / 45.0f)) & 0xffff);
            ++work->digitDisplayBlinkCounter;
        } else if (work->digitDisplaySideToggle) {
            if (++work->digitDisplayBlinkCounter > 3) {
                work->digitDisplayBlinkCounter = 0;
                work->digitDisplaySideToggle = 0;
                TELM_RequestDialDisplayRefresh(work);
                TELM_UpdateDialDisplay(work);
            }
        } else {
            if (++work->digitDisplayBlinkCounter > 3) {
                work->digitDisplayBlinkCounter = 0;
                work->digitDisplaySideToggle = 1;
                TELM_RequestDialDisplayRefresh(work);
                TELM_UpdateDialDisplay(work);
            }
        }
        if (!work->dialYawVelocity && !cameraMoving) {
            if (work->padInput->pressedPriority & 0x400) {
                UI_SICNClearAll();
                strcat(work->dialedDigits, kTelephoneDialStrings[work->dialDigitIndex]);
                work->dialedDigitsDirty = 1;
                TELM_GetDialFollowPosition(work, &cameraPosition, &work->numberDisplayPosition, work->dialCurrentYaw);
                TELM_StartHandSequence(&work->cameraSequence, work->cameraNode, nullptr, &cameraPosition, 10.0f, nullptr, nullptr, 0.0f, -581, 9.0f, 90.0f,
                    1.2f, 10.0f, 10.0f, 0, 0);
                work->savedDialDigitIndex = work->dialDigitIndex;
                work->dialTargetDigitDelta = 13 - work->dialDigitIndex;
                work->dialDigitIndex = 13;
                work->dialTargetYawVelocity = 0;
                work->dialYawVelocity = 0;
                work->selectionIdleTimer = 0;
                state = 13;
                TELM_LeaveDialSelection();
            } else {
                if (work->padInput->held & 0x4000) {
                    work->dialYawVelocity = 64808;
                    --work->dialDigitIndex;
                    if (work->cameraSequence.sequenceId != 586 && !cameraMoving) {
                        TELM_StartHandSequence(
                            &work->cameraSequence, work->cameraNode, nullptr, nullptr, 0.0f, nullptr, nullptr, 0.0f, 586, 0.0f, 0.0f, 0.9f, 30.0f, 30.0f, 0, 1);
                    } else if (!work->cameraSequence.state) {
                        TELM_StartHandSequence(&work->cameraSequence, work->cameraNode, nullptr, nullptr, 0.0f, nullptr, nullptr, 0.0f, 584, 0.0f,
                            6.0f * RandomFloat() + 4.0f, 0.9f, 30.0f, 30.0f, 0, 1);
                    }
                    work->selectionIdleTimer = 0;
                }
                if (work->padInput->held & 0x8000) {
                    work->dialYawVelocity = 728;
                    ++work->dialDigitIndex;
                    if (work->cameraSequence.sequenceId != 586) {
                        TELM_StartHandSequence(
                            &work->cameraSequence, work->cameraNode, nullptr, nullptr, 0.0f, nullptr, nullptr, 0.0f, 586, 0.0f, 0.0f, 0.9f, 30.0f, 30.0f, 0, 1);
                    } else if (!work->cameraSequence.state) {
                        const float minEndFrame = 4.0f;
                        TELM_StartHandSequence(&work->cameraSequence, work->cameraNode, nullptr, nullptr, 0.0f, nullptr, nullptr, 0.0f, 584, 0.0f,
                            6.0f * RandomFloat() + minEndFrame, 0.9f, 30.0f, 30.0f, 0, 1);
                    }
                    work->selectionIdleTimer = 0;
                }
                if (work->dialDigitIndex < 0) {
                    work->dialDigitIndex = 0;
                    work->dialYawVelocity = 0;
                }
                if (work->dialDigitIndex > 9) {
                    work->dialDigitIndex = 9;
                    work->dialYawVelocity = 0;
                }
            }
            if (!work->dialYawVelocity && !cameraMoving && ((float)(++work->selectionIdleTimer)) > 90.0f && !work->cameraSequence.state) {
                work->selectionIdleTimer = 90;
                if (work->cameraSequence.sequenceId != 587) {
                    TELM_StartHandSequence(&work->cameraSequence, work->cameraNode, nullptr, nullptr, 0.0f, nullptr, nullptr, 0.0f, 587, 0.0f, 0.0f,
                        RandomFloat() / 4.0f + 0.35f, 30.0f, 30.0f, 0, 1);
                } else {
                    TELM_StartHandSequence(&work->cameraSequence, work->cameraNode, nullptr, nullptr, 0.0f, nullptr, nullptr, 0.0f, 587, 0.0f, 0.0f,
                        RandomFloat() / 4.0f + 0.35f, 0.0f, 0.0f, 0, 1);
                    if (((int32_t)(RandomFloat() * 6.0f)) == 0)
                        work->selectionIdleTimer = 0;
                }
            }
        }
        if (cameraRotation.x > 0x4000)
            SHEN_DEBUG_NOP();
        if (cameraMoving)
            handFollow = 0;
        else
            cancelEnabled = 1;
        ++work->stateTimer;
        if (((float)work->stateTimer) >= 600.0f) {
            work->stateTimer = 0;
            work->ringAudioPhase = 1;
            work->ringAudioTimer = 0.0f;
            SOND_ExecuteAICACommand(0x705ab, 0, 0);
            work->audioResetLatched = 0;
            state = 8;
        }
        break;
    case 13:
        SHEN_DEBUG_NOP();
        if (!work->digitDisplaySideToggle) {
            work->digitDisplaySideToggle = 1;
            TELM_RequestDialDisplayRefresh(work);
            TELM_UpdateDialDisplay(work);
        }
        if (!work->cameraSequence.state) {
            TELM_GetDialFollowPosition(work, &cameraPosition, &work->digitPopupPosition, work->dialCurrentYaw);
            TELM_StartHandSequence(
                &work->cameraSequence, work->cameraNode, nullptr, &cameraPosition, 7.0f, nullptr, nullptr, 0.0f, -587, 1.0f, 8.0f, 1.0f, 10.0f, 10.0f, 0, 0);
            SOND_ExecuteAICACommand(0x705ab, 0, 0);
            work->audioResetLatched = 0;
            state = 14;
        }
        handFollow = 0;
        break;
    case 14:
        SHEN_DEBUG_NOP();
        if (!work->dialTargetYawVelocity) {
            if (!cameraMoving) {
                work->dialTargetYawVelocity = 2548;
                work->dialYawVelocity = 2548;
                SOND_ExecuteAICACommand(0x5ab, 0, 0);
                work->audioResetLatched = 0;
            }
        } else if (((((int16_t)(work->dialCurrentYaw)) - ((int16_t)(((int32_t)(((float)(work->dialDigitIndex)) * 196608.0f / 45.0f)) & 0xffff))) < 0 ?
                           -(((int16_t)(work->dialCurrentYaw)) - ((int16_t)(((int32_t)(((float)(work->dialDigitIndex)) * 196608.0f / 45.0f)) & 0xffff))) :
                           (((int16_t)(work->dialCurrentYaw)) - ((int16_t)(((int32_t)(((float)(work->dialDigitIndex)) * 196608.0f / 45.0f)) & 0xffff)))) <
            (((int16_t)(work->dialYawVelocity)) < 0 ? -((int16_t)(work->dialYawVelocity)) : ((int16_t)(work->dialYawVelocity)))) {
            work->dialCurrentYaw = (((int32_t)(((float)(work->dialDigitIndex)) * 196608.0f / 45.0f)) & 0xffff);
            work->dialTargetYaw = (((int32_t)(((float)(work->dialTargetDigitDelta)) * 196608.0f / 45.0f)) & 0xffff);
            work->dialYawVelocity = 0;
            work->dialTargetYawVelocity = 364;
            TELM_GetDialFollowPosition(
                work, &cameraPosition, &work->numberDisplayPosition, (((int32_t)(((float)(work->dialDigitIndex)) * 196608.0f / 45.0f)) & 0xffff));
            TELM_StartHandSequence(
                &work->cameraSequence, work->cameraNode, nullptr, &cameraPosition, 15.0f, nullptr, nullptr, 0.0f, 587, 15.0f, 23.0f, 1.2f, 0.0f, 0.0f, 0, 0);
            SOND_ExecuteAICACommand(0x105ab, 0, 0);
            work->audioResetLatched = 0;
            state = 15;
        }
        if (cameraMoving)
            handFollow = 0;
        else
            handFollow = 2;
        break;
    case 15:
        SHEN_DEBUG_NOP();
        switch (frame) {
        case 0:
        case 1:
        case 2:
            work->dialTargetYawVelocity = 0;
            break;
        case 3:
        case 4:
            work->dialTargetYawVelocity = 64808;
            break;
        case 5:
            work->dialTargetYawVelocity = 129616;
            break;
        default:
            work->dialTargetYawVelocity = 194424;
            work->dialTargetDigitDelta = 0;
            work->dialDigitIndex = 5;
            work->dialCurrentYaw = (((int32_t)(((float)(work->dialDigitIndex)) * 196608.0f / 45.0f)) & 0xffff);
            SOND_ExecuteAICACommand(0x205ab, 0, 0);
            work->audioResetLatched = 0;
            state = 16;
            break;
        }
        handFollow = 0;
        break;
    case 16:
        SHEN_DEBUG_NOP();
        if ((((int16_t)work->dialTargetYaw - (int16_t)(int32_t)((float)work->dialTargetDigitDelta * 196608.0f / 45.0f)) < 0 ?
                    -((int16_t)work->dialTargetYaw - (int16_t)(int32_t)((float)work->dialTargetDigitDelta * 196608.0f / 45.0f)) :
                    ((int16_t)work->dialTargetYaw - (int16_t)(int32_t)((float)work->dialTargetDigitDelta * 196608.0f / 45.0f))) <
            ((int16_t)work->dialTargetYawVelocity < 0 ? -(int16_t)work->dialTargetYawVelocity : (int16_t)work->dialTargetYawVelocity)) {
            work->dialTargetYawVelocity = 0;
            work->dialTargetYaw = (((int32_t)(((float)(work->dialTargetDigitDelta)) * 196608.0f / 45.0f)) & 0xffff);
            work->selectionIdleTimer = 0;
            SOND_ExecuteAICACommand(0x305ab, 0, 0);
            work->audioResetLatched = 0;
            work->active = TELM_FindDialMatch(work);
            if (work->active != -1) {
                if (work->phoneVariant)
                    work->coinChargeApplied = 0;
                TELM_GetDialFollowPosition(work, &cameraPosition, &work->dialFollowPosition, 21845);
                TELM_StartHandSequence(&work->cameraSequence, work->cameraNode, nullptr, &cameraPosition, 15.0f, nullptr, nullptr, 0.0f, 586, 0.0f, 0.0f, 1.0f,
                    15.0f, 15.0f, 0, 1);
                work->dialYawVelocity = 0;
                work->dialDigitIndex = 5;
                work->dialCurrentYaw = (((int32_t)(((float)(work->dialDigitIndex)) * 196608.0f / 45.0f)) & 0xffff);
                state = 17;
            } else if ((int32_t)strlen(work->dialedDigits) >= 10) {
                cameraPosition = work->dialHomePosition;
                TELM_StartHandSequence(&work->cameraSequence, work->cameraNode, nullptr, &cameraPosition, 30.0f, nullptr, nullptr, 0.0f, 585, 0.0f, 0.0f, 1.0f,
                    30.0f, 30.0f, 0, 1);
                cachedEye.x = 0.023799999f;
                cachedEye.y = 0.6076f;
                cachedEye.z = 0.13049999f;
                cachedTarget.x = 0.0159f;
                cachedTarget.y = RandomFloat() / 40.0f + 0.18739999f;
                cachedTarget.z = -0.0298f;
                TELM_StartCameraSequence(work, &cachedEye, &cachedTarget, 1.25f);
                work->dialYawVelocity = 0;
                work->dialDigitIndex = 5;
                work->dialCurrentYaw = (((int32_t)(((float)(work->dialDigitIndex)) * 196608.0f / 45.0f)) & 0xffff);
                state = 5;
            } else {
                TELM_GetDialFollowPosition(work, &cameraPosition, &work->dialFollowPosition, 21845);
                TELM_StartHandSequence(&work->cameraSequence, work->cameraNode, nullptr, &cameraPosition, 15.0f, nullptr, nullptr, 0.0f, 586, 0.0f, 0.0f, 1.0f,
                    15.0f, 15.0f, 0, 1);
                state = 12;
                TELM_EnterDialSelection();
            }
        }
        if (cameraRotation.x > 0x4000)
            cameraRotation.x = 0;
        if (((((int16_t)(work->dialCurrentYaw)) - ((int16_t)(((int32_t)(((float)(work->dialDigitIndex)) * 196608.0f / 45.0f)) & 0xffff))) < 0 ?
                    -(((int16_t)(work->dialCurrentYaw)) - ((int16_t)(((int32_t)(((float)(work->dialDigitIndex)) * 196608.0f / 45.0f)) & 0xffff))) :
                    (((int16_t)(work->dialCurrentYaw)) - ((int16_t)(((int32_t)(((float)(work->dialDigitIndex)) * 196608.0f / 45.0f)) & 0xffff)))) <
            (((int16_t)(work->dialYawVelocity)) < 0 ? -((int16_t)(work->dialYawVelocity)) : ((int16_t)(work->dialYawVelocity)))) {
            work->dialYawVelocity = 0;
            work->dialCurrentYaw = (((int32_t)(((float)(work->dialDigitIndex)) * 196608.0f / 45.0f)) & 0xffff);
        }
        if ((state != 16 || frame > 30) && work->dialDigitIndex == 13) {
            work->dialDigitIndex = 5;
            work->dialYawVelocity = 728;
        }
        handFollow = 0;
        break;
    case 8:
        SHEN_DEBUG_NOP();
        UI_SICNClearAll();
        TELM_RequestDialDisplayRefresh(work);
        if (((((int16_t)(work->dialCurrentYaw)) - ((int16_t)(((int32_t)(((float)(work->dialDigitIndex)) * 196608.0f / 45.0f)) & 0xffff))) < 0 ?
                    -(((int16_t)(work->dialCurrentYaw)) - ((int16_t)(((int32_t)(((float)(work->dialDigitIndex)) * 196608.0f / 45.0f)) & 0xffff))) :
                    (((int16_t)(work->dialCurrentYaw)) - ((int16_t)(((int32_t)(((float)(work->dialDigitIndex)) * 196608.0f / 45.0f)) & 0xffff)))) <
            (((int16_t)(work->dialYawVelocity)) < 0 ? -((int16_t)(work->dialYawVelocity)) : ((int16_t)(work->dialYawVelocity)))) {
            work->dialYawVelocity = 0;
            work->dialCurrentYaw = (((int32_t)(((float)(work->dialDigitIndex)) * 196608.0f / 45.0f)) & 0xffff);
        }
        if (work->ringAudioPhase) {
            if (work->ringAudioTimer == 1.0f) {
                SOND_ExecuteAICACommand(0x605ab, 0, 0);
                work->audioResetLatched = 1;
            } else if (work->ringAudioTimer > 17.999999f) {
                work->ringAudioPhase = 0;
                work->ringAudioTimer = 0.0f;
            }
        } else if (work->ringAudioTimer == 1.0f) {
            SOND_ExecuteAICACommand(0x705ab, 0, 0);
            work->audioResetLatched = 0;
        } else if (work->ringAudioTimer > 15.0f) {
            work->ringAudioPhase = 1;
            work->ringAudioTimer = 0.0f;
        }
        if ((work->padInput->pressedPriority & 0x200) || ((float)frame) > 60.0f) {
            if (work->phoneVariant == 2) {
                state = 21;
                TELM_LeaveDialSelection();
                SOND_ExecuteAICACommand(0x705ab, 0, 0);
                work->audioResetLatched = 0;
            } else {
                state = 21;
                TELM_LeaveDialSelection();
            }
            TELM_StartCameraSequence(work, &work->dialAuthStartPosition, &work->dialAuthEndPosition, 1.25f);
            work->dialDigitIndex = 5;
            work->dialCurrentYaw = (((int32_t)(((float)(work->dialDigitIndex)) * 196608.0f / 45.0f)) & 0xffff);
        }
        work->ringAudioTimer += 1.0f;
        handFollow = 0;
        break;
    case 20:
        SHEN_DEBUG_NOP();
        if (!work->cameraSequence.state) {
            cameraPosition = work->alternateReceiverPosition;
            TELM_StartHandSequence(
                &work->cameraSequence, work->cameraNode, nullptr, &cameraPosition, 30.0f, nullptr, nullptr, 0.0f, 587, 0.0f, 24.0f, 0.5f, 30.0f, 30.0f, 0, 1);
            state = 18;
            work->dialDigitIndex = 5;
            work->dialCurrentYaw = work->dialCurrentYaw = (((int32_t)(((float)(work->dialDigitIndex)) * 196608.0f / 45.0f)) & 0xffff);
            SOND_ExecuteAICACommand(0x306ab, 0, 0);
            work->audioResetLatched = 0;
        }
        handFollow = 0;
        break;
    case 5:
        SHEN_DEBUG_NOP();
        if (work->previousState == 8 && frame + 1 <= 38) {
            if (work->ringAudioPhase) {
                if (work->ringAudioTimer == 1.0f) {
                    SOND_ExecuteAICACommand(0x605ab, 0, 0);
                    work->audioResetLatched = 1;
                } else if (work->ringAudioTimer > 17.999999f) {
                    work->ringAudioPhase = 0;
                    work->ringAudioTimer = 0.0f;
                }
            } else if (work->ringAudioTimer == 1.0f) {
                SOND_ExecuteAICACommand(0x705ab, 0, 0);
                work->audioResetLatched = 0;
            } else if (work->ringAudioTimer > 15.0f) {
                work->ringAudioPhase = 1;
                work->ringAudioTimer = 0.0f;
            }
            work->ringAudioTimer += 1.0f;
        }
        if (!cameraMoving && !work->cameraSequence.state) {
            SOND_ExecuteAICACommand(0x705ab, 0, 0);
            work->audioResetLatched = 0;
            if (work->phoneVariant) {
                cameraPosition.x = 0.098f;
                cameraPosition.y = 0.044f;
                cameraPosition.z = 0.269f;
                CHAR_GetLocalRotation(work->cameraNode, &cameraRotation);
                cameraRotation.x = 0x4000;
                TELM_StartHandSequence(&work->cameraSequence, work->cameraNode, nullptr, &cameraPosition, 30.0f, nullptr, &cameraRotation, 30.0f, 587, 0.0f,
                    24.0f, 1.0f, 30.0f, 30.0f, 0, 1);
                state = 20;
                TELM_StartCameraSequence(work, &work->dialAuthStartPosition, &work->dialAuthEndPosition, 1.25f);
            } else {
                TELM_GetDialFollowPosition(work, &cameraPosition, &work->dialFollowPosition, work->dialCurrentYaw);
                CHAR_GetLocalRotation(work->cameraNode, &cameraRotation);
                cameraRotation.x = 0x4000;
                TELM_StartHandSequence(&work->cameraSequence, work->cameraNode, nullptr, &cameraPosition, 30.0f, nullptr, &cameraRotation, 30.0f, 586, 0.0f,
                    0.0f, 1.0f, 15.0f, 15.0f, 0, 1);
                state = 7;
                TELM_StartCameraSequence(work, &work->callAuthStartPosition, &work->callAuthEndPosition, 1.25f);
            }
        }
        if (frame == 38) {
            SOND_ExecuteAICACommand(0x705ab, 0, 0);
            work->audioResetLatched = 0;
            SOND_ExecuteAICACommand(0x106ab, 0, 0);
            work->audioResetLatched = 0;
            receiver = shenGetNodeByChildIdx(work->hmdl, 0);
            receiver->position.y = work->receiverBaseY;
            memset(work->dialedDigits, 0, 11);
            work->dialedDigitsDirty = 1;
        }
        handFollow = 0;
        break;
    case 7:
        SHEN_DEBUG_NOP();
        if (!cameraMoving && !work->cameraSequence.state) {
            work->receiverAnimTimer = 100.0f;
            SOND_ExecuteAICACommand(0x605ab, 0, 0);
            work->audioResetLatched = 1;
            state = 12;
            TELM_EnterDialSelection();
        }
        handFollow = 0;
        break;
    case 17:
        SHEN_DEBUG_NOP();
        if (work->active == -1) {
            if (work->phoneVariant == 2) {
                state = 21;
            } else {
                cameraPosition = work->dialHomePosition;
                CHAR_GetLocalRotation(work->cameraNode, &cameraRotation);
                cameraRotation.x = 0x4000;
                TELM_StartHandSequence(&work->cameraSequence, work->cameraNode, nullptr, &cameraPosition, 30.0f, nullptr, &cameraRotation, 30.0f, 585, 0.0f,
                    0.0f, 1.0f, 30.0f, 30.0f, 0, 1);
                cachedEye.x = 0.023799999f;
                cachedEye.y = 0.6076f;
                cachedEye.z = 0.13049999f;
                cachedTarget.x = 0.0159f;
                cachedTarget.y = RandomFloat() / 40.0f + 0.18739999f;
                cachedTarget.z = -0.0298f;
                TELM_StartCameraSequence(work, &cachedEye, &cachedTarget, 1.25f);
                work->dialYawVelocity = 0;
                work->dialDigitIndex = 5;
                work->dialCurrentYaw = (((int32_t)(((float)(work->dialDigitIndex)) * 196608.0f / 45.0f)) & 0xffff);
                state = 5;
            }
        }
        handFollow = 0;
        break;
    case 21:
        SHEN_DEBUG_NOP();
        UI_SICNClearAll();
        CHAR_SetLocalRotation(work->ownerNode, &work->savedOwnerRot);
        CHAR_SetLocalRotation(work->cameraNode, &work->savedCameraRot);
        TELM_StartCameraSequence(work, &work->dialAuthStartPosition, &work->dialAuthEndPosition, 1.0f);
        if (work->phoneVariant) {
            ownerStart.x = -0.34899998f;
            ownerStart.y = 0.62999994f;
        } else {
            ownerStart.x = -0.34899998f;
            ownerStart.y = 0.3f;
        }
        ownerStart.z = 0.325f;
        ownerPosition = work->ownerSplinePosition;
        TELM_StartHandSequence(
            &work->ownerSequence, work->ownerNode, &ownerStart, &ownerPosition, 30.0f, nullptr, nullptr, 0.0f, -588, 0.0f, 0.0f, 0.5f, 30.0f, 30.0f, 0, 1);
        handFollow = 0;
        state = 3;
        break;
    }
    switch (handFollow) {
    case 0:
        break;
    case 1:
        TELM_GetDialFollowPosition(work, &cameraPosition, &work->dialFollowPosition, work->dialCurrentYaw);
        CHAR_SetLocalPosition(work->cameraNode, &cameraPosition);
        CHAR_SetLocalRotation(work->cameraNode, &cameraRotation);
        break;
    case 2:
        TELM_GetDialFollowPosition(work, &cameraPosition, &work->digitPopupPosition, work->dialCurrentYaw);
        CHAR_SetLocalPosition(work->cameraNode, &cameraPosition);
        CHAR_SetLocalRotation(work->cameraNode, &cameraRotation);
        break;
    }
    if ((state == 12 || state == 8 || state == 17) && !work->cameraSequence.state)
        TELM_StartHandSequence(&work->cameraSequence, work->cameraNode, nullptr, nullptr, 0.0f, nullptr, nullptr, 0.0f, 582 + ((int32_t)(RandomFloat() * 2.0f)),
            0.0f, 0.0f, RandomFloat() / 4.0f + 0.6f, 30.0f, 30.0f, 0, 1);
    if (cancelEnabled && (work->padInput->pressedPriority & 0x200)) {
        if (strlen(work->dialedDigits)) {
            const size_t length = strlen(work->dialedDigits);
            work->dialedDigits[length - 1] = 0;
            work->dialedDigitsDirty = 1;
        } else {
            work->dialDisplayDirty = 1;
            state = 21;
            TELM_LeaveDialSelection();
        }
    }
    switch (state) {
    case 13:
    case 14:
    case 15:
    case 16:
        work->active = -4;
        break;
    default:
        if (work->active == -4)
            work->active = -1;
        break;
    }
    ++frame;
    work->state = state;
    work->stateFrame = frame;
}

#if defined(SHENMUE_S1_SHC)
#include "s1/telephone_setup_dc.inc"
#endif

#else

static int32_t DialAngle(int32_t digit) {
    return ((int32_t)(((float)(digit)) * 196608.0f / 45.0f)) & 0xffff;
}

static bool SettleDial(int32_t *yaw, int32_t target, int32_t *velocity) {
    int32_t speed;
    int32_t distance = ((int16_t)((*yaw))) - ((int16_t)(target));
    if (distance < 0)
        distance = -distance;
    speed = ((int16_t)((*velocity)));
    if (speed < 0)
        speed = -speed;
    if (distance >= speed)
        return false;
    (*velocity) = 0;
    (*yaw) = target;
    return true;
}

static void UpdateRing(TelephoneWork *work) {
    if (work->ringAudioPhase) {
        if (work->ringAudioTimer == 1.0f) {
            sondExecuteAICACommand(0x605abU, 0, 0);
        } else if (work->ringAudioTimer > 17.999998f) {
            work->ringAudioPhase = 0;
            work->ringAudioTimer = 0.0f;
        }
    } else if (work->ringAudioTimer == 1.0f) {
        sondExecuteAICACommand(0x705abU, 0, 0);
    } else if (work->ringAudioTimer > 15.0f) {
        work->ringAudioPhase = 1;
        work->ringAudioTimer = 0.0f;
    }
}

void TELM_Main(Character *character, TelephoneWork *work) {
    int32_t state;
    int32_t frame;
    bool ownerMoving;
    bool cameraMoving;
    int32_t handFollow;
    bool cancelEnabled;
    bool cameraAuthUpdate;
    Vector3 ownerOffscreen;
    Vector3 cameraOffscreen;
    Vector3 phonePosition, ownerPosition, cameraPosition;
    Vector3i phoneRotation, ownerRotation, cameraRotation;
    Vector3 point, cachedEye, cachedTarget;
    state = work->state;
    frame = work->stateFrame;
    if (state != work->previousFrameState) {
        frame = 1;
        work->previousState = work->previousFrameState;
        work->previousFrameState = state;
        work->stateTimer = 0;
    }
    TELM_UpdateHandSequence(work, &work->ownerSequence);
    ownerMoving = !work->ownerSequence.channelDone[0] || !work->ownerSequence.channelDone[1] || !work->ownerSequence.channelDone[2];
    TELM_UpdateHandSequence(work, &work->cameraSequence);
    cameraMoving = !work->cameraSequence.channelDone[0] || !work->cameraSequence.channelDone[1] || !work->cameraSequence.channelDone[2];
    CHAR_GetLocalPosition(character, &phonePosition);
    CHAR_GetLocalRotation(character, &phoneRotation);
    CHAR_GetLocalPosition(work->ownerNode, &ownerPosition);
    CHAR_GetLocalRotation(work->ownerNode, &ownerRotation);
    CHAR_GetLocalPosition(work->cameraNode, &cameraPosition);
    CHAR_GetLocalRotation(work->cameraNode, &cameraRotation);
    work->dialCurrentYaw = (work->dialCurrentYaw + work->dialYawVelocity) & 0xffff;
    work->dialTargetYaw = (work->dialTargetYaw + work->dialTargetYawVelocity) & 0xffff;
    handFollow = 1;
    cancelEnabled = false;
    cameraAuthUpdate = false;
    ownerOffscreen.x = -0.34899998f;
    ownerOffscreen.y = work->phoneVariant ? 0.62999994f : 0.29999998f;
    ownerOffscreen.z = 0.325f;
    cameraOffscreen.x = 0.34899998f;
    cameraOffscreen.y = 0.29999998f;
    cameraOffscreen.z = 0.325f;
    switch (state) {
    case 0:
        if (TELM_IsCameraSettled(work)) {
            CHAR_SetMotionFlags(work->ownerNode, 0, 1);
            CAME_SetFieldOfView(5006);
            point = work->ownerSplinePosition;
            TELM_StartHandSequence(
                &work->ownerSequence, work->ownerNode, &ownerOffscreen, &point, 30.0f, nullptr, nullptr, 0.0f, 588, 0.0f, 0.0f, 0.5f, 30.0f, 30.0f, 0, 1);
            state = 1;
        }
        handFollow = 0;
        break;
    case 1:
        if (!work->ownerSequence.state) {
            work->currentPeerNode = work->ownerNode;
            work->currentPeerMode = -1;
            CHAR_SetMotionFlags(work->cameraNode, 0, 1);
            if (work->phoneVariant) {
                point = work->alternateReceiverPosition;
                CHAR_GetLocalRotation(work->cameraNode, &cameraRotation);
                cameraRotation.x = 0x4000;
                TELM_StartHandSequence(&work->cameraSequence, work->cameraNode, &cameraOffscreen, &point, 30.0f, nullptr, &cameraRotation, 30.0f, 587, 0.0f,
                    24.0f, 0.5f, 30.0f, 30.0f, 0, 1);
                TELM_StartCameraSequence(work, &work->dialAuthStartPosition, &work->dialAuthEndPosition, 1.25f);
            } else {
                TELM_GetDialFollowPosition(work, &point, &work->dialFollowPosition, work->dialCurrentYaw);
                TELM_StartHandSequence(&work->cameraSequence, work->cameraNode, &cameraOffscreen, &point, 30.0f, nullptr, nullptr, 0.0f, 582, 0.0f, 0.0f, 0.5f,
                    30.0f, 30.0f, 1, 1);
                sondExecuteAICACommand(0x705abU, 0, 0);
            }
            sondExecuteAICACommand(0x6abU, 0, 0);
            state = 2;
            if (frame >= 43) {
                ownerRotation.x -= 36;
                ownerRotation.z -= 36;
                CHAR_SetLocalRotation(work->ownerNode, &ownerRotation);
            }
        }
        handFollow = 0;
        break;
    case 2:
        if (work->phoneVariant != 2) {
            ownerRotation.x -= 546;
            ownerRotation.z += 819;
        }
        CHAR_SetLocalRotation(work->ownerNode, &ownerRotation);
        if (!work->ownerSequence.state) {
            TELM_StartCameraSequence(work, &work->callAuthStartPosition, &work->callAuthEndPosition, 1.25f);
            point = work->ownerSplinePosition;
            TELM_StartHandSequence(
                &work->ownerSequence, work->ownerNode, &point, &ownerOffscreen, 30.0f, nullptr, nullptr, 0.0f, 588, 0.0f, 0.0f, 0.5f, 30.0f, 30.0f, 0, 1);
        }
        if (frame < 13) {
            ownerRotation.x += 36;
            ownerRotation.z += 36;
            CHAR_SetLocalRotation(work->ownerNode, &ownerRotation);
        }
        if (frame == 30) {
            if (work->phoneVariant) {
                state = 18;
            } else {
                state = 12;
                sondExecuteAICACommand(0x605abU, 0, 0);
            }
        }
        handFollow = 0;
        break;
    case 3:
        if (!ownerMoving) {
            TELM_GetDialFollowPosition(work, &point, &work->dialFollowPosition, work->dialCurrentYaw);
            TELM_StartHandSequence(
                &work->cameraSequence, work->cameraNode, &point, &cameraOffscreen, 30.0f, nullptr, nullptr, 0.0f, 582, 0.0f, 0.0f, 0.5f, 30.0f, 30.0f, 0, 1);
            work->currentPeerNode = nullptr;
            work->currentPeerMode = -1;
            sondExecuteAICACommand(0x705abU, 0, 0);
            sondExecuteAICACommand(0x6abU, 0, 0);
            state = 4;
        }
        if (frame >= 43) {
            ownerRotation.x -= 36;
            ownerRotation.z -= 36;
            CHAR_SetLocalRotation(work->ownerNode, &ownerRotation);
        }
        handFollow = 0;
        break;
    case 4:
        if (!work->ownerSequence.state) {
            if (work->phoneVariant && work->coinChargeApplied == 1)
                UI_ICMoRequest(10, 1);
            point = work->ownerSplinePosition;
            TELM_StartHandSequence(
                &work->ownerSequence, work->ownerNode, &point, &ownerOffscreen, 30.0f, nullptr, nullptr, 0.0f, 582, 0.0f, 0.0f, 0.5f, 30.0f, 30.0f, 0, 1);
        }
        if (frame < 13) {
            ownerRotation.x += 36;
            ownerRotation.z += 36;
            CHAR_SetLocalRotation(work->ownerNode, &ownerRotation);
        }
        if (frame == 60)
            work->cleanup = 1;
        handFollow = 0;
        break;
    case 5:
        if (work->previousState == 8 && frame < 38) {
            UpdateRing(work);
            work->ringAudioTimer += 1.0f;
        }
        if (!cameraMoving && !work->cameraSequence.state) {
            sondExecuteAICACommand(0x705abU, 0, 0);
            CHAR_GetLocalRotation(work->cameraNode, &cameraRotation);
            cameraRotation.x = 0x4000;
            if (work->phoneVariant) {
                point.x = 0.098f;
                point.y = 0.044f;
                point.z = 0.269f;
                TELM_StartHandSequence(&work->cameraSequence, work->cameraNode, nullptr, &point, 30.0f, nullptr, &cameraRotation, 30.0f, 587, 0.0f, 24.0f, 1.0f,
                    30.0f, 30.0f, 0, 1);
                TELM_StartCameraSequence(work, &work->dialAuthStartPosition, &work->dialAuthEndPosition, 1.25f);
                state = 20;
            } else {
                TELM_GetDialFollowPosition(work, &point, &work->dialFollowPosition, work->dialCurrentYaw);
                TELM_StartHandSequence(&work->cameraSequence, work->cameraNode, nullptr, &point, 30.0f, nullptr, &cameraRotation, 30.0f, 586, 0.0f, 0.0f, 1.0f,
                    15.0f, 15.0f, 0, 1);
                TELM_StartCameraSequence(work, &work->callAuthStartPosition, &work->callAuthEndPosition, 1.25f);
                state = 7;
            }
        }
        if (frame == 38) {
            sondExecuteAICACommand(0x705abU, 0, 0);
            sondExecuteAICACommand(0x106abU, 0, 0);
            shenGetNodeByChildIdx(work->hmdl, 0)->position.y = work->receiverBaseY;
            memset(work->dialedDigits, 0, 11);
            work->dialedDigitsDirty = 1;
        }
        handFollow = 0;
        break;
    case 7:
        if (!cameraMoving && !work->cameraSequence.state) {
            work->receiverAnimTimer = 100.0f;
            sondExecuteAICACommand(0x605abU, 0, 0);
            state = 12;
        }
        handFollow = 0;
        break;
    case 8:
        SettleDial(&work->dialCurrentYaw, DialAngle(work->dialDigitIndex), &work->dialYawVelocity);
        UpdateRing(work);
        if ((work->padInput->pressedPriority & 0x200U) || ((float)(frame)) > 120.0f) {
            if (work->phoneVariant == 2) {
                sondExecuteAICACommand(0x705abU, 0, 0);
                state = 21;
            } else {
                point = work->dialHomePosition;
                CHAR_GetLocalRotation(work->cameraNode, &cameraRotation);
                cameraRotation.x = 0x4000;
                TELM_StartHandSequence(&work->cameraSequence, work->cameraNode, nullptr, &point, 30.0f, nullptr, &cameraRotation, 30.0f, 585, 0.0f, 0.0f, 1.0f,
                    30.0f, 30.0f, 0, 1);
                state = 5;
            }
            TELM_StartCameraSequence(work, &work->dialAuthStartPosition, &work->dialAuthEndPosition, 1.25f);
            work->dialDigitIndex = 5;
            work->dialCurrentYaw = DialAngle(work->dialDigitIndex);
        }
        work->ringAudioTimer += 1.0f;
        handFollow = 0;
        break;
    case 12:
        if (SettleDial(&work->dialCurrentYaw, DialAngle(work->dialDigitIndex), &work->dialYawVelocity)) {
            work->digitDisplaySideToggle = 1;
            TELM_UpdateDialDisplay(work);
        } else if (work->digitDisplaySideToggle) {
            if (++work->digitDisplayBlinkCounter > 3) {
                work->digitDisplayBlinkCounter = 0;
                work->digitDisplaySideToggle = 0;
                TELM_UpdateDialDisplay(work);
            }
        } else if (++work->digitDisplayBlinkCounter > 2) {
            work->digitDisplayBlinkCounter = 0;
            work->digitDisplaySideToggle = 1;
            TELM_UpdateDialDisplay(work);
        }
        if (!work->dialYawVelocity && !cameraMoving) {
            if (work->padInput->pressedPriority & 0x400U) {
                strcat(work->dialedDigits, kTelephoneDialStrings[work->dialDigitIndex]);
                work->dialedDigitsDirty = 1;
                TELM_GetDialFollowPosition(work, &point, &work->numberDisplayPosition, work->dialCurrentYaw);
                TELM_StartHandSequence(
                    &work->cameraSequence, work->cameraNode, nullptr, &point, 10.0f, nullptr, nullptr, 0.0f, -581, 9.0f, 90.0f, 1.1999999f, 10.0f, 10.0f, 0, 0);
                work->savedDialDigitIndex = work->dialDigitIndex;
                work->dialTargetDigitDelta = 13 - work->dialDigitIndex;
                work->dialDigitIndex = 13;
                work->dialTargetYawVelocity = 0;
                work->dialYawVelocity = 0;
                work->selectionIdleTimer = 0;
                state = 13;
            } else {
                if (work->padInput->held & 0x4000U) {
                    work->dialYawVelocity = 64808;
                    --work->dialDigitIndex;
                    if (work->cameraSequence.sequenceId != 586 && !cameraMoving) {
                        TELM_StartHandSequence(
                            &work->cameraSequence, work->cameraNode, nullptr, nullptr, 0.0f, nullptr, nullptr, 0.0f, 586, 0.0f, 0.0f, 0.9f, 30.0f, 30.0f, 0, 1);
                    } else if (!work->cameraSequence.state) {
                        const float end = SHEN_FMA(6.0f, RandomFloat(), 4.0f);
                        TELM_StartHandSequence(
                            &work->cameraSequence, work->cameraNode, nullptr, nullptr, 0.0f, nullptr, nullptr, 0.0f, 584, 0.0f, end, 0.9f, 30.0f, 30.0f, 0, 1);
                    }
                    work->selectionIdleTimer = 0;
                }
                if (work->padInput->held & 0x8000U) {
                    work->dialYawVelocity = 728;
                    ++work->dialDigitIndex;
                    if (work->cameraSequence.sequenceId != 586) {
                        TELM_StartHandSequence(
                            &work->cameraSequence, work->cameraNode, nullptr, nullptr, 0.0f, nullptr, nullptr, 0.0f, 586, 0.0f, 0.0f, 0.9f, 30.0f, 30.0f, 0, 1);
                    } else if (!work->cameraSequence.state) {
                        const float end = SHEN_FMA(6.0f, RandomFloat(), 4.0f);
                        TELM_StartHandSequence(
                            &work->cameraSequence, work->cameraNode, nullptr, nullptr, 0.0f, nullptr, nullptr, 0.0f, 584, 0.0f, end, 0.9f, 30.0f, 30.0f, 0, 1);
                    }
                    work->selectionIdleTimer = 0;
                }
                if (work->dialDigitIndex < 0) {
                    work->dialDigitIndex = 0;
                    work->dialYawVelocity = 0;
                }
                if (work->dialDigitIndex > 9) {
                    work->dialDigitIndex = 9;
                    work->dialYawVelocity = 0;
                }
            }
        }
        if (!work->dialYawVelocity && !cameraMoving && ++work->selectionIdleTimer > 90 && !work->cameraSequence.state) {
            float step;
            work->selectionIdleTimer = 90;
            step = RandomFloat() / 4.0f + 0.35f;
            if (work->cameraSequence.sequenceId != 587) {
                TELM_StartHandSequence(
                    &work->cameraSequence, work->cameraNode, nullptr, nullptr, 0.0f, nullptr, nullptr, 0.0f, 587, 0.0f, 0.0f, step, 30.0f, 30.0f, 0, 1);
            } else {
                TELM_StartHandSequence(
                    &work->cameraSequence, work->cameraNode, nullptr, nullptr, 0.0f, nullptr, nullptr, 0.0f, 587, 0.0f, 0.0f, step, 0.0f, 0.0f, 0, 1);
                if (((int32_t)(RandomFloat() * 6.0f)) == 0)
                    work->selectionIdleTimer = 0;
            }
        }
        if (cameraMoving)
            handFollow = 0;
        else
            cancelEnabled = true;
        cameraAuthUpdate = true;
        if (++work->stateTimer >= 600) {
            work->stateTimer = 0;
            work->ringAudioPhase = 1;
            work->ringAudioTimer = 0.0f;
            sondExecuteAICACommand(0x705abU, 0, 0);
            state = 8;
        }
        break;
    case 13:
        if (!work->cameraSequence.state) {
            TELM_GetDialFollowPosition(work, &point, &work->digitPopupPosition, work->dialCurrentYaw);
            TELM_StartHandSequence(
                &work->cameraSequence, work->cameraNode, nullptr, &point, 7.0f, nullptr, nullptr, 0.0f, -587, 1.0f, 8.0f, 1.0f, 10.0f, 10.0f, 0, 0);
            sondExecuteAICACommand(0x705abU, 0, 0);
            state = 14;
        }
        handFollow = 0;
        cameraAuthUpdate = true;
        break;
    case 14:
        if (!work->dialTargetYawVelocity) {
            if (!cameraMoving) {
                work->dialTargetYawVelocity = 2548;
                work->dialYawVelocity = 2548;
                sondExecuteAICACommand(0x5abU, 0, 0);
            }
        } else if (SettleDial(&(work->dialCurrentYaw), DialAngle(work->dialDigitIndex), &(work->dialYawVelocity))) {
            work->dialTargetYaw = DialAngle(work->dialTargetDigitDelta);
            work->dialTargetYawVelocity = 364;
            TELM_GetDialFollowPosition(work, &point, &work->numberDisplayPosition, DialAngle(work->dialDigitIndex));
            TELM_StartHandSequence(
                &work->cameraSequence, work->cameraNode, nullptr, &point, 15.0f, nullptr, nullptr, 0.0f, 587, 15.0f, 23.0f, 1.1999999f, 0.0f, 0.0f, 0, 0);
            sondExecuteAICACommand(0x105abU, 0, 0);
            state = 15;
        }
        handFollow = cameraMoving ? 0 : 2;
        cameraAuthUpdate = true;
        break;
    case 15:
        if (frame == 0 || frame == 1 || frame == 2) {
            work->dialTargetYawVelocity = 0;
        } else if (frame == 3 || frame == 4) {
            work->dialTargetYawVelocity = 64808;
        } else if (frame == 5) {
            work->dialTargetYawVelocity = 129616;
        } else {
            work->dialTargetYawVelocity = 194424;
            work->dialTargetDigitDelta = 0;
            work->dialDigitIndex = 5;
            work->dialCurrentYaw = DialAngle(work->dialDigitIndex);
            sondExecuteAICACommand(0x205abU, 0, 0);
            state = 16;
        }
        handFollow = 0;
        cameraAuthUpdate = true;
        break;
    case 16:
        if (SettleDial(&(work->dialTargetYaw), DialAngle(work->dialTargetDigitDelta), &(work->dialTargetYawVelocity))) {
            work->selectionIdleTimer = 0;
            sondExecuteAICACommand(0x305abU, 0, 0);
            work->active = TELM_FindDialMatch(work);
            if (work->active != -1) {
                if (work->phoneVariant)
                    work->coinChargeApplied = 0;
                TELM_GetDialFollowPosition(work, &point, &work->dialFollowPosition, 21845);
                TELM_StartHandSequence(
                    &work->cameraSequence, work->cameraNode, nullptr, &point, 15.0f, nullptr, nullptr, 0.0f, 586, 0.0f, 0.0f, 1.0f, 15.0f, 15.0f, 0, 1);
                work->dialYawVelocity = 0;
                work->dialDigitIndex = 5;
                work->dialCurrentYaw = DialAngle(work->dialDigitIndex);
                state = 17;
            } else if (strlen(work->dialedDigits) >= 10) {
                point = work->dialHomePosition;
                TELM_StartHandSequence(
                    &work->cameraSequence, work->cameraNode, nullptr, &point, 30.0f, nullptr, nullptr, 0.0f, 585, 0.0f, 0.0f, 1.0f, 30.0f, 30.0f, 0, 1);
                cachedEye.x = 0.023799999f;
                cachedEye.y = 0.6076f;
                cachedEye.z = 0.13049999f;
                cachedTarget.x = 0.015899999f;
                cachedTarget.y = RandomFloat() / 40.0f + 0.18739998f;
                cachedTarget.z = -0.0298f;
                TELM_StartCameraSequence(work, &cachedEye, &cachedTarget, 1.25f);
                work->dialYawVelocity = 0;
                work->dialDigitIndex = 5;
                work->dialCurrentYaw = DialAngle(work->dialDigitIndex);
                state = 5;
            } else {
                TELM_GetDialFollowPosition(work, &point, &work->dialFollowPosition, 21845);
                TELM_StartHandSequence(
                    &work->cameraSequence, work->cameraNode, nullptr, &point, 15.0f, nullptr, nullptr, 0.0f, 586, 0.0f, 0.0f, 1.0f, 15.0f, 15.0f, 0, 1);
                state = 12;
            }
        }
        if (cameraRotation.x > 0x4000)
            cameraRotation.x = 0;
        SettleDial(&(work->dialCurrentYaw), DialAngle(work->dialDigitIndex), &(work->dialYawVelocity));
        if ((state != 16 || frame > 30) && work->dialDigitIndex == 13) {
            work->dialDigitIndex = 5;
            work->dialYawVelocity = 728;
        }
        handFollow = 0;
        cameraAuthUpdate = true;
        break;
    case 17:
        if (work->active == -1) {
            if (work->phoneVariant == 2) {
                state = 21;
            } else {
                point = work->dialHomePosition;
                CHAR_GetLocalRotation(work->cameraNode, &cameraRotation);
                cameraRotation.x = 0x4000;
                TELM_StartHandSequence(&work->cameraSequence, work->cameraNode, nullptr, &point, 30.0f, nullptr, &cameraRotation, 30.0f, 585, 0.0f, 0.0f, 1.0f,
                    30.0f, 30.0f, 0, 1);
                cachedEye.x = 0.023799999f;
                cachedEye.y = 0.6076f;
                cachedEye.z = 0.13049999f;
                cachedTarget.x = 0.015899999f;
                cachedTarget.y = RandomFloat() / 40.0f + 0.18739998f;
                cachedTarget.z = -0.0298f;
                TELM_StartCameraSequence(work, &cachedEye, &cachedTarget, 1.25f);
                work->dialYawVelocity = 0;
                work->dialDigitIndex = 5;
                work->dialCurrentYaw = DialAngle(work->dialDigitIndex);
                state = 5;
            }
        }
        handFollow = 0;
        break;
    case 18:
        if (!work->cameraSequence.state) {
            Vector3 from;
            from = work->alternateReceiverPosition;
            TELM_GetDialFollowPosition(work, &point, &work->dialFollowPosition, work->dialCurrentYaw);
            CHAR_GetLocalRotation(work->cameraNode, &cameraRotation);
            cameraRotation.x = work->savedCameraRot.x;
            TELM_StartHandSequence(
                &work->cameraSequence, work->cameraNode, &from, &point, 30.0f, nullptr, &cameraRotation, 30.0f, 582, 0.0f, 0.0f, 0.5f, 30.0f, 30.0f, 1, 1);
            sondExecuteAICACommand(0x206abU, 0, 0);
            sondExecuteAICACommand(0x605abU, 0, 0);
            state = 12;
            TELM_StartCameraSequence(work, &work->callAuthStartPosition, &work->callAuthEndPosition, 1.25f);
            if (!work->coinChargeApplied) {
                UI_ICMoRequest(-10, 1);
                work->coinChargeApplied = 1;
            }
        }
        handFollow = 0;
        break;
    case 20:
        if (!work->cameraSequence.state) {
            point = work->alternateReceiverPosition;
            TELM_StartHandSequence(
                &work->cameraSequence, work->cameraNode, nullptr, &point, 30.0f, nullptr, nullptr, 0.0f, 587, 0.0f, 24.0f, 0.5f, 30.0f, 30.0f, 0, 1);
            work->dialDigitIndex = 5;
            work->dialCurrentYaw = DialAngle(work->dialDigitIndex);
            state = 18;
            sondExecuteAICACommand(0x306abU, 0, 0);
        }
        handFollow = 0;
        cameraAuthUpdate = true;
        break;
    case 21:
        CHAR_SetLocalRotation(work->ownerNode, &work->savedOwnerRot);
        CHAR_SetLocalRotation(work->cameraNode, &work->savedCameraRot);
        TELM_StartCameraSequence(work, &work->dialAuthStartPosition, &work->dialAuthEndPosition, 1.0f);
        point = work->ownerSplinePosition;
        TELM_StartHandSequence(
            &work->ownerSequence, work->ownerNode, &ownerOffscreen, &point, 30.0f, nullptr, nullptr, 0.0f, -588, 0.0f, 0.0f, 0.5f, 30.0f, 30.0f, 0, 1);
        state = 3;
        handFollow = 0;
        break;
    }
    if (handFollow == 1 || handFollow == 2) {
        TELM_GetDialFollowPosition(work, &point, handFollow == 1 ? &work->dialFollowPosition : &work->digitPopupPosition, work->dialCurrentYaw);
        CHAR_SetLocalPosition(work->cameraNode, &point);
        CHAR_SetLocalRotation(work->cameraNode, &cameraRotation);
    }
    if ((state == 12 || state == 8 || state == 17) && !work->cameraSequence.state) {
        const int32_t sequence = 582 + ((int32_t)(RandomFloat() * 2.0f));
        const float step = RandomFloat() / 4.0f + 0.59999996f;
        TELM_StartHandSequence(
            &work->cameraSequence, work->cameraNode, nullptr, nullptr, 0.0f, nullptr, nullptr, 0.0f, sequence, 0.0f, 0.0f, step, 30.0f, 30.0f, 0, 1);
    }
    if (cameraAuthUpdate && cachedEye.x != work->defaultReceiverPosition.x && cachedEye.y != work->defaultReceiverPosition.y &&
        cachedEye.z != work->defaultReceiverPosition.z && cachedTarget.x != work->defaultReceiverRotation.x &&
        cachedTarget.y != work->defaultReceiverRotation.y && cachedTarget.z != work->defaultReceiverRotation.z) {
        cachedTarget = work->callAuthEndPosition;
        cachedTarget.y += RandomFloat() / 40.0f + -0.012499999f;
        TELM_StartCameraSequence(work, &work->callAuthStartPosition, &cachedTarget, 1.25f);
    } else {
        work->receiverAnimTimer = 0.0f;
    }
    if (cancelEnabled && (work->padInput->pressedPriority & 0x200U)) {
        if (!strlen(work->dialedDigits)) {
            state = 21;
        } else {
            point = work->dialHomePosition;
            if (work->phoneVariant == 2) {
                state = 21;
            } else {
                CHAR_GetLocalRotation(work->cameraNode, &cameraRotation);
                cameraRotation.x = 0x4000;
                TELM_StartHandSequence(&work->cameraSequence, work->cameraNode, nullptr, &point, 30.0f, nullptr, &cameraRotation, 30.0f, 585, 0.0f, 0.0f, 1.0f,
                    30.0f, 30.0f, 0, 1);
                state = 5;
            }
            TELM_StartCameraSequence(work, &work->dialAuthStartPosition, &work->dialAuthEndPosition, 1.25f);
        }
    }
    work->state = state;
    work->stateFrame = frame + 1;
}

#endif

#endif
