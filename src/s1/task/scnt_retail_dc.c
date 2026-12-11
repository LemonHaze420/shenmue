#include "shenmue_dc.h"

#include "s1/task/scen/retail_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/wind_dc.h"
#include "s1/task/scnt_dc.h"
#include "s1/task/scnt_dialogue_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/char_dc.h"
#include "s1/save_format_dc.h"
#include "s1/task/char_hand_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/conv_dc.h"
#include "s1/task/mmtk_dc.h"
#include "s1/ui_state_retail_dc.h"
#include "s1/player_control_dc.h"
#include "s1/face_dc.h"
#include "s1/motion_sequence_dc.h"
#include "s1/motion_manager_dc.h"
#include "s1/motion_update_dc.h"
#include "s1/task/cycle_man_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include <mathf.h>
#include <string.h>

static uint32_t freeTalkMessageCharacter = 0;
static int32_t freeTalkLastPairCommand = 0;

void SCEN_WriteAccumulatorWord(ScenarioContext *context, uint32_t value);
float Vector3_Distance(const Vector3 *first, const Vector3 *second);
float Vector3_InnerProduct(const Vector3 *first, const Vector3 *second);
float Vector3_Magnitude(const Vector3 *value);

void SCNT_RequestDialogueSurface(Task *scenario) {
    ScenarioTaskData *const work = ((ScenarioTaskData *)(HLib_GetTaskDataForTask(scenario)));
    ScntDialogueWork *const dialogue = &work->dialogue;
    dialogue->surfaceAllocationDelay = 1;
}

void ResetScenParticipantHandFaceState(uint32_t name, int32_t mode) {
    HandModelWork *hand;
    int8_t handMode;
    FaceWork *volatile face;
    Character *const character = CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, name);
    if (!character)
        return;
    handMode = mode == 1 ? -1 : 0;
    if ((hand = HND_GetRightWork(character)) != nullptr) {
        HND_ResetMotion(hand, handMode, 0, 1);
        HND_SetRootRotation(hand, 0, 0, 0);
    }
    if ((hand = HND_GetLeftWork(character)) != nullptr) {
        HND_ResetMotion(hand, handMode, 0, 1);
        HND_SetRootRotation(hand, 0, 0, 0);
    }
    if (MOTM_HasComponent(character)) {
        if ((face = FACE_GetWork(character)) != nullptr)
            FACE_SetExpressionState(face, mode, 0, 2);
    }
}

static void FreeTalkRelativePoint(uint32_t name, uint32_t other, uint32_t yaw, Vector3 *point) {
    Matrix4x4 frame;
    Vector3 position;
    Vector3 origin;
    Character *character = CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, name);
    if (!character)
        return;
    CHAR_GetPosition(character, &origin);
    character = CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, other);
    if (!character)
        return;
    CHAR_GetPosition(character, &position);
    PushUnitMatrix();
    TranslateVector(&origin);
    Matrix4x4_RotateAroundY_Wrapper(yaw);
    GetMatrix(&frame);
    InvertMatrix(&frame);
    Matrix4x4_Pop(1);
    PushUnitMatrix();
    LoadMatrix(&frame);
    Matrix4x4_TransformPoint(&position, point);
    Matrix4x4_Pop(1);
}

static uint32_t TalkNameAt(int32_t index) {
    if (index < 8)
        return g_talk_name_tbl[index];
    return ((uint32_t)(g_freeTalkPairFacing[index - 8]));
}

static int32_t FreeTalkAcos(float value) {
    if (SHEN_FABS(value) > 1.0f)
        return 0;
    return (int32_t)((0x4000U - asin_fixed16(value)) & 0xffffU);
}

static void ClearFreeTalkLook(uint32_t name) {
    Character *character;
    Vector3 zero;
    zero.z = 0.0f;
    zero.y = 0.0f;
    zero.x = 0.0f;
    character = CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, name);
    if (character) {
        MotionInformationWork *const motion = MOTN_getMOTM(character);
        if (motion)
            motion->motionControlLock = 0;
        SetCharaLookAtPosition(character, -13, nullptr, 0);
        FACE_SetLookTarget(character, 0, &zero, 8);
    }
}

static void BeginFreeTalkMotionReset(uint32_t name);
static void SetupFreeTalkPairCommand(int32_t command);
void talkConstrainRyoAndEchoFNCSMinus1(uint32_t name);
void talkEchoFNCSMinus2AndClearFacing(uint32_t name);

static void AimRyoAtCharacterHead(uint32_t name);

static void UpdatePairLookAtTargets(uint32_t name, uint32_t other);

static void CaptureFreeTalkParticipants(uint32_t name);

static void CaptureFreeTalkBaselines() {
    int8_t index;
    Vector3 node;
    Character *character;
    for (index = 0; index < 8; ++index) {
        character = CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, g_talk_name_tbl[index]);
        if (character) {
            MotionInformationWork *const motion = MOTN_getMOTM(character);
            if (motion) {
                g_freeTalkMotionIdBySlot[index] = MOTI_GetCurrentAnimationId(motion);
                g_freeTalkFacingBySlot[index] = charaGetWorldYaw(character);
                g_freeTalkRelativePosModeBySlot[index] = *((const int32_t *)(&motion->extractedYaw));
            }
        }
    }
    character = CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, freeTalkMessageCharacter);
    if (character)
        MOTM_GetWorldNodePosition(character, 4, &g_freeTalkLookTargetPos);
    character = CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, SHEN_NAME4('A', 'K', 'I', 'R'));
    if (character)
        MOTM_GetWorldNodePosition(character, 4, &g_freeTalkFaceBlendPoint);
    character = CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, freeTalkMessageCharacter);
    if (character) {
        MOTM_GetWorldNodePosition(character, 20, &node);
        g_freeTalkFaceBaselineUpperY = node.y;
        MOTM_GetWorldNodePosition(character, 35, &node);
        g_freeTalkFaceBaselineHandY = node.y;
    }
}

