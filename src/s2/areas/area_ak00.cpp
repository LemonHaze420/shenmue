#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/debug.hpp"
#include "s2/areas/area_ak00.hpp"
#include "s2/areas/area_gambling.hpp"
#include "s2/field_collision.hpp"
#include "s2/map_assets.hpp"
#include "s2/pati.hpp"
#include "s2/sound_program.hpp"
#include "s2/weather.hpp"
#include "s2/lighting.hpp"

#include "s2/character.hpp"
#include "s2/date_time.hpp"
#include "s2/event_runtime.hpp"
#include "s2/hlib.hpp"
#include "s2/map_control.hpp"
#include "s2/player.hpp"
#include "s2/world_render.hpp"
#include "common/math.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <span>

namespace shenmue::s2::areas {
namespace {

constexpr std::int32_t nightTimeFlag = 0xff;
constexpr std::int32_t suppressAudioFlag = 0x51;
constexpr std::int32_t bikeStoryFlag = 0x3b2;
constexpr std::int16_t suppressWavePlayerFlag = 2228;
constexpr shen_name defaultLight{SHEN_NAME(0000)};
constexpr shen_name ryo{SHEN_NAME(RYO_)};
constexpr shen_name bike{SHEN_NAME(bike)};
constexpr shen_name waveTaskToken{SHEN_NAME(wave)};

struct AK00State {
    std::array<std::byte, 0x100> distanceWork{};
    std::array<std::byte, 0x100> firstKernelWork{};
    std::array<std::byte, 0x100> secondKernelWork{};
    std::int32_t initializing{};
};

AK00State state{};

void SetBikeEnabledForStoryFlag() {
    const bool enabled = EV_GetShenmueFlag(bikeStoryFlag) != 0;
    if (!ctrlGetScenarioChara(bike))
        return;

    if (enabled) {
        EnsureScenarioCharacterDraw(bike);
        EnableScenarioCharacterDisplay(bike);
        ToggleFlagOnFieldEntity(bike, 1);
    } else {
        DisableScenarioCharacterDisplay(bike);
        ToggleScenarioCharacterFlag(bike);
        ToggleFlagOnFieldEntity(bike, 0);
    }
}

bool IsPlayerInAK00ShadowRegion() {
    const auto *const control = static_cast<const MapControlData *>(HLib::GetTaskParameter(g_mapControlTask));
    if (!control->ryo)
        return false;

    Vector3 location{};
    plymUpdatePlayerSearchLocation(&location);
    return location.y < 97.0f && location.x > 270.0f && location.x < 280.0f && location.z > 250.0f && location.z < 270.0f;
}

void UpdateAK00Wave(void *) {
    SetGlobalShadowFadeRequested(IsPlayerInAK00ShadowRegion());
    if (EV_GetPlayerFlag(PlayerFlagReadMode::Internal, suppressWavePlayerFlag) != 0) {
        return;
    }

    bool update = state.initializing != 0;
    DateTime dateTime{};
    shenGetCurrentDateTime(dateTime);
    if ((dateTime.minute & 7) == 0 && dateTime.second == 0)
        update = true;

    if (!update) {
        Vector3 playerPosition{};
        EV_GetCharaPosition(ryo, CHARACTER_TRANSLATION_ROOT, &playerPosition, EventTransformFlags::World);
        update = playerPosition.x <= 246.5f;
    }
    if (!update)
        return;

    GetInterpolatedWeatherValues();
    const auto colours = GetWeatherWaveColours();
    const std::uint32_t specular = colours[0], diffuse = colours[1];
    BuildWaveLightingTable(1, 1.0f, 1.0f,
        {static_cast<float>((diffuse >> 16) & 255U) / 255.0f * 0.75f, static_cast<float>((diffuse >> 8) & 255U) / 255.0f * 0.75f,
            static_cast<float>(diffuse & 255U) / 255.0f * 0.8999999761581421f},
        {static_cast<float>((specular >> 16) & 255U) / 255.0f * 0.3100000023841858f, static_cast<float>((specular >> 8) & 255U) / 255.0f * 0.3100000023841858f,
            static_cast<float>(specular & 255U) / 255.0f * 0.30000001192092896f},
        42.540000915527344f, 1.0f);
    SetMapModelSlotEnabled(3, 0);
    SetMapModelSlotEnabled(4, 0);
    AdvanceWaterTextureAnimation();
}

void ConfigureAK00Fft() {
    GenerateFFT(2.0f);
    FillFftDistance(FillFftKernel(10.0f, GenerateDistanceFalloffRowMajor(2.0820000171661377f, state.distanceWork)));
    void *const secondKernel = FillFftKernel(0.03500000014901161f, GenerateDistanceFalloffKernel8x8(0.9520000219345093f, state.secondKernelWork));
    void *const firstKernel = FillFftKernel(0.05640000104904175f, GenerateDistanceFalloffKernel8x8(0.9399999976158142f, state.firstKernelWork));
    ApplyFft(firstKernel, secondKernel);
    FinalizeFft(0.0010000000474974513f, -0.0010000000474974513f);
}

void ApplyAK00LightingAndAudio(std::int32_t afternoon) {
    if (afternoon != 0) {
        EV_lightLoad(defaultLight);
        PushGlobalLightingProgram();
        CheckIsArgEquZero(1);
        EV_SetObjectFlagByIndex(7, 1);
        EV_SetObjectFlagByIndex(6, 0);
    } else {
        EV_ReinitLights(1);
        EV_SetLightFlagForIndex(0, 2);
        EV_SetIndexForLightEntry(0, 1);
        EV_SetObjectFlagByIndex(7, 0);
        EV_SetObjectFlagByIndex(6, 1);
    }
    SetBikeEnabledForStoryFlag();

    if (state.initializing == 0 && EV_GetShenmueFlag(suppressAudioFlag) == 0) {
        EV_LoadAudio("AK00_000", afternoon != 0 ? 1 : 0);
    }
}

} // namespace

void AreaAK00Init() {
    state = {};
}

#else
#include "s2/areas/area_ak00.hpp"
#include "s2/areas/area_gambling.hpp"
#include "s2/event_queued_dc.h"
static float ak00DistanceFalloff[64];
static float ak00FirstKernel[64];
static float ak00SecondKernel[64];
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
static int ak00InitFlag;
#endif
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void AreaMain(unsigned int parameters) {
    Vector3 direction;
    void *firstKernel;
    void *secondKernel;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    ak00InitFlag = 1;
#endif
    if (FTBL.EV_GetShenmueFlag(255))
        AreaCleanup(1);
    else
        AreaCleanup(0);
#else
void AreaAK00Main(std::uint32_t) {
    state.initializing = 1;
    ResetSoundProgramPhaseFlags(1);
    ApplyAK00LightingAndAudio(EV_GetShenmueFlag(nightTimeFlag));
#endif
    InitPati();
    SetGamble();
#if defined(SHENMUE_EVENT_OVERLAY)
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    SetBikeEnabledForStoryFlag();
#endif
    FTBL.GenerateFFT(2.0f);
    FTBL.fft_fill_dist(FTBL.fft_fill_krn(10.0f, FTBL.generate_distance_falloff_row_major(2.082f, ak00DistanceFalloff)));
    firstKernel = FTBL.fft_fill_krn(0.0564f, FTBL.generate_distance_falloff_kernel_8x8(0.94f, ak00FirstKernel));
    secondKernel = FTBL.fft_fill_krn(0.035f, FTBL.generate_distance_falloff_kernel_8x8(0.952f, ak00SecondKernel));
    FTBL.fft_bins_load_pairwise_tables(firstKernel, secondKernel);
    FTBL.FFTUtil(0.001f, -0.001f);
    direction.x = 0.0598f;
    direction.y = 0.9768f;
    direction.z = 0.2054f;
    FTBL.set_lighting_flags(0.1f, &direction);
    FTBL.HLib_EnqueueTaskWithoutParameter((HLibTaskCallback)UpdateAK00Wave, 3, 2, SHEN_NAME4('w', 'a', 'v', 'e'));
    FTBL.SetMapModelVertexShaderType(3, 1);
    FTBL.SetMapModelVertexShaderType(4, 1);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    UpdateAK00Wave();
    ak00InitFlag = 0;
#endif
#else
    InitializeWaterTextureAnimation(4);
    ConfigureAK00Fft();
    SetWaveLighting(0.1f, Vector3{0.05979999899864197f, 0.9768000245094299f, 0.2054000049829483f});
    HLib::EnqueueTaskWithoutParameter(UpdateAK00Wave, 3, 2, static_cast<std::int32_t>(waveTaskToken.name));
    SetMapModelVertexShaderType(3, 1);
    SetMapModelVertexShaderType(4, 1);
    UpdateAK00Wave(nullptr);
    state.initializing = 0;
    SetMainMapMinimumModelHeight(100.0f);
#endif
}

#if defined(SHENMUE_EVENT_OVERLAY)
void AreaCleanup(int afternoon) {
    if (afternoon) {
        FTBL.EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
        FTBL.PushGlobalLightingProgram();
        FTBL.CheckIsArgEquZero(1, 1);
        FTBL.SetObjectFlagByIndex(7, 1);
        FTBL.SetObjectFlagByIndex(6, 0);
    } else {
        FTBL.ReinitializeLights(1);
        FTBL.SetLightFlagForIndex(0, 2);
        FTBL.SetLightEntryIndex(0, 1);
        FTBL.SetObjectFlagByIndex(7, 0);
        FTBL.SetObjectFlagByIndex(6, 1);
    }
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    SetBikeEnabledForStoryFlag();
    if (!ak00InitFlag)
#endif
        AK00LoadAudio(afternoon);
}
void AK00LoadAudio(int afternoon) {
    if (!FTBL.EV_GetShenmueFlag(0x51)) {
        if (afternoon)
            FTBL.EV_LoadAudio("AK00_000", 1);
        else
            FTBL.EV_LoadAudio("AK00_000", 0);
    }
}
void UpdateAK00Wave(void) {
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    Vector3 position;
    EventDateTime dateTime;
    int applyFrame;
#endif
    unsigned char *weather;
    unsigned int *colours;
    float diffuseR, diffuseG, diffuseB, specularR, specularG, specularB, specularPower;
    void *model;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (FTBL.EV_GetPlayerFlag(11, 2228))
        return;
    applyFrame = ak00InitFlag;
    FTBL.GetCurrentDateTime((DateTime *)&dateTime);
    if ((dateTime.minute & 7) == 0 && dateTime.second == 0)
        applyFrame = 1;
    if (!applyFrame) {
        FTBL.GetCharaPosition(SHEN_NAME4('R', 'Y', 'O', '_'), 0xffffffffU, &position, 0x40000000);
        if (position.x > 246.5f)
            return;
    }
#endif
    weather = (unsigned char *)FTBL.GetInterpolatedWeatherValues();
    colours = (unsigned int *)(weather + 52);
    diffuseR = (unsigned char)(colours[7] >> 16) / 255.0f;
    diffuseG = (unsigned char)(colours[7] >> 8) / 255.0f;
    diffuseB = (unsigned char)colours[7] / 255.0f;
    specularR = (unsigned char)(colours[5] >> 16) / 255.0f;
    specularG = (unsigned char)(colours[5] >> 8) / 255.0f;
    specularB = (unsigned char)colours[5] / 255.0f;
    diffuseR *= 0.3607f;
    diffuseG *= 0.3725f;
    diffuseB *= 0.4352f;
    specularR *= 0.2549f;
    specularG *= 0.38f;
    specularR *= 0.2549f;
    specularB *= 0.2862f;
    specularPower = 42.54f;
    FTBL.BuildLightingTableFrom(1, 1.0f, 1.0f, diffuseR, diffuseG, diffuseB, specularR, specularG, specularB, specularPower, 1.0f);
    FTBL.CalculateFieldCollision(*(void **)(*(char **)((char *)FTBL.GetMapModelRoot(3) + 44) + 40));
    model = FTBL.GetMapModelRoot(4);
    FTBL.TransformFieldCollisionForModel(model);
    FTBL.nlSetTexanimUV(0.00005f, 0.00005f);
    FTBL.RecursiveApplyTexAnimUVs(FTBL.GetMapModelRoot(4));
}
void SetBikeEnabledForStoryFlag(void) {
    if (FTBL.EV_GetShenmueFlag(0x3b2)) {
        if (FTBL.DoesScenarioCharacterExist(SHEN_NAME4('b', 'i', 'k', 'e'))) {
            FTBL.EV_EnsureCharacterDraw(SHEN_NAME4('b', 'i', 'k', 'e'));
            FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('b', 'i', 'k', 'e'));
            FTBL.ToggleFlagOnFieldEntity(SHEN_NAME4('b', 'i', 'k', 'e'), 1);
        }
    } else {
        if (FTBL.DoesScenarioCharacterExist(SHEN_NAME4('b', 'i', 'k', 'e'))) {
            FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('b', 'i', 'k', 'e'));
            FTBL.EV_ToggleCharacterFlag(SHEN_NAME4('b', 'i', 'k', 'e'));
            FTBL.ToggleFlagOnFieldEntity(SHEN_NAME4('b', 'i', 'k', 'e'), 0);
        }
    }
}
#else
void AreaAK00Cleanup(std::int32_t afternoon, std::uint32_t) {
    ApplyAK00LightingAndAudio(afternoon);
}

const GameplayAreaDefinition areaAK00GameplayDefinition{SHEN_NAME(AK00), 0, AreaAK00Init, AreaAK00Main, AreaAK00Cleanup};

} // namespace shenmue::s2::areas
#endif
