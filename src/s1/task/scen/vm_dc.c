#include "shenmue_dc.h"

#include <umachine.h>

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/scen/vm_dc.h"
#include "platform/dc/runtime_arithmetic_dc.h"

#include <string.h>
#include "s1/initialization_dc.h"
#if SHENMUE_IS_S1
#include "s1/task/scen/scen_dc.h"
#include "s1/task/scnt_dc.h"
#include "s1/task/scnt_dialogue_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/save_format_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/mmtk_dc.h"
#include "s1/player_control_dc.h"
#include "s1/ui_dc.h"
#endif

uint32_t g_tmpScnfReturnValue = 0;
#if SHENMUE_IS_S1
ScenarioHeader *g_startedScenarioInfo = nullptr;

#endif

ScenarioWindow *ASEQ_SCNW_Init(Task *scenarioTask) {
    ScenarioWindow *const window = ((ScenarioWindow *)(HLib_AllocHeapMemBlock(sizeof(ScenarioWindow), SHEN_NAME_VALUE(TASK_SCNW))));
    memset(window, 0, sizeof(*window));
    window->task = scenarioTask;
    window->activeInfo = nullptr;
    window->stackLimit = window->workspace + 256;
    window->stackBase = window->workspace;
    window->stackEnd = window->workspace + 8512;
    window->stackSize = 8192;
    window->alternateStackLimit = window->workspace + 256;
    window->alternateStackBase = window->workspace;
#if MATCHING
    window->signedDivide = shenmue_dc_signed_divide;
    window->signedModulo = shenmue_dc_signed_modulo;
#else
    window->signedDivide = (void (*)())(SignedDivide);
    window->signedModulo = (void (*)())(SignedModulo);
#endif
    window->setStringArgument = SetStrForScnArg_char;
    window->executeRemovedFunction = ExecuteRemovedScriptFn_void;
    window->executeMemoryFunction = ExecuteMemScriptFn_int32_t_void;
    window->executeGameFunction = ExecuteShenmueScriptFn_ScenarioContext_int32_t_void;
    window->executeScenarioFunction = ExecuteSCNFScriptFn;
    window->executeDoorFunction = ExecuteDoorSupportFunc_int32_t;
    return window;
}

void scenParseStackRecursively(ScenarioWindow *window) {
    ScenarioStack *stack;
    for (stack = window->stacks; stack; stack = stack->next) {
        if (!(stack->status & 3U))
            scenParseByPtr2Frames(window, stack);
    }
}

ScenarioStack *scenAllocateScntForScript(ScenarioWindow *window, ScenarioStack *parent, const void *entry, const uint32_t *args, int32_t count) {
    int32_t index;
    ScenarioStack **link;
    ScenarioStack *const stack = ((ScenarioStack *)(HLib_AllocHeapMemBlock(sizeof(ScenarioStack), SHEN_NAME_VALUE(TASK_SCNT))));
    memset(stack, 0, sizeof(*stack));
    if (((const SHEN_BYTE *)(window->info))[10]) {
        stack->instruction = ((SHEN_BYTE *)(entry));
        stack->stackPointer = ((uint32_t *)(((int32_t)(&window->workspace[8512])) - count * 4 + 1024));
        stack->framePointer = stack->stackPointer;
    } else {
        stack->instruction = ((SHEN_BYTE *)(entry));
        stack->framePointer = stack->stackPointer = ((uint32_t *)(((int32_t)(&window->workspace[8512])) - count * 4 + 1016));
    }
    for (index = 0; index < count; ++index)
        ((uint32_t *)(stack->frame + 40))[127 - index] = args[count - index - 1];
    ((uint32_t *)(stack->frame + 40))[127 - index] = 0;
    ((uint32_t *)(stack->frame + 40))[126 - index] = 0;
    stack->accumulator = 0;
    stack->functionIndex = 0;
    stack->status = 0;
    if (!parent) {
        link = &window->stacks;
        while (*link)
            link = &(*link)->next;
    } else {
        link = &parent->next;
    }
    stack->next = *link;
    *link = stack;
    return stack;
}

void SCEN_TerminateStack(ScenarioStack *stack) {
    stack->status |= 1U;
}

void SCEN_SetStackSuspended(ScenarioStack *stack, int32_t suspended) {
    if (suspended)
        stack->status |= 2U;
    else
        stack->status &= ((uint16_t)(~2U));
}