static void ComputePairFacing(uint32_t name, uint32_t other, int8_t pair);

static void SetupFreeTalkFacePair(int32_t pair);

static void UpdateFaceBlendSlot(int8_t pair);

static void ReorientRyoTowardTarget(const Vector3 *target, int32_t crossed) {
    Vector3 position;
    Matrix4x4 frame;
    Vector3 backwards;
    Vector3 local;
    uint32_t yaw;
    float cosine;
    MotionInformationWork *motion;
    Character *const ryo = CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, SHEN_NAME4('A', 'K', 'I', 'R'));
    if (!ryo)
        return;
    motion = MOTN_getMOTM(ryo);
    if (motion)
        motion->motionControlLock = 0;
    CHAR_GetPosition(ryo, &position);
    yaw = ((uint32_t)(charaGetWorldYaw(ryo)));
    g_freeTalkRyoFacingYaw = ((int32_t)(yaw));
    PushUnitMatrix();
    TranslateVector(&position);
    Matrix4x4_RotateAroundY_Wrapper(yaw);
    GetMatrix(&frame);
    InvertMatrix(&frame);
    Matrix4x4_Pop(1);
    PushUnitMatrix();
    LoadMatrix(&frame);
    Matrix4x4_TransformPoint(target, &local);
    Matrix4x4_Pop(1);
    backwards.x = backwards.y = 0.0f;
    backwards.z = -1.0f;
    cosine = Vector3_InnerProduct(&local, &backwards) / (Vector3_Magnitude(&local) * Vector3_Magnitude(&backwards));
    if (local.x > 0.0f) {
        if (crossed) {
            g_has_free_talk_time_limit = 0;
            yaw -= FreeTalkAcos(cosine) / 2;
        } else {
            yaw -= FreeTalkAcos(cosine);
        }
    } else {
        if (crossed) {
            g_has_free_talk_time_limit = 0;
            yaw += FreeTalkAcos(cosine) / 2;
        } else {
            yaw += FreeTalkAcos(cosine);
        }
    }
    SetLookPointDetails(ryo, 13, target, 2);
    FACE_SetLookTarget(ryo, 2, target, 8);
    position.x += 0.0009999999f;
    if (motion)
        freeTalkConv_SetMoveAndFacingConstraint(ryo, &position, ((int32_t)(yaw)), ((int32_t)(((uint16_t)(MOTI_GetCurrentAnimationId(motion))) | 0x140000U)), 0.0f, 1.0f, 0.0f, 0);
}

static void UpdateFaceTargetBlend() {
    Vector3 head;
    Vector3 blended;
    Vector3 current;
    Vector3 previous;
    Character *ryo;
    Character *target;
    if (g_freeTalkBlendFrames == -1) {
        if (g_freeTalkFaceBlendMotionGate) {
            ryo = CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, SHEN_NAME4('A', 'K', 'I', 'R'));
            if (ryo) {
                MotionInformationWork *const motion = MOTN_getMOTM(ryo);
                if (!motion)
                    return;
                if (motion->rootAngleFlags & 0x40U)
                    g_freeTalkFaceBlendMotionGate = 0;
            }
        }
        {
            const MobjCycle *const cycle = FindConfiguredCycle(SecondChara);
            if (!cycle) {
                g_freeTalkBlendFrames = 60;
            } else {
                const float threshold = cycle->moveConfig->anchorGroupCode == 4 || cycle->moveConfig->anchorGroupCode == 8 ? .5f : .7f;
                if (g_freeTalkFaceBaselineUpperY - g_freeTalkFaceBaselineHandY < threshold) {
                    g_freeTalkBlendFrames = 60;
                    g_freeTalkFaceBlendSuppressLook = 1;
                } else {
                    g_freeTalkBlendFrames = 20;
                }
            }
        }
    }
    if (SecondChara != g_prevFreeTalkPartner[0] && g_prevFreeTalkPartner[0]) {
        ryo = CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, SHEN_NAME4('A', 'K', 'I', 'R'));
        if (ryo) {
            FreeTalkRelativePoint(SHEN_NAME4('A', 'K', 'I', 'R'), SecondChara, ((uint32_t)(charaGetWorldYaw(ryo))), &current);
            FreeTalkRelativePoint(SHEN_NAME4('A', 'K', 'I', 'R'), g_prevFreeTalkPartner[0], ((uint32_t)(charaGetWorldYaw(ryo))), &previous);
            if (current.z * previous.z < 0.0f) {
                g_freeTalkPartnerCrossedHemisphere = 1;
            } else {
                g_freeTalkPartnerCrossedHemisphere = 0;
                g_prevFreeTalkPartner[0] = 0;
            }
        }
    }
    if (((int8_t)(g_freeTalkCurrentProgress)) == g_freeTalkBlendFrames) {
        g_faceFlag = 0;
        g_freeTalkCurrentProgress = 0;
        g_freeTalkBlendFrames = -1;
        g_prevFreeTalkPartner[0] = SecondChara;
        return;
    }
    if (g_freeTalkPartnerCrossedHemisphere) {
        target = CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, SecondChara);
        if (target) {
            MOTM_GetWorldNodePosition(target, 4, &current);
            ReorientRyoTowardTarget(&current, 1);
            g_faceFlag = 0;
            g_freeTalkCurrentProgress = 0;
            g_freeTalkPartnerCrossedHemisphere = 0;
            return;
        }
    }
    ++g_freeTalkCurrentProgress;
    target = CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, SecondChara);
    if (!target)
        return;
    MOTM_GetWorldNodePosition(target, 4, &head);
    blended.x = g_freeTalkLookTargetPos.x - ((float)(((int8_t)(g_freeTalkCurrentProgress)))) / ((float)(g_freeTalkBlendFrames)) * (g_freeTalkLookTargetPos.x - head.x);
    blended.y = g_freeTalkLookTargetPos.y - ((float)(((int8_t)(g_freeTalkCurrentProgress)))) / ((float)(g_freeTalkBlendFrames)) * (g_freeTalkLookTargetPos.y - head.y);
    blended.z = g_freeTalkLookTargetPos.z - ((float)(((int8_t)(g_freeTalkCurrentProgress)))) / ((float)(g_freeTalkBlendFrames)) * (g_freeTalkLookTargetPos.z - head.z);
    g_freeTalkLookTargetPos = blended;
    ryo = CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, SHEN_NAME4('A', 'K', 'I', 'R'));
    if (!ryo)
        return;
    {
        MotionInformationWork *const motion = MOTN_getMOTM(ryo);
        if (motion)
            motion->motionControlLock = 0;
    }
    SetLookPointDetails(ryo, 13, &blended, 1);
    FACE_SetLookTarget(ryo, 2, &blended, 1);
}

