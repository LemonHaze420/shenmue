#include "shenmue_dc.h"
#include "s1/task/effe_air_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/matrix_dc.h"
#include "s1/lighting_dc.h"
#include "s1/task/effe_owner_dc.h"
#include "s1/task/scrl_dc.h"
#include "s1/task/time_dc.h"
#include <string.h>
#if SHENMUE_IS_S1
#include "s1/task/ctrl_dc.h"
#include "common/math_dc.h"
uint32_t Weather_GetInstructionFlags();
#endif
int32_t Weather_InterpolateInteger(int32_t first, int32_t second, float fraction);
uint32_t Weather_InterpolateColour(uint32_t first, uint32_t second, float fraction);
Vector3 *Weather_InterpolateVector3(const Vector3 *first, const Vector3 *second, Vector3 *output, float fraction);
Vector4 *Weather_InterpolateVector4(const Vector4 *first, const Vector4 *second, Vector4 *output, float fraction);

#include <mathf.h>

#if !MATCHING
void SetFogColour(uint32_t colour);
void SetFogFarDistance(float distance);
void SetFogIntensity(float intensity);
void SetFogNearDistance(float distance);
#endif

#pragma inline(AccumulateValue)
static void AccumulateValue(float *output, float value, float weight) {
#if SHENMUE_IS_S1
    float contribution = value * weight;
    if (SHEN_FABS(contribution) < 1.1920929e-07f)
        contribution = 0.0f;
    *output += contribution;
    if (SHEN_FABS(*output) < 1.1920929e-07f)
        *output = 0.0f;
#else
    *output = __builtin_fmaf(weight, value, *output);
#endif
}

#if SHENMUE_IS_S1
static uint32_t AddColour(uint32_t current, uint32_t value) {
    uint32_t alpha = ((current >> 24) & 255U) + ((value >> 24) & 255U);
    uint32_t red = ((current >> 16) & 255U) + ((value >> 16) & 255U);
    uint32_t green = ((current >> 8) & 255U) + ((value >> 8) & 255U);
    uint32_t blue = (current & 255U) + (value & 255U);
    if (alpha > 255U)
        alpha = 255U;
    if (red > 255U)
        red = 255U;
    if (green > 255U)
        green = 255U;
    if (blue > 255U)
        blue = 255U;
    return alpha << 24 | red << 16 | green << 8 | blue;
}

#else
static uint32_t AccumulateColour(uint32_t current, uint32_t next, float weight) {
    int32_t shift;
    const uint32_t value = Weather_InterpolateColour(0, next, weight);
    uint32_t result = 0;
    for (shift = 24; shift >= 0; shift -= 8) {
        uint32_t sum = ((current >> shift) & 255U) + ((value >> shift) & 255U);
        if (sum > 255U)
            sum = 255U;
        result |= sum << shift;
    }
    return result;
}
#endif

#if SHENMUE_IS_S1
#pragma inline(ClearVector3, ClearVector4)
static void ClearVector3(Vector3 *vector) {
    vector->x = vector->y = vector->z = 0.0f;
}

static void ClearVector4(Vector4 *vector) {
    vector->x = vector->y = vector->z = vector->w = 0.0f;
}
#endif

static void ClearLighting(WeatherLightingSample *output) {
#if SHENMUE_IS_S1
    ClearVector3(&output->direction);
    ClearVector4(&output->colour);
#else
    output->direction.x = output->direction.y = output->direction.z = 0.0f;
    output->colour.x = output->colour.y = output->colour.z = output->colour.w = 0.0f;
#endif
    output->ambient = output->intensity = 0.0f;
    output->particleColours.rain = output->particleColours.snow = output->particleColours.ripple = 0;
}

static void InterpolateLighting(
    const WeatherLightingSample *first, const WeatherLightingSample *second, float fraction, WeatherLightingSample *output) {
    Weather_InterpolateVector3(&first->direction, &second->direction, &output->direction, fraction);
    Weather_InterpolateVector4(&first->colour, &second->colour, &output->colour, fraction);
    output->ambient = Weather_InterpolateFloat(first->ambient, second->ambient, fraction);
    output->intensity = Weather_InterpolateFloat(first->intensity, second->intensity, fraction);
    output->particleColours.rain = Weather_InterpolateColour(first->particleColours.rain, second->particleColours.rain, fraction);
    output->particleColours.snow = Weather_InterpolateColour(first->particleColours.snow, second->particleColours.snow, fraction);
    output->particleColours.ripple = Weather_InterpolateColour(first->particleColours.ripple, second->particleColours.ripple, fraction);
}

