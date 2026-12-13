#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "common/math_dc.h"
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/scen/scen_dc.h"
#include "s1/task/cycle_man_dc.h"
#include "s1/task/time_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/player_control_dc.h"
#include "s1/task/padc_dc.h"
#include "s1/task/char_dc.h"
#include "s1/ui_dc.h"
#include "platform/dc/sdk_dc.h"
#include <string.h>

int32_t g_scenConditionResult = 0;

SHEN_BYTE *FindScenBranchByIndex(ScenRuntimeObject *object, int32_t index) {
    int32_t branch = 0;
    SHEN_BYTE *instruction = object->scriptStart;
    for (;;) {
        uint32_t offset;
        SHEN_BYTE *opcode;
        do {
            opcode = instruction++;
        } while ((((uint8_t)(*opcode)) & 0xf0U) != 0x10);
        if (branch == index)
            return opcode;
        ++branch;
        offset = (((uint8_t)(*opcode)) & 0x0fU) << 8U | ((uint8_t)(opcode[1]));
        instruction = opcode + offset + 2;
    }
}

void RunScenBytecode(ScenRuntimeObject *object) {
    const int16_t slotOffset = ((int16_t)(object->scriptSlot * sizeof(ScntScriptSlot)));
    ScntScriptSlot *slot = ((ScntScriptSlot *)(((SHEN_BYTE *)(g_scntScriptSlots)) + slotOffset));
    SHEN_BYTE *instruction;
    if (!(object->u.runtimeFlagBytes[3] & 0x40U) && object->runtimeState != 6) {
        if ((g_scenarioFunctionWork->u.flagBytes[3] & 2U) && slot->selectedStateOffset) {
            g_scenarioFunctionWork->u.flagBytes[3] &= 0xfdU;
            instruction = object->scriptStart + slot->selectedStateOffset;
        } else if (object->runtimeState == 0) {
            if (!(g_scenarioFunctionWork->u.flagBytes[3] & 0x80U) || object->selectorValues[2] == -1)
                instruction = object->scriptStart;
            else
                instruction = FindScenBranchByIndex(object, object->selectorValues[2]);
        } else if (object->runtimeState < 4) {
            if (object->runtimeState == 1) {
                if (slot->reentryOffset < slot->resumeOffset) {
                    instruction = object->scriptStart + slot->resumeOffset;
                } else if (slot->reentryOffset < slot->waitOffset) {
                    object->instructionPtr = object->scriptStart + slot->waitOffset;
                    object->runtimeState = 5;
                    return;
                } else {
                    instruction = object->scriptStart + slot->reentryOffset;
                }
            } else {
                instruction = object->scriptStart;
            }
        } else {
            instruction = object->instructionPtr;
        }
    } else {
        instruction = object->instructionPtr;
    }
    if (object->u.runtimeFlagBytes[3] & 0x30U) {
        if (object->u.runtimeFlagBytes[3] & 0x10U) {
            int32_t index = 0;
            while (index < 4 && g_scenHelpChoiceTokens[index] != object->selectorValues[0])
                ++index;
            object->selectorValues[0] = index < 4 ? ((int16_t)(index + 1)) : 0;
        }
        if ((object->u.runtimeFlagBytes[3] & 0x20U) && object->selectorValues[0])
            object->selectorValues[0] = 1;
        instruction += ((uint16_t)(object->selectorValues[0])) * 2U;
        object->u.runtimeFlagBytes[3] &= 0xefU;
        object->u.runtimeFlagBytes[3] &= 0xdfU;
    }
    for (;;) {
        uint8_t opcode;
        const SHEN_BYTE *const opcodeStart = instruction;
        opcode = ((uint8_t)(*instruction++));
        if (opcode < 0x80) {
            const uint32_t value = (opcode & 0x0fU) << 8U | ((uint8_t)(*instruction++));
            switch (opcode & 0xf0U) {
            case 0:
                break;
            case 0x10:
                if (object->scriptSlot < 0x180U) {
                    if (!(object->u.runtimeFlagBytes[3] & 0x40U) && !(object->u.runtimeFlagBytes[2] & 0xa0U)) {
                        if (!object->subroutineReturn) {
                            if (instruction == object->scriptStart + slot->selectedStateOffset) {
                                if (slot->reentryOffset)
                                    instruction = object->scriptStart + slot->reentryOffset;
                                if (instruction < object->scriptStart + slot->resumeOffset)
                                    instruction = object->scriptStart + slot->resumeOffset;
                                if (instruction < object->scriptStart + slot->waitOffset) {
                                    if (((int8_t)(object->cachedState)) < 127)
                                        ++object->cachedState;
                                    instruction = object->scriptStart + slot->waitOffset;
                                    object->runtimeState = 5;
                                    goto publish_state;
                                }
                            } else {
                                const uint16_t offset = ((uint16_t)(instruction - object->scriptStart));
                                slot->selectedStateOffset = offset;
                                slot->reentryOffset = offset;
                                slot->resumeOffset = 0;
                            }
                            object->cachedState = 0;
                        }
                        slot->waitOffset = 0;
                    } else if (object->u.runtimeFlagBytes[2] & 0x80U) {
                        ++object->cachedState;
                    }
                }
                break;
            case 0x20:
                object->activeLineOrMarker = ((ScenLineEntry *)(object->lineTable + value * sizeof(ScenLineEntry)));
                instruction = BuildScenConversationMarkers(object, ((SHEN_BYTE *)(opcodeStart)));
                object->u.runtimeFlagBytes[1] |= 0x40U;
                object->u.runtimeFlagBytes[3] |= 2U;
                object->u.runtimeFlagBytes[2] |= 4U;
                object->runtimeState = 4;
                object->u.runtimeFlagBytes[0] &= 0xfbU;
                object->lastLine = nullptr;
                g_scenarioFunctionWork->u.flagBytes[2] &= 0xf7U;
                goto publish_state;
            case 0x30:
                if (value == 0x10) {
                    g_bGlobalFlag = 1;
                } else {
                    object->pendingCommands[object->pendingCommandCount].command = ((int32_t)(value));
                    ++object->pendingCommandCount;
                    g_scenarioFunctionWork->u.flagBytes[3] &= 0xf7U;
                    object->runtimeState = 7;
                    goto publish_state;
                }
                break;
            case 0x40:
                if (!g_scenConditionResult)
                    instruction += ((int32_t)(value & 0x800U ? value | 0xfffff000U : value));
                break;
            case 0x50:
                instruction += ((int32_t)(value & 0x800U ? value | 0xfffff000U : value));
                break;
            case 0x60:
                SetStatOrNotebookFlag(((int32_t)(value)), 1);
                break;
            case 0x70:
                SetStatOrNotebookFlag(((int32_t)(value)), 0);
                break;
            }
        } else if (opcode < 0xe0) {
            switch (opcode & 0xf0U) {
            case 0x80: {
                const uint32_t offset = (opcode & 0x0fU) << 8U | ((uint8_t)(*instruction++));
                object->subroutineReturn = instruction;
                instruction += ((int32_t)(offset & 0x800U ? offset | 0xfffff000U : offset));
                break;
            }
            case 0x90:
                ++instruction;
                if (!(object->u.runtimeFlagBytes[2] & 0xa0U) && !(object->u.runtimeFlagBytes[3] & 0x40U) && object->scriptSlot < 0x1a0U)
                    slot->resumeOffset = ((uint16_t)(instruction - object->scriptStart));
                object->u.runtimeFlagBytes[0] |= 0x80U;
                break;
            case 0xa0: {
                int32_t index;
                uint16_t timeout;
                const float frames = ((float)(((uint8_t)(*instruction++)))) * 3.75f;
                int32_t integer;
                integer = TruncateToInt32(frames);
                object->selectorValues[1] = ((int16_t)(integer));
                for (index = 0; index < 4; index += 2) {
                    g_scenHelpChoiceTokens[index] = ((int16_t)(((uint8_t)(instruction[0])) << 8U | ((uint8_t)(instruction[1]))));
                    instruction += 2;
                    g_scenHelpChoiceTokens[index + 1] = ((int16_t)(((uint8_t)(instruction[0])) << 8U | ((uint8_t)(instruction[1]))));
                    instruction += 2;
                }
                timeout = object->selectorValues[1] ? ((uint16_t)(object->selectorValues[1])) : 0x7fffU;
                UI_ICSpRequest(g_scenHelpChoiceTokens[0], g_scenHelpChoiceTokens[1], g_scenHelpChoiceTokens[2], g_scenHelpChoiceTokens[3], timeout);
                object->u.runtimeFlagBytes[3] |= 0x10U;
                object->runtimeState = 6;
                goto publish_state;
            }
            case 0xb0:
                UI_ICSpRequestActionMenu(0x7fffU);
                object->u.runtimeFlagBytes[3] |= 0x20U;
                object->runtimeState = 6;
                goto publish_state;
            case 0xc0: {
                const uint8_t value = ((uint8_t)(*instruction++));
                switch (opcode & 0x0fU) {
                case 1:
                    g_scenarioFunctionWork->conversationSpeakerAlias = value;
                    break;
                case 2:
                    g_scenarioFunctionWork->conversationListenerAlias = value;
                    break;
                case 3:
                    object->conversationCameraConfig[0] = ((int8_t)(value));
                    break;
                case 4:
                    object->conversationCameraConfig[1] = ((int8_t)(value));
                    break;
                case 5:
                    object->conversationCameraConfig[2] = ((int8_t)(value));
                    break;
                case 6:
                    object->conversationCameraConfig[3] = ((int8_t)(value));
                    break;
                case 7:
                    object->conversationCameraMode = ((int8_t)(value));
                    break;
                }
                break;
            }
            case 0xd0: {
                uint32_t offset = (opcode & 0x0fU) << 16U | ((uint8_t)(instruction[0])) << 8U | ((uint8_t)(instruction[1]));
                instruction += 2;
                if (offset & 0x80000U)
                    offset |= 0xfff00000U;
                instruction += ((int32_t)(offset));
                break;
            }
            }
        } else if (opcode < 0xf0) {
            const uint8_t count = ((uint8_t)(*instruction++));
            if (opcode == 0xe0) {
                const float random = RandomFloat() * ((float)(count));
                int32_t branch;
                branch = TruncateToInt32(random);
                if (g_scenarioFunctionWork->randomBranchCount < 3 &&
                    g_scenarioFunctionWork->randomBranchValues[g_scenarioFunctionWork->randomBranchCount] == branch) {
                    if (!branch)
                        branch = count;
                    --branch;
                }
                if (g_scenarioFunctionWork->randomBranchCount < 3) {
                    g_scenarioFunctionWork->randomBranchValues[g_scenarioFunctionWork->randomBranchCount] = branch;
                    ++g_scenarioFunctionWork->randomBranchCount;
                }
                while (branch) {
                    instruction += (((uint8_t)(instruction[0])) & 0x0fU) << 8U | ((uint8_t)(instruction[1]));
                    instruction += 2;
                    --branch;
                }
            } else if (opcode == 0xe1) {
                int32_t index;
                object->selectorValues[1] = 0;
                for (index = 0; index < 4; index += 2) {
                    g_scenHelpChoiceTokens[index] = ((int16_t)(((uint8_t)(instruction[0])) << 8U | ((uint8_t)(instruction[1]))));
                    instruction += 2;
                    g_scenHelpChoiceTokens[index + 1] = ((int16_t)(((uint8_t)(instruction[0])) << 8U | ((uint8_t)(instruction[1]))));
                    instruction += 2;
                }
                UI_ICSpRequest(g_scenHelpChoiceTokens[0], g_scenHelpChoiceTokens[1], g_scenHelpChoiceTokens[2], g_scenHelpChoiceTokens[3], 0x7fffU);
                object->u.runtimeFlagBytes[3] |= 0x10U;
                object->u.runtimeFlagBytes[3] |= 8U;
                object->runtimeState = 6;
                goto publish_state;
            } else if (opcode == 0xe2) {
                UI_ICSpRequestActionMenu(0x7fffU);
                object->u.runtimeFlagBytes[3] |= 0x20U;
                object->u.runtimeFlagBytes[3] |= 8U;
                object->runtimeState = 6;
                goto publish_state;
            } else if (opcode == 0xe3) {
            } else if (opcode == 0xe4) {
                uint32_t name;
                const uint16_t participant = ((uint16_t)(((uint8_t)(instruction[0])) << 8U | ((uint8_t)(instruction[1]))));
                name = object->participants ? ((const uint32_t *)(object->participants))[participant - 0x41] : 0;
                if (CHID_Find(g_scenarioFunctionWork->scenarioTask, name)) {
                    const int16_t point = ((int16_t)(((uint8_t)(instruction[2])) << 8U | ((uint8_t)(instruction[3]))));
                    object->pendingCommands[object->pendingCommandCount].command = 20;
                    object->pendingCommands[object->pendingCommandCount].argument = point < 0 ? nullptr : object->locations + point;
                    ++object->pendingCommandCount;
                }
                instruction += count;
                g_scenarioFunctionWork->u.flagBytes[3] &= 0xf7U;
                g_scenarioFunctionWork->u.flagBytes[1] |= 0x40U;
                object->u.runtimeFlagBytes[1] |= 0x10U;
                object->runtimeState = 7;
                goto publish_state;
            } else {
                instruction += count;
            }
        } else {
            switch (opcode) {
            case 0xf0:
                instruction = DecodeScenExpression(instruction, object);
                break;
            case 0xf1:
                break;
            case 0xf2:
                if (!(object->u.runtimeFlagBytes[2] & 0x20U) && !(object->u.runtimeFlagBytes[3] & 0x40U) && !(object->u.runtimeFlagBytes[2] & 0x80U) &&
                    object->scriptSlot < 0x1a0U)
                    slot->waitOffset = ((uint16_t)(instruction - object->scriptStart));
                if (((int8_t)(object->cachedState)) < 127)
                    ++object->cachedState;
                g_scenConversationPending = 0;
                g_scenVehicleConversationPending = 0;
                object->runtimeState = 5;
                goto publish_state;
            case 0xf3:
                if (g_scenInteractionInput.playerInputMode || (object->u.runtimeFlagBytes[3] & 4U)) {
                    object->runtimeState = 3;
                    goto publish_state;
                }
                ryoBlockControl();
                SetNewAuthorGameState(9);
                object->conversationCameraMode = -1;
                object->u.runtimeFlagBytes[1] |= 1U;
                object->u.runtimeFlagBytes[3] &= 0xfeU;
                object->u.runtimeFlagBytes[3] |= 4U;
                break;
            case 0xf4:
                break;
            case 0xf5:
                instruction += 3;
                break;
            case 0xf6:
                object->pendingCommands[object->pendingCommandCount].command = -3;
                ++object->pendingCommandCount;
                object->runtimeState = 1;
                object->u.runtimeFlagBytes[0] |= 0x80U;
                object->u.runtimeFlagBytes[2] &= 0xdfU;
                object->u.runtimeFlagBytes[3] &= 0xfeU;
                g_scenConversationPending = 0;
                g_scenVehicleConversationPending = 0;
                goto publish_state;
            case 0xf7:
                object->pendingCommands[object->pendingCommandCount].command = -4;
                ++object->pendingCommandCount;
                object->runtimeState = 2;
                object->u.runtimeFlagBytes[2] &= 0xdfU;
                object->u.runtimeFlagBytes[3] &= 0xfeU;
                g_scenVehicleConversationPending = 0;
                g_scenConversationPending = 0;
                goto publish_state;
            case 0xf8:
                object->pendingCommands[object->pendingCommandCount].command = -5;
                ++object->pendingCommandCount;
                object->runtimeState = 3;
                object->u.runtimeFlagBytes[2] &= 0xdfU;
                object->u.runtimeFlagBytes[3] &= 0xfeU;
                instruction = object->scriptStart;
                object->instructionPtr = instruction;
                g_scenVehicleConversationPending = 0;
                g_scenConversationPending = 0;
                goto publish_state;
            case 0xf9:
                if (object->u.runtimeFlagBytes[3] & 0x40U) {
                    object->u.runtimeFlagBytes[3] &= 0xbfU;
                    instruction = ((SHEN_BYTE *)(object->savedInstructionPtr));
                    object->savedInstructionPtr = nullptr;
                    object->runtimeState = 5;
                    object->u.runtimeFlagBytes[3] &= 0xfeU;
                    goto publish_state;
                }
                if (object->u.runtimeFlagBytes[2] & 0x80U) {
                    object->u.runtimeFlagBytes[2] &= 0x7fU;
                    instruction = ((SHEN_BYTE *)(object->savedInstructionPtr));
                    object->savedInstructionPtr = nullptr;
                } else if (object->subroutineReturn) {
                    instruction = object->subroutineReturn;
                    object->subroutineReturn = nullptr;
                } else {
                    object->pendingCommands[object->pendingCommandCount].command = -3;
                    ++object->pendingCommandCount;
                    object->runtimeState = 1;
                    object->u.runtimeFlagBytes[2] &= 0xdfU;
                    object->u.runtimeFlagBytes[3] &= 0xfeU;
                    g_scenVehicleConversationPending = 0;
                    g_scenConversationPending = 0;
                    goto publish_state;
                }
                break;
            case 0xfa:
                break;
            case 0xfb:
                break;
            case 0xfc:
                g_scenarioFunctionWork->u.flagBytes[3] &= 0xf7U;
                object->u.runtimeFlagBytes[1] |= 0x10U;
                object->runtimeState = 6;
                goto publish_state;
            case 0xfd:
                object->u.runtimeFlagBytes[1] |= 0x40U;
                break;
            case 0xfe:
                break;
            case 0xff:
                object->runtimeState = 3;
                object->u.runtimeFlagBytes[2] &= 0xdfU;
                object->u.runtimeFlagBytes[3] &= 0xfeU;
                g_scenVehicleConversationPending = 0;
                g_scenConversationPending = 0;
                goto publish_state;
            }
        }
    }
publish_state:
    object->instructionPtr = instruction;
    if (object->runtimeState == 4) {
        if (!(object->u.runtimeFlagBytes[2] & 2U)) {
            object->u.runtimeFlagBytes[2] |= 2U;
            if (!(object->u.runtimeFlagBytes[3] & 0x40U)) {
                object->pendingCommands[object->pendingCommandCount].command = -1;
                ++object->pendingCommandCount;
            }
            g_scenarioFunctionWork->conversationState[0] = 0;
            g_scenarioFunctionWork->conversationState[1] = 0;
            if (!(g_scenarioFunctionWork->u.flagBytes[3] & 0x40U) && !(g_scenarioFunctionWork->u.flagBytes[3] & 1U) &&
                !cpctIsCurrentOperand(g_scenarioFunctionWork->activeObjectName)) {
                g_scenarioFunctionWork->u.flagBytes[3] |= 0x40U;
                g_scenarioFunctionWork->restorePadEntry = shenUpdateInputsInto(((PadCaptureEntry *)(g_scenarioFunctionWork->currentPadEntry)));
            }
        }
    } else if (object->runtimeState == 5) {
        if (object->u.runtimeFlagBytes[2] & 2U) {
            object->u.runtimeFlagBytes[2] &= 0xfdU;
            object->u.runtimeFlagBytes[0] |= 2U;
            SCNF_LogStateChange(object, -2);
            if (g_scenarioFunctionWork->u.flagBytes[3] & 0x40U) {
                g_scenarioFunctionWork->u.flagBytes[3] &= 0xbfU;
                shenUpdateInputsInto(((PadCaptureEntry *)(g_scenarioFunctionWork->restorePadEntry)));
            }
        }
    } else if (object->runtimeState != 6 && object->runtimeState != 7 && object->runtimeState != 8 && (object->u.runtimeFlagBytes[2] & 2U)) {
        object->u.runtimeFlagBytes[2] &= 0xfdU;
        object->u.runtimeFlagBytes[0] |= 2U;
        SCNF_LogStateChange(object, -2);
        object->u.runtimeFlagBytes[0] |= 0x10U;
        SCNF_LogStateChange(object, -8);
        SetNewAuthorGameState(0);
        if (g_scenarioFunctionWork->u.flagBytes[3] & 0x40U) {
            g_scenarioFunctionWork->u.flagBytes[3] &= 0xbfU;
            shenUpdateInputsInto(((PadCaptureEntry *)(g_scenarioFunctionWork->restorePadEntry)));
        }
    }
}

