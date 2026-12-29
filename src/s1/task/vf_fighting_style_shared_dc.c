#include "shenmue_dc.h"
#define FIGHT_VECTOR3(x, y, z) FightMakeVector3(x, y, z)
#define FIGHT_VECTOR3I(x, y, z) FightMakeVector3i(x, y, z)
#define FIGHT_INPUT_ROW_ZERO kFightInputRowZero
#define FIGHT_COMMAND_OPCODE_VALUE(name) name
#include "s1/task/vf_fighting_style_base_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
uint8_t FightDirectionOrdinal(int16_t input) {
    uint8_t ordinal;
    input &= 0xf0;
    switch (input) {
    case 0x20:
        ordinal = 0;
        break;
    case 0x60:
        ordinal = 0x20;
        break;
    case 0x40:
        ordinal = 0x40;
        break;
    case 0x50:
        ordinal = 0x60;
        break;
    case 0x10:
        ordinal = 0x80;
        break;
    case 0x90:
        ordinal = 0xa0;
        break;
    case 0x80:
        ordinal = 0xc0;
        break;
    case 0xa0:
        ordinal = 0xe0;
        break;
    default:
        ordinal = 0;
        break;
    }
    return ordinal;
}

int32_t FightDirectionChanged(held, last)
int16_t held;
int16_t last;
{
    uint8_t current;
    uint8_t previous;
    if ((held & 0xf0) && (last & 0xf0)) {
        current = FightDirectionOrdinal(held);
        previous = FightDirectionOrdinal(last);
        if (current > previous) {
            if (((uint8_t)(current - previous)) >= 0x40)
                return 1;
        } else if (((uint8_t)(previous - current)) >= 0x40) {
            return 1;
        }
    }
    return 0;
}

uint32_t AccumulateFightInput(FightCommandMatcher *matcher, const FightInputHistoryRow *row, uint32_t required) {
    const uint32_t previous = matcher->pendingInput;
    uint32_t combined;
    if (!matcher->hasDirectionHistory || (row->triggered & required & 0xf0U) != 0) {
        combined = previous | row->triggered;
        if ((row->triggered & 0xf0U) != 0)
            matcher->hasDirectionHistory = 1;
    } else {
        uint8_t delta;
        uint8_t currentOrdinal;
        uint8_t previousOrdinal;
        combined = previous | (row->triggered & 0x0fU);
        currentOrdinal = FightDirectionOrdinal(row->held);
        previousOrdinal = FightDirectionOrdinal(matcher->lastDirection);
        delta = currentOrdinal <= previousOrdinal ? ((uint8_t)(previousOrdinal - currentOrdinal)) : ((uint8_t)(currentOrdinal - previousOrdinal));
        if ((row->held & 0xf0U) != 0 && (matcher->lastDirection & 0xf0U) != 0 && delta >= 0x40U)
            combined |= row->held & 0xf0U;
        else if ((row->held & 0xf0U) == 0)
            matcher->hasDirectionHistory = 0;
    }
    if ((combined & 0xf0U) != 0)
        matcher->lastDirection = ((uint16_t)(combined & 0xf0U));
    matcher->previousInput = previous;
    matcher->pendingInput = 0;
    if ((required & 0xf0U) != 0 && (combined & required & 0xf0U) != 0)
        combined = (combined & 0x0fU) | (required & 0xf0U);
    return combined;
}

uint8_t ClassifyButtonMask(uint32_t mask, uint8_t base) {
    if ((mask & 1U) != 0)
        return base;
    if ((mask & 2U) != 0)
        return ((uint8_t)(base + 1U));
    if ((mask & 4U) != 0)
        return ((uint8_t)(base + 2U));
    if ((mask & 8U) != 0)
        return ((uint8_t)(base + 3U));
    return 0;
}

