#include "shenmue_dc.h"
#include "s1/task/film_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/render_callbacks_dc.h"
#include "s1/screen_space_dc.h"
#include "platform/dc/ninja_dc.h"
#include <string.h>

float FILM_GetExtent(Task *task) {
    return ((const TrialFilmTaskData *)(HLib_GetTaskDataForTask(task)))->extent;
}

Task *FILM_Init(uint16_t queue) {
    Task *const task = HLib_EnqueueTaskWithParameter(FILM_Callback, queue, 2, sizeof(TrialFilmTaskData));
    TrialFilmTaskData *const work = ((TrialFilmTaskData *)(HLib_GetTaskDataForTask(task)));
    memset(work, 0, sizeof(*work));
    work->token = TASK_SCFT;
    HLib_DelayTask(task, 0);
    return task;
}

void RegisterFadeForTask(Task *task, const ColourBlendPair *parameters) {
    size_t component;
    TrialFilmTaskData *const work = ((TrialFilmTaskData *)(HLib_GetTaskDataForTask(task)));
    const uint8_t *const first = ((const uint8_t *)(&parameters->colourA));
    const uint8_t *const second = ((const uint8_t *)(&parameters->colourB));
    for (component = 0; component < 4; ++component) {
        work->interpolation.current[component] = ((int32_t)(first[component])) << 16;
        work->interpolation.target[component] = ((int32_t)(second[component])) << 16;
        work->interpolation.delta[component] = parameters->interpolationFrames ?
            (work->interpolation.target[component] - work->interpolation.current[component]) / ((int32_t)(parameters->interpolationFrames)) :
            0;
    }
    work->interpolation.remainingFrames = parameters->interpolationFrames;
    SetMainCallbackToInitForCleanup(task);
}

static bool UpdateFilmExtent(TrialFilmTaskData *work);

void FILM_Callback(TaskData *parameter) {
    TrialFilmTaskData *const work = ((TrialFilmTaskData *)(parameter));
    FILM_Callback_0(&work->interpolation);
    UpdateFilmExtent(work);
}

int32_t FILM_IsColourFadeActive(Task *task) {
    const FilmColourInterpolation *const interpolation = &(((const TrialFilmTaskData *)(HLib_GetTaskDataForTask(task)))->interpolation);
    if (!interpolation->remainingFrames)
        return 0;
    return 1;
}

static void DrawFilmExtent(void * unused) {
}

static bool UpdateFilmExtent(TrialFilmTaskData *work) {
    if (work->extentIncreasing) {
        if (work->extent < 64.0f) {
            work->extent += work->extentStep;
            if (work->extent > 64.0f)
                work->extent = 64.0f;
        }
    } else {
        if (work->extent <= 0.0f)
            return false;
        work->extent -= work->extentStep;
        if (work->extent < 0.0f)
            work->extent = 0.0f;
    }
    if (work->extent <= 0.0f)
        return false;
    SubmitRenderCallback(DrawFilmExtent, &work->extentIncreasing);
    return true;
}

void FILM_SetExtent(Task *task, uint32_t flags, int32_t frames) {
    TrialFilmTaskData *const work = ((TrialFilmTaskData *)(HLib_GetTaskDataForTask(task)));
    work->extentStep = 64.0f / ((float)(frames));
    work->extentIncreasing = (flags & 1U) != 0;
    if (flags & 2U)
        work->extent = work->extentIncreasing ? 64.0f : 0.0f;
    HLib_ResumeTask(task);
}

void SetFilmFade(Task *task, int32_t mode, uint32_t frames) {
    const uint8_t colour = mode == 2 || mode == 3 ? 255 : 0;
    const uint8_t first = mode == 0 || mode == 2 ? 255 : 0;
    ColourBlendPair fade = {0};
    fade.colourA.red = first;
    fade.colourA.green = colour;
    fade.colourA.blue = colour;
    fade.colourA.alpha = colour;
    fade.colourB.red = ((uint8_t)(255 - first));
    fade.colourB.green = colour;
    fade.colourB.blue = colour;
    fade.colourB.alpha = colour;
    fade.interpolationFrames = frames;
    RegisterFadeForTask(task, &fade);
}

void ConstructColours(Task *task, const ColourBlendPair *parameters, ConstructColourMode unused) {
    RegisterFadeForTask(task, parameters);
}

#endif
