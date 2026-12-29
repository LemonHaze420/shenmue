#include "shenmue_dc.h"
#include "s1/vector_copy_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "common/math_dc.h"
#endif
#include "s1/player_control_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/char_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/char_hand_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/motion_dc.h"
#include "s1/motion_manager_dc.h"
#include "s1/collision_dc.h"
#include "common/matrix_stack_dc.h"
#include "platform/dc/sdk_dc.h"
#include "platform/dc/matrix_dc.h"
#include "s1/input_dc.h"
#include "s1/navigation_dc.h"
#include "s1/task/cycle_man_dc.h"
#include "s1/task/came_dc.h"
#include <string.h>
#include <mathf.h>
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "common/matrix_stack_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/boot_dc.h"
#include "s1/collision_dc.h"
#include "s1/input_dc.h"
#include "s1/navigation_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/flags_dc.h"
#include "s1/initialization_dc.h"
#include "s1/startup_assets_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/cach_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/cycle_man_dc.h"
#include "s1/task/film_dc.h"
#include "s1/task/mmtk_dc.h"
#include "s1/task/modu_dc.h"
#include "s1/task/padc_dc.h"
#include "s1/task/save_retail_dc.h"
#include "s1/task/scen/sleep_retail_dc.h"
#include "s1/task/scen/flags_retail_dc.h"
#include "s1/task/scen/retail_dc.h"
#include "s1/task/srch_dc.h"
#include "s1/task/tmex_dc.h"
#include "s1/ui_state_retail_dc.h"
#include <mathf.h>
#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
static int32_t PlayerPathAtan2(float x, float z) {
#if SHENMUE_IS_S1
    return Shenmue_Atan2Fixed(x, z);
#else
    return ArcTan2Fixed(x, z);
#endif
}

bool navIsAnchorWithinYawSector(SHEN_CONST Vector3 *position, int32_t yaw, SHEN_CONST NavAnchorPoint *anchor, int32_t sector) {
    int32_t difference;
    bool inside;
    if (position->x == anchor->x && position->y == anchor->y && position->z == anchor->z)
        return false;
    yaw = (int16_t)yaw;
    difference = (int16_t)PlayerPathAtan2(anchor->x - position->x, anchor->z - position->z);
    difference = (int16_t)(difference - yaw);
    if ((difference < 0 ? -difference : difference) < sector)
        inside = true;
    else
        inside = false;
    return inside;
}

bool navIsPointWithinAnchorShell(SHEN_CONST Vector3 *position, SHEN_CONST NavAnchorPoint *anchor, float minimum, float maximum) {
    float x;
    float y;
    float z;
    float squared;
    if (navIsProbeHeightAllowed(anchor->y)) {
        x = anchor->x - position->x;
        y = anchor->y - position->y;
        z = anchor->z - position->z;
        squared = x * x + y * y + z * z;
        if (maximum * maximum > squared && !(minimum * minimum > squared))
            return true;
    }
    return false;
}

NavAnchorPoint *navSelectBestAnchorByYawDelta(const Vector3 *position, int32_t yaw) {
    int32_t index;
    int32_t difference;
    int32_t bestDifference = 0xa0000;
    const int32_t heading = ((int16_t)(yaw));
    NavAnchorPoint *best = nullptr;
    g_minimumYawDeltaNegative = -0x10000;
    g_bestYawDeltaPositive = 0x10000;
    for (index = 0; index < g_navigationCandidateCount; ++index) {
        if (!(CalculatePlanarDistanceSquaredBetweenPoints(position, ((const Vector3 *)(g_navigationCandidates[index]))) > 0.009999998f))
            continue;
#if defined(SHENMUE_S1_SHC)
        {
            const float x = g_navigationCandidates[index]->x - position->x;
            const float z = g_navigationCandidates[index]->z - position->z;
            difference = (int16_t)(ArcTan2Fixed(x, z) - heading);
        }
#else
        difference = ((int16_t)(ArcTan2Fixed(g_navigationCandidates[index]->x - position->x, g_navigationCandidates[index]->z - position->z) - heading));
#endif
        if (difference < 0) {
            if (difference > g_minimumYawDeltaNegative)
                g_minimumYawDeltaNegative = difference;
        } else if (difference < g_bestYawDeltaPositive) {
            g_bestYawDeltaPositive = difference;
        }
        if (difference < 0)
            difference = -difference;
        if (difference < bestDifference) {
            bestDifference = difference;
            best = g_navigationCandidates[index];
        }
    }
    return best;
}

void navComputeProbePointFromYaw(const Vector3 *position, int32_t yaw, Vector3 *output, float distance) {
    Vector3 local;
    Vector3 offset;
    local.x = 0.0f;
    local.y = 0.0f;
    local.z = distance;
    njUnitMatrix(nullptr);
    Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(yaw)));
    Matrix4x4_TransformPoint(&local, &offset);
    output->x = position->x + offset.x;
    output->y = position->y + offset.y;
    output->z = position->z + offset.z;
}

#pragma inline(navPublishProbeAnchor)
static void navPublishProbeAnchor(const Vector3 *candidate) {
    *((Vector3 *)(&g_navProbeAnchor)) = *candidate;
    g_navProbeAnchor.radius = 0.29999999f;
    g_navigationCandidates[g_navigationCandidateCount++] = &g_navProbeAnchor;
}

