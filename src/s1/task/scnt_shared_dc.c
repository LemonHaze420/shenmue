#include "shenmue_dc.h"

#if !SHENMUE_IS_DC || SHENMUE_IS_S1
#include "s1/task/scnt_dc.h"
int8_t g_freeTalkBlendFrames = -1;
uint8_t g_freeTalkLetterExchangeFrameCounter = 0;
uint8_t g_freetalk_timer_frames = 0;
uint8_t g_freeTalkCurrentProgress = 0;
uint32_t g_freeTalkPartnerCrossedHemisphere = 0;
uint8_t g_has_free_talk_time_limit = 0;
uint8_t g_freetalk_timer_complete_flag = 0;
uint8_t g_freeTalkMotionResetCleanupFrameCounter = 0;
uint32_t g_freeTalkCurrentCharaId = 0;
uint32_t SecondChara = 0;
uint8_t g_freeTalkCurrentCharaIsContextOperand = 0;
SHEN_ARRAY(uint32_t, 8, g_talk_name_tbl) = SHEN_ZERO;
SHEN_ARRAY(uint32_t, 8, g_freeTalkConstraintCharaByTalkSlot) = SHEN_ZERO;
uint8_t g_freeTalkParticipantMobjRestorePending = 0;
uint8_t g_freeTalkRyoConstrained = 0;
SHEN_ARRAY(uint8_t, 10, g_freeTalkFaceBlendUpdatePending) = SHEN_ZERO;
Vector3 g_freeTalkLookTargetPos = SHEN_ZERO;
const Vector3 *g_freeTalkTargetPoint = nullptr;
uint8_t g_freeTalkMotionResetPending = 0;
uint32_t g_pendingFreeTalkMotionResetCharaId = 0;
int32_t g_FreeTalk_Status = 0;
int32_t g_pendingFreeTalkCommandCode = 0;
uint8_t g_freeTalkDelayedFlagSetPending = 0;
uint8_t g_freetalk_flag_0 = 0;
SHEN_ARRAY(uint32_t, 8, g_prevFreeTalkPartner) = SHEN_ZERO;
int32_t g_tmp_chara_rot_y = 0;
uint8_t g_freeTalkFacePairStarted = 0;
float g_freeTalkFaceBaselineHandY = 0.0F;
float g_freeTalkFaceBaselineUpperY = 0.0F;
uint8_t g_freeTalkFaceBaselinesCaptured = 0;
uint8_t g_freeTalkConstraintsDisabled = 0;
uint8_t bRyoFacingDirectionFlag = 0;
uint8_t g_freeTalkMotionResetCleanupPending = 0;
uint8_t g_faceFlag = 0;
uint8_t g_freeTalkFaceBlendSuppressLook = 0;
SHEN_ARRAY(uint32_t, 8, g_freeTalkMotionIdBySlot) = SHEN_ZERO;
SHEN_ARRAY(int32_t, 8, g_freeTalkRelativePosModeBySlot) = SHEN_ZERO;
SHEN_ARRAY(int32_t, 8, g_freeTalkFacingBySlot) = SHEN_ZERO;
SHEN_ARRAY(uint8_t, 8, g_freeTalkParticipantRestorePending) = SHEN_ZERO;
SHEN_ARRAY(uint8_t, 8, g_freeTalkConstraintCompletionPending) = SHEN_ZERO;
uint32_t g_freeTalkPairHeadSource = 0;
uint32_t g_freeTalkPairLookActor = 0;
SHEN_ARRAY(uint32_t, 10, g_freeTalkPairHeadSources) = SHEN_ZERO;
SHEN_ARRAY(uint32_t, 10, g_freeTalkPairLookActors) = SHEN_ZERO;
SHEN_ARRAY(uint8_t, 10, g_freeTalkPairSetupPending) = SHEN_ZERO;
SHEN_ARRAY(int32_t, 10, g_freeTalkPairFacing) = SHEN_ZERO;
SHEN_ARRAY(uint8_t, 10, g_freeTalkFaceBlendFrame) = SHEN_ZERO;
Vector3 g_freeTalkFaceBlendPoint = SHEN_ZERO;
int32_t g_freeTalkFaceBlendMotionGate = 1;
int32_t g_freeTalkRyoFacingYaw = 0;
int32_t g_freeTalkPendingAnimState = 0;

