#include "shenmue_dc.h"
#include "s1/osage_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/collision_dc.h"
#if SHENMUE_IS_S1 && !defined(SHENMUE_TARGET_S1_DC_PASSPORT)
#include "s1/task/paus_dc.h"
#endif
#include <mathf.h>

#if SHENMUE_IS_DEMO
#if defined(SHENMUE_S1_SHC)
#pragma inline(DegreesToAngle, HairTuning, UsesMotionOffset, AdvanceOffsetAxis, UpdateMotionOffset, UpdatePitchMode)
#endif

static uint16_t DegreesToAngle(float value) {
    return ((uint16_t)(((int32_t)((value * 8192.0f) / 45.0f))));
}

static OsageHairTuning HairTuning(const OsageSegment *segment, const Mt5Object *model) {
    const uint8_t chain = segment->linkFlags & 0x1fU;
    const float small = 0.0009999999f;
    const float half = 0.005f;
    const float ordinary = 0.01f;
    const float medium = 0.015f;
    const float large = 0.024999999f;
    const float gravity = 0.02f;
    const float tight = 0.0019999999f;
    const float damp = 0.79999995f;
    switch (segment->owner->imageName) {
    case SHEN_NAME4('X', '6', '2', '\0'):
        {
            OsageHairTuning tuning;
            tuning.lengthScale = 1.0f;
            tuning.gravity = chain ? half : ordinary;
            tuning.collisionTolerance = gravity;
            tuning.damping = 0.7f;
            tuning.mode = 0;
            return tuning;
        }
    case SHEN_NAME4('S', 'I', 'A', '\0'):
    case SHEN_NAME4('T', 'W', 'A', '\0'):
    case SHEN_NAME4('M', 'I', 'H', '\0'):
        {
            OsageHairTuning tuning;
            tuning.lengthScale = 1.0f;
            tuning.gravity = ordinary;
            tuning.collisionTolerance = gravity;
            tuning.damping = 0.7f;
            tuning.mode = 0;
            return tuning;
        }
    case SHEN_NAME4('G', 'K', 'B', '\0'):
    case SHEN_NAME4('J', 'O', 'J', '\0'):
    case SHEN_NAME4('K', 'A', 'O', '\0'):
    case SHEN_NAME4('T', 'H', 'S', '\0'):
    case SHEN_NAME4('K', 'H', 'Y', '\0'):
        {
            OsageHairTuning tuning;
            tuning.lengthScale = 1.1999999f;
            tuning.gravity = large;
            tuning.collisionTolerance = small;
            tuning.damping = 0.9f;
            tuning.mode = 0;
            return tuning;
        }
    case SHEN_NAME4('H', 'S', 'B', '\0'):
        {
            OsageHairTuning tuning;
            tuning.lengthScale = 1.5f;
            tuning.gravity = large;
            tuning.collisionTolerance = ordinary;
            tuning.damping = 0.75f;
            tuning.mode = 0;
            return tuning;
        }
    case SHEN_NAME4('A', 'M', 'E', '\0'):
    case SHEN_NAME4('A', 'M', 'G', '\0'):
        {
            OsageHairTuning tuning;
            tuning.lengthScale = (segment->linkFlags & 1U) ? 0.75f : 1.25f;
            tuning.gravity = medium;
            tuning.collisionTolerance = medium;
            tuning.damping = 0.75f;
            tuning.mode = 0;
            return tuning;
        }
    case SHEN_NAME4('H', 'P', 'E', '\0'):
        {
            OsageHairTuning tuning;
            tuning.lengthScale = 1.0999999f;
            tuning.gravity = ordinary;
            tuning.collisionTolerance = gravity;
            tuning.damping = 0.7f;
            tuning.mode = 0;
            return tuning;
        }
    case SHEN_NAME4('S', 'Y', 'E', '\0'):
    case SHEN_NAME4('S', 'Y', 'J', '\0'):
    case SHEN_NAME4('S', 'Y', 'P', '\0'):
        {
            OsageHairTuning tuning;
            tuning.lengthScale = 1.0f;
            tuning.gravity = medium;
            tuning.collisionTolerance = tight;
            tuning.damping = 0.84999996f;
            tuning.mode = ((int16_t)(chain ? 0 : 2));
            return tuning;
        }
    case SHEN_NAME4('S', 'I', 'H', '\0'):
    case SHEN_NAME4('S', 'I', 'N', '\0'):
    case SHEN_NAME4('S', 'I', 'X', '\0'):
    case SHEN_NAME4('S', 'I', 'Y', '\0'):
        {
            OsageHairTuning tuning;
            tuning.lengthScale = chain == 0 ? 3.5f : chain == 1 ? 2.3999999f : chain == 2 ? 1.3f : 1.6999999f;
            tuning.gravity = 0.012999999f;
            tuning.collisionTolerance = half;
            tuning.damping = damp;
            tuning.mode = 0;
            return tuning;
        }
    case SHEN_NAME4('Y', 'Y', 'I', '\0'):
    case SHEN_NAME4('A', 'C', 'S', '\0'):
        {
            OsageHairTuning tuning;
            tuning.lengthScale = model->child ? 1.0999999f : 0.5f;
            tuning.gravity = medium;
            tuning.collisionTolerance = model->child ? ordinary : half;
            tuning.damping = 0.84999996f;
            tuning.mode = 0;
            return tuning;
        }
    case SHEN_NAME4('C', 'H', 'J', '\0'):
        {
            OsageHairTuning tuning;
            tuning.lengthScale = chain ? 1.0f : 0.75f;
            tuning.gravity = large;
            tuning.collisionTolerance = chain ? half : ordinary;
            tuning.damping = damp;
            tuning.mode = 0;
            return tuning;
        }
    case SHEN_NAME4('K', 'O', 'K', '\0'):
        switch (chain) {
        case 0:
            {
            OsageHairTuning tuning;
            tuning.lengthScale = 2.0f;
            tuning.gravity = large;
            tuning.collisionTolerance = ordinary;
            tuning.damping = damp;
            tuning.mode = 2;
            return tuning;
        }
        case 1:
            {
            OsageHairTuning tuning;
            tuning.lengthScale = 1.0f;
            tuning.gravity = large;
            tuning.collisionTolerance = half;
            tuning.damping = damp;
            tuning.mode = 2;
            return tuning;
        }
        case 2:
            {
            OsageHairTuning tuning;
            tuning.lengthScale = 1.0999999f;
            tuning.gravity = 0.034999996f;
            tuning.collisionTolerance = half;
            tuning.damping = 0.59999996f;
            tuning.mode = 0;
            return tuning;
        }
        case 3:
            {
            OsageHairTuning tuning;
            tuning.lengthScale = 1.1999999f;
            tuning.gravity = 0.03f;
            tuning.collisionTolerance = half;
            tuning.damping = 0.7f;
            tuning.mode = 0;
            return tuning;
        }
        default:
            {
            OsageHairTuning tuning;
            tuning.lengthScale = 1.1999999f;
            tuning.gravity = large;
            tuning.collisionTolerance = half;
            tuning.damping = damp;
            tuning.mode = 0;
            return tuning;
        }
        }
    case SHEN_NAME4('R', 'E', 'N', '\0'):
        {
            OsageHairTuning tuning;
            tuning.lengthScale = chain ? 1.0999999f : 1.0f;
            tuning.gravity = gravity;
            tuning.collisionTolerance = chain ? tight : ordinary;
            tuning.damping = 0.75f;
            tuning.mode = ((int16_t)(chain ? 0 : 1));
            return tuning;
        }
    case SHEN_NAME4('H', 'G', 'R', '\0'):
        {
            OsageHairTuning tuning;
            tuning.lengthScale = chain <= 1 ? 1.5f : chain <= 3 ? 1.6999999f : chain == 4 ? 1.3f : 1.0999999f;
            tuning.gravity = ordinary;
            tuning.collisionTolerance = ordinary;
            tuning.damping = damp;
            tuning.mode = 0;
            return tuning;
        }
    case SHEN_NAME4('H', 'P', 'X', '\0'):
        {
            OsageHairTuning tuning;
            tuning.lengthScale = chain ? 1.0f : 1.8f;
            tuning.gravity = large;
            tuning.collisionTolerance = ordinary;
            tuning.damping = 0.65f;
            tuning.mode = 0;
            return tuning;
        }
    case SHEN_NAME4('H', 'P', 'Y', '\0'):
        {
            OsageHairTuning tuning;
            tuning.lengthScale = 1.5999999f;
            tuning.gravity = medium;
            tuning.collisionTolerance = small;
            tuning.damping = 0.75f;
            tuning.mode = 0;
            return tuning;
        }
    default:
        {
            OsageHairTuning tuning;
            tuning.lengthScale = 1.0f;
            tuning.gravity = ordinary;
            tuning.collisionTolerance = small;
            tuning.damping = damp;
            tuning.mode = 0;
            return tuning;
        }
    }
}


