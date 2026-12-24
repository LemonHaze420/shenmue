#include "shenmue_dc.h"
#include "s1/motion_sequence_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO

#include <mathf.h>

Vector3 g_motnSequenceRightAnkle;
Vector3 g_motnSequenceLeftAnkle;
Vector3 g_motnSequenceRoot;
int16_t g_motnSequenceYaw;

float MOTN_EvaluateSequenceCurve(float time, int32_t count, const MotionSequenceCurveKey *keys) {
    int32_t index;
    for (index = 0; index < count; ++index) {
        const MotionSequenceCurveKey *next = &(keys[index]);
        if (SHEN_FABS(next->time - time) < 1.1920929e-07f)
            return next->value;
        if (time < next->time) {
            MotionSequenceCurveKey *first;
            float distance;
            float inverse;
            float square;
            float cube;
            float inverseSquare;
            float squareBySpan;
            float cubeBySpanSquare;
            float cubeBySpanCube;
            float squareBySpanSquare;
            float twiceCube;
            float thriceSquare;
            float firstSlopeWeight;
            float nextSlopeWeight;
            float firstValueWeight;
            float nextValueWeight;
            float result;
            if (!index)
                return next->value;
            first = &(keys[index - 1]);
            distance = time - first->time;
            inverse = 1.0f / (next->time - first->time);
            square = distance * distance;
            cube = distance * square;
            inverseSquare = inverse * inverse;
            squareBySpan = square * inverse;
            cubeBySpanSquare = cube * inverseSquare;
            cubeBySpanCube = cubeBySpanSquare * inverse;
            squareBySpanSquare = square * inverseSquare;
            twiceCube = cubeBySpanCube * 2.0f;
            thriceSquare = squareBySpanSquare * 3.0f;
            firstSlopeWeight = ((distance + cubeBySpanSquare) - squareBySpan) - squareBySpan;
            nextSlopeWeight = cubeBySpanSquare - squareBySpan;
            firstValueWeight = (twiceCube - thriceSquare) + 1.0f;
            nextValueWeight = thriceSquare - twiceCube;
            result = first->value * firstValueWeight;
            result = SHEN_FMA(first->outSlope, firstSlopeWeight, result);
            result = SHEN_FMA(next->value, nextValueWeight, result);
            return SHEN_FMA(next->inSlope, nextSlopeWeight, result);
        }
    }
    return keys[count - 1].value;
}

void MOTN_UpdateSequenceAnchors(MotionNodeRuntime *source, MotionNodeRuntime *active) {
    float amount;
    float inverse;
    float right;
    float rightInverse;
    float left;
    float leftInverse;
    MotionNodeRuntime *const activeRight = MOTN_FindNode(17, active);
    MotionNodeRuntime * activeLeft;
    MotionNodeRuntime * sourceRight;
    MotionNodeRuntime * sourceLeft;

    if (!activeRight)
        return;
    activeLeft = MOTN_FindNode(11, active);
    if (!activeLeft || !source)
        return;
    sourceRight = MOTN_FindNode(17, source);
    if (!sourceRight)
        return;
    sourceLeft = MOTN_FindNode(11, source);
    if (!sourceLeft)
        return;
    amount = source->interpolationAmount;
    inverse = 1.0f - amount;
    g_motnSequenceRoot.x = SHEN_FMA(source->effectorPosition.x, inverse, amount * active->effectorPosition.x);
    g_motnSequenceRoot.y = SHEN_FMA(source->effectorPosition.y, inverse, amount * active->effectorPosition.y);
    g_motnSequenceRoot.z = SHEN_FMA(source->effectorPosition.z, inverse, amount * active->effectorPosition.z);
    g_motnSequenceYaw =
        ((int16_t)(((int32_t)(SHEN_FMA(inverse, ((float)(((int16_t)(g_cubicSequenceYaw + source->bindEuler.y)))), amount * ((float)(active->bindEuler.y)))))));
    right = sourceRight->interpolationAmount;
    rightInverse = 1.0f - right;
    g_motnSequenceRightAnkle.x = SHEN_FMA(sourceRight->effectorPosition.x, rightInverse, right * activeRight->effectorPosition.x);
    g_motnSequenceRightAnkle.y = SHEN_FMA(sourceRight->effectorPosition.y, rightInverse, right * activeRight->effectorPosition.y);
    g_motnSequenceRightAnkle.z = SHEN_FMA(sourceRight->effectorPosition.z, rightInverse, right * activeRight->effectorPosition.z);
    left = sourceLeft->interpolationAmount;
    leftInverse = 1.0f - left;
    g_motnSequenceLeftAnkle.x = SHEN_FMA(sourceLeft->effectorPosition.x, leftInverse, left * activeLeft->effectorPosition.x);
    g_motnSequenceLeftAnkle.y = SHEN_FMA(sourceLeft->effectorPosition.y, leftInverse, left * activeLeft->effectorPosition.y);
    g_motnSequenceLeftAnkle.z = SHEN_FMA(sourceLeft->effectorPosition.z, leftInverse, left * activeLeft->effectorPosition.z);
}

#endif