void scenParseByPtr2Frames(ScenarioWindow *window, ScenarioStack *stack) {
    int iVar1;
    ScenarioContext local_10;
    local_10.task = window;
    local_10.stack = stack;
    iVar1 = SCNF_UpdateScriptFunction(&local_10,(int)(short)stack->functionIndex,stack->frame);
    if (iVar1 == 0x10000) {
        scenParseByPtr(&local_10);
    }
}

void SCEN_WriteAccumulatorWord(ScenarioContext *context, uint32_t value) {
    context->stack->accumulator = value;
}

void SCEN_WriteAccumulatorFloat(ScenarioContext *context, float value) {
    context->stack->accumulator = *((uint32_t *)(&value));
}

void SCEN_WriteAccumulatorBoolean(ScenarioContext *context, int32_t value) {
    if (!value)
        context->stack->accumulator = 0;
    else
        context->stack->accumulator = 0xffffffffU;
}

uint32_t SCEN_ReadAccumulatorWord(ScenarioContext *context) {
    return context->stack->accumulator;
}

float SCEN_ReadAccumulatorFloat(ScenarioContext *context) {
    return *((float *)(&context->stack->accumulator));
}

SHEN_BYTE *SCEN_GetActiveInfoAddress(ScenarioContext *context, int32_t offset) {
    return ((SHEN_BYTE *)(context->task->activeInfo)) + offset;
}

void Script_scenSetMapEvTbl(ScenarioContext *context, void *params) {
    context->task->entryOffsets = ((uint32_t *)(*((const uint32_t *)(params))));
    context->task->entryCount = ((int32_t)(((const uint32_t *)(params))[1]));
    SCEN_WriteAccumulatorWord(context, 1);
}

void Script_scenCreateTask(ScenarioContext *context, void *params) {
    const uint32_t *const words = ((const uint32_t *)(params));
    ScenarioStack *const child = scenAllocateScntForScript(context->task, context->stack, ((const void *)(words[0])), words + 2, ((int32_t)(words[1])));
    SCEN_WriteAccumulatorWord(context, ((uintptr_t)(child)));
}

void Script_srchControl(ScenarioContext *context, void *params) {
    ScenarioStack *current;
    ScenarioStack *requested = *((ScenarioStack **)(params));
    if (!requested)
        requested = context->stack;
    for (current = context->task->stacks; current; current = current->next) {
        if (current == requested) {
            if (requested->status & 1U)
                break;
            current->status |= 1U;
            SCEN_WriteAccumulatorWord(context, 1);
            return;
        }
    }
    SCEN_WriteAccumulatorWord(context, 0);
}

void Script_GetCycleManagerDeltaTime(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && SHENMUE_IS_S1
    SCEN_WriteAccumulatorFloat(context, ((float)(*((volatile uint32_t *)(kTimerCounterRegister)))));
#elif SHENMUE_IS_DC && SHENMUE_IS_DEMO
    uint32_t ticks;
    ticks = *((volatile uint32_t *)(kTimerCounterRegister));
    SCEN_WriteAccumulatorFloat(context, ((float)(ticks)));
#endif
}

void Script_SetTaskExecutionSuspended(ScenarioContext *context, void *params) {
    ScenarioStack *stack = *((ScenarioStack **)(params));
    const uint32_t suspended = ((const uint32_t *)(params))[1];
    ScenarioStack *target;
    if (!stack)
        stack = context->stack;
    target = stack;
    if (suspended)
        target->status |= 2U;
    else
        target->status &= ((uint16_t)(~2U));
}

ScenarioStack *Startup_EventBase_uint32_t(ScenarioWindow *window, ScenarioHeader *info, uint32_t argument) {
    window->info = info;
#if SHENMUE_IS_S1
    g_startedScenarioInfo = info;
#endif
    window->activeInfo = info;
    window->entryOffsets = nullptr;
    window->entryCount = 0;
    window->functionInfo = info;
    window->dataSegment = ((SHEN_BYTE *)(window->activeInfo)) + window->info->dataSegmentOffset;
    window->entrypoint = ((SHEN_BYTE *)(window->activeInfo)) + window->info->entrypoint;
    {
    ScenarioStack *const stack = scenAllocateScntForScript(window, nullptr, ((SHEN_BYTE *)(window->activeInfo)) + info->functionOffset, &argument, 1);
    scenParseByPtr2Frames(window, stack);
    return (stack->status & 1U) ? nullptr : stack;
}
}

