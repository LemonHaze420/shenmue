#include "common/matrix_stack_dc.h"

#define CX1_MATRIX_METHOD(name) Matrix4x4_##name
void Matrix4x4_Multiply(const Matrix4x4 *matrix);
#define SHEN_REF(type) type *
#define SHEN_ADDRESS(value) value
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include <umachine.h>
#include <mathf.h>

#define SHENMUE_MATRIX_NULL 0
#define SHENMUE_MATRIX_FMA(a, b, c) ((a) * (b) + (c))
Matrix4x4 g_worldToScreenMatrix = {0};
#if !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1
Matrix4x4 g_savedWorkMatrix = {0};
#endif

float g_projectionViewportWidth = 640.0f;
float g_projectionViewportHeight = 480.0f;
float g_projectionViewportOriginY = 0.0f;
float g_projectionViewportOriginX = 0.0f;

float InnerProduct4(const Vector4 *first, const Vector4 *second) {
    return fipr((float *)&first->x, (float *)&second->x);
}

void CalcCameraTransform(const Vector4 *eye, const Vector4 *target, int16_t zAngle) {
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    const uint32_t angle = (uint16_t)zAngle;
    if (angle)
        Matrix4x4_RotateAroundZ_Wrapper(angle);
#else
    if ((uint16_t)(zAngle))
        RotateCurrentZ((uint16_t)(zAngle));
#endif
    {
    Vector3 direction;
    float horizontalSquared;
    direction.x = target->x - eye->x;
    direction.y = target->y - eye->y;
    direction.z = target->z - eye->z;
    horizontalSquared = direction.z * direction.z;
    horizontalSquared = SHENMUE_MATRIX_FMA(direction.x, direction.x, horizontalSquared);
    {
    const float inverseHorizontal = InverseSqrt(horizontalSquared);
    float fullSquared = horizontalSquared;
    fullSquared = SHENMUE_MATRIX_FMA(direction.y, direction.y, fullSquared);
    {
    const float inverseFull = InverseSqrt(fullSquared);
    RotateXSinCos(-(direction.y * inverseFull), inverseFull / inverseHorizontal);
    RotateYSinCos(direction.x * inverseHorizontal, -(direction.z * inverseHorizontal));
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    TranslateInverseVector((const Vector3 *)eye);
#else
    TranslateCurrent(-eye->x, -eye->y, -eye->z);
#endif
}
}
}
}

#if !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1
void TransformPosition(const Vector3 *input, Vector4 *output) {
    float vector[4];
    vector[0] = input->x;
    vector[1] = input->y;
    vector[2] = input->z;
    vector[3] = 1.0f;
    ftrv(vector, &output->x);
}
#endif

#if SHENMUE_IS_DEMO
void CX1_NoOp_4() {
}
#endif

#if SHENMUE_IS_DEMO
void CX1_NoOp_5() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void CX1_NoOp_1() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void CX1_NoOp_2() {
}
#endif

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
void CopyTransformMatrix(Matrix4x4 *destination, const Matrix4x4 *source) {
    if (!destination) {
        if (source)
            LoadMatrix(source);
    } else if (!source) {
        GetMatrix(destination);
    } else {
        float *out = (float *)destination;
        const float *in = (const float *)source;
        int count = 16;
        do {
            *out++ = *in++;
        } while (--count);
    }
}

void GetPreviousMatrix(Matrix4x4 *memory) {
    const Matrix4x4 *previous = g_matrixStack.top.stack - 1;
    if (memory)
        CopyTransformMatrix(memory, previous);
    else
        LoadMatrixPairs(previous);
}
#else
Matrix4x4 *GetMatrix(Matrix4x4 *memory) {
    if (!memory)
        memory = g_matrixStack.top.stack;
    njGetMatrix(memory);
    return memory;
}

void GetPreviousMatrix(Matrix4x4 *memory) {
    njSetMatrix(memory, g_matrixStack.top.stack - 1);
}
#endif

