#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2 && !SHENMUE_TARGET_S2_DC_JP_GAMEJAM

#include "s2/npc_obstruction_dc.h"

long QueryNpcDoorObstruction(NpcRouteLiveEntry *entry) {
    Vector3 position;
    long result;
    NpcAreaRestriction *area;
    long index;
    NpcRouteLiveEntry *other;
    PushUnitMatrix();
    SetViewMatrixFromEuler(0, -entry->targetYaw, 0);
    position = entry->savedSplinePosition;
    position.x -= npcRouteOrigin.x;
    position.z -= npcRouteOrigin.z;
    TranslateInverseVector(&position);
    result = TestNpcForwardCylinder(npcPlayerPosition, 0x4000, npcPlayerRadius + 0.44999999f, npcPlayerRadius + 1.5f);
    if (result == 1) {
        PopCurrentMatrix(result);
        return result;
    }
    if (GetNpcAreaRestrictionCount()) {
        area = GetNpcAreaRestriction(0, 0);
        for (index = 0; index < 8; ++index, ++area) {
            if (area->name && (result = TestNpcForwardCylinder(area->center, 0x4000, area->radius + 0.44999999f, area->radius + 1.5f)) == 1) {
                PopCurrentMatrix(result);
                return result;
            }
        }
    }
    for (other = npcCrowdHead; other != npcCrowdBookmark && other; other = other->next) {
        if (!other->node || other == entry || (other->flags & 0x40U) || __builtin_fabs(other->localPosition.y - entry->localPosition.y) > 1.8f)
            continue;
        if (other->areaPointPrevious || other->areaPointNext)
            continue;
        if (TestNpcForwardCylinder(other->streamCenter, 0x4000, other->streamRadius + 0.44999999f, other->streamRadius + 1.5f) == 1) {
            PopCurrentMatrix(1);
            if ((&other->stateContext)->flags & 1U)
                return 3;
            return 2;
        }
    }
    PopCurrentMatrix(1);
    return 0;
}

long QueryNpcMoveObstruction(NpcRouteLiveEntry *entry, const Vector3 *target, short angle, float probeRadius, float probeLength) {
    float x = target->x - entry->worldPosition.x;
    float z = target->z - entry->worldPosition.z;
    long result;
    NpcAreaRestriction *area;
    long index;
    NpcRouteLiveEntry *other;
    probeLength = probeLength < 0.0f ? CalculatePlanarMagnitude(x, z) : probeLength;
    if (__builtin_fabs(x) < entry->streamRadius && __builtin_fabs(z) < entry->streamRadius)
        return 0;
    probeLength += entry->streamRadius;
    PushUnitMatrix();
    SetViewMatrixFromEuler(0, -ArcTan2Fixed(-x, -z), 0);
    TranslateInverseVector(&entry->localPosition);
    result = TestNpcForwardCylinder(npcPlayerPosition, angle, probeRadius + npcPlayerRadius, probeLength + npcPlayerRadius);
    if (result == 1) {
        PopCurrentMatrix(result);
        return result;
    }
    if (GetNpcAreaRestrictionCount()) {
        area = GetNpcAreaRestriction(0, 0);
        for (index = 0; index < 8; ++index, ++area) {
            if (area->name && (result = TestNpcForwardCylinder(area->center, angle, probeRadius + area->radius, probeLength + area->radius)) == 1) {
                PopCurrentMatrix(result);
                return result;
            }
        }
    }
    for (other = npcCrowdHead; other != npcCrowdBookmark && other; other = other->next) {
        if (!other->node || other == entry || (other->flags & 0x40U) || __builtin_fabs(other->localPosition.y - entry->localPosition.y) > 1.8f)
            continue;
        if (TestNpcForwardCylinder(other->streamCenter, angle, probeRadius + other->streamRadius, probeLength + other->streamRadius) == 1) {
            PopCurrentMatrix(1);
            if ((&other->stateContext)->flags & 1U)
                return 3;
            return 2;
        }
    }
    PopCurrentMatrix(1);
    return 0;
}

#endif
