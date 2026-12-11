#include "shenmue_dc.h"
#include "s1/task/char_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "common/matrix_stack_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include <mathf.h>

void Matrix4x4_ExtractEulerAngles(const Matrix4x4 *matrix, Vector3i *rotation) {
    const float sine = -matrix->rows[0].z;
    int32_t x;
    int32_t y;
    int32_t z;
    if (!(1.0f > sine)) {
        x = atan2_fixed16(matrix->rows[1].x, matrix->rows[1].y);
        y = 0x4000;
        z = 0;
    } else if (!(sine > -1.0f)) {
        x = atan2_fixed16(-matrix->rows[1].x, matrix->rows[1].y);
        y = 0xc000;
        z = 0;
    } else {
        float cosine;
#if SHENMUE_IS_DEMO
        float scaledX;
#endif
#if SHENMUE_IS_DEMO
        float scaledY;
#endif
        const float square = 1.0f - sine * sine;
#if SHENMUE_IS_DEMO
        float inverse = square;
        inverse = 1.0f / sqrtf(inverse);
#endif
        cosine = square;
        cosine = sqrtf(cosine);
#if SHENMUE_IS_DEMO
        scaledX = matrix->rows[0].x * inverse;
        scaledY = matrix->rows[0].y * inverse;
        x = atan2_fixed16(matrix->rows[1].z * inverse, matrix->rows[2].z * inverse);
        y = atan2_fixed16(sine, cosine);
        z = atan2_fixed16(scaledY, scaledX);
#else
        x = atan2_fixed16(matrix->rows[1].z, matrix->rows[2].z);
        y = atan2_fixed16(sine, cosine);
        z = atan2_fixed16(matrix->rows[0].y, matrix->rows[0].x);
#endif
    }
    if (x >= 0x8000 && z >= 0x8000) {
        x -= 0x8000;
        z -= 0x8000;
        y = 0x8000 - y;
    }
    rotation->x = x;
    rotation->y = y;
    rotation->z = z;
}

#if SHENMUE_IS_DEMO
void GetEulerAnglesForEntity(const CharacterNodePrefix *node, Vector3i *rotation) {
    Matrix4x4 composed;
    if (!node->transformLink) {
        *rotation = node->localRotation;
#else
void GetEulerAnglesForEntity_Vector3i(const CharacterNode *node, Vector3i *rotation) {
    Matrix4x4 composed;
    if (!node->child) {
        *rotation = node->rotation;
#endif
        return;
    }
    GetMatrix(&g_characterTransformScratch);
    njUnitMatrix(nullptr);
    TransformCharacterHierarchyZYX(node);
    GetMatrix(&composed);
    LoadMatrix(&g_characterTransformScratch);
    g_characterTransformScratch = composed;
    Matrix4x4_ExtractEulerAngles(&g_characterTransformScratch, rotation);
}

#if SHENMUE_IS_DEMO
void CHAR_GetWorldRotation(Character *character, Vector3i *rotation) {
    if (character)
        GetEulerAnglesForEntity(((const CharacterNodePrefix *)(((const SHEN_BYTE *)(character)) + 4)), rotation);
    else
    {
        rotation->x = 0;
        rotation->y = 0;
        rotation->z = 0;
    }
}

#endif

#endif
