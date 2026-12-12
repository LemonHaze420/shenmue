#include "s1/task/came_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/ctrl_dc.h"
#include "s1/collision_dc.h"
#include "s1/player_control_dc.h"
#include <string.h>

int32_t CAME_TraceFollowCharacters(CollisionQuery *query, int32_t *hitKind) {
    float nearest;
    int32_t changed;
    Character *character;
    const CollisionQuery *shape;
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    Character *const ryo = control->ryo;
    nearest = query->shape.extended9.CRQ_U1 result.fraction;
    changed = 0;

    shape = COLS_BeginCharacterCollisionShape(&character);
    while (shape) {
        if (character != ryo) {
            uint32_t result;
            COLS_DispatchSweptQuery(shape, &query->shape.extended9);
            result = query->shape.extended9.CRQ_U1 result.flags.result;
            if (result == 1) {
                if (nearest > query->shape.extended9.CRQ_U1 result.fraction) {
                    changed = 1;
                    *hitKind = 1;
                    nearest = query->shape.extended9.CRQ_U1 result.fraction;
                }
            } else if (result == 2) {
                query->shape.extended9.CRQ_U1 result.fraction = 0.0f;
                *hitKind = 2;
                return 1;
            }
        }
        shape = COLS_NextCharacterCollisionShape(&character);
    }
    return changed;
}

#endif
