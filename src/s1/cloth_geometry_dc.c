#include "shenmue_dc.h"

#include "s1/cloth_model_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/task/came_dc.h"
#include <mathf.h>

#if SHENMUE_IS_S1
void CLMD_UpdateNormals(ClothChain *chain) {
    uint8_t row;
    for (row = 1; row < chain->rows; ++row) {
        uint8_t column;
        for (column = 0; column < chain->columns; ++column) {
            ClothSimulationNode *node = &(chain->nodes[row * chain->columns + column]);
            const ClothVertex *side;
            uint8_t right;
            ClothVertex *current;
            const ClothVertex *above;
            Vector3 normal;
            float *cp;
            const float *sp;
            const float *ap;
            if (node->left.vertexIndex == -1) {
                side = node->right.current;
                right = 1;
            } else {
                side = node->left.current;
                right = 0;
            }
            current = node->current;
            above = node->above.current;
            cp = (float *)current;
            sp = (const float *)side;
            ap = (const float *)above;
            normal.x = (cp[1] - sp[1]) * (ap[2] - cp[2]) -
                (cp[2] - sp[2]) * (ap[1] - cp[1]);
            normal.y = (cp[2] - sp[2]) * (ap[0] - cp[0]) -
                (cp[0] - sp[0]) * (ap[2] - cp[2]);
            normal.z = (cp[0] - sp[0]) * (ap[1] - cp[1]) -
                (cp[1] - sp[1]) * (ap[0] - cp[0]);
            if (right) {
                normal.x *= -1.0f;
                normal.y *= -1.0f;
                normal.z *= -1.0f;
            }
            if (SHEN_FMA(above->normal.z - ap[2], normal.z,
                    SHEN_FMA(above->normal.x - ap[0], normal.x, (above->normal.y - ap[1]) * normal.y)) < 0.0f) {
                normal.x *= -1.0f;
                normal.y *= -1.0f;
                normal.z *= -1.0f;
            }
            {
            const float inverse = 1.0f / Vector3_CalcMagnitude(&normal);
            Vector3 *np = &current->normal;
            np->x = SHEN_FMA(inverse, normal.x, cp[0]);
            np->y = SHEN_FMA(inverse, normal.y, cp[1]);
            np->z = SHEN_FMA(inverse, normal.z, cp[2]);
            }
        }
    }
}
#else
void CLMD_UpdateNormals(ClothChain *chain) {
    uint8_t row;
    for (row = 1; row < chain->rows; ++row) {
        {
        uint8_t column = 0;
        for (; column < chain->columns[row]; ++column) {
            ClothSimulationNode *node = &(chain->nodes[row][column]);
            const bool right = node->left.vertexIndex == -1;
            const Vector3 *side = &((right ? node->right.current : node->left.current)->position);
            ClothVertex *current = &(*node->current);
            const ClothVertex *above = &(*node->above.current);
            Vector3 normal;
            normal.x = (current->position.y - side->y) * (above->position.z - current->position.z) -
                (current->position.z - side->z) * (above->position.y - current->position.y);
            normal.y = (current->position.z - side->z) * (above->position.x - current->position.x) -
                (current->position.x - side->x) * (above->position.z - current->position.z);
            normal.z = (current->position.x - side->x) * (above->position.y - current->position.y) -
                (current->position.y - side->y) * (above->position.x - current->position.x);
            if (right) {
                normal.x = -normal.x;
                normal.y = -normal.y;
                normal.z = -normal.z;
            }
            {
            const float dot = SHEN_FMA(above->normal.z - above->position.z, normal.z,
                SHEN_FMA(above->normal.x - above->position.x, normal.x, (above->normal.y - above->position.y) * normal.y));
            if (dot < 0.0f) {
                normal.x = -normal.x;
                normal.y = -normal.y;
                normal.z = -normal.z;
            }
            {
            const float inverse = 1.0f / VECTOR3_MAGNITUDE(normal);
            current->normal.x = SHEN_FMA(inverse, normal.x, current->position.x);
            current->normal.y = SHEN_FMA(inverse, normal.y, current->position.y);
            current->normal.z = SHEN_FMA(inverse, normal.z, current->position.z);
        }
        }
        }
        }
    }
}
#endif

static void TransformVertices(ClothVertex *vertices, int32_t count) {
    int32_t index;
    for (index = 0; index < count; ++index) {
        Vector3 position;
        njCalcPoint(nullptr, &vertices[index].position, &position);
        vertices[index].position = position;
        njCalcPoint(nullptr, &vertices[index].normal, &position);
        vertices[index].normal = position;
    }
}

void CLMD_TransformBindVertices(ClothVertex *vertices, int32_t count) {
    Matrix4x4_Push(nullptr);
    LoadMatrix(&kClothBindTransform);
    TransformVertices(vertices, count);
    MATRIX_CALL(Pop)(1);
}