static void StartFreeTalkLookMotion(uint32_t name);

static void EvaluateTimeLimitAndFaceTarget(int32_t command, uint32_t name);

static void HandleFaceRecenterCommand(int32_t command, uint32_t name);

static void SetLetterExchangeAnimation(uint32_t name, int8_t give) {
    {
        Character *const ryo = CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, SHEN_NAME4('A', 'K', 'I', 'R'));
        if (ryo)
            {
                MotionInformationWork *const motion = MOTN_getMOTM(ryo);
                if (motion)
                    motion->pendingAnimId = give ? 830 : 35;
            }
    }
}

uint32_t scntCheckHasParticipant(uint32_t name) {
    if (!name)
        return 0;
    {
    Character *const character = CHID_Find(g_scenarioFunctionWork->scenarioTask, name);
    if (((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->ryo == character || cpctIsCurrentOperand(name) || cpctIsPreviousOperand(name) ||
        name == SHEN_NAME4('n', 'u', 'l', 'l') || name == SHEN_NAME4('A', 'K', 'I', 'R') || name == SHEN_NAME4('A', 'K', 'I', 'D') ||
        name == SHEN_NAME4('J', 'A', 'K', 'R') || name == SHEN_NAME4('A', 'K', 'I', '_'))
        return 1;
    return 0;
}
}

void Script_EnqueueSCNT(ScenarioContext *context, void *rawParams) {
    const uint32_t *const params = ((const uint32_t *)(rawParams));
    switch (params[0]) {
    case 0:
        g_scnfRequestedObjectName = 0;
        SCEN_WriteAccumulatorWord(context, 0);
        return;
    case 1:
        if (SCEN_IsActiveRuntimeObjectReady()) {
            RequestScenRuntimeObject(g_scnfRequestedObjectName = params[1], ((int16_t)(params[2])));
            if (SCEN_IsActiveRuntimeObjectReady()) {
                ResetScenScriptRuntimeState_s1();
                g_scnfRequestedObjectName = 0;
                SCEN_WriteAccumulatorWord(context, 0);
            } else {
                SCEN_WriteAccumulatorWord(context, 1);
            }
        } else {
            g_scnfRequestedObjectName = 0;
            SCEN_WriteAccumulatorWord(context, 0);
        }
        return;
    }
    if (g_scnfRequestedObjectName) {
        if (SCEN_IsActiveRuntimeObjectReady()) {
            ResetScenScriptRuntimeState_s1();
            g_scnfRequestedObjectName = 0;
        } else {
            if (g_scenarioFunctionWork->activeObjectName == g_scnfRequestedObjectName) {
                SCEN_WriteAccumulatorWord(context, 1);
            } else {
                g_scnfRequestedObjectName = 0;
                SCEN_WriteAccumulatorWord(context, 0);
            }
            return;
        }
    }
    SCEN_WriteAccumulatorWord(context, 0);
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

void SCNT_Enqueue(ScenarioContext *unused, void *unused1) {
    SCNT_ResetRuntime();
    CreateScenSequenceCharacters_s1();
    HLib_EnqueueTaskWithoutParameter(Freetalk_Motion_Main, 8, 0);
}

void SCNT_ResetRuntime() {
    int32_t index;
    g_freetalk_timer_complete_flag = 0;
    g_freeTalkConstraintsDisabled = 0;
    g_freeTalkCurrentCharaIsContextOperand = 0;
    g_freeTalkRyoConstrained = 0;
    g_freeTalkMotionResetPending = 0;
    bRyoFacingDirectionFlag = 0;
    g_freeTalkMotionResetCleanupPending = 0;
    g_has_free_talk_time_limit = 0;
    g_freetalk_flag_0 = 0;
    g_freeTalkDelayedFlagSetPending = 0;
    g_faceFlag = 0;
    g_freeTalkFacePairStarted = 0;
    g_freeTalkFaceBaselinesCaptured = 0;
    g_freeTalkFaceBlendSuppressLook = 0;
    freeTalkLastPairCommand = -1;
    g_prevFreeTalkPartner[0] = g_tmp_chara_rot_y = g_freeTalkFaceBaselineHandY = g_freeTalkFaceBaselineUpperY = 0.0f;
    g_scenarioFunctionWork->u.flagBytes[3] &= 0xfeU;
    index = 0;
    do {
        g_talk_name_tbl[index] = 0xffffffffU;
        g_freeTalkMotionIdBySlot[index] = 0xffffffffU;
        g_freeTalkFacingBySlot[index] = 0;
        g_freeTalkRelativePosModeBySlot[index] = 0;
        g_freeTalkPairFacing[index] = 0;
        g_freeTalkParticipantRestorePending[index] = 0;
        g_freeTalkConstraintCompletionPending[index] = 0;
        g_freeTalkFaceBlendUpdatePending[index] = 0;
        g_freeTalkPairSetupPending[index] = 0;
    } while (++index < 8);
}

void Freetalk_Motion_Main(TaskData *unused) {
    int8_t index;
    int32_t command;
    FreeTalkEvent event;
    FreeTalkEvent reply;
    const int32_t inbound = AcquireScenarioRelationQueue(SHEN_NAME4('S', 'C', 'N', 'A'));
    const int32_t outbound = AcquireScenarioRelationQueue(SHEN_NAME4('S', 'C', 'N', 'F'));
    if (bRyoFacingDirectionFlag)
        UpdatePairLookAtTargets(g_freeTalkPairLookActor, g_freeTalkPairHeadSource);
    for (index = 0; index < 8; ++index) {
        if ((int8_t)g_freeTalkConstraintCompletionPending[index]) {
            Character *character =
                CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, g_freeTalkConstraintCharaByTalkSlot[index]);
            if (character && !charaHasBlockingTPMRequest(character)) {
                if (g_freeTalkParticipantMobjRestorePending) {
                    SetTaggedPayloadsSuspended(g_freeTalkConstraintCharaByTalkSlot[index], 0);
                    g_freeTalkParticipantMobjRestorePending = 0;
                }
                g_freeTalkConstraintCompletionPending[index] = 0;
            }
        }
    }
    if (g_has_free_talk_time_limit) {
        ++g_freetalk_timer_frames;
        if ((int8_t)g_freetalk_timer_frames == 20) {
            g_has_free_talk_time_limit = 0;
            g_freetalk_timer_frames = 0;
            g_freetalk_timer_complete_flag = 1;
            ReorientRyoTowardTarget(g_freeTalkTargetPoint, 0);
        }
    }
    if (g_faceFlag)
        UpdateFaceTargetBlend();
    for (index = 0; index < 10; ++index) {
        if ((int8_t)g_freeTalkFaceBlendUpdatePending[index])
            UpdateFaceBlendSlot(index);
    }
    if (g_freeTalkDelayedFlagSetPending) {
        ++g_freeTalkLetterExchangeFrameCounter;
        if ((int8_t)g_freeTalkLetterExchangeFrameCounter != 45)
            return;
        g_freeTalkDelayedFlagSetPending = 0;
        g_freeTalkLetterExchangeFrameCounter = 0;
        {
            Character *const ryo =
                CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, SHEN_NAME4('A', 'K', 'I', 'R'));
            Character *const letter =
                CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, SHEN_NAME4('S', 'M', 'A', 'L'));
            if (letter && ryo) {
                Task *const task = CHAR_GetOwnerTask(letter);
                CHAR_SetVisibilityEnabled(letter, 1);
                if (task)
                    HLib_ResumeTask(task);
                CHAR_SetMotionFlags(letter, 3, 1);
                if (CHAR_HasMotionFlags(letter, 3)) {
                    Vector3 offset;
                    Vector3i rotation;
                    offset.x = 0.14999999f;
                    offset.y = 0.0f;
                    offset.z = -0.14999999f;
                    rotation.x = 0xe38f;
                    rotation.y = 0x9c72;
                    rotation.z = 0xee39;
                    fixoSetCharaPos(letter, ryo, 18, &offset, &rotation);
                }
            }
        }
    }
    if (g_freetalk_flag_0) {
        ++g_freeTalkLetterExchangeFrameCounter;
        if ((int8_t)g_freeTalkLetterExchangeFrameCounter != 40)
            return;
        g_freetalk_flag_0 = 0;
        g_freeTalkLetterExchangeFrameCounter = 0;
        {
            Character *const letter =
                CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, SHEN_NAME4('S', 'M', 'A', 'L'));
            if (letter) {
                Task *const task = CHAR_GetOwnerTask(letter);
                CHAR_SetVisibilityEnabled(letter, 0);
                if (task)
                    HLib_DelayTask(task, 0);
                CHAR_SetMotionFlags(letter, 3, 0);
            }
        }
    }
    if (g_freeTalkMotionResetCleanupPending) {
        ++g_freeTalkMotionResetCleanupFrameCounter;
        if ((int8_t)g_freeTalkMotionResetCleanupFrameCounter != 30)
            return;
        g_freeTalkMotionResetCleanupPending = 0;
        g_freeTalkMotionResetCleanupFrameCounter = 0;
        {
            Character *const character =
                CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, g_pendingFreeTalkMotionResetCharaId);
            if (character) {
                MotionInformationWork *const motion = MOTN_getMOTM(character);
                if (motion)
                    MOTN_ClearSecondaryMotion(motion);
                g_freeTalkMotionResetPending = 0;
            }
        }
    }
    for (index = 0; index < 10; ++index) {
        if ((int8_t)g_freeTalkPairSetupPending[index])
            SetupFreeTalkFacePair(index);
    }
    if (DequeueScenarioRelationData_int32_t(inbound, &event, 8) < 1)
        return;
    freeTalkMessageCharacter = event.characterName;
    command = event.command;
    CaptureFreeTalkParticipants(freeTalkMessageCharacter);
    g_freeTalkCurrentCharaId = freeTalkMessageCharacter;
    g_freeTalkCurrentCharaIsContextOperand = ((uint8_t)(SCEN_IsExplicitlyRequested(freeTalkMessageCharacter)));
    switch (command) {
    case -1:
        if (SCNF_GetConversationCueFlag())
            g_freeTalkConstraintsDisabled = 1;
        g_FreeTalk_Status = 101;
        talkConstrainRyoAndEchoFNCSMinus1(freeTalkMessageCharacter);
        break;
    case -8:
        g_FreeTalk_Status = 103;
        talkRestoreParticipantsAndEchoFNCSMinus8(freeTalkMessageCharacter);
        break;
    case -2:
        g_freeTalkCurrentCharaId = 0xffffffffU;
        g_FreeTalk_Status = 102;
        bRyoFacingDirectionFlag = 0;
        talkEchoFNCSMinus2AndClearFacing(freeTalkMessageCharacter);
        break;
    case -7:
    case 20:
        g_FreeTalk_Status = 108;
        break;
    case -6:
        g_FreeTalk_Status = 107;
        break;
    case -3:
        g_FreeTalk_Status = 104;
        break;
    case -4:
        g_FreeTalk_Status = 105;
        break;
    case -5:
        g_FreeTalk_Status = 106;
        break;
    default:
        g_FreeTalk_Status = 109;
        g_pendingFreeTalkCommandCode = command;
        break;
    }
    if (command >= 40 && command <= 49) {
        SetupFreeTalkPairCommand(command);
        freeTalkLastPairCommand = command;
    }
    if (command >= 50 && command <= 59) {
        index = command - 49;
        Freetalk_Motion_UpdateConstraints(TalkNameAt(index));
    }
    if (command >= 140 && command <= 149) {
        SecondChara = TalkNameAt(command - 139);
        g_faceFlag = 1;
    }
    if ((command >= 20 && command <= 29) || (command >= 120 && command <= 129))
        EvaluateTimeLimitAndFaceTarget(command, freeTalkMessageCharacter);
    if (command == 13)
        HandleFaceRecenterCommand(command, freeTalkMessageCharacter);
    if (command == 10) {
        g_freeTalkDelayedFlagSetPending = 1;
        SetLetterExchangeAnimation(freeTalkMessageCharacter, 1);
    }
    if (command == 15) {
        g_freetalk_flag_0 = 1;
        SetLetterExchangeAnimation(freeTalkMessageCharacter, 0);
    }
    reply.characterName = freeTalkMessageCharacter;
    reply.command = -10;
    EnqueueScenarioRelationData(outbound, &reply, 8);
    g_FreeTalk_Status = -1;
}

