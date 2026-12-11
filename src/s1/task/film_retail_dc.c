#include "shenmue_dc.h"
#define CONSTRUCT_COLOUR_MODE_VALUE(name) name
#include "s1/task/film_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1

#include <string.h>

int32_t g_shouldUseTemporaryClearColour = 0;
Colour4b g_temporaryClearColour = SHEN_ZERO;

float FILM_GetExtent(Task *unused0) {
    return 0.0f;
}

void ConstructColours(Task *task, const ColourBlendPair *parameters, ConstructColourMode mode) {
    size_t component;
    const uint8_t *first;
    const uint8_t *second;
    FilmColourInterpolation *interpolation;
    FilmTaskData *const work = ((FilmTaskData *)(HLib_GetTaskDataForTask(task)));
    interpolation = &(work->interpolation);
    first = ((const uint8_t *)(&parameters->colourA));
    second = ((const uint8_t *)(&parameters->colourB));
    if (mode == CONSTRUCT_COLOUR_MODE_VALUE(CopyTemporaryClearColour) && g_shouldUseTemporaryClearColour) {
        const uint8_t *const temporary = ((const uint8_t *)(&g_temporaryClearColour));
        interpolation->current[0] = ((int32_t)(temporary[0])) << 16;
        interpolation->current[1] = ((int32_t)(temporary[1])) << 16;
        interpolation->current[2] = ((int32_t)(temporary[2])) << 16;
        interpolation->current[3] = ((int32_t)(temporary[1])) << 16;
    } else {
        for (component = 0; component < 4; ++component)
            interpolation->current[component] = ((int32_t)(first[component])) << 16;
    }
    for (component = 0; component < 4; ++component)
        interpolation->target[component] = ((int32_t)(second[component])) << 16;
    if (mode == CONSTRUCT_COLOUR_MODE_VALUE(UseTemporaryClearColour)) {
        g_shouldUseTemporaryClearColour = 1;
        g_temporaryClearColour = parameters->colourB;
    } else {
        g_shouldUseTemporaryClearColour = 0;
    }
    if (parameters->interpolationFrames) {
        const int32_t frames = ((int32_t)(parameters->interpolationFrames));
        interpolation->delta[0] = (interpolation->target[0] - interpolation->current[0]) / frames;
        interpolation->delta[3] = (interpolation->target[3] - interpolation->current[3]) / frames;
        interpolation->delta[2] = (interpolation->target[2] - interpolation->current[2]) / frames;
        interpolation->delta[1] = (interpolation->target[1] - interpolation->current[1]) / frames;
    } else {
        interpolation->delta[1] = 0;
        interpolation->delta[2] = 0;
        interpolation->delta[3] = 0;
        interpolation->delta[0] = 0;
    }
    interpolation->remainingFrames = ((int32_t)(parameters->interpolationFrames));
    SetMainCallbackToInitForCleanup(task);
}

void ResetTemporaryClearColour() {
    g_shouldUseTemporaryClearColour = 0;
    g_temporaryClearColour.red = 0xff;
    g_temporaryClearColour.green = 0;
    g_temporaryClearColour.blue = 0;
    g_temporaryClearColour.alpha = 0;
}

Task *FILM_Init(uint16_t queue) {
    Task *const task = HLib_EnqueueTaskWithParameter(FILM_Callback, queue, 2, sizeof(FilmTaskData));
    FilmTaskData *const work = ((FilmTaskData *)(HLib_GetTaskDataForTask(task)));
    memset(work, 0, sizeof(*work));
    work->token = TASK_SCFT;
    HLib_DelayTask(task, 0);
    return task;
}

void FILM_Callback(TaskData *parameter) {
    FilmTaskData *const work = ((FilmTaskData *)(parameter));
    FILM_Callback_0(&work->interpolation);
}

int32_t FILM_IsColourFadeActive(Task *task) {
    FilmColourInterpolation *const interpolation = &((FilmTaskData *)(HLib_GetTaskDataForTask(task)))->interpolation;
    if (interpolation->remainingFrames == 0) {
        return 0;
    }
    return 1;
}

int32_t FILM_IsUncovered(Task *task) {
    const FilmTaskData *const work = ((const FilmTaskData *)(HLib_GetTaskDataForTask(task)));
    return work->interpolation.current[0] ? 0 : 1;
}

void FILM_SetExtent(Task *unused0, uint32_t unused1, int32_t unused2) {
}

void SetFilmFade(Task *task, int32_t mode, uint32_t frames) {
    const uint8_t colour = mode == 2 || mode == 3 ? 255 : 0;
    const uint8_t first = mode == 0 || mode == 2 ? 255 : 0;
    ColourBlendPair fade;
    fade.colourA.red = first;
    fade.colourA.green = colour;
    fade.colourA.blue = colour;
    fade.colourA.alpha = colour;
    fade.colourB.red = ((uint8_t)(255 - first));
    fade.colourB.green = colour;
    fade.colourB.blue = colour;
    fade.colourB.alpha = colour;
    fade.interpolationFrames = frames;
    ConstructColours(task, &fade, CONSTRUCT_COLOUR_MODE_VALUE(ApplyImmediately));
}

#endif
