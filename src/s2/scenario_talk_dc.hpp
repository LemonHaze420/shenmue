#pragma once

#include "s2/character_dc.hpp"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#define SHENMUE_SCNT_CONSTANT static const
#define SHENMUE_SCNT_JOIN_(a, b) a##b
#define SHENMUE_SCNT_JOIN(a, b) SHENMUE_SCNT_JOIN_(a, b)
#define SHENMUE_SCNT_CHECK(condition) typedef char SHENMUE_SCNT_JOIN(LayoutCheckscenario_talk_dc, __LINE__)[(condition) ? 1 : -1]

namespace shenmue {
namespace s2 {

#define CHARACTER_FREE_TALK (::shenmue::shen_name(SHEN_NAME4('F', 'R', 'T', 'K')))
#define SCENARIO_TALK_AREA (::shenmue::shen_name(SHEN_NAME4('T', 'A', 'L', 'K')))
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
SHENMUE_SCNT_CONSTANT shen_name SCENARIO_INTERNAL_CHARACTER = SHEN_NAME4('S', 'I', 'N', '_');
#endif
struct ScenarioFreeTalkCharacter;
struct MotionWork;
struct PadControlEntry;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
static const bool kScenarioTalkGameJam = true;
static const unsigned kSavedFreeTalkStateCount = 512;
#else
static const bool kScenarioTalkGameJam = false;
static const unsigned kSavedFreeTalkStateCount = 850;
#endif
enum ScenarioTalkFlag {
    ScenarioTalkInterruptedBit = 1,
    ScenarioTalkInterrupted = 1U << ScenarioTalkInterruptedBit,
    ScenarioTalkBinaryPromptBit = 2,
    ScenarioTalkBinaryPrompt = 1U << ScenarioTalkBinaryPromptBit,
    ScenarioTalkChoicePromptBit = 3,
    ScenarioTalkChoicePrompt = 1U << ScenarioTalkChoicePromptBit,
    ScenarioTalkLinkedPromptBit = 4,
    ScenarioTalkLinkedPrompt = 1U << ScenarioTalkLinkedPromptBit,
    ScenarioTalkContinuePromptBit = 5,
    ScenarioTalkContinuePrompt = 1U << ScenarioTalkContinuePromptBit,
    ScenarioTalkChoicePendingBit = kScenarioTalkGameJam ? 6 : 5,
    ScenarioTalkChoicePending = kScenarioTalkGameJam ? 0x40U : 0U,
    ScenarioTalkLineBlockBit = kScenarioTalkGameJam ? 7 : 6,
    ScenarioTalkLineBlock = 1U << ScenarioTalkLineBlockBit,
    ScenarioTalkAllowVoiceOverlapBit = kScenarioTalkGameJam ? 8 : 7,
    ScenarioTalkAllowVoiceOverlap = 1U << ScenarioTalkAllowVoiceOverlapBit,
    ScenarioTalkSavedScriptBit = kScenarioTalkGameJam ? 9 : 8,
    ScenarioTalkSavedScript = 1U << ScenarioTalkSavedScriptBit,
    ScenarioTalkNextCueBit = kScenarioTalkGameJam ? 10 : 9,
    ScenarioTalkNextCue = 1U << ScenarioTalkNextCueBit,
    ScenarioTalkCharacterActiveBit = kScenarioTalkGameJam ? 11 : 10,
    ScenarioTalkCharacterActive = 1U << ScenarioTalkCharacterActiveBit,
    ScenarioTalkPresentationActiveBit = kScenarioTalkGameJam ? 12 : 11,
    ScenarioTalkPresentationActive = 1U << ScenarioTalkPresentationActiveBit,
    ScenarioTalkWaitActionBit = kScenarioTalkGameJam ? 13 : 12,
    ScenarioTalkWaitAction = 1U << ScenarioTalkWaitActionBit,
    ScenarioTalkWaitStartBit = kScenarioTalkGameJam ? 14 : 13,
    ScenarioTalkWaitStart = 1U << ScenarioTalkWaitStartBit,
    ScenarioTalkWaitFollowBit = kScenarioTalkGameJam ? 15 : 14,
    ScenarioTalkWaitFollow = 1U << ScenarioTalkWaitFollowBit,
    ScenarioTalkWaitEndBit = kScenarioTalkGameJam ? 16 : 15,
    ScenarioTalkWaitEnd = 1U << ScenarioTalkWaitEndBit,
    ScenarioTalkSelectedBit = kScenarioTalkGameJam ? 17 : 16,
    ScenarioTalkSelected = 1U << ScenarioTalkSelectedBit,
    ScenarioTalkPreviouslySelectedBit = kScenarioTalkGameJam ? 18 : 17,
    ScenarioTalkPreviouslySelected = 1U << ScenarioTalkPreviouslySelectedBit,
    ScenarioTalkSuppressCameraBit = kScenarioTalkGameJam ? 19 : 18,
    ScenarioTalkSuppressCamera = 1U << ScenarioTalkSuppressCameraBit,
    ScenarioTalkResumeReachedBit = kScenarioTalkGameJam ? 20 : 19,
    ScenarioTalkResumeReached = 1U << ScenarioTalkResumeReachedBit,
    ScenarioTalkPromptClockStartedBit = kScenarioTalkGameJam ? 21 : 20,
    ScenarioTalkPromptClockStarted = 1U << ScenarioTalkPromptClockStartedBit,
    ScenarioTalkAllowUnforcedActivationBit = kScenarioTalkGameJam ? 22 : 21,
    ScenarioTalkAllowUnforcedActivation = 1U << ScenarioTalkAllowUnforcedActivationBit,
    ScenarioTalkPlayerUnavailableBit = kScenarioTalkGameJam ? 23 : 22,
    ScenarioTalkPlayerUnavailable = 1U << ScenarioTalkPlayerUnavailableBit,
    ScenarioTalkAlreadyActivatedBit = kScenarioTalkGameJam ? 24 : 23,
    ScenarioTalkAlreadyActivated = 1U << ScenarioTalkAlreadyActivatedBit,
    ScenarioTalkParticipantsAbsentBit = kScenarioTalkGameJam ? 25 : 24,
    ScenarioTalkParticipantsAbsent = 1U << ScenarioTalkParticipantsAbsentBit,
    ScenarioTalkActivationBlockedBit = kScenarioTalkGameJam ? 26 : 25,
    ScenarioTalkActivationBlocked = 1U << ScenarioTalkActivationBlockedBit,
    ScenarioTalkCompletedResumeBit = kScenarioTalkGameJam ? 27 : 26,
    ScenarioTalkCompletedResume = 1U << ScenarioTalkCompletedResumeBit,
    ScenarioTalkResumeAfterSectionBit = kScenarioTalkGameJam ? 28 : 27,
    ScenarioTalkResumeAfterSection = 1U << ScenarioTalkResumeAfterSectionBit,
    ScenarioTalkRestartSectionBit = kScenarioTalkGameJam ? 29 : 28,
    ScenarioTalkRestartSection = 1U << ScenarioTalkRestartSectionBit,
    ScenarioTalkMoneyIconOpenBit = kScenarioTalkGameJam ? 30 : 29,
    ScenarioTalkMoneyIconOpen = 1U << ScenarioTalkMoneyIconOpenBit,
};
enum ScenarioContextFlag {
    ScenarioRecordExecutingBit = kScenarioTalkGameJam ? 8 : 5,
    ScenarioRecordExecuting = 1U << ScenarioRecordExecutingBit,
    ScenarioForceInteractionBit = kScenarioTalkGameJam ? 9 : 6,
    ScenarioForceInteraction = 1U << ScenarioForceInteractionBit,
    ScenarioLinePreparedBit = kScenarioTalkGameJam ? 11 : 7,
    ScenarioLinePrepared = 1U << ScenarioLinePreparedBit,
    ScenarioForceActivationBit = kScenarioTalkGameJam ? 12 : 8,
    ScenarioForceActivation = 1U << ScenarioForceActivationBit,
    ScenarioPlayerPresentationBit = kScenarioTalkGameJam ? 13 : 9,
    ScenarioPlayerPresentation = 1U << ScenarioPlayerPresentationBit,
    ScenarioRestoreCameraBit = kScenarioTalkGameJam ? 14 : 10,
    ScenarioRestoreCamera = 1U << ScenarioRestoreCameraBit,
    ScenarioConversationActiveBit = kScenarioTalkGameJam ? 15 : 11,
    ScenarioConversationActive = 1U << ScenarioConversationActiveBit,
    ScenarioSubtitlesPreparedBit = kScenarioTalkGameJam ? 16 : 12,
    ScenarioSubtitlesPrepared = 1U << ScenarioSubtitlesPreparedBit,
    ScenarioRootRequestedBit = kScenarioTalkGameJam ? 17 : 13,
    ScenarioRootRequested = 1U << ScenarioRootRequestedBit,
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    ScenarioAuthorControlBit = 14,
    ScenarioAuthorControl = 1U << ScenarioAuthorControlBit,
#endif
};

struct FreeTalkRegistration {
    shen_name name;
    std::int16_t savedStateIndex;
    std::int8_t availability, searchState;
    std::uint32_t meshIndex;
    float distance;
    Character * SHENMUE_DC_PTR32 character;
    MotionWork * SHENMUE_DC_PTR32 motionWork;
    ScenarioFreeTalkCharacter * SHENMUE_DC_PTR32 component;
    FreeTalkRegistration * SHENMUE_DC_PTR32 next, * SHENMUE_DC_PTR32 previous;
};
struct FreeTalkCharacterState {
    union {
        std::byte retainedState[8];
        std::uint16_t resumeOffsets[4];
    };
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    std::uint16_t flags;
    struct { std::uint8_t completedCount, activationCount; } counts;
#else
    union {
        std::uint16_t flags;
        struct {
            std::uint16_t resetOffset : 1, active : 1, restart : 1, followPrompt : 1, completed : 1, resume : 1, retained6 : 10;
        } stateBits;
        struct {
            std::uint8_t retained08, completedCount, activationCount, retained0b;
        } counts;
    };
#endif
};
struct FreeTalkLocalState {
    FreeTalkCharacterState saved;
    FreeTalkRegistration * SHENMUE_DC_PTR32 registration;
    const std::byte * SHENMUE_DC_PTR32 defaultRoot, * SHENMUE_DC_PTR32 alternateRoot;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    std::uint32_t requestedRoot;
    std::uint32_t retainedRootState;
#else
    union {
        std::uint32_t requestedRoot, retainedRootState;
    };
#endif
};
struct ScenarioFreeTalkCharacter {
    shen_name name;
    std::uint8_t retained04;
    std::int8_t executionState;
    std::uint8_t retained06, commandState;
    std::uint32_t retained08;
    std::int32_t selection;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    std::uint8_t participantCount, approachCount, locationCount, keyValueCount;
#else
    std::uint8_t locationCount, approachCount, participantCount, keyValueCount;
#endif
    std::int16_t savedStateIndex;
    union {
        std::byte retained16[2];
        std::int16_t dialogueFlagId;
    };
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    std::uint32_t flags;
#else
    union {
        std::uint32_t flags;
        struct {
            std::uint32_t : 22;
            std::uint32_t activationFailures : 4;
            std::uint32_t : 6;
        } nativeFlags;
    };
#endif
    std::int16_t promptTimeout;
    std::int16_t requestedSection;
    const std::byte * SHENMUE_DC_PTR32 participants, * SHENMUE_DC_PTR32 locations, * SHENMUE_DC_PTR32 vectors;
    union {
        std::uint32_t retained2c;
        const Vector3 * SHENMUE_DC_PTR32 selectedApproachPoint;
    };
    const char * SHENMUE_DC_PTR32 voicePath;
    const std::byte * SHENMUE_DC_PTR32 keyValues, * SHENMUE_DC_PTR32 script, * SHENMUE_DC_PTR32 lineTable;
    union {
        std::byte retained40[12];
        struct {
            const std::byte * SHENMUE_DC_PTR32 firstLine, * SHENMUE_DC_PTR32 dialoguePreparation;
            std::uint32_t playerSpeaking;
        } dialogue;
    };
    const std::byte * SHENMUE_DC_PTR32 source;
    union {
        std::byte retained50[kScenarioTalkGameJam ? 32 : 24];
        struct {
            const std::byte * SHENMUE_DC_PTR32 cursor, * SHENMUE_DC_PTR32 savedCursor, * SHENMUE_DC_PTR32 returnCursor, * SHENMUE_DC_PTR32 pendingCursor;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            std::uint8_t directionMode, retained61;
            std::int16_t minimumYaw, maximumYaw, startFrames, followFrames, endFrames, actionFrames, retained6e;
#else
            union { std::uint8_t directionMode; std::int16_t startFrames; };
            union { std::int16_t minimumYaw, followFrames; };
            union { std::int16_t maximumYaw, endFrames; };
            union { std::int16_t retained66, actionFrames; };
#endif
        } runtime;
    };
    FreeTalkCharacterState * SHENMUE_DC_PTR32 state;
    FreeTalkLocalState localState;
};
SHENMUE_SCNT_CHECK(sizeof(FreeTalkRegistration) == 0x24);
SHENMUE_SCNT_CHECK(offsetof(FreeTalkRegistration, character) == 0x10);
SHENMUE_SCNT_CHECK(offsetof(FreeTalkRegistration, component) == 0x18);
SHENMUE_SCNT_CHECK(offsetof(FreeTalkRegistration, next) == 0x1c);
SHENMUE_SCNT_CHECK(sizeof(FreeTalkCharacterState) == 0x0c);
SHENMUE_SCNT_CHECK(offsetof(FreeTalkCharacterState, flags) == 8);
SHENMUE_SCNT_CHECK(offsetof(FreeTalkCharacterState, counts.completedCount) == (kScenarioTalkGameJam ? 10 : 9));
SHENMUE_SCNT_CHECK(offsetof(FreeTalkCharacterState, counts.activationCount) == (kScenarioTalkGameJam ? 11 : 10));
SHENMUE_SCNT_CHECK(sizeof(FreeTalkLocalState) == (kScenarioTalkGameJam ? 0x20 : 0x1c));
SHENMUE_SCNT_CHECK(offsetof(FreeTalkLocalState, registration) == 0x0c);
SHENMUE_SCNT_CHECK(sizeof(ScenarioFreeTalkCharacter) == (kScenarioTalkGameJam ? 0x94 : 0x88));
SHENMUE_SCNT_CHECK(offsetof(ScenarioFreeTalkCharacter, executionState) == 5);
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
SHENMUE_SCNT_CHECK(offsetof(ScenarioFreeTalkCharacter, flags) == 0x18);
SHENMUE_SCNT_CHECK(offsetof(ScenarioFreeTalkCharacter, nativeFlags) == 0x18);
SHENMUE_SCNT_CHECK(sizeof(((ScenarioFreeTalkCharacter *)0)->nativeFlags) == 4);
#endif
SHENMUE_SCNT_CHECK(offsetof(ScenarioFreeTalkCharacter, participantCount) == (kScenarioTalkGameJam ? 0x10 : 0x12));
SHENMUE_SCNT_CHECK(offsetof(ScenarioFreeTalkCharacter, savedStateIndex) == 0x14);
SHENMUE_SCNT_CHECK(offsetof(ScenarioFreeTalkCharacter, flags) == 0x18);
SHENMUE_SCNT_CHECK(offsetof(ScenarioFreeTalkCharacter, participants) == 0x20);
SHENMUE_SCNT_CHECK(offsetof(ScenarioFreeTalkCharacter, voicePath) == 0x30);
SHENMUE_SCNT_CHECK(offsetof(ScenarioFreeTalkCharacter, script) == 0x38);
SHENMUE_SCNT_CHECK(offsetof(ScenarioFreeTalkCharacter, source) == 0x4c);
SHENMUE_SCNT_CHECK(offsetof(ScenarioFreeTalkCharacter, state) == (kScenarioTalkGameJam ? 0x70 : 0x68));
SHENMUE_SCNT_CHECK(offsetof(ScenarioFreeTalkCharacter, localState) == (kScenarioTalkGameJam ? 0x74 : 0x6c));
SHENMUE_SCNT_CHECK(offsetof(ScenarioFreeTalkCharacter, localState) + offsetof(FreeTalkLocalState, defaultRoot) == (kScenarioTalkGameJam ? 0x84 : 0x7c));
SHENMUE_SCNT_CHECK(offsetof(ScenarioFreeTalkCharacter, localState) + offsetof(FreeTalkLocalState, alternateRoot) == (kScenarioTalkGameJam ? 0x88 : 0x80));
SHENMUE_SCNT_CHECK(offsetof(ScenarioFreeTalkCharacter, localState) + offsetof(FreeTalkLocalState, requestedRoot) == (kScenarioTalkGameJam ? 0x8c : 0x84));

extern FreeTalkRegistration *g_freeTalkRegistrations, *g_freeTalkFreeRegistrations;
extern shen_name g_freeTalkVisibleCharacters[8];
extern std::int32_t g_freeTalkVisibleCharacterCount;
extern ScenarioFreeTalkCharacter g_residentFreeTalkCharacters[16];
extern FreeTalkCharacterState g_savedFreeTalkStates[kSavedFreeTalkStateCount];
void ExpandFreeTalkRecord(const std::byte *source, ScenarioFreeTalkCharacter *record);
bool AttachScenarioFreeTalkCharacter(Character *character, const std::byte *source);
struct ScenarioEventContextPrefix {
    HLib::Task * SHENMUE_DC_PTR32 scenarioTask;
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    std::uint32_t flags;
#else
    union {
        std::uint32_t flags;
        struct {
            std::uint32_t retained0 : 14, authorControl : 1, retained15 : 17;
        } flagBits;
    };
#endif
    std::byte retained08[0x10];
    shen_name activeCharacter;
    union {
        std::byte retained1c[8];
        std::uint32_t previousCharacter;
    };
    Character * SHENMUE_DC_PTR32 freeTalkCharacter;
    const std::byte * SHENMUE_DC_PTR32 freeTalkData;
    PadControlEntry * SHENMUE_DC_PTR32 padControlData, * SHENMUE_DC_PTR32 inputState;
    std::int32_t residentCharacterCount;
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    shen_name pendingFaceCharacter;
#endif
};
SHENMUE_SCNT_CHECK(sizeof(ScenarioEventContextPrefix) == (kScenarioTalkGameJam ? 0x38 : 0x3c));
SHENMUE_SCNT_CHECK(offsetof(ScenarioEventContextPrefix, scenarioTask) == 0);
SHENMUE_SCNT_CHECK(offsetof(ScenarioEventContextPrefix, flags) == 4);
SHENMUE_SCNT_CHECK(offsetof(ScenarioEventContextPrefix, freeTalkCharacter) == 0x24);
SHENMUE_SCNT_CHECK(offsetof(ScenarioEventContextPrefix, freeTalkData) == 0x28);
SHENMUE_SCNT_CHECK(offsetof(ScenarioEventContextPrefix, activeCharacter) == 0x18);
SHENMUE_SCNT_CHECK(offsetof(ScenarioEventContextPrefix, padControlData) == 0x2c);
SHENMUE_SCNT_CHECK(offsetof(ScenarioEventContextPrefix, inputState) == 0x30);
SHENMUE_SCNT_CHECK(offsetof(ScenarioEventContextPrefix, residentCharacterCount) == 0x34);
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
SHENMUE_SCNT_CHECK(offsetof(ScenarioEventContextPrefix, pendingFaceCharacter) == 0x38);
#endif
extern ScenarioEventContextPrefix *g_scenarioEventContext;
extern std::int32_t g_scenarioSubtitleHoldFrames;
ScenarioFreeTalkCharacter *FindScenarioFreeTalkCharacter(shen_name character);
void SetScenarioTalkCompletedCount(ScenarioFreeTalkCharacter *character, std::int32_t count);
void SetScenarioTalkActivationCount(ScenarioFreeTalkCharacter *character, std::int32_t count);
void FreeTalkCharacterUpdateNullsub(Character *character, void *payload);
void FreeTalkCharacterCleanup(Character *character, void *payload);
void AllocateScenarioFreeTalkCharacter(Character *character);
bool IsScenarioCharacterForcedVisible(shen_name character);

#if SHENMUE_IS_DC && SHENMUE_IS_S2
SHENMUE_SCNT_CONSTANT std::size_t kFreeTalkRegistrationCount = 64;
void InitializeFreeTalkRegistrations();
void PauseScenarioLineClock(std::int32_t paused);
void scenUpdateFreeTalkInteraction();
void scenUpdateCandidateAvailability();
void scenActivateCandidate(FreeTalkRegistration *candidate);
FreeTalkRegistration *srchEvaluateSearchTarget();
bool IsScenarioActiveRecordIdle();
bool CanActivateScenarioCandidate();
void EndScenarioConversation();
void scenExecuteRecord(ScenarioFreeTalkCharacter *record);
#endif

} // namespace s2
} // namespace shenmue

#undef SHENMUE_SCNT_CONSTANT
#undef SHENMUE_SCNT_JOIN_
#undef SHENMUE_SCNT_JOIN
#undef SHENMUE_SCNT_CHECK

#endif
