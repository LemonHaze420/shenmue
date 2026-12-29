#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_SCNT_HPP)
#define SHENMUE_S1_TASK_SCNT_HPP
#include "shenmue_dc.h"
#include "common/math_dc.h"
#include "common/types_dc.h"

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

enum FreeTalkCommandCode SHEN_ENUM_BASE(int32_t) {
#define SHENMUE_S1_FREE_TALK_COMMAND(name, value) FT_##name = value,
#include "common/free_talk_commands_dc.def"
#undef SHENMUE_S1_FREE_TALK_COMMAND
    FreeTalkCommandCode_EnumEnd
};

#pragma pack(push, 1)
struct ScntDialogueTokenReader {
    const uint8_t *cursor SHEN_DEFAULT(nullptr);
    int32_t encodingMode SHEN_DEFAULT(0);
    bool (*isLeadByte)(uint8_t) SHEN_DEFAULT(nullptr);
    bool (*isTrailByte)(uint8_t) SHEN_DEFAULT(nullptr);
    uint16_t pendingLead SHEN_DEFAULT(0);
    uint16_t reserved22 SHEN_DEFAULT(0);
    uint32_t tokenKind SHEN_DEFAULT(0);
    uint16_t token SHEN_DEFAULT(0);
};

struct ScntDialogueState {
    int32_t columns SHEN_DEFAULT(46);
    int32_t rows;
    ScntDialogueTokenReader tokenReader SHEN_DEFAULT({});
    uint32_t flags SHEN_DEFAULT(0);
};

struct ScntDialogueWork {
    ScntDialogueState reader SHEN_DEFAULT({});
    int32_t surfaceAllocationDelay SHEN_DEFAULT(0);
    uint32_t surfaceAllocated SHEN_DEFAULT(0);
#if !SHENMUE_IS_DEMO
    int32_t active SHEN_DEFAULT(0);
    int32_t mode SHEN_DEFAULT(0);
#endif
};
#pragma pack(pop)

struct FreeTalkEvent {
    uint32_t characterName SHEN_DEFAULT(0);
    int32_t command SHEN_DEFAULT(-1);
};

extern int8_t g_freeTalkBlendFrames;
extern uint8_t g_freeTalkLetterExchangeFrameCounter;
extern uint8_t g_freetalk_timer_frames;
extern uint8_t g_freeTalkCurrentProgress;
extern uint32_t g_freeTalkPartnerCrossedHemisphere;
extern uint8_t g_has_free_talk_time_limit;
extern uint8_t g_freetalk_timer_complete_flag;
extern uint8_t g_freeTalkMotionResetCleanupFrameCounter;

extern uint32_t g_freeTalkCurrentCharaId;
extern uint32_t SecondChara;
extern uint8_t g_freeTalkCurrentCharaIsContextOperand;
extern SHEN_ARRAY(uint32_t, 8, g_talk_name_tbl);
extern SHEN_ARRAY(uint32_t, 8, g_freeTalkConstraintCharaByTalkSlot);
extern uint8_t g_freeTalkParticipantMobjRestorePending;

extern uint8_t g_freeTalkRyoConstrained;
extern SHEN_ARRAY(uint8_t, 10, g_freeTalkFaceBlendUpdatePending);
extern Vector3 g_freeTalkLookTargetPos;
extern const Vector3 *g_freeTalkTargetPoint;
extern uint8_t g_freeTalkMotionResetPending;
extern uint32_t g_pendingFreeTalkMotionResetCharaId;

extern int32_t g_FreeTalk_Status;
extern int32_t g_pendingFreeTalkCommandCode;

extern uint8_t g_freeTalkDelayedFlagSetPending;
extern uint8_t g_freetalk_flag_0;
extern SHEN_ARRAY(uint32_t, 8, g_prevFreeTalkPartner);
extern int32_t g_tmp_chara_rot_y;

extern uint8_t g_freeTalkFacePairStarted;
extern float g_freeTalkFaceBaselineHandY;
extern float g_freeTalkFaceBaselineUpperY;
extern uint8_t g_freeTalkFaceBaselinesCaptured;