static void SetupFreeTalkPairCommand(int32_t command) {
    const int32_t pair = command - 40;
    int32_t actor = pair / 3 + 1;
    int32_t source = pair % 3;
    if (actor == source)
        ++source;
    if (command == 42) {
        source = 2;
        actor = 1;
    }
    g_freeTalkPairLookActor = g_talk_name_tbl[actor];
    g_freeTalkPairHeadSource = g_talk_name_tbl[source];
    g_freeTalkPairSetupPending[pair] = 1;
    g_freeTalkPairLookActors[pair] = g_talk_name_tbl[actor];
    g_freeTalkPairHeadSources[pair] = g_talk_name_tbl[source];
}

static void SetupFreeTalkFacePair(int32_t pair) {
    Vector3 position;
    int8_t index;
    int8_t type;
    int8_t slot;
    int32_t animation;
    uint32_t expected;
    Character *character;
    for (index = 0; index < 8; ++index)
        if (g_freeTalkPairLookActors[pair] == g_talk_name_tbl[index])
            slot = index;
    type = ((int8_t)(IsCharacterActionReady(g_freeTalkPairLookActors[pair])));
    if (type == 1 || type == -2) {
        character = CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, g_freeTalkPairLookActors[pair]);
        if (!character || !GetCharacterTransformReady(g_freeTalkPairLookActors[pair]) || charaHasBlockingTPMRequest(character))
            return;
        if (!g_freeTalkFaceBaselinesCaptured) {
            CaptureFreeTalkBaselines();
            g_freeTalkFaceBaselinesCaptured = 1;
        }
        if (!g_faceFlag && !g_freeTalkFacePairStarted) {
            g_faceFlag = 1;
            SecondChara = g_freeTalkPairLookActors[pair];
            g_freeTalkFacePairStarted = 1;
        }
        g_freeTalkFaceBlendUpdatePending[pair] = 1;
        ComputePairFacing(g_freeTalkPairLookActors[pair], g_freeTalkPairHeadSources[pair], pair);
        animation = GetCharacterAnimation(g_freeTalkPairLookActors[pair]);
        for (index = 0; index < 8; ++index)
            if (g_talk_name_tbl[index] == g_freeTalkPairLookActors[pair]) {
                expected = g_freeTalkMotionIdBySlot[index];
                break;
            }
        if (animation != -1 && ((uint32_t)(animation)) != expected) {
            if (!GetCharacterResumePosition(character, &position))
                CHAR_GetPosition(character, &position);
            position.x += 0.0009999999f;
            animation |= 0x140000;
            if (type == 1) {
                freeTalkConv_SetMoveAndFacingConstraint(character, &position, g_freeTalkPairFacing[pair], animation, 0.0f, 1.0f, 0.0f, 0);
            } else if (type == -2) {
                g_tmp_chara_rot_y = charaGetWorldYaw(character);
                freeTalkConv_SetMoveAndFacingConstraint(character, &position, g_tmp_chara_rot_y, animation, 0.0f, 1.0f, 0.0f, 0);
                g_freeTalkParticipantMobjRestorePending = 1;
                SetTaggedPayloadsSuspended(g_freeTalkPairLookActors[pair], 1);
            }
            character = CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, g_freeTalkPairHeadSources[pair]);
            if (character) {
                MOTM_GetWorldNodePosition(character, 4, &position);
                character = CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, g_freeTalkPairLookActors[pair]);
                if (character) {
                    MotionInformationWork *const motion = MOTN_getMOTM(character);
                    if (motion)
                        motion->motionControlLock = 0;
                    FACE_SetLookTarget(character, 2, &position, 8);
                }
                g_freeTalkParticipantRestorePending[slot] = 1;
                g_freeTalkPairSetupPending[pair] = 0;
            }
        } else {
            position.x = 0.0f;
            position.y = 0.0f;
            position.z = 0.0f;
            FACE_SetLookTarget(character, 0, &position, 1);
            g_freeTalkPairSetupPending[pair] = 0;
        }
    } else {
        character = CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, g_freeTalkPairLookActors[pair]);
        if (character) {
            position.x = 0.0f;
            position.y = 0.0f;
            position.z = 0.0f;
            FACE_SetLookTarget(character, 0, &position, 1);
            g_freeTalkPairSetupPending[pair] = 0;
            bRyoFacingDirectionFlag = 1;
            g_freeTalkFaceBlendUpdatePending[pair] = 1;
        }
    }
}