void CLMD_TransformWorldVertices(ClothVertex *vertices, int32_t count) {
    Matrix4x4 current;
    Matrix4x4 view;
    GetMatrix(&current);
    CAME_CopyViewMatrix(&view);
    Matrix4x4_Push(nullptr);
    LoadMatrix(&view);
    njInvertMatrix(nullptr);
    MATRIX_CALL(Multiply)(&current);
    TransformVertices(vertices, count);
    MATRIX_CALL(Pop)(1);
}

void CLMD_TransformLocalVertices(ClothVertex *vertices, int32_t count) {
    Matrix4x4 view;
    Matrix4x4_Push(nullptr);

    CAME_CopyViewMatrix(&view);
    njInvertMatrix(nullptr);
    MATRIX_CALL(Multiply)(&view);
    TransformVertices(vertices, count);
    MATRIX_CALL(Pop)(1);
}

#if SHENMUE_IS_S1
void CLMD_InitializeRenderLink(ClothChain *chain) {
    uint8_t row;
    uint8_t column;
    uint8_t candidate;
    const Vector3 *source;
    uint8_t selected;
    ClothVertex *point;
    ClothVertex *vertex;
    float nearest;
    float distance;
    if (!chain->renderLink)
        return;
    {
        ClothRenderLink *const link = chain->renderLink;
        CLMD_TransformBindVertices(link->current, link->vertexCount);
    }
    for (row = 0; row < chain->rows; ++row) {
        for (column = 0; column < chain->columns; ++column) {
            source = &(chain->nodes[row * chain->columns + column].current->position);
            point = chain->renderLink->current;
            nearest = 10000.0f;
            for (candidate = 0; candidate < ((uint8_t)(chain->vertexCount)); ++candidate, ++point) {
                distance = CalculateDistanceSquaredBetweenPoints(source, &(point->position));
                if (distance < nearest) {
                    vertex = point;
                    nearest = distance;
                    selected = candidate;
                }
            }
            chain->renderLink->links[row * chain->columns + column].vertexIndex = selected;
            chain->renderLink->links[row * chain->columns + column].vertex = vertex;
        }
    }
}
#else
void CLMD_InitializeRenderLink(ClothChain *chain) {
    uint8_t row;
    ClothRenderLink *const link = chain->renderLink;
    if (!link)
        return;
    CLMD_TransformBindVertices(link->current, link->vertexCount);
    for (row = 0; row < chain->rows; ++row) {
        {
        uint8_t column = 0;
        for (; column < chain->columns[row]; ++column) {
            const Vector3 *source = &(chain->nodes[row][column].current->position);
            float nearest = 10000.0f;
            uint8_t selected;
            ClothVertex *vertex;
            {
            uint8_t candidate = 0;
            for (; candidate < ((uint8_t)(chain->vertexCount)); ++candidate) {
                const Vector3 *point = &(link->current[candidate].position);
                const float x = source->x - point->x;
                const float y = source->y - point->y;
                const float z = source->z - point->z;
                const float distance = SHEN_FMA(z, z, SHEN_FMA(x, x, y * y));
                if (distance < nearest) {
                    nearest = distance;
                    selected = candidate;
                    vertex = link->current + candidate;
                }
            }
            }
            {
            ClothRenderVertexLink *target = &(link->links[row][column]);
            target->vertexIndex = selected;
            target->vertex = vertex;
        }
        }
        }
    }
}
#endif

#if SHENMUE_IS_S1
void CLMD_UpdateRenderLink(ClothChain *chain) {
    uint8_t row;
    if (!chain->renderLink)
        return;
    for (row = 0; row < chain->rows; ++row) {
        uint8_t column;
        for (column = 0; column < chain->columns; ++column) {
            ClothVertex *target = chain->renderLink->links[row * chain->columns + column].vertex;
            const ClothVertex *source = chain->nodes[row * chain->columns + column].current;
            target->position.x = source->position.x;
            target->position.y = source->position.y;
            target->position.z = source->position.z;
            target->normal.x = -(source->normal.x * 1.0f);
            target->normal.y = -(source->normal.y * 1.0f);
            target->normal.z = -(source->normal.z * 1.0f);
        }
    }
}
#else
void CLMD_UpdateRenderLink(ClothChain *chain) {
    uint8_t row;
    ClothRenderLink *const link = chain->renderLink;
    if (!link)
        return;
    for (row = 0; row < chain->rows; ++row) {
        {
        uint8_t column = 0;
        for (; column < chain->columns[row]; ++column) {
            const ClothVertex *source = &(*chain->nodes[row][column].current);
            ClothVertex *target = &(*link->links[row][column].vertex);
            target->position = source->position;
            target->normal.x = -(source->normal.x * 1.0f);
            target->normal.y = -(source->normal.y * 1.0f);
            target->normal.z = -(source->normal.z * 1.0f);
        }
        }
    }
}
#endif

#endif