void navResolveProbeDirection(const Vector3 *position, int32_t yaw, int32_t phase) {
    int32_t probeYaw;
    float radius;
    int32_t increment;
    Vector3 candidate;
    float margin;
#if !SHENMUE_IS_S1
    const InputSlot *const input = navGetInput();
#endif
    margin = 0.049999998f;
    probeYaw = ((int16_t)(navGetDesiredYaw() - 0x8000));

    if (phase == 0 || phase == 1) {
        radius = 0.29999999f;
        increment = 0x71c;
    } else if (phase == 2) {
        radius = 0.59999997f;
        increment = 0xe38;
    }

    navComputeProbePointFromYaw(position, probeYaw, &candidate, radius);
    if (navIsPlayerProbeValid(&candidate, g_playerNavigationClearanceRadius + 0.0f)) {
        navPublishProbeAnchor(&candidate);
        return;
    }
    {
        float lateral;
        Vector3 lateralPosition;
        int32_t absoluteOffset;
        float discriminant;
        register bool projectedAllowed;
        Vector3 projected;
        int32_t relativeYaw;
        int32_t mode;
        int32_t positive;
        int32_t negative;
        float cosine;
        const Vector3 *const origin = navGetSavedProbePosition();

        if (navGetPreviousHitKind() == 2) {
            lateral = -0.049999998f;
        } else {
            const float cosine = CosFixed(navGetMovementYawOffset());
            const float inverse = cosine == 0.0f ? 0.0f : margin / cosine;
            const Vector3 *const forward = navGetForwardProbePosition();
            const Vector3 *const saved = navGetSavedProbePosition();
            lateral = CalculatePlanarDistanceBetweenPoints(saved, forward) - inverse;
        }

        navGetOffsetPoint(navGetSavedProbePosition(), navGetMovementBaseYaw(), &lateralPosition, lateral);
        if (navGetMovementYawOffset() < 0)
            absoluteOffset = -navGetMovementYawOffset();
        else
            absoluteOffset = navGetMovementYawOffset();
        cosine = CosFixed(0x8000 - absoluteOffset);
        if (navGetTurnConstraintActive() &&
#if SHENMUE_IS_S1
            radius > navGetLastProbeDistance()
#else
            radius > navGetProbeDistance()
#endif
        ) {
            projectedAllowed = false;
            discriminant = -1.0f;
        } else {
            const float squared = lateral * lateral;
            discriminant = SHEN_FMA(radius, radius, ((squared * cosine) * cosine) - squared);
            projectedAllowed = true;
        }
        if (projectedAllowed && discriminant > 0.0f) {
            navGetOffsetPoint(&lateralPosition, navGetMovementBaseYaw() + navGetMovementYawOffset(), &projected, SHEN_FMA(cosine, lateral, SHEN_SQRT(discriminant)));
            probeYaw = ((int16_t)(PlayerPathAtan2(projected.x - origin->x, projected.z - origin->z)));
        } else if (projectedAllowed) {
            const int32_t direction = navGetMovementBaseYaw() + navGetMovementYawOffset();
            navGetOffsetPoint(origin, direction, &projected, radius);
            probeYaw = ((int16_t)(direction - 0x8000));
        }
        relativeYaw = ((int16_t)(probeYaw - yaw));

#if SHENMUE_IS_S1
        if (relativeYaw < -0x31c7 && CPCT_IsDirectionInput(0x4000)) {
            if (navIsMovementBlendActive() || CPCT_IsDirectionInput(0x1000)) {
                mode = 1;
                if (relativeYaw < 0x1555)
                    projectedAllowed = false;
            } else {
                mode = 3;
            }
        } else if (relativeYaw > 0x31c7 && CPCT_IsDirectionInput(0x8000)) {
            if (navIsMovementBlendActive() || CPCT_IsDirectionInput(0x1000)) {
                mode = 2;
                if (relativeYaw > 0x1555)
                    projectedAllowed = false;
            } else {
                mode = 4;
            }
        } else {
            mode = ryoIsNavigationTransitionActive() || CPCT_IsDirectionInput(0xc000) ? 5 : 0;
            if ((relativeYaw < 0 ? -relativeYaw : relativeYaw) > 0x31c7)
                projectedAllowed = false;
        }
#else
        if (relativeYaw < -0x31c7 &&
            ((!g_cameraOverrideFlipDirectionActive && (input->held & 0x4000U)) || (g_cameraOverrideFlipDirectionActive && (input->held & 0x8000U)))) {
            if (navIsMovementBlendActive() || (!g_cameraOverrideFlipDirectionActive && (input->held & 0x1000U)) ||
                (g_cameraOverrideFlipDirectionActive && (input->held & 0x2000U))) {
                mode = 1;
                if (relativeYaw < 0x1555)
                    projectedAllowed = false;
            } else {
                mode = 3;
            }
        } else if (relativeYaw > 0x31c7 &&
            ((!g_cameraOverrideFlipDirectionActive && (input->held & 0x8000U)) || (g_cameraOverrideFlipDirectionActive && (input->held & 0x4000U)))) {
            if (navIsMovementBlendActive() || (!g_cameraOverrideFlipDirectionActive && (input->held & 0x1000U)) ||
                (g_cameraOverrideFlipDirectionActive && (input->held & 0x2000U))) {
                mode = 2;
                if (relativeYaw > 0x1555)
                    projectedAllowed = false;
            } else {
                mode = 4;
            }
        } else {
            mode = input->held & 0xc000U ? 5 : 0;
        }
#endif
        if (mode == 1 || mode == 3) {
            int32_t offset;
            for (offset = 0x71c; offset <= 0x31c7; offset += increment) {
                navComputeProbePointFromYaw(origin, yaw + offset, &candidate, radius);
                if (navIsPlayerProbeValid(&candidate, g_playerNavigationClearanceRadius)) {
                    navPublishProbeAnchor(&candidate);
                    return;
                }
            }
        } else if (mode == 2 || mode == 4) {
            int32_t offset;
            for (offset = -0x71c; offset >= -0x31c7; offset -= increment) {
                navComputeProbePointFromYaw(origin, yaw + offset, &candidate, radius);
                if (!navIsPlayerProbeValid(&candidate, g_playerNavigationClearanceRadius))
                    continue;
                navPublishProbeAnchor(&candidate);
                return;
            }
        }
        if (mode == 0 || mode == 1 || mode == 2 || mode == 5) {
            navComputeProbePointFromYaw(origin, yaw, &candidate, radius);
            if (navIsPlayerProbeValid(&candidate, g_playerNavigationClearanceRadius)) {
                navPublishProbeAnchor(&candidate);
                return;
            }
#if SHENMUE_IS_S1
            if (navGetPreviousHitKind() == 2 || mode == 5) {
#else
            if (navGetPreviousHitKind() == 2) {
#endif
                int32_t index;
                int32_t offsets[14] = {182, -182, 728, -728, 1456, -1456, 2184, -2184, 2912, -2912, 3640, -3640, 4369, -4369};
                for (index = 0; index < 14; ++index) {
                    navComputeProbePointFromYaw(origin, offsets[index] + yaw, &candidate, radius);
                    if (navIsPlayerProbeValid(&candidate, g_playerNavigationClearanceRadius)) {
                        navPublishProbeAnchor(&candidate);
                        return;
                    }
                }
            }
        }
        if (navGetPreviousHitKind() != 2 && !cpctGetCurrFrmCnt() && navGetTurnConstraintActive() && mode != 1 && mode != 2)
            return;
        if (projectedAllowed && (mode == 0 || mode == 1 || mode == 2 || mode == 5) &&
            navIsPlayerProbeValid(&projected, g_playerNavigationClearanceRadius + -0.0f)) {
            navPublishProbeAnchor(&projected);
            return;
        }
        if (mode != 0 || navGetPreviousHitSource() == 2)
            return;
        for (positive = yaw + 0x71c, negative = -0x71c; negative >= -0x31c7; positive += increment, negative -= increment) {
            navComputeProbePointFromYaw(origin, positive, &candidate, radius);
            if (navIsPlayerProbeValid(&candidate, g_playerNavigationClearanceRadius)) {
                navPublishProbeAnchor(&candidate);
                return;
            }
            navComputeProbePointFromYaw(origin, negative + yaw, &candidate, radius);
            if (navIsPlayerProbeValid(&candidate, g_playerNavigationClearanceRadius)) {
                navPublishProbeAnchor(&candidate);
                return;
            }
        }
        return;
    }
}

NavAnchorPoint *navProbeClearancePattern(const Vector3 *position, int32_t yaw, int32_t mode, float distance) {
    int32_t index;
    const int32_t *directions;
    int32_t count;
    switch (mode) {
    case 0:
    case 1:
        directions = kNavProbeYawOffsetsPositive;
        count = 13;
        break;
    case 3:
    case 4:
        directions = kNavProbeYawOffsetsNegative;
        count = 13;
        break;
    case 6:
        directions = kNavProbeYawOffsetsNarrow;
        if (!g_navigationCandidateCount)
            count = 5;
        else
            count = 1;
        break;
    case 2:
    default:
        directions = kNavProbeYawOffsetsWide;
        count = 36;
        break;
    }
    for (index = 0; index < count; ++index) {
        Vector3 point;
        navComputeProbePointFromYaw(position, directions[index] + yaw, &point, distance);
        if (navIsPlayerProbeValid(&point, g_playerNavigationClearanceRadius)) {
            NavAnchorPoint *const anchor = &g_navClearanceAnchor;
            *((Vector3 *)anchor) = point;
            anchor->radius = 0.29999999f;
            return anchor;
        }
    }
    return nullptr;
}

NavAnchorPoint *navCollectForwardAnchors(
    const Vector3 *position, int32_t yaw, int32_t targetYaw, const Vector3 *target, float radius, int32_t sector, int32_t phase) {
    const Vector3 *const pathTarget = &g_navigationPathTarget;
    NavAnchorPoint *best;
    NavRegion *region = navBeginRegion();
    while (region) {
        int32_t index;
        const int32_t count = region->anchors.count;
        NavAnchorPoint *const anchors = region->activeAnchors;
        for (index = 0; index < count; ++index) {
            if (!navIsPointWithinAnchorShell(target, &anchors[index], 0.0f, radius + anchors[index].radius) || !navIsAnchorWithinYawSector(position, yaw, &anchors[index], sector))
                continue;
            if (phase == 2 && anchors[index].x == pathTarget->x && anchors[index].y == pathTarget->y && anchors[index].z == pathTarget->z)
                continue;
            g_navigationCandidates[g_navigationCandidateCount++] = &anchors[index];
            if (g_navigationCandidateCount >= kNavigationCandidateCapacity)
                break;
        }
        region = navNextRegion();
    }
    if (phase)
        navResolveProbeDirection(position, yaw, phase);
    if (g_navigationCandidateCount <= 0)
        best = nullptr;
    else if (g_navigationCandidateCount == 1) {
        g_minimumYawDeltaNegative = 0;
        best = g_navigationCandidates[0];
    } else
        best = navSelectBestAnchorByYawDelta(position, targetYaw);
    return best;
}

NavAnchorPoint *navBuildAnchorCandidatesFromProbePattern(const Vector3 *position, int32_t yaw, int32_t mode) {
    NavAnchorPoint *const anchor = navProbeClearancePattern(position, yaw, mode, 0.44999996f);
    if (anchor && navIsPlayerProbeValid(((const Vector3 *)(anchor)), g_playerNavigationClearanceRadius))
        g_navigationCandidates[g_navigationCandidateCount++] = anchor;
    if (g_navigationCandidateCount < 1)
        return nullptr;
    if (g_navigationCandidateCount == 1) {
        g_minimumYawDeltaNegative = 0;
        return g_navigationCandidates[0];
    }
    return navSelectBestAnchorByYawDelta(position, yaw);
}

NavAnchorPoint *navFindNearestAnchor(const Vector3 *position) {
    NavRegion *region = navBeginRegion();
    float nearestDistance = 99999.0f;
    NavAnchorPoint *nearest = nullptr;
    while (region) {
        int32_t index;
        NavAnchorPoint *const anchors = region->activeAnchors;
        const int32_t count = region->anchors.count;
        for (index = 0; index < count; ++index) {
            if (navIsPointWithinAnchorShell(position, &anchors[index], 0.0f, anchors[index].radius)) {
                const float distance = CalculatePlanarDistanceBetweenPoints(position, (const Vector3 *)&anchors[index]);
                if (nearestDistance > distance) {
                    nearest = &anchors[index];
                    nearestDistance = distance;
                }
            }
        }
        region = navNextRegion();
    }
    return nearest;
}

void navSeedNearestAnchor(const Vector3 *position) {
    NavAnchorPoint *nearest;
    g_navigationCandidateCount = 0;
    nearest = navFindNearestAnchor(position);
    if (nearest)
        g_navigationCandidates[g_navigationCandidateCount++] = nearest;
}

void navGatherNearbyAnchorsFromAreas(const Vector3 *position, int32_t yaw) {
    int32_t seed;
    const int32_t seeds = g_navigationCandidateCount;
    for (seed = 0; seed < seeds; ++seed) {
        NavRegion *region;
        NavAnchorPoint *const source = g_navigationCandidates[seed];
        region = navBeginRegion();
        while (region) {
            int32_t index;
            const int32_t count = region->anchors.count;
            NavAnchorPoint *const anchors = region->activeAnchors;
            for (index = 0; index < count; ++index) {
                if (navIsPointWithinAnchorShell((const Vector3 *)source, &anchors[index], 0.099999995f, anchors[index].radius + source->radius)) {
                    g_navigationCandidates[g_navigationCandidateCount++] = &anchors[index];
                    if (g_navigationCandidateCount >= kNavigationCandidateCapacity)
                        break;
                }
            }
            region = navNextRegion();
        }
    }
}

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
void navResetSteeringProbeState(const Vector3 *vector3, int32_t unused) {
    g_navSteeringClampIndex = 10;
}

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
void navResetSteeringProbeState(const Vector3 * unused, int32_t unused1) {
    g_navLookAheadAnchorCached = 0;
    g_navStateCurrent = 0;
    g_navMetricCurrent = 0;
    g_navSteeringClampIndex = 10;
}

#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
bool navFindNarrowLegalFacing(const Vector3 *position, int32_t yaw, int32_t *output) {
    if (navFindLegalFacing(position, yaw, 6)) {
        *output = g_navigationPathTurnYaw;
        return true;
    }
    return false;
}

#if SHENMUE_IS_S1
void navUpdateYawCorrection(int32_t yaw) {
    if (ryoGetCurrentTurnMode() == 14)
        g_navigationYawCorrection = 0;
    else
        g_navigationYawCorrection = ((int16_t)(navGetFacingYaw() - yaw - 0x8000));
    g_navigationYawCorrection = g_navigationYawCorrection > -0x2aaa ? g_navigationYawCorrection : -0x2aaa;
    g_navigationYawCorrection = g_navigationYawCorrection < 0x2aaa ? g_navigationYawCorrection : 0x2aaa;
    if ((g_navigationYawCorrection < 0 ? -g_navigationYawCorrection : g_navigationYawCorrection) < 0x71c)
        g_navigationYawCorrection = 0;
}
#endif

int32_t navSelectPath(const Vector3 *position, int32_t yaw) {
#if SHENMUE_IS_S1
    Vector3 offset;
#endif
#if SHENMUE_IS_S1
    int32_t delta;
    int32_t smoothedYaw;
#endif
#if SHENMUE_IS_S1
    NavAnchorPoint *first;
    Vector3 backward = {0};
    Vector3 forward = {0};
    Vector3 continuation = {0};
    backward.z = -0.29999999f;
    forward.z = 0.29999999f;
    continuation.z = 0.29999999f;
    S1_COPY_VECTOR3(g_navigationPathPosition, *position);

    if (g_navSteeringClampIndex == 10) {
        UnitCurrentMatrix();
        Matrix4x4_RotateAroundY_Wrapper(yaw);
        Matrix4x4_TransformPoint(&backward, &offset);
        g_navigationCachedPathOrigin.x = position->x + offset.x;
        g_navigationCachedPathOrigin.y = position->y + offset.y;
        g_navigationCachedPathOrigin.z = position->z + offset.z;
    }
    delta = ((int16_t)(g_navigationYawCorrection + yaw - g_navigationSmoothedPathYaw));
    smoothedYaw = delta / 2 + g_navigationSmoothedPathYaw;
    g_navigationSmoothedPathYaw = smoothedYaw;
    *((Vector3 *)(&g_navigationCurrentAnchor)) = *position;
    g_navigationCurrentAnchor.radius = 0.5f;
    g_playerMotion->motionFlags &= ~8U;
    if (!navAnyRegionContainsPoint(position))
        g_navigationRegionBypass = 1;
    else
        g_navigationRegionBypass = 0;
    g_navigationPathState = 0;
    g_navigationCandidateCount = 0;
    first =
        navCollectForwardAnchors(position, yaw, smoothedYaw, ((const Vector3 *)(&g_navigationCurrentAnchor)), 0.5f, 0x4000, 1);
    if (g_navigationCandidateCount < 1) {
        g_navigationPathState = 1;
        return -1;
    }
    if (!first) {
        if (navFindLegalFacing(position, smoothedYaw, 2)) {
            g_navigationPathState = 1;
            return -1;
        }
        UnitCurrentMatrix();
        Matrix4x4_RotateAroundY_Wrapper(((int16_t)(navGetDesiredYaw() + 0x8000)));
        Matrix4x4_TransformPoint(&forward, &offset);
        g_navigationPathTarget.x = position->x + offset.x;
        g_navigationPathTarget.y = position->y + offset.y;
        g_navigationPathTarget.z = position->z + offset.z;
        g_navigationPathRadius = 0.29999999f;
    } else {
        g_navigationPathTarget.x = first->x;
        g_navigationPathTarget.y = first->y;
        g_navigationPathTarget.z = first->z;
        g_navigationPathRadius = first->radius;
    }
    g_navigationPathYaw = PlayerPathAtan2(g_navigationPathTarget.x - g_navigationPathPosition.x, g_navigationPathTarget.z - g_navigationPathPosition.z);
    g_navigationCandidateCount = 0;
    g_navigationPathDistance = -1.0f;
    return 0;
#else

    bool controlUsed = false;
    bool alignedWithControl = false;
    Vector3 backward = {0};
    backward.x = 0.0f;
    backward.y = 0.0f;
    backward.z = -0.29999999f;
    {
Vector3 forward = {0};
    forward.x = 0.0f;
    forward.y = 0.0f;
    forward.z = 0.29999999f;
    {
Vector3 continuation = {0};
    continuation.x = 0.0f;
    continuation.y = 0.0f;
    continuation.z = 0.29999999f;
    g_navigationPathPosition = *position;
    if (g_navStateCurrent == 1)
        return 0;
    {
Vector3 offset;
    if (g_navSteeringClampIndex == 10) {
        njUnitMatrix(nullptr);
        Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(yaw)));
        Matrix4x4_TransformPoint(&backward, &offset);
        g_navigationCachedPathOrigin.x = position->x + offset.x;
        g_navigationCachedPathOrigin.y = position->y + offset.y;
        g_navigationCachedPathOrigin.z = position->z + offset.z;
    }
    if (g_navStateCurrent == 2)
        return 0;
    {
NavAnchorPoint *const initial = navFindNearestAnchor(position);
    navGetControlSignal();
    {
const int32_t delta = ((int16_t)(g_navigationYawCorrection + yaw - g_navigationSmoothedPathYaw));
    g_navigationSmoothedPathYaw += (delta + (delta < 0 ? 1 : 0)) >> 1;
    {
const int32_t smoothedYaw = g_navigationSmoothedPathYaw;
    NavNamedPoint *initialControl = nullptr;
    if (!initial) {
        g_navigationCurrentAnchor.x = position->x;
        g_navigationCurrentAnchor.y = position->y;
        g_navigationCurrentAnchor.z = position->z;
        g_navigationCurrentAnchor.radius = 0.5f;
        g_playerMotion->motionFlags &= ~8U;
        g_navigationPathTraversalActive = 0;
    } else {
        bool useTraversal;
        g_navigationHasPath = 1;
        g_navigationCurrentAnchor = *initial;
        initialControl = navFindNamedPoint(((const Vector3 *)(initial)));
        useTraversal = false;
        if (initialControl) {
            int32_t difference;
            if (GetPlayerAnimationState() == 1) {
                const int32_t first = ((int16_t)(navGetNavigationHeading() - initialControl->yaw));
                const int32_t second = ((int16_t)(navGetNavigationHeading() - initialControl->yaw));
                difference = first < 0 ? -second : second;
            } else {
                difference = ((int16_t)(yaw - initialControl->yaw));
                if (difference < 0)
                    difference = -difference;
            }
            if (difference < 0x2000) {
                if (GetPlayerAnimationState() != 0) {
                    useTraversal = true;
                    if (!g_navigationPathTraversalActive) {
                        g_navigationPathTraversalActive = 1;
                        g_navigationPathTraversalOrigin = *position;
                        g_navigationPathTraversalYaw = yaw;
                        g_navigationPathTraversalPoint = initialControl;
                        g_navigationPathTraversalDistance = CalculatePlanarDistanceBetweenPoints(&g_navigationPathTraversalOrigin, &initialControl->position);
                    }
                }
            }
        }
        if (!useTraversal) {
            g_playerMotion->motionFlags &= ~8U;
            g_navigationPathTraversalActive = 0;
        }
    }
    {
NavAnchorPoint *first = nullptr;
    if (initial && navIsPlayerProbeValid(((const Vector3 *)(initial)), g_playerNavigationClearanceRadius)) {
        g_navigationCandidateCount = 0;
        first = navCollectForwardAnchors(position, yaw, smoothedYaw, ((const Vector3 *)(initial)), initial->radius, 0x2aaa, 1);
    }
    g_navigationRegionBypass = !initial && !navAnyRegionContainsPoint(position) ? 1 : 0;
    g_navigationPathState = 0;
    if (!first) {
        g_navigationCandidateCount = 0;
        first =
            navCollectForwardAnchors(position, yaw, smoothedYaw, ((const Vector3 *)(&g_navigationCurrentAnchor)), g_navigationCurrentAnchor.radius, 0x4000, 1);
    }
    if (first && navPathSelectionNullsub()) {
        g_navigationPathState = 1;
        return -1;
    }
    if (!first) {
        if (navFindLegalFacing(position, smoothedYaw, 2)) {
            g_navigationPathState = 1;
            return -1;
        }
        njUnitMatrix(nullptr);
        Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(navGetDesiredYaw() - 0x8000)));
        Matrix4x4_TransformPoint(&forward, &offset);
        g_navigationPathTarget.x = position->x + offset.x;
        g_navigationPathTarget.y = position->y + offset.y;
        g_navigationPathTarget.z = position->z + offset.z;
        g_navigationPathRadius = 0.29999999f;
    } else {
        g_navigationPathTarget = *((const Vector3 *)(first));
        g_navigationPathRadius = first->radius;
    }
    g_navigationPathYaw =
        ((int32_t)(PlayerPathAtan2(g_navigationPathTarget.x - g_navigationPathPosition.x, g_navigationPathTarget.z - g_navigationPathPosition.z)));
    {
const int32_t targetYaw = g_navigationPathYaw + g_navigationYawCorrection;
    g_navigationCandidateCount = 0;
    {
NavNamedPoint *control = navFindNamedPoint(&g_navigationPathTarget);
    if (!control && initialControl)
        control = initialControl;
    {
NavAnchorPoint *second;
    int32_t controlDifference = control ? ((int16_t)(targetYaw - control->yaw)) : 0;
    if (controlDifference < 0)
        controlDifference = -controlDifference;
    if (control && controlDifference <= 0x3fff) {
        njUnitMatrix(nullptr);
        Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(control->yaw)));
        Matrix4x4_TransformPoint(&kNavigationControlOffset, &offset);
        g_navigationControlAnchor.x = control->position.x + offset.x;
        g_navigationControlAnchor.y = control->position.y + offset.y;
        g_navigationControlAnchor.z = control->position.z + offset.z;
        g_navigationControlAnchor.radius = 0.0f;
        second = &g_navigationControlAnchor;
        controlUsed = true;
    } else {
        second = navCollectForwardAnchors(position, yaw, targetYaw, &g_navigationPathTarget, g_navigationPathRadius, 0x4000, 2);
    }
    g_navigationPathDistance = -1.0f;
    if (!second || navPathSelectionNullsub()) {
        njUnitMatrix(nullptr);
        Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(g_navigationPathYaw)));
        Matrix4x4_TransformPoint(&continuation, &offset);
        g_navigationPathNextTarget.x = g_navigationPathTarget.x + offset.x;
        g_navigationPathNextTarget.y = g_navigationPathTarget.y + offset.y;
        g_navigationPathNextTarget.z = g_navigationPathTarget.z + offset.z;
        g_navigationPathDistance = CalculatePlanarDistanceBetweenPoints(position, &g_navigationPathTarget);
    } else {
        g_navigationPathNextTarget = *((const Vector3 *)(second));
        if (controlUsed) {
            int32_t difference;
            const int32_t direction =
                ((int32_t)(PlayerPathAtan2(g_navigationPathNextTarget.x - g_navigationPathTarget.x, g_navigationPathNextTarget.z - g_navigationPathTarget.z)));
            difference = ((int16_t)(direction - control->yaw));
            if (difference < 0)
                difference = -difference;
            if (difference <= 0x1554) {
                float distance;
                alignedWithControl = true;
                distance = CalculatePlanarDistanceBetweenPoints(position, &control->position);
                if (!(distance > kNavigationControlOffset.z)) {
                    float scale;
                    njUnitMatrix(nullptr);
                    Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(control->yaw)));
                    Matrix4x4_TransformPoint(&kNavigationControlOffset, &offset);
                    g_navigationPathNextTarget.x = control->position.x + offset.x;
                    g_navigationPathNextTarget.y = control->position.y + offset.y;
                    g_navigationPathNextTarget.z = control->position.z + offset.z;
                    g_navigationPathTarget = control->position;
                    scale = distance / kNavigationControlOffset.z;
                    g_navigationPathPosition.x = control->position.x - offset.x * scale;
                    g_navigationPathPosition.y = control->position.y - offset.y * scale;
                    g_navigationPathPosition.z = control->position.z - offset.z * scale;
                    g_navigationCachedPathOrigin.x = g_navigationPathPosition.x - offset.x;
                    g_navigationCachedPathOrigin.y = g_navigationPathPosition.y - offset.y;
                    g_navigationCachedPathOrigin.z = g_navigationPathPosition.z - offset.z;
                } else {
                    njUnitMatrix(nullptr);
                    Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(control->yaw)));
                    Matrix4x4_TransformPoint(&kNavigationControlOffset, &offset);
                    g_navigationPathTarget.x = control->position.x - offset.x;
                    g_navigationPathTarget.y = control->position.y - offset.y;
                    g_navigationPathTarget.z = control->position.z - offset.z;
                    g_navigationPathNextTarget = control->position;
                    g_navigationPathDistance = CalculatePlanarDistanceBetweenPoints(position, &g_navigationPathTarget);
                }
            }
        }
    }
    if (!alignedWithControl) {
        NavNamedPoint *const last = navFindNamedPoint(&g_navigationPathNextTarget);
        if (last) {
            njUnitMatrix(nullptr);
            Matrix4x4_RotateAroundY_Wrapper(((uint16_t)(last->yaw)));
            Matrix4x4_TransformPoint(&kNavigationControlOffset, &offset);
            g_navigationPathTarget.x = last->position.x - offset.x;
            g_navigationPathTarget.y = last->position.y - offset.y;
            g_navigationPathTarget.z = last->position.z - offset.z;
            g_navigationPathNextTarget = last->position;
            controlUsed = true;
        }
    }
    if (!controlUsed) {
        g_navLookAheadAnchorCached = 0;
    } else if (!g_navLookAheadAnchorCached) {
        g_navigationSavedPathOrigin = g_navigationCachedPathOrigin;
        g_navLookAheadAnchorCached = 1;
    } else {
        g_navigationCachedPathOrigin = g_navigationSavedPathOrigin;
    }
    return 0;