static bool UsesMotionOffset(uint32_t image) {
    switch (image) {
    case SHEN_NAME4('S', 'I', 'H', '\0'):
    case SHEN_NAME4('S', 'I', 'N', '\0'):
    case SHEN_NAME4('H', 'G', 'R', '\0'):
    case SHEN_NAME4('S', 'I', 'X', '\0'):
    case SHEN_NAME4('S', 'I', 'Y', '\0'):
        return true;
    default:
        return false;
    }
}

static void AdvanceOffsetAxis(float *position, float *velocity, float limit, float ratio) {
    float acceleration = limit * ratio;
    if ((*velocity) < 0.0f)
        acceleration = -acceleration;
    (*position) += (*velocity) + acceleration;
    if ((*position) > limit) {
        (*velocity) = -SHEN_FABS((*velocity));
        if ((*velocity) == 0.0f)
            (*velocity) = -acceleration;
    } else if ((*position) < -limit) {
        const float positive = acceleration < 0.0f ? -acceleration : acceleration;
        (*velocity) = RandomFloat() * positive;
        if ((*velocity) == 0.0f)
            (*velocity) = acceleration;
    }
}

static Vector3 UpdateMotionOffset(OsageSegment *segment, bool external) {
    int32_t index;
    float sine;
    float cosine;
    Vector3 anchor;
    const float control = external ? g_osageHairOffset : -1.0f;
    anchor = segment->localEndpoint;
    if (!(control > 0.0f))
        return anchor;
    for (index = 15; index >= 2; --index)
        segment->u.history[index] = segment->u.history[index - 2];
    segment->u.history[1] = segment->oscillatedAngleZ;
    segment->u.history[0] = segment->oscillatedAngleX;
    if (segment->linkFlags & 0x1fU) {
        segment->oscillatedAngleX = segment->parent->u.history[4];
        segment->oscillatedAngleZ = segment->parent->u.history[5];
    } else {
        AdvanceOffsetAxis(&(segment->oscillatedAngleX), &(segment->u.history[16]), control * 0.25f, 0.066666f);
        AdvanceOffsetAxis(&(segment->oscillatedAngleZ), &(segment->u.history[17]), control * 0.33332998f, 0.099999994f);
    }
    sine = njSin(-segment->baseRotation);
    cosine = njCos(-segment->baseRotation);
    anchor.x += SHEN_FMA(cosine, segment->oscillatedAngleX, control * sine);
    anchor.y += segment->oscillatedAngleZ;
    anchor.z += segment->oscillatedAngleX * sine - control * cosine;
    return anchor;
}

