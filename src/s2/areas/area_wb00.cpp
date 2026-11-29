#if defined(SHENMUE_EVENT_OVERLAY)
#if !defined(SHENMUE_AREA_WB00_BOOKS)
#include "s2/event_queued_dc.h"
#include "s2/event_utility_dc.h"
typedef struct Vector2 {
    float x, y;
} Vector2;
#define SHEN_NAME(n) SHEN_NAME4(#n[0], #n[1], #n[2], #n[3])
extern unsigned int areaFlags;
static signed char door96, door213, door467;
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
static signed char nightState;
static int initializing;
#endif
static unsigned int fireId;
unsigned int smokeIds[16];
void AreaCleanup(int night);
void WB00Audio(int night);
void WB00MainLoop(void *data);
void InitializeSmoke(void);
void RelocateRyo(void);
void InitializeFire(void);
void ApplyDoors(void);
void DisplayAttendant(unsigned int *args);
void PlaceBooks(void);
void ClearBooks(void);
void AreaBaseSetCallback(int index, void (*callback)(unsigned int *));
static Vector2 rainClip[] = {
#include "wb00_rain_clip.inc"
};
static Vector2 particleClip[] = {
#include "wb00_particle_clip.inc"
};
static Vector3 smokePositions[] = {
#include "wb00_smoke_positions.inc"
};

#endif
#else
#include "s2/areas/area_wb00.hpp"
#include "s2/field_collision.hpp"
#include "s2/sound_program.hpp"
#include "s2/character.hpp"
#include "s2/conversation.hpp"
#include "s2/date_time.hpp"
#include "s2/event_characters.hpp"
#include "s2/event_runtime.hpp"
#include "s2/hlib.hpp"
#include "s2/lighting.hpp"
#include "s2/map_assets.hpp"
#include "s2/map_control.hpp"
#include "s2/motion_work.hpp"
#include "s2/npc.hpp"
#include "s2/npc_package.hpp"
#include "s2/particle_effects.hpp"
#include "s2/player.hpp"
#include "s2/search.hpp"
#include <cstdint>