static void ClearFog(WeatherFogSample *output) {
    output->parameters.x = output->parameters.y = output->parameters.z = 0.0f;
    output->colour = output->cloudColours.corners01 = output->cloudColours.corners23 = 0;
}

static void InterpolateFog(const WeatherFogSample *first, const WeatherFogSample *second, float fraction, WeatherFogSample *output) {
    output->parameters.x = Weather_InterpolateFloat(first->parameters.x, second->parameters.x, fraction);
    output->parameters.y = Weather_InterpolateFloat(first->parameters.y, second->parameters.y, fraction);
    output->parameters.z = Weather_InterpolateFloat(first->parameters.z, second->parameters.z, fraction);
    output->colour = Weather_InterpolateColour(first->colour, second->colour, fraction);
    output->cloudColours.corners01 = Weather_InterpolateColour(first->cloudColours.corners01, second->cloudColours.corners01, fraction);
    output->cloudColours.corners23 = Weather_InterpolateColour(first->cloudColours.corners23, second->cloudColours.corners23, fraction);
}

static void ClearSample(WeatherSample *output) {
    output->seconds = 0;
    ClearLighting(&output->lighting);
    ClearFog(&output->fog);
    ClearFog(&output->forecastFog);
}

static void AccumulateLighting(WeatherLightingSample *output, const WeatherLightingSample *input, float weight) {
    AccumulateValue(&output->direction.x, input->direction.x, weight);
    AccumulateValue(&output->direction.y, input->direction.y, weight);
    AccumulateValue(&output->direction.z, input->direction.z, weight);
    AccumulateValue(&output->colour.x, input->colour.x, weight);
    AccumulateValue(&output->colour.y, input->colour.y, weight);
    AccumulateValue(&output->colour.z, input->colour.z, weight);
    AccumulateValue(&output->colour.w, input->colour.w, weight);
    AccumulateValue(&output->ambient, input->ambient, weight);
    AccumulateValue(&output->intensity, input->intensity, weight);
#if SHENMUE_IS_S1
    output->particleColours.rain = AddColour(output->particleColours.rain, Weather_InterpolateColour(0, input->particleColours.rain, weight));
    output->particleColours.snow = AddColour(output->particleColours.snow, Weather_InterpolateColour(0, input->particleColours.snow, weight));
    output->particleColours.ripple = AddColour(output->particleColours.ripple, Weather_InterpolateColour(0, input->particleColours.ripple, weight));
#else
    output->particleColours.rain = AccumulateColour(output->particleColours.rain, input->particleColours.rain, weight);
    output->particleColours.snow = AccumulateColour(output->particleColours.snow, input->particleColours.snow, weight);
    output->particleColours.ripple = AccumulateColour(output->particleColours.ripple, input->particleColours.ripple, weight);
#endif
}

static void AccumulateFog(WeatherFogSample *output, const WeatherFogSample *input, float weight) {
    AccumulateValue(&output->parameters.x, input->parameters.x, weight);
    AccumulateValue(&output->parameters.y, input->parameters.y, weight);
    AccumulateValue(&output->parameters.z, input->parameters.z, weight);
#if SHENMUE_IS_S1
    output->colour = AddColour(output->colour, Weather_InterpolateColour(0, input->colour, weight));
#else
    output->colour = AccumulateColour(output->colour, input->colour, weight);
#endif
#if SHENMUE_IS_S1
    output->cloudColours.corners01 = AddColour(output->cloudColours.corners01, Weather_InterpolateColour(0, input->cloudColours.corners01, weight));
#else
    output->cloudColours.corners01 = AccumulateColour(output->cloudColours.corners01, input->cloudColours.corners01, weight);
#endif
#if SHENMUE_IS_S1
    output->cloudColours.corners23 = AddColour(output->cloudColours.corners23, Weather_InterpolateColour(0, input->cloudColours.corners23, weight));
#else
    output->cloudColours.corners23 = AccumulateColour(output->cloudColours.corners23, input->cloudColours.corners23, weight);
#endif
}

