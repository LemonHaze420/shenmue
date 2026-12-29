#include "common/math_dc.h"
#include <math.h>
#include <mathf.h>
#include "common/types_dc.h"
#include "platform/dc/sdk_dc.h"
















#if !defined(SHENMUE_S1_SHC) || defined(SHENMUE_TARGET_S1_DC_PASSPORT) || !SHENMUE_IS_S1
void CalculateFixedSinCos(uint32_t angle, Vector2 *output) {
    output->y = njCos((int32_t)(angle));
    output->x = njSin((int32_t)(angle));
}

float CalculateFixedSinCosSum(uint32_t angle, float sine, float cosine) {
    return sine * njSin((int32_t)(angle)) + cosine * njCos((int32_t)(angle));
}

float CalculateFixedTangent(uint32_t angle) {
    Vector2 values;
    CalculateFixedSinCos(angle, &values);
    return values.y == 0.0f ? 0.0f : values.x / values.y;
}
#endif

#if !defined(SHENMUE_S1_SHC)
float CalculatePlanarDistanceSquaredBetweenPoints(const Vector3 *first, const Vector3 *second) {
    const float x = first->x - second->x;
    const float z = first->z - second->z;
    return x * x + z * z;
}
#endif

uint16_t atan_fixed16(float value) {
    const float reduced = value > 1.0f || value < -1.0f ? 1.0f / value : value;
    const float square = reduced * reduced;
    float fraction = 0.0f;
    { int32_t index; for (index = 13; index >= 1; --index)
        fraction = ((float)(index * index) * square) / ((float)(index * 2 + 1) + fraction); }
    {
    const float radians = reduced / (1.0f + fraction);
    const float turn = u32AsFloat(0x40c90fdbU);
    const float scaled = ((radians + turn) * 65536.0f) / turn + 0.5f;
    const uint16_t angle = (uint16_t)((int32_t)(scaled));
    if (value > 1.0f)
        return (uint16_t)(0x4000U - angle);
    if (value < -1.0f)
        return (uint16_t)(0xc000U - angle);
    return angle;
}
}

#if !defined(SHENMUE_S1_SHC)
float CalculatePlanarMagnitude(float x, float z) {
    float magnitude = x * x + z * z;
    magnitude = SHEN_SQRT(magnitude);
    return magnitude;
}

float Vector3_CalcMagnitude(const Vector3 *value) {
    return njScalor(value);
}
#endif

float ceil_float(float value) {
    const float negated = -value;
    const float magnitude = fabsf(negated);
    if (magnitude >= 8388608.0f)
        return value;
    {
    const int32_t whole = (magnitude != magnitude) ? (-2147483647 - 1) : (int32_t)(magnitude);
    if (!(0.0f > negated))
        return -(float)(whole);
    if (magnitude - (float)(whole) == 0.0f)
        return value;
    return (float)(whole) + 1.0f;
}
}

int32_t TruncateToInt32(float value) {
    if (value >= 2147483648.0f)
        return 2147483647;
    if (!(value > -2147483648.0f))
        return (-2147483647 - 1);
    return (int32_t)(value);
}

#if !defined(SHENMUE_S1_SHC) || defined(SHENMUE_TARGET_S1_DC_PASSPORT) || !SHENMUE_IS_S1
float CalculateFixedCosine(uint32_t angle) {
    return njCos((int32_t)(angle));
}
#endif

#if SHENMUE_IS_S1
void InterpolateVector3InPlace(Vector3 *value, const Vector3 *target, float step) {
    if (fabsf(step) < 1.1920929e-07f)
        return;
    if (!(fabsf(target->x - value->x) < 1.1920929e-07f))
        value->x += (target->x - value->x) * step;
    if (!(fabsf(target->y - value->y) < 1.1920929e-07f))
        ((float *)(value))[1] += (((const float *)(target))[1] - ((float *)(value))[1]) * step;
    if (!(fabsf(target->z - value->z) < 1.1920929e-07f))
        ((float *)(value))[2] += (((const float *)(target))[2] - ((float *)(value))[2]) * step;
}
#else
void InterpolateVector3InPlace(Vector3 *value, const Vector3 *target, float step) {
    value->x += step * (target->x - value->x);
    value->y += step * (target->y - value->y);
    value->z += step * (target->z - value->z);
}
#endif


