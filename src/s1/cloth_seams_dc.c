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
    Vector3 normal;
    Matrix4x4 current;
    Matrix4x4 view;
    uint8_t row;
    ClothChain *first = (ClothChain *)firstModel->attachment;
    ClothChain *second;
    if (!first)
        return;
    second = (ClothChain *)secondModel->attachment;
    if (!second)
        return;
    for (row = 1; row < first->rows; ++row) {
        uint8_t column;
        for (column = 0; column < first->columns; ++column) {
            uint8_t otherRow;
            ClothSimulationNode *node = &first->nodes[first->columns * row + column];
            if ((node->pinFlags & 0xf0U) != 0x20U)
                continue;
            for (otherRow = 1; otherRow < second->rows; ++otherRow) {
                uint8_t otherColumn;
                for (otherColumn = 0; otherColumn < second->columns; ++otherColumn) {
                    ClothVertexComponents *left;
                    ClothVertexComponents *right;
                    float *leftPositionY, *leftPositionZ;
                    float *rightPositionY, *rightPositionZ;
                    float *leftNormalX, *leftNormalY, *leftNormalZ;
#if defined(SHENMUE_S1_SHC)
                    ClothSimulationNode *other = &second->nodes[second->columns * otherRow] + otherColumn;
                    if (other->pinFlags != node->pinFlags)
#else
                    ClothSimulationNode *other = &second->nodes[second->columns * otherRow + otherColumn];
                    if (node->pinFlags != other->pinFlags)
#endif
                        continue;
                    left = (ClothVertexComponents *)node->current;
                    right = (ClothVertexComponents *)other->current;
                    left->position[0] = SHEN_FMA(0.5f, right->position[0] - left->position[0], left->position[0]);
                    leftPositionY = &left->position[1];
                    rightPositionY = &right->position[1];
                    *leftPositionY = SHEN_FMA(0.5f, *rightPositionY - *leftPositionY, *leftPositionY);
                    leftPositionZ = &left->position[2];
                    rightPositionZ = &right->position[2];
                    *leftPositionZ = SHEN_FMA(0.5f, *rightPositionZ - *leftPositionZ, *leftPositionZ);
                    right->position[0] = left->position[0];
                    *rightPositionY = *leftPositionY;
                    *rightPositionZ = *leftPositionZ;
                    leftNormalX = &left->normal[0];
                    leftNormalY = &left->normal[1];
                    leftNormalZ = &left->normal[2];
                    normal.x = SHEN_FMA(0.5f, right->normal[0] - *leftNormalX, *leftNormalX);
                    normal.y = SHEN_FMA(0.5f, right->normal[1] - *leftNormalY, *leftNormalY);
                    normal.z = SHEN_FMA(0.5f, right->normal[2] - *leftNormalZ, *leftNormalZ);
                    {
                        const float magnitude = CalculateDistanceBetweenPoints(&normal, (Vector3 *)left->position);
                        if (!(SHEN_FABS(magnitude) < 1.1920929e-07f)) {
                            const float scale = 1.0f / magnitude;
                            *leftNormalX = SHEN_FMA(scale, normal.x - left->position[0], left->position[0]);
                            *leftNormalY = SHEN_FMA(scale, normal.y - *leftPositionY, *leftPositionY);
                            *leftNormalZ = SHEN_FMA(scale, normal.z - *leftPositionZ, *leftPositionZ);
                        } else {
                            *leftNormalX = left->position[0];
                            *leftNormalY = *leftPositionY;
                            *leftNormalZ = *leftPositionZ;
                        }
                    }
                    right->normal[0] = *leftNormalX;
                    right->normal[1] = *leftNormalY;
                    right->normal[2] = *leftNormalZ;
                    if (first->renderLink) {
                        ClothVertexComponents *target = (ClothVertexComponents *)&first->renderLink
                            ->current[(int8_t)first->renderLink->links[first->columns * row + column].vertexIndex];
                        target->position[0] = right->position[0];
                        target->position[1] = *rightPositionY;
                        target->position[2] = *rightPositionZ;
                        target->normal[0] = -(right->normal[0] * 1.0f);
                        target->normal[1] = -(right->normal[1] * 1.0f);
                        target->normal[2] = -(right->normal[2] * 1.0f);
                    }
                    if (second->renderLink) {
                        ClothVertexComponents *target = (ClothVertexComponents *)&second->renderLink
                            ->current[(int8_t)second->renderLink->links[second->columns * otherRow + otherColumn].vertexIndex];
                        target->position[0] = right->position[0];
                        target->position[1] = *rightPositionY;
                        target->position[2] = *rightPositionZ;
                        target->normal[0] = -(right->normal[0] * 1.0f);
                        target->normal[1] = -(right->normal[1] * 1.0f);
                        target->normal[2] = -(right->normal[2] * 1.0f);
                    }
                    GetMatrix(&current);
                    CAME_CopyViewMatrix(&view);
                    Matrix4x4_Push(nullptr);
                    LoadMatrix(&view);
                    Matrix4x4_Invert(nullptr);
                    Matrix4x4_Multiply(&current);
                    Matrix4x4_TransformPoint((Vector3 *)right->position, &normal);
                    Matrix4x4_Pop(1);
                    {
                        ClothVertexComponents *previous = (ClothVertexComponents *)&second->previous[other->vertexIndex];
                        previous->position[0] = normal.x;
                        previous->position[1] = normal.y;
                        previous->position[2] = normal.z;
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
                    Matrix4x4_Invert(nullptr);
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

#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
#include "s1/task/char_image_dc.h"
#include "s1/task/pack_base_dc.h"
#include "s1/mt5_types_dc.h"

float CLMD_CalculateWindGust(uint32_t phase) {
    return SinFixed((int32_t)(phase * 22U)) * 0.3f + SinFixed((int32_t)(phase * 31U)) * 0.37f +
        SinFixed((int32_t)(phase * 103U)) * 0.15f + SinFixed((int32_t)(phase * 147U)) * 0.18f;
}

Matrix4x4 *IMGM_SetSelectedModelTransform(Character *character, Matrix4x4 *transform) {
    PackModel *model = IMGM_GetSelectedModel(character);
    if (model) {
        Mt5Object *object = (Mt5Object *)model->model;
        if (object) {
            Matrix4x4 *previous = object->transform;
            object->transform = transform;
            return previous;
        }
    }
    return nullptr;
}
#endif

#endif