#if !defined(SHENMUE_TARGET_WHATS_DC)
ScenarioStack *scenParseMapEvent(ScenarioWindow *window, int32_t event, uint32_t actor) {
    const SHEN_BYTE *entry;
    ScenarioStack *stack;
    uint32_t arguments[2];
    if (event >= window->entryCount)
        return nullptr;
    arguments[0] = actor;
    arguments[1] = ((uint32_t)(event));
    entry = ((const SHEN_BYTE *)(window->activeInfo)) + window->entryOffsets[event];
    stack = scenAllocateScntForScript(window, nullptr, entry, arguments, 2);
    scenParseByPtr2Frames(window, stack);
    return stack->status & 1U ? nullptr : stack;
}
#endif

#if SHENMUE_IS_S1
Task *SCEN_GetContextTask(ScenarioContext *context) {
    return context->task->task;
}
#endif

uint32_t scenParseByPtr(ScenarioContext *context) {
    int32_t count;
    ScenarioStack **link;
#define SCN_ACTIVE_WORD_COUNT() (((int32_t)(context->task->workspace + 8512 - ((SHEN_BYTE *)(context->stack->stackPointer)) + 1024)) / 4)
    count = SCN_ACTIVE_WORD_COUNT();
    if (count > 0) {
        const SHEN_BYTE *const saved = ((const SHEN_BYTE *)(context->stack)) + 0x40 + (128 - count) * 4;
        memcpy(context->stack->stackPointer, saved, count * 4);
    }
    if (((uint32_t)(context->task->info->flags)) & kScenarioNativeCodeMask) {
        ScenarioWindow *const window = context->task;
        if (!shenmue_dc_execute_scn3(window->entrypoint, context, &window->functionInfo, context->stack, window))
            SCEN_TerminateStack(context->stack);
    } else {
        SCN_Parse(context, context->stack, &context->task->activeInfo);
    }
    link = &context->task->stacks;
    while (*link) {
        ScenarioStack *const candidate = *link;
        if (candidate->status & 1U) {
            *link = candidate->next;
            HLib_FreeTaskDataDefault(((TaskData *)(candidate)));
        } else {
            link = &candidate->next;
        }
    }
    count = SCN_ACTIVE_WORD_COUNT();
    if (count > 0) {
        SHEN_BYTE *const saved = ((SHEN_BYTE *)(context->stack)) + 0x40 + (128 - count) * 4;
        memcpy(saved, context->stack->stackPointer, count * 4);
    }
    return context->stack->accumulator;
}

#undef SCN_ACTIVE_WORD_COUNT

uint32_t ExecuteRemovedScriptFn_void(int32_t index, void *params) {
    uint32_t result = LegacyFunctions[index](params);
    return result;
}

uint32_t ExecuteMemScriptFn_int32_t_void(int32_t index, void *params) {
    const uint32_t *const words = ((const uint32_t *)(params));
    uint32_t result = GeneralPurposeFuncs[index](words[0], words[1], words[2], words[3]);
    return result;
}

uint32_t ExecuteDoorSupportFunc_int32_t(ScenarioContext *context, int32_t index, void *params) {
    context->stack->accumulator = 0;
    DSWKFunctions[index](context, params);
    return context->stack->accumulator;
}

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
void SCEN_TerminateContext(ScenarioContext *context) {
    SCEN_TerminateStack(context->stack);
}
#endif

void SetStrForScnArg_char(ScenarioContext *context, const char *string) {
    uint32_t params[2];
    params[0] = ((uintptr_t)(string));
    params[1] = 0xffffffffU;
    context->stack->functionIndex = 1;
    SCNF_BeginScriptFunction(context, 1, ((uint32_t *)(params)));
}

uint32_t ExecuteShenmueScriptFn_ScenarioContext_int32_t_void(ScenarioContext *context, int32_t index, void *params) {
    SCEN_WriteAccumulatorWord(context, 0);
    ShenmueScriptFuncs[index](context, params);
    return context->stack->accumulator;
}

int32_t ExecuteSCNFScriptFn(ScenarioContext *context, int32_t index, void *params, int32_t count) {
    int32_t result = ExecuteSCNFScriptFn_int32_t_void(context, index, count, params);
    return result;
}

