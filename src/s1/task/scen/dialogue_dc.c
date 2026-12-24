#include "shenmue_dc.h"
#define ENUM_VALUE(type, name) name

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/scen/scen_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/cycle_man_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/player_control_dc.h"
#include "s1/input_dc.h"
#include "s1/initialization_dc.h"
#include "s1/subtitles_dc.h"
#include "s1/ui_dc.h"
#include "s1/task/conv_dc.h"
#include "s1/task/padc_dc.h"
#include "platform/dc/sdk_dc.h"
#include <string.h>

int32_t g_bGlobalFlag = 0;
ScenConversationWork g_scenConversationWork = SHEN_ZERO;
int32_t g_scenConversationCameraOverride = 0;

void SCNT_Core(ScenRuntimeObject *object) {
    int32_t event[2];
    int16_t slotOffset;
    ScntScriptSlot *slot;
    g_scenarioFunctionWork->u.flagBytes[2] |= 0x80U;
    if (!(g_scenarioFunctionWork->u.flagBytes[2] & 0x20U)) {
        if (!cpctIsTatehizaStateActive() && ((uint8_t)(UI_GetInputMode())) == 7 && (!(g_inputState.slots[0].held & 0x80U) || CAME_GetAuthorGameState()) &&
            !(object->u.runtimeFlagBytes[0] & 0x80U) && object->runtimeState != 3 && !(object->u.runtimeFlagBytes[3] & 2U)) {
            g_scenarioFunctionWork->u.flagBytes[2] |= 0x20U;
            UI_ICONRequestNotification(0x100, 0, 0, 1);
        }
    } else if (cpctIsTatehizaStateActive() || ((uint8_t)(UI_GetInputMode())) != 7 || ((g_inputState.slots[0].held & 0x80U) && !CAME_GetAuthorGameState()) ||
        (object->u.runtimeFlagBytes[0] & 0x80U) || object->runtimeState == 3 || (object->u.runtimeFlagBytes[3] & 2U)) {
        g_scenarioFunctionWork->u.flagBytes[2] &= 0xdfU;
        UI_ICONRequestNotification(0x100, 0, 0, 2);
    }
    if (object->u.bits.bit28) {
        if (!((uint8_t)(UI_ICSpIsIdle()))) {
            if (object->u.runtimeFlagBytes[3] & 8U)
                return;
            object->selectorValues[0] = 0;
        } else {
            object->u.runtimeFlagBytes[3] &= 0xf7U;
            object->selectorValues[0] = UI_ICSpGetSelectedHelpToken();
            if (object->selectorValues[0] == -1)
                return;
        }
    }
    if (object->u.bits.bit29) {
        if (!((uint8_t)(UI_ICSpActionMenuComplete())))
            return;
        object->u.runtimeFlagBytes[3] &= 0xf7U;
        object->selectorValues[0] = UI_ICSpActionMenuResult();
        if (object->selectorValues[0] == -1)
            return;
    }

    if ((object->u.runtimeFlagBytes[1] & 8U) || (object->u.runtimeFlagBytes[0] & 0x12U)) {
        if (SCNF_DequeueRelationEvent(event) < 1 && !(object->u.runtimeFlagBytes[1] & 0x80U))
            return;
        if (((uint32_t)(event[0])) != object->name)
            return;
        if (event[1] != -2 && event[1] != -8) {
            object->u.runtimeFlagBytes[1] &= 0xf7U;
            return;
        }
        if (event[1] == -2) {
            object->u.runtimeFlagBytes[0] &= 0xfdU;
            ryoReleaseControlBlock();
            return;
        }
        if (event[1] == -8) {
            object->u.runtimeFlagBytes[0] &= 0xefU;
            object->u.runtimeFlagBytes[0] |= 8U;
            return;
        }
    }
    if ((g_scenarioFunctionWork->u.flagBytes[3] & 0x30U) == 0x30U)
        convUpdateCameraPos((g_scenarioFunctionWork->u.flagBytes[3] & 8U) != 0);
    if (object->u.runtimeFlagBytes[1] & 0x10U) {
        if (SCNF_DequeueRelationEvent(event) < 1 && !(object->u.runtimeFlagBytes[1] & 0x80U))
            return;
        object->u.runtimeFlagBytes[1] &= 0xefU;
        if (object->u.runtimeFlagBytes[3] & 2U) {
            g_scenarioFunctionWork->u.flagBytes[3] |= 8U;
            g_scnfCueStartTicks = *((volatile uint32_t *)(kTimerCounterRegister)) - g_scnfDeltaTime;
        }
    }
    if ((PADC_GetInput(((PadCaptureEntry *)(g_scenarioFunctionWork->currentPadEntry)))->pressedPriority & 0x200U) && SCNT_CanSkipLine(object)) {
        if (((uint8_t)(GetDialogueMode())) == 1 && !(g_scenarioFunctionWork->u.flagBytes[2] & 8U)) {
            const MapControlData *control;
            shenForceClearCurrentSubtitles(nullptr);
            control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
            SCNT_ForceSubtitleDisplay(control->scenarioTask);
            if (object->lastLine) {
                SCNT_ShowNativeSubtitle(
                    g_scenarioFunctionWork->scenarioTask, 1, ((const char *)(object->fileHeader + object->lastLine->textOffset)), object->subtitleSpeakerClass);
                object->u.runtimeFlagBytes[2] |= 8U;
            }
            g_scenarioFunctionWork->u.flagBytes[2] |= 8U;
            g_scntFrameTimer = 15;
        } else {
            uint32_t ticks;
            float elapsed;
            float remainder;
            shenForceClearCurrentSubtitles(nullptr);
            ticks = g_scnfCueStartTicks - *((volatile uint32_t *)(kTimerCounterRegister));
            elapsed = ((float)(((int32_t)(ticks))));
            if (((int32_t)(ticks)) < 0)
                elapsed += 4.2949673e+09f;
            elapsed /= 12500000.0f;
            remainder = g_scenarioFunctionWork->timelineCursor->time - elapsed;
            g_scenarioTaskSubtitleTime += remainder - g_scenarioTaskSubtitleTime;
            g_scntFrameTimer = 15;
            goto timeline_cleanup;
        }
    } else if (g_scntFrameTimer > 0) {
        --g_scntFrameTimer;
    }
    if (object->u.runtimeFlagBytes[3] & 2U) {
        if (object->u.runtimeFlagBytes[2] & 4U) {
            int32_t index;
            if (SCEN_HasActiveScript() && !GetScenarioGate() && !(g_scenarioFunctionWork->u.flagBytes[2] & 4U)) {
                const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
                if (CHID_Find(control->scenarioTask, object->name))
                    object->u.runtimeFlagBytes[0] |= 4U;
            }
            object->u.runtimeFlagBytes[0] &= 0xfbU;
            g_scenarioFunctionWork->u.flagBytes[2] &= 0xfbU;
            for (index = 0; index < object->pendingCommandCount; ++index) {
                ScenPendingCommand *command = &(object->pendingCommands[index]);
                if (command->command == 20) {
                    SCNF_LogCameraPoint(object, command->command, ((Vector3 *)(command->argument)));
                } else {
                    SCNF_LogStateChange(object, command->command);
                    if (command->command == -1)
                        object->u.runtimeFlagBytes[1] |= 8U;
                }
            }
            object->pendingCommandCount = 0;
            object->u.runtimeFlagBytes[2] &= 0xfbU;
            for (;;) {
                uint32_t ticks;
                float elapsed;
                ScenTimelineEntry *const entry = g_scenarioFunctionWork->timelineCursor;
                if (!entry->payload) {
                    if (!entry->command)
                        return;
                    if ((entry->command & 0xf000U) == 0x3000U) {
                        const uint32_t command = entry->command;
                        if ((command > 0x3013U && command < 0x301eU) || (command > 0x3077U && command < 0x3082U))
                            CONV_SetCameraTarget(0, object->locations + command - (command < 0x3078U ? 20 : 120) - 0x3000);
                        SCNF_LogStateChange(object, g_scenarioFunctionWork->timelineCursor->command & 0xfffU);
                        g_scenarioFunctionWork->u.flagBytes[3] &= 0xf7U;
                        object->u.runtimeFlagBytes[1] |= 0x10U;
                        g_scnfDeltaTime = *((volatile uint32_t *)(kTimerCounterRegister)) - g_scnfCueStartTicks;
                        ++g_scenarioFunctionWork->timelineCursor;
                        return;
                    }
                    if ((entry->command & 0xf000U) == 0x6000U) {
                        SetStatOrNotebookFlag(entry->command & 0xfffU, 1);
                    } else if (entry->command == 0xfc00) {
                        g_scenarioFunctionWork->u.flagBytes[3] &= 0xf7U;
                        object->u.runtimeFlagBytes[1] |= 0x10U;
                        g_scnfDeltaTime = *((volatile uint32_t *)(kTimerCounterRegister)) - g_scnfCueStartTicks;
                        ++g_scenarioFunctionWork->timelineCursor;
                        return;
                    }
                } else {
                    const char *text;
                    object->activeLineOrMarker = entry->payload;
                    object->lastLine = object->activeLineOrMarker;
                    text = ((const char *)(object->fileHeader + object->activeLineOrMarker->textOffset));
                    if (!(object->u.bits.bit24)) {
                        CVWKRuntimeSlot *voice = nullptr;
                        const MapControlData *control;
                        Character *ryo;
                        if (object->activeLineOrMarker->voiceOffset)
                            voice = ProcessSubtitleFile(((const char *)(object->fileHeader + object->activeLineOrMarker->voiceOffset)),
                                g_scenarioFunctionWork->timelineCursor->command, 1, nullptr);
                        control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
                        ryo = control->ryo;
                        object->subtitleSpeakerClass = ryo == CHID_Find(g_scenarioFunctionWork->scenarioTask, g_scenarioFunctionWork->timelineCursor->command);
                        if (!voice) {
                            SCNT_ShowNativeSubtitle(g_scenarioFunctionWork->scenarioTask, 1, text, object->subtitleSpeakerClass);
                            object->u.runtimeFlagBytes[2] |= 8U;
                        }
                        if (!(g_scenarioFunctionWork->u.flagBytes[3] & 0x10U)) {
                            g_scenConversationCameraOverride = 0;
                            g_scenarioFunctionWork->u.flagBytes[3] |= 0x10U;
                            g_scnfCueStartTicks = *((volatile uint32_t *)(kTimerCounterRegister));
                            if (g_scenarioFunctionWork->u.flagBytes[3] & 0x20U) {
                                g_scenarioFunctionWork->u.flagBytes[3] |= 8U;
                                CONV_ConfigureCamera(object->conversationCameraConfig[1], object->conversationCameraConfig[0],
                                    object->conversationCameraConfig[2], object->conversationCameraConfig[3]);
                                CONV_SetCameraParameter(object->conversationCameraMode, 0);
                                convStartConversationCamera(g_scenConversationMarkers);
                            }
                        }
                        if (!voice && g_scenarioFunctionWork->timelineCursor->command) {
                            Character *const speaker = CHID_Find(g_scenarioFunctionWork->scenarioTask, g_scenarioFunctionWork->timelineCursor->command);
                            if (speaker) {
                                void *const lipWork = CLIP_GetWork(speaker);
                                if (lipWork) {
                                    scnfGenerateLipCues(object);
                                    *((ScenLipCue **)(lipWork)) = g_scenarioFunctionWork->generatedLipCues;
                                }
                            }
                        }
                    }
                }
                ++g_scenarioFunctionWork->timelineCursor;
                ticks = g_scnfCueStartTicks - *((volatile uint32_t *)(kTimerCounterRegister));
                elapsed = ((float)(((int32_t)(ticks))));
                if (((int32_t)(ticks)) < 0)
                    elapsed += 4.2949673e+09f;
                elapsed /= 12500000.0f;
                elapsed += g_scenarioTaskSubtitleTime;
                if (g_scenarioFunctionWork->timelineCursor->time > elapsed)
                    return;
            }
        }
        {
            const uint32_t ticks = g_scnfCueStartTicks - *((volatile uint32_t *)(kTimerCounterRegister));
            float elapsed = ((float)(((int32_t)(ticks))));
            if (((int32_t)(ticks)) < 0)
                elapsed += 4.2949673e+09f;
            elapsed /= 12500000.0f;
            elapsed += g_scenarioTaskSubtitleTime;
            if (g_scenarioFunctionWork->timelineCursor->time > elapsed)
                return;
        }
    timeline_cleanup:
        if (g_scenarioFunctionWork->u.flagBytes[2] & 8U) {
            g_scenarioFunctionWork->u.flagBytes[2] &= 0xf7U;
            object->lastLine = nullptr;
        }
        if (object->u.runtimeFlagBytes[2] & 8U) {
            SCNT_DisableSubtitles(g_scenarioFunctionWork->scenarioTask);
            object->u.runtimeFlagBytes[2] &= 0xf7U;
        }
        if (g_scenarioFunctionWork->timelineCursor->command) {
            object->u.runtimeFlagBytes[2] |= 4U;
            return;
        }
        object->u.runtimeFlagBytes[3] &= 0xfdU;
        object->u.runtimeFlagBytes[1] &= 0xfeU;
        g_scnfInteractionBlocked = 0;
        if (g_scenarioFunctionWork->u.flagBytes[3] & 0x10U) {
            if (g_scenarioFunctionWork->u.flagBytes[3] & 0x20U)
                convEndConversationCamera();
            g_scenarioFunctionWork->u.flagBytes[3] &= 0xefU;
            g_scenarioFunctionWork->u.flagBytes[3] &= 0xf7U;
        }
    }
    if (object->runtimeState == 3 && !(object->u.runtimeFlagBytes[1] & 0x20U))
        return;
    slotOffset = ((int16_t)(object->scriptSlot * sizeof(ScntScriptSlot)));
    slot = ((ScntScriptSlot *)(((SHEN_BYTE *)(g_scntScriptSlots)) + slotOffset));
    if (!(object->u.runtimeFlagBytes[2] & 0x10U) && object->runtimeState != 6 && object->runtimeState != 7 && object->runtimeState != 4 &&
        object->runtimeState != 8 && object->runtimeState != 0) {
        if (object->scriptSlot < 0x180U) {
            if (!SCNT_CheckObjectStillLoaded(object, "CheckIf"))
                return;
            g_scenConditionalFlow = ScanScenConditionalFlow(object);
            if (!g_scenConditionalFlow) {
                object->runtimeState = 0;
            } else if (((uint32_t)(g_scenConditionalFlow - object->scriptStart)) != slot->selectedStateOffset) {
                object->instructionPtr = object->scriptStart;
                slot->reentryOffset = 0;
                slot->selectedStateOffset = 0;
                slot->resumeOffset = 0;
                slot->waitOffset = 0;
                object->runtimeState = 0;
                object->u.runtimeFlagBytes[2] |= 0x10U;
                RunScenBytecode(object);
                return;
            }
        } else if (object->runtimeState != 5) {
            object->runtimeState = 0;
            slot->waitOffset = 0;
        }
    }
    if (object->runtimeState == 5 && !(object->u.bits.bit30)) {
        object->u.runtimeFlagBytes[3] &= 0xfeU;
        if (!g_scenInteractionInput.playerInputMode) {
            if (g_scenInteractionInput.reserved07)
                return;
            if (!(g_scenarioFunctionWork->u.flagBytes[2] & 0x20U) && !(object->u.runtimeFlagBytes[0] & 0x80U) && !cpctIsTatehizaStateActive()) {
                UI_ICONRequestNotification(0x100, 0, 0, 1);
                g_scenarioFunctionWork->u.flagBytes[2] |= 0x20U;
            }
            if (filmGetTaskFlag()) {
                if (!SCNT_CheckObjectStillLoaded(object, "PressButton"))
                    return;
                g_scnfInteractionBlocked = 1;
                ryoBlockControl();
                object->u.runtimeFlagBytes[1] &= 0xbfU;
                object->u.runtimeFlagBytes[0] &= 0xbfU;
                object->u.runtimeFlagBytes[0] &= 0xdfU;
                g_scenarioFunctionWork->u.flagBytes[1] &= 0xbfU;
                UI_ICONRequestNotification(0x100, 0, 0, 2);
                g_scenarioFunctionWork->u.flagBytes[2] &= 0xdfU;
                object->conversationCameraMode = -1;
            } else {
                uint32_t ticks;
                float elapsed;
                if (!(object->u.runtimeFlagBytes[1] & 0x40U))
                    return;
                if (((g_scenarioFunctionWork->u.flagBytes[1] & 0x40U) || (object->u.runtimeFlagBytes[0] & 0x80U)) && ((uint8_t)(UI_GetInputMode())) == 7) {
                    object->u.runtimeFlagBytes[1] &= 0xbfU;
                    g_scenarioFunctionWork->u.flagBytes[1] &= 0xbfU;
                    object->u.runtimeFlagBytes[0] |= 0x40U;
                    object->u.runtimeFlagBytes[0] |= 0x20U;
                    if (CAME_GetAuthorGameState()) {
                        object->u.runtimeFlagBytes[0] |= 0x10U;
                        SCNF_LogStateChange(object, -8);
                    }
                    if (g_scenarioFunctionWork->u.flagBytes[3] & 0x40U) {
                        g_scenarioFunctionWork->u.flagBytes[3] &= 0xbfU;
                        shenUpdateInputsInto(((PadCaptureEntry *)(g_scenarioFunctionWork->restorePadEntry)));
                    }
                    SetNewAuthorGameState(0);
                    return;
                }
                if (!(object->u.runtimeFlagBytes[0] & 0x40U)) {
                    object->u.runtimeFlagBytes[0] |= 0x40U;
                    g_scenConfirmPromptTicks = *((volatile uint32_t *)(kTimerCounterRegister));
                    return;
                }
                if (object->u.runtimeFlagBytes[0] & 0x20U)
                    return;
                ticks = g_scenConfirmPromptTicks - *((volatile uint32_t *)(kTimerCounterRegister));
                elapsed = ((float)(((int32_t)(ticks))));
                if (((int32_t)(ticks)) < 0)
                    elapsed += 4.2949673e+09f;
                elapsed *= 30.0f;
                elapsed /= 12500000.0f;
                if (elapsed < 150.0f || ((uint8_t)(UI_GetInputMode())) != 7)
                    return;
                object->u.runtimeFlagBytes[0] |= 0x10U;
                SCNF_LogStateChange(object, -8);
                SetNewAuthorGameState(0);
                if (g_scenarioFunctionWork->u.flagBytes[3] & 0x40U) {
                    g_scenarioFunctionWork->u.flagBytes[3] &= 0xbfU;
                    shenUpdateInputsInto(((PadCaptureEntry *)(g_scenarioFunctionWork->restorePadEntry)));
                }
                object->u.runtimeFlagBytes[0] |= 0x20U;
                return;
            }
        } else {
            if (!g_scenVehicleConversationPending || !SCNT_CheckObjectStillLoaded(object, "VehSpeak"))
                return;
            g_bGlobalFlag = 1;
        }
        if (object->scriptSlot < 0x1a0U) {
            if (!(object->u.runtimeFlagBytes[1] & 0x20U) || (object->u.runtimeFlagBytes[2] & 0x20U)) {
                object->instructionPtr += 3;
            } else {
                SHEN_BYTE *instruction = object->scriptStart + slot->waitOffset;
                uint32_t offset = ((uint8_t)(instruction[0])) << 16U | ((uint8_t)(instruction[1])) << 8U | ((uint8_t)(instruction[2]));
                instruction += 3;
                if (offset & 0x800000U)
                    offset |= 0xff000000U;
                if (!offset) {
                    object->savedInstructionPtr = nullptr;
                    object->instructionPtr = instruction;
                } else {
                    object->u.runtimeFlagBytes[2] |= 0x80U;
                    object->savedInstructionPtr = instruction;
                    object->instructionPtr = instruction + ((int32_t)(offset));
                }
                object->u.runtimeFlagBytes[1] &= 0xdfU;
            }
        }
    }
    g_scenarioTaskSubtitleTime = 0.0f;
    g_scntFrameTimer = 15;
    object->u.runtimeFlagBytes[0] &= 0xf7U;
    object->u.runtimeFlagBytes[2] |= 0x10U;
    g_scenarioFunctionWork->randomBranchCount = 0;
    if (SCNT_CheckObjectStillLoaded(object, "FreeConvSeq"))
        RunScenBytecode(object);
}

