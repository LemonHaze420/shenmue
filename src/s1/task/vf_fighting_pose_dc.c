#include "common/types_dc.h"
#include "shenmue_dc.h"
#include "s1/task/vf_fighting_style_dc.h"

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

#if !MATCHING
void InitializeFightingStyleMatcher();
int32_t LoadFightMoveFromTable(FightingStyleMatcher *matcher);
void ReportFightCommandResult(const FightingStyleMatcher *unused);
int8_t UpdateFightCommandMatchers(FightingStyleMatcher *ryo, FightingStyleMatcher *opponent);
void ryoBlockControl();
#endif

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
extern const FightingStyleProgram kFightingStylePrograms[77];



void LookupFightComboWindow();
int8_t SelectFightingStyleCommand();
uint32_t FightReactionEnabled(uint32_t unused);
uint8_t ClassifyRecentFightInput(FightCommandMatcher *matcher, FightingStyleResult *result);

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
    MotionInformationWork *const motion = MOTN_getMOTM(character);
    return ((uint16_t)(MOTN_GetSignedCurrentAnimationId(motion)));
}

float GetFightAnimationMetric(uint32_t id) {
    Character *const character = CHID_Find(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, id);
    MotionInformationWork *const motion = MOTN_getMOTM(character);
    return MOTI_GetCameraPresetMetric(motion);
}

void GetFightAnimationRoot(uint32_t id, int16_t animation, Vector3 *root) {
    Vector3i rotation;
    MotionInformationWork *motion;
    Character *const character = CHID_Find(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, id);
    CHAR_GetLocalRotation(character, &rotation);
    motion = MOTN_getMOTM(character);
    MOTN_ReadRootPositionAtFrame3D(animation, motion->basePoseTemplateIndex, -1.0f, root);
    PushUnitMatrix();
    Matrix4x4_RotateAroundY_Wrapper(rotation.y);
    Matrix4x4_TransformPoint(root, root);
    Matrix4x4_Pop(1);
}

void SetFightForcedFrameTime(uint32_t id, float frame) {
    Character *const character = CHID_Find(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, id);
    MotionInformationWork *const motion = MOTN_getMOTM(character);
    if (frame > 0.0f)
        motion->forcedFrameTime = frame;
}

void SetFightScriptEndFrame(uint32_t id, float frame) {
    Character *const character = CHID_Find(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, id);
    MotionInformationWork *const motion = MOTN_getMOTM(character);
    if (frame > 0.0f)
        motion->scriptEndFrame = frame;
}

void RequestFightAnimation(uint32_t id, uint32_t animation) {
    Character *const character = CHID_Find(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, id);
    MotionInformationWork *const motion = MOTN_getMOTM(character);
    if (id == g_fightingStyleWork.ryoCharacterId) {
        g_fightingStyleWork.ryoRequestedAnimation = animation;
        g_fightingStyleWork.ryoRequestYaw = charaGetWorldYaw(character);
    } else {
        g_fightingStyleWork.opponentRequestedAnimation = animation;
        g_fightingStyleWork.opponentRequestYaw = charaGetWorldYaw(character);
    }
    MOTI_SetPendingAnimation(motion, animation);
}

uint32_t FightAnimationEnded(uint32_t id) {
    Character *const character = CHID_Find(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, id);
    MotionInformationWork *const motion = MOTN_getMOTM(character);
    return MOTI_IsAnimationComplete(motion);
}

void ApplyFightRootDisplacement(uint32_t id) {
    Vector3 displacement;
    Vector3 scale = {1.0f, 1.0f, 1.0f};
    Character *const character = CHID_Find(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, id);
    MotionInformationWork *const motion = MOTN_getMOTM(character);
    MOTI_GetRootDisplacement(motion, &displacement);
    ((float *)(&displacement))[0] = ((float *)(&displacement))[0] * ((float *)(&scale))[0];
    ((float *)(&displacement))[1] = ((float *)(&displacement))[1] * ((float *)(&scale))[1];
    ((float *)(&displacement))[2] = ((float *)(&displacement))[2] * ((float *)(&scale))[2];
    CHAR_AddAccumulatedDisplacement(character, &displacement);
}

