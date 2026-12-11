#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_SCEN_SCEN_HPP)
#define SHENMUE_S1_TASK_SCEN_SCEN_HPP

#include "shenmue_dc.h"
#include "s1/task/scen/commands_dc.h"

#include <stdbool.h>
#include <stdint.h>

enum CharacterDisplayMode SHEN_ENUM_BASE(int32_t) { CDM_Query = 0, CDM_Show = 1, CDM_Hide = 2 };

enum RyoControlCommand SHEN_ENUM_BASE(uint32_t) { RYO_RestoreControl = 1 };

enum ScenarioCycleCommand SHEN_ENUM_BASE(uint32_t) { CYCLE_CMD_HAS_CHARA = 1, CYCLE_CMD_RESET_LOAD_SETTLE = 0x1c, CYCLE_CMD_TICK_LOAD_SETTLE_COUNT = 0x1d };

enum TimedTransitionCommand SHEN_ENUM_BASE(uint32_t) { TIMED_TRANSITION_SET_ENABLED = 2, TIMED_TRANSITION_GET_ENABLED = 3, TIMED_TRANSITION_REGISTER = 4 };

enum TimedTransitionFlags SHEN_ENUM_BASE(uint8_t) {
    TimedTransitionRollbackToPreviousDay2330 = 0x01,
    TimedTransitionAreaScopedPrunable = 0x02,
    TimedTransitionCaptureCurrentArea = 0x04,
    TimedTransitionUpdateMemoItem150 = 0x08
};

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/scen/records_dc.h"
#include "s1/task/scen/character_names_dc.h"
void SCN3_Process(int32_t scene, uint32_t area, uint32_t entry, void *mapInfo);
void SCEN_BeginMapScript(Task *scenario, void *chunk, uint32_t argument);
HandModelWork *FindScenarioHand(ScenarioContext *context, shen_name characterId, int32_t side);

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/hlib_dc.h"
#include "s1/task/scen/vm_dc.h"
#include "s1/task/scnt_dc.h"
#include "s1/task/telm_dc.h"

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

#define TASK_SCEN ((shen_name)(SHEN_NAME4('S', 'C', 'E', 'N')))
#define TASK_SCNF ((shen_name)(SHEN_NAME4('S', 'C', 'N', 'F')))
#define TASK_SCNC ((shen_name)(SHEN_NAME4('S', 'C', 'N', 'C')))
#define SCNA_RELATION ((shen_name)(SHEN_NAME4('S', 'C', 'N', 'A')))
enum { kScenarioMapQueryPoint = 0x4d510000U };
#define SCNC_SCIF ((shen_name)(SHEN_NAME4('S', 'C', 'I', 'F')))
#define SCNC_TRCK ((shen_name)(SHEN_NAME4('T', 'R', 'C', 'K')))
#define SCNC_MLWD ((shen_name)(SHEN_NAME4('M', 'L', 'W', 'D')))
#define SCNC_ASEQ ((shen_name)(SHEN_NAME4('A', 'S', 'E', 'Q')))
#define SCNC_ACAM ((shen_name)(SHEN_NAME4('A', 'C', 'A', 'M')))
#define SCNC_AMOV ((shen_name)(SHEN_NAME4('A', 'M', 'O', 'V')))
#define SCNC_ASTR ((shen_name)(SHEN_NAME4('A', 'S', 'T', 'R')))
#define SCNC_ALIP ((shen_name)(SHEN_NAME4('A', 'L', 'I', 'P')))
#define SCEN_NULL_CHARACTER ((shen_name)(SHEN_NAME4('n', 'u', 'l', 'l')))
#define SCEN_FREE_CHARACTER ((shen_name)(SHEN_NAME4('$', 'f', 'r', 'e')))
SHEN_INLINE constexpr float kScenTimelineFrameStep = 0.016666666f;
extern const uint8_t kScenInteractionPriorities[9];


struct ScenExprValue {
    int8_t type;
    SHEN_BYTE retained01;
    int16_t value;
};


extern int32_t g_scenConditionResult;
int32_t GetScenDateOperand(int32_t selector);



#include "s1/task/scen/conversation_cue_dc.h"

struct ScenCuePreludeState {
    int32_t frameTimer;
    uint32_t pausedTicks;
    int32_t referencedObjectCount;
    int32_t referencedCharacterCount;
};
union ScenCuePrelude {
    ScenCuePreludeState state;
    ScenConversationCue cue;
};

struct ScenConversationWork {
    float subtitleTime;
    SHEN_BYTE *conditionalFlow;
    ScenCuePrelude prelude;
    ScenConversationCue cues[49];
    SHEN_BYTE retained328[0x10];
    uint32_t confirmTicks;
    int16_t helpChoiceTokens[4];
};















