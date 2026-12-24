#include "shenmue_dc.h"
#define ENUM_VALUE(type, name) name
#include "s1/task/char_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/model_loader_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"

void CalculateAttachmentRelativeTransform(const Matrix4x4 *source, Vector3 *position, Vector3i *rotation) {
    Matrix4x4 result;
    Matrix4x4_Push(nullptr);
    LoadMatrix(source);
    njInvertMatrix(nullptr);
#if SHENMUE_IS_S1
    Matrix4x4_preTranslate(position->x, position->y, position->z);
#else
    njTranslate(nullptr, position->x, position->y, position->z);
#endif
#if SHENMUE_IS_S1
    CHAR_RotateHierarchyXYZ(rotation->x, rotation->y, rotation->z);
#else
    Matrix4x4_SetViewMatrixFromEuler(rotation->x, rotation->y, rotation->z);
#endif

    GetMatrix(&result);
    GetTranslation(position);
    Matrix4x4_Pop(1);
    Matrix4x4_ExtractEulerAngles(&result, rotation);
}

#endif