#include "s2/events/event_api.h"
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
namespace shenmue::s2::areas {
namespace {
constexpr shen_name ryo{SHEN_NAME(RYO_)};
constexpr shen_name attendant{SHEN_NAME(a092)};
std::uint32_t smokeIds[16]{};
shen_name books[5]{};
std::int8_t door96{}, door213{}, door467{};
std::int32_t initializing{};
std::uint32_t fireId{};
constexpr Vector2 rainClip[]{
#include "wb00_rain_clip.inc"
};
constexpr Vector2 particleClip[]{
#include "wb00_particle_clip.inc"
};
constexpr Vector3 smokePositions[]{
#include "wb00_smoke_positions.inc"
};
constexpr Vector3 bookPositions[]{
#include "wb00_book_positions.inc"
};
constexpr Vector3 firePositions[]{
    {343.5f, 129.10000610351562f, 228.3000030517578f},
    {343.5f, 129.10000610351562f, 235.5f},
    {327.1000061035156f, 128.39999389648438f, 276.0f},
    {343.70001220703125f, 128.39999389648438f, 267.8999938964844f},
    {343.70001220703125f, 128.39999389648438f, 276.0f},
    {327.1000061035156f, 128.39999389648438f, 228.3000030517578f},
    {327.1000061035156f, 128.39999389648438f, 236.39999389648438f},
    {327.1000061035156f, 128.39999389648438f, 247.1999969482422f},
    {327.1000061035156f, 128.39999389648438f, 257.1000061035156f},
    {327.1000061035156f, 128.39999389648438f, 267.8999938964844f},
};
struct BookPartTransform {
    Vector3 position;
    Vector3i rotation;
    std::uint32_t following;
};
static_assert(sizeof(BookPartTransform) == 28);
BookPartTransform bookParts[]{
#include "wb00_book_parts.inc"
};

void DisplayAttendant(std::uint32_t *args);
void ApplyLighting(std::int32_t night);
void WB00MainLoop(void *);
void InitializeSmoke();
void RelocateRyo();
void InitializeFire();
void ApplyDoors(std::uint32_t *);
void PlaceBooks(void);
void ClearBooks(void);

} // namespace
#endif
#if !defined(SHENMUE_EVENT_OVERLAY) || !defined(SHENMUE_AREA_WB00_BOOKS)
#if defined(SHENMUE_EVENT_OVERLAY)
void AreaMain(unsigned int parameters)
#else
void AreaWB00Main(std::uint32_t)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    initializing = 1;
#endif
#else
    initializing = 1;
#endif
    InitializeFire();
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.HLib_EnqueueTaskWithoutParameter(WB00MainLoop, 4, 11, TASK_EVNT);
    door96 = -1;
    door213 = -1;
    door467 = -1;
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    nightState = FTBL.EV_GetShenmueFlag(255);
    PlaceBooks();
    FTBL.EV_FreeAuthorPak(1, "1021");
#endif
    if (FTBL.EV_GetShenmueFlag(255))
        AreaCleanup(1);
#else
    HLib::EnqueueTaskWithoutParameter(WB00MainLoop, 4, 0x0b, static_cast<std::int32_t>(SHEN_NAME(EVNT)));
    door96 = door213 = door467 = -1;
    EV_GetShenmueFlag(FLAG_NIGHT_TIME_ENFORCED);
    PlaceBooks();
    FTBL.EV_FreeAuthorPak(1, "1021");
    ApplyLighting(EV_GetShenmueFlag(FLAG_NIGHT_TIME_ENFORCED));
    areaBaseCallbacks[0] = DisplayAttendant;
    areaBaseCallbacks[1] = ApplyDoors;
    InitializeSmoke();
    initializing = 0;
    if (!EV_GetPlayerFlag(PlayerFlagReadMode::Internal, 897) || EV_GetPlayerFlag(PlayerFlagReadMode::Internal, 188))
        EnableScenarioCharacterDisplay(attendant);
#endif
    else
#if defined(SHENMUE_EVENT_OVERLAY)
        AreaCleanup(0);
    AreaBaseSetCallback(1, DisplayAttendant);
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    AreaBaseSetCallback(2, (void (*)(unsigned int *))ApplyDoors);
#endif
    InitializeSmoke();
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    PlaceBooks();
#else
    initializing = 0;
    if (FTBL.EV_GetPlayerFlag(11, 897) && !FTBL.EV_GetPlayerFlag(11, 188))
        FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('a', '0', '9', '2'));
    else
        FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('a', '0', '9', '2'));
    FTBL.DebugLogToFileRemoved("MapPropNoDisp( MA01 )\n");
    FTBL.SetDisplayFlagForProp(SHEN_NAME4('M', 'A', '0', '1'), 0);
    if (FTBL.EV_GetShenmueFlag(0x46) || FTBL.EV_GetShenmueFlag(0x47) || FTBL.EV_GetShenmueFlag(0x2e1) || FTBL.EV_GetShenmueFlag(0x25) ||
        FTBL.EV_GetShenmueFlag(0x6f))
        FTBL.EventFunction857(0);
#endif
#else
        DisableScenarioCharacterDisplay(attendant);
    SetDisplayFlagForProp(SHEN_NAME(MA01), 0);
    if (EV_GetShenmueFlag(0x46) || EV_GetShenmueFlag(0x47) || EV_GetShenmueFlag(0x2e1) || EV_GetShenmueFlag(0x25) || EV_GetShenmueFlag(0x6f))
        SetNpcColdResetMode(0);
#endif
}
#if !defined(SHENMUE_EVENT_OVERLAY)
namespace {
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void DisplayAttendant(unsigned int *args)
#else
void DisplayAttendant(std::uint32_t *args)
#endif
{
    if (*args == 1)
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('a', '0', '9', '2'));
#else
        EnableScenarioCharacterDisplay(attendant);
#endif
    else
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('a', '0', '9', '2'));
    areaFlags |= 4;
