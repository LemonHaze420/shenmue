#include "shenmue_dc.h"
#include "s1/task/obje_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/char_dc.h"
#include "s1/motion_model_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"

#if !MATCHING
uint32_t CHAR_IsMirrored(Character *character);
#endif

Matrix4x4 g_objectDebugMatrix = SHEN_ZERO;

int32_t OBJE_ShouldReflectCharacter(Character *character) 
#if SHENMUE_IS_S1
{
    if (CHAR_IsMirrored(character) && g_dbg_draw_enabled) {
        return 1;
    }
    return 0;
}
#else
{
    return character && (character->flags.value & 0x80U) && g_dbg_draw_enabled ? 1 : 0;
}
#endif

const Matrix4x4 *OBJE_GetReflectionMatrix() {
    return &g_objectDebugMatrix;
}

void OBJE_ApplyPivotedReflection(Matrix4x4 *plane, const Vector3i *rotation) {
    PushUnitMatrix();
    if (!plane) {
        if (g_dbg_draw_enabled)
            MOTN_SetReflectionAllocation(0);
        g_dbg_draw_enabled = 0;
    } else {
        if (!g_dbg_draw_enabled)
            MOTN_SetReflectionAllocation(1);
        g_dbg_draw_enabled = 1;
        if (rotation) {
            Matrix4x4_preTranslate(plane->rows[0].x, plane->rows[0].y, plane->rows[0].z);
            Matrix4x4_RotateAroundZ_Wrapper(((uint16_t)(rotation->z)));
            Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(rotation->y)));
            Matrix4x4_RotateAroundX_Wrapper(((uint16_t)(rotation->x)));
            Matrix4x4_preTranslate(-plane->rows[0].x, -plane->rows[0].y, -plane->rows[0].z);
        }
        njMirror(nullptr, plane);
    }
    GetMatrix(&g_objectDebugMatrix);
    Matrix4x4_Pop(1);
}

#endif
