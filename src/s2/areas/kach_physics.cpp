#include "s2/areas/area_kach.hpp"
#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/kach_tables.hpp"
#include <cmath>
namespace shenmue::s2 {
namespace {

#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void KachEvaluateMotion(const KachMotionState *state, float time, Vector3 *position) {
    position->x = state->position.x + time * state->velocity.x;
    position->y = state->position.y + time * state->velocity.y;
    position->z = state->position.z + time * state->velocity.z;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void KachConeNormal(const KachCone *cone, const Vector3 *position, Vector3 *normal) {
    float radius = __builtin_sqrtf(position->x * position->x + position->z * position->z);
    normal->y = 1.0f;
    normal->x = -cone->slope * position->x / radius;
    normal->z = -cone->slope * position->z / radius;
    radius = __builtin_sqrtf((normal->x * normal->x + normal->y * normal->y) + normal->z * normal->z);
    normal->x /= radius;
    normal->y /= radius;
    normal->z /= radius;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
static inline void KachNormalizeHorizontal(Vector3 *normal) {
    float radius = __builtin_sqrtf(normal->x * normal->x + normal->z * normal->z);
    normal->x /= radius;
    normal->y /= radius;
    normal->z /= radius;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void KachDiskNormal(const KachDisk *disk, const Vector3 *position, Vector3 *normal) {
    float radius;
    float x = position->x - disk->x;
    float z = position->z - disk->z;
    normal->x = x;
    normal->z = z;
    radius = __builtin_sqrtf(normal->x * normal->x + normal->z * normal->z);
    normal->y = radius / 10.0f;
    KachNormalizeHorizontal(normal);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void KachReflectVelocity(const Vector3 *normal, const Vector3 *velocity, float rebound, Vector3 *reflected) {
    Vector3 projected, tangent;
    float projection = (normal->x * velocity->x + normal->y * velocity->y) + normal->z * velocity->z;
    projected.x = normal->x * projection;
    projected.y = projection * normal->y;
    projected.z = projection * normal->z;
    tangent.x = velocity->x - projected.x;
    tangent.y = velocity->y - projected.y;
    tangent.z = velocity->z - projected.z;
    projected.x *= rebound;
    projected.y *= rebound;
    projected.z *= rebound;
    reflected->x = tangent.x - projected.x;
    reflected->y = tangent.y - projected.y;
    reflected->z = tangent.z - projected.z;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void KachProjectCone(Vector3 *position, const KachCone *cone) {
    float radius = __builtin_sqrtf(position->x * position->x + position->z * position->z);
    float y = position->y;
    float reach;
    SHENMUE_EVENT_USE(y);
    reach = (y - cone->height) / cone->slope;
    if (radius > reach || reach < 0.0f) {
        float height = radius * cone->slope + cone->height;
        float y = position->y;
        position->y = (height - y) + 0.0001f + y;
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
float KachImpactRoot(float a, float b, float c) {
    if (a == 0.0f) {
        if (b > 0.0f)
            return -c / (b + b);
    } else {
        float discriminant = b * b - a * c;
        if (!(discriminant < 0.0f)) {
            float root = __builtin_sqrtf(discriminant);
            float time = (-b + root) / a;
            float derivative;
            do {
                derivative = time * (a + a) + (b + b);
            } while (0);
            if (derivative < 0.0f)
                return (-b - root) / a;
            return time;
        }
    }
    return -1.0f;
}
#else
float ImpactRoot(float a, float b, float c) {
    if (a == 0)
        return b > 0 ? -(c / (b + b)) : -1;
    const float discriminant = b * b - a * c;
    if (discriminant < 0)
        return -1;
    const float root = std::sqrt(discriminant);
    const float time = (root - b) / a;
    return (a + a) * time + (b + b) < 0 ? (-b - root) / a : time;
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
float ConeImpact(const KachMotionState &state, const KachCone &cone) {
    const auto &p = state.position;
    const auto &v = state.velocity;
    const float y = p.y - cone.height, square = cone.slope * cone.slope;
    return ImpactRoot((v.x * v.x + v.z * v.z) * square - v.y * v.y, (v.x * p.x + v.z * p.z) * square - v.y * y, (p.x * p.x + p.z * p.z) * square - y * y);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
int KachIsOutsideDisk(const KachDisk *disk, const Vector3 *position) {
    struct {
        float x, z;
    } difference;
    difference.x = position->x - disk->x;
    difference.z = position->z - disk->z;
    return difference.x * difference.x + difference.z * difference.z > disk->radius * disk->radius;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void KachPushOutDisk(KachMotionState *state, const KachCone *cone, const KachDisk *disk) {
    Vector3 result;
    KachMotionState along;
    float distance[2];
    if (!KachIsOutsideDisk(disk, &state->position)) {
        float radius, a, b, c;
        along = *state;
        along.velocity.y = cone->slope;
        radius = __builtin_sqrtf(along.position.x * along.position.x + along.position.z * along.position.z);
        along.velocity.x = along.position.x / radius;
        along.velocity.z = along.position.z / radius;
        distance[0] = along.position.x - disk->x;
        distance[1] = along.position.z - disk->z;
        a = along.velocity.x * along.velocity.x + along.velocity.z * along.velocity.z;
        b = distance[0] * along.velocity.x + along.velocity.z * distance[1];
        c = distance[0] * distance[0] + distance[1] * distance[1] - disk->radius * disk->radius;
        along.remainingTime = KachImpactRoot(a, b, c) * 1.01f;
        KachEvaluateMotion(&along, along.remainingTime, &result);
        state->position = result;
    }
}
#else
void PushOutDisk(KachMotionState &state, const KachDisk &disk) {
    auto &p = state.position;
    const float dx = p.x - disk.x, dz = p.z - disk.z;
    if (dx * dx + dz * dz > disk.radius * disk.radius)
        return;
    const float radius = std::sqrt(p.z * p.z + p.x * p.x), nx = p.x / radius, nz = p.z / radius;
    const float step = ImpactRoot(nx * nx + nz * nz, dz * nz + dx * nx, dx * dx + dz * dz - disk.radius * disk.radius) * 1.01f;
    p.x = step * nx + p.x;
    p.y = step * kachBowlCones[3].slope + p.y;
    p.z = step * nz + p.z;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void KachProjectSurface(KachMotionState *state, const KachCone *cones, const KachDisk *disks) {
    int i;
    for (i = 0; i < 4; ++i)
        KachProjectCone(&state->position, &cones[i]);
    for (i = 0; i < 4; ++i)
        KachPushOutDisk(state, &cones[3], &disks[i]);
}
#else
void ProjectSurface(KachMotionState &state) {
    auto &p = state.position;
    const float radius = std::sqrt(p.z * p.z + p.x * p.x);
    for (const auto &cone : kachBowlCones) {
        const float reach = (p.y - cone.height) / cone.slope;
        if (radius > reach || reach < 0)
            p.y = (((cone.slope * radius + cone.height) - p.y) + 0.000099999997f) + p.y;
    }
    for (const auto &disk : kachBowlDisks)
        PushOutDisk(state, disk);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
float KachConeImpact(const KachMotionState *state, const KachCone *cone) {
    float height = state->position.y - cone->height;
    float slope = cone->slope * cone->slope;
    return KachImpactRoot(slope * (state->velocity.x * state->velocity.x + state->velocity.z * state->velocity.z) - state->velocity.y * state->velocity.y,
        slope * (state->position.x * state->velocity.x + state->velocity.z * state->position.z) - height * state->velocity.y,
        slope * (state->position.x * state->position.x + state->position.z * state->position.z) - height * height);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
float KachDiskImpact(const KachMotionState *state, const KachDisk *disk) {
    float distance[2];
    float x, z, a, b, c;
    distance[0] = state->position.x - disk->x;
    distance[1] = state->position.z - disk->z;
    x = state->velocity.x;
    z = state->velocity.z;
    a = x * x + z * z;
    b = distance[0] * x + z * distance[1];
    c = distance[0] * distance[0] + distance[1] * distance[1] - disk->radius * disk->radius;
    return KachImpactRoot(-a, -b, -c);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void KachApplyGravity(KachMotionState *state, float time) {
    state->velocity.y -= time * 4.9f;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
int KachAdvanceCollision(KachMotionState *state, int *strength, const KachCone *cones, const KachDisk *disks) {
    int index = -1, kind = 0;
    float time = state->remainingTime;
    int i;
    for (i = 0; i < 4; ++i) {
        float hit = KachConeImpact(state, &cones[i]);
        if (hit > 0 && hit <= time) {
            time = hit;
            index = i;
            kind = 1;
        }
    }
    for (i = 0; i < 4; ++i) {
        float hit = KachDiskImpact(state, &disks[i]);
        if (hit > 0 && hit <= time) {
            time = hit;
            index = i;
            kind = 2;
        }
    }
    switch (kind) {
    case 0:
        state->position.x = state->remainingTime * state->velocity.x + state->position.x;
        state->position.y = state->remainingTime * state->velocity.y + state->position.y;
        state->position.z = state->remainingTime * state->velocity.z + state->position.z;
        KachProjectSurface(state, cones, disks);
        KachApplyGravity(state, state->remainingTime);
        return 0;
    case 3:
        state->position.x = time * state->velocity.x + state->position.x;
        state->position.y = time * state->velocity.y + state->position.y;
        state->position.z = time * state->velocity.z + state->position.z;
        state->remainingTime -= time;
        KachProjectSurface(state, cones, disks);
        KachApplyGravity(state, time);
        return 0;
    case 1:
    case 2: {
        Vector3 position, normal, velocity;
        KachEvaluateMotion(state, time, &position);
        if (kind == 1) {
            KachConeNormal(&cones[index], &position, &normal);
            KachReflectVelocity(&normal, &state->velocity, 0.5f, &velocity);
        } else {
            int hit;
            Vector3 difference;
            KachDiskNormal(&disks[index], &position, &normal);
            KachReflectVelocity(&normal, &state->velocity, 0.35f, &velocity);
            difference.x = state->velocity.x - velocity.x;
            difference.y = state->velocity.y - velocity.y;
            difference.z = state->velocity.z - velocity.z;
            hit = (int)(__builtin_sqrtf((difference.x * difference.x + difference.y * difference.y) + difference.z * difference.z) * 0.5f * 256) + 1;
            if (hit > 255)
                hit = 255;
            if (*strength < hit)
                *strength = hit;
        }
        state->position = position;
        state->velocity = velocity;
        state->remainingTime -= time;
        KachProjectSurface(state, cones, disks);
        KachApplyGravity(state, time);
        return 1;
    }
    default:
        FTBL.EventAssertNullsub("./src/et_beedama.c", 498);
        return 0;
    }
}
#else
bool AdvanceCollision(KachMotionState &state, std::int32_t &strength) {
    float time = state.remainingTime;
    std::int32_t index = -1, kind = 0;
    for (std::int32_t i = 0; i < 4; ++i) {
        const float hit = ConeImpact(state, kachBowlCones[i]);
        if (hit > 0 && time >= hit) {
            time = hit;
            index = i;
            kind = 1;
        }
    }
    const auto oldPosition = state.position, oldVelocity = state.velocity;
    for (std::int32_t i = 0; i < 4; ++i) {
        const auto &disk = kachBowlDisks[i];
        const float dx = oldPosition.x - disk.x, dz = oldPosition.z - disk.z;
        const float hit = ImpactRoot(-(oldVelocity.z * oldVelocity.z + oldVelocity.x * oldVelocity.x), -(oldVelocity.z * dz + oldVelocity.x * dx),
            -(dz * dz + dx * dx - disk.radius * disk.radius));
        if (hit > 0 && time >= hit) {
            time = hit;
            index = i;
            kind = 2;
        }
    }
    if (kind) {
        Vector3 position{oldVelocity.x * time + oldPosition.x, oldVelocity.y * time + oldPosition.y, oldVelocity.z * time + oldPosition.z};
        Vector3 normal;
        float rebound;
        if (kind == 1) {
            const float radius = std::sqrt(position.z * position.z + position.x * position.x);
            normal = {-(kachBowlCones[index].slope * position.x / radius), 1, -(kachBowlCones[index].slope * position.z / radius)};
            const float magnitude = std::sqrt((normal.x * normal.x + 1) + normal.z * normal.z);
            normal.x /= magnitude;
            normal.y = 1 / magnitude;
            normal.z /= magnitude;
            rebound = 0.5f;
        } else {
            const auto &disk = kachBowlDisks[index];
            const float x = position.x - disk.x, z = position.z - disk.z, radius = std::sqrt(z * z + x * x);
            normal = {x / radius, (radius / 10) / radius, z / radius};
            rebound = 0.34999999f;
        }
        const float projection = (oldVelocity.x * normal.x + oldVelocity.y * normal.y) + oldVelocity.z * normal.z;
        const Vector3 velocity{(oldVelocity.x - normal.x * projection) - (normal.x * projection) * rebound,
            (oldVelocity.y - normal.y * projection) - (normal.y * projection) * rebound,
            (oldVelocity.z - normal.z * projection) - (normal.z * projection) * rebound};
        if (kind == 2) {
            const float x = oldVelocity.x - velocity.x, y = oldVelocity.y - velocity.y, z = oldVelocity.z - velocity.z;
            std::int32_t hit = static_cast<std::int32_t>(1 - std::sqrt((y * y + x * x) + z * z) * -0.5f * 256);
            if (hit > 255)
                hit = 255;
            if (strength < hit)
                strength = hit;
        }
        state.position = position;
        state.velocity = velocity;
        state.remainingTime -= time;
        ProjectSurface(state);
        state.velocity.y -= time * 4.9000001f;
        return true;
    }
    state.position.x = state.remainingTime * oldVelocity.x + oldPosition.x;
    state.position.y = state.remainingTime * oldVelocity.y + oldPosition.y;
    state.position.z = state.remainingTime * oldVelocity.z + oldPosition.z;
    ProjectSurface(state);
    state.velocity.y -= state.remainingTime * 4.9000001f;
    return false;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
float KachHeightAboveCone(const Vector3 *position, const KachCone *cone) {
    float radius = __builtin_sqrtf(position->x * position->x + position->z * position->z);
    float height = radius * cone->slope + cone->height;
    return position->y - height;
}
#else
} // namespace
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
unsigned int UpdateKachBall(Vector3 *position, Vector3 *velocity, const Vector3 *origin, int angle) {
    int strength = 0;
    KachMotionState state;
    Vector3 relative;
    KachCone cones[4] = {{1.5517239570617676f, -0.07388400286436081f}, {1.131579041481018f, -0.029766999185085297f},
        {0.5666670203208923f, 0.008994000032544136f}, {0.06666699796915054f, 0.030022000893950462f}};
    KachDisk disks[4] = {{0.013000000268220901f, 0, 0.009200000204145908f}, {0.013000000268220901f, 0, -0.009200000204145908f},
        {0.013000000268220901f, 0.009200000204145908f, 0}, {0.013000000268220901f, -0.009200000204145908f, 0}};
    float sine, cosine;
    unsigned int result;
    relative.x = position->x - origin->x;
    relative.y = position->y - origin->y;
    relative.z = position->z - origin->z;
    sine = FTBL.CalculateFixedSine(angle);
    cosine = FTBL.CalculateFixedCosine(angle);
    state.position.x = cosine * relative.x + sine * relative.z;
    state.position.z = -relative.x * sine + relative.z * cosine;
    state.position.y = relative.y;
    state.velocity = *velocity;
    state.remainingTime = 0.033333335f;
    if (KachHeightAboveCone(&state.position, &cones[3]) < 0.001f &&
        (state.velocity.x * state.velocity.x + state.velocity.y * state.velocity.y) + state.velocity.z * state.velocity.z < 0.0001f &&
        state.position.x * state.position.x + state.position.z * state.position.z < 0.0003312400367576629f) {
        int negativeX;
        state.velocity.x = state.velocity.y = state.velocity.z = 0;
        negativeX = state.position.x < 0;
        if (state.position.z < 0)
            result = negativeX + 3;
        else
            result = negativeX + 1;
    } else {
        int i = 0;
        while (i < 10) {
            if (!KachAdvanceCollision(&state, &strength, cones, disks))
                break;
            ++i;
        }
        result = 0;
    }
    relative.x = cosine * state.position.x - sine * state.position.z;
    relative.z = sine * state.position.x + cosine * state.position.z;
    relative.y = state.position.y;
    position->x = relative.x + origin->x;
    position->y = relative.y + origin->y;
    position->z = relative.z + origin->z;
    velocity->x = state.velocity.x * 0.98f;
    velocity->y = state.velocity.y * 0.98f;
    velocity->z = state.velocity.z * 0.98f;
    return result + (strength << 8);
}
#else
// @verified - p
std::uint32_t UpdateKachBall(Vector3 *position, Vector3 *velocity, const Vector3 *origin, std::uint16_t angle) {
    const float x = position->x - origin->x, y = position->y - origin->y, z = position->z - origin->z;
    const float sine = sin_fixed16(static_cast<std::int16_t>(angle)), cosine = cos_fixed16(angle);
    KachMotionState state{{sine * z + cosine * x, y, cosine * z - sine * x}, *velocity, 0.033333335f};
    const float radiusSquare = state.position.z * state.position.z + state.position.x * state.position.x;
    std::int32_t strength = 0;
    std::uint32_t result = 0;
    if (y - (std::sqrt(radiusSquare) * 0.066666998f + 0.030022001f) >= 0.001f ||
        (velocity->y * velocity->y + velocity->x * velocity->x) + velocity->z * velocity->z >= 0.0001f || radiusSquare >= 0.00033124f) {
        for (std::int32_t i = 0; i < 10; ++i)
            if (!AdvanceCollision(state, strength))
                break;
    } else {
        state.velocity = {};
        result = (state.position.z < 0 ? 2U : 0U) + (state.position.x < 0) + 1;
    }
    position->x = (state.position.x * cosine - state.position.z * sine) + origin->x;
    position->y = state.position.y + origin->y;
    position->z = (state.position.z * cosine + state.position.x * sine) + origin->z;
    velocity->x = state.velocity.x * 0.98000002f;
    velocity->y = state.velocity.y * 0.98000002f;
    velocity->z = state.velocity.z * 0.98000002f;
    return result + (static_cast<std::uint32_t>(strength) << 8);
}
} // namespace shenmue::s2
#endif
