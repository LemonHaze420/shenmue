#include "shenmue_dc.h"
#include "s1/osage_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "platform/dc/sdk_dc.h"

#if !SHENMUE_IS_S1
static void ShiftHistory(OsageSegment *segment) {
    int16_t index;
    for (index = 15; index >= 0; --index)
        segment->u.history[index] = index >= 2 ? segment->u.history[index - 2] : index ? ((OsageSegmentPairs *)(segment))->pairs[0].y : ((OsageSegmentPairs *)(segment))->pairs[0].x;
}

static void DecayPhases(OsageSegment *segment, float first, float second, float decay) {
    if (segment->windPhaseX > first) {
        segment->windPhaseX -= g_osageFrameDelta * decay;
        if (segment->windPhaseX < 0.0f)
            segment->windPhaseX = 0.0f;
    } else {
        segment->windPhaseX = first;
    }
    if (segment->windPhaseZ > second) {
        segment->windPhaseZ -= g_osageFrameDelta * decay;
        if (segment->windPhaseZ < 0.0f)
            segment->windPhaseZ = 0.0f;
    } else {
        segment->windPhaseZ = second;
    }
}

static void OscillateDownward(OsageSegment *segment) {
    const uint16_t first = ((uint16_t)(((int32_t)((segment->angleX * 8192.0f) / 45.0f))));
    const uint16_t second = ((uint16_t)(((int32_t)((segment->angleZ * 8192.0f) / 45.0f))));
    ((OsageSegmentPairs *)(segment))->pairs[0].x = njSin(first) * segment->windPhaseX;
    if (((OsageSegmentPairs *)(segment))->pairs[0].x > 0.0f)
        ((OsageSegmentPairs *)(segment))->pairs[0].x = -((OsageSegmentPairs *)(segment))->pairs[0].x;
    ((OsageSegmentPairs *)(segment))->pairs[0].y = njSin(second) * segment->windPhaseZ;
}

static bool TestRanges(OsageSegment *segment, Mt5Object *model, const Mt5Object *endpoint, float pitch, const uint8_t *ranges, int32_t count) {
    int32_t index;
    for (index = 0; index < count; ++index) {
        if (OSAG_TestProjectedEndpoint(pitch, ((OsageSegmentPairs *)(segment))->pairs[0].y, 1.0f, 0.01f, segment->owner->collisionPoints + ranges[index * 2],
                ranges[index * 2 + 1], segment, model, endpoint))
            return true;
    }
    return false;
}

static void ResolveDownward(OsageSegment *segment, Mt5Object *model, const Mt5Object *endpoint, float *pitch, const uint8_t *ranges, int32_t count) {
    bool collides;
    bool finished;
    if (!TestRanges(segment, model, endpoint, (*pitch), ranges, count))
        return;
    segment->updateFlags |= 1U;

    do {
        collides = TestRanges(segment, model, endpoint, (*pitch), ranges, count);
        if (collides) {
            (*pitch) -= 10.0f;
            if ((*pitch) < -120.0f)
                collides = false;
        }
    } while (collides);
    finished = false;
    do {
        if (TestRanges(segment, model, endpoint, (*pitch), ranges, count)) {
            finished = true;
        } else {
            (*pitch) += 1.0f;
            if ((*pitch) > 0.0f)
                finished = true;
        }
    } while (!finished);
    do {
        collides = TestRanges(segment, model, endpoint, (*pitch), ranges, count);
        if (collides) {
            (*pitch) -= 0.099999994f;
            if ((*pitch) < -120.0f)
                collides = false;
        }
    } while (collides);
}
#endif

