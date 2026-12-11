#include "common/types_dc.h"
#include "shenmue_dc.h"
#include "s1/task/vf_fighting_style_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/player_control_dc.h"
#include "s1/screen_space_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/came_dc.h"
#include "s1/hlib_dc.h"
#include "s1/input_dc.h"
#include "s1/motion_dc.h"
#include "s1/motion_manager_dc.h"
#include "s1/motion_keyframes_dc.h"
#include "s1/fight_pose_dc.h"
#include "s1/debug_print_dc.h"
#include "platform/dc/sdk_dc.h"
#include "platform/dc/matrix_dc.h"
#include "s1/cuff_dc.h"
#include <string.h>

FightingStyleRuntime g_fightingStyleRuntime = SHEN_ZERO;
uint8_t g_fightingStyleAnimationDecisions[2] = {0};

void VFMA_ReinitializeFightScriptState(ScenarioContext * unused, void *rawParams) {
    FightingStyleWork *work;
    const uint32_t *const parameters = ((const uint32_t *)(rawParams));
    work = &(g_fightingStyleWork);
    work->ryoCharacterId = ((int32_t)(parameters[1]));
    work->opponentCharacterId = ((int32_t)(parameters[2]));
    work->state = 0;
    work->pendingRyoAnimation = 0;
    work->pendingOpponentAnimation = 0;
    work->resolvedRyoAnimation = 0;
    work->resolvedOpponentAnimation = 0;
    work->ryoCommand = ((uint16_t)(parameters[3]));
    work->opponentCommand = ((uint16_t)(parameters[4]));
    work->result = ((FightingStyleResult *)(parameters[5]));
    work->result->phase = 0;
    work->result->commandState = 0;
    work->result->resultCode = 0;
    work->result->inputIndex = -1;
    work->result->classificationMask = 0;
    ryoBlockControl();
}

void Script_fightingStyle(ScenarioContext * unused, void * unused1) {
    VFMA_UpdateFightingStyle();
}

void FightingStyle_DrawFill(SHEN_CONST ScreenSpaceFillParams *parameters) {
    AdjustScreenSpaceWithRenderFlags(parameters, 0);
}

float FightingStyle_NegativeSine(uint32_t angle) {
    return -CalculateFixedSine(angle);
}

float FightingStyle_NegativeCosine(uint32_t angle) {
    return -CalculateFixedCosine(angle);
}


FightingStyleInput ReadFightHistory(int32_t index) {
    FightingStyleInput row;
    if (index == -1) {
        const uint32_t offset = ((uint32_t)floatAsU32(g_tejoAccumulatedOffset));
        row.held = ((uint16_t)(offset));
        row.triggered = ((uint16_t)(offset >> 16U));
        row.retained04 = ((uint32_t)(g_tejoRelativeYaw));
        return row;
    }

    memcpy(&row, ((const SHEN_BYTE *)(&g_fightingStyleRuntime)) + index * sizeof(FightingStyleInput), sizeof(row));
    return row;
}

uint32_t ReadFightHistoryTrigger(int32_t index) {
    FightingStyleInput row;
    row = ReadFightHistory(index);
    return ((uint32_t)(((int16_t)(row.triggered))));
}

Character *FindFightCharacter(uint32_t id) {
    MapControlData *const map = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    return CHID_Find(map->scenarioTask, id);
}

void SetFightPoseDimensions(uint32_t id, uint32_t columns, uint32_t rows) {
    Character *const character = CHID_Find(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, id);
    FIGP_SetCacheDimensions(character, columns, rows);
}

void SetFightPoseMode(uint32_t id, uint32_t mode) {
    Character *const character = CHID_Find(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, id);
    FIGP_SetMode(character, mode);
}

uint32_t GetFightAnimation(uint32_t id) {
    Character *const character = CHID_Find(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, id);
    MotionInformationPrefix *const motion = MOTN_getMOTM(character);
    return ((uint16_t)(MOTN_GetSignedCurrentAnimationId(motion)));
}

float GetFightAnimationMetric(uint32_t id) {
    Character *const character = CHID_Find(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, id);
    MotionInformationPrefix *const motion = MOTN_getMOTM(character);
    return MOTI_GetCameraPresetMetric(motion);
}

void GetFightAnimationRoot(uint32_t id, int16_t animation, Vector3 *root) {
    Vector3i rotation;
    MotionInformationPrefix *motion;
    Character *const character = CHID_Find(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, id);
    CHAR_GetLocalRotation(character, &rotation);
    motion = MOTN_getMOTM(character);
    MOTN_ReadRootPositionAtFrame_Vector3Ptr(animation, motion->basePoseTemplateIndex, -1.0f, root);
    PushUnitMatrix();
    Matrix4x4_RotateAroundY_Wrapper(rotation.y);
    Matrix4x4_TransformPoint(root, root);
    Matrix4x4_Pop(1);
}

void RequestFightAnimation(uint32_t id, uint16_t animation) {
    MOTI_SetPendingAnimation(MOTN_getMOTM(FindFightCharacter(id)), animation);
    MOTN_GetAnimationName(animation);
}

int32_t FightAnimationEnded(uint32_t id) {
    Character *const character = CHID_Find(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, id);
    MotionInformationPrefix *const motion = MOTN_getMOTM(character);
    return MOTI_IsAnimationComplete(motion);
}

void SetFightMotionActive(uint32_t id, int8_t active) {
    Character *const character = CHID_Find(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, id);
    MOTM_SetActive(character, active);
}

void SetFightPosition(uint32_t id, const Vector3 *position) {
    Character *const character = CHID_Find(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, id);
    CHAR_SetLocalPosition(character, position);
}

void GetFightNodePosition(uint32_t id, int32_t node, Vector3 *position) {
    Character *const character = CHID_Find(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, id);
    MOTM_GetLocalNodePosition(character, node, position);
}

void GetFightPosition(uint32_t id, Vector3 *position) {
    Character *const character = CHID_Find(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, id);
    CHAR_GetLocalPosition(character, position);
}

void SetFightRotation(uint32_t id, const Vector3i *rotation) {
    Character *const character = CHID_Find(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, id);
    CHAR_SetLocalRotation(character, rotation);
}

void GetFightRotation(uint32_t id, Vector3i *rotation) {
    Character *const character = CHID_Find(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, id);
    CHAR_GetLocalRotation(character, rotation);
}

void GetFightAccumulatedRotation(uint32_t id, Vector3i *rotation) {
    Character *const character = CHID_Find(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, id);
    rotation->x = 0;
    rotation->y = ((uint16_t)(MOTM_GetLocalYaw(character)));
    rotation->z = 0;
}

int32_t FightYawDifference(int32_t first, int32_t second) {
    const uint32_t difference = ((uint32_t)(first)) - ((uint32_t)(second));
    const uint16_t forward = ((uint16_t)(difference));
    const uint16_t reverse = ((uint16_t)(((uint32_t)(second)) - ((uint32_t)(first))));
    if (forward < reverse)
        return first > second ? ((int32_t)(0U - difference)) : -((int32_t)(forward));
    return reverse;
}

int32_t TurnFightCharacterToward(uint32_t id, const Vector3 *target, int32_t limit) {
    Vector3 position;
    Vector3i rotation;
    uint16_t targetYaw;
    int32_t delta;
    uint32_t magnitude;
    bool clamped;
    Character *const character = FindFightCharacter(id);

    CHAR_GetLocalPosition(character, &position);
    CHAR_GetLocalRotation(character, &rotation);
    targetYaw = Shenmue_Atan2Fixed(target->x - position.x, target->z - position.z);
    delta = FightYawDifference(targetYaw, rotation.y);
    magnitude = delta < 0 ? 0U - ((uint32_t)(delta)) : ((uint32_t)(delta));
    clamped = limit < ((int32_t)(magnitude));
    if (clamped) {
        const uint32_t step = delta < 0 ? ((uint32_t)(limit)) : 0U - ((uint32_t)(limit));
        rotation.y = ((int32_t)(((uint32_t)(rotation.y)) + step));
    }
    CHAR_SetLocalRotation(character, &rotation);
    return clamped;
}

void ApplyRelativeFightTransform(uint32_t target, uint32_t reference, const float *offset, int32_t yawOffset) {
    float sine;
    float cosine;
    Vector3 position;
    float zCosine;
    Vector3 referencePosition;
    Vector3i rotation;
    GetFightPosition(reference, &referencePosition);
    GetFightRotation(reference, &rotation);
    rotation.y = ((uint16_t)(((uint32_t)(rotation.y)) + ((uint32_t)(yawOffset))));
    SetFightRotation(target, &rotation);
    sine = njSin(rotation.y);
    cosine = njCos(rotation.y);

    position.x = __builtin_fmaf(sine, offset[2], cosine * offset[0]);
    zCosine = njCos(rotation.y) * offset[2];
    position.z = zCosine - njSin(rotation.y) * offset[0];
    position.x += referencePosition.x;
    position.y = referencePosition.y;
    position.z += referencePosition.z;
    SetFightPosition(target, &position);
}

bool ShouldMirrorFightingStyleInput() {
    float negativeSine;
    float negativeCosine;
    Vector3 direction;
    Vector3 eye;
    Vector3 delta;
    float product;
    Vector3 position;
    CHAR_GetPosition(FindFightCharacter(g_fightingStyleWork.ryoCharacterId), &position);
    negativeSine = FightingStyle_NegativeSine(g_fightingStyleWork.setupYaw);
    negativeCosine = FightingStyle_NegativeCosine(g_fightingStyleWork.setupYaw);
    {
    struct Vector3 initialValue0 = {0};
    initialValue0.x = negativeCosine;
    initialValue0.y = 0.0f;
    initialValue0.z = -negativeSine;
    direction = initialValue0;
}

    CAME_GetEyePosition(&eye);
    {
    struct Vector3 initialValue1 = {0};
    initialValue1.x = eye.x - position.x;
    initialValue1.y = 0.0f;
    initialValue1.z = eye.z - position.z;
    delta = initialValue1;
}
    product = njInnerProduct(&delta, &direction);
    set_debug_text_position(3, 4);
    return product < 0.0f;
}

void RecordFightingStyleInput() {
    const uint16_t triggered = PackFightingStyleInput(g_inputState.slots[0].pressedPriority);
    const uint16_t held = PackFightingStyleInput(g_inputState.slots[0].held);
    g_fightingStyleInputHistory[g_fightingStyleHistoryCursor].held = held;
    g_fightingStyleInputHistory[g_fightingStyleHistoryCursor].triggered = triggered;
    ++g_fightingStyleHistoryCursor;
    if (g_fightingStyleHistoryCursor == 120)
        g_fightingStyleHistoryCursor = 0;
}

int32_t LoadFightMoveFromTable(FightingStyleMatcher *matcher) {
    uint32_t *commands;
    uint8_t count;
    matcher->selectedAnimation = 0;
    matcher->pendingInput = 0;
    matcher->previousInput = 0;
    matcher->hasDirectionHistory = 0;
    matcher->lastDirection = 0;
    matcher->resultKind = 0;
    matcher->matcherPhase = 0;
    matcher->pc = 0;
    matcher->historyCursor = 0;
    matcher->ended = 0;
    matcher->resultCode = 0;
    matcher->classifyCode = 0;
    matcher->bootstrapMaskHigh = 0;
    matcher->initCountdown = 240;
    matcher->programInputIndex = 0;
    matcher->retryCountdown = 30;
    matcher->matchedInputCount = 0;
    matcher->inputWindowEnd = 120;
    if (matcher->commandId == 0xffffU) {
        matcher->matchedOrDisabled = 1;
        return 1;
    }
    matcher->matchedOrDisabled = 0;
    commands = kFightingStylePrograms[((int16_t)(matcher->commandId))].commands;
    count = 0;
    do {
        if (*commands == ((uint32_t)(InputMask))) {
            ++count;
        }
        commands += 2;
    } while (*commands != ((uint32_t)(End)));
    matcher->inputOpcodeCount = count;
    return 0;
}

void InitializeFightingStyleMatcher() {
    FightingStyleWork *work;
    {
        FightingStyleInput *row;
        for (row = &g_fightingStyleInputHistory[0]; row != &g_fightingStyleInputHistory[0] + sizeof(g_fightingStyleInputHistory) / sizeof(g_fightingStyleInputHistory[0]); ++row) {
            row->held = 0;
            row->triggered = 0;
            row->retained04 = 0;
        }
    }
    work = &(g_fightingStyleWork);
    g_fightingStyleHistoryCursor = 0;
    work->animationDecisions.mirror = work->battleId != 0;
    work->matcherPhase = 0;
    work->animationDecisions.one = 0;
    work->animationDecisions.two = 0;
    work->currentRyoAnimation = 0;
    work->currentOpponentAnimation = 0;
    work->pendingRyoDirty = 0;
    work->pendingOpponentDirty = 0;
    work->animationDecisions.four = 0;
    work->animationDecisions.extra = 0;
    work->blendTimer = 20;
    work->animationDecisions.three = 0;
    work->ryoDamageCountdown = 0;
    work->nextAnimationCountdown = 0;
    work->scriptTicks = 0;
    work->ryoRotationPending = 0;
    work->opponentRotationPending = 0;
    SetFightPoseMode(work->ryoCharacterId, 0);
}

float GetFightAnimationTargetDistance(uint16_t animation) {
    Vector3 position;
    Vector3 root;
    GetFightPosition(g_fightingStyleWork.ryoCharacterId, &position);
    GetFightAnimationRoot(g_fightingStyleWork.ryoCharacterId, ((int16_t)(animation)), &root);
    root.x += position.x;
    root.y = position.y;
    root.z += position.z;
    return CalculatePlanarDistanceSquaredBetweenPoints(&root, &g_fightingStyleWork.setupPosition);
}

void SelectFightAnimation(int32_t unused, uint32_t animation) {
    FightingStyleWork *work = &(g_fightingStyleWork);
    work->pendingRyoAnimation = animation;
    work->currentRyoAnimation = animation;
    {
const SHEN_BYTE *const cue = MOTN_FindAnimationExtraRecord(((uint16_t)(work->currentRyoAnimation)), 2);
    if (((int8_t)(work->battleId)) >= 2 && work->stageId >= 3 && work->stageId <= 6) {
        work->comboWindowOpen = 0;
        work->comboWindowClose = 1000;
    } else if (cue) {
        memcpy(&work->comboWindowOpen, cue + 2, sizeof(work->comboWindowOpen));
        memcpy(&work->comboWindowClose, cue + 4, sizeof(work->comboWindowClose));
    } else {
        work->comboWindowOpen = 0;
        work->comboWindowClose = 0;
    }
    work->comboFrameCounter = 0;

}
}

