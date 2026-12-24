#if !defined(__cplusplus) && !defined(SHENMUE_S1_GAME_UTILS_HPP)
#define SHENMUE_S1_GAME_UTILS_HPP
#include "shenmue_dc.h"

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

enum SHEN_ENUM_CLASS GameUtilsCommand SHEN_ENUM_BASE(uint32_t) {
    CommitStagedEntries = 0,
    StageNodeData = 1,
    ConfigureNumericDisplay = 2,
    StageNumericDisplayValue = 3
};

struct GameUtilsStageNodeArgs {
    uint32_t nodeId;
    uint32_t positionOffset;
    float scale;
    uint32_t basisOffset;
};

struct GameUtilsConfigureNumericDisplayArgs {
    uint32_t baseNodeId;
    uint32_t digitStepOffset;
    uint32_t maxValue;
    uint32_t decimalShift;
};

struct GameUtilsStageNumericDisplayValueArgs {
    uint32_t value;
    uint32_t digitOriginOffset;
    float scale;
    uint32_t basisOffset;
};

union ScriptGameUtilsArgs {
    GameUtilsStageNodeArgs stageNode;
    GameUtilsConfigureNumericDisplayArgs configureNumericDisplay;
    GameUtilsStageNumericDisplayValueArgs stageNumericDisplayValue;
};

struct ScriptGameUtilsParams {
    uint32_t ownerTaskId;
    GameUtilsCommand command;
    ScriptGameUtilsArgs args;
};


struct GameUtilsTitlIndicatorState {
    int32_t left;
    int32_t center;
    int32_t right;
};

enum SHEN_ENUM_CLASS QteMinigameIndicator SHEN_ENUM_BASE(uint8_t) {
    ExciteA = 0,
    ExciteB,
    ExciteX,
    ExciteY,
    ExciteLeft,
    ExciteUp,
    ExciteDown,
    ExciteRight,
    TitleA,
    TitleB,
    TitleX,
    Count
};

static const char *const kQteMinigameIndicatorObjectNames[Count] = {
    "QTEMinigame::Panel_Excite_A",
    "QTEMinigame::Panel_Excite_B", "QTEMinigame::Panel_Excite_X", "QTEMinigame::Panel_Excite_Y", "QTEMinigame::Panel_Excite_PL", "QTEMinigame::Panel_Excite_PU",
    "QTEMinigame::Panel_Excite_PD", "QTEMinigame::Panel_Excite_PR", "QTEMinigame::Panel_Title_A", "QTEMinigame::Panel_Title_B", "QTEMinigame::Panel_Title_X"};

enum { kQteMinigameUiElement = 0x44 };

extern UIWindow *g_qteMinigameIndicatorWindows[Count];

extern Mt5RuntimeNode *g_qteMinigameIndicatorModel;
extern GameUtilsTitlIndicatorState g_gameUtilsTitlIndicatorEnabled;
extern GameUtilsTitlIndicatorState *g_gameUtilsTitlIndicatorEnabledPtr;

void GameUtils_UpdateTitlIndicators();
void GameUtils_ClearTitlIndicators();
void Script_GameUtils(ScenarioContext *context, void *rawParams);

#endif
