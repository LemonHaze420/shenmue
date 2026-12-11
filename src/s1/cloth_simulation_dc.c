#include "shenmue_dc.h"
#include "s1/cloth_model_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/cloth_wind_dc.h"
#include "s1/collision_dc.h"
#if SHENMUE_IS_S1
#include "s1/task/char_retail_dc.h"
#include "s1/cloth_presets_retail_dc.h"
#endif
#include <mathf.h>

static float DistanceSquared(const Vector3 *first, const Vector3 *second) {
    const float x = first->x - second->x;
    const float y = first->y - second->y;
    const float z = first->z - second->z;
    return SHEN_FMA(z, z, SHEN_FMA(x, x, y * y));
}

static Vector3 Midpoint(const Vector3 *first, const Vector3 *second) {
    Vector3 result;
    result.x = SHEN_FMA(0.5f, second->x - first->x, first->x);
    result.y = SHEN_FMA(0.5f, second->y - first->y, first->y);
    result.z = SHEN_FMA(0.5f, second->z - first->z, first->z);
    return result;
}

static Vector3 Gravity(const Vector3 *target, const Vector3 *root) {
    float scale;
    Vector3 result;
    const float distance = SHEN_SQRT(DistanceSquared(target, root));
#if SHENMUE_IS_S1
    if (SHEN_FABS(distance) < 1.1920929e-07f) {
        result.x = 0.0f;
        result.y = 0.0f;
        result.z = 0.0f;
        return result;
    }
#endif
    scale = 0.054444432f / distance;
    result.x = (target->x - root->x) * scale;
    result.y = (target->y - root->y) * scale;
    result.z = (target->z - root->z) * scale;
    return result;
}

static bool UsesSecondaryGravity(uint32_t name) {
    return name == SHEN_NAME4('S', 'H', 'Y', ' ') || name == SHEN_NAME4('F', 'R', 'M', ' ') || name == SHEN_NAME4('N', 'A', 'T', ' ') ||
        name == SHEN_NAME4('S', 'Y', 'U', ' ');
}

Vector3 CLMD_ConstrainDistance(const Vector3 *point, const Vector3 *anchor, float length) {
    float scale;
    float distance;
    Vector3 result;
    result.x = anchor->x - point->x;
    result.y = anchor->y - point->y;
    result.z = anchor->z - point->z;
    distance = Vector3_CalcMagnitude(&result);
#if SHENMUE_IS_S1
    if (SHEN_FABS(distance) < 1e-07f)
        return (*anchor);
#endif
    scale = length / distance;
    result.x = (point->x - anchor->x) * scale + anchor->x;
    result.y = (point->y - anchor->y) * scale + anchor->y;
    result.z = (point->z - anchor->z) * scale + anchor->z;
    return result;
}