static void UpdatePitchMode(OsageSegment *segment, Mt5Object *model, const Mt5Object *endpoint, const OsageHairTuning *tuning) {
    float pitch;
    const float motion = OSAG_GetMotionMagnitude(segment);
    const Vector4 * points;

    OSAG_ApproachWindPhases(segment, 5.0f, 0.0f, motion * 12.0f, 0.0f);
    OSAG_AdvanceAngles(segment, 20.0f, 0.0f);
    pitch = SHEN_FMA(0.099999994f, njSin(DegreesToAngle(segment->angleX)), 1.0f) * segment->windPhaseX;
    if (pitch < 0.0f)
        pitch = 0.0f;
    points = segment->owner->collisionPoints + 4;
    if (!OSAG_TestProjectedEndpoint(pitch, 0.0f, tuning->lengthScale, tuning->collisionTolerance, points, 4, segment, model, endpoint))
        return;
    for (;;) {
        if (!OSAG_TestProjectedEndpoint(pitch, 0.0f, tuning->lengthScale, tuning->collisionTolerance, points, 4, segment, model, endpoint))
            break;
        pitch += 10.0f;
        segment->updateFlags |= 1U;
        if (pitch > 120.0f) {
            pitch = 120.0f;
            break;
        }
    }
    for (;;) {
        if (OSAG_TestProjectedEndpoint(pitch, 0.0f, tuning->lengthScale, tuning->collisionTolerance, points, 4, segment, model, endpoint)) {
            segment->updateFlags |= 1U;
            break;
        }
        pitch -= 1.0f;
        if (pitch < 0.0f) {
            pitch = 0.0f;
            break;
        }
    }
    for (;;) {
        if (!OSAG_TestProjectedEndpoint(pitch, 0.0f, tuning->lengthScale, tuning->collisionTolerance, points, 4, segment, model, endpoint))
            break;
        pitch += 0.099999994f;
        if (pitch > 120.0f)
            break;
    }
}
#endif