int32_t GetScenDateOperand(int32_t selector) {
    GameDateTime date;
    switch (selector) {
    case 0:
        shenGetCurrentDateTime(&date);
        return ((int8_t)(date.year));
    case 1:
        shenGetCurrentDateTime(&date);
        return ((int8_t)(date.month));
    case 2:
        shenGetCurrentDateTime(&date);
        return ((int8_t)(date.day));
    case 3:
        shenGetCurrentDateTime(&date);
        return ((int8_t)(date.dayOfWeek));
    case 4:
        shenGetCurrentDateTime(&date);
        return ((int8_t)(date.hours));
    case 5:
        shenGetCurrentDateTime(&date);
        return ((int8_t)(date.minutes));
    case 6:
        return ((int32_t)(GetPlayerSimpleStat(2)));
    default:
        return 0;
    }
}

int32_t ResolveScenExprValue(const ScenExprValue *expression) {
    const int32_t value = expression->value;
    switch (expression->type) {
    case 1:
    case 5:
        return value;
    case 2:
        if (value < 0x2000)
            return (g_scenarioFunctionWork->globalFlagBits[value >> 3] & (1U << (((uint32_t)(value)) & 7U))) != 0;
        break;
    case 3:
        if (value < 0x200)
            return (g_scenarioFunctionWork->flagBits[value >> 3] & (1U << (((uint32_t)(value)) & 7U))) != 0;
        break;
    case 4:
        if (value < 32)
            return g_scenarioFunctionWork->counters[value];
        break;
    }
    return 0;
}