int32_t FightReactionEnabled(uint32_t unused) {
    return 1;
}

uint8_t FightSpecialCondition(const FightingStyleMatcher *matcher) {
    const FightingStyleWork *work = &(g_fightingStyleWork);
    if (((int8_t)(work->battleId)) < 2 || matcher->matchedInputCount || work->stageId < 3 || work->stageId > 6)
        return 0;
    if (work->animationDecisions.two != 1)
        return 1;
    if (!FightReactionEnabled(work->ryoCharacterId))
        return 2;
    return work->reactionFrameCounter > work->reactionWindowOpen ? 3 : 0;
}

int8_t CanResolveFightAnimation(uint32_t id) {
    const FightingStyleWork *work = &(g_fightingStyleWork);
    if (id == ((uint32_t)(work->ryoCharacterId))) {
        const bool reactionStage = work->stageId >= 3 && work->stageId <= 6;
        if (work->animationDecisions.two == 1 && reactionStage && work->animationDecisions.four)
            return true;
        if (work->animationDecisions.extra ||
            (((int8_t)(work->battleId)) > 1 && reactionStage && (work->animationDecisions.two != 1 || work->reactionFrameCounter > work->reactionWindowOpen)))
            return false;
    } else if (work->animationDecisions.four) {
        return false;
    }
    return true;
}

uint32_t DefaultFightDamageAnimation(uint32_t unused) {
    return 845;
}

void FightCommandSucceeded(FightingStyleMatcher * unused) {
}

void SelectFallbackFightAnimation(uint16_t held, uint16_t triggered, const FightingStyleMatcher *matcher) {
    bool mirror;
    FightingStyleWork *work = &(g_fightingStyleWork);
    work->animationDecisions.one = 2;
    work->animationDecisions.two = 2;
    if (matcher->matchedInputCount || GetFightAnimation(work->ryoCharacterId) != 850)
        return;
    mirror = ShouldMirrorFightingStyleInput();
    if ((!mirror && (held & 0x10U)) || (mirror && (held & 0x20U)))
        work->pendingRyoAnimation = 841;
    if ((!mirror && (held & 0x20U)) || (mirror && (held & 0x10U)))
        work->pendingRyoAnimation = 861;
    if (held & 0x40U)
        work->pendingRyoAnimation = 215;
    if (held & 0x80U)
        work->pendingRyoAnimation = 208;
    if (held & 4U)
        work->pendingRyoAnimation = 7;
    if (triggered & 1U)
        work->pendingRyoAnimation = 12;
    if (triggered & 2U)
        work->pendingRyoAnimation = 525;
}

int32_t TrySelectFallbackFightAnimation(uint16_t held, uint16_t triggered, const FightingStyleMatcher *ryo, const FightingStyleMatcher *opponent) {
    uint16_t current;
    bool mirror;
    int32_t direction;
    uint16_t animation;
    if (ryo->matchedInputCount || opponent->matchedInputCount || ryo->matcherPhase == 3 || ryo->matcherPhase == 1 || opponent->matcherPhase == 3 ||
        opponent->matcherPhase == 1)
        return 0;
    current = GetFightAnimation(g_fightingStyleWork.ryoCharacterId);
    if (current != 208 && current != 215 && current != 841 && current != 850 && current != 861)
        return 0;
    mirror = ShouldMirrorFightingStyleInput();
    direction = 0;
    if ((!mirror && (held & 0x10U)) || (mirror && (held & 0x20U)))
        direction = 3;
    if ((!mirror && (held & 0x20U)) || (mirror && (held & 0x10U)))
        direction = 7;
    if (held & 0x40U)
        direction = 5;
    if (held & 0x80U)
        direction = 1;
    animation = 0;
    if (triggered & 8U) {
        if (direction == 0) {
            if (!(held & 0xf0U))
                animation = ShouldMirrorFightingStyleInput() ? 1271 : 1272;
        } else {
            animation = direction == 1 ? 1244 : direction == 3 ? 1271 : direction == 5 ? 1246 : direction == 7 ? 1272 : 0;
        }
    } else if (triggered & 0xf0U) {
        animation = direction == 1 ? 208 : direction == 3 ? 841 : direction == 5 ? 215 : direction == 7 ? 861 : 0;
    }
    if (triggered & 4U)
        animation = 7;
    if (triggered & 1U)
        animation = 12;
    if (triggered & 2U)
        animation = 525;
    if (animation && GetFightAnimationTargetDistance(animation) < 1.5f) {
        g_fightingStyleWork.pendingRyoAnimation = animation;
        g_fightingStyleWork.pendingRyoDirty = 1;
        return 1;
    }
    return 0;
}

uint32_t NextFightInputMask(const FightingStyleMatcher *matcher, int8_t pc) {
    const uint32_t *const commands = kFightingStylePrograms[((int16_t)(matcher->commandId))].commands;
    for (;;) {
        ++pc;
        {
const FightCommandOpcode opcode = ((FightCommandOpcode)(commands[pc * 2]));
        if (opcode == InputMask)
            return commands[pc * 2 + 1];
        if (opcode == End)
            return 0;
    
}
}
}

int32_t AdvanceFightCommandMatcher(FightingStyleMatcher *matcher, int32_t unused) {
    FightingStyleWork *work;
    const int32_t initialHistory = ((int8_t)(matcher->historyCursor));
    int32_t cursor = initialHistory;
    int8_t pc = ((int8_t)(matcher->pc));
    bool stop = false;
    if (!initialHistory) {
        matcher->pendingInput = 0;
        matcher->previousInput = 0;
        matcher->hasDirectionHistory = 0;
    }
    work = &(g_fightingStyleWork);
    for (;;) {
        const uint32_t *const row = kFightingStylePrograms[((int16_t)(matcher->commandId))].commands + pc * 2;
        const FightCommandOpcode opcode = ((FightCommandOpcode)(row[0]));
        switch (opcode) {
        case End:
            matcher->ended = 1;
            if (matcher->matcherPhase == 3) {
                matcher->matcherPhase = 1;
                matcher->classifyCode = 0;
            }
            matcher->matchedOrDisabled = 1;
            stop = true;
            break;
        case Window:
            matcher->inputWindowEnd = matcher->inputWindowEnd == 120 ? ((int8_t)(row[1])) : ((int8_t)(cursor + ((int8_t)(row[1])) - 1));
            matcher->inputWindowLength = ((uint8_t)(row[1] + 1U));
            matcher->pc = ((uint8_t)(++pc));
            matcher->historyCursor = ((uint8_t)(cursor));
            break;
        case SelectContinue:
            if (matcher->matcherPhase == 0 || matcher->matcherPhase == 1 || matcher->matcherPhase == 3) {
                matcher->selectedAnimation = row[1];
                if (work->animationDecisions.one == 2) {
                    matcher->resultKind = 2;
                    matcher->resultCode = 19;
                    work->matcherPhase = 3;
                } else {
                    const uint8_t condition = FightSpecialCondition(matcher);
                    if (!condition) {
                        uint32_t overlap;
                        SelectFightAnimation(0, matcher->selectedAnimation);
                        work->nextAnimationCountdown = 1;
                        work->animationDecisions.four = 1;
                        overlap = NextFightInputMask(matcher, pc) & matcher->pendingInput;
                        if (overlap) {
                            matcher->resultCode = 14;
                            matcher->resultKind = 2;
                            matcher->classifyMask = overlap;
                            work->matcherPhase = 3;
                        }
                    } else if (condition <= 3) {
                        work->pendingRyoAnimation = 7;
                        if (condition == 3)
                            SelectFallbackFightAnimation(g_fightingStyleInputHistory[0].held, g_fightingStyleInputHistory[0].triggered, matcher);
                        matcher->resultKind = 2;
                        matcher->resultCode = condition == 1 ? 18 : condition == 2 ? 21 : 19;
                        work->matcherPhase = 3;
                    }
                }
                ++matcher->matchedInputCount;
            }
            matcher->pc = ((uint8_t)(++pc));
            matcher->historyCursor = ((uint8_t)(cursor));
            break;
        case SelectAltA:
        case SelectAltB:
            if ((matcher->matcherPhase == 1 || matcher->matcherPhase == 3) && !(matcher->pendingInput | matcher->previousInput)) {
                matcher->selectedAnimation = row[1];
                matcher->pc = ((uint8_t)(++pc));
                matcher->historyCursor = ((uint8_t)(cursor));
            } else {
                matcher->matcherPhase = 2;
                if (!matcher->classifyCode)
                    matcher->classifyCode = 13;
                matcher->matchedOrDisabled = 1;
                stop = true;
            }
            break;
        case InputMask: {
            FightingStyleInput *input;
            FightInputHistoryRow history;
            uint32_t combined;
            if (cursor > matcher->inputWindowEnd) {
                if (!matcher->matcherPhase) {
                    matcher->matcherPhase = 2;
                    matcher->classifyCode = 20;
                } else if (matcher->matcherPhase == 3) {
                    matcher->matcherPhase = 2;
                    matcher->classifyCode = 0;
                }
                stop = true;
            }
            if (cursor >= ((int8_t)(g_fightingStyleHistoryCursor))) {
                stop = true;
                break;
            }
            matcher->programInputIndex = ((uint8_t)(pc));
            input = &(g_fightingStyleInputHistory[cursor]);
            {
    struct FightInputHistoryRow initialValue2 = {0};
    initialValue2.held = input->held;
    initialValue2.triggered = input->triggered;
    history = initialValue2;
}
            combined = AccumulateFightInput(matcher, &history, row[1]);
            if (combined == row[1]) {
                matcher->matcherPhase = 3;
                matcher->previousInput = 0;
                matcher->pendingInput = 0;
                ++pc;
            } else if (matcher->previousInput) {
                matcher->matcherPhase = 2;
                matcher->matchedOrDisabled = 1;
                stop = true;
            } else if ((combined & row[1]) == row[1]) {
                matcher->pendingInput = combined ^ row[1];
                ++pc;
            } else {
                matcher->pendingInput = combined;
            }
            ++cursor;
            break;
        }
        default:
            break;
        }
        if (stop)
            break;
    }
    if (initialHistory == ((int8_t)(matcher->historyCursor))) {
        matcher->pendingInput = 0;
        matcher->previousInput = 0;
    }
    return 0;
}

int8_t UpdateFightCommandMatchers(FightingStyleMatcher *ryo, FightingStyleMatcher *opponent) {
    FightingStyleInput previous;
    int32_t result;
    FightingStyleWork *work;
    result = -1;
    work = &(g_fightingStyleWork);
    switch (work->matcherPhase) {
    case 0:
        work->matcherPhase = 1;
        goto done;
    case 1:
        if (work->animationDecisions.one)
            goto classify;
        if (!--ryo->initCountdown) {
            ryo->resultKind = 2;
            ryo->resultCode = 20;
            work->matcherPhase = 4;
            goto done;
        }
        if (!(g_inputState.slots[0].pressedPriority & 0xf606U))
            goto done;
        ryo->inputWindowLength = 120;
        ryo->inputWindowEnd = 120;
        opponent->inputWindowLength = 120;
        opponent->inputWindowEnd = 120;
        work->matcherPhase = 2;
        SHEN_ATTR(fallthrough);
    case 2:
        RecordFightingStyleInput();
        if (work->animationDecisions.one)
            goto classify;
        if (!--ryo->inputWindowLength) {
            if (!opponent->ended && !ryo->ended) {
                if (work->animationDecisions.one != 2 && opponent->matchedInputCount &&
                    ((int8_t)(ryo->matchedInputCount)) < ((int8_t)(opponent->matchedInputCount)) && !FightSpecialCondition(opponent)) {
                    work->animationDecisions.three = 1;
                    opponent->classifyCode = 23;
                    opponent->resultKind = 1;
                    ryo->matchedOrDisabled = 1;
                    if (!work->animationDecisions.one)
                        work->animationDecisions.one = 1;
                    work->animationDecisions.four = 1;
                    work->matcherPhase = 4;
                    goto done;
                }
                ryo->resultKind = 2;
                ryo->bootstrapMaskHigh = 1;
                if (!opponent->matchedInputCount && !ryo->matchedInputCount)
                    SelectFallbackFightAnimation(g_fightingStyleInputHistory[0].held, g_fightingStyleInputHistory[0].triggered, ryo);
                goto classify;
            }
            ryo->matchedOrDisabled = 1;
            opponent->matchedOrDisabled = 1;
        }
        if (opponent->commandId != 0xffffU && !opponent->matchedOrDisabled)
            AdvanceFightCommandMatcher(opponent, 0);
        if (!ryo->matchedOrDisabled)
            AdvanceFightCommandMatcher(ryo, 1);
        if (opponent->matchedOrDisabled && ryo->matchedOrDisabled) {
            if (opponent->commandId != 0xffffU && opponent->ended) {
                if (work->animationDecisions.one == 2 || FightSpecialCondition(opponent))
                    goto done;
                SelectFightAnimation(0, opponent->selectedAnimation);
                work->animationDecisions.three = 1;
                opponent->classifyCode = 22;
                if (!work->animationDecisions.one)
                    work->animationDecisions.one = 1;
                work->animationDecisions.four = 1;
                opponent->resultKind = 1;
                work->matcherPhase = 4;
                goto done;
            }
            if (ryo->ended) {
                if (ryo->bootstrapMaskHigh) {
                    if (!opponent->matchedInputCount && !ryo->matchedInputCount)
                        SelectFallbackFightAnimation(g_fightingStyleInputHistory[0].held, g_fightingStyleInputHistory[0].triggered, ryo);
                    ryo->resultCode = 17;
                    work->matcherPhase = 3;
                    ryo->resultKind = 2;
                } else if (work->animationDecisions.one == 2) {
                    ryo->resultKind = 2;
                    ryo->resultCode = 19;
                    work->matcherPhase = 3;
                } else {
                    const uint8_t condition = FightSpecialCondition(ryo);
                    if (!condition) {
                        work->animationDecisions.three = 1;
                        if (!work->animationDecisions.one)
                            work->animationDecisions.one = 1;
                        if (!opponent->matchedInputCount || ((int8_t)(opponent->matchedInputCount)) <= ((int8_t)(ryo->matchedInputCount))) {
                            ryo->resultKind = 1;
                            SelectFightAnimation(0, ryo->selectedAnimation);
                        } else {
                            opponent->classifyCode = 23;
                            opponent->resultKind = 1;
                        }
                        work->animationDecisions.four = 1;
                        work->matcherPhase = 4;
                    } else if (condition <= 3) {
                        if (!ryo->matchedInputCount)
                            work->pendingRyoAnimation = 7;
                        if (condition == 3 && !opponent->matchedInputCount && !ryo->matchedInputCount)
                            SelectFallbackFightAnimation(g_fightingStyleInputHistory[0].held, g_fightingStyleInputHistory[0].triggered, ryo);
                        ryo->resultKind = 2;
                        ryo->resultCode = condition == 1 ? 18 : condition == 2 ? 21 : 19;
                        work->matcherPhase = 3;
                    }
                }
            } else if (ryo->matcherPhase == 2) {
                if (!opponent->matchedInputCount && !ryo->matchedInputCount)
                    SelectFallbackFightAnimation(g_fightingStyleInputHistory[0].held, g_fightingStyleInputHistory[0].triggered, ryo);
                ryo->resultKind = 2;
                work->matcherPhase = 3;
            }
        }
        break;
    case 3:
        RecordFightingStyleInput();
        if (!--ryo->retryCountdown) {
            ryo->bootstrapMaskHigh = 1;
            if (ryo->matcherPhase != 1 && (!ryo->classifyCode || ryo->classifyCode == 13)) {
                FightingStyleResult classification;
                ryo->matcherPhase = 2;

                ryo->classifyCode = ClassifyRecentFightInput(ryo, &classification);
                ryo->classifyMask = classification.classificationMask;
                ryo->classifyLength = classification.classificationLength;
                ryo->classifyReferenceCount = ryo->matchedInputCount;
                opponent->classifyReferenceCount = opponent->matchedInputCount;
            }
            work->matcherPhase = 4;
        }
        break;
    case 4:
        goto zero;
    default:
        goto done;
    }
    goto fallback;
classify:
    work->matcherPhase = 3;
    goto done;
fallback:
    previous = ReadFightHistory(((int8_t)(g_fightingStyleHistoryCursor)) - 1);
    TrySelectFallbackFightAnimation(previous.held, previous.triggered, ryo, opponent);
    goto done;
zero:
    result = 0;
done:
    return result;
}

