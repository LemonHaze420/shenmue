#include "shenmue_dc.h"
#include "s1/task/wexe_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

#include <mathf.h>
#include "s1/task/effe_owner_dc.h"

#if SHENMUE_IS_S1 && !defined(SHENMUE_S1_SHC)
WeatherDataEntry *g_cloudGameData = nullptr;
WeatherDataEntry *g_fcasGameData = nullptr;
WeatherDataEntry *g_activeRainEntry = nullptr;
WeatherDataEntry *g_activeSnowEntry = nullptr;
WeatherDataEntry *g_activeWindEntry = nullptr;
#endif

#if SHENMUE_IS_DEMO
#include "s1/task/effe_air_dc.h"

Vector4 *Weather_GetInterpolationColour(WeatherColourInterpolation *entry, Vector4 *colour) {
    colour->x = entry->current.x;
    colour->y = entry->current.y;
    colour->z = entry->current.z;
    colour->w = entry->current.w;
    return colour;
}
#endif

float Weather_GetInterpolationValue(WeatherDataEntry *entry) {
#if SHENMUE_IS_S1
    if (SHEN_FABS(entry->intensity) < 1.1920929e-07f)
        entry->intensity = 0.0f;
#endif
    return entry->intensity;
}

int32_t Weather_GetInterpolationStepsRemaining(const WeatherDataEntry *entry) {
    return ((int32_t)(((uint32_t)(entry->maxStepCount)) - ((uint32_t)(entry->currentStep))));
}

int32_t IsWeatherEntryInterpolating(const WeatherDataEntry *entry) {
    if (entry->currentStep == entry->maxStepCount)
        return 0;
    return 1;
}

#if SHENMUE_IS_S1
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

void Weather_FreeInterpolation(void *value) {
    HLib_FreeTaskDataDefault(((TaskData *)(value)));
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

void Weather_ResetInterpolation(WeatherDataEntry *entry, float intensity) {
    entry->targetIntensity = intensity;
    entry->intensity = intensity;
    entry->incrementStep = 0.0f;
    entry->currentStep = entry->maxStepCount = 0;
}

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
    if (stepCount < 0) {
        Weather_ResetInterpolation(entry, intensity);
        return;
    }
    entry->targetIntensity = intensity;
    entry->incrementStep = (intensity - entry->intensity) / ((float)(stepCount));
    entry->currentStep = 0;
    entry->maxStepCount = stepCount;
#endif
}

void EFFE_InitializeMapParticleBudget(void *chunk) {
    g_weatherBudgetEnabled = chunk ? ((const uint32_t *)(chunk))[2] & 1U : 1;
}

float Weather_GetInterpolationTarget(WeatherDataEntry *entry) {
#if SHENMUE_IS_S1
    if (SHEN_FABS(entry->targetIntensity) < 1.1920929e-07f)
        entry->targetIntensity = 0.0f;
#endif
    return entry->targetIntensity;
}

int32_t Weather_InterpolateInteger(int32_t first, int32_t second, float fraction) {
    float difference = ((float)(((int32_t)(((uint32_t)(second)) - ((uint32_t)(first))))));
#if SHENMUE_IS_S1
    if (SHEN_FABS(difference) < 1.1920929e-07f) {
        difference = 0.0f;
    } else {
        difference *= fraction;
        if (SHEN_FABS(difference) < 1.1920929e-07f)
            difference = 0.0f;
    }
#else
    difference *= fraction;
#endif
    return ((int32_t)(((uint32_t)(first)) + ((uint32_t)(((int32_t)(difference))))));
}

uint32_t Weather_InterpolateColour(uint32_t first, uint32_t second, float fraction) {
    uint32_t alpha = Weather_InterpolateInteger(first >> 24, second >> 24, fraction);
    uint32_t red = Weather_InterpolateInteger((first >> 16) & 255U, (second >> 16) & 255U, fraction);
    uint32_t green = Weather_InterpolateInteger((first >> 8) & 255U, (second >> 8) & 255U, fraction);
    uint32_t blue = Weather_InterpolateInteger(first & 255U, second & 255U, fraction);
    return alpha << 24 | red << 16 | green << 8 | blue;
}

