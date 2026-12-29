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

#if !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1
#include "s1/telephone_targets_dc.inc"
#endif

void Script_TELMUtils(ScenarioContext *context, void *parameters) {
    const TelephoneScriptParameters *const args = ((const TelephoneScriptParameters *)(parameters));
    const uint32_t *const owner = &args->owner;
    Character *const character = SCEN_FindCharacterByFunctionId(context, *owner);
    register TelephoneWork *work = ((TelephoneWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_TELM))));
    const int32_t *const argument = &args->argument;
    work->ownerTaskData = character;
    work->scriptContext = context;
    switch (args->command) {
    case 0:
        TELM_SetTargetTaskAndMode(work, *owner, ((uint32_t)(*argument)), args->mode);
        return;
    case 1:
        TELM_ClearTargetTask(work, *owner);
        return;
    case 2:
        TELM_LoadHandMotionAndSetup(work, *owner);
        return;
    case 3:
        TELM_Cleanup(work);
        return;
    case 4:
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(work->active)));
        return;
    case 5:
        SCEN_WriteAccumulatorWord(context, ((uint32_t)(TELM_AddPhoneBookEntry(work, ((const char *)(*argument))))));
        return;
    case 6:
        TELM_ClearPhoneBook(work);
        return;
    case 7:
        work->active = -1;
        return;
    case 8:
        SCEN_WriteAccumulatorBoolean(context, work->motionFlag0Enabled);
        work->motionFlag0Enabled = *argument;
        CHAR_SetMotionFlags(work->ownerNode, 0, *argument);
        CHAR_SetMotionFlags(work->cameraNode, 0, work->motionFlag0Enabled);
        return;
    case 9:
        SCEN_WriteAccumulatorBoolean(context, work->internalFlag8);
        work->internalFlag8 = *argument;
        return;
    case 10:
        work->active = -1;
        work->state = 21;
        return;
    case 11:
#if defined(SHENMUE_S1_SHC)
        work->customReceiverOffset.x = ((const Vector3 *)(*argument))->x;
        work->customReceiverOffset.y = ((const Vector3 *)(*argument))->y;
        work->customReceiverOffset.z = ((const Vector3 *)(*argument))->z;
#else
        work->customReceiverOffset = *((const Vector3 *)(*argument));
#endif
        return;
    case 12:
#if defined(SHENMUE_S1_SHC)
        work->customReceiverRotation.x = ((const Vector3i *)(*argument))->x;
        work->customReceiverRotation.y = ((const Vector3i *)(*argument))->y;
        work->customReceiverRotation.z = ((const Vector3i *)(*argument))->z;
#else
        work->customReceiverRotation = *((const Vector3i *)(*argument));
#endif
        return;
    case 13:
        work->customReceiverPoseEnabled = 1;
        return;
    case 14:
        work->helpTokenId = *argument;
        UI_SetDefaultHelp(((int8_t)(*argument)), 0);
        return;
#if SHENMUE_IS_S1
    case 15:
        ShouldRun();
        work->savedCpctAnimState = ryoGetRequestedMode();
        ryoRequestNewMode(0x10002);
        return;
    case 16:
        ryoRequestNewMode(work->savedCpctAnimState);
        ShouldRun();
        return;
    case 17:
        if (ryoGetRequestedMode() != 0x10002)
            ryoRequestNewMode(0x10002);
        return;
#endif
    }
}

#endif