static void AccumulateSample(WeatherSample *output, const WeatherSample *input, float weight) {
    float seconds = ((float)(input->seconds)) * weight;
#if SHENMUE_IS_S1
    if (SHEN_FABS(seconds) < 1.1920929e-07f)
        seconds = 0.0f;
#endif
#if SHENMUE_IS_S1
    output->seconds = ((int32_t)(((uint32_t)(output->seconds)) + ((uint32_t)(((int32_t)(seconds))))));
#else
    output->seconds += ((int32_t)(seconds));
#endif
    AccumulateLighting(&(output->lighting), &input->lighting, weight);
    AccumulateFog(&(output->fog), &input->fog, weight);
    AccumulateFog(&(output->forecastFog), &input->forecastFog, weight);
}

static void InterpolateSample(const WeatherSample *first, const WeatherSample *second, WeatherSample *output, float fraction) {
    output->seconds = Weather_InterpolateInteger(first->seconds, second->seconds, fraction);
    InterpolateLighting(&first->lighting, &second->lighting, fraction, &output->lighting);
    InterpolateFog(&first->fog, &second->fog, fraction, &output->fog);
    InterpolateFog(&first->forecastFog, &second->forecastFog, fraction, &output->forecastFog);
}

static void SampleTable(const WeatherTableDescriptor *table, int32_t seconds, WeatherSample *output) {
    const WeatherSample *first;
    const WeatherSample *second;
    int32_t startSeconds;
    int32_t endSeconds;
    int32_t index;
    float fraction;
    if (table->count == 1) {
        const WeatherSample *const only = table->samples;
        ClearSample(output);
        AccumulateSample(output, only, 1.0f);
        output->seconds = 0;
        return;
    }
    first = table->samples;
    second = first + 1;

    index = 1;
    while (index < table->count) {
        startSeconds = first->seconds;
        endSeconds = second->seconds;
        if (startSeconds <= seconds && seconds < endSeconds)
            break;
        ++index;
        ++first;
        ++second;
    }
    if (index == table->count) {
        second = table->samples;
        endSeconds = 86400;
    }
    fraction = ((float)(seconds - startSeconds)) / ((float)(endSeconds - startSeconds));
    InterpolateSample(first, second, output, fraction);
    output->seconds = seconds;
}

static void MixTables(const WeatherTableDescriptor *tables, int32_t tableCount, int32_t seconds, WeatherSample *output, float cloud, float rain, float snow) {
    float weights[4];
    WeatherSample sample;
#if SHENMUE_IS_S1
    GameDateTime time;
    float rainScaled;
    float snowScaled;
    float scaledTime;
    float weight;
    float daylight;
    float precipitation;
#endif
    float maximum;
    float clear;
    float total;
    int32_t index;
#if SHENMUE_IS_S1
    cloud *= 3.0f;
    if (cloud > 1.0f)
        cloud = 1.0f;
    rain *= 3.0f;
    rainScaled = rain;
    if (rain > 1.0f)
        rain = 1.0f;
    snow *= 3.0f;
    snowScaled = snow;
    if (snow > 1.0f)
        snow = 1.0f;

    shenGetCurrentDateTime(&time);
    scaledTime = ((float)(((int8_t)(time.hours)) * 100 + ((int32_t)((((float)(((int8_t)(time.minutes)))) / 60.0f) * 100.0f))));
    if (scaledTime < 1800.0f && scaledTime > 1650.0f)
        daylight = (1800.0f - scaledTime) / 150.0f;
    else if (!(scaledTime < 1800.0f) || scaledTime < 600.0f)
        daylight = 0.0f;
    else
        daylight = 1.0f;
    precipitation = snow > rain ? snowScaled : rainScaled;
    cloud -= precipitation * daylight;
    if (cloud < 0.0f)
        cloud = 0.0f;
#endif
    maximum = cloud;
    if (rain > maximum)
        maximum = rain;
    if (snow > maximum)
        maximum = snow;
    clear = 1.0f - maximum;
    total = ((clear + cloud) + rain) + snow;
#if SHENMUE_IS_S1
    weight = clear / total;
    if (SHEN_FABS(weight) < 1.1920929e-07f)
        weight = 0.0f;
    weights[0] = weight;
    weight = cloud / total;
    if (SHEN_FABS(weight) < 1.1920929e-07f)
        weight = 0.0f;
    weights[1] = weight;
    weight = rain / total;
    if (SHEN_FABS(weight) < 1.1920929e-07f)
        weight = 0.0f;
    weights[2] = weight;
    weight = snow / total;
    if (SHEN_FABS(weight) < 1.1920929e-07f)
        weight = 0.0f;
    weights[3] = weight;
#else
    weights[0] = clear / total;
    weights[1] = cloud / total;
    weights[2] = rain / total;
    weights[3] = snow / total;
#endif
    ClearSample(output);
    for (index = 0; index < tableCount; ++index) {
        if (weights[index] > 0.0f) {
            SampleTable(&tables[index], seconds, &(sample));
            AccumulateSample(&((*output)), &sample, weights[index]);
        }
    }
}

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
void SetColour(WeatherColourInterpolation *interpolation, const Vector4 *colour);
#else
static void SetColour(WeatherColourInterpolation *interpolation, const Vector4 *colour) {
    interpolation->target.x = colour->x;
    interpolation->current.x = colour->x;
    interpolation->target.y = colour->y;
    interpolation->current.y = colour->y;
    interpolation->target.z = colour->z;
    interpolation->current.z = colour->z;
    interpolation->target.w = colour->w;
    interpolation->current.w = colour->w;
    interpolation->step.w = 0.0f;
    interpolation->step.z = 0.0f;
    interpolation->step.y = 0.0f;
    interpolation->step.x = 0.0f;
    interpolation->maxStepCount = 0;
    interpolation->currentStep = 0;
}
#endif

