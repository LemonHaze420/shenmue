#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_SCEN_RETAIL_DC_HPP)
#define SHENMUE_S1_TASK_SCEN_RETAIL_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/scen/vm_dc.h"
#include "s1/task/scnt_dc.h"
#include "s1/task/conv_dc.h"
#include "s1/task/scen/records_dc.h"
#include "s1/task/scen/character_names_dc.h"

extern int32_t g_scenPlayerLoadHoldFrames;
void SCEN_ResetPlayerLoadHold();
int32_t SCEN_PollPlayerLoadHold();

#define TASK_SCEN ((shen_name)(SHEN_NAME4('S', 'C', 'E', 'N')))
#define TASK_SCNF ((shen_name)(SHEN_NAME4('S', 'C', 'N', 'F')))
#define TASK_SCNC ((shen_name)(SHEN_NAME4('S', 'C', 'N', 'C')))
#define SCNA_RELATION ((shen_name)(SHEN_NAME4('S', 'C', 'N', 'A')))
#define SCEN_NULL_CHARACTER ((shen_name)(SHEN_NAME4('n', 'u', 'l', 'l')))
SHEN_INLINE constexpr float kScenTimelineFrameStep = 0.033333333f;
#define SCEN_FREE_CHARACTER ((shen_name)(SHEN_NAME4('$', 'f', 'r', 'e')))

enum ScenarioConversationFlag SHEN_ENUM_BASE(uint8_t) { SCNF_ConversationRequested = 0x40 };
struct ScenarioFunctionWork {
    uint32_t pendingDeltaReset;
    Task *scenarioTask;
    uint8_t active;
    SHEN_BYTE reserved09[3];
    union {
        uint32_t flags;
        uint8_t flagBytes[4];
        struct {
            uint32_t bit31 : 1;
            uint32_t bit30 : 1;
            uint32_t bit29 : 1;
            uint32_t bit28 : 1;
            uint32_t bit27 : 1;
            uint32_t bit26 : 1;
            uint32_t bit25 : 1;
            uint32_t bit24 : 1;
            uint32_t bit23 : 1;
            uint32_t bit22 : 1;
            uint32_t bit21 : 1;
            uint32_t bit20 : 1;
            uint32_t bit19 : 1;
            uint32_t bit18 : 1;
            uint32_t bit17 : 1;
            uint32_t bit16 : 1;
            uint32_t bit15 : 1;
            uint32_t bit14 : 1;
            uint32_t bit13 : 1;
            uint32_t bit12 : 1;
            uint32_t bit11 : 1;
            uint32_t bit10 : 1;
            uint32_t bit9 : 1;
            uint32_t bit8 : 1;
            uint32_t : 8;
        } bits;
    } u;
    uint8_t conversationSpeakerAlias;
    uint8_t conversationListenerAlias;
    SHEN_BYTE reserved12[2];
    uint32_t conversationState[2];
    ScenTimelineEntry *timelineCursor;
    uint32_t activeObjectName;
    uint32_t previousObjectName;
    Character *characterHandler;
    ScenarioHeader *scenarioChunk;
    void *currentPadEntry;
    void *restorePadEntry;
    int32_t scnaRelationHandle;
    int32_t scnfRelationHandle;
    int32_t objectCount;
    int32_t sequenceObjectCount;
    ScenRuntimeObject *activeObject;
    ScenRuntimeObject objects[24];
    ScenRuntimeObject sequenceObjects[12];
    ScenLipCue generatedLipCues[40];
    int32_t randomBranchCount;
    int32_t randomBranchValues[3];
    float nearestInteractionDistance;
    int32_t nearestInteractionAngle;
};









struct ScenCuePreludeState {
    int32_t frameTimer;
    uint32_t pausedTicks;
    int32_t referencedObjectCount;
    int32_t referencedCharacterCount;
};
union ScenCuePrelude {
    ScenCuePreludeState state;
    ScntConversationCue cue;
};
struct ScenConversationWork {
    float subtitleTime;
    SHEN_BYTE *conditionalFlow;
    ScenCuePrelude prelude;
    ScntConversationCue cues[24];
    SHEN_BYTE retained198[0x10];
    uint32_t confirmTicks;
    CVWKRuntimeSlot *voice;
    int16_t helpChoiceTokens[4];
};