#if SHENMUE_IS_S1
Vector3 *Weather_InterpolateVector3(const Vector3 *first, const Vector3 *second, Vector3 *output, float fraction) {
    float difference = second->x - first->x;
    if (SHEN_FABS(difference) < 1.1920929e-07f) {
        difference = 0.0f;
    } else {
        difference *= fraction;
        if (SHEN_FABS(difference) < 1.1920929e-07f)
            difference = 0.0f;
    }
    output->x = difference + first->x;
    difference = second->y - first->y;
    if (SHEN_FABS(difference) < 1.1920929e-07f) {
        difference = 0.0f;
    } else {
        difference *= fraction;
        if (SHEN_FABS(difference) < 1.1920929e-07f)
            difference = 0.0f;
    }
    output->y = difference + first->y;
    difference = second->z - first->z;
    if (SHEN_FABS(difference) < 1.1920929e-07f) {
        difference = 0.0f;
    } else {
        difference *= fraction;
        if (SHEN_FABS(difference) < 1.1920929e-07f)
            difference = 0.0f;
    }
    output->z = difference + first->z;
    return output;
}

Vector4 *Weather_InterpolateVector4(const Vector4 *first, const Vector4 *second, Vector4 *output, float fraction) {
    float difference = second->x - first->x;
    if (SHEN_FABS(difference) < 1.1920929e-07f || SHEN_FABS(fraction) < 1.1920929e-07f) {
        difference = 0.0f;
    } else {
        difference *= fraction;
        if (SHEN_FABS(difference) < 1.1920929e-07f)
            difference = 0.0f;
    }
    output->x = difference + first->x;
    difference = second->y - first->y;
    if (SHEN_FABS(difference) < 1.1920929e-07f || SHEN_FABS(fraction) < 1.1920929e-07f) {
        difference = 0.0f;
    } else {
        difference *= fraction;
        if (SHEN_FABS(difference) < 1.1920929e-07f)
            difference = 0.0f;
    }
    output->y = difference + first->y;
    difference = second->z - first->z;
    if (SHEN_FABS(difference) < 1.1920929e-07f || SHEN_FABS(fraction) < 1.1920929e-07f) {
        difference = 0.0f;
    } else {
        difference *= fraction;
        if (SHEN_FABS(difference) < 1.1920929e-07f)
            difference = 0.0f;
    }
    output->z = difference + first->z;
    difference = second->w - first->w;
    if (SHEN_FABS(difference) < 1.1920929e-07f || SHEN_FABS(fraction) < 1.1920929e-07f) {
        difference = 0.0f;
    } else {
        difference *= fraction;
        if (SHEN_FABS(difference) < 1.1920929e-07f)
            difference = 0.0f;
    }
    output->w = difference + first->w;
    return output;
}
#else
Vector3 *Weather_InterpolateVector3(const Vector3 *first, const Vector3 *second, Vector3 *output, float fraction) {
    output->x = SHEN_FMA(fraction, second->x - first->x, first->x);
    output->y = SHEN_FMA(fraction, second->y - first->y, first->y);
    output->z = SHEN_FMA(fraction, second->z - first->z, first->z);
    return output;
}

Vector4 *Weather_InterpolateVector4(const Vector4 *first, const Vector4 *second, Vector4 *output, float fraction) {
    output->x = SHEN_FMA(fraction, second->x - first->x, first->x);
    output->y = SHEN_FMA(fraction, second->y - first->y, first->y);
    output->z = SHEN_FMA(fraction, second->z - first->z, first->z);
    output->w = SHEN_FMA(fraction, second->w - first->w, first->w);
    return output;
}
#endif

#endif
