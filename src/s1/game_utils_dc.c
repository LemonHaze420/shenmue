#include "s1/game_utils_dc.h"
#include "shenmue_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/game_display_dc.h"

#define GAME_UTILS_COMMAND(name) name
#define GAME_UTILS_VECTOR(offset) ((const Vector3 *)(offset))

void Script_GameUtils(ScenarioContext *context, void *rawParams) {
    const ScriptGameUtilsArgs *args;
    const ScriptGameUtilsParams *const params = ((const ScriptGameUtilsParams *)(rawParams));
    Character *const owner = SCEN_FindCharacterByFunctionId(context, params->ownerTaskId);
    GameDisplayWork *const work = ((GameDisplayWork *)(GetHeapMemoryForMODL(owner, SHEN_NAME_VALUE(COMPONENT_GAME))));
    args = &(params->args);
    switch (params->command) {
    case GAME_UTILS_COMMAND(CommitStagedEntries):
        GAME_Disable(owner);
        break;
    case GAME_UTILS_COMMAND(StageNodeData):
        GAME_StageNode(work, ((int32_t)(args->stageNode.nodeId)), GAME_UTILS_VECTOR(args->stageNode.positionOffset), args->stageNode.scale,
            GAME_UTILS_VECTOR(args->stageNode.basisOffset));
        break;
    case GAME_UTILS_COMMAND(ConfigureNumericDisplay):
        work->baseNode = ((int32_t)(args->configureNumericDisplay.baseNodeId));
        work->digitStep = *GAME_UTILS_VECTOR(args->configureNumericDisplay.digitStepOffset);
        work->maximum = ((int32_t)(args->configureNumericDisplay.maxValue));
        work->decimalShift = ((int32_t)(args->configureNumericDisplay.decimalShift));
        break;
    case GAME_UTILS_COMMAND(StageNumericDisplayValue):
        GAME_StageNumericDisplay(work, args->stageNumericDisplayValue.value, GAME_UTILS_VECTOR(args->stageNumericDisplayValue.digitOriginOffset),
            args->stageNumericDisplayValue.scale, GAME_UTILS_VECTOR(args->stageNumericDisplayValue.basisOffset));
        break;
    default:
        break;
    }
}

