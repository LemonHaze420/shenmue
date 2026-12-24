#include "shenmue_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/navigation_dc.h"
#include "s1/player_control_dc.h"
#include "s1/motion_dc.h"

uint32_t ParseControlPointCodeDigits(uint32_t code);

void Script_cpctGetCurrControlMode(ScenarioContext *context, void *unused0) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    uint32_t mode = 0;
#if SHENMUE_IS_S1
    if (((uint8_t)(ryoGetControlMode())) == 2)
        mode = navGetForcedControlMode();
#else
    if (((uint8_t)(ryoGetControlMode())) == 2)
        mode = ((uint32_t)(navGetForcedControlMode()));
#endif
    SCEN_WriteAccumulatorWord(context, mode);
#endif
}

void Script_GetCurrentControlPointCode(ScenarioContext *context, void *param) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#if SHENMUE_IS_S1
    const NavNamedPoint *point = navGetForcedControlPoint();
    SCEN_WriteAccumulatorWord(context, point->code);
#else
    SCEN_WriteAccumulatorWord(context, ((uint32_t)(navGetForcedControlPoint()->code)));
#endif
#endif
}

void Script_ParseDigitsForInt(ScenarioContext *context, void *param) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#if SHENMUE_IS_S1
    const NavNamedPoint *point = navGetForcedControlPoint();
    SCEN_WriteAccumulatorWord(context, ParseControlPointCodeDigits(point->code));
#else
    SCEN_WriteAccumulatorWord(context, ((uint32_t)(ParseControlPointCodeDigits(navGetForcedControlPoint()->code))));
#endif
#endif
}

void Script_navSetCurrentPos(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#if SHENMUE_IS_S1
    const NavNamedPoint *point = navGetForcedControlPoint();
    **((Vector3 **)(rawParams)) = point->position;
#else
    *((Vector3 *)(*((const uint32_t *)(rawParams)))) = navGetForcedControlPoint()->position;
#endif
#endif
}

void Script_cpctStateUtils(ScenarioContext *context, void *rawParams) {
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
    const int32_t *const arguments = ((const int32_t *)(rawParams)) + 1;
    switch (*((const uint32_t *)(rawParams))) {
    case 0:
        navSetMovementEnabled(*arguments);
        break;
    case 1:
        ryoSetStateFlags(*arguments);
        break;
#if SHENMUE_IS_S1
    case 2:
        g_playerMotion->walkBlendAnimId = ((uint16_t)(*arguments));
        break;
#else
    case 2:
        g_playerMotion->walkBlendAnimationId = ((uint16_t)(*arguments));
        break;
#endif
    case 3:
        ryoSetScriptState(*arguments);
        break;
    }
#endif
}
