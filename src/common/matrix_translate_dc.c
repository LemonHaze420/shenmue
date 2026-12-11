#include "common/matrix_stack_dc.h"

void TranslateInverseVector(const Vector3 *translation) {
    Matrix4x4_preTranslate(-translation->x, -translation->y, -translation->z);
}

void TranslateVector(const Vector3 *translation) {
    Matrix4x4_preTranslate(translation->x, translation->y, translation->z);
}