#if SHENMUE_IS_S1
void OSAG_UpdateBodyChain(OsageSegment *segment, Mt5Object *model) {
    int16_t collides;
    int16_t index;
    int16_t first;
    int16_t second;
    float length;
    float tolerance;
    float pitch;
    float roll;
    Vector3 position;
    OsageWork *const owner = segment->owner;
    const Mt5Object *endpoint;
    if (!model->child)
        endpoint = model;
    else
        endpoint = model->child;
    OSAG_SetBaseRotation(segment, 2, 0x8000);
    OSAG_UpdateLocalEndpoint(segment, model);
    for (index = 8; index > 0; --index) {
        ((OsageSegmentPairs *)(segment))->pairs[index].x = ((OsageSegmentPairs *)(segment))->pairs[index - 1].x;
        ((OsageSegmentPairs *)(segment))->pairs[index].y = ((OsageSegmentPairs *)(segment))->pairs[index - 1].y;
    }
    if (!(segment->linkFlags & 0x1fU)) {
        float firstPhase;
        float secondPhase;
        float decay;
        firstPhase = secondPhase = OSAG_GetMotionMagnitude(segment);
        switch (owner->imageName) {
        case SHEN_NAME4('H', 'G', 'C', '\0'):
            firstPhase *= 12.0f;
            if (firstPhase > 30.0f)
                firstPhase = 30.0f;
            secondPhase *= 9.0f;
            if (secondPhase > 30.0f)
                secondPhase = 30.0f;
            decay = 0.2f;
            break;
        default:
            firstPhase *= 4.0f;
            if (firstPhase > 20.0f)
                firstPhase = 20.0f;
            secondPhase *= 3.0f;
            if (secondPhase > 20.0f)
                secondPhase = 20.0f;
            decay = 0.29999999f;
            break;
        }
        if (segment->windPhaseX > firstPhase) {
            if ((segment->windPhaseX -= g_osageFrameDelta * decay) < 0.0f)
                segment->windPhaseX = 0.0f;
        } else {
            segment->windPhaseX = firstPhase;
        }
        if (segment->windPhaseZ > secondPhase) {
            if ((segment->windPhaseZ -= g_osageFrameDelta * decay) < 0.0f)
                segment->windPhaseZ = 0.0f;
        } else {
            segment->windPhaseZ = secondPhase;
        }
        OSAG_AdvanceAngles(segment, 15.0f, -20.0f);
        if ((((OsageSegmentPairs *)(segment))->pairs[0].x = njSin(((int32_t)((segment->angleX * 8192.0f) / 45.0f) & 0xffff)) * segment->windPhaseX) > 0.0f)
            ((OsageSegmentPairs *)(segment))->pairs[0].x = -((OsageSegmentPairs *)(segment))->pairs[0].x;
        ((OsageSegmentPairs *)(segment))->pairs[0].y = njSin(((int32_t)((segment->angleZ * 8192.0f) / 45.0f) & 0xffff)) * segment->windPhaseZ;
    } else {
        const OsageSegmentPairs *const parent = (const OsageSegmentPairs *)segment->parent;
        switch (owner->imageName) {
        case SHEN_NAME4('T', 'O', 'G', '\0'):
            first = 2;
            second = 1;
            break;
        case SHEN_NAME4('J', 'K', 'A', '\0'):
        case SHEN_NAME4('I', 'W', 'A', '\0'):
        case SHEN_NAME4('J', 'K', 'B', '\0'):
        case SHEN_NAME4('F', 'U', 'B', '\0'):
        case SHEN_NAME4('H', 'G', 'C', '\0'):
        case SHEN_NAME4('F', 'U', 'C', '\0'):
        case SHEN_NAME4('F', 'U', 'D', '\0'):
        case SHEN_NAME4('F', 'U', 'K', '\0'):
        case SHEN_NAME4('I', 'W', 'O', '\0'):
            first = 3;
            second = 2;
            break;
        default:
            first = second = 5;
            break;
        }
        ((OsageSegmentPairs *)(segment))->pairs[0].x = parent->pairs[first].x;
        ((OsageSegmentPairs *)(segment))->pairs[0].y = parent->pairs[second].y;
    }
    length = 1.0f;
    tolerance = 0.01f;
    pitch = ((OsageSegmentPairs *)(segment))->pairs[0].x;
    roll = ((OsageSegmentPairs *)(segment))->pairs[0].y;
    segment->rotation.x = ((int32_t)((pitch * 8192.0f) / 45.0f) & 0xffff);
    segment->rotation.y = segment->baseRotation;
    segment->rotation.z = ((int32_t)((roll * 8192.0f) / 45.0f) & 0xffff);
    OSAG_ProjectEndpoint(pitch, length, segment, model, endpoint, &position);
    if (ResolveSphereChainPoint(owner->collisionPoints + 20, &position, 4, tolerance) || ResolveSphereChainPoint(owner->collisionPoints + 24, &position, 2, tolerance)
        || ResolveSphereChainPoint(owner->collisionPoints + 26, &position, 2, tolerance)) {
        segment->updateFlags |= 1U;
        collides = true;
        while (collides) {
            OSAG_ProjectEndpoint(pitch, length, segment, model, endpoint, &position);
            if (ResolveSphereChainPoint(owner->collisionPoints + 20, &position, 4, tolerance) || ResolveSphereChainPoint(owner->collisionPoints + 24, &position, 2, tolerance)
                || ResolveSphereChainPoint(owner->collisionPoints + 26, &position, 2, tolerance)) {
                if ((pitch -= 10.0f) < -120.0f)
                    collides = false;
            } else {
                collides = false;
            }
        }
        while (!collides) {
            OSAG_ProjectEndpoint(pitch, length, segment, model, endpoint, &position);
            if (ResolveSphereChainPoint(owner->collisionPoints + 20, &position, 4, tolerance) || ResolveSphereChainPoint(owner->collisionPoints + 24, &position, 2, tolerance)
                || ResolveSphereChainPoint(owner->collisionPoints + 26, &position, 2, tolerance)) {
                collides = true;
            } else {
                pitch += 1.0f;
                if (pitch > 0.0f)
                    collides = true;
            }
        }
        while (collides) {
            OSAG_ProjectEndpoint(pitch, length, segment, model, endpoint, &position);
            if (ResolveSphereChainPoint(owner->collisionPoints + 20, &position, 4, tolerance) || ResolveSphereChainPoint(owner->collisionPoints + 24, &position, 2, tolerance)
                || ResolveSphereChainPoint(owner->collisionPoints + 26, &position, 2, tolerance)) {
                if ((pitch -= 0.099999995f) < -120.0f)
                    collides = false;
            } else {
                collides = false;
            }
        }
    }
}
#else
void OSAG_UpdateBodyChain(OsageSegment *segment, Mt5Object *model) {
    float pitch;
    const Mt5Object *const endpoint = model->child ? model->child : model;
    OSAG_SetBaseRotation(segment, 2, 0x8000);
    OSAG_UpdateLocalEndpoint(segment, model);
    ShiftHistory(segment);
    if (!(segment->linkFlags & 0x1fU)) {
        const float motion = OSAG_GetMotionMagnitude(segment);
        const bool alternate = segment->owner->imageName == SHEN_NAME4('H', 'G', 'C', '\0');
        float first = motion * (alternate ? 12.0f : 4.0f);
        float second = motion * (alternate ? 9.0f : 3.0f);
        const float maximum = alternate ? 30.0f : 20.0f;
        if (first > maximum)
            first = maximum;
        if (second > maximum)
            second = maximum;
        DecayPhases(segment, first, second, u32AsFloat(alternate ? 0x3e4cccccU : 0x3e999999U));
        OSAG_AdvanceAngles(segment, 15.0f, -20.0f);
        OscillateDownward(segment);
    } else {
        int32_t first;
        int32_t second;
        switch (segment->owner->imageName) {
        case SHEN_NAME4('J', 'K', 'A', '\0'):
        case SHEN_NAME4('I', 'W', 'A', '\0'):
        case SHEN_NAME4('J', 'K', 'B', '\0'):
        case SHEN_NAME4('F', 'U', 'B', '\0'):
        case SHEN_NAME4('H', 'G', 'C', '\0'):
        case SHEN_NAME4('F', 'U', 'C', '\0'):
        case SHEN_NAME4('F', 'U', 'D', '\0'):
        case SHEN_NAME4('F', 'U', 'K', '\0'):
            first = 4;
            second = 3;
            break;
        case SHEN_NAME4('T', 'O', 'G', '\0'):
            first = 2;
            second = 1;
            break;
        default:
            first = 8;
            second = 9;
            break;
        }
        ((OsageSegmentPairs *)(segment))->pairs[0].x = segment->parent->u.history[first];
        ((OsageSegmentPairs *)(segment))->pairs[0].y = segment->parent->u.history[second];
    }
    pitch = ((OsageSegmentPairs *)(segment))->pairs[0].x;
    {
    constexpr uint8_t ranges[] = {20, 4, 24, 2, 26, 2};
    ResolveDownward(segment, model, endpoint, &pitch, ranges, 3);
}
}
#endif