void ApplyFightRootDisplacementReversed(uint32_t id) {
    Vector3 displacement;
    Vector3 scale = {-1.0f, -1.0f, -1.0f};
    Character *const character = CHID_Find(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, id);
    MotionInformationWork *const motion = MOTN_getMOTM(character);
    MOTI_GetRootDisplacement(motion, &displacement);
    ((float *)(&displacement))[0] = ((float *)(&displacement))[0] * ((float *)(&scale))[0];
    ((float *)(&displacement))[1] = ((float *)(&displacement))[1] * ((float *)(&scale))[1];
    ((float *)(&displacement))[2] = ((float *)(&displacement))[2] * ((float *)(&scale))[2];
    CHAR_AddAccumulatedDisplacement(character, &displacement);
}

void SetFightMotionActive(uint32_t id, int8_t active) {
    Character *const character = CHID_Find(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, id);
    MOTM_SetActive(character, active);
}

void SetFightScriptStartFrame(uint32_t id, float frame) {
    Character *const character = CHID_Find(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, id);
    MotionInformationWork *const motion = MOTN_getMOTM(character);
    motion->scriptStartFrame = frame;
}

float GetFightMotionMetric(uint32_t id) {
    Character *const character = CHID_Find(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, id);
    MotionInformationWork *const motion = MOTN_getMOTM(character);
    return MOTI_GetCameraPresetMetric(motion);
}

void SetFightBasePose(uint32_t id, int32_t pose) {
    Character *const character = CHID_Find(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, id);
    MotionInformationWork *const motion = MOTN_getMOTM(character);
    motion->motionFlags |= 0x4000;
    switch (pose) {
    case -1:
        goto clear;
    case 0:
        motion->activeBasePoseAnimIndex = 3;
        break;
    case 1:
        motion->activeBasePoseAnimIndex = 7;
        break;
    case 2:
        motion->activeBasePoseAnimIndex = 0;
        break;
    case 3:
        motion->activeBasePoseAnimIndex = 5;
        break;
    default:
        goto clear;
    }
    motion->headLookAngleCommand = 0x8066;
    return;
clear:
    motion->motionFlags &= ~0x4000;
    motion->activeBasePoseAnimIndex = 0;
    motion->headLookCurrentYaw = 0;
    motion->lookAtState = 0;
    motion->lookAtFlags = 0;
}

void SetFightPosition(uint32_t id, const Vector3 *position) {
    Character *const character = CHID_Find(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, id);
    CHAR_SetLocalPosition(character, position);
}

void GetFightNodePosition(uint32_t id, int32_t node, Vector3 *position) {
    Character *const character = CHID_Find(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, id);
    mtwkGetCharaBonePosition(character, node, position);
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
    rotation->z = 0;
    rotation->y = ((uint16_t)(MOTM_GetLocalYaw(character)));
}

int32_t FightYawDifference(int32_t first, int32_t second) {
    const int32_t forward = ((uint16_t)(second - first));
    const int32_t reverse = ((uint16_t)(first - second));
    if (forward > reverse) {
        if (first > second)
            return -(first - second);
        return -reverse;
    }
    return forward;
}

uint32_t FightYawToward(const Vector3 *from, const Vector3 *to) {
    Vector3 delta;
    const Vector3 *volatile target = to;
    const Vector3 *volatile source = from;
    delta.x = target->x - source->x;
    delta.z = target->z - source->z;
    return 0xffff & (ArcTan2Fixed(delta.x, delta.z) + 0x8000);
}

int32_t TurnFightCharacterToward(uint32_t id, const Vector3 *target, int32_t limit) {
    Vector3 position;
    Vector3i rotation;
    int32_t delta;
    int32_t magnitude;
    Vector3i *const angles = &rotation;
    Character *const character = CHID_Find(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, id);
    CHAR_GetLocalPosition(character, &position);
    CHAR_GetLocalRotation(character, angles);
    delta = FightYawDifference((ArcTan2Fixed(target->x - position.x, target->z - position.z) + 0x8000) & 0xffff, angles->y);
    magnitude = delta < 0 ? -delta : delta;
    if (magnitude > limit) {
        if (delta < 0)
            angles->y += limit;
        else
            angles->y -= limit;
        limit = 1;
    } else {
        limit = 0;
    }
    CHAR_SetLocalRotation(character, angles);
    return limit;
}

void SetFightCharacterFlag3(uint32_t id, int32_t enabled) {
    Character *const character = CHID_Find(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, id);
    CHAR_SetMotionFlags(character, 3, enabled);
}

void PlayFightSound(uint32_t sound) {
    SOND_ExecuteAICACommand(((sound & 0x7f) << 8 | (sound & 0x4f80) << 9) | 0xf00000ff, 0, 0);
}