#if !defined(SHENMUE_S1_SHC)
float CalculateDistanceBetweenPoints(const Vector3 *first, const Vector3 *second) {
    Vector3 delta;
    delta.x = first->x - second->x;
    delta.y = first->y - second->y;
    delta.z = first->z - second->z;
    return njScalor(&delta);
}

float CalculatePlanarDistanceBetweenPoints(const Vector3 *first, const Vector3 *second) {
    const float x = first->x - second->x;
    const float z = first->z - second->z;
    float distance = x * x + z * z;
    distance = SHEN_SQRT(distance);
    return distance;
}


float CalculateDistanceSquaredBetweenPoints(const Vector3 *first, const Vector3 *second) {
    Vector3 delta;
    delta.x = first->x - second->x;
    delta.y = first->y - second->y;
    delta.z = first->z - second->z;
    return njInnerProduct(&delta, &delta);
}
#endif



#if !defined(SHENMUE_S1_SHC) || defined(SHENMUE_TARGET_S1_DC_PASSPORT) || !SHENMUE_IS_S1
float CalculateFixedSine(uint32_t angle) {
    return njSin((int32_t)(angle));
}
#endif

Matrix4x4 Matrix4x4_MultiplyValues(const Matrix4x4 *left, const Matrix4x4 *right) {
    Matrix4x4 output = {0};
    { int row; for (row = 0; row < 4; ++row) {
        { int column; for (column = 0; column < 4; ++column) {
            { int inner; for (inner = 0; inner < 4; ++inner) {
                ((float *)&output.rows[row])[column] += ((float *)&left->rows[row])[inner] * ((float *)&right->rows[inner])[column];
            } }
        } }
    } }
    return output;
}

void Matrix4x4_preTranslateValue(Matrix4x4 *m, float x, float y, float z) {
    { int c; for (c = 0; c < 4; ++c) {
        ((float *)&m->rows[3])[c] += ((float *)&m->rows[0])[c] * x + ((float *)&m->rows[1])[c] * y + ((float *)&m->rows[2])[c] * z;
    } }
}


Vector4 *Vector4_ProjectPoint(const Matrix4x4 *transform, Vector4 *output, const Vector4 *input) {
    const float x = input->x, y = input->y, z = input->z;
    const float depth = ((x * transform->rows[2].x + y * transform->rows[2].y) + z * transform->rows[2].z) + transform->rows[2].w;
    const float w = ((x * transform->rows[3].x + y * transform->rows[3].y) + z * transform->rows[3].z) + transform->rows[3].w;
    const float inverse = 1.0f / w;
    const float outY = inverse * (((x * transform->rows[1].x + y * transform->rows[1].y) + z * transform->rows[1].z) + transform->rows[1].w);
    output->x = inverse * (((y * transform->rows[0].y + x * transform->rows[0].x) + z * transform->rows[0].z) + transform->rows[0].w);
    output->y = outY;
    output->z = inverse * depth;
    output->w = inverse * w;
    return output;
}

float BoundsDistanceSquared(const Vector3 *minimum, const Vector3 *maximum, const Vector3 *position) {
    float distance = 0.0f;
    { unsigned axis; for (axis = 0; axis < 3; ++axis) {
        if (((const float *)minimum)[axis] > ((const float *)position)[axis]) {
            const float delta = ((const float *)minimum)[axis] - ((const float *)position)[axis];
            distance += delta * delta;
        }
        if (((const float *)position)[axis] > ((const float *)maximum)[axis]) {
            const float delta = ((const float *)position)[axis] - ((const float *)maximum)[axis];
            distance += delta * delta;
        }
    } }
    return distance;
}

uint16_t atan2_fixed16(float y, float x) {
    if (y > x) {
        if (-y > x)
            return x == 0.0f ? 0x8000U : (uint16_t)(atan_fixed16(y / x) + 0x8000U);
        return y == 0.0f ? 0x4000U : (uint16_t)(0x4000U - atan_fixed16(x / y));
    }
    if (-y > x)
        return y == 0.0f ? 0xc000U : (uint16_t)(0xc000U - atan_fixed16(x / y));
    return x == 0.0f ? 0U : atan_fixed16(y / x);
}