static void ComputePairFacing(uint32_t name, uint32_t other, int8_t pair) {
    Vector3 sourcePosition;
    Vector3 targetPosition;
    Vector3 relative;
    Vector3 forward;
    uint32_t yaw;
    int8_t index;
    float cosine;
    Character *source;
    Character *target;
    MotionInformationWork *motion;
    int32_t *facing;
    if (name == SHEN_NAME4('A', 'K', 'I', 'R'))
        return;
    source = CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, other);
    if (!source)
        return;
    target = CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, name);
    if (!target)
        return;
    motion = MOTN_getMOTM(target);
    if (motion) {
        motion->motionControlLock = 0;
        motion->activeBasePoseAnimIndex = 0;
    }
    CHAR_GetPosition(source, &sourcePosition);
    CHAR_GetPosition(target, &targetPosition);
    for (index = 0; index < 8; ++index)
        if (g_talk_name_tbl[index] == name)
            yaw = ((uint32_t)(g_freeTalkRelativePosModeBySlot[index]));
    FreeTalkRelativePoint(name, other, yaw, &relative);
    forward.x = forward.y = 0.0f;
    forward.z = 1.0f;
    cosine = Vector3_InnerProduct(&relative, &forward) / (Vector3_Magnitude(&relative) * Vector3_Magnitude(&forward));
    facing = &g_freeTalkPairFacing[pair];
    if (cosine < 1.0f && cosine > 0.0f) {
        if (relative.x > 0.0f)
            yaw -= FreeTalkAcos(1.0f - cosine);
        else
            yaw += FreeTalkAcos(1.0f - cosine);
        *facing = ((int32_t)(yaw));
    } else {
        *facing = ((int32_t)(yaw));
    }
}