#if !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1
void SaveWorkMatrix() {
    GetMatrix(&g_savedWorkMatrix);
}

void RestoreWorkMatrix() {
    LoadMatrix(&g_savedWorkMatrix);
}

void GetTranslation(Vector3 *position) {
    njGetTranslation(SHENMUE_MATRIX_NULL, position);
}

void LoadMatrix(const Matrix4x4 *memory) {
    if (!memory)
        memory = g_matrixStack.top.stack;
    ld_ext((float (*)[4])memory);
}
#endif

#if SHENMUE_IS_DEMO
void CX1_NoOp_6() {
}
#endif

#if !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1
void CX1_NoOp_0() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void CX1_NoOp_3() {
}
#endif

#if !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1
void LoadMatrixPairs(const Matrix4x4 *memory) {
    if (!memory)
        memory = g_matrixStack.top.stack;
    njSetMatrix(SHENMUE_MATRIX_NULL, memory);
}

bool Matrix4x4_Push(const Matrix4x4 *transform) {
    GetMatrix(SHENMUE_MATRIX_NULL);
    {
    const bool available = g_matrixStack.top.info.capacity > g_matrixStack.top.info.index;
    ++g_matrixStack.top.info.index;
    ++g_matrixStack.top.stack;
    if (transform)
        LoadMatrix(transform);
    return available;
}
}
#endif

#if SHENMUE_IS_DEMO
void Matrix4x4_NoOp_3() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void Matrix4x4_NoOp_2() {
}
#endif

Matrix4x4 *MatrixStack_InitStackTableEntries(MatrixStackEntry *entry, Matrix4x4 *memory, int32_t capacity) {
    const uintptr_t address = (uintptr_t)(memory);
    Matrix4x4 *const aligned = (Matrix4x4 *)((address + 31U) & ~(uintptr_t)(31));
    if (memory != aligned)
        capacity = (int32_t)((uint32_t)(capacity) - 1U);
    if (capacity > 0x7fff)
        capacity = 0x7fff;
    entry->info.capacity = (int16_t)(capacity);
    entry->info.index = 0;
    entry->stack = aligned;
    entry->base = aligned;
    InitializeTransformConstants();
    GetMatrix(entry->stack);
    return entry->base;
}

Matrix4x4 *MatrixStack_InitTransformMatrixStack(Matrix4x4 *memory, int32_t size) {
    MatrixStack_InitStackTableEntries(&g_matrixStack.entries[1], g_temporaryMatrixStacks.temporary1, 3);
    MatrixStack_InitStackTableEntries(&g_matrixStack.entries[2], g_temporaryMatrixStacks.temporary2, 3);
    {
    Matrix4x4 *const base =
        MatrixStack_InitStackTableEntries(&g_matrixStack.entries[0], memory, (int32_t)((uint32_t)(size) + 1U));
    g_CurrentMatrixStackIdx = 1;
    g_matrixStack.top = g_matrixStack.entries[0];
    return base;
}
}

void SetupStack() {
    GetMatrix(SHENMUE_MATRIX_NULL);
    g_matrixStack.top.stack = g_matrixStack.top.base;
    g_matrixStack.top.info.index = 0;
    LoadMatrix(SHENMUE_MATRIX_NULL);
}

#if !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1
void UnitCurrentMatrix() {
    njUnitMatrix(SHENMUE_MATRIX_NULL);
}
#endif

void MultiplyPreviousMatrix() {
    CX1_MATRIX_METHOD(Multiply)(g_matrixStack.top.stack - 1);
}

void CX1_MATRIX_METHOD(RotateAroundY)(float sine, float cosine) {
    RotateYSinCos(sine, cosine);
}

#if !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1
void CX1_MATRIX_METHOD(RotateAroundY_Wrapper)(int32_t angle) {
    Vector2 values;
    CalculateFixedSinCos(angle, &values);
    RotateYSinCos(values.x, values.y);
}

void CX1_MATRIX_METHOD(RotateAroundX_Wrapper)(int32_t angle) {
    Vector2 values;
    CalculateFixedSinCos(angle, &values);
    RotateXSinCos(values.x, values.y);
}