bool SeparateFightCharacters(uint32_t first, uint32_t second) {
    float distance;
    uint16_t yaw;
    float x;
    float z;
    Vector3 firstPosition;
    Vector3 secondPosition;
    GetFightPosition(first, &firstPosition);
    GetFightPosition(second, &secondPosition);
    distance = CalculatePlanarDistanceSquaredBetweenPoints(&secondPosition, &firstPosition);
    if (!(distance < 0.9f))
        return false;
    yaw = Shenmue_Atan2Fixed(secondPosition.x - firstPosition.x, secondPosition.z - firstPosition.z);
    x = FightingStyle_NegativeSine(yaw) * (0.9f - distance);
    z = FightingStyle_NegativeCosine(yaw) * (0.9f - distance);
    secondPosition.x += x;
    secondPosition.z += z;
    SetFightPosition(second, &secondPosition);
    return true;
}

bool PushFightCharacterAway(uint32_t first, uint32_t second) {
    int32_t index;
    Vector3 secondRoot;
    Vector3 firstRoot;
    float distances[4];
    int32_t closest;
    uint16_t yaw;
    float x;
    float z;
    Vector3 position;
    Vector3 joints[4];
    for (index = 0; index < 4; ++index) {
        int32_t node;
        memcpy(&node, kFightingStylePresentation + 96 + index * 4, sizeof(node));
        GetFightNodePosition(first, node, &joints[index]);
    }

    GetFightNodePosition(second, 2, &secondRoot);
    GetFightNodePosition(first, 2, &firstRoot);

    { int32_t index = 0;
for (; index < 4; ++index)
        distances[index] = CalculatePlanarDistanceSquaredBetweenPoints(&secondRoot, &joints[index]);
}

    if (distances[0] < distances[1] && distances[0] < distances[2] && distances[0] < distances[3])
        closest = 0;
    else if (distances[1] < distances[2] && distances[1] < distances[3])
        closest = 1;
    else if (distances[2] < distances[3])
        closest = 2;
    else
        closest = 3;
    if (!(distances[closest] < 0.099999994f))
        return false;
    yaw = Shenmue_Atan2Fixed(secondRoot.x - firstRoot.x, secondRoot.z - firstRoot.z);
    x = FightingStyle_NegativeSine(yaw) * (-distances[closest] + 0.099999994f);
    z = FightingStyle_NegativeCosine(yaw) * (0.099999994f - distances[closest]);

    GetFightPosition(second, &position);
    position.x += x;
    position.z += z;
    SetFightPosition(second, &position);
    return true;
}

bool ResolveFightCommandAnimations(FightingStyleMatcher *ryo, FightingStyleMatcher *opponent) {
    uint8_t requested[2];
    Vector3i rotation;
    Vector3 position;
    FightingStyleWork *work;
    requested[0] = 0;
    requested[1] = 0;
    work = &(g_fightingStyleWork);
    if (!work->resolvedRyoAnimation)
        work->pendingRyoAnimation = 850;
    if (!work->resolvedOpponentAnimation)
        work->pendingOpponentAnimation = 850;
    if (((int8_t)(work->battleId)) >= 1) {
        switch ((int8_t)(work->animationDecisions.one)) {
        case 0:
            break;
        case 1:
            ++work->comboFrameCounter;
            if (work->comboFrameCounter >= work->comboWindowOpen && work->comboFrameCounter <= work->comboWindowClose && work->resolvedRyoAnimation != 7 &&
                CanResolveFightAnimation(work->ryoCharacterId)) {
                switch (work->currentRyoAnimation) {
                case 1167:
                case 1178:
                    work->nextAnimationCountdown = 1;
                    break;
                case 1177:
                    work->nextAnimationCountdown = 6;
                    break;
                default:
                    work->nextAnimationCountdown = 3;
                    break;
                }
                work->animationDecisions.one = 2;
                work->animationDecisions.two = 2;
                work->animationDecisions.four = 1;
                work->animationDecisions.three = 1;
            }
            break;
        default:
            ++work->comboFrameCounter;
            break;
        }
        switch ((int8_t)(work->animationDecisions.two)) {
        case 0:
            if ((work->stageId == 3 || work->stageId == 4 || work->stageId == 5 || work->stageId == 6) && work->blendTimer && !--work->blendTimer &&
                work->battleId == 2) {
                work->pendingOpponentAnimation = 795;
                work->currentOpponentAnimation = 795;
                work->reactionFrameCounter = 0;
                work->animationDecisions.two = 1;
                {
                    const SHEN_BYTE *const cue = MOTN_FindAnimationExtraRecord(work->currentOpponentAnimation, 2);
                    work->reactionWindowOpen = ((const int16_t *)(cue))[1];
                    work->reactionWindowClose = ((const int16_t *)(cue))[2];
                }
            }
            break;
        case 1:
            ++work->reactionFrameCounter;
            if (work->reactionWindowOpen <= work->reactionFrameCounter && work->reactionFrameCounter <= work->reactionWindowClose &&
                CanResolveFightAnimation(work->opponentCharacterId)) {
                work->ryoDamageCountdown = 3;
                work->animationDecisions.one = 2;
                work->animationDecisions.two = 2;
                work->animationDecisions.extra = 1;
                if (!ryo->resultCode) {
                    ryo->resultKind = 2;
                    ryo->resultCode = 19;
                }
            }
            break;
        default:
            ++work->reactionFrameCounter;
            break;
        }
        if (work->ryoDamageCountdown && !((int16_t)(--work->ryoDamageCountdown))) {
            const SHEN_BYTE *const cue = MOTN_FindAnimationExtraRecord(((uint16_t)(work->currentOpponentAnimation)), 5);
            work->pendingRyoAnimation = cue ? ((const uint16_t *)(cue))[1] : DefaultFightDamageAnimation(work->ryoCharacterId);
        }
        if (work->nextAnimationCountdown && !((int16_t)(--work->nextAnimationCountdown))) {
            const SHEN_BYTE *const cue = MOTN_FindAnimationExtraRecord(((uint16_t)(work->currentRyoAnimation)), 5);
            if (cue)
                work->pendingOpponentAnimation = ((const uint16_t *)(cue))[1];
            else if (work->currentRyoAnimation == 1178)
                work->pendingOpponentAnimation = 1180;
            else
                work->pendingOpponentAnimation = DefaultFightDamageAnimation(work->opponentCharacterId);
        }
    }
    if (work->pendingRyoAnimation && (work->pendingRyoAnimation != work->resolvedRyoAnimation || work->pendingRyoDirty)) {
        switch (GetFightAnimation(work->ryoCharacterId)) {
        case 1178:
            if (work->pendingRyoAnimation == 1177 && GetFightAnimationMetric(work->opponentCharacterId) < 6.0f)
                goto opponent;
            break;
        case 1213:
            if (work->pendingRyoAnimation == 1214 && GetFightAnimationMetric(work->ryoCharacterId) < 24.0f)
                goto opponent;
            break;
        }
        if ((((int8_t)(ryo->resultKind)) == 1 || ((int8_t)(opponent->resultKind)) == 1) && g_fightingStyleWork.animationDecisions.three == 1) {
            SetFightPoseDimensions(work->ryoCharacterId, 2, 1);
            SetFightPoseMode(work->ryoCharacterId, 1);
        }
        RequestFightAnimation(work->ryoCharacterId, ((uint16_t)(work->pendingRyoAnimation)));
        work->pendingRyoDirty = 0;
        requested[0] = 1;
        if (!work->battleId) {
            switch (work->pendingRyoAnimation) {
            case 1167:
                ApplyRelativeFightTransform(work->ryoCharacterId, work->ryoCharacterId, kFightingStyleSetupCoordinates, 0x8000);
                break;
            case 1178:
                ApplyRelativeFightTransform(work->ryoCharacterId, work->ryoCharacterId, kFightingStyleSetupCoordinates + 6, 0);
                work->ryoRotationPending = 1;
                break;
            case 1177:
                ApplyRelativeFightTransform(work->ryoCharacterId, work->ryoCharacterId, kFightingStyleSetupCoordinates + 15, 0);
                work->ryoRotationPending = 1;
                break;
            case 1213:
                ApplyRelativeFightTransform(work->ryoCharacterId, work->ryoCharacterId, kFightingStyleSetupCoordinates + 24, 0);
                work->ryoRotationPending = 1;
                break;
            case 1214:
                ApplyRelativeFightTransform(work->ryoCharacterId, work->ryoCharacterId, kFightingStyleSetupCoordinates + 27, 0);
                work->ryoRotationPending = 1;
                break;
            case 850:
                if (work->ryoRotationPending) {
                    work->ryoRotationPending = 0;
                    GetFightAccumulatedRotation(work->ryoCharacterId, &rotation);
                    SetFightRotation(work->ryoCharacterId, &rotation);
                }
                break;
            }
        } else {
            switch (work->pendingRyoAnimation) {
            case 1167:
                ApplyRelativeFightTransform(work->ryoCharacterId, work->ryoCharacterId, kFightingStyleSetupCoordinates + 3, 0x8000);
                break;
            case 1178:
                ApplyRelativeFightTransform(work->ryoCharacterId, work->opponentCharacterId, kFightingStyleSetupCoordinates + 9, 0x8000);
                work->ryoRotationPending = 1;
                break;
            case 1177:
                ApplyRelativeFightTransform(work->ryoCharacterId, work->opponentCharacterId, kFightingStyleSetupCoordinates + 18, 0);
                work->ryoRotationPending = 1;
                break;
            case 850:
                if (work->ryoRotationPending) {
                    work->ryoRotationPending = 0;
                    GetFightAccumulatedRotation(work->ryoCharacterId, &rotation);
                    SetFightRotation(work->ryoCharacterId, &rotation);
                }
                break;
            }
        }
        if (work->pendingRyoAnimation == 188)
            SetFightMotionActive(work->ryoCharacterId, 0);
        work->resolvedRyoAnimation = work->pendingRyoAnimation;
    }
opponent:
    if (work->pendingOpponentAnimation && (work->pendingOpponentAnimation != work->resolvedOpponentAnimation || work->pendingOpponentDirty)) {
        if (work->battleId) {
            RequestFightAnimation(work->opponentCharacterId, ((uint16_t)(work->pendingOpponentAnimation)));
            work->pendingOpponentDirty = 0;
            requested[1] = 1;
            switch (work->pendingOpponentAnimation) {
            case 1180:
                ApplyRelativeFightTransform(work->opponentCharacterId, work->opponentCharacterId, kFightingStyleSetupCoordinates + 12, 0x8000);
                work->opponentRotationPending = 1;
                break;
            case 1179:
                ApplyRelativeFightTransform(work->opponentCharacterId, work->opponentCharacterId, kFightingStyleSetupCoordinates + 21, 0);
                work->opponentRotationPending = 1;
                break;
            case 850:
                if (work->opponentRotationPending) {
                    work->opponentRotationPending = 0;
                    GetFightAccumulatedRotation(work->opponentCharacterId, &rotation);
                    SetFightRotation(work->opponentCharacterId, &rotation);
                }
                break;
            case 311:
            case 845:
                GetFightRotation(work->ryoCharacterId, &rotation);
                SetFightRotation(work->opponentCharacterId, &rotation);
                break;
            case 1168:
                break;
            }
        }
        work->resolvedOpponentAnimation = work->pendingOpponentAnimation;
    }
    if (work->battleId) {
        if (GetFightAnimation(work->ryoCharacterId) == 850 && !requested[0]) {
            GetFightPosition(work->opponentCharacterId, &position);
            TurnFightCharacterToward(work->ryoCharacterId, &position, 1820);
        }
        if (GetFightAnimation(work->opponentCharacterId) == 850 && !requested[1]) {
            GetFightPosition(work->ryoCharacterId, &position);
            TurnFightCharacterToward(work->opponentCharacterId, &position, 1820);
        }
    }
    if (work->animationDecisions.mirror && work->pendingRyoAnimation &&
        (work->pendingRyoAnimation == 226 || work->pendingRyoAnimation == 255 || work->pendingRyoAnimation == 259 || work->pendingRyoAnimation == 184)) {
        Vector3i rotation;
        GetFightRotation(work->ryoCharacterId, &rotation);
        rotation.y = ((int32_t)(((uint32_t)(rotation.y)) + 0x8000U));
        SetFightRotation(work->ryoCharacterId, &rotation);
    }
    if (FightAnimationEnded(work->ryoCharacterId) && work->resolvedRyoAnimation == 188)
        work->pendingRyoAnimation = 850;
    if (((int8_t)(work->battleId)) > 0 && work->currentRyoAnimation != 1167 && work->currentRyoAnimation != 1177 && work->currentRyoAnimation != 1178) {
        SeparateFightCharacters(work->ryoCharacterId, work->opponentCharacterId);
        if (work->animationDecisions.one == 2 && work->animationDecisions.two == 2) {
            if (work->animationDecisions.four)
                PushFightCharacterAway(work->ryoCharacterId, work->opponentCharacterId);
            else if (work->animationDecisions.extra)
                PushFightCharacterAway(work->opponentCharacterId, work->ryoCharacterId);
        }
    }
    if (work->resolvedRyoAnimation && work->resolvedRyoAnimation != 850 && work->resolvedRyoAnimation != 188 && FightAnimationEnded(work->ryoCharacterId)) {
        work->resolvedRyoAnimation = 0;
        SetFightPoseMode(work->ryoCharacterId, 0);
    }
    if (work->resolvedOpponentAnimation && work->resolvedOpponentAnimation != 850 && work->resolvedOpponentAnimation != 188 &&
        FightAnimationEnded(work->opponentCharacterId))
        work->resolvedOpponentAnimation = 0;
    if (work->pendingRyoAnimation == work->resolvedRyoAnimation)
        work->pendingRyoAnimation = 0;
    if (work->pendingOpponentAnimation == work->resolvedOpponentAnimation)
        work->pendingOpponentAnimation = 0;
    return (work->resolvedRyoAnimation == 850 || work->resolvedRyoAnimation == 188) &&
        (work->resolvedOpponentAnimation == 850 || work->resolvedOpponentAnimation == 188);
}

