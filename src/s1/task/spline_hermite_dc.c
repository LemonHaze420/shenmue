#include "common/types_dc.h"
#include "shenmue_dc.h"

#include "s1/task/gull_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/scen/scen_dc.h"
#include "s1/task/scen/arguments_dc.h"
#include "s1/task/came_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/dynamic_map_dc.h"
#include "s1/render_callbacks_dc.h"
#include "platform/dc/sdk_dc.h"
#include "platform/dc/matrix_dc.h"

#elif !SHENMUE_IS_DC || SHENMUE_IS_S1
#include "s1/boot_dc.h"
#include "s1/file_loader_dc.h"
#include "common/matrix_stack_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/fcv_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/dynamic_map_dc.h"
#include "s1/game_display_dc.h"
#include "s1/startup_assets_dc.h"
#include "s1/task/scen/arguments_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/pack_base_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/task/drwp_dc.h"
#include "common/types_dc.h"

#include "platform/dc/matrix_dc.h"
#include <mathf.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

float Vector3_Distance(const Vector3 *first, const Vector3 *second);
Mt5Object *PAKF_CloneModel(PackModel *model);

enum { kGullPayloadToken = SHEN_NAME4('G', 'U', 'L', 'P') };
enum { kMaximumSplineKeys = 512 };

int32_t HermiteSpline_GetInterpolated3D(const GullSplinePayload *spline, float time, Vector3 *output) {
    int32_t result;
    const int32_t count = spline->keyCount[0];
    float *const times = spline->keyTimes;
    float *const *values = spline->keyValues;
    result = HermiteSpline_InterpolateFCVKey(&output->x, time, count, times, *values++, spline->keySlopes[0]);
    if (result > 0) {
        HermiteSpline_InterpolateFCVKey(&output->y, time, count, times, *values++, spline->keySlopes[1]);
        HermiteSpline_InterpolateFCVKey(&output->z, time, count, times, *values, spline->keySlopes[2]);
    }
    return result;
}

void SPLI_Alloc(GullSplinePayload *spline) {
    float x0, y0, z0;
    float x1, y1, z1;
    int32_t iteration;
    int32_t key;
    int32_t count;
    float *time;
    const float *endTime;
    const float *length0;
    int32_t step;
    int32_t axis;
    float length;
    float segment;
    float span;
    float dx, dy, dz;
    int32_t converged;
    float lengths[200];
    const int32_t keyCount = spline->keyCount[0];
    float *times = spline->keyTimes;
    const float *xValues = spline->keyValues[0];
    const float *yValues = spline->keyValues[1];
    const float *zValues = spline->keyValues[2];
    float *lengthCursor;
    float *const firstLength = lengths;

    x0 = *xValues++;
    y0 = *yValues++;
    z0 = *zValues++;
    *times = 0.0f;
    for (count = keyCount - 1; count != 0; --count) {
        x1 = *xValues++;
        y1 = *yValues++;
        z1 = *zValues++;
        dx = x1 - x0;
        dy = y1 - y0;
        dz = z1 - z0;
        x0 = x1;
        y0 = y1;
        z0 = z1;
        times[1] = times[0] + SHEN_SQRT(dx * dx + dy * dy + dz * dz);
        ++times;
    }
    for (axis = 0; axis < 3; ++axis)
        AllocSPLI(spline->keySlopes[axis], keyCount, spline->keyTimes, spline->keyValues[axis], spline->endpointSlopes[axis]);

    xValues = spline->keyValues[0];
    yValues = spline->keyValues[1];
    zValues = spline->keyValues[2];
    times = spline->keyTimes;
    for (iteration = 0; iteration < 0; ++iteration) {
        if (iteration % 100 == 0) {
        }
        for (axis = 0; axis < 3; ++axis)
            AllocSPLI(spline->keySlopes[axis], keyCount, spline->keyTimes, spline->keyValues[axis], spline->endpointSlopes[axis]);
        lengthCursor = firstLength;
        *lengthCursor = 0.0f;
        length = 0.0f;
        time = spline->keyTimes;
        endTime = spline->keyTimes + 1;
        for (key = 0; key < keyCount - 1; ++key) {
            segment = 0.0f;
            span = *endTime++ - *time;
            ++time;
            for (step = 0; step < 40; ++step) {
                const float t0 = (float)step * span / 40.0f + length;
                const float t1 = (float)(step + 1) * span / 40.0f + length;
                HermiteSpline_InterpolateFCVKey(&x0, t0, keyCount, times, xValues, spline->keySlopes[0]);
                HermiteSpline_InterpolateFCVKey(&y0, t0, keyCount, times, yValues, spline->keySlopes[1]);
                HermiteSpline_InterpolateFCVKey(&z0, t0, keyCount, times, zValues, spline->keySlopes[2]);
                HermiteSpline_InterpolateFCVKey(&x1, t1, keyCount, times, xValues, spline->keySlopes[0]);
                HermiteSpline_InterpolateFCVKey(&y1, t1, keyCount, times, yValues, spline->keySlopes[1]);
                HermiteSpline_InterpolateFCVKey(&z1, t1, keyCount, times, zValues, spline->keySlopes[2]);
                dx = x1 - x0;
                dy = y1 - y0;
                dz = z1 - z0;
                segment += SHEN_SQRT(dx * dx + dy * dy + dz * dz);
            }
            lengthCursor[1] = lengthCursor[0] + segment;
            ++lengthCursor;
            length += segment;
        }
        converged = 1;
        time = spline->keyTimes;
        length0 = firstLength;
        for (count = keyCount; count != 0; --count) {
            const float delta = *time - *length0;
            *time = *length0++;
            if (SHEN_FABS(delta) > 0.001f)
                converged = 0;
            ++time;
        }
        if (converged)
            break;
    }
}

#endif