#define SFW_U u.
struct ScenarioFunctionWork {
    uint32_t pendingDeltaReset;
    Task *scenarioTask;
    uint8_t active;
    SHEN_BYTE reserved09[3];
    union {
        uint32_t flags;
        uint8_t flagBytes[4];
    } u;
    uint8_t conversationSpeakerAlias;
    uint8_t conversationListenerAlias;
    SHEN_BYTE retained12[2];
    uint32_t conversationState[2];
    ScenTimelineEntry *timelineCursor;
    uint32_t activeObjectName;
    uint32_t previousObjectName;
    void *characterHandler;
    ScenarioHeader *scenarioChunk;
    void *currentPadEntry;
    void *restorePadEntry;
    int32_t scnaRelationHandle;
    int32_t scnfRelationHandle;
    int32_t objectCount;
    int32_t sequenceObjectCount;
    ScenRuntimeObject *activeObject;
    ScenRuntimeObject objects[32];
    ScenRuntimeObject sequenceObjects[16];
    uint8_t *flagBits;
    uint8_t *globalFlagBits;
    uint8_t *counters;
    ScenLipCue generatedLipCues[40];
    SHEN_BYTE retained48d8[0x140];
    int32_t randomBranchCount;
    int32_t randomBranchValues[3];
};


































extern ScenarioFunctionWork *g_scenarioFunctionWork;
extern int32_t g_scnfDynamicSlotCursor;
extern SHEN_ARRAY(int32_t, 32, g_scnfDynamicSlotNames);
extern uint32_t g_scnfInteractionBlocked;
extern float g_animatedSequencePlayDistance;
void SCEN_SetAnimatedSequencePlayDistance(float value);
void SCEN_ResetAnimatedSequencePlayDistance();
extern uint32_t g_scenFocusCharacterName;
extern int32_t g_scenConversationCameraOverride;
int32_t SCNF_GetConversationCueFlag();
uint32_t SCEN_CycleHoldAllowed();
int32_t SCEN_CycleHoldRequested();
void SCEN_SetCycleHold(int32_t state);
extern int32_t g_scenCycleHoldActive;
const uint32_t *SCEN_GetCharacterReferenceList(uint32_t character);
extern Vector3 g_scenFocusCharacterPosition;
extern uint32_t g_scnfCueStartTicks;
extern uint32_t g_scnfPausedCueTicks;
extern int32_t g_generatedCharacterId;
SHEN_INLINE constexpr char kGeneratedCharacterNameFormat[] = " %03d";
extern uint32_t g_scenRuntimeObjectCursor;
extern SHEN_ARRAY(ScenRuntimeObject *, 19, g_scenRuntimeObjectBuckets);
extern int32_t g_bGlobalFlag;
extern ScenConversationWork g_scenConversationWork;
#define g_scenarioTaskSubtitleTime (g_scenConversationWork.subtitleTime)
#define g_scenConditionalFlow (g_scenConversationWork.conditionalFlow)
#define g_scntFrameTimer (g_scenConversationWork.prelude.state.frameTimer)
#define g_scnfDeltaTime (g_scenConversationWork.prelude.state.pausedTicks)
#define g_scenConfirmPromptTicks (g_scenConversationWork.confirmTicks)
#define g_scenHelpChoiceTokens (g_scenConversationWork.helpChoiceTokens)
#define g_scenConversationMarkers (g_scenConversationWork.cues)

struct ScenInteractionInputState {
    uint8_t conversationPending;
    uint8_t playerInputMode;
    uint8_t focusedObjectActive;
    uint8_t reserved03;
    int16_t playerInputCode;
    uint8_t vehicleConversationPending;
    uint8_t reserved07;
    uint32_t focusedObjectName;
};