int32_t SCEN_HasActiveScript() {
    const ScenRuntimeObject *const active = g_scenarioFunctionWork->activeObject;
    return active && !(active->u.runtimeFlagBytes[0] & 8U);
}

int32_t SCNT_CanSkipLine(ScenRuntimeObject *object) {
    return GetDialogueMode() != 0 && g_scntFrameTimer < 1 && !(object->u.runtimeFlagBytes[0] & 4U) && !(g_scenarioFunctionWork->u.flagBytes[2] & 0x10U);
}

void SCNT_ShowNativeSubtitle(Task *scenario, int32_t encoding, const char *text, uint32_t speakerClass) {
    SCNT_ShowSubtitleText(scenario, encoding, text, speakerClass);
}

void SCNT_ForceSubtitleDisplay(Task *scenario) {
    ScenarioTaskData *const data = ((ScenarioTaskData *)(HLib_GetTaskDataForTask(scenario)));
    data->dialogue.reader.flags |= 0x40U;
}

void SCNF_LogCameraPoint(ScenRuntimeObject *object, int32_t command, const Vector3 *point) {
    uint32_t event[3] = {0};
    event[0] = object->name;
    event[1] = ((uint32_t)(command));
    event[2] = ((uintptr_t)(point));
    EnqueueScenarioRelationData(g_scenarioFunctionWork->scnaRelationHandle, event, sizeof(event));
}