void CX1_MATRIX_METHOD(RotateAroundZ_Wrapper)(int32_t angle) {
    Vector2 values;
    CalculateFixedSinCos(angle, &values);
    RotateZSinCos(values.x, values.y);
}

void CX1_MATRIX_METHOD(Multiply)(const Matrix4x4 *matrix) {
    njMultiMatrix(SHENMUE_MATRIX_NULL, matrix);
}

void CX1_MATRIX_METHOD(preTranslate)(float x, float y, float z) {
    njTranslate(SHENMUE_MATRIX_NULL, x, y, z);
}

void CX1_MATRIX_METHOD(Scale)(float x, float y, float z) {
    njScale(SHENMUE_MATRIX_NULL, x, y, z);
}

void CX1_MATRIX_METHOD(SetViewMatrixFromEuler)(int32_t rotationX, int32_t rotationY, int32_t rotationZ) {
    const uint32_t x = (uint16_t)(rotationX);
    const uint32_t y = (uint16_t)(rotationY);
    const uint32_t z = (uint16_t)(rotationZ);
    if (!(x | z)) {
        if (y) {
            Vector2 values;
            CalculateFixedSinCos(y, &values);
            RotateYSinCos(values.x, values.y);
        }
        return;
    }
    {
    Vector2 xValues, yValues, zValues;
    CalculateFixedSinCos(x, &xValues);
    CalculateFixedSinCos(y, &yValues);
    CalculateFixedSinCos(z, &zValues);
    {
    const float sx = xValues.x, cx = xValues.y, sy = yValues.x, cy = yValues.y, sz = zValues.x, cz = zValues.y;
    const float sxcz = sx * cz;
    const float sxsz = sx * sz;
    const float cxsz = cx * sz;
    const float cxcz = cx * cz;
    Matrix4x4 rotation;
    rotation.rows[0].x = cy * cz;
    rotation.rows[0].y = cy * sz;
    rotation.rows[0].z = -sy;
    rotation.rows[0].w = 0.0f;
    rotation.rows[1].x = sxcz * sy - cxsz;
    rotation.rows[1].y = sxsz * sy + cxcz;
    rotation.rows[1].z = sx * cy;
    rotation.rows[1].w = 0.0f;
    rotation.rows[2].x = cxcz * sy + sxsz;
    rotation.rows[2].y = cxsz * sy - sxcz;
    rotation.rows[2].z = cx * cy;
    rotation.rows[2].w = 0.0f;
    rotation.rows[3].x = 0.0f;
    rotation.rows[3].y = 0.0f;
    rotation.rows[3].z = 0.0f;
    rotation.rows[3].w = 1.0f;
    CX1_MATRIX_METHOD(Multiply)(&rotation);
}
}
}

void CX1_MATRIX_METHOD(NormalizeAndSetTransformMatrix)() {
    Matrix4x4 matrix;
    GetMatrix(&matrix);
    {
    float projectedTranslation[3];
    { uint32_t index; for (index = 0; index < 3; ++index) {
        const float *translation = &matrix.rows[3].x;
        const float *axis = &matrix.rows[index].x;
        float projected;
        projected = fipr((float *)translation, (float *)axis);
        projectedTranslation[index] = -projected;
    } }
    {
    float inverseLengths[3];
    { uint32_t index; for (index = 0; index < 3; ++index) {
        matrix.rows[index].w = 0.0f;
        {
    const float *axis = &matrix.rows[index].x;
        float inverse;
        inverse = 1.0f / sqrtf(fipr((float *)axis, (float *)axis));
        inverseLengths[index] = inverse;
    }
} }
    {
    Matrix4x4 normalized;
    normalized.rows[0].x = matrix.rows[0].x * inverseLengths[0];
    normalized.rows[0].y = matrix.rows[1].x * inverseLengths[1];
    normalized.rows[0].z = matrix.rows[2].x * inverseLengths[2];
    normalized.rows[0].w = 0.0f;
    normalized.rows[1].x = matrix.rows[0].y * inverseLengths[0];
    normalized.rows[1].y = matrix.rows[1].y * inverseLengths[1];
    normalized.rows[1].z = matrix.rows[2].y * inverseLengths[2];
    normalized.rows[1].w = 0.0f;
    normalized.rows[2].x = matrix.rows[0].z * inverseLengths[0];
    normalized.rows[2].y = matrix.rows[1].z * inverseLengths[1];
    normalized.rows[2].z = matrix.rows[2].z * inverseLengths[2];
    normalized.rows[2].w = 0.0f;
    normalized.rows[3].x = projectedTranslation[0] * inverseLengths[0];
    normalized.rows[3].y = projectedTranslation[1] * inverseLengths[1];
    normalized.rows[3].z = projectedTranslation[2] * inverseLengths[2];
    normalized.rows[3].w = matrix.rows[3].w;
    LoadMatrix(&normalized);
}
}
}
}

