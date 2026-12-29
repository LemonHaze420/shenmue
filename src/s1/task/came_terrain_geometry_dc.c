#include "s1/task/came_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

#if defined(SHENMUE_S1_SHC)
#define CAME_CHECK_LAST_EDGE(outside) if (!(outside)) return 1
#else
#define CAME_CHECK_LAST_EDGE(outside) return !(outside)
#endif

int32_t CAME_IsPointInTerrainTriangle(const Vector3 *first, const Vector3 *second, const Vector3 *third, const Vector3 *position) {
    float side = (second->x - first->x) * (position->z - first->z) - (second->z - first->z) * (position->x - first->x);
    if (side > 0.0f) {
        side = (third->x - second->x) * (position->z - second->z) - (third->z - second->z) * (position->x - second->x);
        if (side < 0.0f)
            return 0;
        side = (first->x - third->x) * (position->z - third->z) - (first->z - third->z) * (position->x - third->x);
        CAME_CHECK_LAST_EDGE(side < 0.0f);
    } else if (side < 0.0f) {
        side = (third->x - second->x) * (position->z - second->z) - (third->z - second->z) * (position->x - second->x);
        if (side > 0.0f)
            return 0;
        side = (first->x - third->x) * (position->z - third->z) - (first->z - third->z) * (position->x - third->x);
        CAME_CHECK_LAST_EDGE(side > 0.0f);
    } else {
        side = (third->x - second->x) * (position->z - second->z) - (third->z - second->z) * (position->x - second->x);
        if (side > 0.0f) {
            side = (first->x - third->x) * (position->z - third->z) - (first->z - third->z) * (position->x - third->x);
            CAME_CHECK_LAST_EDGE(side < 0.0f);
        } else {
            side = (first->x - third->x) * (position->z - third->z) - (first->z - third->z) * (position->x - third->x);
            CAME_CHECK_LAST_EDGE(side > 0.0f);
        }
    }
    return 0;
}

#undef CAME_CHECK_LAST_EDGE

int32_t CAME_IsPointInTerrainQuad(const Vector3 *first, const Vector3 *second, const Vector3 *third, const Vector3 *fourth, const Vector3 *position) {
    float side = (second->x - first->x) * (position->z - first->z) - (second->z - first->z) * (position->x - first->x);
    if (side > 0.0f) {
        side = (third->x - second->x) * (position->z - second->z) - (third->z - second->z) * (position->x - second->x);
        if (side < 0.0f)
            return 0;
        side = (fourth->x - third->x) * (position->z - third->z) - (fourth->z - third->z) * (position->x - third->x);
        if (side < 0.0f)
            return 0;
        side = (first->x - fourth->x) * (position->z - fourth->z) - (first->z - fourth->z) * (position->x - fourth->x);
        if (!(side < 0.0f))
            return 1;
    } else if (side < 0.0f) {
        side = (third->x - second->x) * (position->z - second->z) - (third->z - second->z) * (position->x - second->x);
        if (side > 0.0f)
            return 0;
        side = (fourth->x - third->x) * (position->z - third->z) - (fourth->z - third->z) * (position->x - third->x);
        if (side > 0.0f)
            return 0;
        side = (first->x - fourth->x) * (position->z - fourth->z) - (first->z - fourth->z) * (position->x - fourth->x);
        if (!(side > 0.0f))
            return 1;
    } else {
        side = (third->x - second->x) * (position->z - second->z) - (third->z - second->z) * (position->x - second->x);
        if (side > 0.0f) {
            side = (fourth->x - third->x) * (position->z - third->z) - (fourth->z - third->z) * (position->x - third->x);
            if (side < 0.0f)
                return 0;
            side = (first->x - fourth->x) * (position->z - fourth->z) - (first->z - fourth->z) * (position->x - fourth->x);
            if (!(side < 0.0f))
                return 1;
        } else {
            side = (fourth->x - third->x) * (position->z - third->z) - (fourth->z - third->z) * (position->x - third->x);
            if (side > 0.0f)
                return 0;
            side = (first->x - fourth->x) * (position->z - fourth->z) - (first->z - fourth->z) * (position->x - fourth->x);
            if (!(side > 0.0f))
                return 1;
        }
    }
    return 0;
}

#endif
