#include "shenmue_dc.h"
#include "s1/collision_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/ctrl_dc.h"
#include "s1/task/wexe_dc.h"
#include <stdio.h>
#include <string.h>

void COLS_SetQueryVector(const Vector4 *vector) {
    if (vector) {
        g_collisionQueryVectorEnabled = 1;
        memcpy(&g_collisionQueryVector, vector, sizeof(g_collisionQueryVector));
    } else {
        g_collisionQueryVectorEnabled = 1;
        g_collisionQueryVector.x = 0.0f;
        g_collisionQueryVector.y = 0.0f;
        g_collisionQueryVector.z = 0.0f;
        g_collisionQueryVector.w = 0.0f;
    }
}

#endif
