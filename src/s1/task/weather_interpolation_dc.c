#include "shenmue_dc.h"
#include "s1/task/wexe_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

#include <mathf.h>
#include "s1/task/effe_owner_dc.h"

#if SHENMUE_IS_S1
WeatherDataEntry *g_cloudGameData = nullptr;
WeatherDataEntry *g_fcasGameData = nullptr;
WeatherDataEntry *g_activeRainEntry = nullptr;
WeatherDataEntry *g_activeSnowEntry = nullptr;
WeatherDataEntry *g_activeWindEntry = nullptr;
#endif

float Weather_GetInterpolationValue(WeatherDataEntry *entry) {
#if SHENMUE_IS_S1
    if (SHEN_FABS(entry->intensity) < 1.1920929e-07f)
        entry->intensity = 0.0f;
#endif
    return entry->intensity;
}

#if SHENMUE_IS_S1

int32_t Weather_GetInterpolationStepsRemaining(const WeatherDataEntry *entry) {
    return ((int32_t)(((uint32_t)(entry->maxStepCount)) - ((uint32_t)(entry->currentStep))));
}

float Weather_InterpolateFloat(float first, float second, float amount) {
    float difference = second - first;
    if (SHEN_FABS(difference) < 1.1920929e-07f) {
        difference = 0.0f;
    } else {
        difference *= amount;
        if (SHEN_FABS(difference) < 1.1920929e-07f)
            difference = 0.0f;
    }
    return first + difference;
}
#endif

WeatherDataEntry *Weather_AllocateInterpolation() {
    WeatherDataEntry *const entry = ((WeatherDataEntry *)(HLib_AllocHeapMemBlock(sizeof(WeatherDataEntry), SHEN_NAME_VALUE(TASK_LFLT))));
    EFFE_ClearWords(((int32_t *)(entry)), &entry->maxStepCount);
    return entry;
}

int32_t Weather_AdvanceInterpolation(WeatherDataEntry *entry) {
    if (entry->currentStep == entry->maxStepCount)
        return 0;
#if SHENMUE_IS_S1
    entry->currentStep = ((int32_t)(((uint32_t)(entry->currentStep)) + 1U));
#else
    ++entry->currentStep;
#endif
    if (entry->currentStep == entry->maxStepCount) {
        entry->intensity = entry->targetIntensity;
        return 2;
    }
    entry->intensity += entry->incrementStep;
#if SHENMUE_IS_S1
    if (SHEN_FABS(entry->intensity) < 1.1920929e-07f)
        entry->intensity = 0.0f;
#endif
    return 1;
}

#if SHENMUE_IS_DEMO
float Weather_InterpolateFloat(float first, float second, float amount) {
    return SHEN_FMA(amount, second - first, first);
}
#endif

#if SHENMUE_IS_S1
void Weather_ResetInterpolation(WeatherDataEntry *entry, float intensity) {
    entry->targetIntensity = intensity;
    entry->intensity = intensity;
    entry->incrementStep = 0.0f;
    entry->maxStepCount = 0;
    entry->currentStep = 0;
}
#endif

void Weather_ApplyWeatherEntry(WeatherDataEntry *entry, float intensity, int32_t stepCount) {
#if SHENMUE_IS_S1
    if (stepCount < 1) {
        Weather_ResetInterpolation(entry, intensity);
        return;
    }
    if (SHEN_FABS(intensity) < 1.1920929e-07f)
        intensity = 0.0f;
    entry->targetIntensity = intensity;
    intensity -= entry->intensity;
    if (SHEN_FABS(intensity) < 1.1920929e-07f) {
        entry->incrementStep = 0.0f;
    } else {
        intensity /= ((float)(stepCount));
        if (SHEN_FABS(intensity) < 1.1920929e-07f)
            entry->incrementStep = 0.0f;
        else
            entry->incrementStep = intensity;
    }
    entry->currentStep = 0;
    entry->maxStepCount = stepCount;
#else
    entry->targetIntensity = intensity;
    if (stepCount < 0) {
        entry->intensity = intensity;
        entry->incrementStep = 0.0f;
        entry->maxStepCount = 0;
        entry->currentStep = 0;
    } else {
        entry->incrementStep = (intensity - entry->intensity) / ((float)(stepCount));
        entry->currentStep = 0;
        entry->maxStepCount = stepCount;
    }
#endif
}

void EFFE_InitializeMapParticleBudget(void *chunk) {
    g_weatherBudgetEnabled = chunk ? ((const uint32_t *)(chunk))[2] & 1U : 1;
}

float WEXE_GetRainIntensity() {
#if SHENMUE_IS_S1
    return Weather_GetInterpolationValue(g_activeRainEntry);
#else
    return g_activeRainEntry->intensity;
#endif
}

float WEXE_GetSnowIntensity() {
#if SHENMUE_IS_S1
    return Weather_GetInterpolationValue(g_activeSnowEntry);
#else
    return g_activeSnowEntry->intensity;
#endif
}

float WEXE_GetWindIntensity() {
#if SHENMUE_IS_S1
    return Weather_GetInterpolationValue(g_activeWindEntry);
#else
    return g_activeWindEntry->intensity;
#endif
}

#if SHENMUE_IS_S1

float Weather_GetInterpolationTarget(WeatherDataEntry *entry) {
    if (SHEN_FABS(entry->targetIntensity) < 1.1920929e-07f)
        entry->targetIntensity = 0.0f;
    return entry->targetIntensity;
}

#endif

#endif
