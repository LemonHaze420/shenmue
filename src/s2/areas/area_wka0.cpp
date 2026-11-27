#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/events/event_dc.h"
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#include "s2/event_library_tail_dc.h"
void WKA0MainLoop(void *taskData);
void WKA0PostUpdate(void *taskData);
void WKA0CheckMessages(int *state);
#else
static int initializing;
#endif
void AreaCleanup(int afternoon);
enum { weatherInstruction=15,disableAreaWeatherMask=0x780,disableGlobalLightingMask=12,nightTimeFlag=255 };
#else
#include "s2/areas/area_wka0.hpp"

#include "s2/event_runtime.hpp"
#include "s2/lighting.hpp"
#include "s2/sound_program.hpp"

namespace shenmue::s2::areas {
namespace {

constexpr std::int32_t weatherInstruction = 0x0f;
constexpr std::int32_t disableAreaWeatherMask = 0x780;
constexpr std::int32_t disableGlobalLightingMask = 0x0c;
constexpr std::int32_t nightTimeFlag = 0xff;

std::int32_t initializing{};

} // namespace

// @verified - p
void AreaWKA0Init() {
    initializing = 0;
}

#endif
// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void AreaMain(unsigned int startParameters) {
#else
void AreaWKA0Main(std::uint32_t) {
#endif
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(WKA0MainLoop, 4, 11, 4, TASK_EVNT);
    int *state = (int *)FTBL.HLib_GetTaskParameter(task);
    *state = 0;
#else
    initializing = 1;
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.EV_SetWeatherInstruction(weatherInstruction, 0);
    if (FTBL.EV_GetShenmueFlag(nightTimeFlag) != 0) {
#else
    EV_SetWeatherInstruction(weatherInstruction, 0);
    if (EV_GetShenmueFlag(nightTimeFlag) != 0) {
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
        AreaCleanup(1);
#else
        AreaWKA0Cleanup(1, 0);
#endif
    } else {
#if defined(SHENMUE_EVENT_OVERLAY)
        AreaCleanup(0);
#else
        AreaWKA0Cleanup(0, 0);
#endif
    }
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    initializing = 0;
#endif
}

// @verified - p
#if defined(SHENMUE_EVENT_OVERLAY)
void AreaCleanup(int afternoon) {
#else
void AreaWKA0Cleanup(std::int32_t, std::uint32_t) {
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.SetMapModelDataDefaultVertexShader();
    FTBL.EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
    FTBL.AssignLightProgram(0);
    FTBL.AssignLightProgram(1);
    FTBL.AssignLightProgram(2);
    FTBL.SetupLightConfig();
    FTBL.EV_SetWeatherInstruction(disableAreaWeatherMask, 0);
    FTBL.EV_SetWeatherInstruction(disableGlobalLightingMask, 0);
    FTBL.AssignLightParams(1, 3);
#else
    EV_SetModelDataDefaultVertexShader();
    EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
    AssignLightProgram(0);
    AssignLightProgram(1);
    AssignLightProgram(2);
    SetupLightConfig();
    EV_SetWeatherInstruction(disableAreaWeatherMask, 0);
    EV_SetWeatherInstruction(disableGlobalLightingMask, 0);
    EV_AssignLightParams(1, 3);
#endif
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (initializing == 0) {
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.EV_LoadCutsceneFromCurrentScene("WKA0");
        FTBL.EV_LoadAudio("WKA0_000", 0);
#else
        EV_LoadCutsceneFromCurrentScene("WKA0");
        EV_LoadAudio("WKA0_000", 0);
#endif
    }
#endif
}

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void WKA0MainLoop(void *taskData)
{
    if (FTBL.ryoNotBusy())
        WKA0PostUpdate(taskData);
}

void WKA0PostUpdate(void *taskData)
{
    WKA0CheckMessages((int *)taskData);
}

void WKA0CheckMessages(int *state)
{
    struct MessageTrigger {
        Vector3 position;
        float radius;
        const char *message;
        int flag;
        short value;
    };
    Vector3 position;
    struct MessageTrigger triggers[1] = {
        {{63.9f, 102.5f, 304.6f}, 3.0f, "住人が桂花の不在をつげる", 34, 0}
    };
    int i;
    int active = 0;
    FTBL.GetCharaPosition(SHEN_NAME4('R', 'Y', 'O', '_'), -1, &position, 0);
    for (i = 0; i < 1; i++) {
        if (FTBL.EV_GetShenmueFlag(triggers[i].flag)) {
            if (FTBL.ComputeAngle(&triggers[i].position, triggers[i].radius, 0, 0x8000, &position) && *state == 0) {
                QueueEventMessage(triggers[i].message, 0, 80);
                FTBL.EV_stepSetFlags(triggers[i].flag, triggers[i].value);
                *state = 1;
            }
            active = 1;
        }
    }
    if (!active)
        *state = 0;
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
const GameplayAreaDefinition areaWKA0GameplayDefinition{
    .areaId = AREA_WKA0,
    .padding04 = 0,
    .init = AreaWKA0Init,
    .main = AreaWKA0Main,
    .cleanup = AreaWKA0Cleanup,
};

} // namespace shenmue::s2::areas

#endif
