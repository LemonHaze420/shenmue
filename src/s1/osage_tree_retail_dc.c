#include "shenmue_dc.h"

#include "s1/osage_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/task/paus_dc.h"
#include <mathf.h>

void OSAG_UpdateNodeTree(Mt5Object *model) {
    {
        Matrix4x4_Push(nullptr);
        {
        OsageSegment *const segment = ((OsageSegment *)(model->attachment));
        if (segment && segment->tag == COMPONENT_OSAG) {
            OsageWork *const work = segment->owner;
            if (segment->nodeKind < 0) {
                int16_t reference;
                int32_t offset;
                segment->nodeKind = model->kind;
                reference = 1;
                offset = 0;
                switch (segment->nodeKind) {
                case 120:
                    reference = 0;
                    offset = 0x8000;
                    break;
                case 121:
                case 124:
                case 126:
                    reference = 0;
                    break;
                case 122:
                    reference = 2;
                    offset = 0x8000;
                    break;
                case 123:
                case 125:
                    offset = 0x8000;
                    break;
                case 127:
                case 128:
                case 130:
                    reference = 2;
                    break;
                }
                OSAG_SetBaseRotation(segment, reference, offset);
                OSAG_UpdateLocalEndpoint(segment, model);
                segment->previousEndpoint = segment->localEndpoint;
                segment->rotation = model->rotation;
                OSAG_ApplyEulerTransform(model, segment);
                Matrix4x4_Push(nullptr);
                {
                const Mt5Object *const endpoint = model->child ? model->child : model;
                MATRIX_CALL(preTranslate)(endpoint->position.x, endpoint->position.y, endpoint->position.z);
                GetTranslation(&segment->worldEndpoint);
                MATRIX_CALL(Pop)(1);
            }
            } else if (PAUS_GetMenuPauseState()) {
                model->transform = &segment->transform;
            } else {
                segment->updateFlags = ((uint8_t)(((segment->updateFlags & 7U) << 1U) | (segment->updateFlags & 0xf0U)));
                g_osageRandomX = SHEN_FMA(5.0f, RandomFloat(), -2.5f);
                g_osageRandomZ = SHEN_FMA(5.0f, RandomFloat(), -2.5f);
                model->transform = nullptr;
                switch (segment->nodeKind) {
                case 120:
                    if (work->distanceLimit > g_osageCameraDistanceSquared)
                        OSAG_UpdateHair(segment, model);
                    break;
                case 121:
                    if (4.0f > g_osageCameraDistanceSquared)
                        OSAG_UpdatePendant(segment, model);
                    break;
                case 122:
                    if (4.0f > g_osageCameraDistanceSquared)
                        OSAG_UpdateBodyChain(segment, model);
                    break;
                case 123:
                    if (36.0f > g_osageCameraDistanceSquared)
                        OSAG_UpdateAccessory(segment, model);
                    break;
                case 124:
                    if (4.0f > g_osageCameraDistanceSquared)
                        OSAG_UpdateNode124(segment, model);
                    break;
                case 125:
                    if (4.0f > g_osageCameraDistanceSquared)
                        OSAG_UpdateNode125(segment, model);
                    break;
                case 126:
                    if (4.0f > g_osageCameraDistanceSquared)
                        OSAG_UpdateNode126(segment, model);
                    break;
                case 127:
                    if (4.0f > g_osageCameraDistanceSquared)
                        OSAG_UpdateNode127(segment, model);
                    break;
                case 128:
                    if (4.0f > g_osageCameraDistanceSquared)
                        OSAG_UpdateNode128(segment, model);
                    break;
                case 129:
                    if (36.0f > g_osageCameraDistanceSquared)
                        OSAG_UpdateNode129(segment, model);
                    break;
                case 130:
                    if (36.0f > g_osageCameraDistanceSquared)
                        OSAG_UpdateNode130(segment, model);
                    break;
                case 131:
                    if (4.0f > g_osageCameraDistanceSquared)
                        OSAG_UpdateNode131(segment, model);
                    break;
                case 141:
                    if (4.0f > g_osageCameraDistanceSquared)
                        OSAG_UpdateNode141(segment, model);
                    break;
                }
                if (model->transform) {
                    if (segment->updateFlags & 0xf0U)
                        segment->updateFlags = ((uint8_t)(((segment->updateFlags + 0x10U) & 0xf0U) | (segment->updateFlags & 0xfU)));
                } else {
                    segment->updateFlags |= 0x80U;
                    OSAG_ResetSegment(segment, model);
                }
            }
        }
        if (model->transform) {
            LoadMatrix(model->transform);
        } else {
            MATRIX_CALL(preTranslate)(model->position.x, model->position.y, model->position.z);
            if (model->rotation.z)
                MATRIX_CALL(RotateAroundZ_Wrapper)(model->rotation.z);
            if (model->rotation.y)
                MATRIX_CALL(RotateAroundY_Wrapper)(model->rotation.y);
            if (model->rotation.x)
                MATRIX_CALL(RotateAroundX_Wrapper)(model->rotation.x);
        }
        if (model->child)
            OSAG_UpdateNodeTree(model->child);
        MATRIX_CALL(Pop)(1);
        if (model->sibling)
            OSAG_UpdateNodeTree(model->sibling);
    }
    }
}

void OSAG_UpdateNode131(OsageSegment *segment, Mt5Object *model) {
    Vector3 centre;
    int32_t index;
    OSAG_SetBaseRotation(segment, 1, 0);
    OSAG_UpdateLocalEndpoint(segment, model);
    segment->rotation = model->rotation;
    OSAG_ApplyEulerTransform(model, segment);
    {
    const BuiltInModelVertex *const saved = segment->savedVertices;
    if (!saved)
        return;
    {
    BuiltInModel *const mesh = ((BuiltInModel *)(model->mesh));
    BuiltInModelVertex *const vertices = mesh->vertices;
    if (!vertices)
        return;
    {
    OsageWork *const work = segment->owner;
    Matrix4x4_Push(nullptr);
    njInvertMatrix(nullptr);
    njTranslate(nullptr, work->collisionPoints[0].x, work->collisionPoints[0].y, work->collisionPoints[0].z);

    GetTranslation(&centre);
    MATRIX_CALL(Pop)(1);
    for (index = 0; index < mesh->vertexCount; ++index) {
        float x = saved[index].position.x - centre.x;
        float y = saved[index].position.y - centre.y;
        float z = saved[index].position.z - centre.z;
        float distance = SHEN_SQRT(SHEN_FMA(z, z, SHEN_FMA(x, x, y * y)));
        const float minimum = 0.0001f;
        if (minimum > distance)
            distance = minimum;
        if (work->collisionPoints[0].w > distance) {
            const float scale = work->collisionPoints[0].w / distance;
            z *= scale;
            y *= scale;
            x *= scale;
        }
        vertices[index].position.x = centre.x + x;
        vertices[index].position.y = centre.y + y;
        vertices[index].position.z = centre.z + z;
    }
}
}
}
}

#endif