#if SHENMUE_IS_S1 && !defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void OSAG_UpdateNodeTree(Mt5Object *model) {
    {
        Matrix4x4_Push(nullptr);
        {
        register OsageSegment *const segment = ((OsageSegment *)(model->attachment));
        if (segment && segment->tag == COMPONENT_OSAG) {
            OsageWork *const work = segment->owner;
            if (segment->nodeKind < 0) {
                int32_t reference;
                int32_t offset;
                const int16_t kind = model->kind;
                segment->nodeKind = kind;
                switch (kind) {
                case 120:
                    reference = 0;
                    offset = 0x8000;
                    break;
                case 121:
                case 124:
                case 126:
                    reference = 0;
                    offset = 0;
                    break;
                case 122:
                    reference = 2;
                    offset = 0x8000;
                    break;
                case 123:
                case 125:
                    reference = 1;
                    offset = 0x8000;
                    break;
                case 127:
                case 128:
                case 130:
                    reference = 2;
                    offset = 0;
                    break;
                case 129:
                case 131:
                case 141:
                default:
                    reference = 1;
                    offset = 0;
                    break;
                }
                OSAG_SetBaseRotation(segment, reference, offset);
                OSAG_UpdateLocalEndpoint(segment, model);
                segment->previousEndpoint = segment->localEndpoint;
#if defined(SHENMUE_S1_SHC)
                {
                    int32_t *pitch = &segment->rotation.x;
                    *pitch = model->rotation.x;
                }
                segment->rotation.y = model->rotation.y;
                segment->rotation.z = model->rotation.z;
#else
                segment->rotation = model->rotation;
#endif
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
                segment->updateFlags = ((uint8_t)((segment->updateFlags & 0xf0U) | ((segment->updateFlags << 1U) & 0xfU)));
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
#endif

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1 && !defined(SHENMUE_TARGET_S1_DC_PASSPORT)
#define OSAG_RETAIL_HAIR 1
#else
#define OSAG_RETAIL_HAIR 0
#endif

void OSAG_UpdateHair(OsageSegment *segment, Mt5Object *model) {
#if SHENMUE_IS_DEMO
    OsageHairTuning tuning;
    bool external;
#else
    float control;
#endif
#if OSAG_RETAIL_HAIR
    Vector3 candidate;
    Vector3 oldAnchor;
    Vector3 anchor;
#else
    Vector3 oldAnchor;
    Vector3 anchor;
    Vector3 previous;
    Vector3 candidate;
    const Vector3 *part;
#endif
    float length;
    float gravity;
    float tolerance;
    float damping;
    int16_t mode;
#if OSAG_RETAIL_HAIR
    int16_t adjusted;
    const Mt5Object *endpoint = model->child;
    OsageWork *const work = segment->owner;
    const int32_t halfTurn = 0x8000;
#define HAIR_OWNER work
#define HAIR_HALF_TURN halfTurn
#define HAIR_WORLD_ENDPOINT segment->worldEndpoint
#else
    bool adjusted;
    const Mt5Object *endpoint = model->child;
#define HAIR_OWNER (segment->owner)
#define HAIR_HALF_TURN 0x8000
#define HAIR_WORLD_ENDPOINT previous
#endif
    if (!endpoint)
        endpoint = model;
    OSAG_SetBaseRotation(segment, 0, HAIR_HALF_TURN);
#if SHENMUE_IS_DEMO
    tuning = HairTuning(segment, model);
#else
    switch (HAIR_OWNER->imageName) {
    case SHEN_NAME4('S', 'I', 'H', '\0'):
    case SHEN_NAME4('S', 'I', 'N', '\0'):
    case SHEN_NAME4('S', 'I', 'X', '\0'):
    case SHEN_NAME4('S', 'I', 'Y', '\0'):
        switch (segment->linkFlags & 0x1f) {
        case 0:
            length = 3.5f;
            break;
        case 1:
            length = 2.3999999f;
            break;
        case 2:
            length = 1.3f;
            break;
        default:
            length = 1.69999993f;
            break;
        }
        tolerance = 0.005f;
        gravity = 0.0129999994f;
        damping = 0.79999996f;
        mode = 0;
        break;
    case SHEN_NAME4('H', 'G', 'R', '\0'):
    case SHEN_NAME4('M', 'G', 'R', '\0'):
        switch (segment->linkFlags & 0x1f) {
        case 0:
        case 1:
            length = 1.5f;
            break;
        case 2:
        case 3:
            length = 1.69999993f;
            break;
        case 4:
            length = 1.3f;
            break;
        default:
            length = 1.09999991f;
            break;
        }
        tolerance = 0.01f;
        gravity = 0.01f;
        damping = 0.79999996f;
        mode = 0;
        break;
    case SHEN_NAME4('R', 'E', 'N', '\0'):
        switch (segment->linkFlags & 0x1f) {
        case 0:
            length = 1.0f;
            tolerance = 0.01f;
            mode = 1;
            break;
        default:
            length = 1.09999991f;
            tolerance = 0.0019999999f;
            mode = 0;
            break;
        }
#if defined(SHENMUE_S1_SHC)
        gravity = 0.02f;
#else
        gravity = 0.024999999f;
#endif
        damping = 0.75f;
        break;
    case SHEN_NAME4('S', 'Y', 'E', '\0'):
    case SHEN_NAME4('S', 'Y', 'J', '\0'):
    case SHEN_NAME4('S', 'Y', 'P', '\0'):
        length = 1.0f;
        if (segment->linkFlags & 0x1f)
            mode = 0;
        else
            mode = 2;
        tolerance = 0.0019999999f;
        gravity = 0.015f;
        damping = 0.84999997f;
        break;
    case SHEN_NAME4('K', 'O', 'K', '\0'):
        length = 1.5f;
        tolerance = 0.01f;
        gravity = 0.024999999f;
        mode = 0;
        damping = 0.59999997f;
        switch (segment->linkFlags & 0x1f) {
        case 0:
            length = 0.79999996f;
            tolerance = 0.015f;
            mode = 2;
            break;
        case 1:
            length = 1.0f;
            mode = 2;
            break;
        case 2:
            gravity = 0.034999997f;
            length = 1.19999993f;
            break;
        case 3:
            gravity = 0.03f;
            break;
        }
        if (segment->linkFlags & 0x1f) {
            const OsageSegment *parent = segment->parent;
            segment->motionMagnitude = parent->motionMagnitude;
            if (segment->motionMagnitude > 4.0f)
                gravity = 0.7f;
        }
        break;
    case SHEN_NAME4('C', 'H', 'J', '\0'):
        mode = 0;
        if (segment->linkFlags & 0x1f) {
            length = 1.0f;
            tolerance = 0.005f;
        } else {
            length = 0.75f;
            tolerance = 0.01f;
        }
        gravity = 0.024999999f;
        damping = 0.79999996f;
        break;
    case SHEN_NAME4('X', '6', '2', '\0'):
        if (segment->linkFlags & 0x1f) {
            length = 1.0f;
            tolerance = 0.005f;
        } else {
            length = 1.0f;
            tolerance = 0.01f;
        }
        gravity = 0.02f;
        mode = 0;
        damping = 0.7f;
        break;
    case SHEN_NAME4('A', 'M', 'E', '\0'):
    case SHEN_NAME4('A', 'M', 'G', '\0'):
        mode = 0;
        if (segment->linkFlags & 1)
            length = 0.75f;
        else
            length = 1.25f;
        tolerance = 0.015f;
        gravity = 0.015f;
        damping = 0.75f;
        break;
    case SHEN_NAME4('S', 'I', 'A', '\0'):
    case SHEN_NAME4('T', 'W', 'A', '\0'):
    case SHEN_NAME4('M', 'I', 'H', '\0'):
        length = 1.0f;
        gravity = 0.02f;
        tolerance = 0.01f;
        mode = 0;
        damping = 0.7f;
        break;
    case SHEN_NAME4('Y', 'Y', 'I', '\0'):
    case SHEN_NAME4('A', 'C', 'S', '\0'):
        mode = 0;
        if (model->child) {
            length = 1.09999991f;
            tolerance = 0.01f;
        } else {
            length = 0.5f;
            tolerance = 0.005f;
        }
        gravity = 0.015f;
        damping = 0.84999997f;
        break;
    case SHEN_NAME4('H', 'P', 'E', '\0'):
        length = 1.09999991f;
        gravity = 0.02f;
        tolerance = 0.01f;
        mode = 0;
        damping = 0.7f;
        break;
    case SHEN_NAME4('H', 'S', 'B', '\0'):
    case SHEN_NAME4('K', 'H', 'Y', '\0'):
        length = 1.5f;
        gravity = 0.024999999f;
        tolerance = 0.01f;
        mode = 0;
        damping = 0.75f;
        break;
    case SHEN_NAME4('H', 'P', 'X', '\0'):
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_PASSPORT)
        if (segment->linkFlags & 0x1f)
            length = 1.09999991f;
        else
            length = 1.8f;
        gravity = 0.024999999f;
        tolerance = 0.015f;
        mode = 0;
#else
        if (segment->linkFlags & 0x40)
            length = 1.5f;
        else
            length = 10.0f;
        gravity = 0.024999999f;
        tolerance = 0.015f;
        mode = 2;
#endif
        damping = 0.65f;
        break;
    case SHEN_NAME4('H', 'P', 'Y', '\0'):
        length = 1.59999991f;
        gravity = 0.015f;
        tolerance = 0.00099999994f;
        mode = 0;
        damping = 0.75f;
        break;
    case SHEN_NAME4('G', 'K', 'B', '\0'):
    case SHEN_NAME4('K', 'A', 'O', '\0'):
    case SHEN_NAME4('T', 'H', 'S', '\0'):
    case SHEN_NAME4('J', 'O', 'J', 'L'):
        length = 1.19999993f;
        gravity = 0.024999999f;
        tolerance = 0.00099999994f;
        mode = 0;
        damping = 0.9f;
        break;
    case SHEN_NAME4('J', 'O', 'J', 'M'):
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_PASSPORT)
        length = 1.09999991f;
        gravity = 0.0075f;
        tolerance = 0.024999999f;
        mode = 0;
        damping = 0.75f;
#else
        length = 1.19999993f;
        gravity = 0.0055f;
        tolerance = 0.024999999f;
        mode = 0;
        damping = 0.84999997f;
#endif
        break;
    case SHEN_NAME4('M', 'M', 'E', '\0'):
    case SHEN_NAME4('F', 'R', 'O', '\0'):
        length = 2.5f;
        tolerance = 0.024999999f;
        gravity = 0.015f;
        mode = 0;
        damping = 0.79999996f;
        break;
    case SHEN_NAME4('H', 'H', 'M', '\0'):
    case SHEN_NAME4('H', 'H', 'N', '\0'):
    case SHEN_NAME4('H', 'H', 'T', '\0'):
    case SHEN_NAME4('H', 'H', 'Y', '\0'):
        if (segment->linkFlags & 0x20)
            OSAG_SetBaseRotation(segment, 4, HAIR_HALF_TURN);
        else
            OSAG_SetBaseRotation(segment, 3, HAIR_HALF_TURN);
        length = 1.19999993f;
        tolerance = 0.015f;
        gravity = 0.03f;
        mode = 0;
        damping = 0.7f;
        break;
    default:
        length = 1.0f;
        gravity = 0.01f;
        tolerance = 0.00099999994f;
        mode = 0;
        damping = 0.79999996f;
        break;
    }
#endif
    oldAnchor = segment->localEndpoint;
    OSAG_UpdateLocalEndpoint(segment, model);
#if SHENMUE_IS_DEMO
    external = UsesMotionOffset(segment->owner->imageName);
    anchor = UpdateMotionOffset(segment, external);
    mode = tuning.mode;
    length = tuning.lengthScale;
    gravity = tuning.gravity;
    tolerance = tuning.collisionTolerance;
    damping = tuning.damping;
#else
    anchor = segment->localEndpoint;
    switch (HAIR_OWNER->imageName) {
    case SHEN_NAME4('S', 'I', 'H', '\0'):
    case SHEN_NAME4('S', 'I', 'N', '\0'):
    case SHEN_NAME4('H', 'G', 'R', '\0'):
    case SHEN_NAME4('M', 'G', 'R', '\0'):
    case SHEN_NAME4('S', 'I', 'X', '\0'):
    case SHEN_NAME4('S', 'I', 'Y', '\0'):
        control = g_osageHairOffset;
        break;
    default:
        control = -1.0f;
        break;
    }
    if (control > 1e-06f) {
        int32_t index;
        float sine;
        float cosine;
        for (index = 8; index > 0; --index) {
            ((OsageSegmentPairs *)segment)->pairs[index].x = ((OsageSegmentPairs *)segment)->pairs[index - 1].x;
            ((OsageSegmentPairs *)segment)->pairs[index].y = ((OsageSegmentPairs *)segment)->pairs[index - 1].y;
        }
        if (segment->linkFlags & 0x1f) {
            const OsageSegment *parent = segment->parent;
            segment->oscillatedAngleX = parent->u.history[4];
            segment->oscillatedAngleZ = parent->u.history[5];
        } else {
            float limit;
            float acceleration;
            limit = control * 0.25f;
            acceleration = limit * 0.066666f;
            if (segment->u.history[16] < 0.0f)
                acceleration = -acceleration;
            if ((segment->oscillatedAngleX += segment->u.history[16] + acceleration) > limit) {
                segment->u.history[16] = -(segment->u.history[16] < 0.0f ? -segment->u.history[16] : segment->u.history[16]);
                if (segment->u.history[16] < 1e-06f && segment->u.history[16] > -1e-06f)
                    segment->u.history[16] = -acceleration;
            } else if (segment->oscillatedAngleX < -limit) {
                segment->u.history[16] = RandomFloat() * (acceleration < 0.0f ? -acceleration : acceleration);
                if (segment->u.history[16] < 1e-06f && segment->u.history[16] > -1e-06f)
                    segment->u.history[16] = acceleration;
            }
            limit = control * 0.33332998f;
            acceleration = limit * 0.099999995f;
            if (segment->u.history[17] < 0.0f)
                acceleration = -acceleration;
            if ((segment->oscillatedAngleZ += segment->u.history[17] + acceleration) > limit) {
                segment->u.history[17] = -(segment->u.history[17] < 0.0f ? -segment->u.history[17] : segment->u.history[17]);
                if (segment->u.history[17] < 1e-06f && segment->u.history[17] > -1e-06f)
                    segment->u.history[17] = -acceleration;
            } else if (segment->oscillatedAngleZ < -limit) {
                segment->u.history[17] = RandomFloat() * (acceleration < 0.0f ? -acceleration : acceleration);
                if (segment->u.history[17] < 1e-06f && segment->u.history[17] > -1e-06f)
                    segment->u.history[17] = acceleration;
            }
        }
        sine = njSin(-segment->baseRotation);
        cosine = njCos(-segment->baseRotation);
        {
            const float offset = segment->oscillatedAngleX;
            anchor.x += SHEN_FMA(cosine, offset, control * sine);
            anchor.y += segment->oscillatedAngleZ;
            anchor.z += offset * sine - control * cosine;
        }
    }
#endif
    if (mode == 1) {
        segment->rotation = model->rotation;
        OSAG_ApplyEulerTransform(model, segment);
        return;
    }
    if (mode == 2) {
#if SHENMUE_IS_DEMO
        UpdatePitchMode(segment, model, endpoint, &tuning);
#else
        float target;
        float pitch;
        OSAG_GetMotionMagnitude(segment);
        target = segment->motionMagnitude * 12.0f;
        if (target > 50.0f)
            target = 50.0f;
        OSAG_ApproachWindPhases(segment, 5.0f, 0.0f, target, 0.0f);
        OSAG_AdvanceAngles(segment, 20.0f, 0.0f);
        pitch = SHEN_FMA(0.099999995f, njSin((int32_t)(segment->angleX * 8192.0f / 45.0f) & 0xffff), 1.0f) * segment->windPhaseX;
        if (pitch < 0.0f)
            pitch = 0.0f;
        {
            int32_t *rotation = &segment->rotation.x;
            *rotation = (int32_t)(pitch * 8192.0f / 45.0f) & 0xffff;
        }
        segment->rotation.y = segment->baseRotation;
        segment->rotation.z = 0;
        OSAG_ProjectEndpoint(pitch, length, segment, model, endpoint, &candidate);
        if (ResolveSphereChainPoint(HAIR_OWNER->collisionPoints + 4, &candidate, 4, tolerance)) {
            while (mode) {
                OSAG_ProjectEndpoint(pitch, length, segment, model, endpoint, &candidate);
                if (ResolveSphereChainPoint(HAIR_OWNER->collisionPoints + 4, &candidate, 4, tolerance)) {
                    pitch += 10.0f;
                    if (pitch > 120.0f) {
                        pitch = 120.0f;
                        mode = 0;
                    }
                    segment->updateFlags |= 1U;
                } else {
                    mode = 0;
                }
            }
            while (!mode) {
                OSAG_ProjectEndpoint(pitch, length, segment, model, endpoint, &candidate);
                if (ResolveSphereChainPoint(HAIR_OWNER->collisionPoints + 4, &candidate, 4, tolerance)) {
                    mode = 2;
                    segment->updateFlags |= 1U;
                } else {
                    pitch -= 1.0f;
                    if (pitch < 0.0f) {
                        pitch = 0.0f;
                        mode = 2;
                    }
                }
            }
            while (mode) {
                OSAG_ProjectEndpoint(pitch, length, segment, model, endpoint, &candidate);
                if (ResolveSphereChainPoint(HAIR_OWNER->collisionPoints + 4, &candidate, 4, tolerance)) {
                    pitch += 0.099999995f;
                    if (pitch > 120.0f) {
                        pitch = 120.0f;
                        mode = 0;
                    }
                } else {
                    mode = 0;
                }
            }
        }
#endif
        return;
    }
#if !OSAG_RETAIL_HAIR
    previous = segment->worldEndpoint;
#endif

    if (segment->updateFlags & 0xf0U) {
        candidate.x = segment->localEndpoint.x - oldAnchor.x;
        candidate.y = segment->localEndpoint.y - oldAnchor.y + -0.099999995f;
        candidate.z = segment->localEndpoint.z - oldAnchor.z;
    } else {
        candidate.x = (HAIR_WORLD_ENDPOINT.x - segment->previousEndpoint.x) * damping;
        candidate.y = HAIR_WORLD_ENDPOINT.y - segment->previousEndpoint.y - g_osageFrameDelta * gravity;
        candidate.z = (HAIR_WORLD_ENDPOINT.z - segment->previousEndpoint.z) * damping;
    }
    segment->previousEndpoint = HAIR_WORLD_ENDPOINT;
    candidate.x += HAIR_WORLD_ENDPOINT.x;
    candidate.y += HAIR_WORLD_ENDPOINT.y;
    candidate.z += HAIR_WORLD_ENDPOINT.z;
    if (g_osageGroundHeight < -10000.0f) {
#if SHENMUE_IS_DEMO
        if (!external)
            g_osageGroundHeight = MapProbe_UpdateIntersectionStateAtPoint(&candidate);
#else
        switch (HAIR_OWNER->imageName) {
        case SHEN_NAME4('S', 'I', 'H', '\0'):
        case SHEN_NAME4('S', 'I', 'N', '\0'):
        case SHEN_NAME4('H', 'G', 'R', '\0'):
        case SHEN_NAME4('M', 'G', 'R', '\0'):
        case SHEN_NAME4('S', 'I', 'X', '\0'):
        case SHEN_NAME4('S', 'I', 'Y', '\0'):
            break;
        default:
            g_osageGroundHeight = MapProbe_UpdateIntersectionStateAtPoint(&candidate);
            break;
        }
#endif
    }
    if (g_osageGroundHeight > candidate.y) {
        candidate.y = g_osageGroundHeight;
        segment->updateFlags |= 1U;
    }
#if OSAG_RETAIL_HAIR
    length *= SHEN_SQRT(SHEN_FMA(endpoint->position.z, endpoint->position.z,
        SHEN_FMA(endpoint->position.y, endpoint->position.y, endpoint->position.x * endpoint->position.x)));
#else
    part = &endpoint->position;
    length = SHEN_SQRT(SHEN_FMA(part->z, part->z, SHEN_FMA(part->y, part->y, part->x * part->x))) * length;
#endif
    OSAG_SetEndpointLength(&anchor, &candidate, length);
    if (segment->linkFlags & 0x1fU)
        OSAG_CoupleHairEndpoint(&segment->localEndpoint, &candidate, &segment->parent->localEndpoint, length);
    if (HAIR_OWNER->imageName == SHEN_NAME4('R', 'E', 'N', '\0') && segment->child && !(segment->updateFlags & 0xf0U)) {
        float projection;
        const OsageSegment *child = segment->child;
        float dirX, dirY, dirZ;
#if OSAG_RETAIL_HAIR
        const float currentX = candidate.x;
#define HAIR_CANDIDATE_X currentX
#else
#define HAIR_CANDIDATE_X candidate.x
#endif
        dirX = child->worldEndpoint.x - HAIR_CANDIDATE_X;
        dirY = child->worldEndpoint.y - candidate.y;
        dirZ = child->worldEndpoint.z - candidate.z;
        projection = SHEN_FMA(dirZ, dirZ, SHEN_FMA(dirX, dirX, dirY * dirY));
        projection = SHEN_FMA(dirZ, segment->localEndpoint.z - candidate.z,
            SHEN_FMA(dirX, segment->localEndpoint.x - HAIR_CANDIDATE_X, (segment->localEndpoint.y - candidate.y) * dirY)) / projection;
#undef HAIR_CANDIDATE_X
        if (projection > -0.59999997f) {
            projection = 0.19999999f;
            candidate.x = SHEN_FMA(projection, dirX, candidate.x);
            candidate.y = SHEN_FMA(projection, dirY, candidate.y);
            candidate.z = SHEN_FMA(projection, dirZ, candidate.z);
            OSAG_SetEndpointLength(&segment->localEndpoint, &candidate, length);
        }
    }
    adjusted = OSAG_ConstrainHairToBody(HAIR_OWNER->collisionPoints, &segment->localEndpoint, &candidate, length, tolerance);
    if (g_osageHasTargetCollision) {
        adjusted |= ResolveSphereChainPoint(g_osageTargetCollisionPoints + 16, &candidate, 2, tolerance);
        OSAG_SetEndpointLength(&segment->localEndpoint, &candidate, length);
        adjusted |= ResolveSphereChainPoint(g_osageTargetCollisionPoints + 18, &candidate, 2, tolerance);
        OSAG_SetEndpointLength(&segment->localEndpoint, &candidate, length);
    }
    if (adjusted)
        segment->updateFlags |= 1U;
    segment->worldEndpoint = candidate;
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    UnitCurrentMatrix();
    OSAG_AlignEndpoint(&segment->localEndpoint, &candidate);
    Matrix4x4_RotateAroundY_Wrapper(segment->baseRotation);
#else
    njUnitMatrix(nullptr);
    OSAG_AlignEndpoint(&segment->localEndpoint, &candidate);
    njRotateY(nullptr, segment->baseRotation);
#endif
#if OSAG_RETAIL_HAIR
    GetMatrix(model->transform = &segment->transform);
#else
    model->transform = &segment->transform;
    GetMatrix(&segment->transform);
#endif
#undef HAIR_OWNER
#undef HAIR_HALF_TURN
#undef HAIR_WORLD_ENDPOINT
}
#undef OSAG_RETAIL_HAIR

#if SHENMUE_IS_S1
extern float g_osageSharedPhaseX;
extern float g_osageSharedPhaseZ;
extern float g_osageSharedTiltX;
extern float g_osageSharedTiltZ;

static int32_t g_osageHairDeltaSuppressed;

#if defined(SHENMUE_S1_SHC)
#define ClearWindPhases(segment) \
    do { \
        float *phaseX = &(segment)->windPhaseX; \
        (segment)->windPhaseZ = 0.0f; \
        *phaseX = 0.0f; \
    } while (0)
#else
static void ClearWindPhases(OsageSegment *segment) {
    segment->windPhaseZ = 0.0f;
    segment->windPhaseX = 0.0f;
}
#endif

void OSAG_UpdatePendant(OsageSegment *segment, Mt5Object *model) {
    int16_t index;
    OsageWork *const work = segment->owner;
    OSAG_SetBaseRotation(segment, 0, 0);
    OSAG_UpdateLocalEndpoint(segment, model);
    for (index = 8; index > 0; --index) {
        ((OsageSegmentPairs *)segment)->pairs[index].x = ((OsageSegmentPairs *)segment)->pairs[index - 1].x;
        ((OsageSegmentPairs *)segment)->pairs[index].y = ((OsageSegmentPairs *)segment)->pairs[index - 1].y;
    }
    if (g_osageSharedStateReady) {
        segment->windPhaseX = g_osageSharedPhaseX;
        segment->windPhaseZ = g_osageSharedPhaseZ;
    } else {
        float first;
        float second;
        float tiltX;
        float tiltZ;
        float step;
        Vector3 direction;
        float wind = OSAG_GetWindMagnitude(&direction);
        float control;
        switch (work->imageName) {
        case SHEN_NAME4('S', 'I', 'H', '\0'):
        case SHEN_NAME4('S', 'I', 'N', '\0'):
        case SHEN_NAME4('H', 'G', 'R', '\0'):
        case SHEN_NAME4('M', 'G', 'R', '\0'):
        case SHEN_NAME4('S', 'I', 'X', '\0'):
        case SHEN_NAME4('S', 'I', 'Y', '\0'):
            control = g_osageHairOffset;
            break;
        case SHEN_NAME4('N', 'Z', 'M', '\0'):
        case SHEN_NAME4('H', 'G', 'N', '\0'):
            control = g_osageHairDelta;
            control = control < 0.0f ? -control : control;
            break;
        default:
            control = -1.0f;
            break;
        }
        if (control > 1e-06f)
            wind = control * 30.0f;
        first = second = OSAG_GetMotionMagnitude(segment);

        step = 0.19999999f;
        tiltX = 20.0f;
        tiltZ = -30.0f;
        switch (work->imageName) {
        case SHEN_NAME4('T', 'A', 'T', '\0'):
            first = 0.0f;
            wind *= 0.32999999f;
            if (wind > second)
                second = wind;
            break;
        case SHEN_NAME4('O', 'N', 'O', '\0'):
            first = 0.0f;
            second *= 0.19999999f;
            wind *= 0.099999995f;
            if (wind > second)
                second = wind;
            if (second > 0.099999995f)
                second = 0.099999995f;
            tiltX = 10.0f;
            tiltZ = -15.0f;
            break;
#if defined(SHENMUE_S1_SHC)
        case SHEN_NAME4('X', '6', '2', '\0'):
            first *= 2.0f;
            if (wind > first)
                first = wind;
            second = first;
            break;
#endif
        case SHEN_NAME4('Y', 'D', 'A', '\0'):
        case SHEN_NAME4('Y', 'Y', 'I', '\0'):
        case SHEN_NAME4('M', 'C', 'Z', '\0'):
        case SHEN_NAME4('J', 'O', 'J', 'L'):
        case SHEN_NAME4('J', 'O', 'J', 'M'):
            if (wind > first)
                first = wind;
            if (first > 1.5f)
                first = 1.5f;
            second = first;
            break;
        case SHEN_NAME4('H', 'S', 'A', '\0'):
        case SHEN_NAME4('H', 'S', 'B', '\0'):
        case SHEN_NAME4('S', 'H', 'D', '\0'):
        case SHEN_NAME4('H', 'P', 'H', '\0'):
        case SHEN_NAME4('H', 'P', 'I', '\0'):
        case SHEN_NAME4('H', 'P', 'J', '\0'):
        case SHEN_NAME4('H', 'H', 'M', '\0'):
        case SHEN_NAME4('H', 'H', 'N', '\0'):
        case SHEN_NAME4('K', 'I', 'S', '\0'):
        case SHEN_NAME4('H', 'H', 'T', '\0'):
        case SHEN_NAME4('H', 'H', 'Y', '\0'):
        case SHEN_NAME4('S', 'H', 'Y', '\0'):
            if (wind > first)
                first = wind;
            first *= 0.25f;
            if (first > 0.5f)
                first = 0.5f;
            second = first;
            break;
        case SHEN_NAME4('N', 'A', 'T', '\0'):
            if (wind > first)
                first = wind;
            first *= 0.19999999f;
            if (first > 0.39999998f)
                first = 0.39999998f;
            second = first;
            tiltX = 8.0f;
            tiltZ = -12.0f;
            break;
        case SHEN_NAME4('H', 'G', 'C', '\0'):
        case SHEN_NAME4('K', 'R', 'N', '\0'):
            if (wind > first)
                first = wind;
            if (first > 1.0f)
                first = 1.0f;
            second = first;
            tiltX = 16.0f;
            tiltZ = -24.0f;
            break;
        case SHEN_NAME4('H', 'G', 'N', '\0'):
            if (wind > first)
                first = wind;
            if (first > 0.5f)
                first = 0.5f;
            second = first;
            tiltX = 16.0f;
            tiltZ = -24.0f;
            break;
        case SHEN_NAME4('R', 'F', 'D', '\0'):
        case SHEN_NAME4('J', 'M', 'F', '\0'):
        case SHEN_NAME4('N', 'Z', 'M', '\0'):
        case SHEN_NAME4('H', 'G', 'R', '\0'):
        case SHEN_NAME4('M', 'G', 'R', '\0'):
        case SHEN_NAME4('H', 'G', 'S', '\0'):
        case SHEN_NAME4('S', 'E', 'U', '\0'):
        case SHEN_NAME4('H', 'G', 'Y', '\0'):
        case SHEN_NAME4('K', 'H', 'Y', '\0'):
            if (wind > first)
                first = wind;
            if (first > 1.19999995f)
                first = 1.19999995f;
            second = first;
            break;
        case SHEN_NAME4('K', 'O', 'K', '\0'):
            first = 0.0f;
            second = 0.0f;
            break;
        case SHEN_NAME4('Y', 'A', 'A', '\0'):
            second *= 2.0f;
            if (wind > second)
                second = wind;
            first = second * 2.0f;
            break;
        default:
            first *= 2.0f;
            if (wind > first)
                first = wind;
            second = first;
            break;
        }
        if (work->imageName == SHEN_NAME4('N', 'Z', 'M', '\0')) {
            const float hairDelta = g_osageHairDelta;
            float delta = hairDelta;
            if (hairDelta < 0.0f)
                delta = -delta;
            if (delta > 1e-06f) {
                second = wind;
                if (wind > 5.0f)
                    second = 5.0f;
                tiltX = 16.0f;
                tiltZ = -24.0f;
            }
        }
        OSAG_ApproachWindPhases(segment, step, step, first, second);
        g_osageSharedPhaseX = segment->windPhaseX;
        g_osageSharedPhaseZ = segment->windPhaseZ;
        g_osageSharedTiltX = tiltX;
        g_osageSharedTiltZ = tiltZ;
        g_osageSharedStateReady = 1;
    }
    if (work->imageName == SHEN_NAME4('X', '6', '2', '\0') && !(segment->linkFlags & 0x1f)) {
        ClearWindPhases(segment);
    }
    if (work->imageName == SHEN_NAME4('R', 'F', 'D', '\0')) {
        switch (segment->linkFlags & 0x1f) {
        case 0:
            ClearWindPhases(segment);
            break;
        case 2:
            segment->windPhaseX *= 1.19999995f;
            segment->windPhaseZ *= 1.19999995f;
            break;
        }
    }
    OSAG_AdvanceAngles(segment, g_osageSharedTiltX, g_osageSharedTiltZ);
    segment->oscillatedAngleX = njSin(((int32_t)((segment->angleX * 8192.0f) / 45.0f)) & 0xffff) * segment->windPhaseX;
    segment->oscillatedAngleZ = njSin(((int32_t)((segment->angleZ * 8192.0f) / 45.0f)) & 0xffff) * segment->windPhaseZ;
    if (work->imageName == SHEN_NAME4('H', 'G', 'C', '\0') && (segment->linkFlags & 0x1f)) {
        segment->oscillatedAngleX = segment->parent->u.history[0];
        segment->oscillatedAngleZ = segment->parent->u.history[1];
    }
    switch (work->imageName) {
    case SHEN_NAME4('N', 'Z', 'M', '\0'):
    case SHEN_NAME4('H', 'G', 'N', '\0'): {
        float delta;
        float tilt;
        int16_t axis;
        segment->rotation.x = model->rotation.x + (((int32_t)((segment->oscillatedAngleX * 8192.0f) / 45.0f)) & 0xffff);
        segment->rotation.y = model->rotation.y;
        segment->rotation.z = model->rotation.z;
        delta = g_osageHairDelta;
        if (segment->linkFlags & 0x1f) {
            axis = 2;
            tilt = segment->oscillatedAngleZ;
            if (g_osageHairDeltaSuppressed)
                delta = 0.0f;
        } else {
            axis = 1;
            tilt = -segment->oscillatedAngleZ;
            g_osageHairDeltaSuppressed = 0;
            delta = -delta;
#if defined(SHENMUE_S1_SHC)
            if ((g_osageHairDelta > 1e-06f && model->position.y < -0.049999998f) || (g_osageHairDelta < -1e-06f && model->position.y > 0.049999998f)) {
#else
            if ((g_osageHairDelta > 1e-06f && model->scale.z < -0.049999998f) || (g_osageHairDelta < -1e-06f && model->scale.z > 0.049999998f)) {
#endif
                delta = 0.0f;
                g_osageHairDeltaSuppressed = 1;
            }
        }
        (&segment->rotation.x)[axis] = (&model->rotation.x)[axis] + (((int32_t)((tilt * 8192.0f) / 45.0f)) & 0xffff);
        if (delta > 1e-06f || delta < -1e-06f)
            (&segment->rotation.x)[axis] += (((int32_t)((delta * 245760.0f) / 45.0f)) & 0xffff);
        break;
    }
    case SHEN_NAME4('Y', 'A', 'A', '\0'):
        segment->rotation.x = model->rotation.x + (((int32_t)((segment->oscillatedAngleX * 8192.0f) / 45.0f)) & 0xffff);
        segment->rotation.y = model->rotation.y;
        segment->rotation.z = model->rotation.z + (((int32_t)((segment->oscillatedAngleZ * 8192.0f) / 45.0f)) & 0xffff);
        if (!(segment->linkFlags & 0x1f)) {
            int32_t yaw = work->referenceAngles[1] - work->referenceAngles[0];
            yaw = (yaw & 0x8000) ? (yaw | 0xffff0000) : (yaw & 0xffff);
            if (yaw > 0) {
                int32_t *pitch = &segment->rotation.x;
                *pitch -= yaw / 2;
            }
        }
        break;
    default:
        segment->rotation.x = model->rotation.x + (((int32_t)((segment->oscillatedAngleX * 8192.0f) / 45.0f)) & 0xffff);
        segment->rotation.y = model->rotation.y;
        segment->rotation.z = model->rotation.z + (((int32_t)((segment->oscillatedAngleZ * 8192.0f) / 45.0f)) & 0xffff);
        break;
    }
    OSAG_ApplyEulerTransform(model, segment);
}
#if defined(SHENMUE_S1_SHC)
#undef ClearWindPhases
#endif
#endif

#endif