void CLMD_SimulateChain(ClothChain *chain) {
    bool closed;
    uint8_t row;
    ClothModelWork *work = &(*chain->owner);
    Vector3 gravity;
    Vector3 secondaryGravity;
    const uint32_t name = work->nameFlags;
#if SHENMUE_IS_S1
    const ClothNamePreset *preset = &(kClothNamePresets[work->presetIndex]);
    MotionNodeRuntime *const nodes = ((MotionNodeRuntime *)(work->motion->previousNodes));
    if (work->mode == 1 || work->mode == 2 || work->mode == 5 || preset->gravityMode == 4 ||
        (name == SHEN_NAME4('N', 'A', 'T', ' ') && chain->nodeKind != -70)) {
        gravity.x = 0.0f;
        gravity.y = -0.054444432f;
        gravity.z = 0.0f;
    } else {
        Vector3 target;
        Vector3 root;
        Vector3 other;
        int32_t rootNode = 0;
        switch (chain->nodeKind) {
        case -78:
            MOTN_GetNodePosition(27, nodes, &target);
            break;
        case -77:
            MOTN_GetNodePosition(34, nodes, &target);
            break;
        case -76:
            MOTN_GetNodePosition(12, nodes, &target);
            rootNode = 10;
            break;
        case -75:
            MOTN_GetNodePosition(18, nodes, &target);
            rootNode = 16;
            break;
        default: {
            int32_t targetNode = 34;
            int32_t otherNode = 27;
            if (preset->gravityMode == 2) {
                targetNode = 31;
                otherNode = 24;
            } else if (preset->gravityMode == 3) {
                targetNode = 32;
                otherNode = 25;
            } else if (preset->gravityMode == 4) {
                targetNode = 0;
                otherNode = 0;
            }
            MOTN_GetNodePosition(targetNode, nodes, &target);
            MOTN_GetNodePosition(otherNode, nodes, &other);
            if (preset->gravityMode == 4) {
                target.y -= 2.0f;
                other.y -= 2.0f;
            }
            target = Midpoint(&target, &other);
            break;
        }
        }
        MOTN_GetNodePosition(rootNode, nodes, &root);
        gravity = Gravity(&target, &root);
        switch (preset->secondaryGravityMode) {
        case 1:
            MOTN_GetNodePosition(34, nodes, &target);
            MOTN_GetNodePosition(27, nodes, &other);
            break;
        case 2:
            MOTN_GetNodePosition(31, nodes, &target);
            MOTN_GetNodePosition(24, nodes, &other);
            break;
        case 3:
            MOTN_GetNodePosition(32, nodes, &target);
            MOTN_GetNodePosition(25, nodes, &other);
            break;
        }
        target = Midpoint(&target, &other);
        secondaryGravity = Gravity(&target, &root);
    }
    if (SHEN_SQRT(DistanceSquared(&chain->nodes[0].current->position, &chain->nodes[0].previous->position)) > 1.8f)
        chain->flags |= 0x40U;
#else
    if (work->mode == 1 || work->mode == 2) {
        gravity.x = 0.0f;
        gravity.y = -0.054444432f;
        gravity.z = 0.0f;
    } else {
        Vector3 target;
        Vector3 root;
        Vector3 other;
        int32_t rootNode = 0;
        switch (chain->nodeKind) {
        case -78:
            MOTN_GetNodePosition(27, work->motion->previousNodes, &target);
            break;
        case -77:
            MOTN_GetNodePosition(34, work->motion->previousNodes, &target);
            break;
        case -76:
            MOTN_GetNodePosition(12, work->motion->previousNodes, &target);
            rootNode = 10;
            break;
        case -75:
            MOTN_GetNodePosition(18, work->motion->previousNodes, &target);
            rootNode = 16;
            break;
        default: {
            int32_t targetNode = 34;
            int32_t otherNode = 27;
            switch (name) {
            case SHEN_NAME4('U', 'B', 'A', ' '):
            case SHEN_NAME4('J', 'E', 'A', ' '):
            case SHEN_NAME4('B', 'G', 'A', ' '):
            case SHEN_NAME4('H', 'P', 'B', ' '):
            case SHEN_NAME4('H', 'N', 'D', ' '):
            case SHEN_NAME4('Y', 'E', 'G', ' '):
            case SHEN_NAME4('T', 'O', 'G', ' '):
            case SHEN_NAME4('S', 'A', 'K', ' '):
            case SHEN_NAME4('T', 'O', 'K', ' '):
            case SHEN_NAME4('K', 'Y', 'K', ' '):
            case SHEN_NAME4('M', 'A', 'L', ' '):
            case SHEN_NAME4('A', 'S', 'O', ' '):
            case SHEN_NAME4('B', 'U', 'R', ' '):
            case SHEN_NAME4('A', 'C', 'S', ' '):
            case SHEN_NAME4('Y', 'W', 'T', ' '):
                targetNode = 32;
                otherNode = 25;
                break;
            case SHEN_NAME4('C', 'H', 'A', ' '):
            case SHEN_NAME4('S', 'H', 'A', ' '):
            case SHEN_NAME4('Y', 'K', 'B', ' '):
            case SHEN_NAME4('H', 'G', 'C', ' '):
            case SHEN_NAME4('Y', 'K', 'C', ' '):
            case SHEN_NAME4('Y', 'K', 'E', ' '):
            case SHEN_NAME4('K', 'J', 'M', ' '):
            case SHEN_NAME4('T', 'A', 'T', ' '):
            case SHEN_NAME4('Y', 'K', 'V', ' '):
            case SHEN_NAME4('H', 'G', 'Y', ' '):
                targetNode = 31;
                otherNode = 24;
                break;
            }
            MOTN_GetNodePosition(targetNode, work->motion->previousNodes, &target);
            MOTN_GetNodePosition(otherNode, work->motion->previousNodes, &other);
            target = Midpoint(&target, &other);
            break;
        }
        }
        MOTN_GetNodePosition(rootNode, work->motion->previousNodes, &root);
        gravity = Gravity(&target, &root);
        secondaryGravity.x = 0.0f;
        secondaryGravity.y = 0.0f;
        secondaryGravity.z = 0.0f;
        if (UsesSecondaryGravity(name)) {
            MOTN_GetNodePosition(32, work->motion->previousNodes, &target);
            MOTN_GetNodePosition(25, work->motion->previousNodes, &other);
            target = Midpoint(&target, &other);
            secondaryGravity = Gravity(&target, &root);
        }
    }
#endif
    closed = chain->nodeKind == -75 || chain->nodeKind == -76 || chain->nodeKind == -77 || chain->nodeKind == -78 || chain->nodeKind == -70;
    for (row = 1; row < chain->rows; ++row) {
        uint8_t column;
        for (column = 0; column < ClothChain_ColumnCount(chain, row); ++column) {
            Vector3 *above;
            Vector3 *priorAbove;
            Vector3 inertia;
#if SHENMUE_IS_S1
            Vector3 *origin;
#else
            const Vector3 *origin;
#endif
            const Vector3 *force;
            Vector3 predicted;
            uint8_t index;
            ClothSimulationNode *node = ClothChain_Node(chain, row, column);
            if ((node->pinFlags & 0xf0U) == 0x10U)
                continue;
            above = &(node->above.current->position);
            priorAbove = &(node->above.previous->position);
            inertia.x = above->x - priorAbove->x;
            inertia.y = above->y - priorAbove->y;
            inertia.z = above->z - priorAbove->z;
            if (work->mode == 4) {
                const float scale = kClothMode4WindProfile[row][column];
                inertia.x = SHEN_FMA(scale, work->wind.x, inertia.x);
                inertia.y = SHEN_FMA(scale, work->wind.y, inertia.y);
                inertia.z = SHEN_FMA(scale, work->wind.z, inertia.z);
            }
#if SHENMUE_IS_S1
            if (work->mode == 9 && (chain->nodeKind == -71 || chain->nodeKind == -72)) {
                const float scale = chain->nodeKind == -71 ? kClothMode9RowEnvelope[row] * 0.19999999f : kClothMode9RowEnvelope[row];
                inertia.x = SHEN_FMA(scale, work->wind.x, inertia.x);
                inertia.y = SHEN_FMA(scale, work->wind.y, inertia.y);
                inertia.z = SHEN_FMA(scale, work->wind.z, inertia.z);
            }
            if (work->mode != 8 && work->mode != 7 && work->mode != 9 && name != SHEN_NAME4('S', 'A', 'K', ' ') && name != SHEN_NAME4('K', 'H', 'I', ' ') &&
                node->collisionIndex == -1 && !node->groundContact) {
#else
            if (!(chain->flags & 0x40U) && node->collisionIndex == -1 && !node->groundContact) {
#endif
                if (chain->nodeKind == -70) {
                    inertia.y *= 0.5f;
#if SHENMUE_IS_S1
                } else if (preset->inertiaMode == 1) {
#else
                } else if (name == SHEN_NAME4('Y', 'K', 'B', ' ') || name == SHEN_NAME4('Y', 'K', 'C', ' ') || name == SHEN_NAME4('Y', 'K', 'E', ' ') ||
                    name == SHEN_NAME4('Y', 'K', 'V', ' ') || name == SHEN_NAME4('H', 'G', 'Y', ' ')) {
#endif
                    inertia.x *= 0.79999995f;
                    inertia.y *= 0.65f;
                    inertia.z *= 0.79999995f;
#if SHENMUE_IS_S1
                } else if (preset->inertiaMode == 2) {
#else
                } else if (name == SHEN_NAME4('C', 'H', 'J', ' ')) {
#endif
                    inertia.x *= 0.19999999f;
                    inertia.y *= 0.099999994f;
                    inertia.z *= 0.19999999f;
#if SHENMUE_IS_S1
                } else if (preset->inertiaMode == 3) {
#endif
                } else {
                    inertia.x = inertia.x * 0.5f;
                    inertia.y = inertia.y * 0.5f;
                    inertia.z = inertia.z * 0.5f;
                }
            }
#if SHENMUE_IS_S1
            origin = &node->previous->position;
            if (chain->flags & 0x40U) {
                inertia.x = 0.0f;
                inertia.y = 0.0f;
                inertia.z = 0.0f;
                origin = &(*above);
            }
            force =
                preset->secondaryGravityMode && row >= preset->secondaryGravityStartRow && (name != SHEN_NAME4('N', 'A', 'T', ' ') || chain->nodeKind == -70) ?
                &(secondaryGravity) :
                &(gravity);
#else
            origin = &(node->previous->position);
            force = chain->nodeKind == -70 && row < 4 && UsesSecondaryGravity(name) ? &(secondaryGravity) : &(gravity);
#endif
            predicted.x = (origin->x + inertia.x) + force->x;
            predicted.y = (origin->y + inertia.y) + force->y;
            predicted.z = (origin->z + inertia.z) + force->z;
            predicted = CLMD_ConstrainDistance(&predicted, above, node->above.restLength);
            node->collisionIndex = -1;
            for (index = 0; index < work->sphereCount; ++index) {
                float radiusSquared;
                Vector3 ray;
                Vector3 relative;
                float quadratic;
                float linear;
                float relativeSquared;
                float discriminant;
                const ClothCollisionSphere *sphere = &(chain->collisionSpheres[index]);
                if (!(sphere->groupMask & chain->collisionMask))
                    continue;
                radiusSquared = sphere->radius * sphere->radius;
                if (radiusSquared < DistanceSquared(&predicted, &sphere->position))
                    continue;
                node->collisionIndex = ((int8_t)(index));
                ray.x = node->current->normal.x - predicted.x;
                ray.y = node->current->normal.y - predicted.y;
                ray.z = node->current->normal.z - predicted.z;
                relative.x = predicted.x - sphere->position.x;
                relative.y = predicted.y - sphere->position.y;
                relative.z = predicted.z - sphere->position.z;
                quadratic = SHEN_FMA(ray.z, ray.z, SHEN_FMA(ray.y, ray.y, ray.x * ray.x));
                linear = SHEN_FMA(ray.z, relative.z, SHEN_FMA(ray.y, relative.y, ray.x * relative.x)) * 2.0f;
                relativeSquared = SHEN_FMA(relative.z, relative.z, SHEN_FMA(relative.y, relative.y, relative.x * relative.x));
                discriminant = linear * linear - (4.0f * quadratic) * (relativeSquared - radiusSquared);
                if (discriminant >= 0.0f) {
                    const float root = SHEN_SQRT(discriminant);
                    float distance = (root - linear) / (2.0f * quadratic);
                    if (distance < 0.0f)
                        distance = (-linear - root) / (2.0f * quadratic);
                    predicted.x = SHEN_FMA(distance, ray.x, predicted.x);
                    predicted.y = SHEN_FMA(distance, ray.y, predicted.y);
                    predicted.z = SHEN_FMA(distance, ray.z, predicted.z);
                }
                predicted = CLMD_ConstrainDistance(&predicted, above, node->above.restLength);
            }
            node->current->position = predicted;
            if (row >= 2 && !node->groundContact) {
                const Vector3 *twiceAbove = &(chain->current[ClothChain_Node(chain, row - 2, column)->vertexIndex].position);
                Vector3 midpoint;
                midpoint = Midpoint(twiceAbove, &predicted);
                node->above.current->position = Midpoint(&midpoint, above);
            }
        }
        if (closed) {
            float length = 0.0f;
            {
                int16_t column;
                for (column = 0; column < ClothChain_ColumnCount(chain, row); ++column) {
                    const ClothSimulationNode *node = ClothChain_Node(chain, row, column);
                    length += SHEN_SQRT(DistanceSquared(&node->current->position, &node->right.current->position));
                }
            }
            length /= ClothChain_ColumnCount(chain, row);
            if (length > work->maximumRowLength * 2.0f)
                length = work->maximumRowLength * 2.0f;
            chain->rowRestLengths[row] = length;
            for (column = 0; column < ClothChain_ColumnCount(chain, row); ++column) {
                Vector3 left;
                Vector3 right;
                float leftLength;
                ClothSimulationNode *node = ClothChain_Node(chain, row, column);
#if SHENMUE_IS_S1
                if (node->groundContact)
                    continue;
                leftLength = work->mode ? node->left.restLength :
                    preset->inertiaMode == 3        ? node->left.restLength * 0.29999998f :
                                                      chain->rowRestLengths[row];
#else
                leftLength = work->mode ? node->left.restLength : chain->rowRestLengths[row];
#endif
                left = CLMD_ConstrainDistance(&node->current->position, &node->left.current->position, leftLength);
                right = CLMD_ConstrainDistance(&node->current->position, &node->right.current->position, work->mode ? node->right.restLength : leftLength);
                node->current->position.x = (left.x + right.x) * 0.5f;
                node->current->position.y = (left.y + right.y) * 0.5f;
                node->current->position.z = (left.z + right.z) * 0.5f;
            }
        } else {
            int16_t column;
            for (column = chain->pivotColumns[row] - 1; column >= 0; --column) {
                ClothSimulationNode *node = ClothChain_Node(chain, row, column);
                if (node->right.vertexIndex != -1 && (node->pinFlags & 0xf0U) != 0x10U)
                    node->current->position = CLMD_ConstrainDistance(&node->current->position, &node->right.current->position, node->right.restLength);
            }
            for (column = chain->pivotColumns[row] + 1; column < ClothChain_ColumnCount(chain, row); ++column) {
                ClothSimulationNode *node = ClothChain_Node(chain, row, column);
                if (node->left.vertexIndex != -1 && (node->pinFlags & 0xf0U) != 0x10U)
                    node->current->position = CLMD_ConstrainDistance(&node->current->position, &node->left.current->position, node->left.restLength);
            }
        }
    }
    if (work->mode == 4) {
        for (row = 1; row < chain->rows; ++row) {
            uint8_t sweep;
            for (sweep = 0; sweep < 2; ++sweep) {
                uint32_t step;
                uint8_t column = sweep ? 13 : 15;
                for (step = 0; step < ((uint32_t)(ClothChain_ColumnCount(chain, row) >> 1)); ++step) {
                    ClothVertex *vertex = ClothChain_Node(chain, row, column)->current;
#if SHENMUE_IS_S1
                    const float wave = sin_fixed16(((int16_t)(g_clothWavePhase - step * 0x40a0U)));
                    const float x = ((vertex->normal.x - vertex->position.x) * g_clothWaveAmplitude) * wave;
                    const float y = ((vertex->normal.y - vertex->position.y) * (g_clothWaveAmplitude * 0.5f)) * wave;
                    const float z = ((vertex->normal.z - vertex->position.z) * g_clothWaveAmplitude) * wave;
                    vertex->position.x = SHEN_FMA(kClothMode4ColumnEnvelope[column], x * kClothMode4RowEnvelope[row], vertex->position.x);
                    vertex->position.y = SHEN_FMA(kClothMode4ColumnEnvelope[column], y * kClothMode4RowEnvelope[row], vertex->position.y);
                    vertex->position.z = SHEN_FMA(kClothMode4ColumnEnvelope[column], z * kClothMode4RowEnvelope[row], vertex->position.z);
#else
                    const float x = ((vertex->normal.x - vertex->position.x) * 0.06f) * sin_fixed16(((int16_t)(g_clothWavePhase - step * 0x29b0U)));
                    const float z = ((vertex->normal.z - vertex->position.z) * 0.06f) * sin_fixed16(((int16_t)(g_clothWavePhase - step * 0x29b0U)));
                    vertex->position.x = SHEN_FMA(kClothMode4ColumnEnvelope[column], x * kClothMode4RowEnvelope[row], vertex->position.x);
                    vertex->position.z = SHEN_FMA(kClothMode4ColumnEnvelope[column], z * kClothMode4RowEnvelope[row], vertex->position.z);
#endif
                    if (sweep)
                        --column;
                    else if (++column >= ClothChain_ColumnCount(chain, row))
                        column = 0;
                }
            }
        }
    }
#if SHENMUE_IS_S1
    else if (work->mode == 7 || work->mode == 9) {
        for (row = 1; row < chain->rows; ++row) {
            uint8_t column;
            float rowScale;
            if (work->mode == 9) {
                rowScale = kClothMode9RowEnvelope[row];
                if (chain->nodeKind == -71)
                    rowScale *= 0.29999998f;
            }
            for (column = 0; column < chain->columns; ++column) {
                ClothVertex *vertex = ClothChain_Node(chain, row, column)->current;
                const float wave = sin_fixed16(((int16_t)(g_clothWavePhase - ((uint32_t)(column)) * 0x40a0U)));
                const float scale = work->mode == 7 ? kClothMode7WindProfile[row][column] : rowScale;
                const float x = ((vertex->normal.x - vertex->position.x) * g_clothWaveAmplitude) * wave;
                const float z = ((vertex->normal.z - vertex->position.z) * g_clothWaveAmplitude) * wave;
                vertex->position.x = SHEN_FMA(scale, x, vertex->position.x);
                vertex->position.z = SHEN_FMA(scale, z, vertex->position.z);
            }
        }
    }
#endif
    chain->flags &= ~0x40U;
    for (row = 1; row < chain->rows; ++row) {
        uint8_t column;
        for (column = 0; column < ClothChain_ColumnCount(chain, row); ++column) {
            ClothSimulationNode *node = ClothChain_Node(chain, row, column);
            if (!(work->flags & 8U)) {
                const float height = MapProbe_UpdateIntersectionStateAtPoint(&node->current->position);
                const float y = chain->nodeKind == -70 ? height - 0.02f : height + 0.02f;
                if (node->current->position.y < y) {
                    node->current->position.y = y;
                    node->groundContact = 1;
                }
#if SHENMUE_IS_DEMO
            } else {
                node->groundContact = 0;
#endif
            }
        }
    }
}

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
const float kClothMode7WindProfile[4][10] = {
    {0.00000000f, 0.00000000f, 0.00000000f, 0.00000000f, 0.00000000f, 0.00000000f, 0.00000000f, 0.00000000f, 0.00000000f, 0.00000000f},
    {0.29999998f, 0.099999994f, 0.00000000f, 0.00000000f, 0.00000000f, 0.00000000f, 0.00000000f, 0.19999999f, 0.29999998f, 0.5f},
    {0.59999996f, 0.39999998f, 0.00000000f, 0.00000000f, 0.00000000f, 0.00000000f, 0.00000000f, 0.39999998f, 0.59999996f, 0.79999995f},
    {0.79999995f, 0.5f, 0.099999994f, 0.00000000f, 0.00000000f, 0.00000000f, 0.099999994f, 0.5f, 0.79999995f, 1.00000000f}};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
const float kClothMode9RowEnvelope[6] = {0.00000000f, 0.19999999f, 0.39999998f, 0.79999995f, 0.9f, 1.00000000f};
#endif
