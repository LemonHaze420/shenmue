#include "shenmue_dc.h"
#include "s1/task/char_hand_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1) && (!defined(SHENMUE_S1_SHC) || SHENMUE_IS_DEMO)

int32_t HMOT_SampleAngle(int32_t count, const HandAngleKey *keys, int32_t frame) {
    float value;
    int32_t upper = count;
    int32_t lower = 0;
    do {
        const int32_t middle = ((uint32_t)(lower + upper)) >> 1;
        if (keys[middle].frame >= frame)
            upper = middle;
        else
            lower = middle;
    } while (upper > lower + 1);

    if (!upper) {
        value = keys[0].angleDegrees;
    } else {
        const HandAngleKey *const previous = &keys[upper - 1];
        if (upper >= count || previous->frame == frame) {
            value = previous->angleDegrees;
        } else {
            float span;
            float fraction;
            float square;
            float cubic;
            float nextSlope;
            float previousSlope;
            float blend;
            float nextValue;
            float previousValue;
            const HandAngleKey *const next = previous + 1;
            span = ((float)(next->frame - previous->frame));
            fraction = ((float)(frame - previous->frame)) / span;
            square = fraction * fraction;
            cubic = square * fraction - square;
            nextSlope = next->inTangent * cubic;
            previousSlope = previous->outTangent * (fraction - square + cubic);
            cubic += cubic;
            blend = square - cubic;
            nextValue = next->angleDegrees * blend;
            previousValue = previous->angleDegrees * (1.0f - blend);
            value = span * (previousSlope + nextSlope) + (previousValue + nextValue);
        }
    }
    return ((int32_t)(value * 182.04445f));
}

void HMOT_ComputeTargetDeltasRecursive(
    int32_t frame, Vector3i *targets, const HandFingerNode **hierarchy, const HandBindTransform **bind, const HandFingerCurveSet **curves) {
    int32_t child;
    int32_t axis;
    HandFingerNode node;
    int32_t angles[3];
    int32_t *target;
    node = *(*hierarchy)++;
    angles[0] = 0;
    angles[1] = 0;
    angles[2] = 0;
    if (node.jointIndex) {
        const float radiansToAngle = 10430.378f;
        angles[0] = ((int32_t)((*bind)->value.x * radiansToAngle));
        angles[1] = ((int32_t)((*bind)->value.y * radiansToAngle));
        angles[2] = ((int32_t)((*bind)->value.z * radiansToAngle));
    }
    target = &targets[node.jointIndex].x;
    target[0] = angles[0];
    target[1] = angles[1];
    target[2] = angles[2];
    if (*curves) {
        for (axis = 0; axis < 3; ++axis) {
            const HandAngleKeyDescriptor *const key = &(*curves)->axes[axis];
            if (key->count > 0)
                angles[axis] = HMOT_SampleAngle(key->count, key->keys, frame);
        }
        ++*curves;
    }
    for (axis = 0; axis < 3; ++axis)
        target[axis] = ((int32_t)(((uint32_t)(angles[axis])) - ((uint32_t)(target[axis]))));
    ++*bind;
    for (child = node.childCount; child > 0; --child)
        HMOT_ComputeTargetDeltasRecursive(frame, targets, hierarchy, bind, curves);
}

void HND_ComputeTargetDeltas(int32_t frame, HandAnimationState *animation) {
    const HandFingerNode *hierarchy = animation->motionDescriptor->hierarchy;
    const HandBindTransform *bind = animation->motionDescriptor->bindTransforms;
    const HandFingerCurveSet *curves = animation->animationCurves;
    HMOT_ComputeTargetDeltasRecursive(frame, animation->targetAngleDeltas, &hierarchy, &bind, &curves);
}

#endif