void CommitScenExprValue(const ScenExprValue *expression, int32_t value) {
    uint8_t mask;
    uint8_t *byte;
    uint8_t *bank;
    if (expression->type == 2 && expression->value < 0x400) {
        bank = g_scenarioFunctionWork->globalFlagBits;
    } else if (expression->type == 3 && expression->value < 64) {
        bank = g_scenarioFunctionWork->flagBits;
    } else {
        if (expression->type == 4 && expression->value < 32)
            g_scenarioFunctionWork->counters[expression->value] = ((uint8_t)(value));
        return;
    }
    mask = ((uint8_t)(1U << (((uint16_t)(expression->value)) & 7U)));
    byte = &(bank[expression->value >> 3]);
    if (value)
        (*byte) |= mask;
    else
        (*byte) &= ((uint8_t)(~mask));
}

SHEN_BYTE *DecodeScenExpression(SHEN_BYTE *instruction, ScenRuntimeObject *object) {
    ScenExprValue values[10];
    ScenExprValue *top = values + 10;
    int32_t usedObjectContext = 0;
    for (;;) {
        const uint8_t opcode = ((uint8_t)(*instruction++));
        switch (opcode & 0xe0U) {
        case 0x00:
            --top;
            top->type = 2;
            top->value = ((int16_t)((opcode & 0x0fU) << 8U | ((uint8_t)(*instruction++))));
            break;
        case 0x20:
            --top;
            top->type = 3;
            top->value = ((int16_t)((opcode & 0x0fU) << 8U | ((uint8_t)(*instruction++))));
            break;
        case 0x40:
            --top;
            top->type = 4;
            top->value = ((int16_t)((opcode & 0x0fU) << 8U | ((uint8_t)(*instruction++))));
            break;
        case 0x60:
            --top;
            top->type = 1;
            top->value = ((int16_t)((opcode & 0x0fU) << 8U | ((uint8_t)(*instruction++))));
            break;
        case 0x80:
            switch (opcode & 0x1fU) {
            case 0:
                g_scenConditionResult = ResolveScenExprValue(top);
                if (usedObjectContext && g_scenConditionResult)
                    object->u.runtimeFlagBytes[2] |= 0x20U;
                else
                    object->u.runtimeFlagBytes[2] &= 0xdfU;
                return instruction;
            case 1:
                CommitScenExprValue(&top[1], ResolveScenExprValue(top));
                ++top;
                break;
            case 2:
                CommitScenExprValue(top, ResolveScenExprValue(top) + 1);
                break;
            case 3:
                CommitScenExprValue(top, ResolveScenExprValue(top) - 1);
                break;
            case 4:
                top->value = ResolveScenExprValue(top) == 0;
                top->type = 1;
                break;
            case 5:
                top[1].value = ResolveScenExprValue(&top[1]) && ResolveScenExprValue(top);
                top[1].type = 1;
                ++top;
                break;
            case 6:
                top[1].value = ResolveScenExprValue(&top[1]) || ResolveScenExprValue(top);
                top[1].type = 1;
                ++top;
                break;
            case 7:
                top[1].value = ResolveScenExprValue(&top[1]) == ResolveScenExprValue(top);
                top[1].type = 1;
                ++top;
                break;
            case 8:
                top[1].value = ResolveScenExprValue(&top[1]) != ResolveScenExprValue(top);
                top[1].type = 1;
                ++top;
                break;
            case 9:
                top[1].value = ResolveScenExprValue(&top[1]) < ResolveScenExprValue(top);
                top[1].type = 1;
                ++top;
                break;
            case 10:
                top[1].value = ResolveScenExprValue(&top[1]) <= ResolveScenExprValue(top);
                top[1].type = 1;
                ++top;
                break;
            case 11:
                top[1].value = ResolveScenExprValue(&top[1]) > ResolveScenExprValue(top);
                top[1].type = 1;
                ++top;
                break;
            case 12:
                top[1].value = ResolveScenExprValue(&top[1]) >= ResolveScenExprValue(top);
                top[1].type = 1;
                ++top;
                break;
            }
            break;
        case 0xa0:
            --top;
            top->type = 1;
            top->value = ((int16_t)(GetScenDateOperand(((uint8_t)(*instruction++)))));
            break;
        case 0xc0: {
            uint16_t index;
            --top;
            top->type = 5;
            index = ((uint16_t)(((uint16_t)(opcode & 0x0fU)) << 8U)) + ((uint8_t)(*instruction++));
            if (!index) {
                top->value = ((int16_t)(GetScriptContextValue(object->name)));
                usedObjectContext = 1;
            } else {
                top->value = ((int16_t)(GetScriptContextValue(ResolveScenCharacterIndex(index, 0))));
            }
            break;
        }
        }
    }
}
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/scen/retail_dc.h"
#include "s1/task/scen/flags_retail_dc.h"
#include "s1/task/cycle_man_dc.h"
#include "s1/task/time_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/padc_dc.h"
#include "s1/player_control_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/ui_dc.h"
#include "platform/dc/sdk_dc.h"
#include "platform/dc/matrix_dc.h"
#include "s1/ui_state_retail_dc.h"
#include <mathf.h>

