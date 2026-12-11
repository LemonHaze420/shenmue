#include "s1/task/film_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/render_callbacks_dc.h"
#include "platform/dc/ninja_dc.h"
#if SHENMUE_IS_S1
#include "s1/initialization_dc.h"
#endif

static void DrawFilmColour(void *parameter) {
    FilmColourInterpolation *interpolation;
    NJS_POLYGON_VTX vertices[4];
#if SHENMUE_IS_S1
    if (!g_framePresentationPermission)
        return;
#endif
    interpolation = ((FilmColourInterpolation *)(parameter));
    vertices[0].x = 0;
    vertices[0].y = 0;
    vertices[0].z = 100;
    vertices[0].col = interpolation->packedColour;
    vertices[1].x = 640;
    vertices[1].y = 0;
    vertices[1].z = 100;
    vertices[1].col = interpolation->packedColour;
    vertices[2].x = 0;
    vertices[2].y = 480;
    vertices[2].z = 100;
    vertices[2].col = interpolation->packedColour;
    vertices[3].x = 640;
    vertices[3].y = 480;
    vertices[3].z = 100;
    vertices[3].col = interpolation->packedColour;
    njDrawPolygon(vertices, 4, 1);
}

bool FILM_Callback_0(void *parameter) {
    FilmColourInterpolation *const work = ((FilmColourInterpolation *)(parameter));
    if (work->remainingFrames) {
#if SHENMUE_IS_S1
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
#else
        size_t component;
        --work->remainingFrames;
        for (component = 0; component < 4; ++component) {
            if (!work->remainingFrames)
                work->current[component] = work->target[component];
            else
                work->current[component] += work->delta[component];
        }
#endif
    }
    if (work->current[0]) {
#if SHENMUE_IS_S1
        work->packedColour = ((((uint32_t)(work->current[0] >> 16)) & 255U) << 24) |
            ((((uint32_t)(work->current[1] >> 16)) & 255U) << 16) | ((((uint32_t)(work->current[2] >> 16)) & 255U) << 8) |
            (((uint32_t)(work->current[3] >> 16)) & 255U);
#else
        work->packedColour = (((uint32_t)(work->current[0] >> 16)) & 255U) << 24;
        work->packedColour |= (((uint32_t)(work->current[1] >> 16)) & 255U) << 16;
        work->packedColour |= (((uint32_t)(work->current[2] >> 16)) & 255U) << 8;
        work->packedColour |= ((uint32_t)(work->current[3] >> 16)) & 255U;
#endif
        SubmitRenderCallback(DrawFilmColour, work);
    }
#if SHENMUE_IS_S1
    if (!work->remainingFrames)
        return false;
    return true;
#else
    return work->remainingFrames != 0;
#endif
}

#endif