#if SHENMUE_IS_S1
void OSAG_UpdateAccessory(OsageSegment *segment, Mt5Object *model) {
    int16_t collides;
    int16_t index;
    int32_t previousYaw;
    int32_t delta;
    float maximumPitch;
    float tolerance;
    float length;
    float pitch;
    float roll;
    Vector3 position;
    OsageWork *owner;
    const Mt5Object *endpoint;
    endpoint = model->child;
    owner = segment->owner;
    if (!endpoint)
        endpoint = model;
    previousYaw = (uint16_t)segment->baseRotation;
    OSAG_SetBaseRotation(segment, 1, 0x8000);
    OSAG_UpdateLocalEndpoint(segment, model);
    for (index = 8; index > 0; --index) {
        ((OsageSegmentPairs *)(segment))->pairs[index].x = ((OsageSegmentPairs *)(segment))->pairs[index - 1].x;
        ((OsageSegmentPairs *)(segment))->pairs[index].y = ((OsageSegmentPairs *)(segment))->pairs[index - 1].y;
    }
    if (!(segment->linkFlags & 0x1fU)) {
        float first;
        float second;
        first = second = OSAG_GetMotionMagnitude(segment);
        first *= 4.0f;
        if (first > 20.0f)
            first = 20.0f;
        second *= 3.0f;
        if (second > 20.0f)
            second = 20.0f;
        if (segment->windPhaseX > first) {
            if ((segment->windPhaseX -= g_osageFrameDelta * 0.29999999f) < 0.0f)
                segment->windPhaseX = 0.0f;
        } else {
            segment->windPhaseX = first;
        }
        if (segment->windPhaseZ > second) {
            if ((segment->windPhaseZ -= g_osageFrameDelta * 0.29999999f) < 0.0f)
                segment->windPhaseZ = 0.0f;
        } else {
            segment->windPhaseZ = second;
        }
        OSAG_AdvanceAngles(segment, 15.0f, -20.0f);
        if ((((OsageSegmentPairs *)(segment))->pairs[0].x = njSin(((int32_t)((segment->angleX * 8192.0f) / 45.0f) & 0xffff)) * segment->windPhaseX) > 0.0f)
            ((OsageSegmentPairs *)(segment))->pairs[0].x = -((OsageSegmentPairs *)(segment))->pairs[0].x;
        ((OsageSegmentPairs *)(segment))->pairs[0].y = njSin(((int32_t)((segment->angleZ * 8192.0f) / 45.0f) & 0xffff)) * segment->windPhaseZ;
    } else {
        const OsageSegment *parent = segment->parent;
        ((OsageSegmentPairs *)(segment))->pairs[0].x = parent->u.history[8];
        ((OsageSegmentPairs *)(segment))->pairs[0].y = parent->u.history[9];
    }
    maximumPitch = 0.0f;
    tolerance = 0.015f;
    length = 1.0f;
    pitch = ((OsageSegmentPairs *)(segment))->pairs[0].x;
    roll = ((OsageSegmentPairs *)(segment))->pairs[0].y;
    switch (owner->imageName) {
    case SHEN_NAME4('Z', 'Z', 'E', '\0'):
        if (owner->collisionPoints[24].y < owner->collisionPoints[25].y) {
            switch (segment->linkFlags & 0x1f) {
            case 0:
                delta = 0x1555;
                break;
            case 1:
                delta = 0x1c71;
                break;
            default:
                delta = 0x1555;
                break;
            }
            if (segment->linkFlags & 0x20U)
                delta = -delta;
            segment->baseRotation += delta;
        }
        break;
    case SHEN_NAME4('T', 'O', 'S', '\0'):
        if ((segment->linkFlags & 0x1f) < 2)
            maximumPitch = 90.0f;
        break;
    }
    delta = (uint16_t)segment->baseRotation - previousYaw;
    if (delta > 182 || delta < -182) {
        delta /= 10;
    } else if (delta > 18) {
        delta = 18;
    } else if (delta < -18) {
        delta = -18;
    }
    segment->baseRotation = previousYaw + delta;
    {
        int32_t *angle = &segment->rotation.x;
        *angle = (int32_t)((pitch * 8192.0f) / 45.0f) & 0xffff;
    }
    segment->rotation.y = segment->baseRotation;
    segment->rotation.z = (int32_t)((roll * 8192.0f) / 45.0f) & 0xffff;
    OSAG_ProjectEndpoint(pitch, length, segment, model, endpoint, &position);
    if (ResolveSphereChainPoint(owner->collisionPoints + 16, &position, 2, tolerance) || ResolveSphereChainPoint(owner->collisionPoints + 18, &position, 2, tolerance)) {
        segment->updateFlags |= 1U;
        collides = true;
        while (collides) {
            OSAG_ProjectEndpoint(pitch, length, segment, model, endpoint, &position);
            if (ResolveSphereChainPoint(owner->collisionPoints + 16, &position, 2, tolerance)
                || ResolveSphereChainPoint(owner->collisionPoints + 18, &position, 2, tolerance)) {
                if ((pitch += 10.0f) > maximumPitch)
                    collides = false;
            } else {
                collides = false;
            }
        }
        while (!collides) {
            OSAG_ProjectEndpoint(pitch, length, segment, model, endpoint, &position);
            if (ResolveSphereChainPoint(owner->collisionPoints + 16, &position, 2, tolerance)
                || ResolveSphereChainPoint(owner->collisionPoints + 18, &position, 2, tolerance)) {
                collides = true;
            } else {
                pitch -= 1.0f;
                if (pitch < -120.0f)
                    collides = true;
            }
        }
        while (collides) {
            OSAG_ProjectEndpoint(pitch, length, segment, model, endpoint, &position);
            if (ResolveSphereChainPoint(owner->collisionPoints + 16, &position, 2, tolerance)
                || ResolveSphereChainPoint(owner->collisionPoints + 18, &position, 2, tolerance)) {
                if ((pitch += 0.099999995f) > maximumPitch)
                    collides = false;
            } else {
                collides = false;
            }
        }
    }
    if (maximumPitch > 0.0f) {
        OSAG_ProjectEndpoint(pitch, length, segment, model, endpoint, &position);
        while (!ResolveSphereChainPoint(owner->collisionPoints + 4, &position, 4, tolerance)
            && !ResolveSphereChainPoint(owner->collisionPoints + 8, &position, 2, tolerance)
            && !ResolveSphereChainPoint(owner->collisionPoints + 10, &position, 2, tolerance)
            && !ResolveSphereChainPoint(owner->collisionPoints + 20, &position, 4, tolerance)
            && !ResolveSphereChainPoint(owner->collisionPoints + 24, &position, 2, tolerance)
            && !ResolveSphereChainPoint(owner->collisionPoints + 26, &position, 2, tolerance)) {
            pitch += 10.0f;
            if (pitch > maximumPitch)
                break;
        }
    }
    OSAG_ProjectEndpoint(pitch, length, segment, model, endpoint, &position);
    if (ResolveSphereChainPoint(owner->collisionPoints + 4, &position, 4, tolerance) || ResolveSphereChainPoint(owner->collisionPoints + 8, &position, 2, tolerance)
        || ResolveSphereChainPoint(owner->collisionPoints + 10, &position, 2, tolerance) || ResolveSphereChainPoint(owner->collisionPoints + 20, &position, 4, tolerance)
        || ResolveSphereChainPoint(owner->collisionPoints + 24, &position, 2, tolerance) || ResolveSphereChainPoint(owner->collisionPoints + 26, &position, 2, tolerance)) {
        segment->updateFlags |= 1U;
        collides = true;
        while (collides) {
            OSAG_ProjectEndpoint(pitch, length, segment, model, endpoint, &position);
            if (ResolveSphereChainPoint(owner->collisionPoints + 4, &position, 4, tolerance)
                || ResolveSphereChainPoint(owner->collisionPoints + 8, &position, 2, tolerance)
                || ResolveSphereChainPoint(owner->collisionPoints + 10, &position, 2, tolerance)
                || ResolveSphereChainPoint(owner->collisionPoints + 20, &position, 4, tolerance)
                || ResolveSphereChainPoint(owner->collisionPoints + 24, &position, 2, tolerance)
                || ResolveSphereChainPoint(owner->collisionPoints + 26, &position, 2, tolerance)) {
                if ((pitch -= 10.0f) < -120.0f)
                    collides = false;
            } else {
                collides = false;
            }
        }
        while (!collides) {
            OSAG_ProjectEndpoint(pitch, length, segment, model, endpoint, &position);
            if (ResolveSphereChainPoint(owner->collisionPoints + 4, &position, 4, tolerance)
                || ResolveSphereChainPoint(owner->collisionPoints + 8, &position, 2, tolerance)
                || ResolveSphereChainPoint(owner->collisionPoints + 10, &position, 2, tolerance)
                || ResolveSphereChainPoint(owner->collisionPoints + 20, &position, 4, tolerance)
                || ResolveSphereChainPoint(owner->collisionPoints + 24, &position, 2, tolerance)
                || ResolveSphereChainPoint(owner->collisionPoints + 26, &position, 2, tolerance)) {
                collides = true;
            } else {
                pitch += 1.0f;
                if (pitch > maximumPitch)
                    collides = true;
            }
        }
        while (collides) {
            OSAG_ProjectEndpoint(pitch, length, segment, model, endpoint, &position);
            if (ResolveSphereChainPoint(owner->collisionPoints + 4, &position, 4, tolerance)
                || ResolveSphereChainPoint(owner->collisionPoints + 8, &position, 2, tolerance)
                || ResolveSphereChainPoint(owner->collisionPoints + 10, &position, 2, tolerance)
                || ResolveSphereChainPoint(owner->collisionPoints + 20, &position, 4, tolerance)
                || ResolveSphereChainPoint(owner->collisionPoints + 24, &position, 2, tolerance)
                || ResolveSphereChainPoint(owner->collisionPoints + 26, &position, 2, tolerance)) {
                if ((pitch -= 0.099999995f) < -120.0f)
                    collides = false;
            } else {
                collides = false;
            }
        }
    }
}
#else
void OSAG_UpdateAccessory(OsageSegment *segment, Mt5Object *model) {
    float pitch;
    const Mt5Object *const endpoint = model->child ? model->child : model;
    OSAG_SetBaseRotation(segment, 1, 0x8000);
    OSAG_UpdateLocalEndpoint(segment, model);
    ShiftHistory(segment);
    if (!(segment->linkFlags & 0x1fU)) {
        const float motion = OSAG_GetMotionMagnitude(segment);
        float first = motion * 4.0f;
        float second = motion * 3.0f;
        if (first > 20.0f)
            first = 20.0f;
        if (second > 20.0f)
            second = 20.0f;
        DecayPhases(segment, first, second, 0.29999998f);
        OSAG_AdvanceAngles(segment, 15.0f, -20.0f);
        OscillateDownward(segment);
    } else {
        ((OsageSegmentPairs *)(segment))->pairs[0].x = segment->parent->u.history[8];
        ((OsageSegmentPairs *)(segment))->pairs[0].y = segment->parent->u.history[9];
    }
    pitch = ((OsageSegmentPairs *)(segment))->pairs[0].x;
    {
    {
    constexpr uint8_t upperRanges[] = {16, 2, 18, 2};
    if (TestRanges(segment, model, endpoint, pitch, upperRanges, 2)) {
        bool collides;
        bool finished;
        segment->updateFlags |= 1U;

        do {
            collides = TestRanges(segment, model, endpoint, pitch, upperRanges, 2);
            if (collides) {
                pitch += 10.0f;
                if (pitch > 0.0f)
                    collides = false;
            }
        } while (collides);
        finished = false;
        do {
            if (TestRanges(segment, model, endpoint, pitch, upperRanges, 2)) {
                finished = true;
            } else {
                pitch -= 1.0f;
                if (pitch < -120.0f)
                    finished = true;
            }
        } while (!finished);
        do {
            collides = TestRanges(segment, model, endpoint, pitch, upperRanges, 2);
            if (collides) {
                pitch += 0.099999994f;
                if (pitch > 0.0f)
                    collides = false;
            }
        } while (collides);
    }
    {
constexpr uint8_t ranges[] = {4, 4, 20, 4, 24, 2, 26, 2};
    ResolveDownward(segment, model, endpoint, &pitch, ranges, 4);

}
}
}
}

#endif
#endif