int32_t g_scenConditionResult = 0;
#define ScenScriptSlot(object) (*((ScntScriptSlot *)(((SHEN_BYTE *)(&g_scntScriptSlots[0])) + ((int16_t)((object).scriptSlot * sizeof(ScntScriptSlot))))))
static uint8_t ScenByte(const SHEN_BYTE *p) {
    return ((uint8_t)(*p));
}
static int32_t ScenRelative(uint32_t value, uint32_t sign) {
    return ((int32_t)((value ^ sign) - sign));
}
static uint32_t ScenWord(const SHEN_BYTE *p) {
    return ScenByte(p) * 256U + ScenByte(p + 1);
}
static SHEN_BYTE *FindScenBranchByIndex(ScenRuntimeObject *object, int32_t index) {
    SHEN_BYTE *p = object->scriptStart;
    for (;;) {
        while ((ScenByte(p++) & 0xf0U) != 0x10U) {
        }
        --p;
        if (!index--)
            return p;
        p += ((ScenByte(p) & 15U) * 256U + ScenByte(p + 1)) + 2U;
    }
}
static int32_t GetScenDateOperand(int32_t selector) {
    GameDateTime date;
    switch (selector) {
    case 0:
        shenGetCurrentDateTime(&date);
        return ((int8_t)(date.year));
    case 1:
        shenGetCurrentDateTime(&date);
        return ((int8_t)(date.month));
    case 2:
        shenGetCurrentDateTime(&date);
        return ((int8_t)(date.day));
    case 3:
        shenGetCurrentDateTime(&date);
        return ((int8_t)(date.dayOfWeek));
    case 4:
        shenGetCurrentDateTime(&date);
        return ((int8_t)(date.hours));
    case 5:
        shenGetCurrentDateTime(&date);
        return ((int8_t)(date.minutes));
    case 6:
        return ((int32_t)(GetPlayerSimpleStat(2)));
    default:
        return 0;
    }
}
typedef struct ScenSpecialZone {
    uint32_t area;
    Vector3 position;
    float radiusSquared;
} ScenSpecialZone;
static const ScenSpecialZone kScenSpecialZones[] = {{SHEN_NAME4('D', '0', '0', '0'), {6, 0, 84}, 225}, {SHEN_NAME4('D', '0', '0', '0'), {12, 0, 46}, 196},
    {SHEN_NAME4('D', '0', '0', '0'), {-127, 0, 70}, 400}, {SHEN_NAME4('D', '0', '0', '0'), {-20, 0, 72}, 225},
    {SHEN_NAME4('D', '0', '0', '0'), {-14, 0, 28}, 225}, {SHEN_NAME4('D', '0', '0', '0'), {-103, 0, 98}, 100},
    {SHEN_NAME4('D', '0', '0', '0'), {-41, 0, 75}, 225}, {SHEN_NAME4('D', '0', '0', '0'), {38, 0, 10}, 225},
    {SHEN_NAME4('D', '0', '0', '0'), {-57, 0, 44}, 225}, {SHEN_NAME4('D', '0', '0', '0'), {22, 0, 36}, 225},
    {SHEN_NAME4('M', 'F', 'S', 'Y'), {14, 0, 142}, 1225}, {SHEN_NAME4('M', 'F', 'S', 'Y'), {-30, 0, 91}, 1225},
    {SHEN_NAME4('M', 'F', 'S', 'Y'), {124, 0, 51}, 400}};