void SetStatOrNotebookFlag(int32_t flag, int32_t state) {
    if (flag < 0x400) {
        uint8_t *byte = &(g_scenarioFunctionWork->globalFlagBits[flag >> 3]);
        const uint8_t mask = ((uint8_t)(1U << (((uint32_t)(flag)) & 7U)));
        if (state)
            (*byte) |= mask;
        else
            (*byte) &= ((uint8_t)(~mask));
    }
}

int32_t SCNT_CheckObjectStillLoaded(ScenRuntimeObject *object, const char *unused0) {
    uint32_t identifier;
    void *record;
    int32_t state = GetFirstScenarioRecord(&identifier, &record);
    while (state) {
        const ScenDefinitionRecord *const definition = ((const ScenDefinitionRecord *)(record));
        record = ((void *)(((uintptr_t)(definition)) + 0x10U + definition->scriptOffset));
        if (identifier == object->name && definition->name == object->name && record == object->scriptStart)
            break;
        state = GetNextScenarioRecord(&identifier, &record);
    }
    if (!state) {
        if (object == g_scenarioFunctionWork->activeObject)
            ResetScenScriptRuntimeState();
        memset(object, 0, sizeof(*object));
    }
    return state;
}

#elif SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/scen/retail_dc.h"
#include "s1/task/scen/flags_retail_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/cycle_man_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/mmtk_dc.h"
#include "s1/task/srch_dc.h"
#include "s1/task/padc_dc.h"
#include "s1/player_control_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/subtitles_dc.h"
#include "s1/face_dc.h"
#include "s1/motion_dc.h"
#include "s1/motion_sequence_dc.h"
#include "s1/ui_state_retail_dc.h"
#include "s1/initialization_dc.h"
#include <string.h>

