#include "platform/dc/particle_effects_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1 || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM))
#include "common/types_dc.h"
#include <math.h>
#include <mathf.h>


void FftReverse16(Vector2 *values) {
    {
        const float firstX = values[1].x, firstY = values[1].y, secondX = values[8].x, secondY = values[8].y;
        values[8].x = firstX;
        values[8].y = firstY;
        values[1].x = secondX;
        values[1].y = secondY;
    }
    {
        const float firstX = values[2].x, firstY = values[2].y, secondX = values[4].x, secondY = values[4].y;
        values[4].x = firstX;
        values[4].y = firstY;
        values[2].x = secondX;
        values[2].y = secondY;
    }
    {
        const float firstX = values[3].x, firstY = values[3].y, secondX = values[12].x, secondY = values[12].y;
        values[12].x = firstX;
        values[12].y = firstY;
        values[3].x = secondX;
        values[3].y = secondY;
    }
    {
        const float firstX = values[5].x, firstY = values[5].y, secondX = values[10].x, secondY = values[10].y;
        values[10].x = firstX;
        values[10].y = firstY;
        values[5].x = secondX;
        values[5].y = secondY;
    }
    {
        const float firstX = values[7].x, firstY = values[7].y, secondX = values[14].x, secondY = values[14].y;
        values[14].x = firstX;
        values[14].y = firstY;
        values[7].x = secondX;
        values[7].y = secondY;
    }
    {
        const float firstX = values[11].x, firstY = values[11].y, secondX = values[13].x, secondY = values[13].y;
        values[13].x = firstX;
        values[13].y = firstY;
        values[11].x = secondX;
        values[11].y = secondY;
    }
}

#if SHENMUE_IS_DEMO
void PARTICLE_NoOp_0(void) {
}
#endif

void FftInverseHalves(Vector2 *values, int32_t logSize) {
    const int16_t quarter = (int16_t)((int16_t)(1 << logSize) >> 2);
    int16_t index = 0;
    do {
        Vector2 first, second;
        first = values[index];
        second = values[quarter + index];
        values[index].y = first.y + second.y;
        values[index].x = first.x + second.x;
        values[quarter + index].y = first.y - second.y;
        values[quarter + index].x = first.x - second.x;
        ++index;
    } while (index != quarter);
    index = 0;
    do {
        Vector2 first, second;
        first = values[quarter * 2 + index];
        second = values[quarter * 3 + index];
        values[quarter * 2 + index].y = first.y + second.y;
        values[quarter * 2 + index].x = first.x + second.x;
        values[quarter * 3 + index].y = first.x - second.x;
        values[quarter * 3 + index].x = second.y - first.y;
        ++index;
    } while (index != quarter);
}


void FftInverseScale(Vector2 *values, int32_t logSize, const float *scale) {
    const uint32_t half = (1U << logSize) >> 1;
    const float factor = *scale;
    uint32_t group = 0;
    do {
        const uint32_t index = group * 2;
        Vector2 first, second, third, fourth;
        first = values[index];
        second = values[half + index];
        third = values[index + 1];
        fourth = values[half + index + 1];
        values[half + index].y = (first.y - second.y) * factor;
        values[half + index].x = (first.x - second.x) * factor;
        values[index].y = (first.y + second.y) * factor;
        values[index].x = (first.x + second.x) * factor;
        values[half + index + 1].y = (third.y - fourth.y) * factor;
        values[half + index + 1].x = (third.x - fourth.x) * factor;
        values[index + 1].y = (third.y + fourth.y) * factor;
        values[index + 1].x = (third.x + fourth.x) * factor;
        ++group;
    } while (group != half / 2);
}


void FftRadix4(Vector2 *values, int32_t logSize, const Vector2 *twiddles) {
    uint32_t size;
    int32_t remaining;
    const Vector2 *pairTwiddle;
    const Vector2 *groupTwiddle;
    Vector2 first;
    Vector2 second;
    Vector2 third;
    Vector2 fourth;
    float firstDifferenceX;
    float firstDifferenceY;
    float firstSumX;
    float firstSumY;
    Vector2 firstProduct;
    float secondDifferenceX;
    float secondDifferenceY;
    float secondSumX;
    float secondSumY;
    Vector2 secondProduct;
    float sumDifferenceX;
    float sumDifferenceY;
    float productDifferenceX;
    float productDifferenceY;
    float firstTwiddleX;
    float firstTwiddleY;
    float secondTwiddleX;
    float secondTwiddleY;
    float sumTwiddleX;
    float sumTwiddleY;
    float productTwiddleX;
    float productTwiddleY;

    size = logSize < 0 ? 0U : 1U << ((uint32_t)(logSize)&31U);

    remaining = (int32_t)(size) >> 2;

    pairTwiddle = twiddles;

    groupTwiddle = twiddles;
    do {

        first = values[0];

        second = values[1];

        third = values[2];

        fourth = values[3];

        firstDifferenceX = first.x - second.x;

        firstDifferenceY = first.y - second.y;

        firstSumX = first.x + second.x;

        firstSumY = first.y + second.y;

        firstTwiddleX = firstDifferenceX * pairTwiddle[0].x;

        firstTwiddleY = firstDifferenceX * pairTwiddle[0].y;

        firstProduct.x = SHEN_FMA(firstDifferenceY, pairTwiddle[0].y, firstTwiddleX);
        firstProduct.y = SHEN_FMA(firstDifferenceY, pairTwiddle[0].x, -firstTwiddleY);

        secondDifferenceX = third.x - fourth.x;

        secondDifferenceY = third.y - fourth.y;

        secondSumX = third.x + fourth.x;

        secondSumY = third.y + fourth.y;

        secondTwiddleX = secondDifferenceX * pairTwiddle[1].x;

        secondTwiddleY = secondDifferenceX * pairTwiddle[1].y;

        secondProduct.x = SHEN_FMA(secondDifferenceY, pairTwiddle[1].y, secondTwiddleX);
        secondProduct.y = SHEN_FMA(secondDifferenceY, pairTwiddle[1].x, -secondTwiddleY);

        sumDifferenceX = firstSumX - secondSumX;

        sumDifferenceY = firstSumY - secondSumY;

        sumTwiddleX = groupTwiddle->x * sumDifferenceX;

        sumTwiddleY = groupTwiddle->y * sumDifferenceX;
        values[0].y = firstSumY + secondSumY;
        values[0].x = firstSumX + secondSumX;
        values[2].y = SHEN_FMA(groupTwiddle->x, sumDifferenceY, -sumTwiddleY);
        values[2].x = SHEN_FMA(groupTwiddle->y, sumDifferenceY, sumTwiddleX);

        productDifferenceX = firstProduct.x - secondProduct.x;

        productDifferenceY = firstProduct.y - secondProduct.y;

        productTwiddleX = groupTwiddle->x * productDifferenceX;

        productTwiddleY = groupTwiddle->y * productDifferenceX;
        values[1].y = firstProduct.y + secondProduct.y;
        values[1].x = firstProduct.x + secondProduct.x;
        values[3].y = SHEN_FMA(groupTwiddle->x, productDifferenceY, -productTwiddleY);
        values[3].x = SHEN_FMA(groupTwiddle->y, productDifferenceY, productTwiddleX);
        values += 4;
        pairTwiddle += 2;
        ++groupTwiddle;
        remaining = (int32_t)((uint32_t)(remaining)-1U);
    } while (remaining);
}


#endif
