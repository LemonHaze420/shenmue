#if !defined(__cplusplus) && !defined(SHENMUE_S1_WALK3D_DC_HPP)
#define SHENMUE_S1_WALK3D_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/char_dc.h"
#include "s1/task/char_navigation_dc.h"

enum { kWalk3DScriptCommandBase = 0x57334400U };
typedef void (*Walk3DScriptHandler)(ScenarioContext *context, const uint32_t *parameters);
void W3DW_ScriptSetupPath(ScenarioContext *context, const uint32_t *parameters);
void W3DW_ScriptActivate(ScenarioContext *context, const uint32_t *parameters);
void W3DW_ScriptGetState(ScenarioContext *context, const uint32_t *parameters);
void W3DW_ScriptEditPathPoint(ScenarioContext *context, const uint32_t *parameters);
void W3DW_ScriptDisable(ScenarioContext *context, const uint32_t *parameters);
void W3DW_ScriptEnable(ScenarioContext *context, const uint32_t *parameters);
void W3DW_ScriptResetSegment(ScenarioContext *context, const uint32_t *parameters);
extern const Walk3DScriptHandler kWalk3DScriptHandlers[7];

void W3DW_Callback(Character *character, void *payload);
Walk3DWork *W3DW_GetWork(Character *character);

#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_S1 || SHENMUE_IS_DEMO)
typedef struct {
    unsigned enabled : 1;
    unsigned fromCurrentPosition : 1;
    unsigned selfScheduled : 1;
    unsigned keepYaw : 1;
    unsigned keepPitch : 1;
    unsigned disabled : 1;
    unsigned finished : 1;
    unsigned newSegment : 1;
    unsigned snapPosition : 1;
    unsigned phase : 3;
    unsigned : 20;
} Walk3DControlFlags;
#endif

#endif