void ReportFightCommandResult(const FightingStyleMatcher * unused) {
}

void FightCommandFailed(FightingStyleMatcher *matcher) {
    ReportFightCommandResult(matcher);
}

bool SelectFightingStyleCommand() {
    float width;
    float height;
    int8_t row;
    uint16_t input;
    ScreenSpaceFillParams parameters;
    memcpy(&parameters.halfScreenX, kFightingStylePresentation, sizeof(parameters.halfScreenX));
    memcpy(&parameters.halfScreenY, kFightingStylePresentation + 4, sizeof(parameters.halfScreenY));

    memcpy(&width, kFightingStylePresentation + 8, sizeof(width));
    memcpy(&height, kFightingStylePresentation + 12, sizeof(height));
    parameters.scaledWidth = ((int16_t)(TruncateToInt32(width)));
    parameters.scaledHeight = ((int16_t)(TruncateToInt32(height)));
    parameters.colour = 0x7f000000;
    parameters.maxExtent = 0.0f;
    FightingStyle_DrawFill(&parameters);
    set_debug_text_position(((int8_t)(kFightingStylePresentation[16])), ((int8_t)(kFightingStylePresentation[17])));
    DrawText_Debug(((const char *)(kFightingStylePresentation + 24)));
    set_debug_text_position(((int8_t)(kFightingStylePresentation[20])), ((int8_t)(kFightingStylePresentation[21])));
    DrawText_Debug(((const char *)(kFightingStylePresentation + 48)));
    for (row = ((int8_t)(kFightingStylePresentation[22])); row < ((int8_t)(kFightingStylePresentation[23])); ++row) {
        int8_t command = ((int8_t)(((int8_t)(g_fightingStyleWork.ryoCommand)) + row));
        if (command < 0)
            command = ((int8_t)(command + 48));
        if (command > 47)
            command = ((int8_t)(command - 48));
        set_debug_text_position(((int8_t)(kFightingStylePresentation[18])), row * 2 + ((int8_t)(kFightingStylePresentation[19])));
        DrawText_Debug(((const char *)(kFightingStylePrograms[command].name)));
    }
    input = g_inputState.slots[0].pressedPriority;
    if (input & 0x1000U)
        --g_fightingStyleWork.ryoCommand;
    if (input & 0x2000U)
        ++g_fightingStyleWork.ryoCommand;
    if (((int16_t)(g_fightingStyleWork.ryoCommand)) < 0)
        g_fightingStyleWork.ryoCommand = 47;
    if (((int16_t)(g_fightingStyleWork.ryoCommand)) > 47)
        g_fightingStyleWork.ryoCommand = 0;
    return (input & 0x400U) != 0;
}

bool UpdateFightingStyleRuntime() {
    FightingStyleWork *work = &(g_fightingStyleWork);
    bool finished = false;
    switch (work->substate) {
    case 6:
        GetFightPosition(work->ryoCharacterId, &work->setupPosition);
        GetFightRotation(work->ryoCharacterId, &work->setupRotation);
        work->setupYaw = work->setupRotation.y;
        work->opponentSetupRotation.x = work->setupRotation.x;
        work->opponentSetupRotation.y = ((uint16_t)(TruncateToInt32(((((float)(work->setupRotation.y)) / 182.04443f) + 180.0f) * 8192.0f / 45.0f)));
        if (work->stageId == 2)
            work->opponentSetupRotation.y = work->setupRotation.y;
        work->opponentSetupRotation.z = work->setupRotation.z;
        if (work->battleId == 2)
            SetFightRotation(work->opponentCharacterId, &work->opponentSetupRotation);
        work->opponentSetupPosition.x = __builtin_fmaf(1.4f, FightingStyle_NegativeSine(work->setupRotation.y), work->setupPosition.x);
        work->opponentSetupPosition.y = work->setupPosition.y;
        work->opponentSetupPosition.z = __builtin_fmaf(1.4f, FightingStyle_NegativeCosine(work->setupRotation.y), work->setupPosition.z);
        if (work->battleId == 2)
            SetFightPosition(work->opponentCharacterId, &work->opponentSetupPosition);
        SetFightMotionActive(work->ryoCharacterId, 1);
        if (work->battleId == 2)
            SetFightMotionActive(work->opponentCharacterId, 1);
        work->substate = 7;
        break;
    case 7:
        work->substate = 8;
        break;
    case 8:
        work->resolvedRyoAnimation = 0;
        work->resolvedOpponentAnimation = 0;
        InitializeFightingStyleMatcher();
        LoadFightMoveFromTable(&g_fightingStyleMatchers[0]);
        LoadFightMoveFromTable(&g_fightingStyleMatchers[1]);
        work->substate = 9;
        break;
    case 9:
        g_fightingStyleAnimationDecisions[0] = ((uint8_t)(UpdateFightCommandMatchers(&g_fightingStyleMatchers[0], &g_fightingStyleMatchers[1])));
        if (((int8_t)(g_fightingStyleAnimationDecisions[0])) != -1)
            work->substate = 11;
        break;
    case 11:
        if (g_fightingStyleAnimationDecisions[1]) {
            SetFightPoseMode(work->ryoCharacterId, 0);
            if ((g_fightingStyleMatchers[0].resultKind == 1 || g_fightingStyleMatchers[1].resultKind == 1) && work->animationDecisions.three == 1)
                FightCommandSucceeded(&g_fightingStyleMatchers[0]);
            else
                FightCommandFailed(&g_fightingStyleMatchers[0]);
            work->substate = 12;
        }
        break;
    case 12:
        work->substate = 8;
        finished = true;
        break;
    default:
        break;
    }
    g_fightingStyleAnimationDecisions[1] = ResolveFightCommandAnimations(&g_fightingStyleMatchers[0], &g_fightingStyleMatchers[1]);
    return finished;
}

void VFMA_UpdateFightingStyle() {
    FightingStyleWork *work = &(g_fightingStyleWork);
    FightingStyleMatcher *ryo = &(g_fightingStyleMatchers[0]);
    FightingStyleMatcher *opponent = &(g_fightingStyleMatchers[1]);
    switch (work->state) {
    case 0:
        if (work->ryoCommand) {
            ryo->commandId = work->ryoCommand;
            opponent->commandId = work->opponentCommand;
            work->state = 3;
        } else {
            work->state = 2;
        }
        break;
    case 2:
        if (SelectFightingStyleCommand())
            work->state = 3;
        break;
    case 3:
        work->battleId = ((uint8_t)(kFightingStylePrograms[((int16_t)(ryo->commandId))].battle));
        work->stageId = ((uint8_t)(kFightingStylePrograms[((int16_t)(ryo->commandId))].stage));
        work->state = 4;
        work->substate = 6;
        break;
    case 4:
        if (UpdateFightingStyleRuntime())
            work->state = 5;
        break;
    case 5:
        work->result->phase = 2;
        work->result->inputIndex = ryo->programInputIndex;
        if ((ryo->resultKind == 1 || opponent->resultKind == 1) && work->animationDecisions.three == 1) {
            work->result->commandState = 1;
            if (opponent->resultKind == 1) {
                if (opponent->classifyCode == 22) {
                    work->result->resultCode = 22;
                } else if (opponent->classifyCode == 23) {
                    work->result->resultCode = 23;
                    work->result->classificationReferenceCount = opponent->classifyReferenceCount;
                }
            }
        } else {
            work->result->commandState = 2;
            if (ryo->classifyCode) {
                work->result->resultCode = ryo->classifyCode;
                work->result->classificationMask = ryo->classifyMask;
                work->result->classificationLength = ryo->classifyLength;
                work->result->classificationReferenceCount = ryo->classifyReferenceCount;
            } else {
                work->result->resultCode = ryo->resultCode;
            }
        }
        break;
    default:
        break;
    }
    ++work->result->frameCounter;
    ++work->scriptTicks;
}

#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)) && (SHENMUE_IS_DEMO)
const uint8_t kFightingStylePresentation[144] = {0x00, 0x00, 0xa0, 0x43, 0x00, 0x00, 0x70, 0x43, 0x00, 0x00, 0xf0, 0x43, 0x00, 0x00, 0xb4, 0x43,
    0x09, 0x05, 0x08, 0x10, 0x07, 0x10, 0xfc, 0x05, 0x53, 0x65, 0x6c, 0x65, 0x63, 0x74, 0x20, 0x61, 0x20, 0x6c, 0x65, 0x61, 0x72, 0x6e, 0x69, 0x6e, 0x67, 0x20,
    0x54, 0x72, 0x69, 0x63, 0x6b, 0x00, 0x3e, 0x00, 0x00, 0x00, 0x31, 0x0a, 0x00, 0x00, 0x32, 0x0a, 0x00, 0x00, 0x33, 0x3a, 0x25, 0x64, 0x3a, 0x25, 0x64, 0x3a,
    0x25, 0x64, 0x0a, 0x00, 0x34, 0x0a, 0x00, 0x00, 0x35, 0x0a, 0x00, 0x00, 0x68, 0x69, 0x74, 0x3a, 0x25, 0x64, 0x0a, 0x00, 0xc0, 0xae, 0xb8, 0xf9, 0xa1, 0xaa,
    0x0a, 0x00, 0x0c, 0x00, 0x00, 0x00, 0x12, 0x00, 0x00, 0x00, 0x1b, 0x00, 0x00, 0x00, 0x22, 0x00, 0x00, 0x00, 0x73, 0x63, 0x65, 0x6e, 0x65, 0x2f, 0x25, 0x30,
    0x32, 0x64, 0x2f, 0x25, 0x63, 0x25, 0x63, 0x25, 0x63, 0x25, 0x63, 0x00, 0x73, 0x63, 0x65, 0x6e, 0x65, 0x2f, 0x25, 0x30, 0x32, 0x64, 0x2f, 0x6d};
#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)) && (SHENMUE_IS_DEMO)
const float kFightingStyleSetupCoordinates[31] = {0.0f, 0.0f, 1.3f, 0.0f, 0.0f, 1.3f, 0.0f, 0.0f, 0.0f, 0.09483f, 0.0f, 1.3508779f, 0.09483f, 0.0f,
    1.3508779f, 0.64892495f, 0.0f, 0.54253197f, 0.024186999f, 0.0f, 0.68946695f, 0.024186999f, 0.0f, 0.68946695f, 0.0f, 0.0f, 0.0f, -0.091075994f, 0.0f,
    0.695839f, 0.0f};
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/scen/retail_dc.h"
#include "s1/task/char_retail_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/motion_dc.h"
#include "s1/fight_pose_dc.h"
#include "s1/motion_keyframes_dc.h"
#include "s1/motion_manager_dc.h"
#include "platform/dc/matrix_dc.h"
#include "s1/task/scnt_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/input_dc.h"
#include "s1/task/came_dc.h"
#include "s1/debug_print_dc.h"
#include "platform/dc/sdk_dc.h"
#include "common/math_dc.h"
#include <string.h>

extern const float kFightingStyleSetupCoordinates[31];
extern int32_t g_vfBattleForceEndRequested;
int8_t CanResolveFightAnimation(uint32_t id);
uint32_t DefaultFightDamageAnimation(uint32_t unused);
uint32_t GetFightAnimation(uint32_t id);
float GetFightAnimationMetric(uint32_t id);
void SetFightPoseDimensions(uint32_t id, uint32_t columns, uint32_t rows);
void SetFightPoseMode(uint32_t id, uint32_t mode);
void RestoreFightAnimationRotation(uint32_t id);
void RequestFightAnimation(uint32_t id, uint32_t animation);
void SetFightForcedFrameTime(uint32_t id, float frame);
void SetFightScriptEndFrame(uint32_t id, float frame);
void ApplyRelativeFightTransform(uint32_t target, uint32_t reference, const float *offset, int32_t yawOffset);
void SetFightMotionActive(uint32_t id, int8_t active);
void GetFightRotation(uint32_t id, Vector3i *rotation);
void SetFightRotation(uint32_t id, const Vector3i *rotation);
void GetFightPosition(uint32_t id, Vector3 *position);
void SetFightPosition(uint32_t id, const Vector3 *position);
int32_t TurnFightCharacterToward(uint32_t id, const Vector3 *target, int32_t limit);
uint32_t FightAnimationEnded(uint32_t id);
int32_t SeparateFightCharacters(uint32_t first, uint32_t second);
int32_t PushFightCharacterAway(uint32_t first, uint32_t second);
void SetFightBasePose(uint32_t id, int32_t pose);
void FightCommandSucceeded(const FightCommandMatcher *unused);
void FightCommandFailed(const FightCommandMatcher *matcher);
void GetFightAccumulatedRotation(uint32_t id, Vector3i *rotation);
void GetFightAnimationRoot(uint32_t id, int16_t animation, Vector3 *root);
int32_t ResolveFightCommandAnimations(FightCommandMatcher *ryo, FightCommandMatcher *opponent);

