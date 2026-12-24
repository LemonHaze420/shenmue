#include "s1/cloth_model_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/matrix_dc.h"
#if SHENMUE_IS_S1
#include "s1/task/char_retail_dc.h"
#else
#include "s1/task/char_dc.h"
#endif

void CLMD_ApplyMotionPose(Mt5Object *model, Character *character) {
ClothModelWork *work;
#if SHENMUE_IS_S1
    MotionInformationWork *motion;
#else
    MotionInformationPrefix *motion;
#endif
    if ((motion = MOTN_getMOTM(character)) == nullptr)
        return;
    work = ((ClothModelWork *)(model->attachment));
    if (!work)
        return;
    work->character = character;
    work->motion = motion;
    work->rig = ((uint8_t)(motion->basePoseTemplateIndex));
    CLMD_UpdateCollisionSpheres(work, work->sphereSources);
#if SHENMUE_IS_S1
    motion->rootAngleFlags |= 0x800U;
#else
    motion->motionStateFlags |= 0x800U;
#endif
}

#if SHENMUE_IS_S1
float CLMD_GetMinimumSphereRadius(ClothModelWork *owner) {
    float current;
    float radius = 10.0f;
    uint8_t index;
    for (index = 0; index < owner->sphereCount; ++index) {
        current = owner->spheres[index].radius;
        if (radius > current)
            radius = current;
    }
    return radius;
}
#endif

void CLMD_UpdateCollisionSpheres(ClothModelWork *work, const ClothSphereSource *source) {
    uint8_t index;
    ClothCollisionSphere *sphere = work->spheres;
    for (index = 0; index < work->sphereCount; ++index, ++source, ++sphere) {
        float scale;
        Vector3 local;
        const Matrix4x4 *const transform = MOTN_GetNodeTransform(source->node, ((MotionNodeRuntime *)(work->motion->previousNodes)));
        Matrix4x4_Push(nullptr);
        LoadMatrix(transform);
        scale = 0.0009999999f;
        local.x = ((float)(source->position.x)) * scale;
        local.y = ((float)(source->position.y)) * scale;
        local.z = ((float)(source->position.z)) * scale;
        Matrix4x4_TransformPoint(&local, &(sphere->position));
        sphere->radius = ((float)(source->radius)) * scale;
        sphere->node = source->node;
        sphere->groupMask = source->group == 255 ? 0xffffU : ((uint16_t)(1U << (source->group & 31U)));
        Matrix4x4_Pop(1);
    }
}

#endif
