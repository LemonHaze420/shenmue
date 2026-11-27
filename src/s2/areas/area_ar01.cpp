#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/area_ar01.hpp"
#if !defined(SHENMUE_AREA_AR01_SLEEP)
static float waveDistance[64], waveKernelA[64], waveKernelB[64];
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
static int ar01InsideInn;
#define AR01GetInnSide() ar01InsideInn
#endif
#endif
#else
#include "s2/areas/area_ar01.hpp"
#include "s2/lighting.hpp"
#include "s2/author.hpp"
#include "s2/character.hpp"

#include "s2/event_runtime.hpp"
#include "s2/date_time.hpp"
#include "s2/hlib.hpp"
#include "s2/map_control.hpp"
#include "s2/model_component.hpp"
#include "s2/motion_work.hpp"
#include "s2/camera.hpp"
#include "s2/player.hpp"
#include "s2/npc_package.hpp"
#include "s2/pak.hpp"
#include "s2/screen_film.hpp"
#include "s2/areas/area_ab00.hpp"
#include "s2/flag.hpp"
#include "s2/memo.hpp"
#include "s2/sleep_event.hpp"
#include "s2/snapshot.hpp"
#include "s2/sound_program.hpp"
#include "s2/map_assets.hpp"
#include "s2/particle_effects.hpp"
#include "s2/ui.hpp"
#include "s2/weather.hpp"
#include "s2/world_render.hpp"

#include <array>
#include <cstddef>
#include <cstdio>