uint32_t FightInvalidAnimation() {
    return 0xffff;
}

void FightingStyleNoOpA() {
}

void FightingStyleNoOpB() {
}

void VFMA_ReinitializeFightScriptState(int32_t ryoCharacterId, int32_t opponentCharacterId, uint16_t ryoCommand, uint16_t opponentCommand, VFFightScriptResult *result) {
    FightingStyleWork *work = &(g_fightingStyleWork);
    work->ryoCharacterId = ryoCharacterId;
    work->opponentCharacterId = opponentCharacterId;
    work->state = 0;
    work->pendingRyoAnimation = 0;
    work->pendingOpponentAnimation = 0;
    work->resolvedRyoAnimation = 0;
    work->resolvedOpponentAnimation = 0;
    work->ryoCommand = ryoCommand;
    work->opponentCommand = opponentCommand;
    work->result = result;
    work->result->phase = 0;
    work->result->commandState = 0;
    work->result->resultCode = 0;
    work->result->inputIndex = -1;
    work->result->classificationMask = 0;
    ryoBlockControl();
}

uint32_t UpdateFightingStyleRuntime() {
    FightingStyleWork *work = &(g_fightingStyleWork);
    uint32_t finished = 0;
    switch ((int8_t)work->substate) {
    case 6:
        GetFightPosition(work->ryoCharacterId, &work->setupPosition);
        GetFightRotation(work->ryoCharacterId, &work->setupRotation);
        work->setupYaw = work->setupRotation.y;
        work->opponentSetupRotation.x = work->setupRotation.x;
        work->opponentSetupRotation.y = ((int32_t)(((((float)(work->setupRotation.y)) / 182.04443f) + 180.0f) * 8192.0f / 45.0f)) & 0xffff;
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
        SetFightBasePose(work->ryoCharacterId, -1);
        SHEN_ATTR(fallthrough);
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
            work->substate = 8;
            finished = 1;
        }
        break;
    default:
        break;
    }
    g_fightingStyleAnimationDecisions[1] = ((uint8_t)(ResolveFightCommandAnimations(&g_fightingStyleMatchers[0], &g_fightingStyleMatchers[1])));
    return finished;
}