uint32_t PackFightingStyleInput(int16_t input) {
    uint32_t packed = 0;
    if (input & 0x400)
        packed = 2;
    if (input & 0x200)
        packed |= 8;
    if (input & 4)
        packed |= 1;
    if (input & 2)
        packed |= 4;
    if (!ShouldMirrorFightingStyleInput()) {
        if (input & 0x8000)
            packed |= 0x80;
        if (input & 0x4000)
            packed |= 0x40;
        if (input & 0x1000)
            packed |= 0x20;
        if (input & 0x2000)
            packed |= 0x10;
    } else {
        if (input & 0x8000)
            packed |= 0x40;
        if (input & 0x4000)
            packed |= 0x80;
        if (input & 0x1000)
            packed |= 0x20;
        if (input & 0x2000)
            packed |= 0x10;
    }
    return packed;
}
#endif

#if !SHENMUE_IS_DC || SHENMUE_IS_S1
#include "s1/task/scen/retail_dc.h"
#include "s1/task/char_retail_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/vf_fighting_style_dc.h"
#include "s1/task/vf_fighting_style_base_dc.h"
#include "s1/player_control_dc.h"
#include "s1/input_dc.h"
#include "s1/motion_dc.h"
#include "s1/fight_pose_dc.h"
#include "s1/debug_print_dc.h"
#include <string.h>
#include <mathf.h>
SHEN_ARRAY(FightingStyleInput, 120, g_fightingStyleInputHistory) = SHEN_ZERO;
int8_t g_fightingStyleHistoryCursor = 0;
FightingStyleWork g_fightingStyleWork = SHEN_ZERO;
SHEN_ARRAY(FightCommandMatcher, 2, g_fightingStyleMatchers) = SHEN_ZERO;
int32_t g_vfBattleForceEndRequested = 1;

Character *FindCharacter(ScenarioContext *context, uint32_t id) {
    Task *task = context && context->task ? context->task->task : nullptr;
    if (!task && g_mapControlTask && g_mapControlTask->task_data_ptr)
        task = ((MapControlData *)(g_mapControlTask->task_data_ptr))->scenarioTask;
    return task && id ? CHID_Find(task, id) : nullptr;
}
Vector3 GetPositionForEntity(const CharacterNode *node) {
    Vector3 position;
    GetPositionForEntity_Vector3(node, &position);
    return position;
}
Vector3i GetEulerAnglesForEntity(SHEN_CREF(CharacterNode) node) {
    Vector3i rotation;
    GetEulerAnglesForEntity_Vector3i(&node, &rotation);
    return rotation;
}
void shenApplyTranslationToAll(CharacterNode *node, const Vector3 *position) {
    SetPositionForEntity(node, position);
}
int32_t cpctGetAccumYaw(Character *character) {
    return MOTM_GetLocalYaw(character);
}
void motmEnableFlags(Character *character, uint32_t flags) {
    MOTN_getMOTM(character)->motionFlags |= flags;
}
void motmDisableFlags(Character *character, uint32_t flags) {
    MOTN_getMOTM(character)->motionFlags &= ~flags;
}
const uint8_t *shenLookupAnimationIndex(uint16_t animation, uint8_t kind) {
    return ((const uint8_t *)(MOTN_FindAnimationExtraRecord(animation, kind)));
}
FightPoseWork *FIGP_GetWork(Character *character) {
    return ((FightPoseWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_FIGP))));
}