int32_t g_bGlobalFlag = 0;
int32_t g_scnfForceStateDecode = 0;
ScenConversationWork g_scenConversationWork = SHEN_ZERO;
void ResetScenParticipantHandFaceState(uint32_t name, int32_t mode);
void scnfGenerateLipCues(ScenRuntimeObject *object);
bool filmGetTaskFlag();
#define ScntSlot(object) (*((ScntScriptSlot *)(((SHEN_BYTE *)(&g_scntScriptSlots[0])) + ((int16_t)((object).scriptSlot * sizeof(ScntScriptSlot))))))

#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#if SHENMUE_IS_DEMO
#include "s1/task/scen/scen_dc.h"
#else
#include "s1/task/scen/retail_dc.h"
#endif
#include "s1/task/char_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/subtitles_dc.h"
#include "platform/dc/sdk_dc.h"
#include <string.h>
#if SHENMUE_IS_S1
typedef ScntConversationCue ScenConversationCue;
#endif
#if SHENMUE_IS_S1
#define ScenCueDuration(cue) ((cue).durationSeconds)
#define ScenCueSpeaker(cue) ((cue).actor0)
#define ScenCueListener(cue) ((cue).actor1)
#else
#define ScenCueDuration(cue) ((cue).duration)
#define ScenCueSpeaker(cue) ((cue).speaker)
#define ScenCueListener(cue) ((cue).listener)
#endif

#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_DEMO) && (SHENMUE_IS_DC && SHENMUE_IS_S1)

static bool ScntObjectStillLoaded(ScenRuntimeObject *object, const char *reason) {
    uint32_t name;
    void *record;
    int32_t found;
    if (SCEN_IsExplicitlyRequested(object->name) || (g_scenarioFunctionWork->activeObject->u.bits.bit30))
        return true;

    found = GetFirstScenarioRecord(&name, &record);
    while (found) {
        const ScenDefinitionRecord *const definition = ((const ScenDefinitionRecord *)(record));
        record = ((void *)(((const SHEN_BYTE *)(definition)) + 0x10 + definition->scriptOffset));
        if (name == object->name && definition->name == object->name && ((const SHEN_BYTE *)(record)) == object->scriptStart)
            break;
        found = GetNextScenarioRecord(&name, &record);
    }
    if (!found) {
        if (object == g_scenarioFunctionWork->activeObject)
            ResetScenScriptRuntimeState_s1();
        memset(object, 0, sizeof(*object));
    }
    return found;
}

#endif
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