static int32_t PlayerInsideScenSpecialZone(uint16_t region) {
    const ScenSpecialZone *zone;
    float x;
    float z;
    Vector3 position;
    if (!region || region >= 14)
        return 0;
    zone = &(kScenSpecialZones[region - 1]);
    if (g_areaIdCopy != zone->area)
        return 0;
    CHAR_GetPosition(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo, &position);
    x = position.x - zone->position.x;
    z = position.z - zone->position.z;
    return SHEN_FMA(x, x, z * z) < zone->radiusSquared;
}

SHEN_BYTE *DecodeScenExpression(SHEN_BYTE *instruction, ScenRuntimeObject *object) {
    ScenarioValueOperand values[10];
    ScenarioValueOperand *top = values + 10;
    for (;;) {
        const uint8_t opcode = ScenByte(instruction++);
        const uint8_t family = opcode & 0xe0U;
        if (family == 0x80U) {
            const uint8_t operation = opcode & 31U;
            if (!operation) {
                g_scenConditionResult = SCEN_ReadValueOperand(top);
                object->u.runtimeFlagBytes[2] &= 0xbfU;
                return instruction;
            }
            if (operation == 1) {
                SCEN_WriteValueOperand(top + 1, SCEN_ReadValueOperand(top));
                ++top;
            } else if (operation == 2 || operation == 3) {
                SCEN_WriteValueOperand(top, SCEN_ReadValueOperand(top) + (operation == 2 ? 1 : -1));
            } else if (operation == 4) {
                top->index = !SCEN_ReadValueOperand(top);
                top->type = 1;
            } else if (operation >= 5 && operation <= 12) {
                int16_t result;
                if (operation == 5) {
                    result = SCEN_ReadValueOperand(top + 1) && SCEN_ReadValueOperand(top);
                } else if (operation == 6) {
                    result = SCEN_ReadValueOperand(top + 1) || SCEN_ReadValueOperand(top);
                } else {
                    const int32_t left = SCEN_ReadValueOperand(top + 1);
                    const int32_t right = SCEN_ReadValueOperand(top);
                    switch (operation) {
                    case 7:
                        result = left == right;
                        break;
                    case 8:
                        result = left != right;
                        break;
                    case 9:
                        result = left < right;
                        break;
                    case 10:
                        result = left <= right;
                        break;
                    case 11:
                        result = left > right;
                        break;
                    default:
                        result = left >= right;
                        break;
                    }
                }
                ++top;
                top->index = result;
                top->type = 1;
            }
        } else {
            const uint16_t value = ((uint16_t)((opcode & 15U) * 256U + ScenByte(instruction++)));
            --top;
            top->index = ((int16_t)(value));
            switch (family) {
            case 0:
                top->type = 2;
                break;
            case 0x20:
                top->type = 3;
                break;
            case 0x40:
                top->type = value == 0xfff ? 1 : 4;
                if (value == 0xfff)
                    top->index = -1;
                break;
            case 0x60:
                top->type = 1;
                break;
            case 0xa0:
                top->type = 1;
                top->index = ((int16_t)(GetScenDateOperand(ScenByte(instruction - 1))));
                break;
            case 0xc0: {
                uint32_t name;
                top->type = 5;
                name = value ? ResolveScenCharacterIndex(value, 1) : object->name;
                top->index = ((int16_t)(GetScriptContextValue(name)));
                if (g_debug_talk_status >= 0)
                    top->index = g_debug_talk_status;
                break;
            }
            case 0xe0:
                top->type = 6;
                top->index = ((int16_t)(PlayerInsideScenSpecialZone(value)));
                break;
            }
        }
    }
}
#endif