#endif

#if SHENMUE_IS_S1
#else
}
#endif

#if SHENMUE_IS_S1
#else
}
#endif

#if SHENMUE_IS_S1
#else
}
#endif

#if SHENMUE_IS_S1
#else
}
#endif

#if SHENMUE_IS_S1
#else
}
#endif

#if SHENMUE_IS_S1
#else
}
#endif

#if SHENMUE_IS_S1
#else
}
#endif

#if SHENMUE_IS_S1
#else
}
#endif

#if SHENMUE_IS_S1
#else
}
#endif

#if SHENMUE_IS_S1
#else
}
#endif
}

#if SHENMUE_IS_S1
int32_t navUpdateSteeringAndResolveFacing(const Vector3 *position, int32_t yaw) {
#else
int32_t navUpdateSteeringAndResolveFacing(const Vector3 *position, int32_t yaw, int32_t unused) {
#endif
#if SHENMUE_IS_DEMO
    int32_t magnitude;
#endif
    int32_t result;
#if SHENMUE_IS_S1
    PushUnitMatrix();
#else
    Matrix4x4_Push(nullptr);
#endif
    g_navigationHasPath = 0;
#if SHENMUE_IS_S1
    navUpdateYawCorrection(yaw);
#else
    g_navigationYawCorrection = ryoGetCurrentTurnMode() == 14 ? 0 : ((int16_t)(navGetFacingYaw() - yaw - 0x8000));
    if (g_navigationYawCorrection < -0x2aa9)
        g_navigationYawCorrection = -0x2aaa;
    if (g_navigationYawCorrection > 0x2aa9)
        g_navigationYawCorrection = 0x2aaa;
    magnitude = g_navigationYawCorrection < 0 ? -g_navigationYawCorrection : g_navigationYawCorrection;
    if (magnitude < 0x71c)
        g_navigationYawCorrection = 0;
#endif
    result = navSelectPath(position, yaw);
    Matrix4x4_Pop(1);
    return result < 0 ? result : 0;
}

int32_t navAdvancePath(Vector3 *position, int32_t *yaw, int32_t *pitch, float speed) {
    int32_t difference;
#if SHENMUE_IS_DEMO
    if (g_navigationPathTraversalActive)
        return navAdvanceNamedPath(position, yaw, speed);
#endif
    if (g_navigationPathState == 1 ||
        (g_navigationPathPosition.x == g_navigationPathTarget.x && g_navigationPathPosition.y == g_navigationPathTarget.y &&
            g_navigationPathPosition.z == g_navigationPathTarget.z))
        return -1;
#if SHENMUE_IS_DEMO
    g_navigationPathStep = speed;
#endif

    if (g_navigationHasPath == 0) {
#if SHENMUE_IS_S1
        float amount;
#endif
        float x;
        float z;
        const int32_t heading = PlayerPathAtan2(g_navigationPathTarget.x - g_navigationPathPosition.x, g_navigationPathTarget.z - g_navigationPathPosition.z);
#if SHENMUE_IS_S1
        amount = speed * 3.3333335f;
#else
        const float amount = speed / 0.29999998f;
#endif
        x = g_navigationPathTarget.x - g_navigationPathPosition.x;
        z = g_navigationPathTarget.z - g_navigationPathPosition.z;
        position->x = SHEN_FMA(amount, x, position->x);
        position->z = SHEN_FMA(amount, z, position->z);
        *pitch = 0;
        difference = ((int16_t)(heading - *yaw));
#if SHENMUE_IS_DEMO
    } else if (g_navigationHasPath == 1) {
        Vector3 projected;
        int16_t heading;
        float scaled;
        Vector3 points[4] = {0};
    points[0] = g_navigationCachedPathOrigin;
    points[1] = g_navigationPathPosition;
    points[2] = g_navigationPathTarget;
    points[3] = g_navigationPathNextTarget;
        navInitializeCubicPath(points);

        navEvaluateCubicPath(&projected, g_navigationPathStep, 0.0f);
        heading = ((int16_t)(PlayerPathAtan2(projected.x - position->x, projected.z - position->z)));
        if (g_navigationSavedPathOrigin.x == g_navigationPathNextTarget.x && g_navigationSavedPathOrigin.z == g_navigationPathNextTarget.z) {
            if (g_navSteeringClampIndex > 1)
                --g_navSteeringClampIndex;
        } else
            g_navSteeringClampIndex = 10;
        g_navigationSavedPathOrigin = g_navigationPathNextTarget;
        *pitch = ((int16_t)(PlayerPathAtan2(projected.y - position->y, 0.099999994f)));
        *position = projected;
        scaled = ((float)(((int16_t)(heading - *yaw)))) * kNavigationYawWeights[g_navSteeringClampIndex];
        difference = ((int32_t)(scaled));
    }
#else
    }
#endif
#if SHENMUE_IS_DEMO
    if (CPCT_GetIdleTurnActive() != 999)
#endif
    {
        if (CPCT_GetIdleTurnActive()) {
            const int32_t velocity = CPCT_GetTurnVelocity();
            if (velocity >= 0) {
                if (difference > velocity)
                    difference = velocity;
            } else if (difference < velocity)
                difference = velocity;
            if (difference >= 0) {
                if (difference > 0x38e)
                    difference = 0x38e;
            } else if (difference < -0x38e)
                difference = -0x38e;
        } else {
            const int32_t limit = kNavigationYawClamps[g_navSteeringClampIndex];
            if (difference > limit)
                difference = limit;
            else if (difference < -limit)
                difference = -limit;
        }
    }
    *yaw = ((int16_t)(*yaw + difference));
    return 0;
}

