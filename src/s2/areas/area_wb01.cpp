#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/events/event_dc.h"
void AreaCleanup(int afternoon);
void WB01Audio(void);
void WB01Task(void *taskData);
void WB01MainLoop(void);
void WB01ClosingWait(void *taskData);
void WB01ClosingExit(void *taskData);
void WB01Dummy(void);
void InitializeSmoke(void);
void SetWindows(int mode);
#if !defined(SHENMUE_AREA_WB01_WINDOWS)
static unsigned int smokeIds[16];
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
static int fireFrame;
Vector3 smokePositions[16] = {
#else
static int initializing;
static void *closingDialogue = 0;
Vector3 smokePositions[] = {
#endif
#include "wb01_smoke_positions.inc"
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    {336.04730224609375f, 129.49710083007812f, 238.885498046875f},
#endif
};
struct WB01CharacterValue {
    shen_name name;
    float value;
};
struct WB01CharacterValue fieldCharacterValues[] = {
    {SHEN_NAME4('F', 'R', '0', '0'), 2.0f}, {SHEN_NAME4('F', 'R', '0', '1'), 2.0f}, {SHEN_NAME4('F', 'R', '0', '2'), 1.0f},
    {SHEN_NAME4('F', 'R', '0', '3'), 1.0f}, {SHEN_NAME4('F', 'R', '0', '4'), 1.0f}, {SHEN_NAME4('F', 'R', '0', '5'), 1.0f},
    {SHEN_NAME4('F', 'R', '0', '6'), 1.0f}, {SHEN_NAME4('F', 'R', '0', '7'), 1.0f}, {SHEN_NAME4('F', 'R', '0', '8'), 1.0f},
    {SHEN_NAME4('F', 'R', '0', '9'), 1.0f}, {SHEN_NAME4('F', 'R', '0', 'A'), 1.0f}, {SHEN_NAME4('F', 'R', '0', 'B'), 1.0f},
    {SHEN_NAME4('F', 'R', '0', 'C'), 1.0f}, {SHEN_NAME4('F', 'R', '0', 'D'), 1.0f}, {SHEN_NAME4('F', 'R', '0', 'E'), 1.0f},
    {SHEN_NAME4('F', 'R', '0', 'F'), 1.0f}, {SHEN_NAME4('F', 'R', '1', '0'), 1.0f}, {SHEN_NAME4('F', 'R', '1', '1'), 1.0f},
    {SHEN_NAME4('F', 'R', '1', '2'), 1.0f}, {SHEN_NAME4('F', 'R', '1', '3'), 1.0f}, {SHEN_NAME4('F', 'R', '1', '4'), 1.0f},
    {SHEN_NAME4('F', 'R', '1', '5'), 1.0f}, {SHEN_NAME4('F', 'R', '1', '6'), 1.0f}, {SHEN_NAME4('F', 'R', '1', '7'), 1.0f},
    {SHEN_NAME4('F', 'R', '1', '8'), 1.0f}, {SHEN_NAME4('F', 'R', '1', '9'), 1.0f}, {SHEN_NAME4('F', 'R', '1', 'A'), 1.0f},
    {SHEN_NAME4('F', 'R', '1', 'B'), 1.0f}, {SHEN_NAME4('F', 'R', '1', 'C'), 1.0f}, {SHEN_NAME4('F', 'R', '1', 'D'), 1.0f},
    {SHEN_NAME4('F', 'R', '1', 'E'), 1.0f}, {SHEN_NAME4('F', 'R', '1', 'F'), 1.0f}, {SHEN_NAME4('F', 'R', '2', '0'), 1.0f},
    {SHEN_NAME4('F', 'R', '2', '1'), 1.0f}, {SHEN_NAME4('F', 'R', '2', '2'), 1.0f}, {0, 0.0f}};
#endif
#else
#include "s2/areas/area_wb01.hpp"
#include "s2/field_collision.hpp"
#include "s2/character.hpp"
#include "s2/conversation.hpp"
#include "s2/event_runtime.hpp"
#include "s2/hlib.hpp"
#include "s2/lighting.hpp"
#include "s2/map_control.hpp"
#include "s2/map_assets.hpp"
#include "s2/motion_work.hpp"
#include "s2/particle_effects.hpp"
#include "s2/player.hpp"
#include "s2/screen_film.hpp"
#include "s2/search.hpp"
#include "s2/sound_program.hpp"
#include "s2/weather.hpp"
#include <cstddef>
#include <cstdint>
#endif
#include "s2/events/event_api.h"
#if !defined(SHENMUE_EVENT_OVERLAY)
namespace shenmue::s2::areas {
namespace {
constexpr shen_name ryo{SHEN_NAME(RYO_)};
std::uint32_t smokeIds[16]{};
ConversationBuffer *closingDialogue{};
constexpr Vector3 smokePositions[]{
#include "wb01_smoke_positions.inc"
};
struct WindowPlacement {
    std::uint8_t x;
    std::uint8_t z;
    std::uint16_t padding02;
    std::int32_t yaw;
    std::int32_t kind;
    shen_name character;
    std::int32_t flag;
};
static_assert(sizeof(WindowPlacement) == 20);
static_assert(offsetof(WindowPlacement, character) == 12);
constexpr WindowPlacement windowPlacements[]{
#include "wb01_windows.inc"
};
void WB01MainLoop(void *);
void WB01ClosingWait(void *);
void WB01ClosingExit(void *);
void InitializeSmoke();
} // namespace
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
namespace {
#endif
#if !defined(SHENMUE_EVENT_OVERLAY) || defined(SHENMUE_AREA_WB01_WINDOWS)
#if defined(SHENMUE_EVENT_OVERLAY)
typedef struct WindowPlacement {
    char x, z;
    short reserved02;
    int yaw, kind;
    shen_name character;
    short flag, reserved12;
} WindowPlacement;
WindowPlacement windowPlacements[] = {
#include "wb01_windows.inc"
};
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void PlaceWindow(int index)
#else
void PlaceWindow(std::int32_t index)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    if (windowPlacements[index].x == 1)
#else
    const WindowPlacement &window = windowPlacements[index];
    if (window.x == 1)
#endif
        return;
#if defined(SHENMUE_EVENT_OVERLAY)
    {
        Vector3 position = {(float)windowPlacements[index].x * 0.9f + 323.0f + 0.45f,
                            (FTBL.GetRandomNumberInRange(0.5f) + (windowPlacements[index].z < 13 ? 129.7f : 128.8f)) - 0.3f,
                            (float)windowPlacements[index].z * 0.9f + 237.60001f + 0.45f};
        Vector3i rotation = {windowPlacements[index].yaw, 0, 49152};
        Vector3 scale = {FTBL.GetRandomNumberInRange(0.5f) + 0.8f, FTBL.GetRandomNumberInRange(0.5f) + 0.8f, FTBL.GetRandomNumberInRange(0.5f) + 0.8f};
        switch (windowPlacements[index].yaw) {
        case 0:
            position.x = FTBL.GetRandomNumberInRange(0.001f) + 329.53f;
            rotation.y = FTBL.shenGetRandomInt32(65536);
            break;
        case 32768:
            position.x = FTBL.GetRandomNumberInRange(0.001f) + 343.92001f;
            rotation.y = FTBL.shenGetRandomInt32(65536);
            break;
        case 49152:
            position.z = FTBL.GetRandomNumberInRange(0.001f) + 260.66f;
            rotation.z = FTBL.shenGetRandomInt32(65536);
            break;
        }
        FTBL.EV_AT_SetPos(windowPlacements[index].character, 0x38000000, &position);
        FTBL.EV_AT_SetAngY_0(windowPlacements[index].character, 0x38000000, &rotation, 0);
        FTBL.mtwkSetMotionworkScale3(windowPlacements[index].character, &scale);
#else
    Vector3 position{
        (static_cast<float>(window.x) * 0.9f + 323.0f) + 0.45f,
        (GetRandomNumberInRange(0.5f) + (window.z < 13 ? 129.7f : 128.8f)) - 0.3f,
        (static_cast<float>(window.z) * 0.9f + 237.60001f) + 0.45f,
    };
    Vector3i rotation{window.yaw, 0, 49152};
    Vector3 scale;
    scale.x = GetRandomNumberInRange(0.5f) + 0.8f;
    scale.y = GetRandomNumberInRange(0.5f) + 0.8f;
    scale.z = GetRandomNumberInRange(0.5f) + 0.8f;
    if (window.yaw == 0) {
        position.x = GetRandomNumberInRange(0.001f) + 329.53f;
        rotation.y = shenGetRandomInt32(65536);
    } else if (window.yaw == 32768) {
        position.x = GetRandomNumberInRange(0.001f) + 343.92001f;
        rotation.y = shenGetRandomInt32(65536);
    } else if (window.yaw == 49152) {
        position.z = GetRandomNumberInRange(0.001f) + 260.66f;
        rotation.z = shenGetRandomInt32(65536);
#endif
    }
#if !defined(SHENMUE_EVENT_OVERLAY)
    EV_AT_SetPos(window.character, EventTransformFlags::AllAxes, position);
    EV_AT_SetAngY(window.character, EventTransformFlags::AllAxes, rotation, nullptr);
    mtwkSetMotionworkScale3(window.character, &scale);
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void SetWindows(int mode)
#else
void SetWindows()
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    int index;
    char enabled;
    shen_name character;
    for (index = 0; windowPlacements[index].x; index++) {
        enabled = FTBL.EV_GetPlayerFlag(11, windowPlacements[index].flag);
        character = windowPlacements[index].character;
        if ((windowPlacements[index].x == 1 && mode == 0) || (windowPlacements[index].x != 1 && mode == 1)) {
#else
    for (std::int32_t index = 0; windowPlacements[index].x; ++index) {
        const WindowPlacement &window = windowPlacements[index];
        const std::int8_t enabled = static_cast<std::int8_t>(EV_GetPlayerFlag(PlayerFlagReadMode::Internal, window.flag));
        if (window.x == 1) {
#endif
            if (enabled) {
#if defined(SHENMUE_EVENT_OVERLAY)
                FTBL.SetScenarioCharacterTransparency(character, 0.5f);
                FTBL.EV_ToggleCharacterFlag(character);
                FTBL.EV_EnableCharacterDisplay(character);
#else
                FTBL.SetScenarioCharacterTransparency(window.character, 0.5f);
                ToggleScenarioCharacterFlag(window.character);
                EnableScenarioCharacterDisplay(window.character);
#endif
            } else {
#if defined(SHENMUE_EVENT_OVERLAY)
                FTBL.EV_ToggleCharacterFlag(character);
                FTBL.EV_DisableCharacterDisplay(character);
#else
                ToggleScenarioCharacterFlag(window.character);
                DisableScenarioCharacterDisplay(window.character);
#endif
            }
#if !defined(SHENMUE_EVENT_OVERLAY)
        } else {
#endif
            PlaceWindow(index);
        }
    }
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace
#endif
#if !defined(SHENMUE_EVENT_OVERLAY) || !defined(SHENMUE_AREA_WB01_WINDOWS)
#if defined(SHENMUE_EVENT_OVERLAY)
void AreaMain(unsigned int startParameters)
#else
void AreaWB01Main(std::uint32_t startParameters)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY) && !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    initializing = 1;
#endif
    FTBL.SetMapControlStatusFlag(0, 0);
#if !defined(SHENMUE_EVENT_OVERLAY) || !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    FTBL.EV_FreeAuthorPak(1, "1021");
#endif
    FTBL.SetWeatherUpdateEnabledTo(0);
#if defined(SHENMUE_EVENT_OVERLAY)
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    AreaCleanup(1);
#endif
    FTBL.SetMapModelDataDefaultVertexShader();
#else
    SetMapModelDataDefaultVertexShader();
#endif
    FTBL.EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
    FTBL.PushGlobalLightingProgram();
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.SetScenarioCharacterDrawControl(SHEN_NAME4('R', 'Y', 'O', '_'), 2, 0, 0.0f);
    FTBL.HLib_EnqueueTaskWithoutParameter(WB01Task, 4, 11, TASK_EVNT);
#else
    SetScenarioCharacterDrawControl(ryo, 2, 0);
    HLib::EnqueueTaskWithoutParameter(WB01MainLoop, 4, 0x0b, static_cast<std::int32_t>(SHEN_NAME(EVNT)));
#endif
    InitializeSmoke();
#if defined(SHENMUE_EVENT_OVERLAY)
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    FTBL.EV_SetPlayerFlag(12, 1639, startParameters);
    FTBL.ToggleFlagOnFieldEntity(SHEN_NAME4('d', 'o', 'r', '2'), 0);
    SetWindows(0);
    initializing = 0;
#endif
#else
    EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, 1639, static_cast<std::int32_t>(startParameters));
    ToggleFlagOnFieldEntity(SHEN_NAME(dor2), 0);
    SetScenarioCharacterRadius(SHEN_NAME(GLD2), 3.0f);
    SetScenarioCharacterRadius(SHEN_NAME(GRD2), 3.0f);
    SetWindows();
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void AreaCleanup(int afternoon)
#else
void AreaWB01Cleanup(std::int32_t, std::uint32_t)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    WB01Audio();
#else
    if (!initializing)
        WB01Audio();
#endif
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void WB01Audio(void) {
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    FTBL.EV_LoadCutsceneFromCurrentScene("WB01");
#endif
    FTBL.EV_LoadAudio("WB01_000", 0);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void WB01Task(void *taskData) {
    WB01MainLoop();
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
namespace {
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void WB01MainLoop(void)
#else
void WB01MainLoop(void *)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    WB01Dummy();
#endif
#if !defined(SHENMUE_EVENT_OVERLAY) || !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
#if defined(SHENMUE_EVENT_OVERLAY)
    if (FTBL.EV_GetShenmueFlag(531) && !FTBL.EV_GetShenmueFlag(1203)) {
        if (FTBL.srchHasActiveLockonTarget())
            FTBL.srchRequestLockonExit();
#else
    if (EV_GetShenmueFlag(0x213) && !EV_GetShenmueFlag(0x4b3)) {
        if (srchHasActiveLockonTarget())
            srchRequestLockonExit();
#endif
        if (FTBL.ryoNotBusy()) {
            FTBL.SetPlayerControlEnabled(0);
#if defined(SHENMUE_EVENT_OVERLAY)
            FTBL.SetPlayerGameFlags(31, 0);
            FTBL.spmFadeOut(0);
            if (!FTBL.EV_GetPlayerFlag(11, 2231)) {
                closingDialogue = FTBL.EV_PlayDialogue("1021A001");
                FTBL.EV_SetPlayerFlag(12, 2231, 1);
#else
            SetPlayerGameFlags(PlayerGameFlagMode::EnableAreaControl, nullptr);
            spmFadeOut();
            if (!EV_GetPlayerFlag(PlayerFlagReadMode::Internal, 2231)) {
                closingDialogue = EV_PlayDialogue("1021A001");
                EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, 2231, 1);
#endif
            }
            FTBL.HLib_SetCurrentTaskTo(WB01ClosingWait);
        }
    }
#endif
}
#if !defined(SHENMUE_EVENT_OVERLAY) || !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
#if defined(SHENMUE_EVENT_OVERLAY)
void WB01ClosingWait(void *taskData)
#else
void WB01ClosingWait(void *)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    if (FTBL.SetPlayerGameFlags(32, 0) && !FTBL.cvsHasValidConverseData(closingDialogue)) {
        FTBL.SetPlayerGameFlags(30, 0);
#else
    if (SetPlayerGameFlags(PlayerGameFlagMode::QueryAreaControl, nullptr) && !FTBL.cvsHasValidConverseData(closingDialogue)) {
        SetPlayerGameFlags(PlayerGameFlagMode::DisableAreaControl, nullptr);
#endif
        FTBL.HLib_SetCurrentTaskTo(WB01ClosingExit);
        FTBL.HLib_SetupTaskDelay(60);
        FTBL.SetScreenFilmFade(60, 0, 0, 0, 0, 255, 0, 0, 0);
    }
}
#if defined(SHENMUE_EVENT_OVERLAY)
void WB01ClosingExit(void *taskData)
#else
void WB01ClosingExit(void *)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.EV_scenQueueLoad(g_actNumber, SHEN_NAME4('W', 'B', '0', '0'), 5);
#else
    EV_scenQueueLoad(g_actNumber, SHEN_NAME(WB00), 5);
#endif
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void WB01Dummy(void) {}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void InitializeSmoke(void)
#else
void InitializeSmoke()
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    int i;
    for (i = 0; i < 1; i++) {
        Vector3 position = {333.1507873535156f, 127.98090362548828f, 247.7050018310547f};
        Vector3 volume = {0.1f, 0.0f, 0.1f};
        Vector3 variance = {0.0f, 0.0f, 0.0f};
        Vector3 velocity = {0.0f, 0.016f, 0.0f};
        position.x = smokePositions[i].x;
        position.y = smokePositions[i].y;
        position.z = smokePositions[i].z;
        smokeIds[i] = FTBL.CreateSmokeEffect(&position, &volume, 70, 0.08f, 0, 0);
        FTBL.SetSmokeEffectFadeFactor(smokeIds[i], 21);
        FTBL.SetSmokeEffectFalloff(smokeIds[i], 110);
        FTBL.SetParticleEffectColour(0, smokeIds[i], 0, 144, 144, 144);
        FTBL.SetParticleEffectInitialScale(0, smokeIds[i], 0.329f);
        FTBL.SetParticleEffectSize(0, smokeIds[i], 1.56f, 1.41f);
        FTBL.SetParticleEffectBirthRate(0, smokeIds[i], 0.0078f);
        FTBL.SetParticleEffectVelocity(0, smokeIds[i], &velocity, &variance);
        FTBL.ResumeParticleEffect(0, smokeIds[i]);
#else
    const Vector3 volume{0.1f, 0.0f, 0.1f};
    smokeIds[0] = static_cast<std::uint32_t>(CreateSmokeEffect(smokePositions[0], volume, 70, 0.08f, shen_name{}, 0));
    SetSmokeEffectFalloff(smokeIds[0], 21);
    SetSmokeEffectFadeFactor(smokeIds[0], 110);
    FTBL.SetParticleEffectColour(0, smokeIds[0], 0, 144, 144, 144);
    SetParticleEffectInitialScale(0, smokeIds[0], 0.329f);
    FTBL.SetParticleEffectSize(0, smokeIds[0], 1.56f, 1.41f);
    FTBL.SetParticleEffectBirthRate(0, smokeIds[0], 0.0078f);
    const Vector3 velocity{0.0f, 0.016f, 0.0f};
    const Vector3 variance{};
    SetParticleEffectVelocity(0, smokeIds[0], velocity, variance);
    SuspendParticleEffect(0, smokeIds[0]);
    const Vector3 smallVelocity{0.0f, 0.0117647061124444f, 0.0f};
    const Vector3 smallVariance{0.0f, 0.005098039284348488f, 0.0f};
    for (std::int32_t index = 1; index != 15; ++index) {
        smokeIds[index] = static_cast<std::uint32_t>(CreateSmokeEffect(smokePositions[index], Vector3{}, 40, 0.06f, shen_name{}, 0));
        SetSmokeEffectFalloff(smokeIds[index], 13);
        SetSmokeEffectFadeFactor(smokeIds[index], 188);
        FTBL.SetParticleEffectColour(0, smokeIds[index], 0, 191, 194, 170);
        SetParticleEffectInitialScale(0, smokeIds[index], 0.027450980618596077f);
        FTBL.SetParticleEffectSize(0, smokeIds[index], 0.6666666865348816f, 0.3921568691730499f);
        FTBL.SetParticleEffectBirthRate(0, smokeIds[index], 0.0235294122248888f);
        SetParticleEffectVelocity(0, smokeIds[index], smallVelocity, smallVariance);
        SuspendParticleEffect(0, smokeIds[index]);
#endif
    }
#if defined(SHENMUE_EVENT_OVERLAY)
    for (i = 1; i < 15; i++) {
        Vector3 position;
        Vector3 volume = {0.0f, 0.0f, 0.0f};
        Vector3 velocity;
        Vector3 variance;
        position.x = smokePositions[i].x;
        position.y = smokePositions[i].y;
        position.z = smokePositions[i].z;
        velocity.x = 0.0f;
        velocity.y = 0.0117647061124444f;
        velocity.z = 0.0f;
        variance.x = 0.0f;
        variance.y = 0.005098039284348488f;
        variance.z = 0.0f;
        smokeIds[i] = FTBL.CreateSmokeEffect(&position, &volume, 40, 0.06f, 0, 0);
        FTBL.SetSmokeEffectFadeFactor(smokeIds[i], 13);
        FTBL.SetSmokeEffectFalloff(smokeIds[i], 188);
        FTBL.SetParticleEffectColour(0, smokeIds[i], 0, 191, 194, 170);
        FTBL.SetParticleEffectInitialScale(0, smokeIds[i], 0.027450980618596077f);
        FTBL.SetParticleEffectSize(0, smokeIds[i], 0.6666666865348816f, 0.3921568691730499f);
        FTBL.SetParticleEffectBirthRate(0, smokeIds[i], 0.0235294122248888f);
        FTBL.SetParticleEffectVelocity(0, smokeIds[i], &velocity, &variance);
        FTBL.ResumeParticleEffect(0, smokeIds[i]);
    }
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_TARGET_S2_DC_JP_GAMEJAM
short GetWarehouseInput(short pad, short button);

void WB01UpdateFire(void) {
    Vector3i rotation;
    int i;
    float multiplier;
    fireFrame = (fireFrame + 1) % 24;
    rotation.x = 0;
    rotation.z = 0;
    for (i = 0; fieldCharacterValues[i].name; i++) {
        float transparency = FTBL.GetRandomNumberInRange(0.5f) + 0.5f;
        FTBL.SetScenarioCharacterTransparency(fieldCharacterValues[i].name, transparency);
    }
    if (GetWarehouseInput(1, 0)) {
        multiplier = (float)GetWarehouseInput(1, 0) * 0.0078125f + 1.0f;
        FTBL.SetDebugScreenTextPosition(1, 6);
        FTBL.DebugLogToScreen("Scale:%4.2f", multiplier);
        for (i = 0; fieldCharacterValues[i].name; i++) {
            Vector3 scale;
            scale.x = fieldCharacterValues[i].value * multiplier;
            scale.y = scale.z = scale.x;
            FTBL.mtwkSetMotionworkScale3(fieldCharacterValues[i].name, &scale);
        }
    }
}

void WB01ResetFire(void) {
    int i;
    Vector3 scale;
    for (i = 0; fieldCharacterValues[i].name; i++) {
        scale.x = fieldCharacterValues[i].value;
        scale.z = scale.y = scale.x;
        FTBL.mtwkSetMotionworkScale3(fieldCharacterValues[i].name, &scale);
    }
}

void WB01ControllerDebug(void) {
    int user;
    if (FTBL.EVT_GetControllerInput(1, 0) == 1024) {
        FTBL.SetDebugScreenTextPosition(0, 6);
        for (user = 0; user < 3; user++) {
            FTBL.DebugLogToScreen("R:%3d ", FTBL.EVT_GetControllerInput(user + 1, 3));
            FTBL.DebugLogToScreen("L:%3d ", FTBL.EVT_GetControllerInput(user + 1, 4));
            FTBL.DebugLogToScreen("H:%3d ", FTBL.EVT_GetControllerInput(user + 1, 5));
            FTBL.DebugLogToScreen("V:%3d ", FTBL.EVT_GetControllerInput(user + 1, 6));
            FTBL.DebugLogToScreen("X:%3d ", FTBL.EVT_GetControllerInput(user + 1, 8));
            FTBL.DebugLogToScreen("Y:%3d \n", FTBL.EVT_GetControllerInput(user + 1, 9));
        }
    }
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace
void AreaWB01Init() {
    for (std::uint32_t &id : smokeIds)
        id = 0;
    closingDialogue = nullptr;
}
const GameplayAreaDefinition areaWB01GameplayDefinition{SHEN_NAME(WB01), 0, AreaWB01Init, AreaWB01Main, AreaWB01Cleanup};
} // namespace shenmue::s2::areas

#endif
#endif