#if SHENMUE_IS_S1
int32_t GetScnfForceStateDecode() {
    return g_scnfForceStateDecode;
}
#endif

SHEN_BYTE *ScanScenConditionalFlow(ScenRuntimeObject *object) {
    SHEN_BYTE *instruction = object->scriptStart;
    uint32_t offset;
    uint32_t sign;
    uint8_t opcode;
next:
    {
        opcode = ((uint8_t)(*instruction++));
        if (opcode < 0x80) {
            offset = ((opcode & 0x0fU) << 8U) + ((uint8_t)(*instruction++));
            sign = offset & 0x800U;
            switch (opcode & 0xf0U) {
            case 0x00:
                goto next;
            case 0x10:
                return instruction;
            case 0x40:
                if (g_scenConditionResult)
                    goto next;
                if (sign)
                    offset |= 0xfffff000U;
                instruction += ((int32_t)(offset));
                goto next;
            case 0x50:
                if (sign)
                    offset |= 0xfffff000U;
                instruction += ((int32_t)(offset));
                goto next;
            default:
                return nullptr;
            }
        } else if (opcode < 0xe0) {
            if ((opcode & 0xf0U) == 0xd0) {
                offset = ((uint8_t)(*instruction++)) << 8U;
                offset += ((uint8_t)(*instruction++));
                offset += (opcode & 0x0fU) << 16U;
                if (offset & 0x80000U)
                    offset |= 0xfff00000U;
                instruction += ((int32_t)(offset));
            }
        } else {
            switch (opcode) {
            case 0xf0:
                instruction = DecodeScenExpression(instruction, object);
                goto next;
            case 0xf1:
                goto next;
            case 0xfe:
                return nullptr;
            case 0xff:
                return nullptr;
            default:
                return nullptr;
            }
        }
    }
    goto next;
}

#if SHENMUE_IS_DC && SHENMUE_IS_S1
void SCNF_CapturePadContext() {
    ScenarioFunctionWork *work = g_scenarioFunctionWork;
    if (!(work->u.flagBytes[3] & 0x41U) && !SCEN_IsExplicitlyRequested(work->activeObjectName)) {
        work->u.flagBytes[3] |= 0x40U;
        work->restorePadEntry = shenUpdateInputsInto(((PadCaptureEntry *)(work->currentPadEntry)));
    }
}

void IncrementScenTalkCount(int32_t index) {
    uint8_t *count = &(g_playerStats.pages.charaItemCounts[index]);
    if ((*count) != 255)
        ++(*count);
    RegisterInventoryItem(((int16_t)(index)));
    if (g_playerStats.recentItemKeyLatest != index && g_playerStats.recentItemKeyPrevious != index && g_playerStats.recentItemKeyOldest != index &&
        g_playerStats.scenarioStepUniqueItemCount < 32000) {
        g_playerStats.recentItemKeyLatest = g_playerStats.recentItemKeyPrevious;
        g_playerStats.recentItemKeyPrevious = g_playerStats.recentItemKeyOldest;
        g_playerStats.recentItemKeyOldest = ((int16_t)(index));
        ++g_playerStats.scenarioStepUniqueItemCount;
    }
}

