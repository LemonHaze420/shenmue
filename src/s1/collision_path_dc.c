#include "shenmue_dc.h"
#include "s1/collision_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "common/math_dc.h"
#include <mathf.h>
#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

void EvaluatePathAtTime(const PathConstraintState *path, float time, Vector3 *output) {
    float x = path->position.x;
    float y = path->position.y;
    float z = path->tangent.x;
    x = __builtin_fmaf(time, path->tangent.y, x);
    y = __builtin_fmaf(time, path->velocity.x, y);
    z = __builtin_fmaf(time, path->velocity.y, z);
    output->x = x;
    output->y = y;
    output->z = z;
}

void ComputePathSphereNormal(const Vector3 *sphere, const Vector3 *position, Vector3 *normal) {
    Vector2 delta;
    float length;
    delta.x = position->x - sphere->y;
    delta.y = position->z - sphere->z;
    normal->x = delta.x;
    normal->z = delta.y;
    normal->y = sqrtf(normal->x * normal->x + normal->z * normal->z) / 10.0f;
    length = sqrtf(normal->x * normal->x + normal->z * normal->z);
    normal->x /= length;
    normal->y /= length;
    normal->z /= length;
}

void ApplyPathCurveConstraint(PathConstraintState *path, const Vector2 *curve) {
    float permittedRadius;
    float radius = sqrtf(path->position.x * path->position.x + path->tangent.x * path->tangent.x);
    permittedRadius = (path->position.y - curve->y) / curve->x;
    if (radius > permittedRadius || permittedRadius < 0.0f) {
        float correction = curve->x * radius + curve->y - path->position.y;
        correction += 0.0001f;
        path->position.y += correction;
    }
}

int32_t IsPointOutsidePathSphere(const Vector3 *sphere, const PathConstraintState *path) {
    const float dx = path->position.x - sphere->y;
    const float dz = path->tangent.x - sphere->z;
    float distance = dz * dz;
    distance = __builtin_fmaf(dx, dx, distance);
    return distance > sphere->x * sphere->x;
}

void ProjectPointOutOfPathSphere(PathConstraintState *path, const Vector2 *curve, const Vector3 *sphere) {
    PathConstraintState projected;
    float radius;
    float dx;
    float dz;
    float a;
    float b;
    float c;
    float distance;
    Vector3 position;
    if (IsPointOutsidePathSphere(sphere, path))
        return;
    projected = (*path);
    projected.velocity.x = curve->x;
    radius = projected.tangent.x * projected.tangent.x;
    radius = __builtin_fmaf(projected.position.x, projected.position.x, radius);
    radius = __builtin_sqrtf(radius);
    projected.tangent.y = projected.position.x / radius;
    projected.velocity.y = projected.tangent.x / radius;
    dx = projected.position.x - sphere->y;
    dz = projected.tangent.x - sphere->z;
    a = projected.velocity.y * projected.velocity.y;
    a = __builtin_fmaf(projected.tangent.y, projected.tangent.y, a);
    b = projected.velocity.y * dz;
    b = __builtin_fmaf(projected.tangent.y, dx, b);
    c = dz * dz;
    c = __builtin_fmaf(dx, dx, c);
    c -= sphere->x * sphere->x;
    distance = SolvePathQuadratic(a, b, c) * 1.01f;
    EvaluatePathAtTime(&projected, distance, &(position));
    path->position.x = position.x;
    path->position.y = position.y;
    path->tangent.x = position.z;
}

float ComputeDistanceToPathCurve(const PathConstraintState *path, const Vector2 *curve) {
    float a;
    float b;
    float c;
    const float yDifference = path->position.y - curve->y;
    const float radiusSquared = curve->x * curve->x;
    a = radiusSquared * (path->tangent.y * path->tangent.y + path->velocity.y * path->velocity.y) - path->velocity.x * path->velocity.x;
    b = radiusSquared * (path->tangent.y * path->position.x + path->velocity.y * path->tangent.x) - path->velocity.x * yDifference;
    c = (path->position.x * path->position.x + path->tangent.x * path->tangent.x) * radiusSquared - yDifference * yDifference;
    return SolvePathQuadratic(a, b, c);
}

float ComputeDistanceToPathSphere(const PathConstraintState *path, const Vector3 *sphere) {
    Vector2 delta;
    float a;
    float b;
    float c;
    delta.x = path->position.x - sphere->y;
    delta.y = path->tangent.x - sphere->z;
    a = path->tangent.y * path->tangent.y + path->velocity.y * path->velocity.y;
    b = path->tangent.y * delta.x + path->velocity.y * delta.y;
    c = delta.x * delta.x + delta.y * delta.y - sphere->x * sphere->x;
    return SolvePathQuadratic(-a, -b, -c);
}

void ComputePathCurveNormal(const Vector2 *curve, const Vector3 *position, Vector3 *normal) {
    float length;
    float radius = sqrtf(position->x * position->x + position->z * position->z);
    normal->y = 1.0f;
    normal->x = -(curve->x * position->x) / radius;
    normal->z = -(curve->x * position->z) / radius;
    length = sqrtf(normal->x * normal->x + normal->y * normal->y + normal->z * normal->z);
    normal->x /= length;
    normal->y /= length;
    normal->z /= length;
}

