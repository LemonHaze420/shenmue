#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/debug.hpp"
#include "s2/field_collision.hpp"
#include "s2/areas/area_ws00.hpp"
#include "s2/areas/area_entities.hpp"
#include "s2/areas/area_gambling.hpp"
#include "s2/event_runtime.hpp"
#include "s2/lighting.hpp"
#include "s2/map_assets.hpp"
#include "s2/map_control.hpp"
#include "s2/pati.hpp"
namespace shenmue::s2::areas {
namespace {
void ApplyLighting(std::int32_t night) {
    if (night) {
        EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
        PushGlobalLightingProgram();
        CheckIsArgEquZero(1);
        EV_SetObjectFlagByIndex(11, 1);
    } else {
        EV_ReinitLights(1);
        EV_SetLightFlagForIndex(0, 2);
        EV_SetIndexForLightEntry(0, 1);
        EV_SetObjectFlagByIndex(11, 0);
    }
    EV_LoadAudio("WS00_000", night ? 1 : 0);
}
} // namespace
void AreaWS00Init() {
}
#else
#include "s2/areas/area_ws00.hpp"
#include "s2/event_queued_dc.h"
#include "s2/areas/area_entities.hpp"
#include "s2/areas/area_gambling.hpp"
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void AreaMain(unsigned int parameters) {
    if (FTBL.EV_GetShenmueFlag(255))
        AreaCleanup(1);
    else
        AreaCleanup(0);
#else
void AreaWS00Main(std::uint32_t) {
    ApplyLighting(EV_GetShenmueFlag(FLAG_NIGHT_TIME_ENFORCED));
#endif
    SetGamble();
    InitPati();
    areaClearAreaEntities();
#if defined(SHENMUE_EVENT_OVERLAY)
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.DebugLogToFileRemoved("\n** Cancel MAP EVENT No.76 **\n\n");
    FTBL.SetCharacterMapEventRegionEnabled(SHEN_NAME4('R', 'Y', 'O', '_'), 76, 0);
#else
    if (FTBL.EV_GetShenmueFlag(0x4a8)) {
        FTBL.SetCharacterMapEventRegionEnabled(SHEN_NAME4('R', 'Y', 'O', '_'), 76, 1);
        FTBL.ToggleFlagOnFieldEntity(SHEN_NAME4('b', 'r', 'd', 'X'), 0);
        FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('b', 'r', 'd', 'X'));
    } else {
        FTBL.SetCharacterMapEventRegionEnabled(SHEN_NAME4('R', 'Y', 'O', '_'), 76, 0);
        FTBL.ToggleFlagOnFieldEntity(SHEN_NAME4('b', 'r', 'd', 'X'), 1);
        FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('b', 'r', 'd', 'X'));
    }
    {
        const Vector3 originTemplate = {95.21690368652344f, 98.19999694824219f, 130.5460968017578f};
        const Vector3i rotationTemplate = {0, 24576, 0};
        const Vector3 positionTemplate = {1.2300000190734863f, 3.2300000190734863f, 0.0f};
        Vector3 origin, position;
        Vector3i rotation;
        position = positionTemplate;
        origin = originTemplate;
        rotation = rotationTemplate;
        FTBL.ApplyScenarioTranslationAndRotation(&origin, &rotation, &position);
        rotation = rotationTemplate;
        if (!FTBL.EV_GetPlayerFlag(11, 29))
            rotation.z = (rotation.z + 1092) & 0xffff;
        FTBL.EV_AT_SetPos(SHEN_NAME4('b', 'r', 'd', '_'), 0x78000000, &position);
        FTBL.EV_AT_SetAngY_0(SHEN_NAME4('b', 'r', 'd', '_'), 0x78000000, &rotation, 0);
        FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('b', 'r', 'd', '_'));
    }
#endif
#else
    constexpr shen_name board{SHEN_NAME(brdX)};
    if (EV_GetShenmueFlag(0x4a8)) {
        SetCharacterMapEventRegionEnabled(SHEN_NAME(RYO_), 76, 1);
        ToggleFlagOnFieldEntity(board, 0);
        DisableScenarioCharacterDisplay(board);
    } else {
        SetCharacterMapEventRegionEnabled(SHEN_NAME(RYO_), 76, 0);
        ToggleFlagOnFieldEntity(board, 1);
        EnableScenarioCharacterDisplay(board);
    }
    const Vector3 origin{95.21690368652344f, 98.19999694824219f, 130.5460968017578f};
    Vector3i rotation{0, 24576, 0};
    Vector3 position{1.2300000190734863f, 3.2300000190734863f, 0.0f};
    scenApplyTransRot(&origin, &rotation, &position);
    if (!EV_GetPlayerFlag(PlayerFlagReadMode::Internal, 29))
        rotation.z = 1092;
    constexpr shen_name placedBoard{SHEN_NAME(brd_)};
    EV_AT_SetPos(placedBoard, EventTransformFlags::World | EventTransformFlags::AllAxes, position);
    EV_AT_SetAngY(placedBoard, EventTransformFlags::World | EventTransformFlags::AllAxes, rotation, nullptr);
    EnableScenarioCharacterDisplay(placedBoard);
    SetMainMapMinimumModelHeight(100.0f);
    SetMainMapProjectedShadowDepth(30.0f);
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void AreaCleanup(int night) {
    if (night) {
        FTBL.EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
        FTBL.PushGlobalLightingProgram();
        FTBL.CheckIsArgEquZero(1, 1);
        FTBL.SetObjectFlagByIndex(11, 1);
    } else {
        FTBL.ReinitializeLights(1);
        FTBL.SetLightFlagForIndex(0, 2);
        FTBL.SetLightEntryIndex(0, 1);
        FTBL.SetObjectFlagByIndex(11, 0);
    }
    WS00LoadAudio(night);
}
void WS00LoadAudio(int night) {
    if (night)
        FTBL.EV_LoadAudio("WS00_000", 1);
    else
        FTBL.EV_LoadAudio("WS00_000", 0);
}
#else
void AreaWS00Cleanup(std::int32_t night, std::uint32_t) {
    ApplyLighting(night);
}
const GameplayAreaDefinition areaWS00GameplayDefinition{SHEN_NAME(WS00), 0, AreaWS00Init, AreaWS00Main, AreaWS00Cleanup};
} // namespace shenmue::s2::areas
#endif