int32_t ExecuteSCNFScriptFn_int32_t_void(ScenarioContext *context, int32_t index, int32_t count, void *params) {
    int32_t result;
    int32_t argument;
    for (argument = 0; argument < count; ++argument)
        ((uint32_t *)(context->stack->frame))[argument] = ((const uint32_t *)(params))[argument];
    context->stack->functionIndex = ((uint16_t)(index));
    result = ((int32_t (*)(ScenarioContext *, int32_t, void *))(SCNF_BeginScriptFunction))(context, index, context->stack->frame);
    g_tmpScnfReturnValue = context->stack->accumulator;
    return result;
}

void SCEN_NoOp_3() {
}

#if SHENMUE_IS_S1
ScenarioHeader *SCEN_GetStartedScenarioInfo() {
    return g_startedScenarioInfo;
}
#endif

extern uint32_t g_scnfSubtitleFrames;

#if !MATCHING
void SCNT_ShowSubtitleText(Task *scenario, int32_t encodingMode, const char *text, uint32_t speakerClass);
int32_t SCNT_SubtitlePageIsActive(Task *scenario);
void SCNT_AdvanceSubtitlePage(Task *scenario);
void SCNT_DisableSubtitles(Task *scenario);
int32_t AcquireScenarioRelationQueue(uint32_t tag);
int32_t EnqueueScenarioRelationData(int32_t handle, const void *source, int32_t size);
int32_t DequeueScenarioRelationData_int32_t(int32_t handle, void *destination, int32_t capacity);
#endif

int32_t SCNT_ShowSCNFSubtitleText(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_S1
    SCNT_ShowSystemSubtitle(SCEN_GetContextTask(context), 0, *((const char *const *)rawParams));
#else
    const char *const text = *((const char *const *)(rawParams));
    SCNT_ShowSubtitleText(context->task->task, 0, text, 2);
#endif
    g_scnfSubtitleFrames = 60;
    return 0;
}

int32_t SCNT_WaitSCNFSubtitleText(ScenarioContext *context, void *unused1) {
    Task *scenario;
    const uint32_t previous = g_scnfSubtitleFrames--;
    if (previous)
        return 0;
    g_scnfSubtitleFrames = 60;
    scenario = context->task->task;
    if (SCNT_SubtitlePageIsActive(scenario)) {
        SCNT_AdvanceSubtitlePage(scenario);
        return 0;
    }
    SCNT_DisableSubtitles(scenario);
    return 0x10000;
}

int32_t SCNF_CopyScenario(ScenarioContext *context, void *params) {
    const uint32_t *const words = ((const uint32_t *)(params));
    switch (words[0]) {
    case 0:
        context->stack->accumulator = AcquireScenarioRelationQueue(words[1]);
        break;
    case 1:
        context->stack->accumulator = EnqueueScenarioRelationData(words[1], ((const void *)(words[2])), words[3]);
        break;
    case 2:
        if (DequeueScenarioRelationData_int32_t(words[1], ((void *)(words[2])), words[3]) < 1)
            return 0;
        break;
    default:
        break;
    }
    return 0x10000;
}

int32_t SCNF_NoOp(ScenarioContext *context, void *param) {
    return kScnfNoOpResult;
}