#else
        DisableScenarioCharacterDisplay(attendant);
    areaFlags |= 4U;
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void AreaCleanup(int night)
#else
void ApplyLighting(std::int32_t night)
#endif
{
    if (night) {
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
#else
        EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
#endif
        FTBL.PushGlobalLightingProgram();
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.CheckIsArgEquZero(1, 1);
        FTBL.SetObjectFlagByIndex(2, 1);
        FTBL.SetObjectFlagByIndex(4, 1);
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        RelocateRyo();
#else
        ClearBooks();
        if (FTBL.EV_GetShenmueFlag(0x213))
            RelocateRyo();
#endif
        FTBL.ResumeParticleEffect(4, fireId);
#else
        CheckIsArgEquZero(1);
        EV_SetObjectFlagByIndex(2, 1);
        EV_SetObjectFlagByIndex(4, 1);
        ClearBooks();
        if (EV_GetShenmueFlag(0x213))
            RelocateRyo();
        ResumeParticleEffect(4, fireId);
#endif
    } else {
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.CheckIsArgEquZero(1, 1);
        FTBL.ReinitializeLights(1);
        FTBL.SetLightFlagForIndex(0, 2);
        FTBL.SetLightEntryIndex(0, 1);
        FTBL.SetObjectFlagByIndex(2, 0);
        FTBL.SetObjectFlagByIndex(4, 0);
        FTBL.SuspendParticleEffect(4, fireId);
#else
        CheckIsArgEquZero(1);
        EV_ReinitLights(1);
        EV_SetLightFlagForIndex(0, 2);
        EV_SetIndexForLightEntry(0, 1);
        EV_SetObjectFlagByIndex(2, 0);
        EV_SetObjectFlagByIndex(4, 0);
        SuspendParticleEffect(4, fireId);
#endif
    }
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.EV_wthrApplyRainGroups(rainClip);
    FTBL.ConfigureWeatherVolume(particleClip);
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    if (!initializing)
#endif
        WB00Audio(night);
    ApplyDoors();
#else
    ApplyWeatherRainAndRippleClip(rainClip);
    ApplyWeatherParticleClip(particleClip);
    if (!initializing) {
        FTBL.EV_LoadCutsceneFromCurrentScene("WB00");
        FTBL.EV_LoadAudio("WB00_000", night ? 1 : 0);
    }
    ApplyDoors(nullptr);
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void WB00Audio(int night) {
    if (night) {
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        FTBL.EV_LoadCutsceneFromCurrentScene("WB00");
#endif
        FTBL.EV_LoadAudio("WB00_000", 1);
    } else {
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        FTBL.EV_LoadCutsceneFromCurrentScene("WB00");
#endif
        FTBL.EV_LoadAudio("WB00_000", 0);
    }
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void WB00MainLoop(void *data)
#else
void WB00MainLoop(void *)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    ApplyDoors();
#else
    EventDateTime now;
    Vector3 position;
    FTBL.GetCurrentDateTime((DateTime *)&now);
    FTBL.GetCharaPosition(SHEN_NAME4('R', 'Y', 'O', '_'), -1, &position, 0);
    if (now.hour < 19)
        ApplyDoors();
    else {
        if (FTBL.srchHasActiveLockonTarget() && FTBL.EV_GetShenmueFlag(0x213) && position.z < 277.9f && position.x > 326.3f)
            FTBL.srchRequestLockonExit();
    }
    if (!FTBL.EV_GetPlayerFlag(11, 2231) && now.hour == 18 && now.minute >= 55 && now.minute <= 58 && FTBL.ryoNotBusy() && !FTBL.EV_GetShenmueFlag(0x4b3) &&
        position.z < 277.9f && position.x > 326.3f) {
        FTBL.EV_SetPlayerFlag(12, 2231, 1);
        FTBL.EV_PlayDialogue("1021A001");
    }
    if (FTBL.EV_GetPlayerFlag(11, 2238) && (position.z > 277.9f || position.x < 326.3f)) {
        ClearBooks();
        FTBL.EV_SetPlayerFlag(12, 2238, 0);
        ApplyDoors();
    }
#endif
    if (FTBL.ryoNotBusy()) {
        Vector3 place =
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            {352.81f, 128.075f, 228.08f};
#else
            {352.848f, 128.025f, 228.01f};
#endif
        Vector3i angle = {0, 0, 0};
        FTBL.EV_AT_SetPos(SHEN_NAME4('a', '0', '9', '2'), 0x38000000, &place);
        FTBL.EV_AT_SetAngY_0(SHEN_NAME4('a', '0', '9', '2'), 0x38000000, &angle, 0);
#else
    DateTime now;
    shenGetCurrentDateTime(now);
    Vector3 position;
    EV_GetCharaPosition(ryo, CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::Local);
    if (now.hour >= 19) {
        if (srchHasActiveLockonTarget() && EV_GetShenmueFlag(0x213) && position.z < 277.8999938964844f && position.x > 326.29998779296875f)
            srchRequestLockonExit();
    } else
        ApplyDoors(nullptr);
    if (!EV_GetPlayerFlag(PlayerFlagReadMode::Internal, 2231) && now.hour == 18 && static_cast<std::uint32_t>(now.minute - 55) <= 3U && ryoNotBusy() &&
        !EV_GetShenmueFlag(0x4b3) && position.z < 277.8999938964844f && position.x > 326.29998779296875f) {
        EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, 2231, 1);
        EV_PlayDialogue("1021A001");
#endif
    }
#if defined(SHENMUE_EVENT_OVERLAY)
    if (FTBL.EV_GetShenmueFlag(0x20d)) {
        FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('s', 'a', 'k', '1'));
        FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('s', 'a', 'k', '2'));
#else
    if (EV_GetPlayerFlag(PlayerFlagReadMode::Internal, 2238) && (position.z > 277.8999938964844f || position.x < 326.29998779296875f)) {
        ClearBooks();
        EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, 2238, 0);
        ApplyDoors(nullptr);
    }
    if (ryoNotBusy()) {
        EV_AT_SetPos(attendant, EventTransformFlags::AllAxes, Vector3{352.8479919433594f, 128.02499389648438f, 228.00999450683594f});
        EV_AT_SetAngY(attendant, EventTransformFlags::AllAxes, Vector3i{}, nullptr);
    }
    if (EV_GetShenmueFlag(0x20d)) {
        EnableScenarioCharacterDisplay(SHEN_NAME(sak1));
        EnableScenarioCharacterDisplay(SHEN_NAME(sak2));
#endif
    } else {
#if defined(SHENMUE_EVENT_OVERLAY)
        FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('s', 'a', 'k', '1'));
        FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('s', 'a', 'k', '2'));
