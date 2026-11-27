#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/event_queued_dc.h"
#include "s2/areas/area_entities.hpp"
#include "s2/areas/area_gambling.hpp"
static Vector3i modelRotation = {0, 3640, 0};
static int entranceMirror, sideMirror, mirrorReserved;
void AreaCleanup(int night);
void WN00LoadAudio(int night);
void WN00MainLoop(void *taskData);
void WN00RotateModels(void);
void ToggleEntranceMirror(void);
void ToggleMiddleMirror(void);
void ToggleLeftMirror(void);
#else
#include "s2/debug.hpp"
#include "s2/areas/area_wn00.hpp"
#include "s2/areas/area_entities.hpp"
#include "s2/areas/area_gambling.hpp"
#include "s2/author.hpp"
#include "s2/character.hpp"
#include "s2/door.hpp"
#include "s2/event_runtime.hpp"
#include "s2/hlib.hpp"
#include "s2/lighting.hpp"
#include "s2/map_assets.hpp"
#include "s2/map_control.hpp"
#include "s2/npc_package.hpp"
#endif
#include "s2/events/event_api.h"
#if !defined(SHENMUE_EVENT_OVERLAY)
namespace shenmue::s2::areas {
namespace {
Vector3i modelRotation{};
std::int32_t entranceMirror{}, sideMirror{};
constexpr CharacterMirrorPlane middlePlane{{218.6999969482422f, 104.5f, 170.1999969482422f}, {1.0f, 0.0f, 0.0f}};
constexpr CharacterMirrorPlane entrancePlane{{216.0f, 104.5f, 174.64999389648438f}, {1.0f, 0.0f, 0.0f}};
constexpr CharacterMirrorPlane leftPlane{{218.60000610351562f, 104.5f, 159.89999389648438f}, {0.0f, 0.0f, 1.0f}};
void WN00MainLoop(void *);
void ApplyLighting(std::int32_t);
void ToggleEntranceMirror(std::uint64_t);
void ToggleMiddleMirror(std::uint64_t);
void ToggleLeftMirror(std::uint64_t);
}
void AreaWN00Init() {
    modelRotation = Vector3i{0, 3640, 0};
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void AreaMain(unsigned int startParameters) {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EventDateTime dateTime;
#endif
#else
void AreaWN00Main(std::uint32_t startParameters) {
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.HLib_EnqueueTaskWithoutParameter(WN00MainLoop, 4, 11, SHEN_NAME4('m','a','i','n'));
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.GetCurrentDateTime((DateTime *)&dateTime);
    if ((unsigned char)(dateTime.hour - 19) <= 5)
#else
    if (FTBL.EV_GetShenmueFlag(255))
#endif
        AreaCleanup(1);
    else
        AreaCleanup(0);
#else
    HLib::EnqueueTaskWithoutParameter(WN00MainLoop, 4, 0x0b, 1852399981);
    ApplyLighting(EV_GetShenmueFlag(FLAG_NIGHT_TIME_ENFORCED));
#endif
    SetGamble();
    areaClearAreaEntities();
    entranceMirror = 0;
    sideMirror = 0;
#if defined(SHENMUE_EVENT_OVERLAY)
    mirrorReserved = 0;
#endif
    if (startParameters) {
#if defined(SHENMUE_EVENT_OVERLAY)
        unsigned int author = FTBL.drGetCurrentAuthorId();
        FTBL.DebugLogToFileRemoved("room name is %c%c%c%c - %08X\n", (signed char)author, (signed char)(author >> 8), (signed char)((int)(author << 8) >> 24), (signed char)((int)author >> 24), author);
        switch (author) {
        case SHEN_NAME4('W','N','T','0'):
            ToggleEntranceMirror();
            break;
        case SHEN_NAME4('W','N','X','M'):
            ToggleMiddleMirror();
            break;
        case SHEN_NAME4('W','N','X','L'):
            ToggleLeftMirror();
            break;
        }
#else
        switch (GetCurrentAuthorId().name) {
        case SHEN_NAME(WNT0):
            ToggleEntranceMirror(0);
            break;
        case SHEN_NAME(WNXL):
            ToggleLeftMirror(0);
            break;
        case SHEN_NAME(WNXM):
            ToggleMiddleMirror(0);
            break;
        }
#endif
    }
    FTBL.SetDoorSubjectCallback(
#if defined(SHENMUE_EVENT_OVERLAY)
        SHEN_NAME4('R','1','2','4')
#else
        SHEN_NAME(R124)
#endif
        , ToggleEntranceMirror);
    FTBL.SetDoorSubjectCallback(
#if defined(SHENMUE_EVENT_OVERLAY)
        SHEN_NAME4('R','1','6','0')
#else
        SHEN_NAME(R160)
#endif
        , ToggleMiddleMirror);
    FTBL.SetDoorSubjectCallback(
#if defined(SHENMUE_EVENT_OVERLAY)
        SHEN_NAME4('R','1','5','8')
#else
        SHEN_NAME(R158)
#endif
        , ToggleLeftMirror);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (FTBL.EV_GetShenmueFlag(0x6f))
        FTBL.EventFunction857(0);
#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
void AreaCleanup(int night) {
#else
namespace {
void ApplyLighting(std::int32_t night) {
#endif
    if (night) {
        FTBL.EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
        FTBL.PushGlobalLightingProgram();
        FTBL.SetupLightConfig();
        FTBL.CheckIsArgEquZero(1, 1);
        FTBL.SetObjectFlagByIndex(3, 0);
        FTBL.SetObjectFlagByIndex(4, 1);
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.DebugLogToFileRemoved("night setup\n");
#endif
    } else {
        FTBL.SetDefaultVS();
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.SetMapModelDataDefaultVertexShader();
#else
        SetMapModelDataDefaultVertexShader();
#endif
        FTBL.ReinitializeLights(1);
        FTBL.SetLightFlagForIndex(0, 2);
        FTBL.SetLightEntryIndex(0, 1);
        FTBL.SetObjectFlagByIndex(3, 1);
        FTBL.SetObjectFlagByIndex(4, 0);
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.DebugLogToFileRemoved("day setup\n");
#endif
    }
#if defined(SHENMUE_EVENT_OVERLAY)
    WN00LoadAudio(night);
#else
    EV_LoadAudio("WN00_000", night ? 1 : 0);
#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
void WN00LoadAudio(int night)
{
    if (night)
        FTBL.EV_LoadAudio("WN00_000", 1);
    else
        FTBL.EV_LoadAudio("WN00_000", 0);
}
#endif

void WN00MainLoop(void *taskData) {
#if defined(SHENMUE_EVENT_OVERLAY)
    WN00RotateModels();
#else
    EV_scenApplyPosOrRotToPartOf(SHEN_NAME(kur0), 152, nullptr, &modelRotation, EventCharacterPartTransformMode::Relative);
    EV_scenApplyPosOrRotToPartOf(SHEN_NAME(kur1), 152, nullptr, &modelRotation, EventCharacterPartTransformMode::Relative);
    EV_scenApplyPosOrRotToPartOf(SHEN_NAME(kur2), 152, nullptr, &modelRotation, EventCharacterPartTransformMode::Relative);
#endif
    if (FTBL.EV_GetShenmueFlag(0x20d)) {
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('s','a','k','1'));
        FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('s','a','k','2'));
#else
        EnableScenarioCharacterDisplay(SHEN_NAME(sak1));
        EnableScenarioCharacterDisplay(SHEN_NAME(sak2));
#endif
    } else {
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('s','a','k','1'));
        FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('s','a','k','2'));
#else
        DisableScenarioCharacterDisplay(SHEN_NAME(sak1));
        DisableScenarioCharacterDisplay(SHEN_NAME(sak2));
#endif
    }
}

#if defined(SHENMUE_EVENT_OVERLAY)
void WN00RotateModels(void)
{
    FTBL.scenApplyPosOrRotToChildId(SHEN_NAME4('k','u','r','0'), 152, 0, &modelRotation, 1);
    FTBL.scenApplyPosOrRotToChildId(SHEN_NAME4('k','u','r','1'), 152, 0, &modelRotation, 1);
    FTBL.scenApplyPosOrRotToChildId(SHEN_NAME4('k','u','r','2'), 152, 0, &modelRotation, 1);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void ToggleEntranceMirror(void)
{
    CharacterMirrorPlane plane = {{216.0f,104.5f,174.65f}, {1,0,0}};
    Vector3i rotation = {0, 0, 0};
    if (!entranceMirror) {
        FTBL.DebugLogToFileRemoved("mirror WNT0 ON\n");
        FTBL.SetCharacterMirrorPlane(&plane, &rotation);
        FTBL.EV_SetMapModelAlternateTraversalEnabled(1, 5);
        entranceMirror = 1;
    } else {
        FTBL.DebugLogToFileRemoved("mirror WNT0 OFF\n");
        FTBL.SetCharacterMirrorPlane(0, &rotation);
        FTBL.EV_SetMapModelAlternateTraversalEnabled(0, 5);
        entranceMirror = 0;
    }
}

void ToggleMiddleMirror(void)
{
    CharacterMirrorPlane plane = {{218.7f,104.5f,170.2f}, {1,0,0}};
    Vector3i rotation = {0, 0, 0};
    if (!sideMirror) {
        FTBL.DebugLogToFileRemoved("mirror WNXM ON\n");
        FTBL.SetCharacterMirrorPlane(&plane, &rotation);
        FTBL.EV_SetMapModelAlternateTraversalEnabled(1, 5);
        sideMirror = 1;
    } else {
        FTBL.DebugLogToFileRemoved("mirror WNXM OFF\n");
        FTBL.SetCharacterMirrorPlane(0, &rotation);
        FTBL.EV_SetMapModelAlternateTraversalEnabled(0, 5);
        sideMirror = 0;
    }
}

void ToggleLeftMirror(void)
{
    CharacterMirrorPlane plane = {{218.6f,104.5f,159.9f}, {0,0,1}};
    Vector3i rotation = {0, 0, 0};
    if (!sideMirror) {
        FTBL.DebugLogToFileRemoved("mirror WNXL ON\n");
        FTBL.SetCharacterMirrorPlane(&plane, &rotation);
        FTBL.EV_SetMapModelAlternateTraversalEnabled(1, 5);
        sideMirror = 1;
    } else {
        FTBL.DebugLogToFileRemoved("mirror WNXL OFF\n");
        FTBL.SetCharacterMirrorPlane(0, &rotation);
        FTBL.EV_SetMapModelAlternateTraversalEnabled(0, 5);
        sideMirror = 0;
    }
}

#else
void ToggleEntranceMirror(std::uint64_t) {
    const Vector3i rotation{};
    if (entranceMirror) {
        SetCharacterMirrorPlane(nullptr, &rotation);
        SetMapModelAlternateTraversalEnabled(0, 5);
        entranceMirror = 0;
    } else {
        SetCharacterMirrorPlane(&entrancePlane, &rotation);
        SetMapModelAlternateTraversalEnabled(1, 5);
        entranceMirror = 1;
    }
}
void ToggleMiddleMirror(std::uint64_t) {
    const Vector3i rotation{};
    if (sideMirror) {
        SetCharacterMirrorPlane(nullptr, &rotation);
        SetMapModelAlternateTraversalEnabled(0, 5);
        sideMirror = 0;
    } else {
        SetCharacterMirrorPlane(&middlePlane, &rotation);
        SetMapModelAlternateTraversalEnabled(1, 5);
        sideMirror = 1;
    }
}
void ToggleLeftMirror(std::uint64_t) {
    const Vector3i rotation{};
    if (sideMirror) {
        SetCharacterMirrorPlane(nullptr, &rotation);
        SetMapModelAlternateTraversalEnabled(0, 5);
        sideMirror = 0;
    } else {
        SetCharacterMirrorPlane(&leftPlane, &rotation);
        SetMapModelAlternateTraversalEnabled(1, 5);
        sideMirror = 1;
    }
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace
void AreaWN00Cleanup(std::int32_t night, std::uint32_t) {
    ApplyLighting(night);
}
const GameplayAreaDefinition areaWN00GameplayDefinition{SHEN_NAME(WN00), 0, AreaWN00Init, AreaWN00Main, AreaWN00Cleanup};
} // namespace shenmue::s2::areas

#endif