#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/scnt_dc.h"
#include "s1/task/scnt_dialogue_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/save_format_dc.h"
#include <string.h>
#if SHENMUE_IS_DEMO
#include "s1/task/char_dc.h"
#include "s1/initialization_dc.h"
#include "s1/task/mmtk_dc.h"
#include "s1/player_control_dc.h"
#include "s1/ui_dc.h"
#endif
#if SHENMUE_IS_S1
#include "s1/task/char_dc.h"
#include "s1/initialization_dc.h"
#include "s1/task/mmtk_dc.h"
#include "s1/player_control_dc.h"
#include "s1/ui_dc.h"
#endif

uint32_t S1SettingsFlags_Get() noexcept;

#if SHENMUE_IS_DEMO
static bool IsEucDialogueByte(uint8_t value) {
    return value >= 0xa1U && value < 0xffU;
}
#endif

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
#include "s1/task/scen/task_start_dc.inc"
#endif

#if SHENMUE_IS_S1
void SCEN_InvokeMapEvent(Task *scenario, int32_t event, uint32_t actor) {
    ScenarioTaskData *const work = ((ScenarioTaskData *)(HLib_GetTaskDataForTask(scenario)));
    scenParseMapEvent(work->scenarioWindow, event, actor);
}
#endif

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
#include "s1/task/scen/character_index_dc.inc"

uint16_t DecodeShiftJisGlyph(uint16_t token);
uint16_t DecodeEucJpGlyph(uint16_t token);
bool WIND_GetCursor(WindEntry *window, int32_t *column, int32_t *row);
void AdvanceWindowRow(WindEntry *window);
uint32_t WriteDialogueGlyph(WindEntry *window, uint16_t glyph, int32_t encodingMode);
int32_t GetSettingsFlagBit0();

#include "s1/task/scnt_tokens_dc.inc"
#endif

void ProcessDialogueRelated(WindEntry *window, int32_t reason, void *context) {
    ScntDialogueWork *dialogue = ((ScntDialogueWork *)(context));
#if SHENMUE_IS_S1
    if (reason)
        dialogue->mode = reason;
    if (!dialogue->active || !(dialogue->reader.flags & 0x80U))
        return;
#endif
    switch (reason) {
    case 6:
        if (dialogue->reader.flags & 8U) {
            WIND_RequestAdvance(window);
            dialogue->reader.flags ^= 8U;
        } else {
            dialogue->reader.flags |= 4U;
        }
        break;
    case 7:
        if (dialogue->reader.flags & 1U) {
            dialogue->reader.flags |= 2U;
        } else {
            ResetDialogueWindow(window);
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
            ConsumeSubtitleTokens(window, dialogue);
#else
            ConsumeDialogueTokens(dialogue, window);
#endif
            WIND_Show(window);
        }
        break;
    case 0:
        if (dialogue->surfaceAllocationDelay > 0 && !dialogue->surfaceAllocated) {
            if (dialogue->surfaceAllocationDelay++ > 4) {
                WIND_AllocateSurface(window);
                dialogue->surfaceAllocationDelay = 0;
                dialogue->surfaceAllocated = 1;
            }
        }
        break;
    }
}

#if SHENMUE_IS_S1
void SCNT_ShowSystemSubtitle(Task *scenario, int32_t encodingMode, const char *text) {
    SCNT_ShowSubtitleText(scenario, encodingMode, text, 2);
}
#endif