#if SHENMUE_IS_S1
void NAV_NoOp_2() {
}
#endif

int32_t navGetPathState() {
    return g_navigationPathState;
}

int32_t navGetTurnConstraintActive() {
    return g_navigationTurnConstraintActive;
}
#if SHENMUE_IS_S1

int32_t navIsRegionBypassActive() {
    return 0;
}
#endif

int32_t navFindLegalFacing(const Vector3 *position, int32_t yaw, int32_t mode) {
    const NavAnchorPoint *anchor;
    PushUnitMatrix();
    navSeedNearestAnchor(position);
    navGatherNearbyAnchorsFromAreas(position, yaw);
    anchor = navBuildAnchorCandidatesFromProbePattern(position, yaw, mode);
    Matrix4x4_Pop(1);
    if (!anchor) {
        g_navigationPathTurnYaw = 0;
        return 0;
    }
    g_navigationPathTurnYaw = ((int16_t)(ArcTan2Fixed(anchor->x - position->x, anchor->z - position->z)));
    return 1;
}

int32_t navGetPathTurnYaw() {
    return g_navigationPathTurnYaw;
}

#if SHENMUE_IS_S1
void NAV_NoOp_3() {
}
#endif

#if SHENMUE_S1_DC_WESTERN
float navGetNavigationPathDistance() {
    return g_navigationPathDistance;
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_JP)
float navGetNavigationPathDistance() {
    return g_navigationPathDistance;
}
#endif

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
float navGetPathDistance() {
    return g_navigationPathDistance;
}

int32_t navHasActivePathTraversal() {
    return 0;
}

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
int32_t navHasActivePathTraversal() {
    return g_navigationPathTraversalActive;
}

#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
int32_t navGetPathFacingYaw() {
    return ((int16_t)(g_navigationPathYaw - 0x8000));
}

#endif