static void UpdatePairLookAtTargets(uint32_t name, uint32_t other) {
    Vector3 head;
    Character *const source = CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, other);
    if (!source)
        return;
    MOTM_GetWorldNodePosition(source, 4, &head);
    {
    Character *const target = CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, name);
    if (target && name != SHEN_NAME4('A', 'K', 'I', 'R')) {
        {
            MotionInformationWork *const motion = MOTN_getMOTM(target);
            if (motion)
                motion->motionControlLock = 0;
        }
        SetLookPointDetails(target, 13, &head, 0);
        AimRyoAtCharacterHead(name);
    }
}
}

void Freetalk_Motion_UpdateConstraints(uint32_t name) {
    Vector3 position;
    int8_t index;
    if (g_freeTalkConstraintsDisabled || name == 0x4d544143U)
        return;
    if (g_freeTalkMotionResetPending) {
        g_freeTalkMotionResetPending = 0;
        BeginFreeTalkMotionReset(name);
    }
    ClearFreeTalkLook(name);
    ClearFreeTalkLook(SHEN_NAME4('A', 'K', 'I', 'R'));
    g_freeTalkFacePairStarted = 0;
    {
    Character *const character = CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, name);
    if (!character)
        return;
    CHAR_GetPosition(character, &position);
    position.x -= 0.0009999999f;
    for (index = 0; index < 8; ++index) {
        if (g_talk_name_tbl[index] == name) {
            if (!g_freeTalkParticipantRestorePending[index])
                return;
            g_freeTalkConstraintCharaByTalkSlot[index] = name;
            g_freeTalkConstraintCompletionPending[index] = 1;
            freeTalkConv_SetMoveAndFacingConstraint(character, &position, g_freeTalkFacingBySlot[index], ((int32_t)(g_freeTalkMotionIdBySlot[index] | 0x140000U)), 0.0f, 1.0f, 0.0f, 0);
            g_freeTalkParticipantRestorePending[index] = 0;
        }
    }
}
}