#else
        DisableScenarioCharacterDisplay(SHEN_NAME(sak1));
        DisableScenarioCharacterDisplay(SHEN_NAME(sak2));
#endif
    }
}
#if defined(SHENMUE_EVENT_OVERLAY)
void InitializeSmoke(void)
#else
void InitializeSmoke()
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    int i;
    for (i = 0; i < 2; i++) {
        Vector3 position = {333.1508f, 127.9809f, 247.705f};
        Vector3 volume = {.1f, 0, .1f};
        Vector3 variance = {0, 0, 0};
        Vector3 velocity = {0, .016f, 0};
        position.x = smokePositions[i].x;
        position.y = smokePositions[i].y;
        position.z = smokePositions[i].z;
        smokeIds[i] = FTBL.CreateSmokeEffect(&position, &volume, 40, .05f, 0, 0);
        FTBL.SetSmokeEffectFadeFactor(smokeIds[i], 21);
        FTBL.SetSmokeEffectFalloff(smokeIds[i], 110);
        FTBL.SetParticleEffectColour(0, smokeIds[i], 0, 144, 144, 144);
        FTBL.SetParticleEffectInitialScale(0, smokeIds[i], .329f);
        FTBL.SetParticleEffectSize(0, smokeIds[i], 1.56f, 1.41f);
        FTBL.SetParticleEffectBirthRate(0, smokeIds[i], .0078f);
        FTBL.SetParticleEffectVelocity(0, smokeIds[i], &velocity, &variance);
        FTBL.ResumeParticleEffect(0, smokeIds[i]);
#else
    const Vector3 volume{0.1f, 0.0f, 0.1f};
    const Vector3 velocity{0.0f, 0.01600000075995922f, 0.0f};
    const Vector3 variance{};
    for (std::int32_t index = 0; index < 2; ++index) {
        smokeIds[index] = static_cast<std::uint32_t>(CreateSmokeEffect(smokePositions[index], volume, 40, 0.05000000074505806f, {}, 0));
        SetSmokeEffectFadeFactor(smokeIds[index], 21);
        SetSmokeEffectFalloff(smokeIds[index], 110);
        SetParticleEffectColour(0, smokeIds[index], 0, 144, 144, 144);
        SetParticleEffectInitialScale(0, smokeIds[index], 0.32899999618530273f);
        SetParticleEffectSize(0, smokeIds[index], 1.559999942779541f, 1.409999966621399f);
        SetParticleEffectBirthRate(0, smokeIds[index], 0.007799999788403511f);
        SetParticleEffectVelocity(0, smokeIds[index], velocity, variance);
        ResumeParticleEffect(0, smokeIds[index]);
#endif
    }
#if defined(SHENMUE_EVENT_OVERLAY)
    for (i = 2; i < 2; i++) {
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
#if defined(SHENMUE_EVENT_OVERLAY)
void RelocateRyo(void)
#else
void RelocateRyo()
#endif
{
    Vector3 position;
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.GetCharaPosition(SHEN_NAME4('R', 'Y', 'O', '_'), -1, &position, 0);
    if (position.z < 277.9f && position.x > 326.3f) {
        Vector3 place = {337.07f, 126.97f, 280.37f};
        Vector3i angle = {0, 12196, 0};
        FTBL.DebugLogToFileRemoved("Set Position RYO\n");
        FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(SHEN_NAME4('R', 'Y', 'O', '_')), 71, 0, 0);
        FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(SHEN_NAME4('R', 'Y', 'O', '_')), 17, 0);
        FTBL.EV_AT_SetPos(SHEN_NAME4('R', 'Y', 'O', '_'), 0x38000000, &place);
        FTBL.EV_AT_SetAngY_0(SHEN_NAME4('R', 'Y', 'O', '_'), 0x38000000, &angle, 0);
#else
    EV_GetCharaPosition(ryo, CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::Local);
    if (position.z < 277.8999938964844f && position.x > 326.29998779296875f) {
        mtwkSetRegionFlag(scenFindMotionwork(ryo), 71, 0, MotionRegion::LowerBody);
        mtwkSetExtraFlag(scenFindMotionwork(ryo), 17, 0);
        EV_AT_SetPos(ryo, EventTransformFlags::AllAxes, Vector3{337.07000732421875f, 126.97000122070312f, 280.3699951171875f});
        EV_AT_SetAngY(ryo, EventTransformFlags::AllAxes, Vector3i{0, 12196, 0}, nullptr);
#endif
    }
}
#if defined(SHENMUE_EVENT_OVERLAY)
void InitializeFire(void)
#else
void InitializeFire()
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    Vector3 firePositions[10];
    int index;
    firePositions[0].x = 343.5f;
    firePositions[0].z = 228.3000030517578f;
    firePositions[1].x = 343.5f;
    firePositions[1].z = 235.5f;
    firePositions[2].x = 327.1000061035156f;
    firePositions[2].z = 276.0f;
    firePositions[3].x = 343.70001220703125f;
    firePositions[3].z = 267.8999938964844f;
    firePositions[4].x = 343.70001220703125f;
    firePositions[4].z = 276.0f;
    firePositions[5].x = 327.1000061035156f;
    firePositions[5].z = 228.3000030517578f;
    firePositions[6].x = 327.1000061035156f;
    firePositions[6].z = 236.39999389648438f;
    firePositions[7].x = 327.1000061035156f;
    firePositions[7].z = 247.1999969482422f;
    firePositions[8].x = 327.1000061035156f;
    firePositions[8].z = 257.1000061035156f;
    firePositions[9].x = 327.1000061035156f;
    firePositions[9].z = 267.8999938964844f;
    firePositions[0].y = firePositions[1].y = 129.10000610351562f;
    firePositions[2].y = firePositions[3].y = firePositions[4].y = firePositions[5].y = 128.39999389648438f;
    firePositions[6].y = firePositions[7].y = firePositions[8].y = firePositions[9].y = 128.39999389648438f;
    fireId = FTBL.CreateFireEffect(&firePositions[0], .3f, .4f, 0, 4);
    for (index = 1; index < 10; index++)
        FTBL.SetFirePosition(fireId, index, &firePositions[index]);
#else
    fireId = static_cast<std::uint32_t>(CreateFireEffect(firePositions[0], 0.30000001192092896f, 0.4000000059604645f, 0, 4));
    for (std::int32_t index = 1; index < 10; ++index)
        SetFirePosition(fireId, index, &firePositions[index]);
#endif
}
#if defined(SHENMUE_EVENT_OVERLAY)
void ApplyDoors(void)
#else
void ApplyDoors(std::uint32_t *)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    if (door96 != FTBL.EV_GetShenmueFlag(150)) {
        Vector3i first = {0, 32768, 0}, second = {0, 32768, 0};
        door96 = FTBL.EV_GetShenmueFlag(150);
        if (door96) {
            first.y = 16384;
            second.y = 49152;
        }
        FTBL.EV_AT_SetAngY_0(SHEN_NAME4('d', 'r', '1', 'L'), 0x38000000, &first, 0);
        FTBL.EV_AT_SetAngY_0(SHEN_NAME4('d', 'r', '1', 'R'), 0x38000000, &second, 0);
        FTBL.ToggleFlagOnFieldEntity(SHEN_NAME4('d', 'o', 'r', '1'), door96);
#else
    if (door96 != EV_GetShenmueFlag(0x96)) {
        door96 = static_cast<std::int8_t>(EV_GetShenmueFlag(0x96));
        EV_AT_SetAngY(SHEN_NAME(dr1L), EventTransformFlags::AllAxes, Vector3i{0, door96 ? 16384 : 32768, 0}, nullptr);
        EV_AT_SetAngY(SHEN_NAME(dr1R), EventTransformFlags::AllAxes, Vector3i{0, door96 ? 49152 : 32768, 0}, nullptr);
        ToggleFlagOnFieldEntity(SHEN_NAME(dor1), door96);
#endif
    }
#if defined(SHENMUE_EVENT_OVERLAY)
    if (door467 != FTBL.EV_GetShenmueFlag(1127)) {
        Vector3i first = {0, 52792, 0}, second = {0, 45511, 0};
        door467 = FTBL.EV_GetShenmueFlag(1127);
        if (door467) {
            first.y = 32768;
            second.y = 0;
        }
        FTBL.EV_AT_SetAngY_0(SHEN_NAME4('d', 'r', '2', 'L'), 0x38000000, &first, 0);
        FTBL.EV_AT_SetAngY_0(SHEN_NAME4('d', 'r', '2', 'R'), 0x38000000, &second, 0);
        FTBL.ToggleFlagOnFieldEntity(SHEN_NAME4('d', 'o', 'r', '2'), door467);
#else
    if (door467 != EV_GetShenmueFlag(0x467)) {
        door467 = static_cast<std::int8_t>(EV_GetShenmueFlag(0x467));
        EV_AT_SetAngY(SHEN_NAME(dr2L), EventTransformFlags::AllAxes, Vector3i{0, door467 ? 32768 : 52792, 0}, nullptr);
        EV_AT_SetAngY(SHEN_NAME(dr2R), EventTransformFlags::AllAxes, Vector3i{0, door467 ? 0 : 45511, 0}, nullptr);
        ToggleFlagOnFieldEntity(SHEN_NAME(dor2), door467);
#endif
    }
#if defined(SHENMUE_EVENT_OVERLAY)
    if (door213 != FTBL.EV_GetShenmueFlag(531)) {
        Vector3i first = {0, 16384, 0}, second = {0, 16384, 0};
        door213 = FTBL.EV_GetShenmueFlag(531);
        if (door213) {
            first.y = 546;
            second.y = 32768;
        }
        FTBL.EV_AT_SetAngY_0(SHEN_NAME4('d', 'r', '3', 'L'), 0x38000000, &first, 0);
        FTBL.EV_AT_SetAngY_0(SHEN_NAME4('d', 'r', '3', 'R'), 0x38000000, &second, 0);
        FTBL.ToggleFlagOnFieldEntity(SHEN_NAME4('d', 'o', 'r', '3'), door213);
#else
    if (door213 != EV_GetShenmueFlag(0x213)) {
        door213 = static_cast<std::int8_t>(EV_GetShenmueFlag(0x213));
        EV_AT_SetAngY(SHEN_NAME(dr3L), EventTransformFlags::AllAxes, Vector3i{0, door213 ? 546 : 16384, 0}, nullptr);
        EV_AT_SetAngY(SHEN_NAME(dr3R), EventTransformFlags::AllAxes, Vector3i{0, door213 ? 32768 : 16384, 0}, nullptr);
        ToggleFlagOnFieldEntity(SHEN_NAME(dor3), door213);
#endif
    }
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_AREA_WB00_BOOKS)
#include "s2/event_queued_dc.h"
typedef struct BookPartTransform {
    Vector3 position;
    Vector3i rotation;
    unsigned int following;
} BookPartTransform;
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
static shen_name books[5];
static int bookReserved;
#endif
static Vector3 bookSinglePositions[] = {
    {342.1000061035156f, 127.44999694824219f, 237.36000061035156f},
    {341.20001220703125f, 127.44999694824219f, 237.36000061035156f},
    {340.29998779296875f, 127.44999694824219f, 237.36000061035156f},
    {336.8500061035156f, 127.44999694824219f, 228.3000030517578f},
    {335.75f, 127.44999694824219f, 228.3000030517578f},
    {334.6499938964844f, 127.44999694824219f, 228.3000030517578f},
    {338.20001220703125f, 127.44999694824219f, 237.36000061035156f},
    {337.1000061035156f, 127.44999694824219f, 237.36000061035156f},
    {336.0f, 127.44999694824219f, 237.36000061035156f},
    {332.0f, 127.44999694824219f, 228.3000030517578f},
    {330.8999938964844f, 127.44999694824219f, 228.3000030517578f},
    {329.79998779296875f, 127.44999694824219f, 228.3000030517578f},
    {334.0f, 127.44999694824219f, 237.36000061035156f},
    {332.20001220703125f, 127.44999694824219f, 237.36000061035156f},
};
static Vector3 bookPositions[] = {
#include "wb00_book_positions.inc"
};
int bookPlacementMode = 1;
BookPartTransform bookParts[] = {
#include "wb00_book_parts.inc"
};
Vector3 bookPlacementOrigin = {0, 0, 0}, bookPlacementOffset = {0, 0, 0};
struct BookPlacement {
    float offset, depth;
    int yaw, index;
} bookPlacementSamples[] = {
    {-0.44999998807907104f, 237.1699981689453f, 0, 0},
    {-0.12999999523162842f, 237.1699981689453f, 0, 2},
    {-9999.0f, 0.0f, 0, 3},
    {0.44999998807907104f, 236.8699951171875f, 16384, 4},
    {-0.4300000071525574f, 237.5800018310547f, 0, 5},
    {0.3199999928474426f, 237.4199981689453f, 0, 6},
    {0.0f, 237.58999633789062f, 0, 7},
    {0.4000000059604645f, 237.05999755859375f, 0, 8},
    {-0.23999999463558197f, 237.52999877929688f, 0, 9},
    {0.25f, 236.80999755859375f, 16384, 10},
    {0.33000001311302185f, 237.75999450683594f, 16384, 11},
    {0.33000001311302185f, 237.97999572753906f, 16384, 12},
    {-0.47999998927116394f, 237.92999267578125f, 16384, 13},
    {-0.1899999976158142f, 237.9499969482422f, 0, 14},
    {0.07999999821186066f, 237.9499969482422f, 0, 15},
    {-9999.0f, 237.27000427246094f, 0, 16},
    {-0.4099999964237213f, 236.82000732421875f, 16384, 17},
    {-0.03999999910593033f, 236.82000732421875f, 16384, 18},
    {0.10000000149011612f, 237.25999450683594f, 0, 19},
    {0.17000000178813934f, 237.07000732421875f, 0, 20},
};

#endif
#if !defined(SHENMUE_EVENT_OVERLAY) || defined(SHENMUE_AREA_WB00_BOOKS)
#if defined(SHENMUE_EVENT_OVERLAY)
void PlaceBooks(void)
#else
void PlaceBooks()
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    int count = FTBL.EV_GetPlayerFlag(15, 11);
    int index;
    FTBL.DebugLogToFileRemoved("BOOK[%8X]\n", count);
    count >>= 4;
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
    if (count > 14)
        count = 14;
    if (FTBL.EV_GetShenmueFlag(255) || FTBL.EV_GetShenmueFlag(0x96)) {
        FTBL.EV_SetPlayerFlag(16, 11, count & 0xf0);
        count = 0;
    }
    for (index = 0; index < 5; index++)
        books[index] = 0;
#endif
    if (count) {
        shen_name last = 0;
        Vector3 position;
        Vector3i rotation;
        Vector3 hidden;
        for (index = 0; index < (count + 2) / 3; index++) {
            last = FTBL.CreateEventCharacter(3, "putbook", 0);
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            books[index] = last;
#endif
            FTBL.EV_EnsureCharacterDraw(last);
            FTBL.EV_EnableCharacterDisplay(last);
            do {
                FTBL.EV_SetCharaControllerFlags(last, 2, 0);
                FTBL.EV_SetCharaControllerFlags(last, 3, 0);
                FTBL.EV_SetCharaControllerFlags(last, 1, 0);
            } while (0);
            FTBL.AT_SetLocalBaseChara(last, 0);
            position.x = bookPositions[index].x;
            position.y = bookPositions[index].y;
            position.z = bookPositions[index].z;
            FTBL.EV_AT_SetPos(last, 0x38000000, &position);
            rotation.x = 0;
            rotation.y = 32768;
            rotation.z = 0;
            FTBL.EV_AT_SetAngY_0(last, 0x38000000, &rotation, 0);
        }
        if (count % 3) {
            hidden.x = -1000;
            hidden.y = -1000;
            hidden.z = -1000;
            for (index = 0; index < 36; index++)
                FTBL.scenApplyPosOrRotToChildId(last, index + 152, &hidden, &rotation, 0);
            for (index = 0; index < 12 * (count % 3); index++)
                FTBL.scenApplyPosOrRotToChildId(last, index + 152, &bookParts[index].position, &bookParts[index].rotation, 0);
        }
#else
    auto count = static_cast<std::int32_t>(EV_GetPlayerFlag(PlayerFlagReadMode::Stat, 11) >> 4);
    if (count > 14)
        count = 14;
    if (EV_GetShenmueFlag(FLAG_NIGHT_TIME_ENFORCED) || EV_GetShenmueFlag(0x96)) {
        EV_SetPlayerFlag(PlayerFlagWriteMode::Stat, 11, count & 0xf0);
        count = 0;
#endif
    }
#if !defined(SHENMUE_EVENT_OVERLAY)
    for (auto &book : books)
        book = {};
    if (!count)
        return;
    shen_name last{};
    Vector3i rotation{0, 32768, 0};
    for (std::int32_t index = 0; index < (count + 2) / 3; ++index) {
        last = books[index] = CreateEventCharacter(CharacterCreationHighModel, reinterpret_cast<const std::byte *>("putbook"), {});
        EnsureScenarioCharacterDraw(last);
        EnableScenarioCharacterDisplay(last);
        EV_SetCharaControllerFlags(last, ApplyGravity, NpcCharacterControllerState::Disabled);
        EV_SetCharaControllerFlags(last, UpdateHeight | ApplyGravity, NpcCharacterControllerState::Disabled);
        EV_SetCharaControllerFlags(last, UpdateHeight, NpcCharacterControllerState::Disabled);
        AT_SetLocalBaseChara(last, {});
        EV_AT_SetPos(last, EventTransformFlags::AllAxes, bookPositions[index]);
        EV_AT_SetAngY(last, EventTransformFlags::AllAxes, rotation, nullptr);
    }
    const std::int32_t remainder = count % 3;
    if (remainder) {
        Vector3 hidden{-1000.0f, -1000.0f, -1000.0f};
        for (std::int32_t index = 0; index < 36; ++index)
            EV_scenApplyPosOrRotToPartOf(last, static_cast<std::uint16_t>(index + 152), &hidden, &rotation, EventCharacterPartTransformMode::Absolute);
        for (std::int32_t index = 0; index < 12 * remainder; ++index)
            EV_scenApplyPosOrRotToPartOf(last, static_cast<std::uint16_t>(index + 152), &bookParts[index].position, &bookParts[index].rotation,
                                         EventCharacterPartTransformMode::Absolute);
    }
#endif
}
#if !defined(SHENMUE_EVENT_OVERLAY) || !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
#if defined(SHENMUE_EVENT_OVERLAY)
void ClearBooks(void)
#else
void ClearBooks()
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    int flag = FTBL.EV_GetPlayerFlag(15, 11);
    int index;
    for (index = 0; index < 5; index++) {
        if (books[index]) {
            FTBL.SetScenarioCharacterKillMode(books[index], 1);
            books[index] = 0;
#else
    const auto flag = static_cast<std::int8_t>(EV_GetPlayerFlag(PlayerFlagReadMode::Stat, 11));
    for (auto &book : books) {
        if (book.name) {
            SetScenarioCharacterKillMode(book, 1);
            book = {};
#endif
        }
    }
#if defined(SHENMUE_EVENT_OVERLAY)
    FTBL.EV_SetPlayerFlag(16, 11, flag & 0xf0);
#else
    EV_SetPlayerFlag(PlayerFlagWriteMode::Stat, 11, flag & 0xf0);
#endif
}
#endif
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace
void SetWarehouseBooksVisible(bool visible) {
    for (const shen_name book : books) {
        if (!book.name)
            continue;
        if (visible)
            EnableScenarioCharacterDisplay(book);
        else
            DisableScenarioCharacterDisplay(book);
    }
}

void ResetWarehouseBookCharacters() {
    for (shen_name &book : books)
        book = {};
}

void AreaWB00Init() {
    for (auto &id : smokeIds)
        id = 0;
    door96 = door213 = door467 = 0;
    initializing = 0;
    fireId = 0;
}

void AreaWB00Cleanup(std::int32_t night, std::uint32_t) {
    ApplyLighting(night);
}
const GameplayAreaDefinition areaWB00GameplayDefinition{SHEN_NAME(WB00), 0, AreaWB00Init, AreaWB00Main, AreaWB00Cleanup};
} // namespace shenmue::s2::areas

#endif