float cot_fixed16(uint16_t angle) {
    const float sine = sin_fixed16((int16_t)(angle));
    const float cosine = sin_fixed16((int16_t)(fixed16_cosine_angle(angle)));
    return cosine / sine;
}

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
int32_t acos_fixed16(float value) {
    if (fabsf(value) > 1.0f)
        return 0;
    return (0x4000U - asin_fixed16(value)) & 0xffffU;
}
#endif

int16_t asin_fixed16(float value) {
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    float norm;
    if (fabsf(value) > 1.0f)
        return 0;
    norm = sqrtf(1.0f - value * value);
    if (norm != 0.0f)
        return (int16_t)ArcTanFixed(value / norm);
    return value > 0.0f ? 0x4000 : (int16_t)0xc000;
#else
    if (fabsf(value) <= 1.0f) {
        const float norm = sqrtf(1.0f - value * value);
        if (norm != 0.0f)
            return (int16_t)((int32_t)(atanf(value / norm) * 65536.0f / 6.2831855f + 0.5f));
    }
    return value > 0.0f ? 0x4000 : (int16_t)(0xc000);
#endif
}




float Vector3_NormalizeInPlace(Vector3 *value) {
    const float magnitude = njScalor(value);
    njUnitVector(value);
    return magnitude;
}

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
float fast_logf_approx(float value) {
    int32_t divisor = 1;
    float result = 0.0f;
    float squared;
    float term;
    float previous;
    if (value < 1.1920929e-07f)
        return 0.0f;
    while (value >= 2.0f) {
        value /= 2.0f;
        result += 0.693147123f;
    }
    while (1.0f > value) {
        value *= 2.0f;
        result -= 0.693147123f;
    }
    value = (value - 1.0f) / (value + 1.0f);
    term = value * 2.0f;
    squared = value * value;
    do {
        previous = result;
        result += term / (float)divisor;
        term *= squared;
        divisor += 2;
    } while (result != previous);
    return result;
}
#else
static const float kLn2 = 0.693147123f;


float fast_logf_approx(float value) {
    float result = 0.0f;
    if (value < u32AsFloat(0x34000000U))
        return result;
    while (value >= 2.0f) {
        value *= 0.5f;
        result += kLn2;
    }
    while (1.0f > value) {
        value += value;
        result += -kLn2;
    }
    {
    const float t = (value - 1.0f) / (value + 1.0f);
    const float t2 = t * t;
    float term = t + t;
    float previous;
    int32_t divisor = 1;
    do {
        const float step = term / (float)(divisor);
        divisor += 2;
        previous = result;
        term *= t2;
        result += step;
    } while (result != previous);
    return result;
}
}
#endif

float fast_ldexpf(float value, int32_t exponent) {
    if (value == 0.0f)
        return 0.0f;
    {
    uint32_t bits = floatAsU32(value);
    const int32_t biased = (int32_t)((bits >> 23U) & 0xffU) + exponent;
    if (biased < 1) {
        const uint32_t shift = 1U - (uint32_t)(biased);
        bits = (bits & 0x80000000U) | (shift < 32U ? ((bits & 0x7fffffU) | 0x800000U) >> shift : 0U);
    } else if (biased > 254) {
        bits = (bits & 0x80000000U) | 0x7f800000U;
    } else {
        bits = (bits & 0x807fffffU) | ((uint32_t)(biased) << 23U);
    }
    return u32AsFloat(bits);
}
}


float fast_expf_approx(float value) {
    const float ln2 = 0.693147123f;
    const int32_t exponent = ((int32_t)(value / ln2 + (value >= 0.0f ? 0.5f : -0.5f)));
    float squared;
    float fraction;
    value -= (float)(exponent) * ln2;
    squared = value * value;
    fraction = squared / 14.0f;
    { int32_t term; for (term = 10; term >= 6; term -= 4)
        fraction = squared / ((float)(term) + fraction); }
    return fast_ldexpf(((value + fraction) + 2.0f) / ((fraction - value) + 2.0f), exponent);
}