SHEN_BYTE *BuildScenConversationMarkers(ScenRuntimeObject *object, SHEN_BYTE *instruction) {
    float leadingDuration;
    uint8_t referencedSlots[kScenObjectCapacity];
    uint32_t previousName;
    uint32_t nameOverride;
    uint32_t listenerOverride;
    uint8_t cueFlags;
    uint8_t matrixCueSet;
    int8_t lineCode;
    int8_t listenerCode;
    float currentTime;
    ScenConversationCue *cue;
    ScenConversationCue *end;
    ScenTimelineEntry *entry;
    previousName = 0;
    nameOverride = 0;
    listenerOverride = 0;
    cueFlags = 0;
    matrixCueSet = 0;
    lineCode = 0;
    listenerCode = 0;
    currentTime = 0.0f;
    leadingDuration = 0.0f;
    if (object->participants) {
        if (g_scenarioFunctionWork->conversationSpeakerAlias)
            nameOverride = ((const uint32_t *)(object->participants))[g_scenarioFunctionWork->conversationSpeakerAlias - 'A'];
        if (g_scenarioFunctionWork->conversationListenerAlias)
            listenerOverride = ((const uint32_t *)(object->participants))[g_scenarioFunctionWork->conversationListenerAlias - 'A'];
#if SHENMUE_IS_DEMO
        g_scenarioFunctionWork->conversationListenerAlias = 0;
        g_scenarioFunctionWork->conversationSpeakerAlias = 0;
#endif
    }
    g_scenarioFunctionWork->u.flagBytes[3] &= 0xdfU;
    cue = g_scenConversationMarkers;
    g_scenarioFunctionWork->timelineCursor = entry = g_scenDialogueTables.entries;
    g_scenConversationWork.prelude.state.referencedObjectCount = 0;
    g_scenConversationWork.prelude.state.referencedCharacterCount = 0;
    memset(referencedSlots, 0, sizeof(referencedSlots));
    end = g_scenConversationMarkers + sizeof(g_scenConversationMarkers) / sizeof((g_scenConversationMarkers)[0]) - 1;
    for (;;) {
        uint32_t index;
        float duration;
        uint32_t speakerName;
        uint32_t listenerName;
        Character *speaker;
        Character *listener;
        ScenLineEntry *line;
        const uint8_t opcode = ((uint8_t)(*instruction++));
        switch (opcode & 0xf0U) {
        case 0x20:
            index = (opcode & 0x0fU) << 8U | ((uint8_t)(*instruction++));
            break;
        case 0x30: {
            uint32_t event;
            entry->time = currentTime;
            entry->command = opcode << 8U | ((uint8_t)(*instruction++));
            entry->payload = nullptr;
            event = entry->command & 0xfffU;
            if ((event >= 20 && event < 30) || (event >= 120 && event < 130)) {
#if SHENMUE_IS_S1
                g_scenarioFunctionWork->u.flagBytes[2] |= 4U;
                cueFlags |= 2U;
                CONV_SetCameraTarget(0, object->locations + (entry->command - (entry->command < 0x3078U ? 20 : 120) - 0x3000));
#else
                g_scenarioFunctionWork->u.flagBytes[1] |= 0x40U;
                cueFlags |= 2U;
#endif
            }
            ScenCueDuration(cue[-1]) += kScenTimelineFrameStep;
            ++entry;
            currentTime += kScenTimelineFrameStep;
            continue;
        }
        case 0x40: {
            uint32_t offset;
            if (g_scenConditionResult)
                continue;
            offset = (opcode & 0x0fU) << 8U | ((uint8_t)(*instruction++));
            if (offset & 0x800U)
                offset |= 0xfffff000U;
            instruction += ((int32_t)(offset));
            continue;
        }
        case 0x50: {
            uint32_t offset = (opcode & 0x0fU) << 8U | ((uint8_t)(*instruction++));
            if (offset & 0x800U)
                offset |= 0xfffff000U;
            instruction += ((int32_t)(offset));
            continue;
        }
        case 0x60:
            entry->time = currentTime;
            entry->command = opcode << 8U | ((uint8_t)(*instruction++));
            entry->payload = nullptr;
            ++entry;
            continue;
        case 0:
        case 0x70:
            ++instruction;
            continue;
        case 0x90:
            ++instruction;
#if SHENMUE_IS_S1
            if (!object->u.bits.bit22 && !object->u.bits.bit23 && !object->u.bits.bit30 && object->scriptSlot < 325U) {
                ScntScriptSlot *const slot = ((ScntScriptSlot *)(((SHEN_BYTE *)(&g_scntScriptSlots[0])) + ((int16_t)(object->scriptSlot * sizeof(ScntScriptSlot)))));
                slot->resumeOffset = ((uint16_t)(instruction - object->scriptStart));
                object->walkAwayReply = nullptr;
            }
            object->u.bits.bit8 = 1;
#else
            if (!(object->u.runtimeFlagBytes[2] & 0xa0U) && !(object->u.runtimeFlagBytes[3] & 0x40U) && object->scriptSlot < 416U) {
                ScntScriptSlot *const slot = ((ScntScriptSlot *)(((SHEN_BYTE *)(&g_scntScriptSlots[0])) + ((int16_t)(object->scriptSlot * sizeof(ScntScriptSlot)))));
                slot->resumeOffset = ((uint16_t)(instruction - object->scriptStart));
            }
            object->u.runtimeFlagBytes[0] |= 0x80U;
#endif
            continue;
        case 0xc0:
            switch (opcode & 0x0fU) {
            case 1:
                g_scenarioFunctionWork->conversationSpeakerAlias = *instruction++;
                break;
            case 2:
                g_scenarioFunctionWork->conversationListenerAlias = *instruction++;
                break;
            case 3:
                object->conversationCameraConfig[0] = ((int8_t)(*instruction++));
                break;
            case 4:
                object->conversationCameraConfig[1] = ((int8_t)(*instruction++));
                break;
            case 5:
                object->conversationCameraConfig[2] = ((int8_t)(*instruction++));
                break;
            case 6:
                object->conversationCameraConfig[3] = ((int8_t)(*instruction++));
                break;
            case 7:
                object->conversationCameraMode = ((int8_t)(*instruction++));
                break;
            default:
                ++instruction;
                break;
            }
            continue;
        case 0xd0: {
            uint32_t offset = ((uint8_t)(*instruction++)) << 8U;
            offset += ((uint8_t)(*instruction++));
            offset += (opcode & 0x0fU) << 16U;
            if (offset & 0x80000U)
                offset |= 0xfff00000U;
            instruction += ((int32_t)(offset));
            continue;
        }
        case 0xe0: {
            int32_t branch;
            const uint8_t count = ((uint8_t)(*instruction++));
            if (opcode != 0xe0) {
                instruction -= 2;
                goto done;
            }
            branch = ((int32_t)(RandomFloat() * ((float)(count))));
            if (g_scenarioFunctionWork->randomBranchCount < 3 && g_scenarioFunctionWork->randomBranchValues[g_scenarioFunctionWork->randomBranchCount] == branch) {
                if (!branch)
                    branch = count;
                --branch;
            }
            if (g_scenarioFunctionWork->randomBranchCount < 3) {
                g_scenarioFunctionWork->randomBranchValues[g_scenarioFunctionWork->randomBranchCount] = branch;
                ++g_scenarioFunctionWork->randomBranchCount;
            }
            while (branch) {
                instruction += ((((uint8_t)(instruction[0])) & 0x0fU) << 8U | ((uint8_t)(instruction[1]))) + 2;
                --branch;
            }
            continue;
        }
        case 0xf0:
            if (opcode == 0xfc) {
                entry->time = currentTime;
                entry->command = 0xfc00;
                entry->payload = nullptr;
                ++entry;
                continue;
            }
            if (opcode == 0xf6 || opcode == 0xf7 || opcode == 0xf8) {
                cueFlags |= 4U;
                --instruction;
                goto done;
            }
            switch (opcode) {
            case 0xf0:
                instruction = DecodeScenExpression(instruction, object);
                continue;
            case 0xf1:
                continue;
#if SHENMUE_IS_S1
            case 0xf9:
                if (object->u.bits.bit23) {
                    object->u.bits.bit23 = 0;
                    instruction = ((SHEN_BYTE *)(object->savedInstructionPtr));
                    object->savedInstructionPtr = nullptr;
                    continue;
                }
                if (!object->subroutineReturn)
                    break;
                instruction = object->subroutineReturn;
                object->subroutineReturn = nullptr;
                continue;
#endif
            case 0xfd:
                continue;
            case 0xfe:
            case 0xff:
            default:
                break;
            }
            --instruction;
            goto done;
        case 0x80:
        default:
            --instruction;
            goto done;
        }
        line = ((ScenLineEntry *)(object->lineTable + index * sizeof(ScenLineEntry)));
        if (line->duration != 0.0f) {
            duration = line->duration + 0.5f;
        } else {
            const int32_t length = ((int32_t)(strlen(((const char *)(object->fileHeader + line->textOffset)))));
            int32_t frames = length - 6;
            if (length <= 12)
                frames *= 10;
            else if (length <= 18)
                frames *= 5;
            else if (length <= 24)
                frames *= 4;
            else
                frames *= 3;
            duration = ((float)(frames)) / 30.0f;
        }
        cue->flags = cueFlags;
        cue->size = 4;
        cue->kind = 1;
        cue->variant = 1;
        ScenCueDuration(*cue) = duration;
        entry->time = currentTime;
        entry->retained0c = SHEN_NAME_VALUE(SCEN_NULL_CHARACTER);
        entry->command = SHEN_NAME_VALUE(SCEN_NULL_CHARACTER);
        entry->payload = line;
        if (object->nearestPoint && !matrixCueSet) {
            matrixCueSet = 1;
            nameOverride = SHEN_NAME_VALUE(SCEN_FREE_CHARACTER);
            listenerOverride = shenGetNextCharaFromTable(g_scenarioFunctionWork->scenarioTask, ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo);
            CHAR_SetWorldPosition(((Character *)(g_scenarioFunctionWork->characterHandler)), object->nearestPoint);
        }
        if (nameOverride) {
            speakerName = nameOverride;
        } else {
            lineCode = ((int8_t)(line->code[0]));
            speakerName = object->participants ? ((const uint32_t *)(object->participants))[lineCode - 'A'] : 0;
        }
        if (!speakerName) {
            if (lineCode == 'A')
                speakerName = shenGetNextCharaFromTable(g_scenarioFunctionWork->scenarioTask, ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo);
            else
                speakerName = object->name;
        }
        if (speakerName == previousName) {
            entry->command = speakerName;
            ScenCueDuration(cue[-1]) += duration;
            cue[-1].flags |= cueFlags;
        } else {
            if (listenerOverride) {
                listenerName = listenerOverride;
            } else if (previousName) {
                listenerName = previousName;
            } else if (speakerName == object->name) {
                listenerName = shenGetNextCharaFromTable(g_scenarioFunctionWork->scenarioTask, ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo);
            } else {
                listenerName = object->name;
                if (!CHID_Find(g_scenarioFunctionWork->scenarioTask, listenerName) && object->participants) {
                    int32_t participant;
                    for (participant = 0; participant < ((int8_t)(object->participantCount)); ++participant) {
                        if (((const uint32_t *)(object->participants))[participant] && ((const uint32_t *)(object->participants))[participant] != speakerName) {
                            listenerName = ((const uint32_t *)(object->participants))[participant];
                            break;
                        }
                    }
                }
            }
            ScenCueSpeaker(*cue) = speaker = CHID_Find(g_scenarioFunctionWork->scenarioTask, speakerName);
            ScenCueListener(*cue) = listener = CHID_Find(g_scenarioFunctionWork->scenarioTask, listenerName);
            if (ScenCueSpeaker(*cue) && ScenCueListener(*cue)) {
                if (cue == g_scenConversationMarkers) {
                    ScenCueDuration(*cue) += leadingDuration;
                    cue->flags |= cueFlags;
                }
                if (cue < end) {
                    entry->command = speakerName;
                    ++cue;
                    entry->retained0c = listenerName;
                } else {
                    ScenCueDuration(cue[-1]) += duration;
                    cue[-1].flags |= cueFlags;
                }
            } else if (cue == g_scenConversationMarkers) {
                leadingDuration += duration;
            } else {
                ScenCueDuration(cue[-1]) += duration;
                cue[-1].flags |= cueFlags;
            }
            if (lineCode && object->participantCount && !referencedSlots[lineCode - 'A']) {
                referencedSlots[lineCode - 'A'] = 1;
                g_scenDialogueTables.referencedCharacterIds[g_scenConversationWork.prelude.state.referencedCharacterCount++] =
                    ((const uint32_t *)(object->participants))[lineCode - 'A'];
                if (speaker)
                    g_scenDialogueTables.referencedObjects[g_scenConversationWork.prelude.state.referencedObjectCount++] = speaker;
            }
            if (listenerCode && object->participantCount && !referencedSlots[listenerCode - 'A']) {
                referencedSlots[listenerCode - 'A'] = 1;
                g_scenDialogueTables.referencedCharacterIds[g_scenConversationWork.prelude.state.referencedCharacterCount++] =
                    ((const uint32_t *)(object->participants))[listenerCode - 'A'];
                if (listener)
                    g_scenDialogueTables.referencedObjects[g_scenConversationWork.prelude.state.referencedObjectCount++] = listener;
            }
        }
        previousName = speakerName;
        ++entry;
        listenerOverride = 0;
        nameOverride = 0;
        listenerCode = 0;
        lineCode = 0;
        cueFlags = 0;
        currentTime += duration;
    }
done:
#if SHENMUE_IS_S1
    g_scenarioFunctionWork->conversationListenerAlias = 0;
    g_scenarioFunctionWork->conversationSpeakerAlias = 0;
#endif
    cue->flags = cueFlags | 1U;
    cue->size = 2;
    cue->kind = 0;
    cue->variant = 0;
    *((uint32_t *)(&ScenCueDuration(*cue))) = *((const uint32_t *)(&currentTime));
    ScenCueSpeaker(*cue) = nullptr;
    ScenCueListener(*cue) = nullptr;
    entry->time = currentTime;
    entry->payload = nullptr;
    entry->retained0c = 0;
    entry->command = 0;
    g_scenDialogueTables.referencedCharacterIds[g_scenConversationWork.prelude.state.referencedCharacterCount] = 0;
    g_scenDialogueTables.referencedObjects[g_scenConversationWork.prelude.state.referencedObjectCount] = nullptr;
    if (!(g_scenConversationMarkers[0].flags & 1U) && (!SHENMUE_IS_S1 || !(object->u.bits.bit30)))
        g_scenarioFunctionWork->u.flagBytes[3] |= 0x20U;
    return instruction;
}