void SCNT_ShowSubtitleText(Task *scenario, int32_t encodingMode, const char *text, uint32_t speakerClass) {
    WindEntry *window;
    ScntDialogueWork *dialogue;
    ScenarioTaskData *const work = ((ScenarioTaskData *)(HLib_GetTaskDataForTask(scenario)));
    window = work->dialogueWindow;
    dialogue = &(work->dialogue);
    if (!dialogue->surfaceAllocated) {
#if SHENMUE_IS_S1
        SCNT_RequestDialogueSurface(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask);
#else
        dialogue->surfaceAllocationDelay = 1;
#endif
    }
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    if (!(uint8_t)GetSettingsFlagBit0() &&
#else
    if (!(S1SettingsFlags_Get() & 1U) &&
#endif
        !(dialogue->reader.flags & 0x40U) && speakerClass != 2
#if SHENMUE_IS_S1 && (!defined(SHENMUE_S1_SHC) || !defined(SHENMUE_TARGET_S1_DC_JP))
        && speakerClass != 3
#endif
    ) {
        dialogue->reader.flags = 0x10;
        return;
    }
#if SHENMUE_IS_S1
    dialogue->reader.flags = 0x80;
    dialogue->mode = 0;
#else
    dialogue->reader.flags = 0;
#endif
    WIND_ClearEntry(window);
    WIND_SetWait(window, speakerClass);
#if SHENMUE_IS_S1
    strcpy(((char *)(dialogue + 1)), text);
    InitializeDialogueTokenReader(encodingMode, ((char *)(dialogue + 1)), &dialogue->reader.tokenReader);
    if (!FindOpeningDialogueQuote(encodingMode, &dialogue->reader.tokenReader))
        InitializeDialogueTokenReader(encodingMode, ((char *)(dialogue + 1)), &dialogue->reader.tokenReader);
    AdvanceDialogueToken(&dialogue->reader.tokenReader);
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    ConsumeSubtitleTokens(window, dialogue);
#else
    ConsumeDialogueTokens(dialogue, window);
#endif
#else
    strcpy(work->dialogueSource, text);
    {
ScntDialogueTokenReader *reader = &(dialogue->reader.tokenReader);
    reader->cursor = ((const uint8_t *)(work->dialogueSource));
    reader->encodingMode = encodingMode;
    reader->pendingLead = 0;
    reader->isLeadByte = encodingMode ? IsEucDialogueByte : IsShiftJisLeadByte;
    reader->isTrailByte = encodingMode ? reader->isLeadByte : IsShiftJisTrailByte;
    {
bool quoted = false;
    while (AdvanceDialogueToken(&(*reader))) {
        if (reader->tokenKind == 2 && DecodeDialogueGlyph(reader) == 0x2156U) {
            quoted = true;
            break;
        }
        if (!reader->tokenKind)
            break;
    }
    if (!quoted) {
        reader->cursor = ((const uint8_t *)(work->dialogueSource));
        reader->pendingLead = 0;
    }
    AdvanceDialogueToken(&(*reader));
    ConsumeDialogueTokens(dialogue, window);
#endif
    WIND_Show(window);
    dialogue->reader.flags |= 8U;

#if SHENMUE_IS_DEMO
}
#endif

#if SHENMUE_IS_DEMO
}
#endif
}

uint32_t g_scnfSubtitleFrames = 0;

#if SHENMUE_IS_S1

void SCNT_ShowNativeSubtitle(Task *scenario, int32_t encoding, const char *text, uint32_t speakerClass) {
    WindEntry *window;
    ScntDialogueWork *dialogue;
    ScenarioTaskData *const work = ((ScenarioTaskData *)(HLib_GetTaskDataForTask(scenario)));
    window = work->dialogueWindow;
    dialogue = &(work->dialogue);
    if (!dialogue->surfaceAllocated)
        SCNT_RequestDialogueSurface(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->scenarioTask);
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    if (!(uint8_t)GetSettingsFlagBit0() &&
#else
    if (!(S1SettingsFlags_Get() & 1U) &&
#endif
        !(dialogue->reader.flags & 0x40U) && speakerClass != 2
#if !defined(SHENMUE_S1_SHC) || !defined(SHENMUE_TARGET_S1_DC_JP)
        && speakerClass != 3
#endif
    ) {
        dialogue->reader.flags = 0x10;
        return;
    }
    dialogue->reader.flags = 0x80;
    dialogue->mode = 0;
    WIND_SetWait(window, speakerClass);
    strcpy(((char *)(dialogue + 1)), text);
    InitializeDialogueTokenReader(encoding, ((char *)(dialogue + 1)), &dialogue->reader.tokenReader);
    if (!FindOpeningDialogueQuote(encoding, &dialogue->reader.tokenReader))
        InitializeDialogueTokenReader(encoding, ((char *)(dialogue + 1)), &dialogue->reader.tokenReader);
    AdvanceDialogueToken(&dialogue->reader.tokenReader);
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    ConsumeNativeSubtitleTokens(window, dialogue);
#else
    ConsumeDialogueTokens(dialogue, window);
#endif
    WIND_Show(window);
    dialogue->reader.flags |= 8U;
}

#endif

void SCNT_AdvanceSubtitlePage(Task *scenario) {
#if SHENMUE_IS_S1
    WindEntry *window;
    ScntDialogueWork *dialogue;
    ScenarioTaskData *work;
    work = ((ScenarioTaskData *)(HLib_GetTaskDataForTask(scenario)));
    window = work->dialogueWindow;
    dialogue = &(work->dialogue);
    if (dialogue->reader.flags & 0x10U)
        return;
    if (dialogue->reader.flags & 2U)
        return;
    if (dialogue->reader.flags & 4U) {
        WIND_RequestAdvance(window);
        dialogue->reader.flags ^= 4U;
    } else {
        dialogue->reader.flags |= 8U;
    }
#else
    uint32_t *flags;
    ScenarioTaskData *const work = ((ScenarioTaskData *)(HLib_GetTaskDataForTask(scenario)));
    flags = &(work->dialogue.reader.flags);
    if (!((*flags) & 0x12U)) {
        if ((*flags) & 4U) {
            WIND_RequestAdvance(work->dialogueWindow);
            (*flags) ^= 4U;
        } else {
            (*flags) |= 8U;
        }
    }
#endif
}

void SCNT_DisableSubtitles(Task *scenario) {
#if SHENMUE_IS_S1
    WindEntry *window;
    ScntDialogueWork *dialogue;
    ScenarioTaskData *work;
    work = ((ScenarioTaskData *)(HLib_GetTaskDataForTask(scenario)));
    window = work->dialogueWindow;
    dialogue = &(work->dialogue);
    dialogue->reader.flags &= ~0x80U;
    dialogue->reader.flags = 0x12;
    WIND_ClearAdvanceRequest(window);
    strcpy(((char *)(dialogue + 1)), "");
#else
    ScenarioTaskData *const work = ((ScenarioTaskData *)(HLib_GetTaskDataForTask(scenario)));
    work->dialogue.reader.flags = 2;
    WIND_ClearAdvanceRequest(work->dialogueWindow);
#endif
}

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
void SCNT_ReleaseDialogueSurface(Task *scenario) {
    ScenarioTaskData *const work = (ScenarioTaskData *)HLib_GetTaskDataForTask(scenario);
    WindEntry *const window = work->dialogueWindow;
    ScntDialogueWork *const dialogue = &work->dialogue;
    dialogue->reader.flags = 0x12;
    WIND_ReleaseSurface(window);
    dialogue->surfaceAllocated = 0;
}
#endif

#if SHENMUE_IS_S1
void SCNT_RequestDialogueSurface(Task *scenario) {
    ScenarioTaskData *const work = ((ScenarioTaskData *)(HLib_GetTaskDataForTask(scenario)));
    ScntDialogueWork *const dialogue = &work->dialogue;
    dialogue->surfaceAllocationDelay = 1;
}
#endif

int32_t SCNT_SubtitlePageIsActive(Task *scenario) {
#if SHENMUE_IS_S1
    ScntDialogueWork *dialogue;
    ScenarioTaskData *const work = ((ScenarioTaskData *)(HLib_GetTaskDataForTask(scenario)));
    dialogue = &(work->dialogue);
    if (dialogue->reader.flags & 0x12U)
        return 0;
    return 1;
#else
    const ScenarioTaskData *const work = ((const ScenarioTaskData *)(HLib_GetTaskDataForTask(scenario)));
    return (work->dialogue.reader.flags & 0x12U) == 0;
#endif
}

#if SHENMUE_IS_S1

void SCNT_ForceSubtitleDisplay(Task *scenario) {
    ScntDialogueWork *dialogue;
    ScenarioTaskData *const work = ((ScenarioTaskData *)(HLib_GetTaskDataForTask(scenario)));
    dialogue = &(work->dialogue);
    dialogue->reader.flags |= 0x40U;
}

#endif

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
#include "s1/task/scen/relations_dc.inc"

int32_t SCEN_ResetRelationQueue(int32_t handle, int32_t mode) {
    ScenarioRelationQueue *queue;
    if (handle < 0 || handle >= 2)
        return -1;
    if (mode != 1)
        return -1;
    queue = &g_scenarioRelationQueues[handle];
    queue->count = 0;
    queue->read = queue->write = queue->buffer;
    *((uint32_t *)queue->read) = 0;
    return 0;
}
#endif

int32_t EnqueueScenarioRelationData(int32_t handle, const void *source, int32_t size) {
    ScenarioRelationQueue *queue = &(g_scenarioRelationQueues[handle]);
    const void *volatile data = source;
    if (handle < 0 || handle >= 2)
        return -1;
    if (*((const uint32_t *)(queue->write))) {
        uint8_t *write = ((uint8_t *)(queue->write));
        queue->write = ((uint8_t *)(((uint32_t *)(write)) + 1)) + ((*((const uint32_t *)(write)) + 3U) & ~3U);
    }
    if (((uint8_t *)(queue)) + 0x7c < ((uint8_t *)(((uint32_t *)(queue->write)) + 1)) + size) {
        *((uint32_t *)(queue->write)) = 0x80;
        queue->write = &queue->buffer[0];
    }
    if (!(((uint8_t *)(queue->read)) <= ((uint8_t *)(queue->write)) || ((uint8_t *)(((uint32_t *)(queue->write)) + 1)) + size <= ((uint8_t *)(queue->read))))
        return -1;
    ++queue->count;
    *((int32_t *)(queue->write)) = size;
    memcpy(queue->write + 4, data, ((size_t)(size)));
    return 0;
}

int32_t DequeueScenarioRelationData_int32_t(int32_t handle, void *destination, int32_t capacity) {
    ScenarioRelationQueue *queue = &(g_scenarioRelationQueues[handle]);
    void *volatile data = destination;
    uint8_t *volatile read;
    int32_t size;
    if (handle < 0 || handle >= 2)
        return -1;
    if (!queue->count)
        return 0;
    if (capacity < *((const int32_t *)(queue->read)))
        return -1;
    --queue->count;
    read = ((uint8_t *)(queue->read));
    size = *((const int32_t *)(queue->read));
    memcpy(data, read + 4, ((size_t)(size)));
    if (queue->read == queue->write) {
        *((uint32_t *)(queue->read)) = 0;
        return size;
    }
    queue->read = ((uint8_t *)(((uint32_t *)(queue->read)) + 1)) + ((((uint32_t)(size)) + 3U) & ~3U);
    if (((uintptr_t)(queue->read)) >= ((uintptr_t)(&queue->buffer[112])))
        queue->read = &queue->buffer[0];
    if (((uint8_t *)(((uint32_t *)(queue->read)) + 1)) + *((const uint32_t *)(queue->read)) > ((uint8_t *)(&queue->buffer[112])))
        queue->read = &queue->buffer[0];
    return size;
}

Character *SCEN_FindCharacterByFunctionId(ScenarioContext *context, uint32_t identifier) {
    const ScenarioTaskData *work;
    HLibBinaryTreeNode *node;
    if (identifier) {
#if SHENMUE_IS_S1
        work = ((const ScenarioTaskData *)(HLib_GetTaskDataForTask(SCEN_GetContextTask(context))));
#else
        work = ((const ScenarioTaskData *)(HLib_GetTaskDataForTask(context->task->task)));
#endif
        node = HLib_FindTreeNode(((HLibBinaryTreeNode *)(work->characterIdRoot)), identifier);
        if (node)
            return ((const CharacterIdLookupNode *)(node))->character;
    }
    return nullptr;
}

#if SHENMUE_IS_S1

void Script_ProcessDialogueData(ScenarioContext *context, void *rawParams) {
    WindEntry *window;
    ScenarioTaskData *const work = ((ScenarioTaskData *)(HLib_GetTaskDataForTask(SCEN_GetContextTask(context))));
    window = work->dialogueWindow;
    switch (*((const int32_t *)(rawParams))) {
    case 0:
        work->dialogue.active = 1;
        if (strlen(work->dialogueSource)) {
            if (work->dialogue.reader.flags & 2U)
                WIND_Show(window);
            else if (work->dialogue.reader.flags & 8U)
                ProcessDialogueRelated(window, 6, &work->dialogue);
            else
                ProcessDialogueRelated(window, 7, &work->dialogue);
        }
        break;
    case 1:
        work->dialogue.active = 0;
        if (work->dialogue.reader.flags & 1U)
            WIND_ClearAdvanceRequest(window);
        break;
    case 2:
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(work->dialogue.active)));
        break;
    }
}

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void SCNT_NoOp_0() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void SCNT_NoOp_1() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void SCNT_NoOp_2() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void SCNT_NoOp_3() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void SCNT_NoOp_4() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
int32_t SCNT_ReturnOne_0() {
    return 1;
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void SCNT_NoOp_5() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void SCNT_NoOp_6() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void SCNT_NoOp_7() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void SCNT_NoOp_8() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void SCNT_NoOp_9() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void SCNT_NoOp_10() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void SCNT_NoOp_11() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
int32_t SCNT_ReturnZero_0() {
    return 0;
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void SCNT_NoOp_12() {
}
#endif

#endif

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1

#if SHENMUE_IS_S1
extern uint8_t g_debugAnimationFlag;
void navSetDebugAnimationFlag(uint8_t value) {
    g_debugAnimationFlag = value;
}
#endif

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
int32_t navGetDebugAnimationFlag(void) {
    return g_debugAnimationFlag;
}
#else
bool SCNT_IsTimeLimitComplete() {
    return g_freetalk_timer_complete_flag;
}
#endif

#endif