void RunScenBytecode_ScenRuntimeObjectPtr(ScenRuntimeObject *object) {
    ScntScriptSlot *slot;
    bool stop;
    ScenarioFunctionWork *work = g_scenarioFunctionWork;
    SHEN_BYTE *p;
    if (!object->name) {
        work->activeObjectName = 0;
        work->previousObjectName = 0;
        return;
    }
    slot = &(ScenScriptSlot(*object));
    if (!(object->u.runtimeFlagBytes[3] & 0x40U) && object->runtimeState != 6) {
        if ((work->u.flagBytes[3] & 2U) && slot->selectedStateOffset) {
            work->u.flagBytes[3] &= 0xfdU;
            p = object->scriptStart + slot->selectedStateOffset;
        } else if (!object->runtimeState) {
            p = !(work->u.flagBytes[3] & 0x80U) || object->selectorValues[2] == -1 ? object->scriptStart :
                                                                                     FindScenBranchByIndex(object, object->selectorValues[2]);
        } else if (object->runtimeState < 4) {
            p = object->scriptStart;
            if (object->runtimeState == 1) {
                if (slot->reentryOffset < slot->resumeOffset)
                    p += slot->resumeOffset - 2;
                else if (slot->reentryOffset < slot->waitOffset) {
                    object->instructionPtr = p + slot->waitOffset;
                    object->runtimeState = 5;
                    return;
                } else
                    p += slot->reentryOffset;
            }
        } else
            p = object->instructionPtr;
    } else
        p = object->instructionPtr;
    if (object->u.runtimeFlagBytes[3] & 0x30U) {
        if (object->u.runtimeFlagBytes[3] & 0x10U) {
            int32_t index = 0;
            while (index < 4 && g_scenHelpChoiceTokens[index] != object->selectorValues[0])
                ++index;
            object->selectorValues[0] = index < 4 ? ((int16_t)(index + 1)) : 0;
        }
        if ((object->u.runtimeFlagBytes[3] & 0x20U) && object->selectorValues[0])
            object->selectorValues[0] = 1;
        p += ((uint16_t)(object->selectorValues[0])) * 2U;
        object->u.runtimeFlagBytes[3] &= 0xcfU;
    }
    stop = false;
    while (!stop) {
        uint8_t opcode;
        SHEN_BYTE *const start = p;
        opcode = ScenByte(p++);
        if (opcode < 0x80) {
            const uint32_t value = (opcode & 15U) * 256U + ScenByte(p++);
            switch (opcode & 0xf0U) {
                int32_t i;
            case 0:
                break;
            case 0x10:
                if (object->scriptSlot <= 300 && !(object->u.runtimeFlagBytes[3] & 0x40U) && !(object->u.runtimeFlagBytes[2] & 0xc0U)) {
                    if (!object->subroutineReturn) {
                        if (p == object->scriptStart + slot->selectedStateOffset) {
                            if (slot->reentryOffset)
                                p = object->scriptStart + slot->reentryOffset;
                            if (p < object->scriptStart + slot->resumeOffset)
                                p = object->scriptStart + slot->resumeOffset - 2;
                            if (p < object->scriptStart + slot->waitOffset) {
                                p = object->scriptStart + slot->waitOffset;
                                object->runtimeState = 5;
                                stop = true;
                            }
                        } else {
                            slot->reentryOffset = ((uint16_t)(p - object->scriptStart));
                            slot->resumeOffset = 0;
                        }
                    }
                    if (!stop)
                        slot->waitOffset = 0;
                }
                break;
            case 0x20:
                object->activeLineOrMarker = ((ScenLineEntry *)(object->lineTable + value * sizeof(ScenLineEntry)));
                p = BuildScenConversationMarkers(object, start);
                for (i = 1; g_scenDialogueTables.referencedCharacterIds[i]; ++i) {
                    const uint32_t name = g_scenDialogueTables.referencedCharacterIds[i];
                    if (name == object->name)
                        IncrementScenTalkCount(object->scriptSlot);
                    else {
                        const uint32_t index = ResolveScenCharacterIndex(name, 0);
                        if (index)
                            IncrementScenTalkCount(index);
                    }
                }
                object->u.runtimeFlagBytes[2] |= 0x0aU;
                object->u.runtimeFlagBytes[3] |= 2U;
                object->runtimeState = 4;
                object->lastLine = nullptr;
                work->u.flagBytes[2] &= 0xf7U;
                g_scntFrameTimer = 15;
                stop = true;
                break;
            case 0x30:
                if (value == 16)
                    g_bGlobalFlag = 1;
                else {
                    SCNF_LogStateChange(object, value);
                    object->u.runtimeFlagBytes[1] |= 0x80U;
                    object->waitPendingFrames = 0;
                    work->u.flagBytes[3] &= 0xf7U;
                    object->runtimeState = 7;
                    stop = true;
                }
                break;
            case 0x40:
                if (g_scenConditionResult)
                    break;
                SHEN_ATTR(fallthrough);
            case 0x50:
                p += ScenRelative(value, 0x800);
                break;
            case 0x60:
                SetScenarioGlobalFlag(value, 1);
                break;
            case 0x70:
                SetScenarioGlobalFlag(value, 0);
                break;
            }
        } else if (opcode < 0xe0) {
            switch (opcode & 0xf0U) {
            case 0x80: {
                const unsigned int offset = (opcode & 15U) * 256U + ScenByte(p++);
                object->subroutineReturn = p;
                p += ScenRelative(offset, 0x800);
                break;
            }
            case 0x90:
                ++p;
                if (!(object->u.runtimeFlagBytes[2] & 0xc0U) && !(object->u.runtimeFlagBytes[3] & 0x40U) && object->scriptSlot < 325) {
                    slot->resumeOffset = ((uint16_t)(p - object->scriptStart));
                    object->walkAwayReply = nullptr;
                }
                object->u.runtimeFlagBytes[1] |= 1U;
                break;
            case 0xc0: {
                const uint8_t value = ScenByte(p++);
                const unsigned int field = opcode & 15U;
                if (field == 1)
                    work->conversationSpeakerAlias = value;
                else if (field == 2)
                    work->conversationListenerAlias = value;
                else if (field >= 3 && field <= 6)
                    object->conversationCameraConfig[field - 3] = ((int8_t)(value));
                else if (field == 7)
                    object->conversationCameraMode = ((int8_t)(value));
                break;
            }
            case 0xd0: {
                const unsigned int offset = (opcode & 15U) * 65536U + ScenWord(p);
                p += 2;
                p += ScenRelative(offset, 0x80000);
                break;
            }
            }
        } else if (opcode < 0xf0) {
            const uint8_t count = ScenByte(p++);
            if (opcode == 0xe0) {
                uint32_t branch = ((uint32_t)(RandomFloat() * ((float)(count))));
                if (work->randomBranchCount < 3 && work->randomBranchValues[work->randomBranchCount] == ((int32_t)(branch))) {
                    if (!branch)
                        branch = count;
                    --branch;
                }
                if (work->randomBranchCount < 3) {
                    work->randomBranchValues[work->randomBranchCount++] = ((int32_t)(branch));
                }
                while (branch--)
                    p += ((ScenByte(p) & 15U) * 256U + ScenByte(p + 1)) + 2U;
            } else if (opcode == 0xe1) {
                int16_t choices[4];
                int i;
                uint32_t rangeIndex;
                object->selectorValues[1] = 600;
                ++p;
                for (rangeIndex = 0; rangeIndex < sizeof(g_scenHelpChoiceTokens) / sizeof((g_scenHelpChoiceTokens)[0]); ++rangeIndex) {
                    (g_scenHelpChoiceTokens)[rangeIndex] = ((int16_t)(ScenWord(p)));
                    p += 2;
                }

                for (i = 0; i < 4; ++i)
                    choices[i] = g_scenHelpChoiceTokens[i];
                UI_ICSpRequest(choices, object->selectorValues[1] ? object->selectorValues[1] : 0x7fff, -1, 0);
                object->u.runtimeFlagBytes[3] |= 0x18U;
                object->runtimeState = 6;
                stop = true;
            } else if (opcode == 0xe2) {
                int16_t choices[] = {-1, 0, 1, -1};
                UI_ICSpRequest(choices, 0x7fff, -1, 3);
                object->u.runtimeFlagBytes[3] |= 0x28U;
                object->runtimeState = 6;
                stop = true;
            } else if (opcode == 0xe3) {
            } else if (opcode == 0xe4) {
                const unsigned int id = object->participants ? ((const uint32_t *)(object->participants))[ScenWord(p) - 'A'] : 0U;
                if (CHID_Find(work->scenarioTask, id)) {
                    const int16_t index = ((int16_t)(ScenWord(p + 2)));
                    const Vector3 *point = index < 0 ? nullptr : object->locations + index;
                    uint32_t event[3];
                    event[0] = object->name;
                    event[1] = 20U;
                    event[2] = ((uintptr_t)(point));
                    EnqueueScenarioRelationData(work->scnaRelationHandle, event, sizeof(event));
                }
                p += count;
                work->u.flagBytes[3] &= 0xf7U;
                work->u.flagBytes[2] |= 4U;
                object->u.runtimeFlagBytes[1] |= 0x80U;
                object->waitPendingFrames = 0;
                object->runtimeState = 7;
                stop = true;
            } else
                p += count;
        } else {
            switch (opcode) {
            case 0xf0:
                p = DecodeScenExpression(p, object);
                break;
            case 0xf1:
            case 0xf4:
            case 0xfa:
            case 0xfb:
            case 0xfe:
                break;
            case 0xf2:
                if ((ScenByte(start + 4) & 0xf0U) == 0x90) {
                    p = start + 4;
                    break;
                }
                if (!(object->u.runtimeFlagBytes[2] & 0xc0U) && !(object->u.runtimeFlagBytes[3] & 0x40U) && object->scriptSlot < 325)
                    slot->waitOffset = ((uint16_t)(p - object->scriptStart));
                if (g_areaIdCopy == SHEN_NAME4('M', 'F', 'S', 'Y') && SCNF_GetConversationBusyFlags())
                    g_bGlobalFlag = 1;
                object->runtimeState = 5;
                stop = true;
                break;
            case 0xf3:
                if (SCEN_PlayerAllowsInteraction() && !(object->u.runtimeFlagBytes[3] & 4U)) {
                    g_scnfConversationRunning = 1;
                    if (g_areaIdCopy != SHEN_NAME4('M', 'F', 'S', 'Y'))
                        g_bGlobalFlag = 1;
                    BeginScenInteraction(object);
                    object->u.runtimeFlagBytes[1] |= 2U;
                    object->u.runtimeFlagBytes[3] |= 4U;
                } else {
                    object->runtimeState = 3;
                    stop = true;
                }
                break;
            case 0xf5: {
                const unsigned int offset = ScenByte(p) * 65536U + ScenWord(p + 1);
                p += 3;
                object->walkAwayReply = p + ScenRelative(offset, 0x800000);
                break;
            }
            case 0xf6:
                if (object->scriptSlot < 325 && !(object->u.runtimeFlagBytes[2] & 4U)) {
                    object->u.runtimeFlagBytes[2] |= 4U;
                    SCNF_LogStateChange(object, -5);
                    object->runtimeState = 3;
                    p = object->scriptStart;
                    object->instructionPtr = p;
                } else {
                    SCNF_LogStateChange(object, -3);
                    object->runtimeState = 1;
                }
                object->u.runtimeFlagBytes[1] |= 1U;
                object->u.runtimeFlagBytes[2] &= 0xbfU;
                object->u.runtimeFlagBytes[3] &= 0xfeU;
                stop = true;
                break;
            case 0xf7:
                SCNF_LogStateChange(object, -4);
                object->runtimeState = 2;
                object->u.runtimeFlagBytes[2] &= 0xbfU;
                object->u.runtimeFlagBytes[3] &= 0xfeU;
                stop = true;
                break;
            case 0xf8:
                SCNF_LogStateChange(object, -5);
                object->runtimeState = 3;
                object->u.runtimeFlagBytes[2] &= 0xbfU;
                object->u.runtimeFlagBytes[3] &= 0xfeU;
                p = object->scriptStart;
                object->instructionPtr = p;
                stop = true;
                break;
            case 0xf9:
                if (object->u.runtimeFlagBytes[3] & 0x40U) {
                    work->u.flagBytes[1] &= 0xbfU;
                    object->u.runtimeFlagBytes[3] &= 0xbfU;
                    p = ((SHEN_BYTE *)(object->savedInstructionPtr));
                    object->savedInstructionPtr = nullptr;
                    object->runtimeState = 5;
                    object->u.runtimeFlagBytes[3] &= 0xfeU;
                    stop = true;
                } else if (object->u.runtimeFlagBytes[2] & 0x80U) {
                    object->u.runtimeFlagBytes[2] &= 0x7fU;
                    p = ((SHEN_BYTE *)(object->savedInstructionPtr));
                    object->savedInstructionPtr = nullptr;
                } else if (object->subroutineReturn) {
                    p = object->subroutineReturn;
                    object->subroutineReturn = nullptr;
                } else {
                    SCNF_LogStateChange(object, -3);
                    object->runtimeState = 1;
                    object->u.runtimeFlagBytes[2] &= 0xbfU;
                    object->u.runtimeFlagBytes[3] &= 0xfeU;
                    stop = true;
                }
                break;
            case 0xfc:
                work->u.flagBytes[3] &= 0xf7U;
                object->u.runtimeFlagBytes[1] |= 0x80U;
                object->waitPendingFrames = 0;
                object->runtimeState = 6;
                stop = true;
                break;
            case 0xfd:
                object->u.runtimeFlagBytes[2] |= 2U;
                object->lastLine = nullptr;
                work->u.flagBytes[2] &= 0xf7U;
                break;
            case 0xff:
                object->runtimeState = 3;
                object->u.runtimeFlagBytes[2] &= 0xbfU;
                object->u.runtimeFlagBytes[3] &= 0xfeU;
                stop = true;
                break;
            }
        }
    }
    object->instructionPtr = p;
    if (object->runtimeState == 4) {
        if (!(object->u.runtimeFlagBytes[2] & 4U)) {
            object->u.runtimeFlagBytes[2] |= 4U;
            if (!(object->u.runtimeFlagBytes[3] & 0x40U)) {
                object->u.runtimeFlagBytes[1] |= 0x40U;
                object->voicePendingFrames = 0;
                SCNF_LogStateChange(object, -1);
                work->u.flagBytes[1] |= 0x80U;
                SCNF_CapturePadContext();
            }
        }
        work->conversationState[0] = 0;
        work->conversationState[1] = 0;
    } else if (object->runtimeState == 5) {
        if (object->u.runtimeFlagBytes[2] & 4U) {
            object->u.runtimeFlagBytes[2] &= 0xfbU;
            object->u.runtimeFlagBytes[1] |= 0x10U;
            object->restorePendingFrames = 0;
            SCNF_LogStateChange(object, -2);
            SCNF_RestorePadContext();
        }
    } else if (object->runtimeState != 1 && object->runtimeState != 6 && object->runtimeState != 7 && object->runtimeState != 8 &&
        (object->u.runtimeFlagBytes[2] & 4U)) {
        object->u.runtimeFlagBytes[2] &= 0xfbU;
        object->u.runtimeFlagBytes[1] |= 0x10U;
        object->restorePendingFrames = 0;
        SCNF_LogStateChange(object, -2);
        object->u.runtimeFlagBytes[1] |= 0x20U;
        object->exitPendingFrames = 0;
        SCNF_LogStateChange(object, -8);
        SCNF_EndPlayerConversation();
        SCNF_RestorePadContext();
    }
}
#endif