static void EvaluateTimeLimitAndFaceTarget(int32_t command, uint32_t name) {
    uint32_t extractedYaw;
    float reach;
    Vector3 position;
    Vector3 ryoPosition;
    Vector3 local;
    Matrix4x4 frame;
    Vector3 relative;
    Vector3 foot;
    Vector3 knee;
    uint32_t yaw;
    int8_t index;
    const ScenRuntimeObject *object;
    int32_t location;
    Character *ryo;
    MotionInformationWork *motion;
    Character *const character = CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, name);
    if (!character)
        return;
    if (command < 120)
        location = command - 20;
    else
        location = command - 120;
    object = FindScenRuntimeObject(name);
    if (!object)
        return;
    for (index = 0; index < 8; ++index)
        if (g_talk_name_tbl[index] == name)
            yaw = ((uint32_t)(g_freeTalkRelativePosModeBySlot[index]));
    g_freeTalkTargetPoint = &object->locations[location];
    ryo = CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, SHEN_NAME4('A', 'K', 'I', 'R'));
    if (!ryo)
        return;
    CHAR_GetPosition(ryo, &ryoPosition);
    CHAR_GetPosition(character, &position);
    motion = MOTN_getMOTM(character);
    if (motion) {
        extractedYaw = *((const uint32_t *)(&motion->extractedYaw));
        motion->motionControlLock = 0;
    }
    PushUnitMatrix();
    TranslateVector(&position);
    Matrix4x4_RotateAroundY_Wrapper(extractedYaw);
    GetMatrix(&frame);
    InvertMatrix(&frame);
    Matrix4x4_Pop(1);
    PushUnitMatrix();
    LoadMatrix(&frame);
    Matrix4x4_TransformPoint(g_freeTalkTargetPoint, &local);
    Matrix4x4_Pop(1);
    MOTM_GetWorldNodePosition(character, 12, &foot);
    MOTM_GetWorldNodePosition(character, 9, &knee);
    reach = Vector3_Distance(&foot, &knee);
    FreeTalkRelativePoint(name, SHEN_NAME4('A', 'K', 'I', 'R'), yaw, &relative);
    if (reach + .7f > Vector3_Distance(&ryoPosition, &position)) {
        const float cosine = Vector3_InnerProduct(&local, &relative) / (Vector3_Magnitude(&local) * Vector3_Magnitude(&relative));
        if (cosine > .7f && cosine < 1.0f) {
            g_has_free_talk_time_limit = 1;
            return;
        }
    }
    FACE_SetLookTarget(character, 2, g_freeTalkTargetPoint, 8);
    SetLookPointDetails(character, 13, g_freeTalkTargetPoint, 0);
    g_has_free_talk_time_limit = 1;
    g_freeTalkMotionResetPending = 1;
    if (command < 120)
        StartFreeTalkLookMotion(name);
}

static void StartFreeTalkLookMotion(uint32_t name) {
    uint32_t selected;
    MotionInformationWork *motion;
    Character *character = CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, name);
    if (!character)
        return;
    motion = MOTN_getMOTM(character);
    if (!motion)
        return;
    selected = MOTI_SelectLookPointAnimation(motion, g_freeTalkTargetPoint, 0);
    motion->motionControlLock = 1;
    g_freeTalkPendingAnimState = selected ? 1 : 0;
    mhndApplyCharaHandPose(character, g_freeTalkPendingAnimState, 4, 10);
}

static void BeginFreeTalkMotionReset(uint32_t name) {
    Character *const character = CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, name);
    if (!character)
        return;
    {
    MotionInformationWork *const motion = MOTN_getMOTM(character);
    mhndApplyCharaHandPose(character, g_freeTalkPendingAnimState, 2, 0);
    if (motion) {
        motion->motionControlLock = 0;
        motion->secondaryBlendFrames = 15;
        motion->queuedSecondaryStartFrame = 0.0f;
        motion->queuedSecondaryEndFrame = 15.0f;
        MOTN_RequestSecondaryMotionStop(motion);
    }
    g_freeTalkMotionResetCleanupPending = 1;
    g_freeTalkMotionResetPending = 0;
    g_pendingFreeTalkMotionResetCharaId = name;
}
}

static void HandleFaceRecenterCommand(int32_t command, uint32_t name) {
    Vector3 position;
    MotionInformationWork *motion;
    Character *target;
    Character *const ryo = CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, SHEN_NAME4('A', 'K', 'I', 'R'));
    ClearFreeTalkLook(SHEN_NAME4('A', 'K', 'I', 'R'));
    if (!ryo)
        return;
    CHAR_GetPosition(ryo, &position);
    motion = MOTN_getMOTM(ryo);
    if (motion) {
        position.x += 0.0009999999f;
        freeTalkConv_SetMoveAndFacingConstraint(ryo, &position, g_freeTalkRyoFacingYaw, ((int32_t)(MOTI_GetCurrentAnimationId(motion) | 0x140000U)), 0.0f, 1.0f, 0.0f, 0);
    }
    BeginFreeTalkMotionReset(name);
    AimRyoAtCharacterHead(name);
    MOTM_GetWorldNodePosition(ryo, 4, &position);
    target = CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, name);
    if (target) {
        motion = MOTN_getMOTM(target);
        if (motion)
            motion->motionControlLock = 0;
        FACE_SetLookTarget(target, 2, &position, 8);
        SetLookPointDetails(target, 13, &position, 2);
    }
    g_freetalk_timer_complete_flag = 0;
}

static void AimRyoAtCharacterHead(uint32_t name) {
    if (!g_freeTalkMotionResetPending) {
        Character *const target = CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, name);
        if (target) {
            Vector3 head;
            MOTM_GetWorldNodePosition(target, 4, &head);
            {
            Character *const ryo =
                CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, SHEN_NAME4('A', 'K', 'I', 'R'));
            if (ryo) {
                {
                    MotionInformationWork *const motion = MOTN_getMOTM(ryo);
                    if (motion)
                        motion->motionControlLock = 0;
                }
                SetLookPointDetails(ryo, 13, &head, 2);
                FACE_SetLookTarget(ryo, 2, &head, 8);
            }
        }
        }
    }
}

void talkConstrainRyoAndEchoFNCSMinus1(uint32_t name) {
    const int32_t handle = AcquireScenarioRelationQueue(SHEN_NAME4('S', 'C', 'N', 'F'));
    Character *const ryo = CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, SHEN_NAME4('A', 'K', 'I', 'R'));
    if (ryo) {
        FreeTalkEvent reply;
        if (!g_freeTalkRyoConstrained)
            g_freeTalkRyoConstrained = 1;
        if (!g_freeTalkCurrentCharaIsContextOperand) {
            Vector3 position;
            CHAR_GetPosition(ryo, &position);
            freeTalkConv_SetMoveAndFacingConstraint(ryo, &position, charaGetWorldYaw(ryo), 0xf0387, 0.0f, 1.0f, 0.0f, 0);
        }
        reply.characterName = name;
        reply.command = -1;
        EnqueueScenarioRelationData(handle, &reply, 8);
    }
}