namespace shenmue::s2::areas {
namespace {

std::uint8_t sleepLatch{};

SleepTriggerBox sleepTriggerBox{{177.0f, 90.0f, 305.0f},    187.2f, {90.0f, 305.0f, 177.0f, 110.0f}, 313.0f, {187.2f, 110.0f, 313.0f},
                                {180.61f, 101.0f, 311.07f}, 1};

std::array<std::byte, 0x100> waveDistance{}, waveKernelA{}, waveKernelB{};

constexpr std::int32_t nightTimeFlag = 0xff;
constexpr std::int16_t innAreaPlayerFlag = 2045;
constexpr std::int32_t enableFogEffect = 0x780;
constexpr shen_name ryo{SHEN_NAME(RYO_)};
constexpr shen_name a005{SHEN_NAME(a005)};
constexpr Vector3 insideInnPosition{175.0f, 100.22f, 308.0f};
constexpr Vector3 outsideInnPosition{172.0f, 100.22f, 309.89999f};
constexpr std::uint16_t insideInnYaw = 0;
constexpr std::uint16_t outsideInnYaw = 0x4000;
constexpr std::int32_t changeInnTaskToken = static_cast<std::int32_t>(make_shen_name('i', 'n', 'n', ' '));
constexpr std::int16_t forcedSleepPlayerFlag = 957;
constexpr std::int16_t sleepPromptActivePlayerFlag = 1022;

constexpr shen_name dayLight{SHEN_NAME(0001)};
constexpr shen_name nightLight{SHEN_NAME(0000)};

constexpr Vector2 rainClip[]{{188.0f, 302.0f}, {190.0f, 316.0f}, {169.0f, 313.0f}, {172.0f, 301.0f}, {99.0f, 110.0f}};

void SetAR01InnSide(bool insideInn);
void eAR01_ApplyLightingAndAudio(std::int32_t nightTime);
void eAR01_SleepData_LoadPak(void *);
void eAR01_SleepData_StartSleepAuthor(void *);
void eAR01_SleepData_SelectBadEnding(void *);
void eAR01_SleepData_StartWakeAuthor(void *);
void eAR01_SleepData_PlaceAfterWake(void *);
void eAR01_SleepData_Finish(void *);
void eAR01_EVT_CallSleepEvent2_Callback(void *);
void Queue_eAR01_EVT_CallSleepEvent2();
void AR01_CheckSleep();
void eAR01_EVT_AR_mainloop_Callback(void *);
void eAR01_EVT_ChangeInn3_Callback(void *);
void eAR01_EVT_ChangeInn2_Callback(void *);
void eAR01_EVT_ChangeInn_Callback(void *);
void Queue_eAR01_EVT_ChangeInn();
void QueueAR01InnMapEvent(std::uintptr_t);
void eAR01_SetupSleepEvents(std::uint32_t startParameters);
void eAR01_ET_WAVE_AR01_Callback(void *);
void eAR01_EVT_Init();
void eAR01_EVT_Main(std::uint32_t startParameters);
void eAR01_EVT_Cleanup(std::int32_t nightTime, std::uint32_t);
constexpr std::array ar01MapEventCallbacks{
    MapEventCallbackEntry{QueueAR01InnMapEvent, 85, 0, 0},
    MapEventCallbackEntry{nullptr, -1, 0, 0},
};
} // namespace
} // namespace shenmue::s2::areas
#include "s2/events/event_api.h"
namespace shenmue::s2::areas {
namespace {

#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || !defined(SHENMUE_AREA_AR01_SLEEP)
#if defined(SHENMUE_EVENT_OVERLAY)
void AreaMain(unsigned int parameters) {
    Vector3 ryoPosition;
    void *first, *second;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    ar01InsideInn = 0;
    AR01SetInnSide(0);
#else
    if (parameters)
        FTBL.EV_ApplyTranslationClockVisibility();
    {
        Vector3 minimum = {172.86f, 0.0f, 302.6f}, maximum = {186.87f, 0.0f, 313.24f};
        FTBL.GetCharaPosition(RYO, 0xffffffff, &ryoPosition, 0);
        if (minimum.x < ryoPosition.x && ryoPosition.x < maximum.x && minimum.z < ryoPosition.z && ryoPosition.z < maximum.z)
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            ar01InsideInn = 1;
        else
            ar01InsideInn = 0;
#else
            FTBL.EV_SetPlayerFlag(12, 2045, 1);
        else
            FTBL.EV_SetPlayerFlag(12, 2045, 0);
#endif
    }
    AR01SetInnSide(AR01GetInnSide());
#endif
    FTBL.HLib_EnqueueTaskWithoutParameter(AR01MainLoop, 4, 11, SHEN_NAME4('m', 'a', 'i', 'n'));
    if (FTBL.EV_GetShenmueFlag(255))
        AreaCleanup(1);
    else
        AreaCleanup(0);
    FTBL.SetMapEventCallbacks(ar01MapCallbacks);
    FTBL.GenerateFFT(2.0f);
    FTBL.fft_fill_dist(FTBL.fft_fill_krn(10.0f, FTBL.generate_distance_falloff_row_major(2.082f, waveDistance)));
    first = FTBL.fft_fill_krn(0.0564f, FTBL.generate_distance_falloff_kernel_8x8(0.94f, waveKernelA));
    second = FTBL.fft_fill_krn(0.035f, FTBL.generate_distance_falloff_kernel_8x8(0.952f, waveKernelB));
    FTBL.fft_bins_load_pairwise_tables(first, second);
    FTBL.FFTUtil(0.001f, 0.001f);
    {
        Vector3 waveColour = {0.0598f, 0.9768f, 0.2054f};
        FTBL.set_lighting_flags(0.1f, &waveColour);
    }
    FTBL.HLib_EnqueueTaskWithoutParameter(AR01Wave, 3, 2, TASK_EVNT);
    FTBL.SetMapModelVertexShaderType(8, 1);
    FTBL.SetMapModelVertexShaderType(9, 1);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    AR01SetupSleep();
    if (g_entryPoint == 86) {
        Vector3 position = {179.39f, 100.23f, 308.85f};
        Vector3i rotation = {0, 40050, 0};
        FTBL.EV_AT_SetPos(RYO, 0x38000000, &position);
        FTBL.EV_AT_SetAngY_0(RYO, 0x38000000, &rotation, 0);
        AR01SetInnSide(1);
        if (!FTBL.EV_GetPlayerFlag(11, 957)) {
            FTBL.EV_setHoldStatesFlags(2);
            FTBL.EV_SetPlayerFlag(12, 957, 1);
            FTBL.EV_stepSetFlags(500, 0);
            FTBL.EV_setHoldStatesFlags(1);
        } else {
            FTBL.EV_setHoldStatesFlags(0);
            areaFlags |= 1;
            FTBL.SetPlayerControlEnabled(0);
            AR01SleepPrompt((void *)8);
        }
    }
#else
    AR01SetupSleep(parameters);
#endif
    FTBL.EV_wthrApplyRainGroups(ar01RainClip);
}
#else
void eAR01_EVT_Main(std::uint32_t startParameters) {
    if (startParameters) {
        EV_ApplyTranslationClockVisibility(startParameters);
    }
    Vector3 ryoPosition{};
    EV_GetCharaPosition(ryo, CHARACTER_TRANSLATION_ROOT, &ryoPosition, EventTransformFlags::Local);
    const bool isInsideInn = ryoPosition.x > 172.86f && ryoPosition.x < 186.87f && ryoPosition.z > 302.60001f && ryoPosition.z < 313.23999f;
    SetAR01InnSide(isInsideInn);
    EV_SetGlobalShadowLightingEnabled(!isInsideInn);

    HLib::EnqueueTaskWithoutParameter(eAR01_EVT_AR_mainloop_Callback, 4, 0x0b, static_cast<std::int32_t>(SHEN_NAME(main)));

    if (EV_GetShenmueFlag(nightTimeFlag)) {
        eAR01_ApplyLightingAndAudio(1);
    } else {
        eAR01_ApplyLightingAndAudio(0);
    }
    EV_GetMapEventTask(ar01MapEventCallbacks.data());
    InitializeWaterTextureAnimation(1);
    GenerateFFT(2.0f);
    FillFftDistance(FillFftKernel(10.0f, GenerateDistanceFalloffRowMajor(2.0820000171661377f, waveDistance)));
    void *const kernelB = FillFftKernel(0.03500000014901161f, GenerateDistanceFalloffKernel8x8(0.9520000219345093f, waveKernelB));
    void *const kernelA = FillFftKernel(0.05640000104904175f, GenerateDistanceFalloffKernel8x8(0.9399999976158142f, waveKernelA));
    ApplyFft(kernelA, kernelB);
    FinalizeFft(0.0010000000474974513f, 0.0010000000474974513f);
    SetWaveLighting(0.10000000149011612f, {0.05979999899864197f, 0.9768000245094299f, 0.2054000049829483f});
    HLib::EnqueueTaskWithoutParameter(eAR01_ET_WAVE_AR01_Callback, 3, 2, static_cast<std::int32_t>(AREA_EVENT_TASK.name));
    SetMapModelVertexShaderType(10, 1);
    SetMapModelVertexShaderType(11, 1);
    eAR01_SetupSleepEvents(startParameters);
    ApplyWeatherRainAndRippleClip(rainClip);
    EV_ToggleCharacterFlag(a005);
    EV_DisableCharacterDisplay(a005);
    EV_SetCharacterAlphaEnabled(a005, true);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void AreaCleanup(int night) {
    FTBL.SetMapModelDataDefaultVertexShader();
    if (night) {
        FTBL.SetObjectFlagByIndex(4, 1);
        FTBL.SetObjectFlagByIndex(5, 0);
        FTBL.EV_lightLoad(SHEN_NAME4('0', '0', '0', '0'));
        FTBL.PushGlobalLightingProgram();
        FTBL.CheckIsArgEquZero(1, 1);
    } else {
        FTBL.SetObjectFlagByIndex(4, 0);
        FTBL.DebugLogToFileRemoved("IN-----------DAY\n");
        FTBL.EV_lightLoad(SHEN_NAME4('0', '0', '0', '1'));
        FTBL.AssignLightProgram(0);
        FTBL.ReinitializeLights(1);
        if (AR01GetInnSide()) {
            if (FTBL.GetCurrentWeather() == 0)
                FTBL.SetObjectFlagByIndex(5, 1);
            else
                FTBL.SetObjectFlagByIndex(5, 0);
            FTBL.EV_SetWeatherInstruction(0x780, 0);
        } else {
            FTBL.SetObjectFlagByIndex(5, 1);
            FTBL.ReinitializeLights(1);
            FTBL.SetLightFlagForIndex(0, 2);
            FTBL.SetLightEntryIndex(0, 1);
            FTBL.EV_SetWeatherInstruction(0x780, 1);
        }
    }
    AR01Audio(night);
}
#else
void eAR01_ApplyLightingAndAudio(std::int32_t nightTime) {
    EV_SetModelDataDefaultVertexShader();
    if (nightTime) {
        EV_SetObjectFlagByIndex(4, 1);
        EV_SetObjectFlagByIndex(5, 0);
        EV_lightLoad(nightLight);
        PushGlobalLightingProgram();
        CheckIsArgEquZero(1);
        EV_LoadAudio("AR01_000", 1);
        return;
    }

    EV_SetObjectFlagByIndex(4, 0);
    EV_lightLoad(dayLight);
    AssignLightProgram(0);
    EV_ReinitLights(1);
    std::int32_t fog = 0;
    if (EV_GetPlayerFlag(PlayerFlagReadMode::Internal, innAreaPlayerFlag)) {
        EV_SetObjectFlagByIndex(5, GetCurrentWeather() ? 0 : 1);
    } else {
        EV_SetObjectFlagByIndex(5, 1);
        EV_ReinitLights(1);
        EV_SetLightFlagForIndex(0, 2);
        EV_SetIndexForLightEntry(0, 1);
        fog = 1;
    }
    EV_SetWeatherInstruction(enableFogEffect, fog);
    EV_LoadAudio("AR01_000", 0);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void AR01Audio(int night) {
    if (night)
        FTBL.EV_LoadAudio("AR01_000", 1);
    else
        FTBL.EV_LoadAudio("AR01_000", 0);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void AR01MainLoop(void *data) {
#else
void eAR01_EVT_AR_mainloop_Callback(void *) {
#endif
    if (FTBL.ryoNotBusy())
#if defined(SHENMUE_EVENT_OVERLAY)
        AR01CheckSleep();
#else
        AR01_CheckSleep();
#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
void AR01ChangeInn(void *data) {
    int inside;
    FTBL.SetPlayerControlEnabled(0);
    inside = AR01GetInnSide();
    if (inside) {
        FTBL.DebugLogToFileRemoved("簡易宿泊所から出ました\n");
        FTBL.CopyMotionTransition(FTBL.scenFindMotionwork(RYO), &ar01Outside, 0x4000, 0, 0);
        AR01SetInnSide(0);
    } else {
        FTBL.DebugLogToFileRemoved("簡易宿泊所に入りました\n");
        FTBL.CopyMotionTransition(FTBL.scenFindMotionwork(RYO), &ar01Inside, 0, 0, 0);
        AR01SetInnSide(1);
    }
    FTBL.CopyMotionTransition(FTBL.scenFindMotionwork(RYO), 0, 0, 14, 0);
    FTBL.SetMotionTimeRelated(FTBL.scenFindMotionwork(RYO), 1, 5, 0xf002);
    FTBL.HLib_EnqueueTaskWithoutParameter(AR01ChangeInnWaitMotion, 6, 11, SHEN_NAME4('i', 'n', 'n', ' '));
    FTBL.SetScreenFilmFade(90, 0, 0, 0, 0, 255, 0, 0, 0);
}
#else
void Queue_eAR01_EVT_ChangeInn() {
    SetPlayerControlEnabled(0);
    const bool isInsideInn = EV_GetPlayerFlag(PlayerFlagReadMode::Internal, innAreaPlayerFlag) != 0;
    const Vector3 &targetPosition = isInsideInn ? outsideInnPosition : insideInnPosition;
    const std::uint16_t targetYaw = isInsideInn ? outsideInnYaw : insideInnYaw;
    const bool destinationIsInsideInn = !isInsideInn;

    MotionWork *const motionWork = g_playerRuntime.model ? g_playerRuntime.model->motionWork : nullptr;
    mtwkBeginPositionTransition(motionWork, targetPosition, targetYaw);

    SetAR01InnSide(destinationIsInsideInn);

    mtwkCompletePositionTransitionRequest(motionWork);
    HLib::EnqueueTaskWithoutParameter(eAR01_EVT_ChangeInn_Callback, 6, 0x0b, changeInnTaskToken);
    WaitForNextTask_0(GetCurrentAreaScreenFilmTask(), 1, 90);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void AR01ChangeInnWaitMotion(void *data) {
    if (!FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(RYO), 58, 1))
        FTBL.HLib_SetCurrentTaskTo(AR01ChangeInnPlace);
}
#else
void eAR01_EVT_ChangeInn_Callback(void *) {
    MotionWork *const motionWork = g_playerRuntime.model ? g_playerRuntime.model->motionWork : nullptr;
    if (motionWork && mtwkSetExtraFlag(motionWork, 58, 1) != 0) {
        return;
    }
    HLib::SetCurrentTaskTo(eAR01_EVT_ChangeInn2_Callback);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void AR01ChangeInnPlace(void *data) {
    if (!FTBL.filmCheckFadeTrackColour()) {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        EventDateTime dateTime;
#endif
#if defined(SHENMUE_TARGET_S2_DC_US) || defined(SHENMUE_TARGET_S2_DC_EU)
        Vector3 inside = {175.0f, 100.22f, 308.0f}, outside = {172.0f, 100.22f, 309.9f};
        Vector3i rotation = {0, 0, 0};
#endif
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.GetCurrentDateTime((DateTime *)&dateTime);
        if ((unsigned char)(dateTime.hour - 19) <= 5)
            AreaCleanup(1);
        else
            AreaCleanup(0);
#else
        if (FTBL.EV_GetShenmueFlag(255))
            AreaCleanup(1);
        else
            AreaCleanup(0);
#endif
        if (AR01GetInnSide()) {
#if defined(SHENMUE_TARGET_S2_DC_US) || defined(SHENMUE_TARGET_S2_DC_EU)
            FTBL.EV_AT_SetPos(RYO, 0x78000000, &inside);
            FTBL.GetScenarioCharacterEulerAngles(RYO, &rotation, 0x40000000);
#endif
            FTBL.SetScreenFilmFade(60, 255, 0, 0, 0, 0, 0, 0, 0);
        } else {
#if defined(SHENMUE_TARGET_S2_DC_US) || defined(SHENMUE_TARGET_S2_DC_EU)
            rotation.y = 0x4000;
            FTBL.EV_AT_SetPos(RYO, 0x78000000, &outside);
            FTBL.GetScenarioCharacterEulerAngles(RYO, &rotation, 0x40000000);
#endif
            FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        }
        FTBL.camCtrlSetFovTransitionTo(1);
        FTBL.HLib_SetCurrentTaskTo(AR01ChangeInnFinish);
    }
}
#else
void eAR01_EVT_ChangeInn2_Callback(void *) {
    if (DoesScreenFilmColourExist(GetCurrentAreaScreenFilmTask()))
        return;

    eAR01_ApplyLightingAndAudio(EV_GetShenmueFlag(nightTimeFlag) ? 1 : 0);

    const bool isInsideInn = EV_GetPlayerFlag(PlayerFlagReadMode::Internal, innAreaPlayerFlag) != 0;
    Vector3i rotation{};
    if (isInsideInn) {
        EV_AT_SetPos(ryo, EventTransformFlags::World | EventTransformFlags::AllAxes, insideInnPosition);
        GetScenarioCharacterEulerAngles(ryo, &rotation, EventTransformFlags::World);
        WaitForNextTask_0(GetCurrentAreaScreenFilmTask(), 0, 60);
    } else {
        EV_AT_SetPos(ryo, EventTransformFlags::World | EventTransformFlags::AllAxes, outsideInnPosition);
        GetScenarioCharacterEulerAngles(ryo, &rotation, EventTransformFlags::World);
        WaitForNextTask_0(GetCurrentAreaScreenFilmTask(), 0, 30);
    }
    EV_SetGlobalShadowLightingEnabled(!isInsideInn);

    camCtrlSetFovTransitionTo(true);
    HLib::SetCurrentTaskTo(eAR01_EVT_ChangeInn3_Callback);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void AR01ChangeInnFinish(void *data) {
    if (!FTBL.filmCheckFadeTrackColour()) {
#else
void eAR01_EVT_ChangeInn3_Callback(void *) {
    if (DoesScreenFilmColourExist(GetCurrentAreaScreenFilmTask()))
        return;
    {
#endif
        FTBL.SetPlayerControlEnabled(1);
        FTBL.HLib_DestroyCurrentTask();
    }
}

#if defined(SHENMUE_EVENT_OVERLAY)
void AR01CheckSleep(void) {
    if (AR01GetInnSide())
        AR01Sleep();
}
#else
void AR01_CheckSleep() {
    if (!EV_GetPlayerFlag(PlayerFlagReadMode::Internal, innAreaPlayerFlag)) {
        return;
    }

    if (shenTrySleepTrigger(&sleepTriggerBox) == 0) {
        if (EV_GetPlayerFlag(PlayerFlagReadMode::Internal, forcedSleepPlayerFlag)) {
            sleepLatch = 1;
            return;
        }
        if (sleepLatch == 0 || !ryoNotBusy())
            return;
    }

    sleepLatch = 0;
    EV_stepSetFlags(0, 0);
    Queue_eAR01_EVT_CallSleepEvent2();
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void AR01SetInnSide(int inside) {
    if (inside) {
        int params[2];
        params[0] = 1;
        params[1] = 0;
        FTBL.camCtrlUtil(17, (int)params);
    } else {
        int params[2];
        params[0] = 0;
        params[1] = 0;
        FTBL.camCtrlUtil(17, (int)params);
        FTBL.EV_EnableCharacterDisplay(RYO);
    }
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    ar01InsideInn = inside;
#else
    FTBL.EV_SetPlayerFlag(12, 2045, inside);
#endif
}
#else
void SetAR01InnSide(bool insideInn) {
    camCtrlSetContext(insideInn ? 1 : 0, 0);
    if (!insideInn) {
        EV_EnableCharacterDisplay(ryo);
    }
    EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, innAreaPlayerFlag, insideInn);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
int AR01GetInnSide(void) { return FTBL.EV_GetPlayerFlag(11, 2045); }
#endif
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void AR01Wave(void *data) {
    void *model;
    unsigned char *weather = (unsigned char *)FTBL.GetInterpolatedWeatherValues();
    unsigned int *colours = (unsigned int *)(weather + 0x34);
    float r = (unsigned char)(colours[7] >> 16) / 255.0f, g = (unsigned char)(colours[7] >> 8) / 255.0f, b = weather[0x50] / 255.0f;
    float sr = (unsigned char)(colours[5] >> 16) / 255.0f, sg = (unsigned char)(colours[5] >> 8) / 255.0f, sb = weather[0x48] / 255.0f;
    r *= 0.3607f;
    g *= 0.3725f;
    b *= 0.4352f;
    sr *= 0.2549f;
    sg *= 0.38f;
    sb *= 0.2862f;
    {
        float power = 42.54f;
        FTBL.BuildLightingTableFrom(1, 1.0f, 1.0f, r, g, b, sr, sg, sb, power, 1.0f);
    }
    FTBL.nlSetTexanimUV(0.0002f, 0.0002f);
    FTBL.RecursiveApplyTexAnimUVs(FTBL.GetMapModelRoot(9));
    FTBL.CalculateFieldCollision(*(void **)(*(char **)((char *)FTBL.GetMapModelRoot(8) + 44) + 40));
    model = FTBL.GetMapModelRoot(9);
    FTBL.TransformFieldCollisionForModel(model);
}
#else
void eAR01_ET_WAVE_AR01_Callback(void *) {
    const std::array<std::uint32_t, 2> colours = GetWeatherWaveColours();
    const std::uint32_t specular = colours[0], diffuse = colours[1];
    BuildWaveLightingTable(1, 1.0f, 1.0f,
                           {static_cast<float>((diffuse >> 16) & 255U) / 255.0f * 0.75f, static_cast<float>((diffuse >> 8) & 255U) / 255.0f * 0.75f,
                            static_cast<float>(diffuse & 255U) / 255.0f * 0.8999999761581421f},
                           {static_cast<float>((specular >> 16) & 255U) / 255.0f * 0.3100000023841858f,
                            static_cast<float>((specular >> 8) & 255U) / 255.0f * 0.3100000023841858f,
                            static_cast<float>(specular & 255U) / 255.0f * 0.30000001192092896f},
                           42.540000915527344f, 1.0f);
    SetTextureAnimationUV(0.00019999999494757503f, 0.00019999999494757503f);
    ApplyTextureAnimationResource(9);
    SetMapModelSlotEnabled(8, 0);
    SetMapModelSlotEnabled(9, 0);
    AdvanceWaterTextureAnimation();
}
#endif

#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || defined(SHENMUE_AREA_AR01_SLEEP)
#if defined(SHENMUE_EVENT_OVERLAY)
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void AR01SetupSleep(void) {}
#else
void AR01SetupSleep(unsigned int parameters) {
    sleepTriggerBox.state = 1;
    if (!parameters && g_entryPoint == 86) {
        FTBL.EV_SetPlayerFlag(12, 957, 1);
        FTBL.EV_stepSetFlags(500, 0);
        if (FTBL.shenGetMinutesUntilNextFrameMinute()) {
            FTBL.DebugLogToFileRemoved("sleep:スーパ乞食夜中の説教開始\n");
            FTBL.EV_setHoldStatesFlags(2);
            FTBL.EV_setHoldStatesFlags(1);
            areaFlags |= 1;
            sleepTriggerBox.state = 1;
        } else {
            FTBL.DebugLogToFileRemoved("sleep:おとなしく寝る\n");
            areaFlags |= 1;
            sleepTriggerBox.state = 1;
        }
        AR01SleepPrompt(0);
    } else if (parameters) {
        if (FTBL.EV_GetPlayerFlag(11, 1022)) {
            FTBL.DebugLogToFileRemoved("sleep:アイコンより復帰\n");
            areaFlags |= 1;
            sleepLatch = 0;
            AR01SleepPrompt(0);
        } else
            FTBL.DebugLogToFileRemoved("sleep:通常セーブ復帰\n");
    } else
        FTBL.DebugLogToFileRemoved("sleep:通常シーンチェンジ\n");
}
#endif
#else
void eAR01_SetupSleepEvents(std::uint32_t startParameters) {
    sleepTriggerBox.state = 1;
    if (startParameters) {
        if (EV_GetPlayerFlag(PlayerFlagReadMode::Internal, sleepPromptActivePlayerFlag)) {
            areaFlags |= AreaFlag_KeepPlayerControlLocked;
            sleepLatch = 0;
            Queue_eAR01_EVT_CallSleepEvent2();
        }
    } else if (g_entryPoint == 86) {
        EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, forcedSleepPlayerFlag, 1);
        EV_stepSetFlags(0, 500);
        if (shenGetMinutesUntilNextFrameMinute()) {
            EV_setHoldStatesFlags(2);
            EV_setHoldStatesFlags(1);
        }
        areaFlags |= AreaFlag_KeepPlayerControlLocked;
        sleepTriggerBox.state = 1;
        Queue_eAR01_EVT_CallSleepEvent2();
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void AR01Sleep(void) {
    if (FTBL.EV_GetPlayerFlag(11, 957))
        sleepLatch = 1;
    else if (shenTrySleepTrigger(&sleepTriggerBox)) {
        sleepLatch = 0;
        AR01SleepPrompt(0);
    } else if (sleepLatch) {
        sleepLatch = 0;
        AR01SleepPrompt(0);
    }
}
#else
void AR01Sleep(void) {
    if (shenTrySleepTrigger(&sleepTriggerBox)) {
        sleepLatch = 0;
        FTBL.EV_stepSetFlags(0, 0);
        AR01SleepPrompt(0);
    } else {
        if (FTBL.EV_GetPlayerFlag(11, 957))
            sleepLatch = 1;
        else if (sleepLatch && FTBL.ryoNotBusy()) {
            sleepLatch = 0;
            FTBL.EV_stepSetFlags(0, 0);
            AR01SleepPrompt(0);
        }
    }
}
#endif
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void AR01SleepPrompt(void *data) {
    int params[2];
    DisableSleepControl();
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(RYO), 0xf002, 0);
    params[0] = 1;
    params[1] = 0;
    FTBL.camCtrlUtil(17, (int)params);
    FTBL.HLib_EnqueueTaskWithoutParameter(AR01SleepPromptCallback, 4, 11, SLEEP_EVENT_TASK);
}
#else
void Queue_eAR01_EVT_CallSleepEvent2() {
    SetPlayerControlEnabled(0);
    EV_setHoldStatesFlags(0);
    mtwkRequestMotion(FindMotionWork(ctrlGetScenarioChara(ryo)), 0xf002, MotionRegion::LowerBody);
    CameraUtilityParameters parameters{1, 0};
    camCtrlUtil(CameraUtilityMode::ForceSearchCam, reinterpret_cast<std::intptr_t>(&parameters));
    HLib::EnqueueTaskWithoutParameter(eAR01_EVT_CallSleepEvent2_Callback, 4, 0x0b, static_cast<std::int32_t>(SLEEP_EVENT_TASK.name));
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void AR01SleepPromptCallback(void *data) { QueueSleepCallback(AR01LoadSleepPackage, AR01CancelSleep, 501, 2); }
#else
void eAR01_EVT_CallSleepEvent2_Callback(void *) { QueueSleepCallback(eAR01_SleepData_LoadPak, eAB00_EVT_SleepEvent_SleepFunc2, 501); }
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void AR01LoadSleepPackage(void) {
#else
void eAR01_SleepData_LoadPak(void *) {
    constexpr shen_name actors[]{shen_name{}};
#endif
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.EV_SetPlayerFlag(12, 957, 0);
    sleepLatch = 0;
    FTBL.EV_stepSetFlags(0, 0);
#endif
    FTBL.EV_NPC_NewLoadSw_0(0);
    FTBL.EV_ResetFreeTalkFlags();
#if defined(SHENMUE_EVENT_OVERLAY)
    QueueSleepPackageActors("SLEP", ar01SleepActors, AR01StartSleepAuthor);
#else
    QueueSleepPackageActors("SLEP", actors, eAR01_SleepData_StartSleepAuthor);
#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
void AR01StartSleepAuthor(void) {
    shen_name authors[] = {SHEN_NAME4('S', 'L', 'P', '0'), SHEN_NAME4('S', 'L', 'P', '1'), SHEN_NAME4('S', 'L', 'P', '2')};
    FTBL.EV_LoadCutsceneFromCurrentScene("0006A000");
    FTBL.EV_spmBeginSampleExecute(0);
    FTBL.SetPlayerGameFlags(4, 0);
    QueueRandomSleepAuthor(authors, 3, AR01SelectBadEnding, 0);
}
#else
void eAR01_SleepData_StartSleepAuthor(void *) {
    constexpr shen_name authors[]{SHEN_NAME(SLP0), SHEN_NAME(SLP1), SHEN_NAME(SLP2)};
    EV_LoadCutsceneFromCurrentScene("0006A000");
    EV_spmBeginSampleExecute();
    SetPlayerGameFlags(PlayerGameFlagMode::Bit5, nullptr);
    sleepEventData.flags = 0;
    sleepEventData.continuation = eAR01_SleepData_SelectBadEnding;
    sleepCurrentAuthor = authors[shenGetRandomInt32(3)];
    if ((sleepEventData.flags & 1U) != 0)
        SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    if ((sleepEventData.flags & 0x40U) == 0) {
        sleepEventData.savedFilmBars = static_cast<std::int32_t>(EV_authSceneCtrl(AuthSceneCtrl::GetFilmBarsActive));
        EV_authSceneCtrl(AuthSceneCtrl::HideFilmBars);
    }
    EV_authSceneCtrl((sleepEventData.flags & 0x20U)   ? AuthSceneCtrl::DisallowSkipAuthor
                     : (sleepEventData.flags & 0x80U) ? AuthSceneCtrl::AllowSkipAuthor
                                                      : AuthSceneCtrl::UnusedAuthorFlag);
    EV_authSceneCtrl(static_cast<AuthSceneCtrl>(static_cast<std::int32_t>(sleepCurrentAuthor.name)));
    HLib::SetCurrentTaskTo(SleepAuthorWaitCallback);
    if (sleepCurrentAuthor.name == SHEN_NAME(SLP2))
        snapAssignFrmCntFlags(136, 120);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void AR01SelectBadEnding(void) {
    ((void (*)(SleepContinuation, unsigned int))SelectBadEndingState)(AR01StartWakeAuthor, 4);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.Queue_ST_LoadTitleFadeIn(SHEN_NAME4('A', 'R', 'K', '0'));
#endif
}
#else
void eAR01_SleepData_SelectBadEnding(void *) { SelectBadEndingState(eAR01_SleepData_StartWakeAuthor); }
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void AR01StartWakeAuthor(void) {
    shen_name authors[] = {SHEN_NAME4('W', 'U', 'P', '0'), SHEN_NAME4('W', 'U', 'P', '1'), SHEN_NAME4('W', 'U', 'P', '2')};
    AreaCleanup(0);
    QueueRandomSleepAuthor(authors, 3, AR01PlaceAfterWake, 0);
}
#else
void eAR01_SleepData_StartWakeAuthor(void *) {
    constexpr shen_name authors[]{SHEN_NAME(WUP0), SHEN_NAME(WUP1), SHEN_NAME(WUP2)};
    eAR01_ApplyLightingAndAudio(0);
    sleepEventData.flags = 0;
    sleepEventData.continuation = eAR01_SleepData_PlaceAfterWake;
    sleepCurrentAuthor = authors[shenGetRandomInt32(3)];
    if ((sleepEventData.flags & 1U) != 0)
        SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    if ((sleepEventData.flags & 0x40U) == 0) {
        sleepEventData.savedFilmBars = static_cast<std::int32_t>(EV_authSceneCtrl(AuthSceneCtrl::GetFilmBarsActive));
        EV_authSceneCtrl(AuthSceneCtrl::HideFilmBars);
    }
    EV_authSceneCtrl((sleepEventData.flags & 0x20U)   ? AuthSceneCtrl::DisallowSkipAuthor
                     : (sleepEventData.flags & 0x80U) ? AuthSceneCtrl::AllowSkipAuthor
                                                      : AuthSceneCtrl::UnusedAuthorFlag);
    EV_authSceneCtrl(static_cast<AuthSceneCtrl>(static_cast<std::int32_t>(sleepCurrentAuthor.name)));
    HLib::SetCurrentTaskTo(SleepAuthorWaitCallback);
    if (sleepCurrentAuthor.name == SHEN_NAME(SLP2))
        snapAssignFrmCntFlags(136, 120);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void AR01PlaceAfterWake(void) {
    Vector3 position = {180.9f, 100.22f, 309.5f};
    Vector3i rotation = {0, 10922, 0};
    SHENMUE_EVENT_USE(&rotation);
    FTBL.SetPlayerGameFlags(4, 1);
    FTBL.camCtrlSetFovTransitionTo(1);
    FTBL.camCtrlSetState(0);
    FTBL.EV_SetCharaControllerFlags(RYO, 1, 1);
    FTBL.EV_SetCharaControllerFlags(RYO, 2, 1);
    FTBL.EV_SetCharaControllerFlags(RYO, 3, 1);
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(RYO), 71, 0, 0);
    FTBL.EV_AT_SetPos(RYO, 0x38000000, &position);
    FTBL.EV_AT_SetAngY_0(RYO, 0x38000000, &rotation, 0);
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(RYO), 0xf002, 0);
    QueueSleepMemo(AR01FinishSleep, 1);
}
#else
void eAR01_SleepData_PlaceAfterWake(void *) {
    using enum CameraState;
    SetPlayerGameFlags(PlayerGameFlagMode::Bit5, reinterpret_cast<void *>(1));
    camCtrlSetFovTransitionTo(true);
    camCtrlSetState(Init);
    EV_SetCharaControllerFlags(ryo, CCMF_UpdateHeight, NpcCharacterControllerState::Enabled);
    EV_SetCharaControllerFlags(ryo, CCMF_ApplyGravity, NpcCharacterControllerState::Enabled);
    EV_SetCharaControllerFlags(ryo, CCMF_UpdateHeight | CCMF_ApplyGravity, NpcCharacterControllerState::Enabled);
    mtwkSetRegionFlag(FindMotionWork(ctrlGetScenarioChara(ryo)), 71, 0, MotionRegion::LowerBody);
    EV_AT_SetPos(ryo, EventTransformFlags::AllAxes, {180.89999f, 100.22f, 309.5f});
    EV_AT_SetAngY(ryo, EventTransformFlags::AllAxes, {0, 10922, 0});
    mtwkRequestMotion(FindMotionWork(ctrlGetScenarioChara(ryo)), 0xf002, MotionRegion::LowerBody);
    sleepEventData.flags = 1;
    sleepEventData.continuation = eAR01_SleepData_Finish;
    SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    RefreshPadTask(2, 1);
    HLib::SetCurrentTaskTo(SleepMemoWaitCallback);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void AR01FinishSleep(void) {
#else
void eAR01_SleepData_Finish(void *) {
#endif
    FTBL.EV_LoadCutsceneFromCurrentScene("AR01");
    FTBL.EV_LoadAudio(
#if defined(SHENMUE_EVENT_OVERLAY) && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        ar01AudioName,
#else
        "AR01_000",
#endif
        0);
    FTBL.EV_spmBeginSampleExecute(0);
    FreeSleepPackageActors();
#if defined(SHENMUE_EVENT_OVERLAY)
    EnableSleepControl();
#else
    SetPlayerControlEnabled(1);
    EV_setHoldStatesFlags(1);
#endif
    FTBL.EV_NPC_NewLoadSw_0(1);
    FTBL.HLib_DestroyCurrentTask();
}

#if defined(SHENMUE_EVENT_OVERLAY)
void AR01CancelSleep(void) {
    EnableSleepControl();
    FTBL.EV_NPC_NewLoadSw_0(1);
    FTBL.HLib_DestroyCurrentTask();
}
#endif

#endif

#if defined(SHENMUE_EVENT_OVERLAY)
#if defined(SHENMUE_AREA_AR01_SLEEP)
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
const char ar01AudioName[] = "AR01_000";
#endif
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
unsigned char sleepLatch = 0;
#endif
SleepTriggerBox sleepTriggerBox = {
    {177.0f, 90.0f, 305.0f},
    {187.2f, 90.0f, 305.0f, 177.0f, 110.0f, 313.0f},
    {187.2f, 110.0f, 313.0f},
    {180.61f, 101.0f, 311.07f},
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    0
#else
    1
#endif
};
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
int ar01SleepReserved = 0;
#endif
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
unsigned char sleepLatch = 0;
#endif
shen_name ar01SleepActors[] = {0};

#else
float ar01RainClip[] = {188.0f, 302.0f, 190.0f, 316.0f, 169.0f, 313.0f, 172.0f, 301.0f, 99.0f, 110.0f};
const void *ar01MapCallbacks[] = {AR01ChangeInn, (void *)85, 0, 0, (void *)0xffffffff, 0};
Vector3 ar01Inside = {175.0f, 100.22f, 308.0f}, ar01Outside = {172.0f, 100.22f, 309.9f};

#endif
#else
void QueueAR01InnMapEvent(std::uintptr_t) { Queue_eAR01_EVT_ChangeInn(); }

void eAR01_EVT_Init() {
    waveDistance.fill(std::byte{});
    waveKernelA.fill(std::byte{});
    waveKernelB.fill(std::byte{});
    sleepLatch = 0;
}

void eAR01_EVT_Cleanup(std::int32_t nightTime, std::uint32_t) { eAR01_ApplyLightingAndAudio(nightTime); }

} // namespace

const GameplayAreaDefinition areaAR01GameplayDefinition{SHEN_NAME(AR01), 0, eAR01_EVT_Init, eAR01_EVT_Main, eAR01_EVT_Cleanup};

} // namespace shenmue::s2::areas

#endif
