#include "shenmue_dc.h"
#include "s1/cloth_model_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

#if SHENMUE_IS_S1
#include "s1/cloth_presets_retail_dc.h"
#endif

#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_EU)
#include "s1/cloth_transform_dc.inc"
#endif

void CLMD_ConfigurePins(ClothChain *chain) {
#if SHENMUE_IS_S1
    uint8_t row = 0;
    uint8_t column;
    int16_t pivot;
#if defined(SHENMUE_S1_SHC)
    uint16_t collisionMask;
#endif
#else
    uint32_t name;
    int32_t pattern;
    int16_t pivot;
#endif
#if SHENMUE_IS_S1
    for (column = 0; column < chain->columns; ++column)
        chain->nodes[chain->columns * row + column].pinFlags = 0x10;

    switch (kClothNamePresets[chain->owner->presetIndex].pinMode) {
    case 1:
        for (row = 1; row < chain->rows; ++row)
            chain->nodes[chain->columns * row].pinFlags = (row - 1) | 0x20;
        break;
    case 2:
        for (row = 1; row < chain->rows; ++row)
            chain->nodes[chain->columns * row + chain->columns - 1].pinFlags = (row - 1) | 0x20;
        break;
    case 3: {
        uint8_t seam = 0;
        for (row = 1; row <= 4; ++row) {
            chain->nodes[chain->columns * row].pinFlags = seam++ | 0x20;
            chain->nodes[chain->columns * row + chain->columns - 1].pinFlags = seam++ | 0x20;
        }
        break;
    }
    case 4:
        for (row = 1; row < (uint8_t)(chain->rows - 1); ++row)
            chain->nodes[chain->columns * row + chain->columns - 1].pinFlags = (row - 1) | 0x20;
        break;
    case 5:
        for (row = 1; row < chain->rows; ++row) {
            if (chain->nodeKind == -74)
                chain->nodes[chain->columns * row + 3].pinFlags = row | 0x20;
            else if (chain->nodeKind == -73)
                chain->nodes[chain->columns * row].pinFlags = row | 0x20;
        }
        break;
    case 6:
        for (row = 1; row < chain->rows; ++row) {
            if (chain->nodeKind == -74)
                chain->nodes[chain->columns * row + chain->columns - 1].pinFlags = row | 0x20;
            else if (chain->nodeKind == -73)
                chain->nodes[chain->columns * row].pinFlags = row | 0x20;
        }
        break;
    case 7:
        if (chain->nodeKind != -70) {
            for (row = 1; row < chain->rows; ++row)
                chain->nodes[chain->columns * row + chain->columns - 1].pinFlags = (row - 1) | 0x20;
        }
        break;
    case 8:
        if (chain->nodeKind == -74 || chain->nodeKind == -73) {
            chain->nodes[chain->columns].pinFlags = 0x20;
            chain->nodes[chain->columns + chain->columns - 1].pinFlags = 0x21;
            chain->nodes[chain->columns * 2].pinFlags = 0x22;
            chain->nodes[chain->columns * 2 + chain->columns - 1].pinFlags = 0x23;
        } else {
            for (row = 1; row < (uint8_t)(chain->rows - 1); ++row)
                chain->nodes[chain->columns * row + chain->columns - 1].pinFlags = (row + 4) | 0x20;
        }
        break;
    }

    pivot = 0x54;
    for (row = 0; row < chain->rows; ++row) {
        switch ((uint8_t)kClothNamePresets[chain->owner->presetIndex].pivotMode) {
        case 0xff:
            pivot = chain->columns - 1;
            break;
        case 0xfc:
            if (chain->nodeKind == -70)
                pivot = 6;
            else
                pivot = chain->columns / 2;
            break;
        case 0xfd:
            if (chain->nodeKind == -73)
                pivot = 0;
            else if (chain->nodeKind == -74)
                pivot = 3;
            break;
        case 0xfb:
            if (chain->nodeKind == -73)
                pivot = 1;
            else if (chain->nodeKind == -74)
                pivot = chain->columns - 1;
            break;
        case 0xfe:
            pivot = chain->columns / 2;
            break;
        default:
            pivot = (uint8_t)kClothNamePresets[chain->owner->presetIndex].pivotMode;
            break;
        }
        chain->pivotColumns[row] = pivot;
    }
#else
    { uint8_t column = 0;
for (; column < chain->columns[0]; ++column)
        chain->nodes[0][column].pinFlags = 0x10;
}
    name = chain->owner->nameFlags;
    pattern = 0;
    switch (name) {
    case SHEN_NAME4('U', 'B', 'A', ' '):
    case SHEN_NAME4('Y', 'K', 'W', ' '):
        pattern = 6;
        break;
    case SHEN_NAME4('C', 'H', 'A', ' '):
        pattern = 5;
        break;
    case SHEN_NAME4('S', 'Y', 'J', ' '):
        pattern = 8;
        break;
    case SHEN_NAME4('S', 'Y', 'P', ' '):
        pattern = 3;
        break;
    case SHEN_NAME4('N', 'A', 'T', ' '):
        pattern = chain->nodeKind == -70 ? 0 : 2;
        break;
    case SHEN_NAME4('T', 'A', 'T', ' '):
        pattern = 4;
        break;
    case SHEN_NAME4('N', 'I', 'A', ' '):
    case SHEN_NAME4('A', 'S', 'O', ' '):
    case SHEN_NAME4('Y', 'W', 'T', ' '):
    case SHEN_NAME4('S', 'E', 'U', ' '):
    case SHEN_NAME4('M', 'R', 'U', ' '):
        pattern = 1;
        break;
    case SHEN_NAME4('Y', 'A', 'A', ' '):
    case SHEN_NAME4('R', 'F', 'A', ' '):
    case SHEN_NAME4('Q', 'H', 'A', ' '):
    case SHEN_NAME4('Y', 'A', 'B', ' '):
    case SHEN_NAME4('T', 'B', 'B', ' '):
    case SHEN_NAME4('Y', 'K', 'B', ' '):
    case SHEN_NAME4('J', 'M', 'B', ' '):
    case SHEN_NAME4('B', 'O', 'B', ' '):
    case SHEN_NAME4('R', 'F', 'C', ' '):
    case SHEN_NAME4('H', 'G', 'C', ' '):
    case SHEN_NAME4('Y', 'K', 'C', ' '):
    case SHEN_NAME4('R', 'F', 'D', ' '):
    case SHEN_NAME4('S', 'N', 'D', ' '):
    case SHEN_NAME4('H', 'P', 'D', ' '):
    case SHEN_NAME4('R', 'V', 'D', ' '):
    case SHEN_NAME4('Y', 'K', 'E', ' '):
    case SHEN_NAME4('J', 'M', 'E', ' '):
    case SHEN_NAME4('S', 'F', 'F', ' '):
    case SHEN_NAME4('H', 'P', 'F', ' '):
    case SHEN_NAME4('T', 'V', 'F', ' '):
    case SHEN_NAME4('Q', 'H', 'G', ' '):
    case SHEN_NAME4('T', 'O', 'G', ' '):
    case SHEN_NAME4('S', 'Y', 'G', ' '):
    case SHEN_NAME4('T', 'V', 'H', ' '):
    case SHEN_NAME4('Q', 'H', 'J', ' '):
    case SHEN_NAME4('H', 'P', 'J', ' '):
    case SHEN_NAME4('T', 'V', 'J', ' '):
    case SHEN_NAME4('M', 'N', 'K', ' '):
    case SHEN_NAME4('P', 'A', 'L', ' '):
    case SHEN_NAME4('G', 'R', 'L', ' '):
    case SHEN_NAME4('S', 'A', 'N', ' '):
    case SHEN_NAME4('R', 'K', 'N', ' '):
    case SHEN_NAME4('W', 'H', 'O', ' '):
    case SHEN_NAME4('S', 'C', 'S', ' '):
    case SHEN_NAME4('S', 'F', 'S', ' '):
    case SHEN_NAME4('B', 'A', 'U', ' '):
    case SHEN_NAME4('F', 'U', 'U', ' '):
    case SHEN_NAME4('Y', 'K', 'V', ' '):
    case SHEN_NAME4('H', 'G', 'Y', ' '):
        pattern = 2;
        break;
    }
    if (pattern == 3) {
        uint8_t seam = 0;
        { uint8_t row = 1;
for (; row <= 4; ++row) {
            chain->nodes[row][0].pinFlags = seam++ | 0x20U;
            chain->nodes[row][chain->columns[row] - 1].pinFlags = seam++ | 0x20U;
        }
}
    } else if (pattern == 8 && (chain->nodeKind == -74 || chain->nodeKind == -73)) {
        chain->nodes[1][0].pinFlags = 0x20;
        chain->nodes[1][chain->columns[1] - 1].pinFlags = 0x21;
        chain->nodes[2][0].pinFlags = 0x22;
        chain->nodes[2][chain->columns[2] - 1].pinFlags = 0x23;
    } else {
        const uint8_t end = pattern == 4 || pattern == 8 ? ((uint8_t)(chain->rows - 1)) : chain->rows;
        { uint8_t row = 1;
for (; row < end; ++row) {
            if (pattern == 1)
                chain->nodes[row][0].pinFlags = (row - 1) | 0x20U;
            else if (pattern == 2 || pattern == 4)
                chain->nodes[row][chain->columns[row] - 1].pinFlags = (row - 1) | 0x20U;
            else if (pattern == 8)
                chain->nodes[row][chain->columns[row] - 1].pinFlags = (row + 4) | 0x20U;
            else if (pattern == 5 || pattern == 6) {
                if (chain->nodeKind == -74)
                    chain->nodes[row][pattern == 5 ? 3 : chain->columns[row] - 1].pinFlags = row | 0x20U;
                else if (chain->nodeKind == -73)
                    chain->nodes[row][0].pinFlags = row | 0x20U;
            }
        }
}
    }
    pivot = pattern == 5 || pattern == 6 ? (chain->rows > 1 ? chain->rows : 1) : 255;
    { uint8_t row = 0;
for (; row < chain->rows; ++row) {
        switch (name) {
        case SHEN_NAME4('C', 'H', 'A', ' '):
            if (chain->nodeKind == -73)
                pivot = 0;
            else if (chain->nodeKind == -74)
                pivot = 3;
            break;
        case SHEN_NAME4('Y', 'A', 'B', ' '):
        case SHEN_NAME4('H', 'G', 'C', ' '):
        case SHEN_NAME4('T', 'O', 'G', ' '):
        case SHEN_NAME4('S', 'Y', 'G', ' '):
        case SHEN_NAME4('T', 'V', 'H', ' '):
        case SHEN_NAME4('H', 'P', 'J', ' '):
        case SHEN_NAME4('T', 'V', 'J', ' '):
        case SHEN_NAME4('S', 'A', 'N', ' '):
        case SHEN_NAME4('S', 'C', 'S', ' '):
        case SHEN_NAME4('N', 'A', 'T', ' '):
        case SHEN_NAME4('T', 'A', 'T', ' '):
            pivot = chain->columns[row] - 1;
            break;
        case SHEN_NAME4('Y', 'K', 'B', ' '):
        case SHEN_NAME4('Y', 'K', 'C', ' '):
        case SHEN_NAME4('Y', 'K', 'E', ' '):
        case SHEN_NAME4('K', 'O', 'E', ' '):
        case SHEN_NAME4('K', 'O', 'U', ' '):
        case SHEN_NAME4('Y', 'K', 'V', ' '):
            pivot = 3;
            break;
        case SHEN_NAME4('J', 'M', 'D', ' '):
            pivot = 4;
            break;
        case SHEN_NAME4('S', 'D', 'J', ' '):
            pivot = chain->nodeKind == -70 ? 6 : chain->columns[row] >> 1;
            break;
        case SHEN_NAME4('Y', 'A', 'N', ' '):
            pivot = 7;
            break;
        case SHEN_NAME4('S', 'I', 'H', ' '):
        case SHEN_NAME4('S', 'I', 'N', ' '):
        case SHEN_NAME4('H', 'G', 'R', ' '):
        case SHEN_NAME4('S', 'I', 'X', ' '):
            pivot = 6;
            break;
        case SHEN_NAME4('H', 'O', 'B', ' '):
        case SHEN_NAME4('H', 'I', 'R', ' '):
        case SHEN_NAME4('S', 'Y', 'W', ' '):
            pivot = 2;
            break;
        case SHEN_NAME4('A', 'S', 'O', ' '):
        case SHEN_NAME4('S', 'Y', 'P', ' '):
        case SHEN_NAME4('Y', 'W', 'T', ' '):
        case SHEN_NAME4('S', 'E', 'U', ' '):
        case SHEN_NAME4('M', 'R', 'U', ' '):
            pivot = 0;
            break;
        case SHEN_NAME4('Y', 'K', 'W', ' '):
            if (chain->nodeKind == -73)
                pivot = 1;
            else if (chain->nodeKind == -74)
                pivot = chain->columns[row] - 1;
            break;
        default:
            pivot = chain->columns[row] >> 1;
            break;
        }
        chain->pivotColumns[row] = pivot;
    }
}
#endif
#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
    switch (chain->nodeKind) {
    case -75:
        collisionMask = 0x10;
        break;
    case -76:
        collisionMask = 0x80;
        break;
    case -77:
        collisionMask = 0x1800;
        break;
    case -78:
        collisionMask = 0xc000;
        break;
    default:
        collisionMask = 0xffff;
        break;
    }
    chain->collisionMask = collisionMask;
#else
    switch (chain->nodeKind) {
    case -78:
        chain->collisionMask = 0xc000;
        break;
    case -77:
        chain->collisionMask = 0x1800;
        break;
    case -76:
        chain->collisionMask = 0x80;
        break;
    case -75:
        chain->collisionMask = 0x10;
        break;
    default:
        chain->collisionMask = 0xffff;
        break;
    }
#endif
}

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)