static void SunDirection(int32_t month, int32_t day, int32_t hour, int32_t minute, int32_t second, Vector3 *output, float tilt) {
    float time;
    float yaw;
    float elevation;
    float seasonal = ((float)(kWeatherAccumulatedMonthDays[5] - kWeatherAccumulatedMonthDays[month - 1] - day + 21));
    seasonal /= 365.0f;
    seasonal *= 360.0f;
    seasonal /= 180.0f;
    seasonal *= 3.1399999f;
    time = ((float)(minute)) / 60.0f;
    time += ((float)(second)) / 3600.0f;
    time += ((float)(hour));
    yaw = (12.0f - time) * 47.099995f;
    yaw /= 180.0f;
    elevation = -tilt;
#if SHENMUE_IS_S1
    elevation = SHEN_FMA(23.5f, SHEN_COS(seasonal), elevation);
#else
    AccumulateValue(&elevation, SHEN_COS(seasonal), 23.5f);
#endif
    elevation += 90.0f;
    elevation *= SHEN_COS(yaw);
    elevation = SHEN_FABS(elevation);
    if (25.0f > elevation)
        elevation = 25.0f;
    elevation *= 3.1399999f;
    elevation /= 180.0f;
    output->x = output->y = 0.0f;
    output->z = -1.0f;
    PushUnitMatrix();
    RotateYSinCos(SHEN_SIN(yaw), SHEN_COS(yaw));
    RotateXSinCos(SHEN_SIN(-elevation), SHEN_COS(-elevation));
    Matrix4x4_Transform(output, output);
    Matrix4x4_Pop(1);
}

static Vector4 *ExpandColour(uint32_t colour, Vector4 *output) {
    output->x = ((float)(colour >> 24U));
    output->y = ((float)((colour >> 16U) & 255U));
    output->z = ((float)((colour >> 8U) & 255U));
    output->w = ((float)(colour & 255U));
    return output;
}