void ReflectPathVelocity(const Vector3 *normal, const Vector3 *velocity, float restitution, Vector3 *output) {
    Vector3 projection;
    Vector3 tangent;
    float dot = normal->x * velocity->x + normal->y * velocity->y + normal->z * velocity->z;
    projection.x = normal->x * dot;
    projection.y = dot * normal->y;
    projection.z = dot * normal->z;
    tangent.x = velocity->x - projection.x;
    tangent.y = velocity->y - projection.y;
    tangent.z = velocity->z - projection.z;
    projection.x = restitution * projection.x;
    projection.y = restitution * projection.y;
    projection.z = restitution * projection.z;
    output->x = tangent.x - projection.x;
    output->y = tangent.y - projection.y;
    output->z = tangent.z - projection.z;
}

float SolvePathQuadratic(float a, float b, float c) {
    float discriminant;
    float result;
    float doubledB = b * 2.0f;
    if (a == 0.0f) {
        if (b > 0.0f)
            return -c / doubledB;
    } else {
        discriminant = b * b - a * c;
        if (!(discriminant < 0.0f)) {
            discriminant = sqrtf(discriminant);
            result = (discriminant - b) / a;
            doubledB += 2.0f * (a * result);
            if (doubledB < 0.0f)
                result = (-b - discriminant) / a;
            return result;
        }
    }
    return -1.0f;
}

void ApplyPathSegmentConstraints(PathConstraintState *path, const Vector2 *curves, const Vector3 *spheres) {
    int32_t index;
    for (index = 0; index < 4; ++index)
        ApplyPathCurveConstraint(path, &curves[index]);
    for (index = 0; index < 4; ++index)
        ProjectPointOutOfPathSphere(path, &curves[3], &spheres[index]);
}

typedef struct PathConstraintVectors {
    Vector3 position;
    Vector3 velocity;
    float time;
} PathConstraintVectors;

static void ApplyPathGravity(PathConstraintState *path, float amount) {
    path->velocity.x -= amount;
}

bool COLS_UpdatePathWithConstraints(PathConstraintState *path, int32_t *statusBits, const Vector2 *curves, const Vector3 *spheres) {
    int32_t index;
    int32_t hitKind = 0;
    int32_t hitIndex = -1;
    float hitTime = path->time;
    float gravity;
    for (index = 0; index < 4; ++index) {
        const float distance = ComputeDistanceToPathCurve(path, &curves[index]);
        if (distance > 0.0f && !(distance > hitTime)) {
            hitTime = distance;
            hitIndex = index;
            hitKind = 1;
        }
    }
    for (index = 0; index < 4; ++index) {
        const float distance = ComputeDistanceToPathSphere(path, &spheres[index]);
        if (distance > 0.0f && !(distance > hitTime)) {
            hitTime = distance;
            hitIndex = index;
            hitKind = 2;
        }
    }
    gravity = 4.9f;
    switch (hitKind) {
    case 0:
        path->position.x += path->time * path->tangent.y;
        path->position.y += path->time * path->velocity.x;
        path->tangent.x += path->time * path->velocity.y;
        ApplyPathSegmentConstraints(path, curves, spheres);
        hitTime = path->time;
        goto applyGravity;
    case 3:
        path->position.x = path->position.x + path->tangent.y * hitTime;
        path->position.y = path->position.y + path->velocity.x * hitTime;
        path->tangent.x = path->tangent.x + path->velocity.y * hitTime;
        path->time -= hitTime;
        ApplyPathSegmentConstraints(path, curves, spheres);
    applyGravity:
        ApplyPathGravity(path, hitTime * gravity);
        break;
    case 1:
    case 2: {
        Vector3 position;
        Vector3 normal;
        Vector3 velocity;
        EvaluatePathAtTime(path, hitTime, &position);
        if (hitKind == 1) {
            ComputePathCurveNormal(&curves[hitIndex], &position, &normal);
            ReflectPathVelocity(&normal, ((const Vector3 *)(&path->tangent.y)), 0.5f, &velocity);
        } else {
            Vector3 difference;
            int32_t status;
            ComputePathSphereNormal(&spheres[hitIndex], &position, &normal);
            ReflectPathVelocity(&normal, ((const Vector3 *)(&path->tangent.y)), 0.35f, &velocity);
            difference.x = path->tangent.y - velocity.x;
            difference.y = path->velocity.x - velocity.y;
            difference.z = path->velocity.y - velocity.z;
            status = (int32_t)(sqrtf(difference.x * difference.x + difference.y * difference.y + difference.z * difference.z) / 2.0f * 256.0f);
            status += 1;
            if (status > 255)
                status = 255;
            if (*statusBits < status)
                *statusBits = status;
        }
        *((Vector3 *)(&path->position)) = position;
        ((PathConstraintVectors *)path)->velocity = velocity;
        path->time -= hitTime;
        ApplyPathSegmentConstraints(path, curves, spheres);
        ApplyPathGravity(path, hitTime * gravity);
        return true;
    }
    default:
        break;
    }
    return false;
}

float CalculatePathHeight(const PathConstraintState *path, const Vector2 *curve) {
    float height;
    float radius = path->tangent.x * path->tangent.x;
    radius = __builtin_fmaf(path->position.x, path->position.x, radius);
    radius = __builtin_sqrtf(radius);
    height = curve->y;
    height = __builtin_fmaf(radius, curve->x, height);
    return path->position.y - height;
}

#endif
