#include "shenmue_dc.h"
#include "s1/collision_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/player_control_dc.h"
#include "s1/motion_dc.h"
#include "s1/task/cycle_man_dc.h"
#include "s1/map_state_retail_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/ctrl_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include <mathf.h>

int32_t navTestCharacterCollision(SHEN_CONST CollisionQuery *query, SHEN_CONST CollisionQuery **hit) {
    Character *character;
    const CollisionQuery *shape = COLS_BeginMovingCharacterCollisionShape(&character);
    while (shape) {
        if (COLS_TestShapeIntersection(shape, query) == 1) {
            *hit = shape;
            g_playerCollisionCache.shape = shape;
            g_playerCollisionCache.source = 2;
            g_playerCollisionCache.result = 0;
            g_navigationHitCacheValid = 1;
            return 1;
        }
        shape = COLS_NextMovingCharacterCollisionShape(&character);
    }
    return 0;
}

#endif