void VFMA_UpdateFightingStyle() {
    FightingStyleWork *work = &(g_fightingStyleWork);
    FightCommandMatcher *ryo = &(g_fightingStyleMatchers[0]);
    switch (work->state) {
    case 0:
        if ((int16_t)(work->ryoCommand)) {
            ryo->commandId = work->ryoCommand;
            g_fightingStyleMatchers[1].commandId = work->opponentCommand;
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
        work->battleId = ((uint8_t)(kFightingStylePrograms[ryo->commandId].battle));
        work->stageId = ((uint8_t)(kFightingStylePrograms[ryo->commandId].stage));
        work->state = 4;
        work->substate = 6;
        break;
    case 4:
        if (UpdateFightingStyleRuntime())
            work->state = 5;
        break;
    case 5:
        g_vfBattleForceEndRequested = 1;
        SetFightPoseMode(work->ryoCharacterId, 0);
        work->result->phase = 2;
        work->result->inputIndex = ryo->programInputIndex;
        if ((ryo->resultKind == 1 || g_fightingStyleMatchers[1].resultKind == 1) && work->animationDecisions.three == 1) {
            work->result->commandState = 1;
            if (g_fightingStyleMatchers[1].resultKind == 1) {
                if (g_fightingStyleMatchers[1].classifyCode == 22) {
                    work->result->resultCode = 22;
                } else if (g_fightingStyleMatchers[1].classifyCode == 23) {
                    work->result->resultCode = 23;
                    work->result->classificationReferenceCount = g_fightingStyleMatchers[1].classifyReferenceCount;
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

int8_t SelectFightingStyleCommand() {
    return 0;
}

uint32_t FightReactionEnabled(uint32_t unused) {
    return 1;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1
int8_t CanResolveFightAnimation(uint32_t id) {
    int8_t result = 0;
    const int8_t four = g_fightingStyleWork.animationDecisions.four;
    if (id == g_fightingStyleWork.ryoCharacterId) {
        const int8_t two = g_fightingStyleWork.animationDecisions.two;
        const int8_t stage = g_fightingStyleWork.stageId;
        if (two == 1 && (stage == 3 || stage == 4 || stage == 5 || stage == 6) && four)
            return 1;
        if (g_fightingStyleWork.animationDecisions.extra ||
            (((int8_t)(g_fightingStyleWork.battleId)) >= 2 && (stage == 3 || stage == 4 || stage == 5 || stage == 6) &&
                (two != 1 || g_fightingStyleWork.reactionFrameCounter > g_fightingStyleWork.reactionWindowOpen)))
            return 0;
        result = 1;
    } else {
        if (four)
            return 0;
        result = 1;
    }
    return result;
}

int32_t ClassifyFightReactionAnimation(uint32_t id) {
    int32_t result;
    const int8_t four = g_fightingStyleWork.animationDecisions.four;
    if (id == g_fightingStyleWork.ryoCharacterId) {
        const int8_t two = g_fightingStyleWork.animationDecisions.two;
        const int8_t stage = g_fightingStyleWork.stageId;
        if (two == 1 && (stage == 3 || stage == 4 || stage == 5 || stage == 6) && four)
            result = 0;
        else if (g_fightingStyleWork.animationDecisions.extra)
            result = 1;
        else if (((int8_t)(g_fightingStyleWork.battleId)) >= 2 && (stage == 3 || stage == 4 || stage == 5 || stage == 6) &&
            (two != 1 || g_fightingStyleWork.reactionFrameCounter > g_fightingStyleWork.reactionWindowOpen))
            result = 2;
        else
            result = 3;
    } else if (four) {
        result = 11;
    } else {
        result = 13;
    }
    return result;
}

uint32_t DefaultFightDamageAnimation(uint32_t unused) {
    return 845;
}

void FightCommandSucceeded(const FightCommandMatcher *unused) {
}

void FightCommandFailed(const FightCommandMatcher *matcher) {
    ReportFightCommandResult(matcher);
}

int32_t SeparateFightCharacters(uint32_t first, uint32_t second) {
    Vector3 secondPosition;
    Vector3 firstPosition;
    Vector3 push;
    float distance;
    uint32_t yaw;
    GetFightPosition(first, &firstPosition);
    GetFightPosition(second, &secondPosition);
    distance = CalculatePlanarDistanceSquaredBetweenPoints(&secondPosition, &firstPosition);
    if (distance < 0.9f) {
        yaw = (ArcTan2Fixed(secondPosition.x - firstPosition.x, secondPosition.z - firstPosition.z) + 0x8000) & 0xffff;
        push.x = FightingStyle_NegativeSine(yaw) * (0.9f - distance);
        push.z = FightingStyle_NegativeCosine(yaw) * (0.9f - distance);
        secondPosition.x += push.x;
        secondPosition.z += push.z;
        SetFightPosition(second, &secondPosition);
        return 1;
    }
    return 0;
}

int32_t PushFightCharacterAway(uint32_t first, uint32_t second) {
    int32_t nodes[4] = {12, 18, 27, 34};
    Vector3 joints[4];
    Vector3 secondRoot;
    Vector3 firstRoot;
    Vector3 push;
    Vector3 position;
    float distances[4];
    int32_t index;
    int32_t closest;
    uint32_t yaw;
    for (index = 0; index < 4; ++index)
        GetFightNodePosition(first, nodes[index], &joints[index]);
    GetFightNodePosition(second, 2, &secondRoot);
    GetFightNodePosition(first, 2, &firstRoot);
    for (index = 0; index < 4; ++index)
        distances[index] = CalculatePlanarDistanceSquaredBetweenPoints(&secondRoot, &joints[index]);
    GetFightPosition(second, &position);
    closest = -1;
    if (distances[0] < distances[1] && distances[0] < distances[2] && distances[0] < distances[3])
        closest = 0;
    if (closest == -1) {
        if (distances[1] < distances[2] && distances[1] < distances[3])
            closest = 1;
        if (closest == -1)
            closest = distances[2] < distances[3] ? 2 : 3;
    }
    if (!(distances[closest] < 0.29999998f))
        return 0;
    yaw = (ArcTan2Fixed(secondRoot.x - firstRoot.x, secondRoot.z - firstRoot.z) + 0x8000) & 0xffff;
    push.x = FightingStyle_NegativeSine(yaw) * (-distances[closest] + 0.29999998f);
    push.z = FightingStyle_NegativeCosine(yaw) * (0.29999998f - distances[closest]);
    position.x += push.x;
    position.z += push.z;
    SetFightPosition(second, &position);
    return 1;
}

#endif