#include "s1/task/vf_fighting_style_base_dc.h"
#include "common/types_dc.h"
#include "s1/task/scen/arguments_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/char_hand_dc.h"
#include "s1/task/char_navigation_dc.h"
#include "s1/task/kdan_dc.h"
#include "s1/task/cach_dc.h"
#include "s1/face_dc.h"
#include "s1/task/mbst_dc.h"
#include "s1/matrix_stack_dc.h"
#include "s1/character_components_dc.h"
#include "s1/motion_manager_dc.h"
#include "s1/cloth_model_dc.h"
#include "s1/osage_dc.h"
#include "s1/motion_primary_dc.h"
#include "s1/motion_tmnm_dc.h"
#include "platform/dc/matrix_dc.h"
#include "s1/motion_registry_dc.h"

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/vf_fighting_style_dc.h"
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
uint8_t ClassifyRecentFightInput(FightingStyleMatcher *matcher, FightingStyleResult *result) {
    uint32_t previous = 0;
    int8_t code = 0;
    int32_t lastMatchedHistory = 0;
    int16_t lastMatchedMask = 0;
    uint32_t pending = 0;
    uint32_t diagnostic = 0;
    int16_t lastDirection = 0;
    uint8_t matchPhase = 0;
    uint8_t length = 0;
    uint8_t count = 0;
    uint32_t mask = 0;
    int8_t windowEnd = 120;
    uint8_t selectCount = 0;
    int8_t pc = 0;
    int32_t cursor = 0;
    uint8_t hasDirection = 0;
    bool done = false;
    do {
        const uint32_t *const row = kFightingStylePrograms[((int16_t)(matcher->commandId))].commands + pc * 2;
        switch (*row) {
        case End:
            if (lastMatchedHistory > windowEnd) {
                matchPhase = 2;
                code = 16;
                length = ((uint8_t)(lastMatchedHistory - windowEnd));
                count = selectCount;
            }
            done = true;
            break;
        case Window:
            windowEnd = windowEnd == 120 ? ((int8_t)(row[1])) : ((int8_t)(row[1] + cursor - 1));
            ++pc;
            break;
        case SelectContinue:
            ++selectCount;
            ++pc;
            break;
        case SelectAltA:
        case SelectAltB: {
            uint32_t residual;
            if (!(pending | previous) || (code && code != 13)) {
                ++pc;
                break;
            }
            residual = pending ? pending : previous;
            if (residual & 1U)
                code = 8;
            else if (residual & 2U)
                code = 9;
            else if (residual & 4U)
                code = 10;
            else if (residual & 8U)
                code = 11;
            else if (residual & 0xf0U)
                code = (lastMatchedMask & 0xf0U) ? 1 : 12;
            done = true;
            break;
        }
        case InputMask: {
            uint32_t combined;
            matcher->programInputIndex = ((uint8_t)(pc));
            if (cursor < g_fightingStyleHistoryCursor) {
                if (!hasDirection || (((int16_t)(g_fightingStyleInputHistory[cursor].triggered)) & row[1] & 0xf0U)) {
                    combined = pending | ((int16_t)(g_fightingStyleInputHistory[cursor].triggered));
                    if (((int16_t)(g_fightingStyleInputHistory[cursor].triggered)) & 0xf0U)
                        hasDirection = 1;
                } else if (FightDirectionChanged(((int16_t)(g_fightingStyleInputHistory[cursor].held)), lastDirection)) {
                    combined = (((int16_t)(g_fightingStyleInputHistory[cursor].held)) & 0xf0U) | (((int16_t)(g_fightingStyleInputHistory[cursor].triggered)) & 0x0fU) | pending;
                } else {
                    combined = (((int16_t)(g_fightingStyleInputHistory[cursor].triggered)) & 0x0fU) | pending;
                    if (!(((int16_t)(g_fightingStyleInputHistory[cursor].held)) & 0xf0U))
                        hasDirection = 0;
                }
                if (combined & 0xf0U)
                    lastDirection = ((int16_t)(combined & 0xf0U));
                previous = pending;
                pending = 0;
                if ((row[1] & 0xf0U) && (row[1] & combined & 0xf0U))
                    combined = (row[1] & 0xf0U) | (combined & 0x0fU);
                if (combined == row[1]) {
                    if (combined == row[1]) {
                        previous = 0;
                        matchPhase = 3;
                        pending = 0;
                    } else {
                        pending = combined ^ row[1];
                    }
                    if (cursor > windowEnd) {
                        matchPhase = 2;
                        code = 16;
                        length = ((uint8_t)(cursor - windowEnd));
                        count = selectCount;
                        done = true;
                        break;
                    }
                    lastMatchedHistory = cursor;
                    lastMatchedMask = ((int16_t)(row[1]));
                    ++pc;
                } else if (!previous) {
                    if ((row[1] & combined) == row[1]) {
                        pending = combined ^ row[1];
                        ++pc;
                    } else {
                        pending = combined;
                    }
                } else {
                    uint32_t buttons;
                    uint32_t direction;
                    matchPhase = 2;
                    buttons = combined & 0x0fU;
                    direction = combined & 0xf0U;
                    done = true;
                    if (!code) {
                        if (row[1] & combined) {
                            diagnostic = (row[1] ^ combined) & combined;
                            if (diagnostic & 1U)
                                code = 8;
                            else if (diagnostic & 2U)
                                code = 9;
                            else if (diagnostic & 4U)
                                code = 10;
                            else if (diagnostic & 8U)
                                code = 11;
                            else if (diagnostic & 0xf0U)
                                code = (row[1] & 0xf0U) ? 1 : 12;
                        } else if (buttons) {
                            diagnostic = combined;
                            if (combined & 1U)
                                code = 8;
                            else if (combined & 2U)
                                code = 9;
                            else if (combined & 4U)
                                code = 10;
                            else if (combined & 8U)
                                code = 11;
                        } else if (direction) {
                            diagnostic = combined;
                            code = (row[1] & 0xf0U) ? 1 : 12;
                        }
                    }
                    if (!code) {
                        int32_t ahead;
                        uint32_t future = 0;
                        for (ahead = 1; ahead < 7; ++ahead) {
                            future |= ((int16_t)(g_fightingStyleInputHistory[cursor + ahead].triggered));
                            if ((row[1] & (combined | future)) == row[1]) {
                                mask = future;
                                length = ((uint8_t)(ahead + 1));
                                code = 15;
                                break;
                            }
                        }
                    }
                    if (!code && (row[1] & combined)) {
                        diagnostic = combined;
                        combined = (combined ^ row[1]) & row[1];
                        if (combined & 1U)
                            code = 3;
                        else if (combined & 2U)
                            code = 4;
                        else if (combined & 4U)
                            code = 5;
                        else if (combined & 8U)
                            code = 6;
                        else if (combined & 0xf0U)
                            code = 7;
                    }
                    if (!code && (row[1] & 0xf0U)) {
                        if ((row[1] & 0xf0U) != direction && direction)
                            code = 1;
                        else if (!(row[1] & 0x0fU) && buttons)
                            code = 2;
                    }
                    if (!code)
                        code = 13;
                }
                ++cursor;
            } else {
                if (!matchPhase) {
                    code = 20;
                } else if (matchPhase == 3) {
                    if (row[1] & 0xf0U)
                        code = 7;
                    else if (row[1] & 1U)
                        code = 3;
                    else if (row[1] & 2U)
                        code = 4;
                    else if (row[1] & 4U)
                        code = 5;
                    else if (row[1] & 8U)
                        code = 6;
                    matcher->programInputIndex = ((uint8_t)(pc));
                }
                done = true;
            }
            break;
        }
        default:
            break;
        }
    } while (!done);
    switch (code) {
    case 1:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
        mask = diagnostic;
        break;
    }
    result->resultCode = code;
    result->classificationMask = mask;
    result->classificationLength = length;
    result->classificationReferenceCount = count;
    return code;
}
#endif