#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
float fast_powf_approx(float base, float exponent) {
    int32_t whole = (int32_t)exponent;
    if (base == 0.0f)
        return exponent > 0.0f ? 0.0f : 1.0f;
    if (exponent == (float)(whole)) {
        float result;
        if (whole < 0) {
            whole = (int32_t)(0U - (uint32_t)(whole));
            base = 1.0f / base;
        }
        result = 1.0f;
        for (;;) {
            if ((whole & 1) != 0)
                result *= base;
            whole /= 2;
            if (!whole)
                break;
            base *= base;
        }
        return result;
    }
    if (0.0f > base)
        return 0.0f;
    return fast_expf_approx(exponent * fast_logf_approx(base));
}
#else
float fast_powf_approx(float base, float exponent) {
    int32_t whole = TruncateToInt32(exponent);
    if (base == 0.0f)
        return exponent <= 0.0f ? 1.0f : 0.0f;
    if (exponent == (float)(whole)) {
        float result = 1.0f;
        if (whole < 0) {
            whole = (int32_t)(0U - (uint32_t)(whole));
            base = 1.0f / base;
        }
        for (;;) {
            if ((whole & 1) != 0)
                result *= base;
            whole /= 2;
            if (!whole)
                return result;
            base *= base;
        }
    }
    if (0.0f > base)
        return 0.0f;
    return fast_expf_approx(fast_logf_approx(base) * exponent);
}
#endif

uint32_t *RadixSortIndicesBy4ByteKey(const float *keys, uint32_t count, uint32_t **indices, uint32_t **scratch)  {
    if (!keys || !(*indices) || !(*scratch) || count == 0)
        return (*indices);

    {
    bool alreadySorted = true;
    { uint32_t index; for (index = 0; index < count; ++index) {
        (*indices)[index] = index;
        if (index != 0 && keys[index - 1] > keys[index]) {
            alreadySorted = false;
        }
    } }
    if (alreadySorted)
        return (*indices);

    {
    uint32_t counts[4][256] = {0};
    { uint32_t index; for (index = 0; index < count; ++index) {
        const uint32_t key = floatAsU32(keys[index]);
        { unsigned byte; for (byte = 0; byte < 4; ++byte) {
            ++counts[byte][(key >> (byte * 8U)) & 0xffU];
        } }
    } }

    {
    uint32_t offsets[256] = {0};
    { unsigned byte; for (byte = 0; byte < 4; ++byte) {
        const unsigned shift = byte * 8U;
        const uint32_t first = (floatAsU32(keys[0]) >> shift) & 0xffU;
        if (counts[byte][first] == count) {
            if (byte == 3 && first >= 128) {
                { uint32_t index; for (index = 0; index < count; ++index) {
                    (*scratch)[index] = (*indices)[count - index - 1];
                } }
                { uint32_t *previous = *indices; *indices = *scratch; *scratch = previous; }
            }
            continue;
        }

        if (byte != 3) {
            offsets[0] = 0;
            { unsigned bucket; for (bucket = 1; bucket < 256; ++bucket) {
                offsets[bucket] = offsets[bucket - 1] + counts[byte][bucket - 1];
            } }
        } else {
            offsets[0] = 0;
            { unsigned bucket; for (bucket = 128; bucket < 256; ++bucket) {
                offsets[0] += counts[3][bucket];
            } }
            { unsigned bucket; for (bucket = 1; bucket < 128; ++bucket) {
                offsets[bucket] = offsets[bucket - 1] + counts[3][bucket - 1];
            } }
            offsets[255] = counts[3][255];
            { int bucket; for (bucket = 254; bucket >= 128; --bucket) {
                offsets[(size_t)(bucket)] = offsets[(size_t)(bucket + 1)] + counts[3][(size_t)(bucket)];
            } }
        }

        { uint32_t index; for (index = 0; index < count; ++index) {
            const uint32_t source = (*indices)[index];
            const uint32_t bucket = (floatAsU32(keys[source]) >> shift) & 0xffU;
            const uint32_t destination = byte == 3 && bucket >= 128 ? --offsets[bucket] : offsets[bucket]++;
            (*scratch)[destination] = source;
        } }
        { uint32_t *previous = *indices; *indices = *scratch; *scratch = previous; }
    } }
    return (*indices);
}
}
}
}


float cos_fixed16(uint16_t angle) {
    return sin_fixed16(((int16_t)(fixed16_cosine_angle(angle))));
}