void scnfGenerateLipCues(ScenRuntimeObject *object) {
    uint32_t count;
    int32_t index;
    int32_t limit;
    if (0.0f != ((const ScenLineEntry *)(object->activeLineOrMarker))->duration)
        count = ((uint32_t)(((int32_t)((((const ScenLineEntry *)(object->activeLineOrMarker))->duration * 60.0f) / 8.0f))));
    else
        count = ((uint32_t)(strlen(((const char *)(object->fileHeader + ((const ScenLineEntry *)(object->activeLineOrMarker))->textOffset))))) >> 2U;
    if (((int32_t)(count)) > 38)
        count = 38;
    limit = ((int32_t)(count << 2U));
    for (index = 4; index < limit; index += 4) {
        ((int16_t *)(g_scenarioFunctionWork->generatedLipCues))[index] = ((int16_t)(((int32_t)(RandomFloat() * 6.0f))));
        ((int16_t *)(g_scenarioFunctionWork->generatedLipCues))[index + 1] = 2;
        ((int16_t *)(g_scenarioFunctionWork->generatedLipCues))[index + 2] = 8;
    }
    ((int16_t *)(g_scenarioFunctionWork->generatedLipCues))[0] = 0;
    ((int16_t *)(g_scenarioFunctionWork->generatedLipCues))[2] = 10;
    ((int16_t *)(g_scenarioFunctionWork->generatedLipCues))[index] = -1;
}

#endif
#if !(SHENMUE_IS_DC && SHENMUE_IS_DEMO) && (SHENMUE_IS_DC && SHENMUE_IS_S1)

static int32_t ScntCanSkipLine(ScenRuntimeObject *object) {
    if (GetDialogueMode() && g_scntFrameTimer < 1 && !(g_scenarioFunctionWork->u.flagBytes[2] & 0x10U))
        return 1;
    return 0;
}

static void ScntShowConfirmPrompt() {
    if (!g_scenarioFunctionWork->u.bits.bit21) {
        g_scenarioFunctionWork->u.flagBytes[2] |= 0x20U;
        UI_ICONRequestNotification(0x100, 0, 0, 1);
    }
}

static void ScntUpdateConfirmPrompt(ScenRuntimeObject *object) {
    if (!SCEN_PlayerAllowsInteraction() || (object->u.runtimeFlagBytes[1] & 1U))
        g_scenarioFunctionWork->u.flagBytes[2] &= 0xfdU;
    if (g_scenarioFunctionWork->u.flagBytes[2] & 2U) {
        g_scenarioFunctionWork->u.flagBytes[2] &= 0xfdU;
        ScntShowConfirmPrompt();
    } else
        SCNF_HideConversationNotification();
}

static int32_t ScntCanStartConversation(uint32_t name) {
    if (SCNF_GetConversationBusyFlags() && !SCEN_IsExplicitlyRequested(name)) {
        Character *const actor = CHID_Find(g_scenarioFunctionWork->scenarioTask, name);
        if (actor && charaHasBlockingTPMRequest(actor))
            return 0;
    }
    return 1;
}

void BeginScenInteraction(ScenRuntimeObject *object) {
    int32_t i;
    ScenarioFunctionWork *work = g_scenarioFunctionWork;
    int32_t count;
    if (ShouldRun()) {
        work->u.flagBytes[2] |= 1U;
        ryoBlockControl();
    }
    work->u.flagBytes[1] |= 0x40U;
    work->u.flagBytes[2] &= 0xfbU;
    object->u.runtimeFlagBytes[2] &= 0xfdU;
    object->u.runtimeFlagBytes[0] &= 0x3fU;
    object->conversationCameraMode = -1;
    object->u.runtimeFlagBytes[3] &= 0xfeU;
    object->walkAwayReply = nullptr;
    i = 0;
    count = ((int32_t)((((uintptr_t)(object->voicePath)) - ((uintptr_t)(object->participants))) / 4U));
    for (; i < count; ++i)
        g_scenDialogueTables.referencedCharacterIds[i] = ((const uint32_t *)(object->participants))[i];
    g_scenDialogueTables.referencedCharacterIds[i] = 0;
}