extern uint8_t g_freeTalkConstraintsDisabled;
extern uint8_t bRyoFacingDirectionFlag;
extern uint8_t g_freeTalkMotionResetCleanupPending;
extern uint8_t g_faceFlag;
extern uint8_t g_freeTalkFaceBlendSuppressLook;
extern SHEN_ARRAY(uint32_t, 8, g_freeTalkMotionIdBySlot);
extern SHEN_ARRAY(int32_t, 8, g_freeTalkRelativePosModeBySlot);
extern SHEN_ARRAY(int32_t, 8, g_freeTalkFacingBySlot);
extern SHEN_ARRAY(uint8_t, 8, g_freeTalkParticipantRestorePending);
extern SHEN_ARRAY(uint8_t, 8, g_freeTalkConstraintCompletionPending);
extern uint32_t g_freeTalkPairHeadSource;
extern uint32_t g_freeTalkPairLookActor;
extern SHEN_ARRAY(uint32_t, 10, g_freeTalkPairHeadSources);
extern SHEN_ARRAY(uint32_t, 10, g_freeTalkPairLookActors);
extern SHEN_ARRAY(uint8_t, 10, g_freeTalkPairSetupPending);
extern SHEN_ARRAY(int32_t, 10, g_freeTalkPairFacing);

extern SHEN_ARRAY(uint8_t, 10, g_freeTalkFaceBlendFrame);
extern Vector3 g_freeTalkFaceBlendPoint;
extern int32_t g_freeTalkFaceBlendMotionGate;
extern int32_t g_freeTalkRyoFacingYaw;
extern int32_t g_freeTalkPendingAnimState;










void SCNT_ShowSubtitleText(Task *scenarioTask, int32_t encodingMode, const char *text, uint32_t speakerClass);
void SCNT_ClearSubtitleText();
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
void SCNT_DisableSubtitles(Task *scenario);
void SCNT_ShowNativeSubtitle(Task *scenario, int32_t encoding, const char *text, uint32_t speakerClass);
void SCNT_ForceSubtitleDisplay(Task *scenario);
int32_t SCNT_SubtitlePageIsActive(Task *scenario);
void SCNT_AdvanceSubtitlePage(Task *scenario);
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
extern const shen_name SCNT_PLAYER_ALIASES[5];
void SCNT_ShowSystemSubtitle(Task *scenario, int32_t encodingMode, const char *text);
void SCNT_DisableSubtitles(Task *scenario);
void SCNT_RequestDialogueSurface(Task *scenario);
void SCNT_ForceSubtitleDisplay(Task *scenario);
void SCNT_ShowNativeSubtitle(Task *scenario, int32_t encoding, const char *text, uint32_t speakerClass);
int32_t SCNT_SubtitlePageIsActive(Task *scenario);
void SCNT_AdvanceSubtitlePage(Task *scenario);
uint32_t scntCheckHasParticipant(uint32_t name);
#endif
#if SHENMUE_IS_DEMO
bool SCNT_WaitForSubtitleText(Task *scenarioTask);
#endif
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
int32_t navGetDebugAnimationFlag(void);
#else
bool SCNT_IsTimeLimitComplete();
#endif

void SCNT_ResetRuntime();
void SCNT_ResetConversationState();
Task *SCNT_GetTask();
bool SCNT_ValidateLifecycle();
void SCNT_EnsureFreeTalkRuntime();

int32_t SCNT_GetAndResetFreeTalkCommand();

bool SCNT_IsFreeTalkPairSetupPending(size_t index);
int32_t SCNT_GetFreeTalkStatus();
uint32_t SCNT_GetFreeTalkCurrentCharacter();
void Freetalk_Motion_Main(TaskData *taskData);
void Freetalk_Motion_UpdateConstraints(uint32_t characterName);
void talkRestoreParticipantsAndEchoFNCSMinus8(uint32_t characterName);
void FreeTalk_EvaluateTimeLimitAndUpdateFaceTarget(int32_t command, uint32_t characterName);
void talkClearCharaFaceLookAt(uint32_t characterName);

int32_t SCNT_ShowSCNFSubtitleText(ScenarioContext *context, void *rawParams);
int32_t SCNT_WaitSCNFSubtitleText(ScenarioContext *context, void *rawParams);

void Script_GetTaskData_0(ScenarioContext *context, void *rawParams);
void Script_EnqueueSCNT(ScenarioContext *context, void *rawParams);
void Script_ProcessDialogueData(ScenarioContext *context, void *rawParams);
void SCNT_Enqueue(ScenarioContext *context, void *rawParams);

#endif