#include "s1/cloth_wind_dc.h"
#include "s1/collision_dc.h"
#include "s1/task/char_retail_dc.h"
#include <mathf.h>
#include "common/math_dc.h"
#include "platform/dc/sdk_dc.h"

#if defined(SHENMUE_TARGET_S1_DC_EU)
#include "s1/initialization_dc.h"
#define CLOTH_MODEL_SIN ((shen_name)(SHEN_NAME4('S', 'I', 'N', ' ')))
#endif

#define CLMD_PRESET(chain) kClothNamePresets[(chain)->owner->presetIndex]
#define CLMD_MOTION_NODES(chain) ((MotionNodeRuntime *)(chain)->owner->motion->previousNodes)
#define CLMD_NODE(chain, row, column) ((chain)->nodes[(chain)->columns * (row) + (column)])

void CLMD_ConstrainDistance(const Vector3 *anchor, const Vector3 *point, Vector3 *out, float length);

void CLMD_SimulateChain(ClothChain *chain) {
    uint8_t row;
    uint8_t column;
    register uint8_t index;
    register int16_t side;
    int32_t step;
    register float distance;
    register float scale;
    register float radiusSquared;
    register float rayX, rayY, rayZ;
#if defined(SHENMUE_TARGET_S1_DC_EU)
    float relativeX, relativeY, relativeZ;
#else
    register float relativeX, relativeY, relativeZ;
#endif
    register float quadratic;
    register float linear;
    register float constant;
    register float discriminant;
    const ClothCollisionSphere *sphere;
    Vector3 inertia;
    Vector3 predicted;
    Vector3 gravity;
    Vector3 target;
    Vector3 other;
    Vector3 secondaryGravity;
    Vector3 displacement;
    Vector3 right;
    register Vector3 *above;
    Vector3 *priorAbove;
    Vector3 *origin;
    register ClothSimulationNode *node;
    ClothNeighbor *neighbor;
    Vector3 *point;
    ClothVertex *vertex;
    Vector3 *normal;
    Vector3 *offset;
    register float wave;
    register float height;
    const Vector3 *twiceAbove;
    Vector3 *smoothed;
    float *positionY;
    float *positionZ;
    register float root;

    if (chain->owner->mode == 1 || chain->owner->mode == 2 || chain->owner->mode == 5 || CLMD_PRESET(chain).gravityMode == 4 ||
        (chain->owner->nameFlags == SHEN_NAME4('N', 'A', 'T', ' ') && chain->nodeKind != -70)) {
        gravity.x = gravity.z = 0.0f;
        gravity.y = -0.054444433f;
    } else {
        switch (chain->nodeKind) {
        case -75:
            MOTN_GetNodePosition(18, CLMD_MOTION_NODES(chain), &target);
            MOTN_GetNodePosition(16, CLMD_MOTION_NODES(chain), &predicted);
            break;
        case -76:
            MOTN_GetNodePosition(12, CLMD_MOTION_NODES(chain), &target);
            MOTN_GetNodePosition(10, CLMD_MOTION_NODES(chain), &predicted);
            break;
        case -77:
            MOTN_GetNodePosition(34, CLMD_MOTION_NODES(chain), &target);
            MOTN_GetNodePosition(0, CLMD_MOTION_NODES(chain), &predicted);
            break;
        case -78:
            MOTN_GetNodePosition(27, CLMD_MOTION_NODES(chain), &target);
            MOTN_GetNodePosition(0, CLMD_MOTION_NODES(chain), &predicted);
            break;
        default:
            switch (CLMD_PRESET(chain).gravityMode) {
            case 3:
                MOTN_GetNodePosition(32, CLMD_MOTION_NODES(chain), &target);
                MOTN_GetNodePosition(25, CLMD_MOTION_NODES(chain), &other);
                break;
            case 2:
                MOTN_GetNodePosition(31, CLMD_MOTION_NODES(chain), &target);
                MOTN_GetNodePosition(24, CLMD_MOTION_NODES(chain), &other);
                break;
            case 4:
                MOTN_GetNodePosition(0, CLMD_MOTION_NODES(chain), &target);
                MOTN_GetNodePosition(0, CLMD_MOTION_NODES(chain), &other);
                target.y -= 2.0f;
                other.y -= 2.0f;
                break;
            case 1:
            default:
                MOTN_GetNodePosition(34, CLMD_MOTION_NODES(chain), &target);
                MOTN_GetNodePosition(27, CLMD_MOTION_NODES(chain), &other);
                break;
            }
            target.x = (other.x - target.x) * 0.5f + target.x;
            target.y = (other.y - target.y) * 0.5f + target.y;
            target.z = (other.z - target.z) * 0.5f + target.z;
            MOTN_GetNodePosition(0, CLMD_MOTION_NODES(chain), &predicted);
            break;
        }
        distance = CalculateDistanceBetweenPoints(&target, &predicted);
        if (SHEN_FABS(distance) >= 1.1920929e-07f) {
            scale = 0.054444433f / distance;
            gravity.x = scale * (target.x - predicted.x);
            gravity.y = scale * (target.y - predicted.y);
            gravity.z = scale * (target.z - predicted.z);
        } else {
            gravity.x = 0.0f;
            gravity.y = 0.0f;
            gravity.z = 0.0f;
        }
        secondaryGravity.x = secondaryGravity.y = secondaryGravity.z = 0.0f;
        switch (CLMD_PRESET(chain).secondaryGravityMode) {
        case 3:
            MOTN_GetNodePosition(32, CLMD_MOTION_NODES(chain), &target);
            MOTN_GetNodePosition(25, CLMD_MOTION_NODES(chain), &other);
            break;
        case 2:
            MOTN_GetNodePosition(31, CLMD_MOTION_NODES(chain), &target);
            MOTN_GetNodePosition(24, CLMD_MOTION_NODES(chain), &other);
            break;
        case 1:
            MOTN_GetNodePosition(34, CLMD_MOTION_NODES(chain), &target);
            MOTN_GetNodePosition(27, CLMD_MOTION_NODES(chain), &other);
            break;
        }
        target.x = (other.x - target.x) * 0.5f + target.x;
        target.y = (other.y - target.y) * 0.5f + target.y;
        target.z = (other.z - target.z) * 0.5f + target.z;
        distance = CalculateDistanceBetweenPoints(&target, &predicted);
        if (SHEN_FABS(distance) >= 1.1920929e-07f) {
            scale = 0.054444433f / distance;
            secondaryGravity.x = scale * (target.x - predicted.x);
            secondaryGravity.y = scale * (target.y - predicted.y);
            secondaryGravity.z = scale * (target.z - predicted.z);
        } else {
            secondaryGravity.x = 0.0f;
            secondaryGravity.y = 0.0f;
            secondaryGravity.z = 0.0f;
        }
    }

    node = chain->nodes;
    distance = CalculateDistanceBetweenPoints(&node->current->position, &node->previous->position);
    if (distance > 1.8f)
        chain->flags |= 0x40U;
    for (row = 1; row < chain->rows; ++row) {
        for (column = 0; column < chain->columns; ++column) {
            node = &CLMD_NODE(chain, row, column);
            if ((node->pinFlags & 0xf0U) == 0x10U)
                continue;
            above = &node->above.current->position;
            priorAbove = &node->above.previous->position;
            inertia.x = above->x - priorAbove->x;
            inertia.y = above->y - priorAbove->y;
            inertia.z = above->z - priorAbove->z;
#if defined(SHENMUE_TARGET_S1_DC_EU)
            if (g_framePresentationPermission >= 0 && chain->owner->nameFlags == CLOTH_MODEL_SIN) {
                inertia.x *= 1.15f;
                inertia.y *= 1.15f;
                inertia.z *= 1.15f;
            }
#endif
            if (chain->owner->mode == 4) {
                inertia.x += chain->owner->wind.x * kClothMode4WindProfile[row][column];
                inertia.y += chain->owner->wind.y * kClothMode4WindProfile[row][column];
                inertia.z += chain->owner->wind.z * kClothMode4WindProfile[row][column];
            } else if (chain->owner->mode == 9) {
                if (chain->nodeKind == -71) {
                    inertia.x += chain->owner->wind.x * kClothMode9RowEnvelope[row] * 0.2f;
                    inertia.y += chain->owner->wind.y * kClothMode9RowEnvelope[row] * 0.2f;
                    inertia.z += chain->owner->wind.z * kClothMode9RowEnvelope[row] * 0.2f;
                } else if (chain->nodeKind == -72) {
                    inertia.x += chain->owner->wind.x * kClothMode9RowEnvelope[row];
                    inertia.y += chain->owner->wind.y * kClothMode9RowEnvelope[row];
                    inertia.z += chain->owner->wind.z * kClothMode9RowEnvelope[row];
                }
            }
            if (chain->owner->mode != 8 && chain->owner->mode != 7 && chain->owner->mode != 9 &&
                chain->owner->nameFlags != SHEN_NAME4('S', 'A', 'K', ' ') && chain->owner->nameFlags != SHEN_NAME4('K', 'H', 'I', ' ') &&
                node->collisionIndex == -1 && !node->groundContact) {
                if (chain->nodeKind == -70) {
                    inertia.y *= 0.5f;
                } else {
                    switch (CLMD_PRESET(chain).inertiaMode) {
                    case 2:
                        inertia.x *= 0.2f;
                        inertia.y *= 0.1f;
                        inertia.z *= 0.2f;
                        break;
                    case 1:
                        inertia.x *= 0.8f;
                        inertia.y *= 0.65f;
                        inertia.z *= 0.8f;
                        break;
                    case 3:
                        inertia.x *= 1.0f;
                        inertia.y *= 1.0f;
                        inertia.z *= 1.0f;
                        break;
                    default:
                        inertia.x *= 0.5f;
                        inertia.y *= 0.5f;
                        inertia.z *= 0.5f;
                        break;
                    }
                }
            }
            above = &node->above.current->position;
            if (chain->flags & 0x40U) {
                inertia.x = inertia.y = inertia.z = 0.0f;
                origin = above;
            } else {
                origin = &node->previous->position;
            }
            if (!CLMD_PRESET(chain).secondaryGravityMode || row < CLMD_PRESET(chain).secondaryGravityStartRow ||
                (chain->owner->nameFlags == SHEN_NAME4('N', 'A', 'T', ' ') && chain->nodeKind != -70)) {
                predicted.x = origin->x + inertia.x + gravity.x;
                predicted.y = origin->y + inertia.y + gravity.y;
                predicted.z = origin->z + inertia.z + gravity.z;
            } else {
                predicted.x = origin->x + inertia.x + secondaryGravity.x;
                predicted.y = origin->y + inertia.y + secondaryGravity.y;
                predicted.z = origin->z + inertia.z + secondaryGravity.z;
            }
            CLMD_ConstrainDistance(above, &predicted, &predicted, node->above.restLength);
            node->collisionIndex = -1;
            for (index = 0; index < chain->owner->sphereCount; ++index) {
                sphere = &chain->collisionSpheres[index];
                if (!(chain->collisionMask & sphere->groupMask))
                    continue;
                radiusSquared = sphere->radius * sphere->radius;
                distance = CalculateDistanceSquaredBetweenPoints(&predicted, &sphere->position);
                if (radiusSquared < distance)
                    continue;
                node->collisionIndex = (int8_t)index;
                displacement.x = node->current->normal.x;
                displacement.y = node->current->normal.y;
                displacement.z = node->current->normal.z;
                rayX = displacement.x - predicted.x;
                rayY = displacement.y - predicted.y;
                rayZ = displacement.z - predicted.z;
                relativeX = predicted.x - sphere->position.x;
                relativeY = predicted.y - sphere->position.y;
                relativeZ = predicted.z - sphere->position.z;
                quadratic = rayX * rayX + rayY * rayY + rayZ * rayZ;
                linear = (rayX * relativeX + rayY * relativeY + rayZ * relativeZ) * 2.0f;
                constant = relativeX * relativeX + relativeY * relativeY + relativeZ * relativeZ - radiusSquared;
                discriminant = linear * linear - quadratic * constant * 4.0f;
                if (discriminant >= 0.0f) {
                    root = SHEN_SQRT(discriminant);
                    distance = (root - linear) / (2.0f * quadratic);
                    if (distance < 0.0f)
                        distance = (-linear - root) / (2.0f * quadratic);
                    predicted.x += distance * rayX;
                    predicted.y += distance * rayY;
                    predicted.z += distance * rayZ;
                }
                CLMD_ConstrainDistance(above, &predicted, &predicted, node->above.restLength);
            }
            node->current->position.x = predicted.x;
            node->current->position.y = predicted.y;
            node->current->position.z = predicted.z;
            if (row >= 2 && !node->groundContact) {
                twiceAbove = &chain->current[CLMD_NODE(chain, row - 2, column).vertexIndex].position;
                smoothed = &node->above.current->position;
                displacement.x = twiceAbove->x + (predicted.x - twiceAbove->x) * 0.5f;
                displacement.y = twiceAbove->y + (predicted.y - twiceAbove->y) * 0.5f;
                displacement.z = twiceAbove->z + (predicted.z - twiceAbove->z) * 0.5f;
                positionY = &smoothed->y;
                positionZ = &smoothed->z;
                smoothed->x = displacement.x + (smoothed->x - displacement.x) * 0.5f;
                *positionY = displacement.y + (*positionY - displacement.y) * 0.5f;
                *positionZ = displacement.z + (*positionZ - displacement.z) * 0.5f;
            }
        }
        if (chain->nodeKind == -75 || chain->nodeKind == -76 || chain->nodeKind == -77 || chain->nodeKind == -78 || chain->nodeKind == -70) {
            register float length = 0.0f;
            for (side = 0; side < chain->columns; ++side) {
                node = &CLMD_NODE(chain, row, side);
                length += CalculateDistanceBetweenPoints(&node->current->position, &node->right.current->position);
            }
            length /= chain->columns;
            if (length > chain->owner->maximumRowLength * 2.0f)
                length = chain->owner->maximumRowLength * 2.0f;
            chain->rowRestLengths[row] = length;
            for (column = 0; column < chain->columns; ++column) {
                node = &CLMD_NODE(chain, row, column);
                if (node->groundContact)
                    continue;
                if (chain->owner->mode)
                    length = node->left.restLength;
                else if (CLMD_PRESET(chain).inertiaMode == 3)
                    length = node->left.restLength * 0.3f;
                else
                    length = chain->rowRestLengths[row];
                point = &node->current->position;
                CLMD_ConstrainDistance(&node->left.current->position, point, &displacement, length);
                if (chain->owner->mode)
                    length = node->right.restLength;
                CLMD_ConstrainDistance(&node->right.current->position, point, &right, length);
                point->x = (displacement.x + right.x) * 0.5f;
                point->y = (displacement.y + right.y) * 0.5f;
                point->z = (displacement.z + right.z) * 0.5f;
            }
        } else {
            if (chain->pivotColumns[row]) {
                side = chain->pivotColumns[row];
                while (--side >= 0) {
                    node = &CLMD_NODE(chain, row, side);
                    if (node->right.vertexIndex != -1 && (node->pinFlags & 0xf0U) != 0x10U) {
                        neighbor = &node->right;
                        point = &node->current->position;
                        CLMD_ConstrainDistance(&neighbor->current->position, point, point, neighbor->restLength);
                    }
                }
            }
            if (chain->pivotColumns[row] != chain->columns) {
                side = chain->pivotColumns[row];
                while (++side < chain->columns) {
                    node = &CLMD_NODE(chain, row, side);
                    if (node->left.vertexIndex != -1 && (node->pinFlags & 0xf0U) != 0x10U) {
                        neighbor = &node->left;
                        point = &node->current->position;
                        CLMD_ConstrainDistance(&neighbor->current->position, point, point, neighbor->restLength);
                    }
                }
            }
        }
    }

    switch (chain->owner->mode) {
    case 4:
        offset = &displacement;
        for (row = 1; row < chain->rows; ++row) {
            column = 15;
            for (step = 0; step < chain->columns / 2; ++step) {
                normal = &CLMD_NODE(chain, row, column).current->normal;
                vertex = CLMD_NODE(chain, row, column).current;
                wave = SinFixed(g_clothWavePhase - step * g_clothWaveSpatialStep);
                positionY = &vertex->position.y;
                positionZ = &vertex->position.z;
                offset->x = (normal->x - vertex->position.x) * g_clothWaveAmplitude * wave;
                offset->y = (normal->y - *positionY) * g_clothWaveAmplitude * wave * 0.5f;
                offset->z = (normal->z - *positionZ) * g_clothWaveAmplitude * wave;
                vertex->position.x += offset->x * kClothMode4RowEnvelope[row] * kClothMode4ColumnEnvelope[column];
                *positionY += offset->y * kClothMode4RowEnvelope[row] * kClothMode4ColumnEnvelope[column];
                *positionZ += offset->z * kClothMode4RowEnvelope[row] * kClothMode4ColumnEnvelope[column];
                if (++column >= chain->columns)
                    column = 0;
            }
            column = 13;
            for (step = 0; step < chain->columns / 2; ++step) {
                normal = &CLMD_NODE(chain, row, column).current->normal;
                vertex = CLMD_NODE(chain, row, column).current;
                wave = SinFixed(g_clothWavePhase - step * g_clothWaveSpatialStep);
                positionY = &vertex->position.y;
                positionZ = &vertex->position.z;
                offset->x = (normal->x - vertex->position.x) * g_clothWaveAmplitude * wave;
                offset->y = (normal->y - *positionY) * g_clothWaveAmplitude * wave * 0.5f;
                offset->z = (normal->z - *positionZ) * g_clothWaveAmplitude * wave;
                vertex->position.x += offset->x * kClothMode4RowEnvelope[row] * kClothMode4ColumnEnvelope[column];
                *positionY += offset->y * kClothMode4RowEnvelope[row] * kClothMode4ColumnEnvelope[column];
                *positionZ += offset->z * kClothMode4RowEnvelope[row] * kClothMode4ColumnEnvelope[column];

                if (--column < 0)
                    column = chain->columns - 1;
            }
        }
        break;
    case 7:
        offset = &displacement;
        for (row = 1; row < chain->rows; ++row) {
            for (column = 0; column < chain->columns; ++column) {
                normal = &CLMD_NODE(chain, row, column).current->normal;
                vertex = CLMD_NODE(chain, row, column).current;
                wave = SinFixed(g_clothWavePhase - column * g_clothWaveSpatialStep);
                offset->x = (normal->x - vertex->position.x) * g_clothWaveAmplitude * wave;
                offset->z = (normal->z - vertex->position.z) * g_clothWaveAmplitude * wave;
                vertex->position.x += offset->x * kClothMode7WindProfile[row][column];
                vertex->position.z += offset->z * kClothMode7WindProfile[row][column];
            }
        }
        break;
    case 9:
        offset = &displacement;
        for (row = 1; row < chain->rows; ++row) {
            scale = kClothMode9RowEnvelope[row];
            if (chain->nodeKind == -71)
                scale *= 0.3f;
            for (column = 0; column < chain->columns; ++column) {
                normal = &CLMD_NODE(chain, row, column).current->normal;
                vertex = CLMD_NODE(chain, row, column).current;
                wave = SinFixed(g_clothWavePhase - column * g_clothWaveSpatialStep);
                offset->x = (normal->x - vertex->position.x) * g_clothWaveAmplitude * wave;
                offset->z = (normal->z - vertex->position.z) * g_clothWaveAmplitude * wave;
                vertex->position.x += offset->x * scale;
                vertex->position.z += offset->z * scale;
            }
        }
        break;
    }

    if (chain->flags & 0x40U)
        chain->flags &= ~0x40U;
    if (!(chain->owner->flags & 8U)) {
        for (row = 1; row < chain->rows; ++row) {
            for (column = 0; column < chain->columns; ++column) {
                node = &CLMD_NODE(chain, row, column);
                point = &node->current->position;
                height = mapUpdateIntersectionStateAtLocalPoint(point);
                if (chain->nodeKind == -70)
                    height -= 0.02f;
                else
                    height += 0.02f;
                positionY = &point->y;
                if (*positionY < height) {
                    *positionY = height;
                    node->groundContact = 1;
                }
            }
        }
    }
}

#endif

#endif