void SCNT_Core(ScenRuntimeObject *object) {
    const char *text;
    int32_t event[2];
    int32_t selected;
    int32_t decode;
    uint32_t ticks;
    float elapsed;
    const InputSlot *pad;
    SHEN_BYTE *p;
    int32_t offset;
    if (!object)
        return;
    if (object->walkAwayReply && CVWK_HasActiveClip())
        object->walkAwayReply = nullptr;
    g_scenarioFunctionWork->u.flagBytes[2] |= 0x80U;
    ScntUpdateConfirmPrompt(object);
    if (object->u.bits.bit28) {
        if (!((uint8_t)(UI_ICSpIsIdle())))
            return;
        object->u.bits.bit27 = 0;
        object->selectorValues[0] = UI_ICSpGetSelectedHelpToken();
        if (((uint16_t)(object->selectorValues[0])) == 0xffffU)
            object->selectorValues[0] = 0;
    }
    if (object->u.bits.bit29) {
        if (!((uint8_t)(UI_ICSpIsIdle())))
            return;
        object->u.bits.bit27 = 0;
        selected = UI_ICSpGetSelectedHelpToken();
        if (!((uint8_t)(selected)))
            object->selectorValues[0] = 1;
        else if (((uint8_t)(selected)) == 1)
            object->selectorValues[0] = 0;
        else
            object->selectorValues[0] = (uint8_t)(selected);
        if (((uint16_t)(object->selectorValues[0])) == 0xffffU)
            return;
    }
    if (SCNF_GetConversationBusyFlags() && g_freeTalkPairSetupPending[0] && !ScntCanStartConversation(object->name))
        return;
    if ((g_scenarioFunctionWork->u.bits.bit28) && (g_scenarioFunctionWork->u.bits.bit29))
        convUpdateCameraPos(g_scenarioFunctionWork->u.bits.bit27 != 0);
    if (object->u.bits.bit15 || object->u.bits.bit14 || object->u.bits.bit13 || object->u.bits.bit12) {
        if (object->u.bits.bit15)
            ++object->waitPendingFrames;
        if (object->u.bits.bit14)
            ++object->voicePendingFrames;
        if (object->u.bits.bit13)
            ++object->exitPendingFrames;
        if (object->u.bits.bit12)
            ++object->restorePendingFrames;
        if (SCNF_DequeueRelationEvent(event) < 1) {
            if (object->waitPendingFrames >= 30) {
                event[0] = ((int32_t)(object->name));
                event[1] = -10;
            } else if (object->voicePendingFrames >= 30) {
                event[0] = ((int32_t)(object->name));
                event[1] = -1;
            } else if (object->restorePendingFrames >= 30) {
                event[0] = ((int32_t)(object->name));
                event[1] = -2;
            } else if (object->exitPendingFrames >= 30) {
                event[0] = ((int32_t)(object->name));
                event[1] = -8;
            } else
                return;
        }
        if (((uint32_t)(event[0])) != object->name)
            return;
        switch (event[1]) {
        case -1:
            object->u.bits.bit14 = 0;
            object->voicePendingFrames = 0;
            break;
        case -2:
            object->u.bits.bit12 = 0;
            object->restorePendingFrames = 0;
            if (!ShouldRun())
                SCNF_RestorePlayerControl();
            break;
        case -8:
            g_scenarioFunctionWork->u.flagBytes[1] &= 0xbfU;
            object->u.bits.bit13 = 0;
            object->exitPendingFrames = 0;
            object->u.bits.bit5 = 1;
            break;
        case -10:
            object->u.bits.bit15 = 0;
            object->waitPendingFrames = 0;
            if (object->u.bits.bit25) {
                g_scenarioFunctionWork->u.flagBytes[3] |= 8U;
                g_scnfCueStartTicks = *((volatile uint32_t *)(kTimerCounterRegister)) - g_scnfDeltaTime;
            }
            break;
        }
        return;
    }
    if ((PADC_GetInput(((PadCaptureEntry *)(g_scenarioFunctionWork->currentPadEntry)))->pressedPriority & 0x200U) && ScntCanSkipLine(object)) {
        if (GetDialogueMode() == 1 && !(g_scenarioFunctionWork->u.bits.bit19)) {
            AssignReadSubtitleByID(nullptr);
            SCNT_ForceSubtitleDisplay(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask);
            if (object->lastLine) {
                if (g_pAudio)
                    ReadSubtitleByID(g_scenarioFunctionWork->scenarioTask, g_pAudio);
                else
                    SCNT_ShowSubtitleText(g_scenarioFunctionWork->scenarioTask, 1, ((const char *)(object->fileHeader + object->lastLine->textOffset)),
                                          object->subtitleSpeakerClass);
                object->u.bits.bit20 = 1;
            }
            g_scenarioFunctionWork->u.flagBytes[2] |= 8U;
        } else {
            shenForceClearCurrentSubtitles(nullptr);
            ticks = g_scnfCueStartTicks - *((volatile uint32_t *)(kTimerCounterRegister));
            elapsed = ((float)(ticks));
            g_scenarioTaskSubtitleTime += g_scenarioFunctionWork->timelineCursor->time - elapsed / 12500000.0f - g_scenarioTaskSubtitleTime;
            goto line_end;
        }
    } else if (g_scntFrameTimer > 0)
        --g_scntFrameTimer;
    if (object->u.bits.bit25) {
        if (object->u.bits.bit19) {
            object->u.bits.bit19 = 0;
            for (;;) {
                if (g_scenarioFunctionWork->timelineCursor->payload) {
                    object->activeLineOrMarker = g_scenarioFunctionWork->timelineCursor->payload;
                    object->lastLine = g_scenarioFunctionWork->timelineCursor->payload;
                    text = ((const char *)(object->fileHeader + object->activeLineOrMarker->textOffset));
                    if (!(object->u.bits.bit24)) {
                        g_pAudio = nullptr;
                        if (object->activeLineOrMarker->voiceOffset)
                            g_pAudio = ((CVWKRuntimeSlot * (*)(const char *, uint32_t))(ProcessSubtitleFile))(
                                ((const char *)(object->fileHeader + object->activeLineOrMarker->voiceOffset)), g_scenarioFunctionWork->timelineCursor->command);
                        object->subtitleSpeakerClass = scntCheckHasParticipant(g_scenarioFunctionWork->timelineCursor->command) ? 1 : 0;
                        if (!g_pAudio) {
                            SCNT_ShowSubtitleText(g_scenarioFunctionWork->scenarioTask, 1, text, object->subtitleSpeakerClass);
                            object->u.bits.bit20 = 1;
                        }
                        if (!(g_scenarioFunctionWork->u.bits.bit28)) {
                            g_scenarioFunctionWork->u.flagBytes[3] |= 0x10U;
                            g_scnfCueStartTicks = *((volatile uint32_t *)(kTimerCounterRegister));
                            if (g_scenarioFunctionWork->u.bits.bit29) {
                                g_scenarioFunctionWork->u.flagBytes[3] |= 8U;
                                if (SRCH_ExecuteCommand(6))
                                    SRCH_ExecuteCommand(2);
                                ResetScenParticipantHandFaceState(SHEN_NAME4('A', 'K', 'I', 'R'), 1);
                                convStartConversationCamera(g_scenConversationMarkers);
                            }
                        }
                        if (!g_pAudio && g_scenarioFunctionWork->timelineCursor->command) {
                            Character *const speaker = CHID_Find(g_scenarioFunctionWork->scenarioTask, g_scenarioFunctionWork->timelineCursor->command);
                            if (speaker) {
                                FaceClipControllerState *const clip = CLIP_GetWork(speaker);
                                if (clip) {
                                    scnfGenerateLipCues(object);
                                    clip->generatedLipCues = ((FaceLipCue *)(g_scenarioFunctionWork->generatedLipCues));
                                }
                            }
                        }
                    }
                } else {
                    if (!g_scenarioFunctionWork->timelineCursor->command)
                        return;
                    if ((g_scenarioFunctionWork->timelineCursor->command & 0xf000U) == 0x3000U) {
                        if ((g_scenarioFunctionWork->timelineCursor->command & 0xfffU) == 16)
                            g_bGlobalFlag = 1;
                        else {
                            SCNF_LogStateChange(object, g_scenarioFunctionWork->timelineCursor->command & 0xfffU);
                            g_scenarioFunctionWork->u.flagBytes[3] &= 0xf7U;
                            object->u.bits.bit15 = 1;
                            object->waitPendingFrames = 0;
                            g_scnfDeltaTime = *((volatile uint32_t *)(kTimerCounterRegister)) - g_scnfCueStartTicks;
                            ++g_scenarioFunctionWork->timelineCursor;
                            return;
                        }
                    } else if ((g_scenarioFunctionWork->timelineCursor->command & 0xf000U) == 0x6000U)
                        SetScenarioGlobalFlag(g_scenarioFunctionWork->timelineCursor->command & 0xfffU, 1);
                    else if (g_scenarioFunctionWork->timelineCursor->command == 0xfc00U) {
                        g_scenarioFunctionWork->u.flagBytes[3] &= 0xf7U;
                        object->u.bits.bit15 = 1;
                        object->waitPendingFrames = 0;
                        g_scnfDeltaTime = *((volatile uint32_t *)(kTimerCounterRegister)) - g_scnfCueStartTicks;
                        ++g_scenarioFunctionWork->timelineCursor;
                        return;
                    }
                }
                ++g_scenarioFunctionWork->timelineCursor;
                ticks = g_scnfCueStartTicks - *((volatile uint32_t *)(kTimerCounterRegister));
                elapsed = ((float)(ticks));
                if (g_scenarioFunctionWork->timelineCursor->time > elapsed / 12500000.0f + g_scenarioTaskSubtitleTime)
                    return;
            }
        }
        ticks = g_scnfCueStartTicks - *((volatile uint32_t *)(kTimerCounterRegister));
        elapsed = ((float)(ticks));
        if (g_scenarioFunctionWork->timelineCursor->time > elapsed / 12500000.0f + g_scenarioTaskSubtitleTime)
            return;
        if (g_pAudio && CVWK_IsSlotActive(g_pAudio))
            shenForceClearCurrentSubtitles(g_pAudio);
    line_end:
        if (g_scenarioFunctionWork->u.bits.bit19) {
            g_scenarioFunctionWork->u.flagBytes[2] &= 0xf7U;
            object->lastLine = nullptr;
        }
        if (object->u.bits.bit20) {
            SCNT_DisableSubtitles(g_scenarioFunctionWork->scenarioTask);
            object->u.bits.bit20 = 0;
        }
        if (g_scenarioFunctionWork->timelineCursor->command) {
            object->u.bits.bit19 = 1;
            g_scntFrameTimer = 15;
            return;
        }
        object->u.bits.bit25 = 0;
        object->u.bits.bit9 = 0;
        g_scnfConversationRunning = 0;
        if (g_scenarioFunctionWork->u.bits.bit28) {
            if (g_scenarioFunctionWork->u.bits.bit29)
                convEndConversationCamera();
            g_scenarioFunctionWork->u.flagBytes[3] &= 0xefU;
            g_scenarioFunctionWork->u.flagBytes[3] &= 0xf7U;
        }
    }
    decode = g_scnfForceStateDecode;
    if (!decode && object->runtimeState == 3 && !(object->u.bits.bit16))
        return;
    if (!(object->u.bits.bit21)) {
        const int32_t state = object->runtimeState;
        if (state != 6 && state != 7 && state != 4 && state != 8 && state != 0)
            decode |= 1;
    }
    if (decode) {
        if (object->scriptSlot < 301) {
            if (!ScntObjectStillLoaded(object, "CheckIf"))
                return;
            g_scenConditionalFlow = ScanScenConditionalFlow(object);
            if (!g_scenConditionalFlow)
                object->runtimeState = 0;
            else if (g_scenConditionalFlow - object->scriptStart != ScntSlot(*object).selectedStateOffset) {
                object->instructionPtr = object->scriptStart;
                ScntSlot(*object).reentryOffset = 0;
                ScntSlot(*object).selectedStateOffset = ((uint16_t)(g_scenConditionalFlow - object->scriptStart));
                ScntSlot(*object).resumeOffset = 0;
                ScntSlot(*object).waitOffset = 0;
                object->runtimeState = 0;
                object->u.bits.bit21 = 1;
                RunScenBytecode_ScenRuntimeObjectPtr(object);
                return;
            }
        } else if (object->runtimeState != 5) {
            object->runtimeState = 0;
            ScntSlot(*object).waitOffset = 0;
        }
    }
    if (object->runtimeState == 5 && !(object->u.bits.bit30)) {
        object->u.bits.bit24 = 0;
        g_scenarioFunctionWork->u.flagBytes[2] |= 2U;
        if (!CPCT_ConsumeRequestedObject() && (!SRCH_ExecuteCommand(6) || !(PADC_GetInput(MAPCTRL_GetPadCaptureEntry())->pressedPriority & 0x400U))) {
            if (!(object->u.bits.bit17))
                return;
            if (((g_scenarioFunctionWork->u.bits.bit18) || (object->u.bits.bit8)) && shenGetPlayerGameState() == 7) {
                object->u.bits.bit17 = 0;
                g_scenarioFunctionWork->u.flagBytes[2] &= 0xfbU;
                object->u.bits.bit7 = 1;
                object->u.bits.bit6 = 1;
                object->u.bits.bit13 = 1;
                object->exitPendingFrames = 0;
                SCNF_LogStateChange(object, -8);
                SCNF_EndPlayerConversation();
                SCNF_RestorePadContext();
            }
            if (!(object->u.bits.bit7)) {
                object->u.bits.bit7 = 1;
                g_scenConfirmPromptTicks = *((volatile uint32_t *)(kTimerCounterRegister));
                return;
            }
            if (object->u.bits.bit6)
                return;
            pad = PADC_GetInput(MAPCTRL_GetPadCaptureEntry());
            ticks = g_scenConfirmPromptTicks - *((volatile uint32_t *)(kTimerCounterRegister));
            elapsed = ((float)(ticks));
            if (elapsed * 30.0f / 12500000.0f < 150.0f && !(pad->pressedPriority & 0x200U) && !(pad->held & 0xf0c0U) && pad->leftStickX == 128 &&
                pad->leftStickY == 128)
                return;
            if (shenGetPlayerGameState() != 7)
                return;
            object->u.bits.bit13 = 1;
            object->exitPendingFrames = 0;
            SCNF_LogStateChange(object, -8);
            SCNF_EndPlayerConversation();
            SCNF_RestorePadContext();
            object->u.bits.bit6 = 1;
            return;
        }
        if (!ScntObjectStillLoaded(object, "PressButton") || ((uint8_t)(GetNotebookHelpOverrideActive())) || !ShouldRun())
            return;
        g_scnfConversationRunning = 1;
        if (g_areaIdCopy != SHEN_NAME4('M', 'F', 'S', 'Y') || SCNF_GetConversationBusyFlags())
            g_bGlobalFlag = 1;
        BeginScenInteraction(object);
        if (object->scriptSlot < 325) {
            if (!(object->u.bits.bit16) || (object->u.bits.bit22))
                object->instructionPtr += 3;
            else {
                p = object->scriptStart + ScntSlot(*object).waitOffset;
                offset = *p++;
                offset = (offset << 8) + *p++;
                offset = (offset << 8) + *p++;
                if (offset & 0x800000)
                    offset |= 0xff000000;
                if (offset) {
                    object->u.bits.bit23 = 1;
                    object->savedInstructionPtr = p;
                    object->instructionPtr = p + offset;
                } else {
                    object->savedInstructionPtr = nullptr;
                    object->instructionPtr = p;
                }
                object->u.bits.bit16 = 0;
            }
        }
    }
    g_scenarioTaskSubtitleTime = 0;
    g_scntFrameTimer = 0;
    object->u.bits.bit5 = 0;
    object->u.bits.bit21 = 1;
    g_scenarioFunctionWork->randomBranchCount = 0;
    if (ScntObjectStillLoaded(object, "FreeConvSeq"))
        RunScenBytecode_ScenRuntimeObjectPtr(object);
}

void SCNF_EndPlayerConversation() {
    if (g_scenarioFunctionWork->u.bits.bit15) {
        if (CAME_GetAuthorGameState() && ((uint8_t)(UI_GetInputMode())) == 7 && !((uint8_t)(GetNotebookHelpOverrideActive())) && !((int8_t)(g_tmexValHigh)))
            SetNewAuthorGameState(0);
        ResetScenParticipantHandFaceState(SHEN_NAME4('A', 'K', 'I', 'R'), 0);
        CONV_ClearCueStartCount();
        g_scenarioFunctionWork->u.flagBytes[1] &= 0x7fU;
    }
}

#endif