void talkEchoFNCSMinus2AndClearFacing(uint32_t name) {
    const int32_t handle = AcquireScenarioRelationQueue(SHEN_NAME4('S', 'C', 'N', 'F'));
    FreeTalkEvent reply;
    reply.characterName = name;
    reply.command = -2;
    if (g_freeTalkMotionResetPending)
        BeginFreeTalkMotionReset(name);
    EnqueueScenarioRelationData(handle, &reply, 8);
}

void talkRestoreParticipantsAndEchoFNCSMinus8(uint32_t name) {
    Character *character;
    int8_t index;
    int32_t handle;
    FreeTalkEvent event;
    Vector3 position;
    handle = AcquireScenarioRelationQueue(SHEN_NAME4('S', 'C', 'N', 'F'));
    event.characterName = name;
    event.command = -8;
    for (index = 0; index < 8; ++index) {
        if (g_talk_name_tbl[index] == name && g_freeTalkParticipantRestorePending[index]) {
            character = CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, name);
            if (character) {
                CHAR_GetPosition(character, &position);
                position.x -= 0.0009999999f;
                freeTalkConv_SetMoveAndFacingConstraint(character, &position, g_freeTalkFacingBySlot[index], ((int32_t)(g_freeTalkMotionIdBySlot[index] | 0x140000U)), 0.0f, 1.0f, 0.0f, 0);
            }
        }
    }
    if (g_freeTalkParticipantMobjRestorePending) {
        SetTaggedPayloadsSuspended(name, 0);
        g_freeTalkParticipantMobjRestorePending = 0;
    }
    if (!g_freeTalkCurrentCharaIsContextOperand) {
        int8_t slot;
        for (slot = 0; slot < 8; ++slot)
            if (g_talk_name_tbl[slot] != 0xffffffffU)
                ClearFreeTalkLook(g_talk_name_tbl[slot]);
    }
    SCNT_ResetRuntime();
    EnqueueScenarioRelationData(handle, &event, 8);
}

static void CaptureFreeTalkParticipants(uint32_t name) {
    int *piVar1;
    int *piVar2;
    int iVar3;
    char cVar4;
    piVar1 = (int *)StoreScenRuntimeObjectText(name);
    if (piVar1 != (int *)0x0) {
        piVar2 = &g_freeTalkPairFacing;
        cVar4 = '\0';
        do {
            iVar3 = *piVar1;
            piVar1 = piVar1 + 1;
            if (iVar3 == 0) {
                return;
            }
            cVar4 = cVar4 + '\x01';
            *piVar2 = iVar3;
            piVar2 = piVar2 + 1;
        } while (cVar4 < '\b');
    }
}

static void UpdateFaceBlendSlot(int8_t pair) {
    Vector3 head;
    Vector3 blended;
    Character *character;
    if (g_freeTalkFaceBlendFrame[pair] == 20) {
        g_freeTalkFaceBlendUpdatePending[pair] = 0;
        g_freeTalkFaceBlendFrame[pair] = 0;
        if (!g_freeTalkFaceBlendSuppressLook)
            return;
        character = CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, g_freeTalkPairHeadSources[pair]);
        if (!character)
            return;
        MOTM_GetWorldNodePosition(character, 4, &head);
        character = CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, g_freeTalkPairLookActors[pair]);
        if (!character)
            return;
        SetLookPointDetails(character, 13, &head, 1);
        return;
    }
    ++g_freeTalkFaceBlendFrame[pair];
    character = CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, g_freeTalkPairHeadSources[pair]);
    if (!character)
        return;
    MOTM_GetWorldNodePosition(character, 4, &head);
    blended.x = g_freeTalkFaceBlendPoint.x - ((float)(((int8_t)(g_freeTalkFaceBlendFrame[pair])))) / 20.0f * (g_freeTalkFaceBlendPoint.x - head.x);
    blended.y = g_freeTalkFaceBlendPoint.y - ((float)(((int8_t)(g_freeTalkFaceBlendFrame[pair])))) / 20.0f * (g_freeTalkFaceBlendPoint.y - head.y);
    blended.z = g_freeTalkFaceBlendPoint.z - ((float)(((int8_t)(g_freeTalkFaceBlendFrame[pair])))) / 20.0f * (g_freeTalkFaceBlendPoint.z - head.z);
    character = CHID_Find(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask, g_freeTalkPairLookActors[pair]);
    g_freeTalkFaceBlendPoint = blended;
    if (!character)
        return;
    {
        MotionInformationWork *const motion = MOTN_getMOTM(character);
        if (motion)
            motion->motionControlLock = 0;
    }
    if (!g_freeTalkFaceBlendSuppressLook)
        SetLookPointDetails(character, 13, &blended, 1);
}

void Script_freeTalkGetAndResetState(ScenarioContext *context, void *unused) {
    SCEN_WriteAccumulatorWord(context, ((uint32_t)(g_pendingFreeTalkCommandCode)));
    g_pendingFreeTalkCommandCode = -1;
}

void Script_GetFreeTalkStatus(ScenarioContext *context, void *unused) {
    SCEN_WriteAccumulatorWord(context, ((uint32_t)(g_FreeTalk_Status)));
}

void Script_freeTalkGetCurrentChara(ScenarioContext *context, void *unused) {
    SCEN_WriteAccumulatorWord(context, g_freeTalkCurrentCharaId);
}

#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_DEMO) && (SHENMUE_IS_DC && SHENMUE_IS_S1)
const shen_name SCNT_PLAYER_ALIASES[] = {SHEN_NAME4('n', 'u', 'l', 'l'), SHEN_NAME4('A', 'K', 'I', 'R'), SHEN_NAME4('A', 'K', 'I', 'D'),
    SHEN_NAME4('J', 'A', 'K', 'R'), SHEN_NAME4('A', 'K', 'I', '_')};
#endif