static const uint32_t kFightingStyleCommands[158] = {8, 8, 7, 128, 3, 208, 6, 8, 8, 7, 64, 3, 215, 6, 8, 8, 7, 64, 8, 3, 7, 1, 15, 1, 3, 1546, 6, 8, 8, 7,
    128, 3, 208, 6, 8, 8, 7, 129, 3, 1178, 6, 8, 12, 7, 129, 5, 1178, 7, 2, 3, 1177, 6, 8, 12, 7, 129, 5, 1178, 7, 2, 3, 1177, 6, 8, 15, 7, 64, 7, 64, 3, 215,
    6, 8, 15, 7, 64, 7, 64, 8, 15, 7, 2, 3, 1213, 6, 8, 15, 7, 64, 7, 64, 8, 15, 7, 2, 5, 1213, 8, 10, 7, 2, 3, 1214, 6, 8, 8, 7, 64, 3, 215, 6, 8, 4, 7, 64,
    8, 3, 7, 3, 15, 1, 3, 1208, 6, 8, 4, 7, 128, 3, 208, 6, 8, 4, 7, 128, 7, 2, 3, 1288, 6, 8, 8, 7, 64, 3, 215, 6, 8, 4, 7, 64, 8, 3, 7, 12, 3, 1539, 6};

const FightingStyleProgram kFightingStylePrograms[77] = {
    {(const uint8_t *)"00:DUMMY", 0, kFightingStyleCommands + 0, 0},
    {(const uint8_t *)"01:DUMMY", 0, kFightingStyleCommands + 0, 0},
    {(const uint8_t *)"02:DUMMY", 0, kFightingStyleCommands + 0, 0},
    {(const uint8_t *)"03:DUMMY", 0, kFightingStyleCommands + 0, 0},
    {(const uint8_t *)"04:DUMMY", 0, kFightingStyleCommands + 0, 0},
    {(const uint8_t *)"05:DUMMY", 0, kFightingStyleCommands + 0, 0},
    {(const uint8_t *)"06:DUMMY", 0, kFightingStyleCommands + 0, 0},
    {(const uint8_t *)"07:DUMMY", 0, kFightingStyleCommands + 0, 0},
    {(const uint8_t *)"08:DUMMY", 0, kFightingStyleCommands + 0, 0},
    {(const uint8_t *)"09:DUMMY", 0, kFightingStyleCommands + 0, 0},
    {(const uint8_t *)"10:DUMMY", 0, kFightingStyleCommands + 0, 0},
    {(const uint8_t *)"11:DUMMY", 0, kFightingStyleCommands + 0, 0},
    {(const uint8_t *)"12:DUMMY", 0, kFightingStyleCommands + 0, 0},
    {(const uint8_t *)"13:DUMMY", 0, kFightingStyleCommands + 0, 0},
    {(const uint8_t *)"14:DUMMY", 0, kFightingStyleCommands + 0, 0},
    {(const uint8_t *)"15:DUMMY", 0, kFightingStyleCommands + 0, 0},
    {(const uint8_t *)"16:DUMMY", 0, kFightingStyleCommands + 0, 0},
    {(const uint8_t *)"17:DUMMY", 0, kFightingStyleCommands + 0, 0},
    {(const uint8_t *)"18:DUMMY", 0, kFightingStyleCommands + 0, 0},
    {(const uint8_t *)"19:DUMMY", 0, kFightingStyleCommands + 0, 0},
    {(const uint8_t *)"20:DUMMY", 0, kFightingStyleCommands + 0, 0},
    {(const uint8_t *)"21:DUMMY", 0, kFightingStyleCommands + 0, 0},
    {(const uint8_t *)"22:DUMMY", 0, kFightingStyleCommands + 0, 0},
    {(const uint8_t *)"23:DUMMY", 0, kFightingStyleCommands + 0, 0},
    {(const uint8_t *)"24:DUMMY", 0, kFightingStyleCommands + 0, 0},
    {(const uint8_t *)"25:DUMMY", 0, kFightingStyleCommands + 0, 0},
    {(const uint8_t *)"26:DUMMY", 0, kFightingStyleCommands + 0, 0},
    {(const uint8_t *)"27:DUMMY", 0, kFightingStyleCommands + 0, 0},
    {(const uint8_t *)"28:DUMMY", 0, kFightingStyleCommands + 0, 0},
    {(const uint8_t *)"29:DUMMY", 0, kFightingStyleCommands + 0, 0},
    {(const uint8_t *)"30:DUMMY", 0, kFightingStyleCommands + 0, 0},
    {(const uint8_t *)"31:DUMMY", 0, kFightingStyleCommands + 0, 0},
    {(const uint8_t *)"32:DUMMY", 0, kFightingStyleCommands + 0, 0},
    {(const uint8_t *)"33:DUMMY", 0, kFightingStyleCommands + 0, 0},
    {(const uint8_t *)"34:DUMMY", 0, kFightingStyleCommands + 0, 0},
    {(const uint8_t *)"35:DUMMY", 0, kFightingStyleCommands + 0, 0},
    {(const uint8_t *)"36:DUMMY", 0, kFightingStyleCommands + 0, 0},
    {(const uint8_t *)"37:DUMMY", 0, kFightingStyleCommands + 0, 0},
    {(const uint8_t *)"38:DUMMY", 0, kFightingStyleCommands + 0, 0},
    {(const uint8_t *)"39:DUMMY", 0, kFightingStyleCommands + 0, 0},
    {(const uint8_t *)"40:DUMMY", 0, kFightingStyleCommands + 0, 0},
    {(const uint8_t *)"41:DUMMY", 0, kFightingStyleCommands + 0, 0},
    {(const uint8_t *)"42:DUMMY", 0, kFightingStyleCommands + 0, 0},
    {(const uint8_t *)"43:DUMMY", 0, kFightingStyleCommands + 0, 0},
    {(const uint8_t *)"44:DUMMY", 0, kFightingStyleCommands + 0, 0},
    {(const uint8_t *)"45:DUMMY", 0, kFightingStyleCommands + 0, 0},
    {(const uint8_t *)"46:DUMMY", 0, kFightingStyleCommands + 0, 0},
    {(const uint8_t *)"47:DUMMY", 0, kFightingStyleCommands + 0, 0},
    {(const uint8_t *)"48:DUMMY", 0, kFightingStyleCommands + 0, 0},
    {(const uint8_t *)"49:DUMMY", 0, kFightingStyleCommands + 0, 0},
    {(const uint8_t *)"50:DUMMY", 0, kFightingStyleCommands + 0, 0},
    {(const uint8_t *)"51:DUMMY", 0, kFightingStyleCommands + 0, 0},
    {(const uint8_t *)"52:DUMMY", 0, kFightingStyleCommands + 0, 0},
    {(const uint8_t *)"53:DUMMY", 0, kFightingStyleCommands + 0, 0},
    {(const uint8_t *)"54:DUMMY", 0, kFightingStyleCommands + 0, 0},
    {(const uint8_t *)"55:DUMMY", 0, kFightingStyleCommands + 0, 0},
    {(const uint8_t *)"56:DUMMY", 0, kFightingStyleCommands + 0, 0},
    {(const uint8_t *)"57:DUMMY", 0, kFightingStyleCommands + 0, 0},
    {(const uint8_t *)"58:DUMMY", 0, kFightingStyleCommands + 0, 0},
    {(const uint8_t *)"59:DUMMY", 0, kFightingStyleCommands + 0, 0},
    {(const uint8_t *)"60:TYU KEN", 0, kFightingStyleCommands + 7, 0},
    {(const uint8_t *)"61:TYU KEN", 0, kFightingStyleCommands + 14, 0},
    {(const uint8_t *)"62:ENSEN HAIRYU_A", 3, kFightingStyleCommands + 27, 0},
    {(const uint8_t *)"63:ENSEN HAIRYU_B", 3, kFightingStyleCommands + 34, 0},
    {(const uint8_t *)"64:ENSEN HAIRYU_C", 3, kFightingStyleCommands + 41, 0},
    {(const uint8_t *)"65:DUMMY", 0, kFightingStyleCommands + 0, 0},
    {(const uint8_t *)"66:DUMMY", 0, kFightingStyleCommands + 0, 0},
    {(const uint8_t *)"67:ENSEN HAIRYU_D", 3, kFightingStyleCommands + 52, 2},
    {(const uint8_t *)"68:TORNADO KICK_A", 0, kFightingStyleCommands + 63, 0},
    {(const uint8_t *)"69:TORNADO KICK_B", 0, kFightingStyleCommands + 72, 0},
    {(const uint8_t *)"70:TORNADO KICK_C", 0, kFightingStyleCommands + 85, 0},
    {(const uint8_t *)"71:KASANE ATE", 0, kFightingStyleCommands + 104, 0},
    {(const uint8_t *)"72:KASANE ATE", 0, kFightingStyleCommands + 111, 0},
    {(const uint8_t *)"73:ENSEN KOSYU_A", 0, kFightingStyleCommands + 124, 0},
    {(const uint8_t *)"74:ENSEN KOSYU_B", 0, kFightingStyleCommands + 131, 0},
    {(const uint8_t *)"75:KAGEMI_A", 1, kFightingStyleCommands + 140, 0},
    {(const uint8_t *)"76:KAGEMI_B", 1, kFightingStyleCommands + 147, 0}};
uint8_t g_fightingStyleAnimationDecisions[2] = {0};

void LookupFightComboWindow();
int8_t SelectFightingStyleCommand();
uint32_t FightReactionEnabled(uint32_t unused);
uint8_t ClassifyRecentFightInput(FightCommandMatcher *matcher, FightingStyleResult *result);

bool ShouldMirrorFightingStyleInput() {
    Vector3 position;
    Vector3 eye;
    Vector3 angle;
    Vector3 direction;
    float product;
    Character *character;
    character = CHID_Find(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, g_fightingStyleWork.ryoCharacterId);
    CHAR_GetPosition(character, &position);
    angle.x = FightingStyle_NegativeSine(g_fightingStyleWork.setupYaw);
    angle.y = 0.0f;
    angle.z = FightingStyle_NegativeCosine(g_fightingStyleWork.setupYaw);
    direction.x = angle.z;
    direction.y = 0.0f;
    direction.z = -angle.x;
    CAME_GetEyePosition(&eye);
    angle.x = eye.x - position.x;
    angle.y = 0.0f;
    angle.z = eye.z - position.z;
    product = njInnerProduct(&angle, &direction);
    set_debug_text_position(3, 4);
    return product < 0.0f ? 1 : 0;
}

void InitializeFightingStyleMatcher() {
    FightingStyleWork *work;
    {
        int8_t index;
        for (index = 0; index < 120; ++index) {
            g_fightingStyleInputHistory[index].held = 0;
            g_fightingStyleInputHistory[index].triggered = 0;
            g_fightingStyleInputHistory[index].retained04 = 0;
        }
    }
    work = &(g_fightingStyleWork);
    g_fightingStyleHistoryCursor = 0;
    work->animationDecisions.mirror = work->battleId ? 1 : 0;
    work->matcherPhase = 0;
    work->animationDecisions.one = 0;
    work->animationDecisions.two = 0;
    work->currentRyoAnimation = 0;
    work->currentOpponentAnimation = 0;
    work->pendingRyoDirty = 0;
    work->pendingOpponentDirty = 0;
    work->animationDecisions.four = 0;
    work->animationDecisions.extra = 0;
    work->blendTimer = 20;
    work->animationDecisions.three = 0;
    work->ryoDamageCountdown = 0;
    work->nextAnimationCountdown = 0;
    work->scriptTicks = 0;
    work->ryoRotationPending = 0;
    work->opponentRotationPending = 0;
    work->pendingBlendSpeedA = -1.0f;
    work->pendingBlendSpeedB = -1.0f;
    work->forceEnd = 0;
    work->ryoRequestYaw = 0;
    work->ryoRequestedAnimation = 0;
    work->opponentRequestYaw = 0;
    work->opponentRequestedAnimation = 0;
    SetFightPoseMode(work->ryoCharacterId, 0);
    g_vfBattleForceEndRequested = 0;
}

int32_t LoadFightMoveFromTable(FightCommandMatcher *matcher) {
    const uint32_t *commands;
    uint8_t count;
    int8_t found;
    matcher->selectedAnimation = 0;
    matcher->savedInput = 0;
    matcher->pendingInput = 0;
    matcher->previousInput = 0;
    matcher->hasDirectionHistory = 0;
    matcher->lastDirection = 0;
    matcher->resultKind = 0;
    matcher->matcherPhase = 0;
    matcher->pc = 0;
    matcher->historyCursor = 0;
    matcher->ended = 0;
    matcher->resultCode = 0;
    matcher->classifyCode = 0;
    matcher->bootstrapMaskHigh = 0;
    matcher->initCountdown = 240;
    matcher->programInputIndex = 0;
    matcher->retryCountdown = 30;
    matcher->matchedInputCount = 0;
    matcher->inputWindowEnd = 120;
    if (matcher->commandId == -1) {
        matcher->matchedOrDisabled = 1;
        return 1;
    }
    matcher->matchedOrDisabled = 0;
    commands = kFightingStylePrograms[matcher->commandId].commands;
    count = 0;
    found = 0;
    do {
        if (*commands == ((uint32_t)(InputMask))) {
            ++count;
            if (!found)
                found = 1;
        }
        commands += 2;
    } while (*commands != ((uint32_t)(End)));
    matcher->inputOpcodeCount = count;
    return 0;
}

