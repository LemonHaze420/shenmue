#include "s1/task/film_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/render_callbacks_dc.h"
#include "s1/screen_space_dc.h"
#if SHENMUE_IS_S1
#include "s1/initialization_dc.h"
#endif

#if SHENMUE_IS_DEMO
static bool UpdateFilmExtent(struct TrialFilmExtent *work);

void FILM_Callback(TaskData *parameter) {
    FILM_Callback_0(&((TrialFilmTaskData *)parameter)->interpolation);
    UpdateFilmExtent(&((TrialFilmTaskData *)parameter)->transition);
}
#else
void FILM_Callback(TaskData *parameter) {
    FilmTaskData *const work = ((FilmTaskData *)(parameter));
    FILM_Callback_0(&work->interpolation);
}
#endif

static void DrawFilmRectangle(int32_t left, int32_t top, int32_t right, int32_t bottom, float depth, uint32_t colour, int32_t blend) {
    OriginalStrip strip;
#if SHENMUE_IS_S1 && !defined(SHENMUE_TARGET_S1_DC_JP)
    if (!g_framePresentationPermission)
        return;
#endif
    strip.flags = 0;
    strip.corner0 = 0xffffffffU;
    strip.vertexCount = 0;
    strip.normalizedY1 = strip.normalizedX2 = 0.0f;
    strip.normalizedY2 = strip.normalizedX3 = 1.0f;
    strip.normalizedY3 = 0.0f;
    strip.corner0 = colour;
    aspect_ratio_2(&strip, left, top, right, bottom, 0);
    if (blend)
        strip.flags |= 0x400U;
    DrawOriginalStrip(&strip, depth);
}

static void DrawFilmColour(void *parameter) {
    FilmColourInterpolation *const interpolation = (FilmColourInterpolation *)parameter;
    DrawFilmRectangle(0, 0, 640, 480, 0.0f, interpolation->packedColour, 1);
}

bool FILM_Callback_0(void *parameter) {
    FilmColourInterpolation *const work = ((FilmColourInterpolation *)(parameter));
    if (work->remainingFrames) {
        if (--work->remainingFrames == 0) {
            work->current[0] = work->target[0];
            work->current[1] = work->target[1];
            work->current[2] = work->target[2];
            work->current[3] = work->target[3];
        } else {
            work->current[0] += work->delta[0];
            work->current[1] += work->delta[1];
            work->current[2] += work->delta[2];
            work->current[3] += work->delta[3];
        }
    }
    if (work->current[0]) {
        work->packedColour = ((((uint32_t)(work->current[0] >> 16)) & 255U) << 24) |
            ((((uint32_t)(work->current[1] >> 16)) & 255U) << 16) | ((((uint32_t)(work->current[2] >> 16)) & 255U) << 8) |
            (((uint32_t)(work->current[3] >> 16)) & 255U);
        SubmitRenderCallback(DrawFilmColour, work);
    }
    if (!work->remainingFrames)
        return false;
    return true;
}

#if SHENMUE_IS_DEMO
static void DrawFilmExtent(void * unused) {
}

static bool UpdateFilmExtent(struct TrialFilmExtent *work) {
    if (work->extentIncreasing) {
        if (work->extent < 64.0f) {
            work->extent += work->extentStep;
            if (!(work->extent < 64.0f))
                work->extent = 64.0f;
        }
    } else {
        if (!(work->extent > 0.0f))
            return false;
        work->extent -= work->extentStep;
        if (!(work->extent > 0.0f))
            work->extent = 0.0f;
    }
    if (!(work->extent > 0.0f))
        return false;
    SubmitRenderCallback(DrawFilmExtent, work);
    return true;
}
#endif
#endif
