#include "shenmue_dc.h"
#include "s1/osage_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/collision_dc.h"
#include <mathf.h>

static uint16_t DegreesToAngle(float value) {
    return ((uint16_t)(((int32_t)((value * 8192.0f) / 45.0f))));
}

#if SHENMUE_IS_DEMO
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

#else
static OsageHairTuning HairTuning(OsageSegment *segment, const Mt5Object *model) {
    const uint8_t chain = segment->linkFlags & 0x1fU;
    const float small = 0.0009999999f;
    const float half = 0.005f;
    const float ordinary = 0.01f;
    const float medium = 0.015f;
    const float large = 0.024999999f;
    const float damp = 0.79999995f;
    float length = 1.0f;
    float gravity = ordinary;
    float tolerance = small;
    float damping = damp;
    int16_t mode = 0;
    OsageHairTuning result;
    switch (segment->owner->imageName) {
    case SHEN_NAME4('X', '6', '2', '\0'):
        gravity = 0.02f;
        tolerance = chain ? half : ordinary;
        damping = 0.7f;
        break;
    case SHEN_NAME4('S', 'I', 'A', '\0'):
    case SHEN_NAME4('T', 'W', 'A', '\0'):
    case SHEN_NAME4('M', 'I', 'H', '\0'):
        gravity = 0.02f;
        tolerance = ordinary;
        damping = 0.7f;
        break;
    case SHEN_NAME4('G', 'K', 'B', '\0'):
    case SHEN_NAME4('K', 'A', 'O', '\0'):
    case SHEN_NAME4('T', 'H', 'S', '\0'):
    case SHEN_NAME4('J', 'O', 'J', 'L'):
        length = 1.1999999f;
        gravity = large;
        damping = 0.9f;
        break;
    case SHEN_NAME4('H', 'S', 'B', '\0'):
    case SHEN_NAME4('K', 'H', 'Y', '\0'):
        length = 1.5f;
        gravity = large;
        tolerance = ordinary;
        damping = 0.75f;
        break;
    case SHEN_NAME4('A', 'M', 'E', '\0'):
    case SHEN_NAME4('A', 'M', 'G', '\0'):
        length = (segment->linkFlags & 1U) ? 0.75f : 1.25f;
        gravity = medium;
        tolerance = medium;
        damping = 0.75f;
        break;
    case SHEN_NAME4('M', 'M', 'E', '\0'):
    case SHEN_NAME4('F', 'R', 'O', '\0'):
        length = 2.5f;
        gravity = medium;
        tolerance = large;
        break;
    case SHEN_NAME4('H', 'P', 'E', '\0'):
        length = 1.0999999f;
        gravity = 0.02f;
        tolerance = ordinary;
        damping = 0.7f;
        break;
    case SHEN_NAME4('S', 'Y', 'E', '\0'):
    case SHEN_NAME4('S', 'Y', 'J', '\0'):
    case SHEN_NAME4('S', 'Y', 'P', '\0'):
        gravity = medium;
        tolerance = 0.0019999999f;
        damping = 0.84999996f;
        mode = chain ? 0 : 2;
        break;
    case SHEN_NAME4('S', 'I', 'H', '\0'):
    case SHEN_NAME4('S', 'I', 'N', '\0'):
    case SHEN_NAME4('S', 'I', 'X', '\0'):
    case SHEN_NAME4('S', 'I', 'Y', '\0'):
        length = chain == 0 ? 3.5f : chain == 1 ? 2.3999999f : chain == 2 ? 1.3f : 1.6999999f;
        gravity = 0.012999999f;
        tolerance = half;
        break;
    case SHEN_NAME4('Y', 'Y', 'I', '\0'):
    case SHEN_NAME4('A', 'C', 'S', '\0'):
        length = model->child ? 1.0999999f : 0.5f;
        gravity = medium;
        tolerance = model->child ? ordinary : half;
        damping = 0.84999996f;
        break;
    case SHEN_NAME4('C', 'H', 'J', '\0'):
        length = chain ? 1.0f : 0.75f;
        gravity = large;
        tolerance = chain ? half : ordinary;
        break;
    case SHEN_NAME4('K', 'O', 'K', '\0'):
        length = 1.5f;
        gravity = large;
        tolerance = ordinary;
        damping = 0.59999996f;
        switch (chain) {
        case 0:
            length = damp;
            tolerance = medium;
            mode = 2;
            break;
        case 1:
            length = 1.0f;
            mode = 2;
            break;
        case 2:
            length = 1.1999999f;
            gravity = 0.034999996f;
            break;
        case 3:
            gravity = 0.03f;
            break;
        }
        if (chain) {
            segment->motionMagnitude = segment->parent->motionMagnitude;
            if (segment->motionMagnitude > 4.0f)
                gravity = 0.7f;
        }
        break;
    case SHEN_NAME4('R', 'E', 'N', '\0'):
        length = chain ? 1.0999999f : 1.0f;
        gravity = large;
        tolerance = chain ? 0.0019999999f : ordinary;
        damping = 0.75f;
        mode = chain ? 0 : 1;
        break;
    case SHEN_NAME4('H', 'G', 'R', '\0'):
    case SHEN_NAME4('M', 'G', 'R', '\0'):
        length = chain <= 1 ? 1.5f : chain <= 3 ? 1.6999999f : chain == 4 ? 1.3f : 1.0999999f;
        gravity = ordinary;
        tolerance = ordinary;
        break;
    case SHEN_NAME4('H', 'P', 'X', '\0'):
        length = (segment->linkFlags & 0x40U) ? 1.5f : 10.0f;
        gravity = large;
        tolerance = medium;
        damping = 0.65f;
        mode = 2;
        break;
    case SHEN_NAME4('H', 'P', 'Y', '\0'):
        length = 1.5999999f;
        gravity = medium;
        damping = 0.75f;
        break;
    case SHEN_NAME4('H', 'H', 'M', '\0'):
    case SHEN_NAME4('H', 'H', 'N', '\0'):
    case SHEN_NAME4('H', 'H', 'T', '\0'):
    case SHEN_NAME4('H', 'H', 'Y', '\0'):
        OSAG_SetBaseRotation(segment, (segment->linkFlags & 0x20U) ? 4 : 3, 0x8000);
        length = 1.1999999f;
        gravity = 0.03f;
        tolerance = medium;
        damping = 0.7f;
        break;
    case SHEN_NAME4('J', 'O', 'J', 'M'):
        length = 1.1999999f;
        gravity = 0.0055f;
        tolerance = large;
        damping = 0.84999996f;
        break;
    }
    result.lengthScale = length;
    result.gravity = gravity;
    result.collisionTolerance = tolerance;
    result.damping = damping;
    result.mode = mode;
    return result;
}
#endif