extern ScenInteractionInputState g_scenInteractionInput;
#define g_scenFocusedObjectActive (g_scenInteractionInput.focusedObjectActive)
#define g_scenFocusedObjectName (g_scenInteractionInput.focusedObjectName)
#define g_scenConversationPending (g_scenInteractionInput.conversationPending)
#define g_scenVehicleConversationPending (g_scenInteractionInput.vehicleConversationPending)
ScenarioFunctionWork *ASEQ_SCNF_Init(Task *scenarioTask);
void SCNF_SetChunk(void *chunk);
void SCNF_SetPaused(int32_t paused);
void SCNF_Update(ScenarioFunctionWork *work);
void UpdateScenTaskData();
int32_t ApplyScriptEulerFlags_uint32_t_uint16_t(Character *character, uint32_t flags, const Vector3i *source, const uint16_t *motionData);
Character *SCEN_FindCharacterByFunctionId(ScenarioContext *context, uint32_t identifier);
void Script_SetLookPointDetails(ScenarioContext *context, void *params);
int32_t SCEN_InteractiveObjects(float *distances, int32_t *states);
void SCNT_Core(ScenRuntimeObject *object);
int32_t SCEN_IsActiveRuntimeObjectReady();
int32_t CAME_GetAuthorGameState();
void SetNewAuthorGameState(int32_t state);
int32_t SCEN_HasActiveScript();
int32_t SCNT_CanSkipLine(ScenRuntimeObject *object);
void SCNF_LogCameraPoint(ScenRuntimeObject *object, int32_t command, const Vector3 *point);
void SetStatOrNotebookFlag(int32_t flag, int32_t state);
int32_t SCNT_CheckObjectStillLoaded(ScenRuntimeObject *object, const char *reason);
SHEN_BYTE *ScanScenConditionalFlow(ScenRuntimeObject *object);
void RunScenBytecode(ScenRuntimeObject *object);
SHEN_BYTE *BuildScenConversationMarkers(ScenRuntimeObject *object, SHEN_BYTE *instruction);
SHEN_BYTE *FindScenBranchByIndex(ScenRuntimeObject *object, int32_t index);
void scnfGenerateLipCues(ScenRuntimeObject *object);
int32_t ResolveScenExprValue(const ScenExprValue *expression);
void CommitScenExprValue(const ScenExprValue *expression, int32_t value);
SHEN_BYTE *DecodeScenExpression(SHEN_BYTE *instruction, ScenRuntimeObject *object);
int32_t CalculateScenCharacterInRange(ScenRuntimeObject *object, float *distance, uint16_t *angle);
int32_t SCEN_PlayerAllowsInteraction(int32_t mode);
int32_t SCEN_GetBoneFacingYaw(Character *character, int32_t firstBone, int32_t secondBone);
int32_t SCEN_IsLineOfSightBlocked(const Vector3 *target, const Vector3 *player);
void SCNF_LogStateChange(const ScenRuntimeObject *object, int32_t eventCode);
void SCNF_UpdateObjectActivation(ScenRuntimeObject *object, int32_t state, float distance);
void FinalizeScenRuntimeObject(ScenRuntimeObject *object);
int32_t SCNF_DequeueRelationEvent(void *event);
ScenRuntimeObject *AllocateScenRuntimeObject(uint32_t name);
ScenRuntimeObject *FindScenRuntimeObject(uint32_t name);
void RequestScenRuntimeObject(uint32_t name, int16_t selector);
int32_t SetScenRuntimeObjectExecutionLock(uint32_t name, int32_t enabled);
uint32_t ResolveScenScriptSlot(const ScenRuntimeObject *object);
void ResetScenScriptRuntimeState();
void CreateScenSequenceCharacters();
void SetScenRuntimeObjectRange(uint32_t name, int32_t mode, int32_t angle, uint16_t width);
void SetScenRuntimeObjectRadius(uint32_t name, float radius);
uint32_t QueryScenRuntimeObject(uint32_t name, uint32_t query, int32_t auxiliary);
uint32_t SetScenRuntimeObjectUtilityState(uint32_t name, int32_t mode);
uint32_t StoreScenRuntimeObjectText(uint32_t name);
void ResetScenRuntimeState();
void SCEN_SetConversationRequestsEnabled(int32_t enabled);

struct ScenarioSequenceHeader {
    Task *scenarioTask;
    int8_t active;
    uint8_t pendingTrackSwitch;
    uint8_t needsNextFrame;
    uint8_t reserved07;
    int16_t currentTrackIndex;
    int16_t reserved0a;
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
    SHEN_BYTE retained28[4];
    int32_t frameIndex;
    int32_t frameCount;
    int32_t updateMode;
    int32_t skipRequested;
    int32_t delayFrames;
    int32_t delayLatched;
    ScenarioSequenceFunctionSlot functionSlots[70];
    SHEN_BYTE retained4a4[0x10];
    ScenarioActorState actorStates[35];
    ScenarioActorState actorOverflow;
};

struct ScenarioTrackSlot {
    void *fileBlock;
    void *track;
    void *movementPayload;
    uint32_t loaded;
};






