extern ScenConversationWork g_scenConversationWork;
#define g_scenarioTaskSubtitleTime (g_scenConversationWork.subtitleTime)
#define g_scenConditionalFlow (g_scenConversationWork.conditionalFlow)
#define g_scntFrameTimer (g_scenConversationWork.prelude.state.frameTimer)
#define g_scnfDeltaTime (g_scenConversationWork.prelude.state.pausedTicks)
#define g_scenConfirmPromptTicks (g_scenConversationWork.confirmTicks)
#define g_scenHelpChoiceTokens (g_scenConversationWork.helpChoiceTokens)
#define g_scenConversationMarkers (g_scenConversationWork.cues)
#define g_pAudio (g_scenConversationWork.voice)
extern int32_t g_bGlobalFlag;
extern int32_t g_scnfForceStateDecode;
extern int32_t g_scenConditionResult;
SHEN_BYTE *BuildScenConversationMarkers(ScenRuntimeObject *object, SHEN_BYTE *instruction);
SHEN_BYTE *ScanScenConditionalFlow(ScenRuntimeObject *object);
void RunScenBytecode_ScenRuntimeObjectPtr(ScenRuntimeObject *object);
void BeginScenInteraction(ScenRuntimeObject *object);
void SCNF_CapturePadContext();
void IncrementScenTalkCount(int32_t characterIndex);
int32_t SCEN_PlayerAllowsInteraction();
void SCNF_LogStateChange(const ScenRuntimeObject *object, int32_t eventCode);
void SCNF_LogStateChangeWithPoint(const ScenRuntimeObject *object, int32_t eventCode, const Vector3 *point);
SHEN_BYTE *DecodeScenExpression(SHEN_BYTE *instruction, ScenRuntimeObject *object);

#define SCNC_ASEQ ((shen_name)(SHEN_NAME4('A', 'S', 'E', 'Q')))
#define SCNC_ACAM ((shen_name)(SHEN_NAME4('A', 'C', 'A', 'M')))
#define SCNC_AMOV ((shen_name)(SHEN_NAME4('A', 'M', 'O', 'V')))
#define SCNC_ASTR ((shen_name)(SHEN_NAME4('A', 'S', 'T', 'R')))
#define SCNC_ALIP ((shen_name)(SHEN_NAME4('A', 'L', 'I', 'P')))
struct ScenarioSequenceHeader {
    Task *scenarioTask;
    int8_t active;
    uint8_t pendingTrackSwitch;
    uint8_t needsNextFrame;
    SHEN_BYTE reserved07;
    int16_t currentTrackIndex;
    SHEN_BYTE reserved0a[2];
    void *track;
    void *sequence;
    void *camera;
    void *movement;
    void *stringData;
    void *lipData;
};
struct ScenarioSequence {
    ScenarioSequenceHeader header;
    const uint32_t *sequenceCursor;
    uint32_t reserved28;
    int32_t frameIndex;
    int32_t frameCount;
    int32_t updateMode;
    int32_t delayFrames;
    int32_t delayLatched;
    uint32_t frameStatus;
    int32_t dialogueFrames;
    uint32_t retained48;
    Character *dialogueCharacter;
    int32_t selectedTrackIndex;
    int32_t soundAngleTimers[17];
    ScenarioSequenceFunctionSlot functionSlots[70];
    SHEN_BYTE retained4f8[0x10];
    ScenarioActorState actorStates[35];
    ScenarioActorState actorOverflow;
    int32_t previousCommand;
    int16_t commandState;
    SHEN_BYTE reserved866e[2];
};
struct ScenarioTrackSlot {
    void *fileBlock;
    void *track;
    void *movementPayload;
    uint32_t loaded;
    int32_t enabled;
};










