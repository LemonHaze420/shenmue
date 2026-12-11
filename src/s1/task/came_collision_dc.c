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

void CAME_TraceFollowMap(CollisionQuery *query, int32_t *hitKind) {
    CAME_QueryFollowCollision(query, MAPCTRL_GetCollisionMask());
    *hitKind = query->shape.extended9.CRQ_U1 result.flags.result;
}

void CAME_QueryFollowCollision(CollisionQuery *query, const uint8_t *unusedMask) {
    int32_t result;
    uint8_t mask[32];
    (void)unusedMask;
#if SHENMUE_IS_DEMO
    if (!navHasTatehizaState()) {
#else
    {
#endif
        uint8_t temporary[32];
        CopyAndClearCollisionMaskBit(temporary, MAPCTRL_GetCollisionMask(), 8);
        CopyAndClearCollisionMaskBit(mask, temporary, 9);
    }
#if SHENMUE_IS_DEMO
    else {
        memcpy(mask, MAPCTRL_GetCollisionMask(), sizeof(mask));
    }
#endif
    COLS_QuerySweptMap(query, mask);
    result = query->shape.extended9.CRQ_U1 result.flags.result;
    CAME_TraceFollowCharacters(query, &result);
#if SHENMUE_IS_S1
    CAME_TraceFollowAuxiliary(query, &result);
#endif
    query->shape.extended9.CRQ_U1 result.flags.result = ((uint32_t)(result));
}

#endif
