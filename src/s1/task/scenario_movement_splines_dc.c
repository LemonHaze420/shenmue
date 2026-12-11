#include "shenmue_dc.h"
#include "s1/task/scen/scen_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/fcv_dc.h"

void AllocSPLI_Wrapper_AnimatedMovementCurveWork(AnimatedMovementCurveWork *work) {
    int32_t axis;
    for (axis = 0; axis < 9; ++axis) {
        if (work->channels[axis].keyCount)
#if SHENMUE_IS_DEMO
            InitializeFcvSplineReader(&work->channels[axis], nullptr, work->channels[axis].keyCount, work->channels[axis].times, work->channels[axis].values,
                work->channels[axis].slopes, 0);
#else
            InitializeFcvSplineReader(&work->channels[axis], nullptr, work->channels[axis].keyCount, work->channels[axis].times, work->channels[axis].values,
                work->channels[axis].slopes);
#endif
    }
    work->frame = 0;
}

int32_t AnimatedMoveObject_ReadFCVKey_Internal_AnimatedMovementCurveWork(AnimatedMovementCurveWork *work, AnimatedMovementSample *sample) {
    float time;
    float values[9];
    int32_t result;
    int32_t axis;
    time = ((float)(work->frame++)) / 30.0f;

    result = 0;
    for (axis = 0; axis < 9; ++axis) {
        if (work->channels[axis].keyCount)
            result |= Sequence_ReadFCVKey(&work->channels[axis], time, &values[axis]);
    }
    sample->position.x = values[0];
    sample->position.y = values[1];
    sample->position.z = values[2];
    sample->rotation.x = ((int32_t)((values[3] * 8192.0f) / 45.0f)) & 0xffff;
    sample->rotation.y = ((int32_t)((values[4] * 8192.0f) / 45.0f)) & 0xffff;
    sample->rotation.z = ((int32_t)((values[5] * 8192.0f) / 45.0f)) & 0xffff;
    sample->root.x = values[6];
    sample->root.y = values[7];
    sample->root.z = values[8];
    return result != 0;
}

void FreeMovementSplines(AnimatedMovementCurveWork *work) {
    int32_t axis;
    for (axis = 0; axis < 9; ++axis) {
        if (work->channels[axis].keyCount)
            HLib_FreeTaskDataDefault(((TaskData *)(work->channels[axis].coefficients)));
    }
}

#endif
