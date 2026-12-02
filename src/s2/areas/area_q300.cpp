#include "s2/areas/area_q300.hpp"
#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/area_gambling.hpp"
#include "s2/areas/common/et_pati.h"
#include "s2/areas/area_entities.hpp"
static int initializing;
void SetBike(void);
void LoadQ300Sound(int night);
void Q300SpringLoop(void *data);
#else
#include "s2/character.hpp"
#include "s2/debug.hpp"
#include "s2/field_collision.hpp"
#include "s2/sound_program.hpp"
#include "s2/areas/area_entities.hpp"
#include "s2/areas/area_gambling.hpp"
#include "s2/event_runtime.hpp"
#include "s2/hlib.hpp"
#include "s2/lighting.hpp"
#include "s2/map_control.hpp"
#include "s2/pati.hpp"
#include "s2/world_render.hpp"
namespace shenmue::s2::areas {
namespace {
std::int32_t initializing{};
void SetBike();
void ApplyLighting(std::int32_t night);
void Q300SpringLoop(void *data);
} // namespace
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void AreaMain(unsigned int parameters)
#else
void AreaQ300Main(std::uint32_t)
#endif
{
    initializing = 1;
#if defined(SHENMUE_EVENT_OVERLAY)
    if (FTBL.EV_GetShenmueFlag(255))
        AreaCleanup(1);
    else
        AreaCleanup(0);
    FTBL.HLib_EnqueueTaskWithoutParameter(Q300SpringLoop, 3, 2, SHEN_NAME4('f', 'n', 't', 'n'));
#else
    ApplyLighting(EV_GetShenmueFlag(FLAG_NIGHT_TIME_ENFORCED));
    HLib::EnqueueTaskWithoutParameter(Q300SpringLoop, 3, 2, static_cast<std::int32_t>(SHEN_NAME(fntn)));
#endif
    InitPati();
    SetGamble();
    areaClearAreaEntities();
    initializing = 0;
}

#if defined(SHENMUE_EVENT_OVERLAY)
void AreaCleanup(int night) {
    if (night) {
        FTBL.EV_lightLoad(SHEN_NAME4('0', '0', '0', '0'));
        FTBL.PushGlobalLightingProgram();
        FTBL.CheckIsArgEquZero(1, 1);
        FTBL.SetObjectFlagByIndex(4, 1);
    } else {
        FTBL.CheckIsArgEquZero(1, 1);
        FTBL.ReinitializeLights(1);
        FTBL.SetLightFlagForIndex(0, 2);
        FTBL.SetLightEntryIndex(0, 1);
        FTBL.SetObjectFlagByIndex(4, 0);
    }
    if (!initializing)
        LoadQ300Sound(night);
    SetBike();
}
void LoadQ300Sound(int night) {
    FTBL.EV_LoadCutsceneFromCurrentScene("Q300");
    if (night) {
        if (!FTBL.EV_GetPlayerFlag(11, 1015))
            FTBL.EV_LoadAudio("Q300_000", 1);
    } else {
        if (!FTBL.EV_GetPlayerFlag(11, 1015))
            FTBL.EV_LoadAudio("Q300_000", 0);
    }
}
#else
namespace {
void ApplyLighting(std::int32_t night) {
    if (night) {
        EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
        PushGlobalLightingProgram();
        CheckIsArgEquZero(1);
    } else {
        CheckIsArgEquZero(1);
        EV_ReinitLights(1);
        EV_SetLightFlagForIndex(0, 2);
        EV_SetIndexForLightEntry(0, 1);
    }
    EV_SetObjectFlagByIndex(4, night ? 1 : 0);
    if (!initializing) {
        EV_LoadCutsceneFromCurrentScene("Q300");
        if (!EV_GetPlayerFlag(PlayerFlagReadMode::Internal, 1015))
            EV_LoadAudio("Q300_000", night ? 1 : 0);
    }
    SetBike();
}
#endif

void Q300SpringLoop(void *data) {
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.nlSetTexanimUV(0.0f, .055f);
    FTBL.RecursiveApplyTexAnimUVs(FTBL.GetMapModelRoot(3));
#else
    SetTextureAnimationUV(0.0f, 0.054999999701976776f);
    ApplyTextureAnimationResource(3);
#endif
}

void SetBike() {
#if defined(SHENMUE_EVENT_OVERLAY)

    if (FTBL.EV_GetShenmueFlag(0x460) || FTBL.EV_GetShenmueFlag(0x3c0)) {
        if (FTBL.DoesScenarioCharacterExist(SHEN_NAME4('b', 'i', 'k', 'e'))) {
            FTBL.EV_EnsureCharacterDraw(SHEN_NAME4('b', 'i', 'k', 'e'));
            FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('b', 'i', 'k', 'e'));
            FTBL.ToggleFlagOnFieldEntity(SHEN_NAME4('b', 'i', 'k', 'e'), 1);
        }
    } else if (FTBL.DoesScenarioCharacterExist(SHEN_NAME4('b', 'i', 'k', 'e'))) {
        FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('b', 'i', 'k', 'e'));
        FTBL.EV_ToggleCharacterFlag(SHEN_NAME4('b', 'i', 'k', 'e'));
        FTBL.ToggleFlagOnFieldEntity(SHEN_NAME4('b', 'i', 'k', 'e'), 0);
    }
#else
    if (EV_GetShenmueFlag(0x460) || EV_GetShenmueFlag(0x3c0)) {
        if (DoesScenarioCharacterExist(CHARACTER_BIKE_NAME)) {
            EnsureScenarioCharacterDraw(CHARACTER_BIKE_NAME);
            EnableScenarioCharacterDisplay(CHARACTER_BIKE_NAME);
            ToggleFlagOnFieldEntity(CHARACTER_BIKE_NAME, 1);
        }
    } else if (DoesScenarioCharacterExist(CHARACTER_BIKE_NAME)) {
        DisableScenarioCharacterDisplay(CHARACTER_BIKE_NAME);
        ToggleScenarioCharacterFlag(CHARACTER_BIKE_NAME);
        ToggleFlagOnFieldEntity(CHARACTER_BIKE_NAME, 0);
    }
#endif
}
#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace
void AreaQ300Init() {
}
void AreaQ300Cleanup(std::int32_t night, std::uint32_t) {
    ApplyLighting(night);
}
const GameplayAreaDefinition areaQ300GameplayDefinition{SHEN_NAME(Q300), 0, AreaQ300Init, AreaQ300Main, AreaQ300Cleanup};
} // namespace shenmue::s2::areas
#endif