void LookupFightComboWindow() {
    const int16_t *const cue = ((const int16_t *)(MOTN_FindAnimationExtraRecord(g_fightingStyleWork.currentRyoAnimation, 2)));
    if (cue) {
        g_fightingStyleWork.comboWindowOpen = cue[1] - 1;
        g_fightingStyleWork.comboWindowClose = cue[2];
        g_fightingStyleWork.comboFrameCounter = 0;
    } else if (g_fightingStyleWork.pendingRyoAnimation == 792) {
        g_fightingStyleWork.comboWindowOpen = 3;
        g_fightingStyleWork.comboWindowClose = 6;
        g_fightingStyleWork.comboFrameCounter = 0;
    } else if (g_fightingStyleWork.pendingRyoAnimation == 870) {
        g_fightingStyleWork.comboWindowOpen = 6;
        g_fightingStyleWork.comboWindowClose = 9;
        g_fightingStyleWork.comboFrameCounter = 0;
    }
}

void SelectFallbackFightAnimation(int16_t held, int16_t triggered, const FightCommandMatcher *matcher) {
    uint32_t current;
    int32_t direction;
    FightingStyleWork *work = &(g_fightingStyleWork);
    work->animationDecisions.one = 2;
    work->animationDecisions.two = 2;
    if (matcher->matchedInputCount)
        return;
    current = GetFightAnimation(work->ryoCharacterId);
    if (current != 208 && current != 215 && current != 841 && current != 850 && current != 861)
        return;
    if (triggered & 4U) {
        direction = 0;
        if (!ShouldMirrorFightingStyleInput()) {
            if (held & 0x10U)
                direction = 3;
            if (held & 0x20U)
                direction = 7;
        } else {
            if (held & 0x20U)
                direction = 3;
            if (held & 0x10U)
                direction = 7;
        }
        if (held & 0x40U)
            direction = 5;
        if (held & 0x80U)
            direction = 1;
        switch (direction) {
        case 0:
            if ((triggered & 4U) && !(held & 0xf0U))
                work->pendingRyoAnimation = ShouldMirrorFightingStyleInput() ? 1271 : 1272;
            break;
        case 1:
            work->pendingRyoAnimation = 1059;
            break;
        case 3:
            work->pendingRyoAnimation = 1271;
            break;
        case 5:
            work->pendingRyoAnimation = 1246;
            break;
        case 7:
            work->pendingRyoAnimation = 1272;
            break;
        }
    } else {
        if (!ShouldMirrorFightingStyleInput()) {
            if (held & 0x10U)
                work->pendingRyoAnimation = 841;
            if (held & 0x20U)
                work->pendingRyoAnimation = 861;
        } else {
            if (held & 0x20U)
                work->pendingRyoAnimation = 841;
            if (held & 0x10U)
                work->pendingRyoAnimation = 861;
        }
        if (held & 0x40U)
            work->pendingRyoAnimation = 215;
        if (held & 0x80U)
            work->pendingRyoAnimation = 208;
    }
    if (held & 8U)
        work->pendingRyoAnimation = 583;
    if (triggered & 1U)
        work->pendingRyoAnimation = 792;
    if (triggered & 2U)
        work->pendingRyoAnimation = 870;
    if (work->pendingRyoAnimation == 792 || work->pendingRyoAnimation == 870)
        LookupFightComboWindow();
}

float GetFightAnimationTargetDistance(uint16_t animation) {
    Vector3 root;
    Vector3 position;
    GetFightPosition(g_fightingStyleWork.ryoCharacterId, &position);
    GetFightAnimationRoot(g_fightingStyleWork.ryoCharacterId, ((int16_t)(animation)), &root);
    root.x += position.x;
    root.y = position.y;
    root.z += position.z;
    return CalculatePlanarDistanceSquaredBetweenPoints(&root, &g_fightingStyleWork.setupPosition);
}

int32_t TrySelectFallbackFightAnimation(int16_t held, int16_t triggered, const FightCommandMatcher *ryo, const FightCommandMatcher *opponent) {
    uint16_t current;
    int32_t direction;
    int32_t selected = 0;
    uint16_t animation = 0;
    if (ryo->matchedInputCount || opponent->matchedInputCount || ((int8_t)(ryo->matcherPhase)) == 3 || ((int8_t)(ryo->matcherPhase)) == 1 ||
        ((int8_t)(opponent->matcherPhase)) == 3 || ((int8_t)(opponent->matcherPhase)) == 1)
        return 0;
    current = GetFightAnimation(g_fightingStyleWork.ryoCharacterId);
    if (current == 208 || current == 215 || current == 841 || current == 850 || current == 861) {
        direction = 0;
        if (!ShouldMirrorFightingStyleInput()) {
            if (held & 0x10U)
                direction = 3;
            if (held & 0x20U)
                direction = 7;
        } else {
            if (held & 0x20U)
                direction = 3;
            if (held & 0x10U)
                direction = 7;
        }
        if (held & 0x40U)
            direction = 5;
        if (held & 0x80U)
            direction = 1;
        if (triggered & 4U) {
            switch (direction) {
            case 0:
                if ((triggered & 4U) && !(held & 0xf0U))
                    animation = ShouldMirrorFightingStyleInput() ? 1271 : 1272;
                break;
            case 3:
                animation = 1271;
                break;
            case 7:
                animation = 1272;
                break;
            case 5:
                animation = 1246;
                break;
            case 1:
                animation = 1059;
                break;
            }
        } else if (triggered & 0xf0U) {
            switch (direction) {
            case 0:
                break;
            case 3:
                animation = 841;
                break;
            case 7:
                animation = 861;
                break;
            case 5:
                animation = 215;
                break;
            case 1:
                animation = 208;
                break;
            }
        }
        if (triggered & 8U)
            animation = 583;
        if (triggered & 1U)
            animation = 792;
        if (triggered & 2U)
            animation = 870;
        if (!animation) {
            selected = 0;
        } else if (GetFightAnimationTargetDistance(animation) < 1.0f) {
            g_fightingStyleWork.pendingRyoAnimation = animation;
            selected = 1;
        } else {
            selected = 0;
        }
        if (selected)
            g_fightingStyleWork.pendingRyoDirty = 1;
    }
    return selected;
}

void SelectFightAnimation(int32_t unused, uint32_t animation) {
    const int16_t *cue;
    FightingStyleWork *work = &(g_fightingStyleWork);
    work->pendingRyoAnimation = animation;
    work->currentRyoAnimation = animation;
    cue = ((const int16_t *)(MOTN_FindAnimationExtraRecord(work->currentRyoAnimation, 2)));
    if (((int8_t)(work->battleId)) >= 2 && (work->stageId == 3 || work->stageId == 4 || work->stageId == 5 || work->stageId == 6)) {
        work->comboWindowOpen = 0;
        work->comboWindowClose = 1000;
        work->comboFrameCounter = 0;
    } else if (cue) {
        work->comboWindowOpen = cue[1];
        work->comboWindowClose = cue[2];
        work->comboFrameCounter = 0;
    } else {
        work->comboWindowOpen = 0;
        work->comboWindowClose = 0;
        work->comboFrameCounter = 0;
    }
}