void Script_ReinitFightState(ScenarioContext *context, void *rawParams) {
    const uint32_t *const params = ((const uint32_t *)(rawParams));
    VFMA_ReinitializeFightScriptState(params[1], params[2], params[3], params[4], ((VFFightScriptResult *)(params[5])));
}

#if !SHENMUE_IS_DC || SHENMUE_IS_S1
void Script_fighting_style(ScenarioContext *context, void *unused1) {
    VFMA_UpdateFightingStyle();
}

#if !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1
float FightingStyle_NegativeSine(uint32_t angle) {
    return -CalculateFixedSine(angle);
}

float FightingStyle_NegativeCosine(uint32_t angle) {
    return -CalculateFixedCosine(angle);
}
#endif

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1
const float kFightingStyleSetupCoordinates[31] = {0.0f, 0.0f, 1.3f, 0.0f, 0.0f, 1.3f, 0.0f, 0.0f, 0.0f, 0.09483f, 0.0f, 1.3508779f, 0.09483f, 0.0f,
    1.3508779f, 0.64892495f, 0.0f, 0.54253197f, 0.024186999f, 0.0f, 0.68946695f, 0.024186999f, 0.0f, 0.68946695f, 0.0f, 0.0f, 0.0f, -0.091075994f, 0.0f,
    0.695839f, 0.0f};
#endif