static bool UsesMotionOffset(uint32_t image) {
    switch (image) {
    case SHEN_NAME4('S', 'I', 'H', '\0'):
    case SHEN_NAME4('S', 'I', 'N', '\0'):
    case SHEN_NAME4('H', 'G', 'R', '\0'):
#if SHENMUE_IS_S1
    case SHEN_NAME4('M', 'G', 'R', '\0'):
#endif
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
#if SHENMUE_IS_S1
        (*velocity) = -((*velocity) < 0.0f ? -(*velocity) : (*velocity));
#else
        (*velocity) = -SHEN_FABS((*velocity));
#endif
#if SHENMUE_IS_S1
        if ((*velocity) < 1e-06f && (*velocity) > -1e-06f)
#else
        if ((*velocity) == 0.0f)
#endif
            (*velocity) = -acceleration;
    } else if ((*position) < -limit) {
        const float positive = acceleration < 0.0f ? -acceleration : acceleration;
        (*velocity) = RandomFloat() * positive;
#if SHENMUE_IS_S1
        if ((*velocity) < 1e-06f && (*velocity) > -1e-06f)
#else
        if ((*velocity) == 0.0f)
#endif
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
#if SHENMUE_IS_S1
    if (!(control > 1e-06f))
#else
    if (!(control > 0.0f))
#endif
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

#if SHENMUE_IS_DEMO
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
#else
static bool TestHairPitch(OsageSegment *segment, Mt5Object *model, const Mt5Object *endpoint, const OsageHairTuning *tuning, float pitch) {
    Vector3 position;
    OSAG_ProjectEndpoint(pitch, tuning->lengthScale, segment, model, endpoint, &position);
    return ResolveSphereChainPoint(segment->owner->collisionPoints + 4, &position, 4, tuning->collisionTolerance);
}

static void UpdatePitchMode(OsageSegment *segment, Mt5Object *model, const Mt5Object *endpoint, const OsageHairTuning *tuning) {
    float target;
    float pitch;
    OSAG_GetMotionMagnitude(segment);
    target = segment->motionMagnitude * 12.0f;
    if (target > 50.0f)
        target = 50.0f;
    OSAG_ApproachWindPhases(segment, 5.0f, 0.0f, target, 0.0f);
    OSAG_AdvanceAngles(segment, 20.0f, 0.0f);
    pitch = SHEN_FMA(0.099999994f, njSin(DegreesToAngle(segment->angleX)), 1.0f) * segment->windPhaseX;
    if (pitch < 0.0f)
        pitch = 0.0f;
    segment->rotation.x = DegreesToAngle(pitch);
    segment->rotation.y = segment->baseRotation;
    segment->rotation.z = 0;
    if (!TestHairPitch(segment, model, endpoint, tuning, pitch))
        return;
    for (;;) {
        bool finished;
        if (!TestHairPitch(segment, model, endpoint, tuning, pitch))
            break;
        pitch += 10.0f;
        finished = pitch > 120.0f;
        if (finished)
            pitch = 120.0f;
        segment->updateFlags |= 1U;
        if (finished)
            break;
    }
    for (;;) {
        if (TestHairPitch(segment, model, endpoint, tuning, pitch)) {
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
        if (!TestHairPitch(segment, model, endpoint, tuning, pitch))
            break;
        pitch += 0.099999994f;
        if (pitch > 120.0f) {
            pitch = 120.0f;
            break;
        }
    }
}
#endif

void OSAG_UpdateHair(OsageSegment *segment, Mt5Object *model) {
    OsageHairTuning tuning;
    Vector3 oldAnchor;
    bool external;
    Vector3 anchor;
    Vector3 previous;
    Vector3 candidate;
    const Vector3 *part;
    float length;
    bool adjusted;
    const Mt5Object *const endpoint = model->child ? model->child : model;
    OSAG_SetBaseRotation(segment, 0, 0x8000);
    tuning = HairTuning(segment, model);
    oldAnchor = segment->localEndpoint;
    OSAG_UpdateLocalEndpoint(segment, model);
    external = UsesMotionOffset(segment->owner->imageName);
    anchor = UpdateMotionOffset(segment, external);
    if (tuning.mode == 1) {
        segment->rotation = model->rotation;
        OSAG_ApplyEulerTransform(model, segment);
        return;
    }
    if (tuning.mode == 2) {
        UpdatePitchMode(segment, model, endpoint, &tuning);
        return;
    }
    previous = segment->worldEndpoint;

    if (segment->updateFlags & 0xf0U) {
        candidate.x = segment->localEndpoint.x - oldAnchor.x;
        candidate.y = segment->localEndpoint.y - oldAnchor.y + -0.099999994f;
        candidate.z = segment->localEndpoint.z - oldAnchor.z;
    } else {
        candidate.x = (previous.x - segment->previousEndpoint.x) * tuning.damping;
        candidate.y = previous.y - segment->previousEndpoint.y - g_osageFrameDelta * tuning.gravity;
        candidate.z = (previous.z - segment->previousEndpoint.z) * tuning.damping;
    }
    segment->previousEndpoint = previous;
    candidate.x += previous.x;
    candidate.y += previous.y;
    candidate.z += previous.z;
    if (g_osageGroundHeight < -10000.0f && !external)
        g_osageGroundHeight = MapProbe_UpdateIntersectionStateAtPoint(&candidate);
    if (g_osageGroundHeight > candidate.y) {
        candidate.y = g_osageGroundHeight;
        segment->updateFlags |= 1U;
    }
    part = &(endpoint->position);
    length = SHEN_SQRT(SHEN_FMA(part->z, part->z, SHEN_FMA(part->y, part->y, part->x * part->x))) * tuning.lengthScale;
    OSAG_SetEndpointLength(&anchor, &(candidate), length);
    if (segment->linkFlags & 0x1fU)
        OSAG_CoupleHairEndpoint(&segment->localEndpoint, &(candidate), &segment->parent->localEndpoint, length);
    if (segment->owner->imageName == SHEN_NAME4('R', 'E', 'N', '\0') && segment->child && !(segment->updateFlags & 0xf0U)) {
        float denominator;
        float projection;
        Vector3 direction;
        Vector3 offset;
        direction.x = segment->child->worldEndpoint.x - candidate.x;
        direction.y = segment->child->worldEndpoint.y - candidate.y;
        direction.z = segment->child->worldEndpoint.z - candidate.z;
        offset.x = segment->localEndpoint.x - candidate.x;
        offset.y = segment->localEndpoint.y - candidate.y;
        offset.z = segment->localEndpoint.z - candidate.z;
        denominator = SHEN_FMA(direction.z, direction.z, SHEN_FMA(direction.x, direction.x, direction.y * direction.y));
        projection = SHEN_FMA(direction.z, offset.z, SHEN_FMA(direction.x, offset.x, offset.y * direction.y)) / denominator;
        if (projection > -0.59999996f) {
            const float factor = 0.19999999f;
            candidate.x = SHEN_FMA(factor, direction.x, candidate.x);
            candidate.y = SHEN_FMA(factor, direction.y, candidate.y);
            candidate.z = SHEN_FMA(factor, direction.z, candidate.z);
            OSAG_SetEndpointLength(&segment->localEndpoint, &(candidate), length);
        }
    }
    adjusted = OSAG_ConstrainHairToBody(segment->owner->collisionPoints, &segment->localEndpoint, &(candidate), length, tuning.collisionTolerance);
    if (g_osageHasTargetCollision) {
        adjusted |= ResolveSphereChainPoint(g_osageTargetCollisionPoints + 16, &candidate, 2, tuning.collisionTolerance);
        OSAG_SetEndpointLength(&segment->localEndpoint, &(candidate), length);
        adjusted |= ResolveSphereChainPoint(g_osageTargetCollisionPoints + 18, &candidate, 2, tuning.collisionTolerance);
        OSAG_SetEndpointLength(&segment->localEndpoint, &(candidate), length);
    }
    if (adjusted)
        segment->updateFlags |= 1U;
    segment->worldEndpoint = candidate;
    njUnitMatrix(nullptr);
    OSAG_AlignEndpoint(&segment->localEndpoint, &candidate);
    njRotateY(nullptr, segment->baseRotation);
    model->transform = &segment->transform;
    GetMatrix(&segment->transform);
}

#endif