#if !SHENMUE_IS_S1 || !defined(SHENMUE_S1_SHC)
void SCN_Parse(ScenarioContext *context, ScenarioStack *stack, ScenarioHeader **activeInfo) {
    uint32_t *stackPointer;
    uint32_t *framePointer;
    uint32_t accumulator;
    int32_t operand;
    int32_t argumentCount;
    SHEN_BYTE *instruction = stack->instruction;
    stackPointer = stack->stackPointer;
    framePointer = stack->framePointer;
    accumulator = stack->accumulator;
    operand = ((intptr_t)(context));
    argumentCount = 0;
    {
    const uintptr_t *const control = ((const uintptr_t *)(activeInfo));
#define SCN_PARSE_SAVE() \
    do { \
        stack->instruction = instruction; \
        stack->stackPointer = stackPointer; \
        stack->framePointer = framePointer; \
        stack->accumulator = accumulator; \
    } while (0)
    for (;;) {
        const uint8_t opcode = ((uint8_t)(*instruction++));
        const uint8_t category = opcode & 0xc0U;
        if (category == 0xc0U)
            continue;
        if (category == 0 || category == 0x40U) {
            if (category == 0x40U && ((uintptr_t)(stackPointer)) <= control[3]) {
                trapa(50);
                continue;
            }
            switch ((opcode >> 4U) & 3U) {
            case 1:
                operand = ((int8_t)(*instruction++));
                break;
            case 2: {
                int16_t value;
                memcpy(&value, instruction, sizeof(value));
                instruction += sizeof(value);
                operand = value;
                break;
            }
            case 3:
                memcpy(&operand, instruction, sizeof(operand));
                instruction += sizeof(operand);
                break;
            default:
                break;
            }
        }
        if (category == 0x40U) {
            const uint8_t mode = opcode & 0x0fU;
            uintptr_t address;
            if (!mode) {
                *--stackPointer = ((uint32_t)(operand));
            } else if (mode < 4) {
                *--stackPointer = control[0] + operand;
            } else {
                const uintptr_t base = mode < 8 ? control[2] : mode < 12 ? control[1] : ((uintptr_t)(framePointer));
                address = base + operand;
                switch (mode & 3U) {
                case 0:
                    *--stackPointer = ((int32_t)(*((const int8_t *)(address))));
                    break;
                case 1:
                    *--stackPointer = ((int32_t)(*((const int16_t *)(address))));
                    break;
                case 2:
                    *--stackPointer = *((const uint32_t *)(address));
                    break;
                case 3:
                    *--stackPointer = address;
                    break;
                }
                if (mode >= 8 && mode < 12 && ((uint32_t)(operand)) >= control[4])
                    trapa(49);
            }
            continue;
        }
        if (category == 0x80U) {
            const uint8_t operation = opcode & 0x3fU;
            if (operation > 38)
                continue;
            if (!operation) {
                accumulator = *stackPointer++;
                continue;
            }
            if (operation == 1) {
                *--stackPointer = accumulator;
                continue;
            }
            if (operation >= 5 && operation <= 13) {
                const uint32_t value = *stackPointer++;
                const uint32_t left = *stackPointer;
                switch (operation) {
                case 5:
                    *((uint8_t *)(left)) = ((uint8_t)(value));
                    *stackPointer = value;
                    break;
                case 6:
                    *((uint16_t *)(left)) = ((uint16_t)(value));
                    *stackPointer = value;
                    break;
                case 7:
                    *((uint32_t *)(left)) = value;
                    *stackPointer = value;
                    break;
                case 8:
                    *stackPointer = -((uint32_t)(left == value));
                    break;
                case 9:
                    *stackPointer = -((uint32_t)(left != value));
                    break;
                case 10:
                    *stackPointer = -((uint32_t)(((int32_t)(left)) < ((int32_t)(value))));
                    break;
                case 11:
                    *stackPointer = -((uint32_t)(((int32_t)(left)) <= ((int32_t)(value))));
                    break;
                case 12:
                    *stackPointer = -((uint32_t)(((int32_t)(left)) > ((int32_t)(value))));
                    break;
                case 13:
                    *stackPointer = -((uint32_t)(((int32_t)(left)) >= ((int32_t)(value))));
                    break;
                }
                continue;
            }
            if (operation >= 15 && operation <= 24) {
                uint32_t value = *stackPointer++;
                const uint32_t left = *stackPointer;
                switch (operation) {
                case 15:
                    *stackPointer = left & value;
                    break;
                case 16:
                    *stackPointer = left | value;
                    break;
                case 17:
                    *stackPointer = left ^ value;
                    break;
                case 18:
                    *stackPointer = left + value;
                    break;
                case 19:
                    *stackPointer = left - value;
                    break;
                case 20:
                    *stackPointer = left * value;
                    break;
                case 21:
                    *stackPointer = SignedDivide(((int32_t)(left)), ((int32_t)(value)));
                    break;
                case 22:
                    *stackPointer = SignedModulo(((int32_t)(left)), ((int32_t)(value)));
                    break;
                case 23:
                case 24:
                    if (operation == 24)
                        value = 0U - value;
                    if (((int32_t)(value)) < 0) {
                        const uint32_t shift = ((~value) & 31U) + 1U;
                        *stackPointer = ((int32_t)(left)) >> (shift == 32 ? 31 : shift);
                    } else {
                        *stackPointer = left << (value & 31U);
                    }
                    break;
                }
                continue;
            }
            if (operation >= 31) {
                const float value = u32AsFloat(*stackPointer++);
                const float left = u32AsFloat(*stackPointer);
                switch (operation) {
                case 31:
                    *stackPointer = -((uint32_t)(left < value));
                    break;
                case 32:
                    *stackPointer = -((uint32_t)(left <= value));
                    break;
                case 33:
                    *stackPointer = -((uint32_t)(left > value));
                    break;
                case 34:
                    *stackPointer = -((uint32_t)(left >= value));
                    break;
                case 35:
                    *stackPointer = floatAsU32(left + value);
                    break;
                case 36:
                    *stackPointer = floatAsU32(left - value);
                    break;
                case 37:
                    *stackPointer = floatAsU32(left * value);
                    break;
                case 38:
                    *stackPointer = floatAsU32(left / value);
                    break;
                }
                continue;
            }
            switch (operation) {
            case 2:
                *stackPointer = ((int32_t)(*((const int8_t *)(*stackPointer))));
                break;
            case 3:
                *stackPointer = ((int32_t)(*((const int16_t *)(*stackPointer))));
                break;
            case 4:
                *stackPointer = *((const uint32_t *)(*stackPointer));
                break;
            case 14:
                *stackPointer = ~*stackPointer;
                break;
            case 29:
                *stackPointer = floatAsU32(((float)(((int32_t)(*stackPointer)))));
                break;
            case 30:
                *stackPointer = ((int32_t)(u32AsFloat(*stackPointer)));
                break;
            default:
                break;
            }
            continue;
        }
        switch (opcode & 0x0fU) {
        case 0:
            stackPointer = framePointer;
            framePointer = ((uint32_t *)(*stackPointer++));
            instruction = ((SHEN_BYTE *)(*stackPointer++));
            if (!framePointer) {
                context->stack->status |= 1U;
                SCN_PARSE_SAVE();
                return;
            }
            break;
        case 1:
            *--stackPointer = ((uintptr_t)(instruction));
            *--stackPointer = ((uintptr_t)(framePointer));
            framePointer = stackPointer;
            instruction = ((SHEN_BYTE *)(control[0] + operand));
            break;
        case 2: {
            const uint32_t target = *stackPointer++;
            *--stackPointer = ((uintptr_t)(instruction));
            *--stackPointer = ((uintptr_t)(framePointer));
            framePointer = stackPointer;
            instruction = ((SHEN_BYTE *)(target));
            break;
        }
        case 3:
            stackPointer = ((uint32_t *)(((SHEN_BYTE *)(stackPointer)) + operand));
            break;
        case 4:
            instruction = ((SHEN_BYTE *)(control[0] + operand));
            break;
        case 5:
            instruction += operand;
            break;
        case 6:
            if (!accumulator)
                instruction += operand;
            break;
        case 7:
            argumentCount = operand;
            break;
        case 8:
            SetStrForScnArg_char(context, ((const char *)(control[0] + operand)));
            SCN_PARSE_SAVE();
            return;
        case 9:
            accumulator = LegacyFunctions[operand](stackPointer);
            break;
        case 10:
            accumulator = operand == 0 ? kGeneralNoOpDirectResult : ExecuteMemScriptFn_int32_t_void(operand, stackPointer);
            break;
        case 11:
            accumulator = ExecuteShenmueScriptFn_ScenarioContext_int32_t_void(context, operand, stackPointer);
            break;
        case 12: {
            const int32_t result = ExecuteSCNFScriptFn_int32_t_void(context, operand, argumentCount, stackPointer);
            if (((uint32_t)(result)) & 0x10000U) {
                accumulator = g_tmpScnfReturnValue;
                break;
            }
            accumulator = result;
            if (*instruction == ((SHEN_BYTE)(0x13))) {
                stackPointer = ((uint32_t *)(((SHEN_BYTE *)(stackPointer)) + ((int8_t)(instruction[1]))));
                instruction += 2;
            }
            SCN_PARSE_SAVE();
            return;
        }
        case 13:
            accumulator = ExecuteDoorSupportFunc_int32_t(context, operand, stackPointer);
            break;
        default:
            break;
        }
    }
}
}

#undef SCN_PARSE_SAVE
#endif

#endif