#define g_scenTimelineEntries (g_scenDialogueTables.entries)
extern ScenarioFunctionWork *g_scenarioFunctionWork;
extern int32_t g_scnfDynamicSlotCursor;
extern SHEN_ARRAY(int32_t, 24, g_scnfDynamicSlotNames);
extern uint32_t g_scnfInteractionBlocked;
extern uint32_t g_scnfConversationRunning;
extern uint32_t g_scnfCueStartTicks;
extern uint32_t g_scnfPausedCueTicks;
extern uint32_t g_scnfSuspendedCueTicks;
extern uint32_t g_scnfRequestedObjectName;
extern uint32_t g_scenSequenceCharactersReady;
extern SHEN_ARRAY(uint32_t, 9, g_scenSearchCharacters);
extern int16_t g_debug_talk_status;
int16_t SCNF_GetDebugTalkStatus();
extern uint32_t g_scenRuntimeObjectCursor;
extern SHEN_ARRAY(ScenRuntimeObject *, 19, g_scenRuntimeObjectBuckets);
ScenRuntimeObject *FindScenRuntimeObject(uint32_t name);
ScenRuntimeObject *AllocateScenRuntimeObject(uint32_t name);
uint32_t ResolveScenScriptSlot(const ScenRuntimeObject *object);
void BindScenSequenceDefinition(const ScenSequenceDefinitionRecord *record, ScenRuntimeObject *object);
int32_t SCEN_IsExplicitlyRequested(uint32_t name);
void UpdateScenTaskData_s1();
void RunScenRuntimeFrame();
int32_t SCEN_InteractiveObjects_float_int32_t(float *distances, int32_t *states);
int32_t SCEN_IsFocusedInteractionReady(float *distance, int32_t *state);
int32_t SCEN_IsHelpConversationAvailable();
void SCNF_UpdateObjectActivation(ScenRuntimeObject *object, int32_t state, float distance);
void SCNT_Core(ScenRuntimeObject *object);
void SCNF_Update(ScenarioFunctionWork *work);

ScenarioFunctionWork *ASEQ_SCNF_Init(Task *scenarioTask);
void SCNF_SetChunk(void *chunk);
void SCNF_SetPaused(int32_t paused);
extern ScenarioSequence *g_pSCNC;
extern SHEN_ARRAY(ScenarioTrackSlot, 70, g_SCNCTrackSlots);
#define SCNC_TRCK ((shen_name)(SHEN_NAME4('T', 'R', 'C', 'K')))
#define SCNC_MLWD ((shen_name)(SHEN_NAME4('M', 'L', 'W', 'D')))
void SCNC_Disable();
void *SCNC_GetMovementPayload();
int32_t SCNC_GetFrameIndex();
void Script_shenSeqUtils(ScenarioContext *context, void *parameters);
void SCNC_ClearTrackSlot(int32_t index);
void ASEQ_InitCameraTrackPointers(const void *chunk);
void *SCNC_FindTrackChunk(void *track, shen_name tag);
void SCNC_FadeTrackVoices(ScenarioSequence *sequence);
void SCNC_StopTrack(ScenarioSequence *sequence);
int32_t SCNC_GetActiveFrameCount();
int32_t SCNC_GetCurrentActionType();
uint32_t SCNC_GetActiveFrameStatus();
void SCNC_ResetActorMotionState();
extern int32_t g_sequenceCameraKeyCount;
extern const float *g_sequenceCameraKeyTimes;
extern const ScenarioSequenceFunction kScenarioSequenceFunctions[7];
void SCNC_ClearFunctionSlots(ScenarioSequence *sequence);
void SCNC_UpdateFunctionSlots(ScenarioSequence *sequence);
void SCNC_AdvanceCurrentTrack(ScenarioSequence *sequence);
void SCNC_UpdateActorInterpolation(ScenarioSequence *sequence);
void SCNC_StartFunction(int32_t command, const int32_t *parameters);
const uint32_t *SCNC_ParseFrameCommands(const int8_t *instruction);
ScenarioActorState *SCNC_GetActorState(uint32_t characterId);
void SCNC_SaveMotionInterpolationFlags(ScenarioActorState *runtime, MotionInformationWork *motion);
void SCNC_RestoreMotionInterpolationFlags(ScenarioActorState *runtime, MotionInformationWork *motion);
int32_t SCNC_AnimateCharacter(int32_t command, const int32_t *parameters, ScenarioActorState *runtime);
void SCNC_LoadTrack(int32_t index, const char *identifier, const char *packageName);
void SCNC_ReleaseTrack(int32_t index);
void SCNT_InitWrapper_s1();
void CreateScenSequenceCharacters_s1();
void UpdateScenTaskTimer_s1();
void RequestScenRuntimeObject(uint32_t name, int16_t selector);
void ResetScenScriptRuntimeState_s1();
void FinalizeScenRuntimeObject_s1(ScenRuntimeObject *object);
void SCNF_RestorePadContext();
void SCNF_RestorePlayerControl();
void SCNF_EndPlayerConversation();
void SCNF_HideConversationNotification();
int32_t SCEN_IsActiveRuntimeObjectReady();
void SetScenRuntimeObjectRange(uint32_t name, int32_t mode, int32_t angle, uint16_t width);
void SetScenRuntimeObjectRadius(uint32_t name, float radius);
uint32_t QueryScenRuntimeObject(uint32_t name, uint32_t query, int32_t auxiliary);
uint32_t SetScenRuntimeObjectUtilityState(uint32_t name, int32_t mode);
void ResetScenRuntimeState_s1();
int32_t SCNF_DequeueRelationEvent(void *event);
uint32_t StoreScenRuntimeObjectText(uint32_t name);
int32_t SCNF_GetConversationCueFlag();
void SCEN_SetConversationRequestsEnabled(int32_t enabled);
int32_t SCNF_HasFocusedInteraction();
const uint32_t *SCEN_GetSearchCharacters(void);
extern int32_t g_scenFocusState;
extern int32_t g_scenInteractionMode;

