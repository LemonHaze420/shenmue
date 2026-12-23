#include "s2/weather_wind_dc.hpp"
#include "s2/legacy_sprite_types.hpp"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "s2/hlib.hpp"
#include "platform/dc/runtime_arithmetic.hpp"
#include "platform/dc/sdk.hpp"
#include <cmath>

namespace shenmue {
namespace s2 {

// @verified - d
void BuildWindMappingTable(float *table) {
    for (std::int32_t column = 0; column < 9; ++column) {
        std::int32_t sector = 0;
        float cumulative = 0.0f;
        for (; sector < 16; ++sector) {
            cumulative += windDirectionWeights[sector * 9 + column];
            table[sector * 9 + column] = cumulative;
        }
    }
}

// @verified - d
std::int32_t MapWindToImpulseIndex(float sampledSpeed, const float *table) {
    const float scaled = sampledSpeed * 30.0f;
    std::int32_t column;
    column = static_cast<std::int32_t>(scaled);
    if (column > 8)
        column = 8;
    const float target = dc::sdk::RandomFloat() * table[135 + column];
    std::int32_t sector = 0;
    while (sector < 16 && !(target < table[sector * 9 + column]))
        ++sector;
    return (sector - 1) * 0x1000;
}

// @verified - d
float SampleWindFromProfile(float baseSpeed, const float *profile) {
    if (!(baseSpeed > 0.0f))
        return 0.0f;
    float impulse = SampleWindImpulse() - 0.35f;
    if (impulse < 0.0f)
        impulse = 0.0f;
    impulse += impulse;
    if (impulse > 1.0f)
        impulse = 1.0f;
    const float threshold = impulse * (totalWindProfileWeight + 1.0f);
    std::int32_t band = 0;
    float cumulative = 0.0f;
    for (band = 0; band < 48; ++band) {
        cumulative += profile[band];
        if (cumulative > threshold)
            break;
    }
    if (band >= 48) {
        const float overflow =
            (((threshold - totalWindProfileWeight) / ((totalWindProfileWeight + 1.0f) - totalWindProfileWeight)) * 80.0f) * baseSpeed * 0.1f;
        float limit = 0.6666667f;
        if (limit > overflow)
            return overflow;
        return limit;
    }
    return static_cast<float>(band - 1) * baseSpeed * 0.1f;
}

// @verified - d
void InitWeibullResources() {
    windProfileSamples = static_cast<float *>(HLib::AllocateTaskData(0xc0, WEATHER_WIND_PROFILE_STORAGE));
    GenerateWeibullProfile(windProfileSamples, 48, 1.78f, 4.8f);
    std::int32_t index = 0;
    float total = 0.0f;
    for (; index < 48; ++index)
        total += windProfileSamples[index];
    totalWindProfileWeight = total;
    windMappingTable = static_cast<float *>(HLib::AllocateTaskData(0x240, WEATHER_WIND_MAPPING_STORAGE));
    BuildWindMappingTable(windMappingTable);
    windImpulseLut = static_cast<float *>(HLib::AllocateTaskData(0x400, WEATHER_WIND_IMPULSE_STORAGE));
    AllocateTMP0_TMP1(windImpulseLut, 256, 13);
    windImpulseLut[0] = 0.0f;
    windImpulseLutIndex = 0;
}

void ZeroWordRange(std::uint32_t *word, std::uint32_t *last);

// @verified - d
WeatherWind *AllocateWIND() {
    WeatherWind *const wind = static_cast<WeatherWind *>(HLib::AllocateTaskData(sizeof(WeatherWind), WEATHER_WIND_STORAGE));
    if (!wind)
        return 0;
    ZeroWordRange(reinterpret_cast<std::uint32_t *>(wind), reinterpret_cast<std::uint32_t *>(&wind->cooldownFramesRemaining));
    SetWindScaleDenominator(wind, 55.65140152f);
    return wind;
}

// @verified - d
void FreeWIND(WeatherWind *wind) {
    if (wind)
        HLib::FreeTaskData(wind);
}

// @verified - d
void ResetWind(WeatherWind *wind) {
    if (!wind)
        return;
    wind->outputPhase = wind->targetPhase = wind->requestedPhase = 0;
    wind->phaseFramesRemaining = 0;
    wind->sampledWindSpeed = wind->currentWindSpeed = wind->requestedWindSpeed = 0.0f;
    wind->cooldownFramesRemaining = 0;
    wind->windDirection.x = 0.0f;
    wind->windDirection.y = 0.0f;
    wind->windDirection.z = 0.0f;
}

// @verified - d
void UpdateWindWithSpeed(WeatherWind *wind) {
    if (!wind)
        return;
    if (wind->requestedPhase != wind->targetPhase) {
        if (wind->phaseFramesRemaining <= 0) {
            wind->targetPhase = wind->requestedPhase;
        } else {
            --wind->phaseFramesRemaining;
            wind->targetPhase = static_cast<std::int32_t>(static_cast<std::uint32_t>(wind->requestedPhase) -
                static_cast<std::uint32_t>(wind->phaseStep) * static_cast<std::uint32_t>(wind->phaseFramesRemaining));
        }
    }
    if (wind->requestedWindSpeed != wind->currentWindSpeed) {
        if (wind->windSpeedFramesRemaining <= 0) {
            wind->currentWindSpeed = wind->requestedWindSpeed;
        } else {
            --wind->windSpeedFramesRemaining;
            wind->currentWindSpeed = wind->requestedWindSpeed - wind->windSpeedStep * static_cast<float>(wind->windSpeedFramesRemaining);
        }
    }
    if (wind->cooldownFramesRemaining <= 0) {
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        if (!wind->holdPreviousOutput)
#endif
        {
            const float sampled = SampleWindFromProfile(wind->currentWindSpeed, windProfileSamples);
            std::int32_t impulse = MapWindToImpulseIndex(sampled, windMappingTable);
            const float hold = SampleWindImpulse() * 1600.0f;
            std::int32_t frames;
            frames = static_cast<std::int32_t>(hold);
            frames -= (impulse > 0x7fff ? impulse ^ 0xffff : impulse) / 1024;
            impulse = (impulse + wind->targetPhase) & 0xffff;
            wind->outputPhase = impulse;
            wind->sampledWindSpeed = sampled;
            wind->cooldownFramesRemaining = frames;
        }
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
        else {
            wind->outputPhase = wind->targetPhase;
            wind->sampledWindSpeed = wind->currentWindSpeed;
        }
#endif
    } else {
        --wind->cooldownFramesRemaining;
    }
    const float scale = wind->sampledWindSpeed / wind->windScaleDenominator;
    wind->windDirection.x = (-dc::sdk::SinFixed(wind->outputPhase) * scale) * 0.5f;
    wind->windDirection.z = (dc::sdk::CosFixed(wind->outputPhase) * scale) * 0.5f;
}

void GetWindDirection(const WeatherWind *wind, Vector3 *direction) {
    *direction = wind->windDirection;
}

std::int32_t GetWindTargetPhase(const WeatherWind *wind) {
    if (!wind)
        return 0;
    return wind->targetPhase;
}

float GetCurrentWindSpeed(const WeatherWind *wind) {
    return wind ? wind->currentWindSpeed : 0.0f;
}

// @verified - d
std::int32_t GetCurrentWindPhaseAccumulator(const WeatherWind *wind) {
    if (!wind)
        return 0;
    return wind->outputPhase;
}

// @verified - d
float GetEffectiveWindSpeed(const WeatherWind *wind) {
    return wind ? wind->sampledWindSpeed : 0.0f;
}

// @verified - d
void SetWindScaleDenominator(WeatherWind *wind, float denominator) {
    if (wind)
        wind->windScaleDenominator = denominator;
}

// @verified - d
void BeginWindPhaseTransition(WeatherWind *wind, std::int32_t phase) {
    SetWindPhaseTransition(wind, phase, 10);
    wind->cooldownFramesRemaining = 0;
}

// @verified - d
void BeginWindSpeedTransition(WeatherWind *wind, float speed) {
    SetWindSpeedTransition(wind, speed, 1);
    wind->cooldownFramesRemaining = 0;
}

// @verified - d
void SetWindPhaseTransition(WeatherWind *wind, std::int32_t phase, std::int32_t frames) {
    if (!wind)
        return;
    wind->requestedPhase = phase;
    wind->phaseFramesRemaining = frames;
    const std::int32_t difference = static_cast<std::int32_t>(static_cast<std::uint32_t>(phase) - static_cast<std::uint32_t>(wind->targetPhase));
    wind->phaseStep = difference / frames;
}

// @verified - d
void SetWindSpeedTransition(WeatherWind *wind, float speed, std::int32_t frames) {
    if (!wind)
        return;
    wind->requestedWindSpeed = speed;
    wind->windSpeedFramesRemaining = frames;
    wind->windSpeedStep = (speed - wind->currentWindSpeed) / static_cast<float>(frames);
}

// @verified - d
float SampleWindImpulse() {
    const float value = windImpulseLut[windImpulseLutIndex++];
    if (windImpulseLutIndex > 255)
        windImpulseLutIndex = 0;
    return value;
}

} // namespace s2
} // namespace shenmue

#endif
