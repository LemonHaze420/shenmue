#include "shenmue_dc.h"
#include "s1/task/film_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include <string.h>

float FILM_GetExtent(Task *task) {
    return ((const TrialFilmTaskData *)(HLib_GetTaskDataForTask(task)))->transition.extent;
}

Task *FILM_Init(uint16_t queue) {
    Task *const task = HLib_EnqueueTaskWithParameter(FILM_Callback, queue, 2, sizeof(TrialFilmTaskData));
    TrialFilmTaskData *const work = ((TrialFilmTaskData *)(HLib_GetTaskDataForTask(task)));
    memset(work, 0, sizeof(*work));
    work->token = TASK_SCFT;
    HLib_DelayTask(task, 0);
    return task;
}

#if SHENMUE_IS_DEMO
void FILM_NoOp_0(void) {
}
#endif

int32_t FILM_IsColourFadeActive(Task *task) {
    const FilmColourInterpolation *const interpolation = &(((const TrialFilmTaskData *)(HLib_GetTaskDataForTask(task)))->interpolation);
    if (!interpolation->remainingFrames)
        return 0;
    return 1;
}

void FILM_SetExtent(Task *task, uint32_t flags, int32_t frames) {
    struct TrialFilmExtent *const work = &((TrialFilmTaskData *)HLib_GetTaskDataForTask(task))->transition;
    work->extentStep = 64.0f / ((float)(frames));
    work->extentIncreasing = (flags & 1U) ? 1 : 0;
    if (flags & 2U)
        work->extent = work->extentIncreasing ? 64.0f : 0.0f;
    HLib_ResumeTask(task);
}

void ConstructColours(Task *task, const ColourBlendPair *parameters, ConstructColourMode unused) {
    RegisterFadeForTask(task, parameters);
}

#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#if SHENMUE_IS_DEMO
void RegisterFadeForTask(Task *task, const ColourBlendPair *parameters) {
    FilmColourInterpolation *const interpolation = &((TrialFilmTaskData *)HLib_GetTaskDataForTask(task))->interpolation;
#else
void ConstructColours(Task *task, const ColourBlendPair *parameters, ConstructColourMode mode) {
    FilmColourInterpolation *const interpolation = &((FilmTaskData *)HLib_GetTaskDataForTask(task))->interpolation;
    if (mode == CopyTemporaryClearColour && g_shouldUseTemporaryClearColour) {
        const uint8_t *const temporary = ((const uint8_t *)(&g_temporaryClearColour));
        interpolation->current[0] = ((int32_t)(temporary[0])) << 16;
        interpolation->current[1] = ((int32_t)(temporary[1])) << 16;
        interpolation->current[2] = ((int32_t)(temporary[2])) << 16;
        interpolation->current[3] = ((int32_t)(temporary[1])) << 16;
    } else {
#endif
        interpolation->current[0] = (int32_t)parameters->colourA.red << 16;
        interpolation->current[1] = (int32_t)parameters->colourA.green << 16;
        interpolation->current[2] = (int32_t)parameters->colourA.blue << 16;
        interpolation->current[3] = (int32_t)parameters->colourA.alpha << 16;
#if SHENMUE_IS_S1
    }
#endif
    interpolation->target[0] = (int32_t)parameters->colourB.red << 16;
    interpolation->target[1] = (int32_t)parameters->colourB.green << 16;
    interpolation->target[2] = (int32_t)parameters->colourB.blue << 16;
    interpolation->target[3] = (int32_t)parameters->colourB.alpha << 16;
#if SHENMUE_IS_S1
    if (mode == UseTemporaryClearColour) {
        g_shouldUseTemporaryClearColour = 1;
        g_temporaryClearColour = parameters->colourB;
    } else {
        g_shouldUseTemporaryClearColour = 0;
    }
#endif
    if (parameters->interpolationFrames) {
        interpolation->delta[0] = (interpolation->target[0] - interpolation->current[0]) / (int32_t)parameters->interpolationFrames;
        interpolation->delta[3] = (interpolation->target[3] - interpolation->current[3]) / (int32_t)parameters->interpolationFrames;
        interpolation->delta[2] = (interpolation->target[2] - interpolation->current[2]) / (int32_t)parameters->interpolationFrames;
        interpolation->delta[1] = (interpolation->target[1] - interpolation->current[1]) / (int32_t)parameters->interpolationFrames;
    } else {
        interpolation->delta[1] = 0;
        interpolation->delta[2] = 0;
        interpolation->delta[3] = 0;
        interpolation->delta[0] = 0;
    }
    interpolation->remainingFrames = ((int32_t)(parameters->interpolationFrames));
    HLib_ResumeTask(task);
}

#if SHENMUE_IS_S1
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

float FILM_GetExtent(Task *unused0) {
    return 0.0f;
}
#endif

void SetFilmFade(Task *task, int32_t mode, uint32_t frames) {
    ColourBlendPair fade;
    fade.interpolationFrames = frames;
    switch (mode) {
    case 2:
        fade.colourA.red = 255;
        fade.colourA.green = 255;
        fade.colourA.blue = 255;
        fade.colourA.alpha = 255;
        fade.colourB.red = 0;
        fade.colourB.green = 255;
        fade.colourB.blue = 255;
        fade.colourB.alpha = 255;
        break;
    case 3:
        fade.colourA.red = 0;
        fade.colourA.green = 255;
        fade.colourA.blue = 255;
        fade.colourA.alpha = 255;
        fade.colourB.red = 255;
        fade.colourB.green = 255;
        fade.colourB.blue = 255;
        fade.colourB.alpha = 255;
        break;
    case 0:
        fade.colourA.red = 255;
        fade.colourA.green = 0;
        fade.colourA.blue = 0;
        fade.colourA.alpha = 0;
        fade.colourB.red = 0;
        fade.colourB.green = 0;
        fade.colourB.blue = 0;
        fade.colourB.alpha = 0;
        break;
    case 1:
    default:
        fade.colourA.red = 0;
        fade.colourA.green = 0;
        fade.colourA.blue = 0;
        fade.colourA.alpha = 0;
        fade.colourB.red = 255;
        fade.colourB.green = 0;
        fade.colourB.blue = 0;
        fade.colourB.alpha = 0;
        break;
    }
#if SHENMUE_IS_DEMO
    RegisterFadeForTask(task, &fade);
#else
    ConstructColours(task, &fade, ApplyImmediately);
#endif
}
#endif