int8_t FightSpecialCondition(const FightCommandMatcher *matcher) {
    const FightingStyleWork *work = &(g_fightingStyleWork);
    if (((int8_t)(work->battleId)) >= 2 && !matcher->matchedInputCount && (work->stageId == 3 || work->stageId == 4 || work->stageId == 5 || work->stageId == 6)) {
        if (((int8_t)(work->animationDecisions.two)) != 1)
            return 1;
        if (!((int8_t)(FightReactionEnabled(work->ryoCharacterId))))
            return 2;
        if (work->reactionFrameCounter > ((int16_t)(work->reactionWindowOpen)))
            return 3;
    }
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

void RecordFightingStyleInput() {
    InputSlot *const slot = &g_inputState.slots[0];
    const uint16_t triggered = PackFightingStyleInput(slot->u.rawPressed);
    const uint16_t held = PackFightingStyleInput(slot->held);
    g_fightingStyleInputHistory[g_fightingStyleHistoryCursor].held = held;
    g_fightingStyleInputHistory[g_fightingStyleHistoryCursor].triggered = triggered;
    ++g_fightingStyleHistoryCursor;
    if (g_fightingStyleHistoryCursor == 120)
        g_fightingStyleHistoryCursor = 0;
}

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

uint32_t NextFightInputMask(const FightCommandMatcher *matcher, int8_t pc) {
    uint32_t mask;
    for (;;) {
        const uint32_t *row;
        ++pc;
        row = kFightingStylePrograms[matcher->commandId].commands + pc * 2;
        if (*row == ((uint32_t)(InputMask))) {
            mask = row[1];
            break;
        }
        if (*row == ((uint32_t)(End))) {
            mask = 0;
            break;
        }
    }
    return mask;
}

int32_t AdvanceFightCommandMatcher(FightCommandMatcher *matcher, int32_t unused) {
    FightingStyleWork *work;
    const int32_t initialHistory = ((int8_t)(matcher->historyCursor));
    int32_t cursor = initialHistory;
    int8_t pc = ((int8_t)(matcher->pc));
    bool stop = false;
    if (!initialHistory) {
        matcher->savedInput = 0;
        matcher->pendingInput = 0;
        matcher->previousInput = 0;
        matcher->hasDirectionHistory = 0;
    }
    work = &(g_fightingStyleWork);
    for (;;) {
        const uint32_t *const row = kFightingStylePrograms[matcher->commandId].commands + pc * 2;
        switch (*row) {
        case End:
            matcher->ended = 1;
            if (((int8_t)(matcher->matcherPhase)) == 3) {
                matcher->matcherPhase = 1;
                matcher->classifyCode = 0;
            }
            matcher->matchedOrDisabled = 1;
            stop = true;
            break;
        case Window:
            matcher->inputWindowEnd = matcher->inputWindowEnd == 120 ? ((int8_t)(row[1])) : ((int8_t)(cursor + ((int8_t)(row[1])) - 1));
            matcher->inputWindowLength = ((uint8_t)(row[1] + 1U));
            matcher->pc = ((uint8_t)(++pc));
            matcher->historyCursor = ((uint8_t)(cursor));
            break;
        case SelectContinue:
            if (((int8_t)(matcher->matcherPhase)) == 3 || ((int8_t)(matcher->matcherPhase)) == 1 || ((int8_t)(matcher->matcherPhase)) == 0) {
                matcher->selectedAnimation = row[1];
                if (((int8_t)(work->animationDecisions.one)) != 2) {
                    switch (FightSpecialCondition(matcher)) {
                    case 0: {
                        uint32_t overlap;
                        SelectFightAnimation(0, matcher->selectedAnimation);
                        work->nextAnimationCountdown = 1;
                        work->animationDecisions.four = 1;
                        overlap = NextFightInputMask(matcher, pc) & matcher->pendingInput;
                        if (overlap) {
                            matcher->resultCode = 14;
                            matcher->resultKind = 2;
                            matcher->classifyMask = overlap;
                            work->matcherPhase = 3;
                        }
                        break;
                    }
                    case 1:
                        work->pendingRyoAnimation = 583;
                        matcher->resultCode = 18;
                        matcher->resultKind = 2;
                        work->matcherPhase = 3;
                        break;
                    case 2:
                        matcher->resultKind = 2;
                        work->pendingRyoAnimation = 583;
                        matcher->resultCode = 21;
                        work->matcherPhase = 3;
                        break;
                    case 3:
                        work->pendingRyoAnimation = 583;
                        if (matcher->savedInput)
                            SelectFallbackFightAnimation(matcher->savedInput, matcher->savedInput, matcher);
                        else
                            SelectFallbackFightAnimation(g_fightingStyleInputHistory[0].held, g_fightingStyleInputHistory[0].triggered, matcher);
                        matcher->resultKind = 2;
                        matcher->resultCode = 19;
                        work->matcherPhase = 3;
                        break;
                    }
                } else {
                    matcher->resultKind = 2;
                    matcher->resultCode = 19;
                    work->matcherPhase = 3;
                }
                ++matcher->matchedInputCount;
            }
            matcher->pc = ((uint8_t)(++pc));
            matcher->historyCursor = ((uint8_t)(cursor));
            break;
        case BlendSpeedA:
            work->pendingBlendSpeedA = ((float)(((int32_t)(row[1]))));
            matcher->pc = ((uint8_t)(++pc));
            break;
        case BlendSpeedB:
            work->pendingBlendSpeedB = ((float)(((int32_t)(row[1]))));
            if (work->pendingBlendSpeedB < 0.1f)
                work->pendingBlendSpeedB = 0.001f;
            matcher->pc = ((uint8_t)(++pc));
            break;
        case ForceEnd:
            work->forceEnd = ((uint8_t)(row[1]));
            matcher->pc = ((uint8_t)(++pc));
            break;
        case SelectAltA:
        case SelectAltB:
            if ((((int8_t)(matcher->matcherPhase)) == 3 || ((int8_t)(matcher->matcherPhase)) == 1) && !(matcher->pendingInput | matcher->previousInput)) {
                matcher->selectedAnimation = row[1];
                matcher->pc = ((uint8_t)(++pc));
                matcher->historyCursor = ((uint8_t)(cursor));
            } else {
                matcher->matcherPhase = 2;
                if (!matcher->classifyCode)
                    matcher->classifyCode = 13;
                matcher->matchedOrDisabled = 1;
                stop = true;
            }
            break;
        case InputMask: {
            uint32_t combined;
            if (cursor > matcher->inputWindowEnd) {
                switch ((int8_t)(matcher->matcherPhase)) {
                case 0:
                    matcher->matcherPhase = 2;
                    matcher->classifyCode = 20;
                    break;
                case 1:
                case 2:
                    break;
                case 3:
                    matcher->matcherPhase = 2;
                    matcher->classifyCode = 0;
                    break;
                }
                stop = true;
            }
            if (cursor < ((int8_t)(g_fightingStyleHistoryCursor))) {
                matcher->programInputIndex = ((uint8_t)(pc));
                if (!matcher->hasDirectionHistory || (((int16_t)(g_fightingStyleInputHistory[cursor].triggered)) & row[1] & 0xf0U)) {
                    combined = matcher->pendingInput | ((int16_t)(g_fightingStyleInputHistory[cursor].triggered));
                    if (((int16_t)(g_fightingStyleInputHistory[cursor].triggered)) & 0xf0U)
                        matcher->hasDirectionHistory = 1;
                } else if (FightDirectionChanged(((int16_t)(g_fightingStyleInputHistory[cursor].held)), matcher->lastDirection)) {
                    combined = (((int16_t)(g_fightingStyleInputHistory[cursor].held)) & 0xf0U) | (((int16_t)(g_fightingStyleInputHistory[cursor].triggered)) & 0x0fU) | matcher->pendingInput;
                } else {
                    combined = (((int16_t)(g_fightingStyleInputHistory[cursor].triggered)) & 0x0fU) | matcher->pendingInput;
                    if (!(((int16_t)(g_fightingStyleInputHistory[cursor].held)) & 0xf0U))
                        matcher->hasDirectionHistory = 0;
                }
                if (combined & 0xf0U)
                    matcher->lastDirection = ((uint16_t)(combined & 0xf0U));
                matcher->previousInput = matcher->pendingInput;
                matcher->pendingInput = 0;
                if ((row[1] & 0xf0U) && (row[1] & combined & 0xf0U))
                    combined = (row[1] & 0xf0U) | (combined & 0x0fU);
                if (combined == row[1]) {
                    if (combined == row[1]) {
                        matcher->matcherPhase = 3;
                        matcher->previousInput = 0;
                        matcher->pendingInput = 0;
                    } else {
                        matcher->pendingInput = combined ^ row[1];
                    }
                    ++pc;
                } else if (matcher->previousInput) {
                    matcher->matcherPhase = 2;
                    matcher->matchedOrDisabled = 1;
                    stop = true;
                    matcher->savedInput = combined;
                } else if ((combined & row[1]) == row[1]) {
                    matcher->pendingInput = combined ^ row[1];
                    ++pc;
                } else {
                    matcher->pendingInput = combined;
                }
                ++cursor;
            } else {
                stop = true;
            }
            break;
        }
        default:
            break;
        }
        if (stop)
            break;
    }
    if (initialHistory == ((int8_t)(matcher->historyCursor))) {
        matcher->pendingInput = 0;
        matcher->previousInput = 0;
    }
    return 0;
}

uint8_t ClassifyRecentFightInput(FightCommandMatcher *matcher, FightingStyleResult *result) {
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
        const uint32_t *const row = kFightingStylePrograms[matcher->commandId].commands + pc * 2;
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
        case BlendSpeedA:
        case BlendSpeedB:
        case ForceEnd:
            ++pc;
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
            else if (residual & 8U)
                code = 10;
            else if (residual & 4U)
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
                            else if (diagnostic & 8U)
                                code = 10;
                            else if (diagnostic & 4U)
                                code = 11;
                            else if (diagnostic & 0xf0U)
                                code = (row[1] & 0xf0U) ? 1 : 12;
                        } else if (buttons) {
                            diagnostic = combined;
                            if (combined & 1U)
                                code = 8;
                            else if (combined & 2U)
                                code = 9;
                            else if (combined & 8U)
                                code = 10;
                            else if (combined & 4U)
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
                        else if (combined & 8U)
                            code = 5;
                        else if (combined & 4U)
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
                    else if (row[1] & 8U)
                        code = 5;
                    else if (row[1] & 4U)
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

int8_t UpdateFightCommandMatchers(FightCommandMatcher *ryo, FightCommandMatcher *opponent) {
    FightingStyleWork *work = &(g_fightingStyleWork);
    int32_t result = -1;
    switch ((int8_t)(work->matcherPhase)) {
    case 0:
        work->matcherPhase = 1;
        break;
    case 1:
        if (work->animationDecisions.one) {
            work->matcherPhase = 3;
            break;
        }
        if (!((int8_t)(--ryo->initCountdown))) {
            ryo->resultKind = 2;
            ryo->resultCode = 20;
            work->matcherPhase = 4;
            break;
        }
        if (!(g_inputState.slots[0].u.rawPressed & 0xf606U))
            break;
        ryo->inputWindowLength = 120;
        ryo->inputWindowEnd = 120;
        opponent->inputWindowLength = 120;
        opponent->inputWindowEnd = 120;
        work->matcherPhase = 2;
        SHEN_ATTR(fallthrough);
    case 2:
        RecordFightingStyleInput();
        if (work->animationDecisions.one) {
            work->matcherPhase = 3;
            break;
        }
        if (!((int8_t)(--ryo->inputWindowLength))) {
            if (!opponent->ended && !ryo->ended) {
                if (((int8_t)(work->animationDecisions.one)) != 2 && opponent->matchedInputCount && ryo->matchedInputCount < opponent->matchedInputCount &&
                    !FightSpecialCondition(opponent)) {
                    work->animationDecisions.three = 1;
                    opponent->classifyCode = 23;
                    opponent->resultKind = 1;
                    ryo->matchedOrDisabled = 1;
                    if (!work->animationDecisions.one)
                        work->animationDecisions.one = 1;
                    work->animationDecisions.four = 1;
                    work->matcherPhase = 4;
                    return -1;
                }
                ryo->resultKind = 2;
                ryo->bootstrapMaskHigh = 1;
                if (!opponent->matchedInputCount && !ryo->matchedInputCount) {
                    if (ryo->savedInput)
                        SelectFallbackFightAnimation(ryo->savedInput, ryo->savedInput, ryo);
                    else
                        SelectFallbackFightAnimation(g_fightingStyleInputHistory[0].held, g_fightingStyleInputHistory[0].triggered, ryo);
                }
                work->matcherPhase = 3;
                break;
            }
            ryo->matchedOrDisabled = 1;
            opponent->matchedOrDisabled = 1;
        }
        if (opponent->commandId != -1 && !opponent->matchedOrDisabled)
            AdvanceFightCommandMatcher(opponent, 0);
        if (!ryo->matchedOrDisabled)
            AdvanceFightCommandMatcher(ryo, 1);
        if (!opponent->matchedOrDisabled || !ryo->matchedOrDisabled)
            break;
        if (opponent->commandId != -1 && opponent->ended) {
            if (work->animationDecisions.one == 2 || FightSpecialCondition(opponent))
                break;
            SelectFightAnimation(0, opponent->selectedAnimation);
            work->animationDecisions.three = 1;
            opponent->classifyCode = 22;
            if (!work->animationDecisions.one)
                work->animationDecisions.one = 1;
            work->animationDecisions.four = 1;
            opponent->resultKind = 1;
            work->matcherPhase = 4;
            break;
        }
        if (ryo->ended) {
            if (ryo->bootstrapMaskHigh) {
                if (!opponent->matchedInputCount && !ryo->matchedInputCount) {
                    if (ryo->savedInput)
                        SelectFallbackFightAnimation(ryo->savedInput, ryo->savedInput, ryo);
                    else
                        SelectFallbackFightAnimation(g_fightingStyleInputHistory[0].held, g_fightingStyleInputHistory[0].triggered, ryo);
                }
                ryo->resultCode = 17;
                work->matcherPhase = 3;
                ryo->resultKind = 2;
            } else if (work->animationDecisions.one == 2) {
                ryo->resultKind = 2;
                ryo->resultCode = 19;
                work->matcherPhase = 3;
            } else {
                switch (FightSpecialCondition(ryo)) {
                case 0:
                    work->animationDecisions.three = 1;
                    if (!work->animationDecisions.one)
                        work->animationDecisions.one = 1;
                    if (opponent->matchedInputCount && opponent->matchedInputCount > ryo->matchedInputCount) {
                        opponent->classifyCode = 23;
                        opponent->resultKind = 1;
                    } else {
                        ryo->resultKind = 1;
                        SelectFightAnimation(0, ryo->selectedAnimation);
                    }
                    work->animationDecisions.four = 1;
                    work->matcherPhase = 4;
                    break;
                case 1:
                    if (!ryo->matchedInputCount)
                        work->pendingRyoAnimation = 583;
                    ryo->resultCode = 18;
                    ryo->resultKind = 2;
                    work->matcherPhase = 3;
                    break;
                case 2:
                    if (!ryo->matchedInputCount)
                        work->pendingRyoAnimation = 583;
                    ryo->resultKind = 2;
                    ryo->resultCode = 21;
                    work->matcherPhase = 3;
                    break;
                case 3:
                    if (!ryo->matchedInputCount)
                        work->pendingRyoAnimation = 583;
                    if (!opponent->matchedInputCount && !ryo->matchedInputCount) {
                        if (ryo->savedInput)
                            SelectFallbackFightAnimation(ryo->savedInput, ryo->savedInput, ryo);
                        else
                            SelectFallbackFightAnimation(g_fightingStyleInputHistory[0].held, g_fightingStyleInputHistory[0].triggered, ryo);
                    }
                    ryo->resultKind = 2;
                    ryo->resultCode = 19;
                    work->matcherPhase = 3;
                    break;
                }
            }
        } else if (ryo->matcherPhase == 2) {
            if (!opponent->matchedInputCount && !ryo->matchedInputCount) {
                if (ryo->savedInput)
                    SelectFallbackFightAnimation(ryo->savedInput, ryo->savedInput, ryo);
                else
                    SelectFallbackFightAnimation(g_fightingStyleInputHistory[0].held, g_fightingStyleInputHistory[0].triggered, ryo);
            }
            ryo->resultKind = 2;
            work->matcherPhase = 3;
        }
        break;
    case 3:
        RecordFightingStyleInput();
        if (!((int8_t)(--ryo->retryCountdown))) {
            ryo->bootstrapMaskHigh = 1;
            if (((int8_t)(ryo->matcherPhase)) != 1 && (!ryo->classifyCode || ((int8_t)(ryo->classifyCode)) == 13)) {
                FightingStyleResult classification;
                ryo->matcherPhase = 2;
                ryo->classifyCode = ClassifyRecentFightInput(ryo, &classification);
                ryo->classifyMask = classification.classificationMask;
                ryo->classifyLength = classification.classificationLength;
                ryo->classifyReferenceCount = ryo->matchedInputCount;
                opponent->classifyReferenceCount = opponent->matchedInputCount;
            }
            work->matcherPhase = 4;
        }
        TrySelectFallbackFightAnimation(g_fightingStyleInputHistory[g_fightingStyleHistoryCursor - 1].held,
            g_fightingStyleInputHistory[g_fightingStyleHistoryCursor - 1].triggered, ryo, opponent);
        break;
    case 4:
        result = 0;
        break;
    }
    return result;
}

int32_t ResolveFightCommandAnimations(FightCommandMatcher *ryo, FightCommandMatcher *opponent) {
    uint8_t requested[2];
    int32_t complete;
    uint32_t animation;
    int8_t separate;
    Vector3i rotation;
    Vector3 position;
    Vector3 placement;
    const SHEN_BYTE *cue;
    requested[0] = 0;
    requested[1] = 0;
    complete = 0;
    if (!g_fightingStyleWork.resolvedRyoAnimation)
        g_fightingStyleWork.pendingRyoAnimation = 850;
    if (!g_fightingStyleWork.resolvedOpponentAnimation && g_fightingStyleWork.opponentRequestedAnimation != 1179)
        g_fightingStyleWork.pendingOpponentAnimation = 850;
    if (((int8_t)(g_fightingStyleWork.battleId)) >= 1) {
        switch ((int8_t)(g_fightingStyleWork.animationDecisions.one)) {
        case 0:
            break;
        case 1:
            ++g_fightingStyleWork.comboFrameCounter;
            if (g_fightingStyleWork.comboFrameCounter >= g_fightingStyleWork.comboWindowOpen &&
                g_fightingStyleWork.comboFrameCounter <= g_fightingStyleWork.comboWindowClose && g_fightingStyleWork.resolvedRyoAnimation != 583 &&
                CanResolveFightAnimation(g_fightingStyleWork.ryoCharacterId)) {
                switch (g_fightingStyleWork.currentRyoAnimation) {
                case 1167:
                case 1178:
                    g_fightingStyleWork.nextAnimationCountdown = 1;
                    break;
                case 1177:
                    g_fightingStyleWork.nextAnimationCountdown = 12;
                    GetFightAnimationMetric(g_fightingStyleWork.ryoCharacterId);
                    GetFightAnimationMetric(g_fightingStyleWork.opponentCharacterId);
                    break;
                default:
                    g_fightingStyleWork.nextAnimationCountdown = 3;
                    break;
                }
                g_fightingStyleWork.animationDecisions.one = 2;
                g_fightingStyleWork.animationDecisions.two = 2;
                g_fightingStyleWork.animationDecisions.four = 1;
                g_fightingStyleWork.animationDecisions.three = 1;
            }
            break;
        default:
            ++g_fightingStyleWork.comboFrameCounter;
            break;
        }
        switch ((int8_t)(g_fightingStyleWork.animationDecisions.two)) {
        case 0:
            if ((g_fightingStyleWork.stageId == 3 || g_fightingStyleWork.stageId == 4 || g_fightingStyleWork.stageId == 5 || g_fightingStyleWork.stageId == 6) &&
                g_fightingStyleWork.blendTimer && !--g_fightingStyleWork.blendTimer && g_fightingStyleWork.battleId == 2) {
                g_fightingStyleWork.pendingOpponentAnimation = 795;
                g_fightingStyleWork.currentOpponentAnimation = 795;
                g_fightingStyleWork.reactionFrameCounter = 0;
                g_fightingStyleWork.animationDecisions.two = 1;
                cue = MOTN_FindAnimationExtraRecord(g_fightingStyleWork.currentOpponentAnimation, 2);
                g_fightingStyleWork.reactionWindowOpen = ((const int16_t *)(cue))[1] - 1;
                g_fightingStyleWork.reactionWindowClose = ((const int16_t *)(cue))[2];
            }
            break;
        case 1:
            ++g_fightingStyleWork.reactionFrameCounter;
            if (g_fightingStyleWork.reactionFrameCounter >= g_fightingStyleWork.reactionWindowOpen &&
                g_fightingStyleWork.reactionFrameCounter <= g_fightingStyleWork.reactionWindowClose && CanResolveFightAnimation(g_fightingStyleWork.opponentCharacterId)) {
                g_fightingStyleWork.ryoDamageCountdown = 3;
                g_fightingStyleWork.animationDecisions.one = 2;
                g_fightingStyleWork.animationDecisions.two = 2;
                g_fightingStyleWork.animationDecisions.extra = 1;
                if (!ryo->resultCode) {
                    ryo->resultKind = 2;
                    ryo->resultCode = 19;
                }
            }
            break;
        default:
            ++g_fightingStyleWork.reactionFrameCounter;
            break;
        }
        if (g_fightingStyleWork.ryoDamageCountdown && !((int16_t)(--g_fightingStyleWork.ryoDamageCountdown))) {
            cue = MOTN_FindAnimationExtraRecord(g_fightingStyleWork.currentOpponentAnimation, 5);
            g_fightingStyleWork.pendingRyoAnimation = cue ? ((const uint16_t *)(cue))[1] : DefaultFightDamageAnimation(g_fightingStyleWork.ryoCharacterId);
        }
        if (g_fightingStyleWork.nextAnimationCountdown && !--g_fightingStyleWork.nextAnimationCountdown) {
            cue = MOTN_FindAnimationExtraRecord(g_fightingStyleWork.currentRyoAnimation, 5);
            if (cue)
                g_fightingStyleWork.pendingOpponentAnimation = ((const uint16_t *)(cue))[1];
            else if (g_fightingStyleWork.currentRyoAnimation == 1178)
                g_fightingStyleWork.pendingOpponentAnimation = 1180;
            else
                g_fightingStyleWork.pendingOpponentAnimation = DefaultFightDamageAnimation(g_fightingStyleWork.opponentCharacterId);
        }
    }
    if (g_fightingStyleWork.pendingRyoAnimation && (g_fightingStyleWork.pendingRyoAnimation != g_fightingStyleWork.resolvedRyoAnimation || g_fightingStyleWork.pendingRyoDirty)) {
        switch (GetFightAnimation(g_fightingStyleWork.ryoCharacterId)) {
        case 1178:
            if (g_fightingStyleWork.pendingRyoAnimation == 1177 && GetFightAnimationMetric(g_fightingStyleWork.opponentCharacterId) < 12.0f)
                goto opponent;
            break;
        case 1213:
            if (g_fightingStyleWork.pendingRyoAnimation == 1214 && GetFightAnimationMetric(g_fightingStyleWork.ryoCharacterId) < 24.0f)
                goto opponent;
            break;
        }
        if ((((int8_t)(ryo->resultKind)) == 1 || ((int8_t)(opponent->resultKind)) == 1) && g_fightingStyleWork.animationDecisions.three == 1) {
            if (g_fightingStyleWork.forceEnd != 1) {
                SetFightPoseDimensions(g_fightingStyleWork.ryoCharacterId, 2, 0);
                SetFightPoseMode(g_fightingStyleWork.ryoCharacterId, 1);
                g_vfBattleForceEndRequested = 1;
                if (GetFightAnimation(g_fightingStyleWork.ryoCharacterId) != 850 || g_fightingStyleWork.pendingRyoAnimation != 850) {
                    if (g_fightingStyleWork.pendingRyoAnimation == 850)
                        RestoreFightAnimationRotation(g_fightingStyleWork.ryoCharacterId);
                    RequestFightAnimation(g_fightingStyleWork.ryoCharacterId, g_fightingStyleWork.pendingRyoAnimation);
                }
            }
        } else if (GetFightAnimation(g_fightingStyleWork.ryoCharacterId) != 850 || g_fightingStyleWork.pendingRyoAnimation != 850) {
            if (g_fightingStyleWork.pendingRyoAnimation == 850)
                RestoreFightAnimationRotation(g_fightingStyleWork.ryoCharacterId);
            RequestFightAnimation(g_fightingStyleWork.ryoCharacterId, g_fightingStyleWork.pendingRyoAnimation);
        }
        g_fightingStyleWork.pendingRyoDirty = 0;
        requested[0] = 1;
        if (g_fightingStyleWork.pendingBlendSpeedA > 0.0f)
            SetFightForcedFrameTime(g_fightingStyleWork.ryoCharacterId, g_fightingStyleWork.pendingBlendSpeedA);
        if (g_fightingStyleWork.pendingBlendSpeedB > 0.0f)
            SetFightScriptEndFrame(g_fightingStyleWork.ryoCharacterId, g_fightingStyleWork.pendingBlendSpeedB);
        g_fightingStyleWork.pendingBlendSpeedA = -1.0f;
        g_fightingStyleWork.pendingBlendSpeedB = -1.0f;
        if (!g_fightingStyleWork.battleId) {
            switch (g_fightingStyleWork.pendingRyoAnimation) {
            case 1167:
                ApplyRelativeFightTransform(g_fightingStyleWork.ryoCharacterId, g_fightingStyleWork.ryoCharacterId, kFightingStyleSetupCoordinates, 0x8000);
                break;
            case 1178:
                ApplyRelativeFightTransform(g_fightingStyleWork.ryoCharacterId, g_fightingStyleWork.ryoCharacterId, kFightingStyleSetupCoordinates + 6, 0);
                g_fightingStyleWork.ryoRotationPending = 1;
                break;
            case 1177:
                ApplyRelativeFightTransform(g_fightingStyleWork.ryoCharacterId, g_fightingStyleWork.ryoCharacterId, kFightingStyleSetupCoordinates + 15, 0);
                g_fightingStyleWork.ryoRotationPending = 1;
                break;
            case 1213:
                ApplyRelativeFightTransform(g_fightingStyleWork.ryoCharacterId, g_fightingStyleWork.ryoCharacterId, kFightingStyleSetupCoordinates + 24, 0);
                g_fightingStyleWork.ryoRotationPending = 1;
                break;
            case 1214:
                ApplyRelativeFightTransform(g_fightingStyleWork.ryoCharacterId, g_fightingStyleWork.ryoCharacterId, kFightingStyleSetupCoordinates + 27, 0);
                g_fightingStyleWork.ryoRotationPending = 1;
                break;
            case 1539:
                g_fightingStyleWork.ryoRotationPending = 1;
                break;
            case 850:
                SetFightPoseMode(g_fightingStyleWork.ryoCharacterId, 0);
                break;
            }
        } else {
            switch (g_fightingStyleWork.pendingRyoAnimation) {
            case 1167:
                ApplyRelativeFightTransform(g_fightingStyleWork.ryoCharacterId, g_fightingStyleWork.ryoCharacterId, kFightingStyleSetupCoordinates + 3, 0x8000);
                break;
            case 1178:
                ApplyRelativeFightTransform(g_fightingStyleWork.ryoCharacterId, g_fightingStyleWork.opponentCharacterId, kFightingStyleSetupCoordinates + 9, 0x8000);
                g_fightingStyleWork.ryoRotationPending = 1;
                break;
            case 1177:
                ApplyRelativeFightTransform(g_fightingStyleWork.ryoCharacterId, g_fightingStyleWork.opponentCharacterId, kFightingStyleSetupCoordinates + 18, 0);
                g_fightingStyleWork.ryoRotationPending = 1;
                break;
            }
        }
        if (g_fightingStyleWork.pendingRyoAnimation == 188)
            SetFightMotionActive(g_fightingStyleWork.ryoCharacterId, 0);
        g_fightingStyleWork.resolvedRyoAnimation = g_fightingStyleWork.pendingRyoAnimation;
    }
opponent:
    animation = g_fightingStyleWork.pendingOpponentAnimation;
    if (animation && (animation != g_fightingStyleWork.resolvedOpponentAnimation || g_fightingStyleWork.pendingOpponentDirty)) {
        if (g_fightingStyleWork.battleId) {
            if (animation == 850)
                RestoreFightAnimationRotation(g_fightingStyleWork.opponentCharacterId);
            RequestFightAnimation(g_fightingStyleWork.opponentCharacterId, g_fightingStyleWork.pendingOpponentAnimation);
            g_fightingStyleWork.pendingOpponentDirty = 0;
            requested[1] = 1;
            switch (g_fightingStyleWork.pendingOpponentAnimation) {
            case 1180:
                ApplyRelativeFightTransform(g_fightingStyleWork.opponentCharacterId, g_fightingStyleWork.opponentCharacterId, kFightingStyleSetupCoordinates + 12, 0x8000);
                g_fightingStyleWork.opponentRotationPending = 1;
                break;
            case 1179:
                ApplyRelativeFightTransform(g_fightingStyleWork.opponentCharacterId, g_fightingStyleWork.opponentCharacterId, kFightingStyleSetupCoordinates + 21, 0);
                g_fightingStyleWork.opponentRotationPending = 1;
                break;
            case 311:
            case 845:
                GetFightRotation(g_fightingStyleWork.ryoCharacterId, &rotation);
                SetFightRotation(g_fightingStyleWork.opponentCharacterId, &rotation);
                break;
            case 1168:
                break;
            }
        }
        g_fightingStyleWork.resolvedOpponentAnimation = g_fightingStyleWork.pendingOpponentAnimation;
    }
    if (g_fightingStyleWork.battleId) {
        if (GetFightAnimation(g_fightingStyleWork.ryoCharacterId) == 850 && !requested[0]) {
            GetFightPosition(g_fightingStyleWork.opponentCharacterId, &position);
            TurnFightCharacterToward(g_fightingStyleWork.ryoCharacterId, &position, 1820);
        }
        if (GetFightAnimation(g_fightingStyleWork.opponentCharacterId) == 850 && !requested[1]) {
            GetFightPosition(g_fightingStyleWork.ryoCharacterId, &position);
            TurnFightCharacterToward(g_fightingStyleWork.opponentCharacterId, &position, 1820);
        }
    }
    animation = g_fightingStyleWork.pendingRyoAnimation;
    if (g_fightingStyleWork.animationDecisions.mirror && animation && (animation == 226 || animation == 255 || animation == 259 || animation == 184)) {
        GetFightRotation(g_fightingStyleWork.ryoCharacterId, &rotation);
        rotation.y += 0x8000;
        SetFightRotation(g_fightingStyleWork.ryoCharacterId, &rotation);
    }
    if (FightAnimationEnded(g_fightingStyleWork.ryoCharacterId) && g_fightingStyleWork.resolvedRyoAnimation == 188)
        g_fightingStyleWork.pendingRyoAnimation = 850;
    separate = ((int8_t)(g_fightingStyleWork.battleId)) >= 1 && g_fightingStyleWork.currentRyoAnimation != 1167 && g_fightingStyleWork.currentRyoAnimation != 1177 &&
        g_fightingStyleWork.currentRyoAnimation != 1178;
    if (separate && ((int8_t)(g_fightingStyleWork.animationDecisions.one)) == 2 && ((int8_t)(g_fightingStyleWork.animationDecisions.two)) == 2) {
        if (GetFightAnimation(g_fightingStyleWork.opponentCharacterId) == 795 && GetFightAnimationMetric(g_fightingStyleWork.opponentCharacterId) == 12.0f) {
            placement.x = 65.953003f;
            placement.y = 0.0f;
            placement.z = 31.417999f;
            SetFightPosition(g_fightingStyleWork.opponentCharacterId, &placement);
        }
        SeparateFightCharacters(g_fightingStyleWork.ryoCharacterId, g_fightingStyleWork.opponentCharacterId);
        PushFightCharacterAway(g_fightingStyleWork.ryoCharacterId, g_fightingStyleWork.opponentCharacterId);
        PushFightCharacterAway(g_fightingStyleWork.opponentCharacterId, g_fightingStyleWork.ryoCharacterId);
    }
    if ((((int8_t)(ryo->resultKind)) == 1 || ((int8_t)(opponent->resultKind)) == 1) && g_fightingStyleWork.animationDecisions.three == 1 && g_fightingStyleWork.forceEnd == 1) {
        g_fightingStyleWork.resolvedRyoAnimation = 0;
        SetFightPoseMode(g_fightingStyleWork.ryoCharacterId, 0);
        complete = 1;
    } else if (g_fightingStyleWork.resolvedRyoAnimation && g_fightingStyleWork.resolvedRyoAnimation != 850 && g_fightingStyleWork.resolvedRyoAnimation != 188 &&
        FightAnimationEnded(g_fightingStyleWork.ryoCharacterId)) {
        g_fightingStyleWork.resolvedRyoAnimation = 0;
        SetFightPoseMode(g_fightingStyleWork.ryoCharacterId, 0);
    }
    if (g_fightingStyleWork.resolvedOpponentAnimation && g_fightingStyleWork.resolvedOpponentAnimation != 850 && g_fightingStyleWork.resolvedOpponentAnimation != 188 &&
        FightAnimationEnded(g_fightingStyleWork.opponentCharacterId))
        g_fightingStyleWork.resolvedOpponentAnimation = 0;
    if (!g_fightingStyleWork.resolvedRyoAnimation && !g_fightingStyleWork.resolvedOpponentAnimation)
        complete = 0;
    if (g_fightingStyleWork.opponentRequestedAnimation == 1179 && FightAnimationEnded(g_fightingStyleWork.opponentCharacterId))
        complete = 1;
    if (g_fightingStyleWork.pendingRyoAnimation == g_fightingStyleWork.resolvedRyoAnimation)
        g_fightingStyleWork.pendingRyoAnimation = 0;
    if (g_fightingStyleWork.pendingOpponentAnimation == g_fightingStyleWork.resolvedOpponentAnimation)
        g_fightingStyleWork.pendingOpponentAnimation = 0;
    if ((g_fightingStyleWork.resolvedRyoAnimation == 850 || g_fightingStyleWork.resolvedRyoAnimation == 188) &&
        (g_fightingStyleWork.resolvedOpponentAnimation == 850 || g_fightingStyleWork.resolvedOpponentAnimation == 188))
        complete = 1;
    if ((((int8_t)(ryo->resultKind)) == 1 || ((int8_t)(opponent->resultKind)) == 1) && g_fightingStyleWork.animationDecisions.three == 1 && g_fightingStyleWork.forceEnd == 1)
        complete = 1;
    return complete;
}

void ReportFightCommandResult(const FightCommandMatcher *matcher) {
    switch (((int8_t)(matcher->classifyCode)) ? ((int8_t)(matcher->classifyCode)) : ((int8_t)(matcher->resultCode))) {
    case 0:
    case 1:
    case 2:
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
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
        break;
    }
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
uint32_t FightInvalidAnimation() {
    return 0xffff;
}
#endif