void Weather_ApplyLightingAndFog(WeatherAirData *air) {
    WeatherSample sample;
    const WeatherFogSample *baseFog = &sample.fog;
    Vector3 direction;
    Vector4 lighting;
    WeatherFogSample fog;
#if SHENMUE_IS_S1
    Vector2 rotation;
#endif
    const WeatherLightingSample *lightingSample;
#if SHENMUE_IS_S1
    uint32_t flags;
    MixTables(air->tables, air->tableCount, air->seconds, &sample, air->cloud, air->rain, air->snow);
#else
    GameDateTime time;
    shenGetCurrentDateTime(&time);
    Weather_ReadScheduleDateTime(
        g_weatherDateSchedule, ((int8_t)(time.year)), ((int8_t)(time.month)), ((int8_t)(time.day)), ((int8_t)(time.hours)), ((int8_t)(time.minutes)));
    MixTables(air->tables, air->tableCount, air->seconds, &sample, g_weatherDateSchedule->cloud->intensity, g_weatherDateSchedule->rain->intensity,
        g_weatherDateSchedule->snow->intensity);
#endif

    InterpolateFog(baseFog, &sample.forecastFog, air->forecast, &fog);
    lightingSample = &sample.lighting;
#if SHENMUE_IS_S1
    flags = Weather_GetInstructionFlags();
#else
    {
const uint32_t flags = air->instructionFlags;
#endif
    if (flags & 1U) {
#if SHENMUE_IS_S1
        int32_t yaw;
#endif
        SunDirection(air->month, air->day, air->hour, air->minute, air->second, &direction, 22.179998f);
#if SHENMUE_IS_S1
        if (SHEN_FABS(direction.x) < 1.1920929e-07f)
            direction.x = 0.0f;
        if (SHEN_FABS(direction.y) < 1.1920929e-07f)
            direction.y = 0.0f;
        if (SHEN_FABS(direction.z) < 1.1920929e-07f)
            direction.z = 0.0f;
        yaw = MAPCTRL_GetDirection();
        if (yaw) {
            Vector2 *const sinCos = &rotation;
            const float x = direction.x;
            const float z = direction.z;
            float first;
            float second;
            CalculateFixedSinCos(-yaw, sinCos);
            first = sinCos->y * x;
            second = sinCos->x * z;
            if (SHEN_FABS(first) < 1.1920929e-07f)
                first = 0.0f;
            if (SHEN_FABS(second) < 1.1920929e-07f)
                second = 0.0f;
            direction.x = first - second;
            if (SHEN_FABS(direction.x) < 1.1920929e-07f)
                direction.x = 0.0f;
            first = sinCos->x * x;
            second = sinCos->y * z;
            if (SHEN_FABS(first) < 1.1920929e-07f)
                first = 0.0f;
            if (SHEN_FABS(second) < 1.1920929e-07f)
                second = 0.0f;
            direction.z = first + second;
            if (SHEN_FABS(direction.z) < 1.1920929e-07f)
                direction.z = 0.0f;
        }
#endif
        SetEffectTransformByIndex(air->lightIndex, &direction);
    }
    if (flags & 2U)
        SetRGBStruct(air->lightIndex, &lightingSample->colour);
#if SHENMUE_IS_S1
#if defined(SHENMUE_S1_SHC)
    Weather_SetPublishedAmbient(lightingSample->ambient);
#else
    g_weatherPublishedAmbient = lightingSample->ambient;
#endif
#endif
    if (flags & 4U) {
        lighting.x = lighting.y = lighting.z = lighting.w = lightingSample->ambient;
        lightSetGlobalSceneLighting(&lighting);
    }
#if SHENMUE_IS_S1
#if defined(SHENMUE_S1_SHC)
    Weather_SetPublishedIntensity(lightingSample->intensity);
#else
    g_weatherPublishedIntensity = lightingSample->intensity;
#endif
#endif
    if (flags & 8U)
        SetLightIntensity(air->lightIndex, lightingSample->intensity);
    if (flags & 0x10U)
        SetColour(air->rainColour, ExpandColour(lightingSample->particleColours.rain, &lighting));
    if (flags & 0x20U)
        SetColour(air->snowColour, ExpandColour(lightingSample->particleColours.snow, &lighting));
    if (flags & 0x40U)
        SetColour(air->rippleColour, ExpandColour(lightingSample->particleColours.ripple, &lighting));
    if (flags & 0x80U)
        SetFogNearDistance(fog.parameters.x);
    if (flags & 0x100U)
        SetFogFarDistance(fog.parameters.y);
    if (flags & 0x200U)
        SetFogIntensity(fog.parameters.z);
    if (flags & 0x400U)
        SetFogColour(fog.colour & 0xffffffU);
    if (flags & 0x780U)
        SetFogMode(1);
    if (flags & 0x800U) {
#if SHENMUE_IS_S1
        SCRL_SetCloudCornerColour(fog.cloudColours.corners01, 0);
        SCRL_SetCloudCornerColour(fog.cloudColours.corners01, 1);
#else
        const uint32_t colour = fog.cloudColours.corners01;
        g_skyScroll.cloudColours[0] = colour;
        g_skyScroll.cloudColours[1] = colour;
#endif
    }
    if (flags & 0x1000U) {
#if SHENMUE_IS_S1
        SCRL_SetCloudCornerColour(fog.cloudColours.corners23, 2);
        SCRL_SetCloudCornerColour(fog.cloudColours.corners23, 3);
#else
        const uint32_t colour = fog.cloudColours.corners23;
        g_skyScroll.cloudColours[2] = colour;
        g_skyScroll.cloudColours[3] = colour;
#endif
    }

#if SHENMUE_IS_S1
#else
}
#endif
}

#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const int32_t kWeatherAccumulatedMonthDays[12] = {31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334, 365};
#endif
