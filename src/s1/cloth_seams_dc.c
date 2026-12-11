#include "shenmue_dc.h"
#include "s1/cloth_model_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/task/came_dc.h"
#include <mathf.h>
#include "common/math_dc.h"

#if SHENMUE_IS_S1
typedef struct {
    float position[3];
    float normal[3];
} ClothVertexComponents;

void CLMD_JoinSeams(Mt5Object *firstModel, Mt5Object *secondModel) {
    float normal[3];
    Matrix4x4 current;
    Matrix4x4 view;
    uint8_t row;
    ClothChain *const first = ((ClothChain *)(firstModel->attachment));
    ClothChain *const second = ((ClothChain *)(secondModel->attachment));
    if (!first || !second)
        return;
    for (row = 1; row < first->rows; ++row) {
        uint8_t column;
        for (column = 0; column < first->columns; ++column) {
            uint8_t otherRow;
            ClothSimulationNode *node = &(first->nodes[((uint32_t)(row)) * first->columns + column]);
            if ((node->pinFlags & 0xf0U) != 0x20U)
                continue;
            for (otherRow = 1; otherRow < second->rows; ++otherRow) {
                uint8_t otherColumn;
                for (otherColumn = 0; otherColumn < second->columns; ++otherColumn) {
                    ClothVertexComponents *left;
                    ClothVertexComponents *right;
                    ClothSimulationNode *other = &(second->nodes[((uint32_t)(otherRow)) * second->columns + otherColumn]);
                    if (node->pinFlags != other->pinFlags)
                        continue;
                    left = ((ClothVertexComponents *)(node->current));
                    right = ((ClothVertexComponents *)(other->current));
                    left->position[0] = SHEN_FMA(0.5f, right->position[0] - left->position[0], left->position[0]);
                    left->position[1] = SHEN_FMA(0.5f, right->position[1] - left->position[1], left->position[1]);
                    left->position[2] = SHEN_FMA(0.5f, right->position[2] - left->position[2], left->position[2]);
                    right->position[0] = left->position[0];
                    right->position[1] = left->position[1];
                    right->position[2] = left->position[2];
                    normal[0] = SHEN_FMA(0.5f, right->normal[0] - left->normal[0], left->normal[0]);
                    normal[1] = SHEN_FMA(0.5f, right->normal[1] - left->normal[1], left->normal[1]);
                    normal[2] = SHEN_FMA(0.5f, right->normal[2] - left->normal[2], left->normal[2]);
                    {
                        const float magnitude = CalculateDistanceBetweenPoints(((Vector3 *)(normal)), ((Vector3 *)(left->position)));
                        if (!(SHEN_FABS(magnitude) < 1.1920929e-07f)) {
                            const float scale = 1.0f / magnitude;
                            left->normal[0] = SHEN_FMA(scale, normal[0] - left->position[0], left->position[0]);
                            left->normal[1] = SHEN_FMA(scale, normal[1] - left->position[1], left->position[1]);
                            left->normal[2] = SHEN_FMA(scale, normal[2] - left->position[2], left->position[2]);
                        } else {
                            left->normal[0] = left->position[0];
                            left->normal[1] = left->position[1];
                            left->normal[2] = left->position[2];
                        }
                    }
                    right->normal[0] = left->normal[0];
                    right->normal[1] = left->normal[1];
                    right->normal[2] = left->normal[2];
                    if (first->renderLink) {
                        ClothVertexComponents *target = ((ClothVertexComponents *)(&(
                            first->renderLink->current[((int8_t)(first->renderLink->links[((uint32_t)(row)) * first->columns + column].vertexIndex))])));
                        target->position[0] = right->position[0];
                        target->position[1] = right->position[1];
                        target->position[2] = right->position[2];
                        target->normal[0] = -(right->normal[0] * 1.0f);
                        target->normal[1] = -(right->normal[1] * 1.0f);
                        target->normal[2] = -(right->normal[2] * 1.0f);
                    }
                    if (second->renderLink) {
                        ClothVertexComponents *target = ((ClothVertexComponents *)(&(second->renderLink
                                ->current[((int8_t)(second->renderLink->links[((uint32_t)(otherRow)) * second->columns + otherColumn].vertexIndex))])));
                        target->position[0] = right->position[0];
                        target->position[1] = right->position[1];
                        target->position[2] = right->position[2];
                        target->normal[0] = -(right->normal[0] * 1.0f);
                        target->normal[1] = -(right->normal[1] * 1.0f);
                        target->normal[2] = -(right->normal[2] * 1.0f);
                    }
                    GetMatrix(&current);
                    CAME_CopyViewMatrix(&view);
                    Matrix4x4_Push(nullptr);
                    LoadMatrix(&view);
                    njInvertMatrix(nullptr);
                    Matrix4x4_Multiply(&current);
                    Matrix4x4_TransformPoint(((Vector3 *)(right->position)), ((Vector3 *)(normal)));
                    Matrix4x4_Pop(1);
                    {
                        ClothVertexComponents *previous = ((ClothVertexComponents *)(&(second->previous[other->vertexIndex])));
                        previous->position[0] = normal[0];
                        previous->position[1] = normal[1];
                        previous->position[2] = normal[2];
                    }
                }
            }
        }
    }
}
#else
void CLMD_JoinSeams(Mt5Object *firstModel, Mt5Object *secondModel) {
    uint8_t row;
    ClothChain *const first = ((ClothChain *)(firstModel->attachment));
    ClothChain *const second = ((ClothChain *)(secondModel->attachment));
    if (!first || !second)
        return;
    for (row = 1; row < first->rows; ++row) {
        uint8_t column;
#if SHENMUE_IS_S1
        for (column = 0; column < first->columns; ++column) {
            uint8_t otherRow;
            ClothSimulationNode *node = &(first->nodes[((uint32_t)(row)) * first->columns + column]);
#else
        for (column = 0; column < first->columns[row]; ++column) {
            ClothSimulationNode *node = &(first->nodes[row][column]);
            uint8_t otherRow;
#endif
            if ((node->pinFlags & 0xf0U) != 0x20U)
                continue;
            for (otherRow = 1; otherRow < second->rows; ++otherRow) {
                uint8_t otherColumn;
#if SHENMUE_IS_S1
                for (otherColumn = 0; otherColumn < second->columns; ++otherColumn) {
                    ClothVertex *left;
                    ClothVertex *right;
                    Vector3 normal;
                    Matrix4x4 current;
                    Matrix4x4 view;
                    Vector3 position;
                    ClothSimulationNode *other = &(second->nodes[((uint32_t)(otherRow)) * second->columns + otherColumn]);
#else
                for (otherColumn = 0; otherColumn < second->columns[otherRow]; ++otherColumn) {
                    ClothSimulationNode *other = &(second->nodes[otherRow][otherColumn]);
                    ClothVertex *left;
                    ClothVertex *right;
                    Vector3 normal;
                    Matrix4x4 current;
                    Matrix4x4 view;
                    Vector3 position;
#endif
                    if (node->pinFlags != other->pinFlags)
                        continue;
                    left = &(*node->current);
                    right = &(*other->current);
                    left->position.x = SHEN_FMA(0.5f, right->position.x - left->position.x, left->position.x);
                    left->position.y = SHEN_FMA(0.5f, right->position.y - left->position.y, left->position.y);
                    left->position.z = SHEN_FMA(0.5f, right->position.z - left->position.z, left->position.z);
                    right->position = left->position;
                    normal.x = SHEN_FMA(0.5f, right->normal.x - left->normal.x, left->normal.x);
                    normal.y = SHEN_FMA(0.5f, right->normal.y - left->normal.y, left->normal.y);
                    normal.z = SHEN_FMA(0.5f, right->normal.z - left->normal.z, left->normal.z);
#if SHENMUE_IS_S1
                    {
                        const float magnitude = CalculateDistanceBetweenPoints(&normal, &(left->position));
                        if (SHEN_FABS(magnitude) < 1.1920929e-07f) {
                            left->normal = left->position;
                        } else {
                            const float scale = 1.0f / magnitude;
                            left->normal.x = SHEN_FMA(scale, normal.x - left->position.x, left->position.x);
                            left->normal.y = SHEN_FMA(scale, normal.y - left->position.y, left->position.y);
                            left->normal.z = SHEN_FMA(scale, normal.z - left->position.z, left->position.z);
                        }
                    }
#else
                    {
Vector3 difference;
                    float scale;
                    difference.x = left->position.x - normal.x;
                    difference.y = left->position.y - normal.y;
                    difference.z = left->position.z - normal.z;
                    scale = 1.0f / Vector3_CalcMagnitude(&difference);
                    left->normal.x = SHEN_FMA(scale, normal.x - left->position.x, left->position.x);
                    left->normal.y = SHEN_FMA(scale, normal.y - left->position.y, left->position.y);
                    left->normal.z = SHEN_FMA(scale, normal.z - left->position.z, left->position.z);
#endif
                    right->normal = left->normal;
                    if (first->renderLink) {
#if SHENMUE_IS_S1
                        ClothVertex *target =
                            &(first->renderLink->current[((int8_t)(first->renderLink->links[((uint32_t)(row)) * first->columns + column].vertexIndex))]);
#else
                        ClothVertex *target = &(first->renderLink->current[((int8_t)(first->renderLink->links[row][column].vertexIndex))]);
#endif
                        target->position = right->position;
                        target->normal.x = -(right->normal.x * 1.0f);
                        target->normal.y = -(right->normal.y * 1.0f);
                        target->normal.z = -(right->normal.z * 1.0f);
                    }
                    if (second->renderLink) {
#if SHENMUE_IS_S1
                        ClothVertex *target = &(second->renderLink
                                ->current[((int8_t)(second->renderLink->links[((uint32_t)(otherRow)) * second->columns + otherColumn].vertexIndex))]);
#else
                        ClothVertex *target = &(second->renderLink->current[((int8_t)(second->renderLink->links[otherRow][otherColumn].vertexIndex))]);
#endif
                        target->position = right->position;
                        target->normal.x = -(right->normal.x * 1.0f);
                        target->normal.y = -(right->normal.y * 1.0f);
                        target->normal.z = -(right->normal.z * 1.0f);
                    }
                    GetMatrix(&current);
                    CAME_CopyViewMatrix(&view);
                    Matrix4x4_Push(nullptr);
                    LoadMatrix(&view);
                    njInvertMatrix(nullptr);
                    Matrix4x4_Multiply(&current);
                    njCalcPoint(nullptr, &right->position, &position);
                    Matrix4x4_Pop(1);
                    second->previous[other->vertexIndex].position = position;
                
#if SHENMUE_IS_S1
#else
}
#endif
}
            }
        }
    }
}

#endif

#endif