void CX1_MATRIX_METHOD(TransformPoint)(const Vector3 *input, Vector3 *output) {
    njCalcPoint(SHENMUE_MATRIX_NULL, (Vector3 *)input, output);
}

void CX1_MATRIX_METHOD(Transform)(const Vector3 *input, Vector3 *output) {
    njCalcVector(SHENMUE_MATRIX_NULL, (Vector3 *)input, output);
}

void CX1_MATRIX_METHOD(Pop)(int32_t count) {
    if (count <= 0)
        count = 1;
    {
    int32_t index = g_matrixStack.top.info.index;
    if (index < count)
        index = 0;
    else
        index -= count;
    {
    Matrix4x4 *const matrix = g_matrixStack.top.base + index;
    g_matrixStack.top.info.index = (int16_t)(index);
    if (index < g_matrixStack.top.info.capacity)
        g_matrixStack.top.stack = matrix;
    LoadMatrixPairs(matrix);
}
}
}
#endif

#if !MATCHING
void InitializeTransformConstants() {
    njUnitMatrix(SHENMUE_MATRIX_NULL);
}

void Matrix4x4_InvertRigidTransform(void) {
    float m[4][4];
    float r[4][4];
    int32_t row;
    st_ext(m);
    for (row = 0; row < 3; ++row) {
        r[row][0] = m[0][row];
        r[row][1] = m[1][row];
        r[row][2] = m[2][row];
        r[row][3] = 0.0f;
        r[3][row] = 0.0f - (m[3][0] * m[row][0] + m[3][1] * m[row][1] + m[3][2] * m[row][2]);
    }
    r[3][3] = 1.0f;
    ld_ext(r);
}

void RotateXSinCos(float sine, float cosine) {
    float m[4][4];
    int32_t column;
    st_ext(m);
    for (column = 0; column < 4; ++column) {
        const float y = m[1][column];
        const float z = m[2][column];
        m[1][column] = cosine * y + sine * z;
        m[2][column] = cosine * z - sine * y;
    }
    ld_ext(m);
}

void RotateYSinCos(float sine, float cosine) {
    float m[4][4];
    int32_t column;
    st_ext(m);
    for (column = 0; column < 4; ++column) {
        const float x = m[0][column];
        const float z = m[2][column];
        m[0][column] = cosine * x - sine * z;
        m[2][column] = sine * x + cosine * z;
    }
    ld_ext(m);
}

void RotateZSinCos(float sine, float cosine) {
    float m[4][4];
    int32_t column;
    st_ext(m);
    for (column = 0; column < 4; ++column) {
        const float x = m[0][column];
        const float y = m[1][column];
        m[0][column] = cosine * x + sine * y;
        m[1][column] = cosine * y - sine * x;
    }
    ld_ext(m);
}
#endif

#undef SHENMUE_MATRIX_NULL
#undef SHENMUE_MATRIX_FMA
#undef CX1_MATRIX_METHOD
#undef SHEN_REF
#undef SHEN_ADDRESS
