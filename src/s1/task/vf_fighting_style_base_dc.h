#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_VF_FIGHTING_STYLE_HPP)
#define SHENMUE_S1_TASK_VF_FIGHTING_STYLE_HPP
#include "shenmue_dc.h"
#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

enum SHEN_ENUM_CLASS FightCommandOpcode SHEN_ENUM_BASE(uint32_t) {
    SelectAltA = 3,
    SelectAltB = 4,
    SelectContinue = 5,
    End = 6,
    InputMask = 7,
    Window = 8,
    BlendSpeedA = 13,
    BlendSpeedB = 14,
    ForceEnd = 15
};

#pragma pack(push, 1)
struct VFFightScriptParameters {
    uint32_t reserved00;
    int32_t ryoCharacterId;
    int32_t opponentCharacterId;
    uint16_t ryoCommandId;
    uint16_t reserved0e;
    uint16_t opponentCommandId;
    uint16_t reserved12;
    uint32_t resultOffset;
};

struct VFFightScriptResult {
    uint8_t phase;
    uint8_t commandState;
    uint8_t resultCode;
    int8_t inputIndex;
    uint8_t reserved04;
    uint8_t classificationLength;
    uint8_t classificationReferenceCount;
    uint8_t frameCounter;
    uint32_t classificationMask;
};
#pragma pack(pop)



struct FightCommandRow {
    FightCommandOpcode opcode SHEN_DEFAULT({});
    uint32_t argument SHEN_DEFAULT({});
};

#if !(SHENMUE_IS_DC && SHENMUE_IS_DEMO)
struct FightCommandProgram {
    SHEN_ARRAY(FightCommandRow, 10, rows) SHEN_DEFAULT(SHEN_ZERO);
    uint8_t count SHEN_DEFAULT({});
    uint8_t stageId SHEN_DEFAULT({});
    uint8_t battleId SHEN_DEFAULT({});
};

extern const FightCommandProgram kDummyFightCommand;

extern const FightCommandProgram kFightCommandPrograms[17];

#endif

struct FightInputHistoryRow {
    uint16_t held SHEN_DEFAULT({});
    uint16_t triggered SHEN_DEFAULT({});
    uint16_t reserved04 SHEN_DEFAULT({});
    uint16_t reserved06 SHEN_DEFAULT({});
};

struct FightCommandMatcher {
    int16_t commandId SHEN_DEFAULT({});
    uint8_t matchedOrDisabled SHEN_DEFAULT({});
    uint8_t bootstrapMaskHigh SHEN_DEFAULT({});
    int8_t initCountdown SHEN_DEFAULT({});
    uint8_t retryCountdown SHEN_DEFAULT({});
    uint8_t inputWindowLength SHEN_DEFAULT({});
    int8_t inputWindowEnd SHEN_DEFAULT({});
    uint8_t resultKind SHEN_DEFAULT({});
    uint8_t matcherPhase SHEN_DEFAULT({});
    uint8_t resultCode SHEN_DEFAULT({});
    uint8_t classifyCode SHEN_DEFAULT({});
    uint32_t classifyMask SHEN_DEFAULT({});
    uint8_t classifyLength SHEN_DEFAULT({});
    uint8_t classifyReferenceCount SHEN_DEFAULT({});
    uint8_t programInputIndex SHEN_DEFAULT({});
    uint8_t ended SHEN_DEFAULT({});
    uint8_t inputOpcodeCount SHEN_DEFAULT({});
    uint8_t pc SHEN_DEFAULT({});
    uint8_t historyCursor SHEN_DEFAULT({});
    uint8_t hasDirectionHistory SHEN_DEFAULT({});
    uint32_t pendingInput SHEN_DEFAULT({});
    uint32_t previousInput SHEN_DEFAULT({});
#if !(SHENMUE_IS_DC && SHENMUE_IS_DEMO)
    uint32_t savedInput SHEN_DEFAULT({});
#endif
    uint16_t lastDirection SHEN_DEFAULT({});
    uint16_t pad26 SHEN_DEFAULT({});
    uint32_t selectedAnimation SHEN_DEFAULT({});
    int8_t matchedInputCount SHEN_DEFAULT({});
    uint8_t pad2d[3] SHEN_DEFAULT(SHEN_ZERO);
};

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO






#else






#endif

struct FightCommandClassification {
    uint8_t code SHEN_DEFAULT({});
    uint32_t mask SHEN_DEFAULT({});
    uint8_t length SHEN_DEFAULT({});
    uint8_t referenceCount SHEN_DEFAULT({});
};

struct VFAnimDecisionBits {
    uint8_t one;
    uint8_t two;
    uint8_t three;
    uint8_t four;
    uint8_t extra;
    uint8_t mirror;
};


bool ShouldMirrorFightingStyleInput();
uint32_t PackFightingStyleInput(int16_t input);
uint8_t FightDirectionOrdinal(int16_t input);
uint32_t AccumulateFightInput(FightCommandMatcher *matcher, const FightInputHistoryRow *row, uint32_t required);
uint8_t ClassifyButtonMask(uint32_t mask, uint8_t base);

#endif