struct ScenarioRelationQueue {
    uint32_t tag;
    uint32_t count;
    SHEN_BYTE *read;
    SHEN_BYTE *write;
    SHEN_ARRAY(SHEN_BYTE, 112, buffer);
};

struct ScenarioTaskData {
    uint32_t name;
    ScenarioWindow *scenarioWindow;
    ScenarioFunctionWork *scenarioFunctions;
    ScenarioSequence *scenarioConstants;
    CVWK *voiceWork;
    CharacterIdLookupNode *characterIdRoot;
    SHEN_ARRAY(CharacterIdLookupNode *, 13, characterBuckets);
    WindEntry *dialogueWindow;
    ScntDialogueWork dialogue;
    char dialogueSource[188];
    ScenarioRelationQueue relationQueues[2];
};









extern ScenarioRelationQueue *g_scenarioRelationQueues;
extern int32_t g_generatedCharacterId;

typedef int16_t ScenarioStepValue;
int32_t SCEN_GetBoneFacingYaw(Character *character, int32_t firstBone, int32_t secondBone);
extern ScenarioStepValue g_currentScenarioStep;

bool GetFlag(int32_t flag);
int32_t CVWK_QuerySequenceHold();
ScenarioStepValue SCEN_GetCurrentScenarioStep() noexcept;
void SCEN_SetCurrentScenarioStep(ScenarioStepValue step) noexcept;

Character *SCEN_FindCharacterByFunctionId(ScenarioContext *context, uint32_t identifier);
Task *SCEN_GetContextTask(ScenarioContext *context);
Task *SCEN_Init(int16_t queue);
void SCEN_Callback(TaskData *data);
int32_t SCEN_PromoteCharacterIndexNode(Task *task, Character *character);
void SCEN_UnlinkCharacterIndexNode(Task *task, Character *character);
void Script_SetLookPointDetails(ScenarioContext *context, void *rawParams);
int32_t ApplyScriptEulerFlags_uint32_t_uint16_t(Character *character, uint32_t flags, const Vector3i *rotation, const uint16_t *motionData);
void VFMA_ReinitializeFightScriptState(int32_t ryoCharacterId, int32_t opponentCharacterId, uint16_t ryoCommand, uint16_t opponentCommand, VFFightScriptResult *result);
void SCEN_InitializeRelationQueues(ScenarioRelationQueue *queues);
int32_t AcquireScenarioRelationQueue(uint32_t tag);
int32_t EnqueueScenarioRelationData(int32_t handle, const void *source, int32_t size);
int32_t DequeueScenarioRelationData_int32_t(int32_t handle, void *destination, int32_t capacity);

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1
extern float g_animatedSequencePlayDistance;
void SCEN_SetAnimatedSequencePlayDistance(float distance);
void SCEN_ResetAnimatedSequencePlayDistance();
uint32_t SCEN_GetInteractionCharacterId();
uint32_t SCNF_GetConversationBusyFlags();
const uint32_t *SCEN_GetCharacterReferenceList(uint32_t character);
int32_t SCNF_HasConversationRequest();

#endif

#endif
