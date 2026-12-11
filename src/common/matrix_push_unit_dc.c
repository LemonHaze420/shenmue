#include "common/matrix_stack_dc.h"

void UnitCurrentMatrix();

bool PushUnitMatrix() {
    const bool available = Matrix4x4_Push(0);
    UnitCurrentMatrix();
    return available;
}