extern ScenarioSequence *g_pSCNC;
extern SHEN_ARRAY(ScenarioTrackSlot, 70, g_SCNCTrackSlots);
extern const ScenarioSequenceFunction kScenarioSequenceFunctions[7];
extern int32_t g_SCNCSelectedTrackIndex;
extern int32_t g_sequenceDialogueFrames;
extern uint32_t g_sequenceDialogueCharacterId;
extern Character *g_sequenceDialogueCharacter;
extern int32_t g_sequenceSoundAngleTimers[17];
extern int32_t g_sequenceCameraKeyCount;
extern const float *g_sequenceCameraKeyTimes;
void *SCNC_FindTrackChunk(void *track, shen_name tag);
void SCNC_StartTrack(void *track);
void SCNC_FadeTrackVoices(ScenarioSequence *sequence);
void SCNC_StopTrack(ScenarioSequence *sequence);
void SCNC_AdvanceCurrentTrack(ScenarioSequence *sequence);
void Script_shenSeqUtils(ScenarioContext *context, void *parameters);
void SCNC_UpdateFunctionSlots(ScenarioSequence *sequence);
void SCNC_StartFunction(int32_t command, const int32_t *parameters);
ScenarioActorState *SCNC_GetActorState(uint32_t characterId);
void SCNC_ClearFunctionSlots(ScenarioSequence *sequence);
const uint32_t *SCNC_ParseFrameCommands(const int8_t *instruction);
void SCNC_UpdateActorInterpolation(ScenarioSequence *sequence);
int32_t ASEQ_CalculateAngle(uint32_t characterId);
int32_t SCNC_AnimateCharacter(int32_t command, const int32_t *parameters, ScenarioActorState *runtime);
void SCNC_SaveMotionInterpolationFlags(ScenarioActorState *runtime, MotionInformationPrefix *motion);
void SCNC_RestoreMotionInterpolationFlags(ScenarioActorState *runtime, MotionInformationPrefix *motion);
ScenarioSequence *ASEQ_SCNC_Init(Task *scenarioTask);
void ASEQ_InitCameraTrackPointers(const void *chunk);
void SCNC_ClearTrackSlot(int32_t index);
void SCNC_ReleaseTrack(int32_t index);
void SCNC_LoadTrack(int32_t index, const char *identifier, const char *packageName);
void SCNC_Disable();
void SCNC_RequestAdvance();
int32_t SCNC_GetCurrentActionType();
int32_t SCNC_GetFrameIndex();
void *SCNC_GetMovementPayload();
void SEQ_ParseFrame(ScenarioSequence *sequence);

extern struct ScenarioRelationQueue *g_scenarioRelationQueues;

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










Task *SCEN_Init(int16_t queue);
void SCEN_Callback(TaskData *data);
void SCEN_InitializeRelationQueues(ScenarioRelationQueue *queues);
int32_t AcquireScenarioRelationQueue(uint32_t tag);
int32_t EnqueueScenarioRelationData(int32_t handle, const void *source, int32_t size);
int32_t DequeueScenarioRelationData_int32_t(int32_t handle, void *destination, int32_t capacity);

typedef float ScenarioStepValue;
extern ScenarioStepValue g_currentScenarioStep;

ScenarioStepValue SCEN_GetCurrentScenarioStep() noexcept;
void SCEN_SetCurrentScenarioStep(ScenarioStepValue step) noexcept;
extern SHEN_ARRAY(uint8_t, 128, g_shenmueFlags);
struct ScenarioStepTable {
    uint8_t steps[32];
    uint32_t notebookJinglePending;
    uint32_t pendingCharacterName;
    uint8_t bitFlags64[8];
    uint32_t notebookJingleDelayFrames;
    uint32_t reserved34[19];
};





extern ScenarioStepTable g_scenarioStepLut;
struct ScenarioFlagTables {
    uint8_t *localFlagBits;
    uint8_t *globalFlagBits;
    uint8_t *counters;
};

void SCEN_GetFlagTablePointers(ScenarioFlagTables *tables);
bool GetFlag(int32_t flag);
void ClearScenarioFlags();

#elif SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/scen/retail_dc.h"

#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
void SCEN_WriteAccumulatorWord(ScenarioContext *context, uint32_t value);
void SCEN_WriteAccumulatorFloat(ScenarioContext *context, float value);
void SCEN_WriteAccumulatorBoolean(ScenarioContext *context, int32_t value);

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1
int32_t SCEN_ReservedStatusQuery(uint32_t unused);
int32_t SCEN_ReservedPairRequest(uint32_t unused, float unused2, float unused3, uint32_t unused4);
int32_t SCEN_ReservedIdRequest(uint32_t unused);
void SCEN_ReservedDisplayRequest(uint32_t unused, uint32_t unused2, float unused3, float unused4, uint32_t unused5);
SHEN_BYTE *SCEN_GetActiveInfoAddress(ScenarioContext *context, int32_t offset);
#endif

#endif