#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)) && (SHENMUE_IS_DEMO)
const FightingStyleProgram kFightingStylePrograms[75] = {
    { kFightingStyleNames + 0,  0,  kFightingStyleCommands + 0,  0},
    { kFightingStyleNames + 20,  0,  kFightingStyleCommands + 9,  0},
    { kFightingStyleNames + 40,  0,  kFightingStyleCommands + 16,  0},
    { kFightingStyleNames + 48,  0,  kFightingStyleCommands + 23,  0},
    { kFightingStyleNames + 68,  0,  kFightingStyleCommands + 32,  0},
    { kFightingStyleNames + 88,  0,  kFightingStyleCommands + 43,  0},
    { kFightingStyleNames + 108,  0,  kFightingStyleCommands + 52,  0},
    { kFightingStyleNames + 128,  0,  kFightingStyleCommands + 63,  0},
    { kFightingStyleNames + 140,  0,  kFightingStyleCommands + 70,  0},
    { kFightingStyleNames + 156,  0,  kFightingStyleCommands + 77,  0},
    { kFightingStyleNames + 172,  0,  kFightingStyleCommands + 92,  0},
    { kFightingStyleNames + 192,  0,  kFightingStyleCommands + 101,  0},
    { kFightingStyleNames + 208,  0,  kFightingStyleCommands + 110,  0},
    { kFightingStyleNames + 224,  0,  kFightingStyleCommands + 119,  0},
    { kFightingStyleNames + 240,  0,  kFightingStyleCommands + 128,  0},
    { kFightingStyleNames + 256,  1,  kFightingStyleCommands + 135,  0},
    { kFightingStyleNames + 276,  1,  kFightingStyleCommands + 140,  0},
    { kFightingStyleNames + 292,  1,  kFightingStyleCommands + 147,  0},
    { kFightingStyleNames + 308,  1,  kFightingStyleCommands + 156,  0},
    { kFightingStyleNames + 320,  1,  kFightingStyleCommands + 165,  0},
    { kFightingStyleNames + 340,  1,  kFightingStyleCommands + 174,  0},
    { kFightingStyleNames + 360,  1,  kFightingStyleCommands + 185,  0},
    { kFightingStyleNames + 380,  2,  kFightingStyleCommands + 192,  0},
    { kFightingStyleNames + 396,  3,  kFightingStyleCommands + 197,  1},
    { kFightingStyleNames + 416,  3,  kFightingStyleCommands + 204,  1},
    { kFightingStyleNames + 428,  3,  kFightingStyleCommands + 211,  1},
    { kFightingStyleNames + 444,  4,  kFightingStyleCommands + 218,  1},
    { kFightingStyleNames + 464,  4,  kFightingStyleCommands + 225,  1},
    { kFightingStyleNames + 480,  4,  kFightingStyleCommands + 232,  1},
    { kFightingStyleNames + 500,  4,  kFightingStyleCommands + 239,  1},
    { kFightingStyleNames + 520,  5,  kFightingStyleCommands + 246,  1},
    { kFightingStyleNames + 540,  5,  kFightingStyleCommands + 253,  1},
    { kFightingStyleNames + 556,  6,  kFightingStyleCommands + 260,  1},
    { kFightingStyleNames + 572,  0,  kFightingStyleCommands + 267,  0},
    { kFightingStyleNames + 604,  0,  kFightingStyleCommands + 288,  0},
    { kFightingStyleNames + 628,  3,  kFightingStyleCommands + 197,  0},
    { kFightingStyleNames + 648,  3,  kFightingStyleCommands + 197,  1},
    { kFightingStyleNames + 668,  3,  kFightingStyleCommands + 197,  2},
    { kFightingStyleNames + 688,  3,  kFightingStyleCommands + 303,  0},
    { kFightingStyleNames + 712,  3,  kFightingStyleCommands + 310,  0},
    { kFightingStyleNames + 736,  3,  kFightingStyleCommands + 317,  0},
    { kFightingStyleNames + 760,  3,  kFightingStyleCommands + 317,  2},
    { kFightingStyleNames + 784,  0,  kFightingStyleCommands + 326,  0},
    { kFightingStyleNames + 800,  0,  kFightingStyleCommands + 335,  0},
    { kFightingStyleNames + 816,  0,  kFightingStyleCommands + 344,  0},
    { kFightingStyleNames + 832,  0,  kFightingStyleCommands + 351,  0},
    { kFightingStyleNames + 852,  0,  kFightingStyleCommands + 358,  0},
    { kFightingStyleNames + 872,  0,  kFightingStyleCommands + 365,  0},
    { kFightingStyleNames + 892,  0,  kFightingStyleCommands + 374,  0},
    { kFightingStyleNames + 912,  0,  kFightingStyleCommands + 381,  0},
    { kFightingStyleNames + 932,  0,  kFightingStyleCommands + 388,  0},
    { kFightingStyleNames + 952,  0,  kFightingStyleCommands + 397,  0},
    { kFightingStyleNames + 968,  0,  kFightingStyleCommands + 404,  0},
    { kFightingStyleNames + 984,  0,  kFightingStyleCommands + 411,  0},
    { kFightingStyleNames + 1000,  0,  kFightingStyleCommands + 420,  0},
    { kFightingStyleNames + 1020,  0,  kFightingStyleCommands + 427,  0},
    { kFightingStyleNames + 1040,  0,  kFightingStyleCommands + 436,  0},
    { kFightingStyleNames + 1060,  0,  kFightingStyleCommands + 447,  0},
    { kFightingStyleNames + 1080,  0,  kFightingStyleCommands + 454,  0},
    { kFightingStyleNames + 1100,  0,  kFightingStyleCommands + 461,  0},
    { kFightingStyleNames + 1120,  0,  kFightingStyleCommands + 470,  0},
    { kFightingStyleNames + 1132,  0,  kFightingStyleCommands + 477,  0},
    { kFightingStyleNames + 1144,  3,  kFightingStyleCommands + 488,  0},
    { kFightingStyleNames + 1164,  3,  kFightingStyleCommands + 495,  0},
    { kFightingStyleNames + 1184,  3,  kFightingStyleCommands + 502,  0},
    { kFightingStyleNames + 1204,  0,  kFightingStyleCommands + 524,  0},
    { kFightingStyleNames + 1220,  0,  kFightingStyleCommands + 533,  0},
    { kFightingStyleNames + 1236,  3,  kFightingStyleCommands + 513,  2},
    { kFightingStyleNames + 1256,  0,  kFightingStyleCommands + 542,  0},
    { kFightingStyleNames + 1276,  0,  kFightingStyleCommands + 551,  0},
    { kFightingStyleNames + 1296,  0,  kFightingStyleCommands + 564,  0},
    { kFightingStyleNames + 1316,  0,  kFightingStyleCommands + 583,  0},
    { kFightingStyleNames + 1332,  0,  kFightingStyleCommands + 590,  0},
    { kFightingStyleNames + 1348,  0,  kFightingStyleCommands + 601,  0},
    { kFightingStyleNames + 1368,  0,  kFightingStyleCommands + 608,  0}};
