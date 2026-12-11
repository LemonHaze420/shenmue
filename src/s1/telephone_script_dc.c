#include "shenmue_dc.h"
#include "s1/telephone_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/scen/scen_dc.h"
#include "s1/ui_dc.h"
#if SHENMUE_IS_S1
#include "s1/task/scen/retail_dc.h"
#include "s1/player_control_dc.h"
#include "s1/ui_state_retail_dc.h"
#endif
#include <string.h>

void TELM_SetTargetTaskAndMode(TelephoneWork *work, uint32_t ownerId, uint32_t targetId, int32_t mode) {
    Character *const owner = SCEN_FindCharacterByFunctionId(work->scriptContext, ownerId);
    Character *const target = SCEN_FindCharacterByFunctionId(work->scriptContext, targetId);
    TelephoneWork *const phone = ((TelephoneWork *)(GetHeapMemoryForMODL(owner, SHEN_NAME_VALUE(COMPONENT_TELM))));
    phone->currentPeerNode = target;
    phone->currentPeerMode = mode;
}

void TELM_ClearTargetTask(TelephoneWork *work, uint32_t ownerId) {
    Character *const owner = SCEN_FindCharacterByFunctionId(work->scriptContext, ownerId);
    TelephoneWork *const phone = ((TelephoneWork *)(GetHeapMemoryForMODL(owner, SHEN_NAME_VALUE(COMPONENT_TELM))));
    phone->currentPeerNode = nullptr;
    phone->currentPeerMode = -1;
}

void Script_TELMUtils(ScenarioContext *context, void *parameters) {
    const TelephoneScriptParameters *const args = ((const TelephoneScriptParameters *)(parameters));
    Character *const character = SCEN_FindCharacterByFunctionId(context, args->owner);
    TelephoneWork *const work = ((TelephoneWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_TELM))));
    work->ownerTaskData = character;
    work->scriptContext = context;
    switch (args->command) {
    case 0:
        TELM_SetTargetTaskAndMode(work, args->owner, ((uint32_t)(args->argument)), args->mode);
        break;
    case 1:
        TELM_ClearTargetTask(work, args->owner);
        break;
    case 2:
        TELM_LoadHandMotionAndSetup(work, args->owner);
        break;
    case 3:
        TELM_Cleanup(work);
        break;
    case 4:
        context->stack->accumulator = ((uint32_t)(work->active));
        break;
    case 5:
        context->stack->accumulator = ((uint32_t)(TELM_AddPhoneBookEntry(work, ((const char *)(args->argument)))));
        break;
    case 6:
        TELM_ClearPhoneBook(work);
        break;
    case 7:
        work->active = -1;
        break;
    case 8:
        context->stack->accumulator = work->motionFlag0Enabled ? 0xffffffffU : 0U;
        work->motionFlag0Enabled = args->argument;
        CHAR_SetMotionFlags(work->ownerNode, 0, args->argument);
        CHAR_SetMotionFlags(work->cameraNode, 0, work->motionFlag0Enabled);
        break;
    case 9:
        context->stack->accumulator = work->internalFlag8 ? 0xffffffffU : 0U;
        work->internalFlag8 = args->argument;
        break;
    case 10:
        work->active = -1;
        work->state = 21;
        break;
    case 11:
        work->customReceiverOffset = *((const Vector3 *)(args->argument));
        break;
    case 12:
        work->customReceiverRotation = *((const Vector3i *)(args->argument));
        break;
    case 13:
        work->customReceiverPoseEnabled = 1;
        break;
    case 14:
        work->helpTokenId = args->argument;
        UI_SetDefaultHelp(((int8_t)(args->argument)), 0);
        break;
#if SHENMUE_IS_S1
    case 15:
        ShouldRun();
        work->savedCpctAnimState = ryoGetRequestedMode();
        ryoRequestNewMode(0x10002);
        break;
    case 16:
        ryoRequestNewMode(work->savedCpctAnimState);
        ShouldRun();
        break;
    case 17:
        if (ryoGetRequestedMode() != 0x10002)
            ryoRequestNewMode(0x10002);
        break;
#endif
    }
}

#endif