#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/sdk_dc.h"

void GetFightRotation(uint32_t id, Vector3i *rotation);
void SetFightRotation(uint32_t id, const Vector3i *rotation);
void GetFightPosition(uint32_t id, Vector3 *position);
void SetFightPosition(uint32_t id, const Vector3 *position);

void ApplyRelativeFightTransform(uint32_t target, uint32_t reference, const float *offset, int32_t yawOffset) {
    Vector3 position;
    Vector3 referencePosition;
    Vector3i rotation;
    GetFightPosition(reference, &referencePosition);
    GetFightRotation(reference, &rotation);
    rotation.y = ((uint16_t)(((uint32_t)(rotation.y)) + ((uint32_t)(yawOffset))));
    SetFightRotation(target, &rotation);
    position.x = SinFixed(rotation.y) * offset[2] + CosFixed(rotation.y) * offset[0];
    position.z = CosFixed(rotation.y) * offset[2] - SinFixed(rotation.y) * offset[0];
    position.x += referencePosition.x;
    position.y = referencePosition.y;
    position.z += referencePosition.z;
    SetFightPosition(target, &position);
}

void ApplyRelativeFightTransformSelf(uint32_t id, const float *offset, int32_t yawOffset) {
    ApplyRelativeFightTransform(id, id, offset, yawOffset);
}
#endif
