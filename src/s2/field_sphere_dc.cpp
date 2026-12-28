#include "s2/field_sphere_dc.hpp"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "platform/dc/am2_vector.hpp"
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
#include "common/native_sqrt.hpp"
#include "platform/dc/sdk.hpp"
#endif

namespace shenmue {
namespace s2 {

void IntersectFieldPlaneAlongNormal(Vector3 *output, const Vector3 *position, const Vector3 *direction);

#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
// @verified - d
std::uint32_t ResolveFieldPartSphereOverlap(Vector3 *output, const Vector3 *position, float radius) {
    std::int16_t *cell;
    std::uint32_t result = 0;
    Vector3 intersection, point, normal;
    Vector3 *const hit = &intersection, *const current = &point, *const push = &normal;
    if (!g_currentFieldData) {
        *current = *position;
        return 0;
    }
    const std::int16_t flags = g_fieldDataFlags, required = g_fieldDataClearFlags;
    *current = *position;
    cell = g_fieldGridCells;
    GatherFieldSphereGridCells(position, radius, cell);
    const float radiusSquared = radius * radius;
    for (; *cell != -1; ++cell) {
        for (const std::int16_t *polygon = g_currentFieldData->polygonLists[*cell]; *polygon != -1; ++polygon) {
            if (static_cast<std::int16_t>((flags | required) & GetFieldPolygonFlags(*polygon)) != required)
                continue;
            SelectFieldPolygon(*polygon);
            if (!IsPointAboveFieldPlane(current))
                continue;
            push->x = g_currentFieldPlane.normal.x;
            push->y = 0.0f;
            push->z = g_currentFieldPlane.normal.z;
            IntersectFieldPlaneAlongNormal(hit, current, push);
            const float x = hit->x - current->x, z = hit->z - current->z;
            if (!(radiusSquared > x * x + z * z))
                continue;
            if (FieldPolygonContainsPoint(hit)) {
                result = 1;
                StoreFieldIntersectionPlane(*polygon);
                StoreFieldIntersectionPosition(hit);
                am2Vector3NormalizeInPlace(push);
                current->x = ((radius) * (push->x) + (hit->x));
                current->z = ((radius) * (push->z) + (hit->z));
            } else if (ResolveFieldPolygonSphereOverlap(hit, current, radius)) {
                StoreFieldIntersectionPlane(*polygon);
                StoreFieldIntersectionPosition(hit);
                if (hit->y == current->y) {
                    result = 1;
                    current->x = hit->x;
                    current->z = hit->z;
                }
            }
        }
    }
    *output = *current;
    return result;
}
#else
static inline void StoreFieldSphereIntersection(FieldIntersectionState *state, const std::int16_t *polygon, std::int16_t flags) {
    state->polygon = *polygon;
    state->plane = g_currentFieldPlane;
    reinterpret_cast<std::uint8_t *>(&state->found)[0] = 1;
    state->part = g_currentFieldPart;
    state->flags = flags;
}

// @verified - d
std::uint32_t ResolveFieldPartSphereOverlap(Vector3 *output, const Vector3 *position, float radius) {
    std::int16_t *cell;
    std::uint32_t result;
    float radiusSquared;
    std::int32_t polygonFlags;
    std::int32_t flags, required;
    Vector3 intersection, contact;
    Vector3 *const hit = &intersection;
    const std::int16_t *polygon;
    result = 0;
    *output = *position;
    if (!g_currentFieldData)
        return result;
    required = static_cast<std::int16_t>(g_fieldDataClearFlags);
    flags = required | static_cast<std::int16_t>(g_fieldDataFlags);
    cell = g_fieldGridCells;
    GatherFieldSphereGridCells(position, radius, cell);
    radiusSquared = radius * radius;
    for (; *cell != -1; ++cell) {
        for (polygon = g_currentFieldData->polygonLists[*cell]; *polygon != -1; ++polygon) {
            FieldDataRoot *const data = g_currentFieldData;
            const FieldDataPolygon *const record = &data->polygons[*polygon];
            polygonFlags = static_cast<std::int16_t>(record->flags);
            if ((polygonFlags & flags) != required)
                continue;
            FieldPlane *const plane = &g_currentFieldPlane;
            const float *normal = &data->normals[record->normalIndex].x;
            float nx, ny, nz, distance;
            plane->normal.x = nx = *normal++;
            plane->normal.y = ny = *normal++;
            plane->normal.z = nz = *normal;
            plane->distance = distance = data->planeDistances[record->planeIndex];
            float amount = nx * output->x + ny * output->y + nz * output->z - distance;
            if (0.0f > amount)
                continue;
            float horizontal = nx * nx + nz * nz;
            amount /= -horizontal;
            hit->x = output->x + nx * amount;
            hit->y = output->y;
            hit->z = output->z + nz * amount;
            if (!(radiusSquared > horizontal * amount * amount))
                continue;
            const std::int16_t *const indices = record->vertexIndices;
            plane->vertices = indices;
            const Vector3 *const vertices = data->vertices;
            std::int32_t count = indices[0] == indices[3] ? 3 : 4;
            float ex, ey, ez;
            for (std::int32_t index = 0; index < count; ++index) {
                const Vector3 *const first = &vertices[indices[index]];
                const Vector3 *const second = &vertices[indices[(index + 1) & 3]];
                ex = second->x - first->x;
                ey = second->y - first->y;
                ez = second->z - first->z;
                // The edge test reuses the projection scalars for the offset from the first vertex.
                distance = hit->x - first->x;
                amount = hit->y - first->y;
                horizontal = hit->z - first->z;
                const float ox = distance, oy = amount, oz = horizontal;
                if (kFieldPolygonTolerance > nx * (ey * oz - ez * oy) + ny * (ez * ox - ex * oz) + nz * (ex * oy - ey * ox))
                    count = 0;
            }
            if (count) {
                result = 1;
                StoreFieldSphereIntersection(&g_fieldIntersection, polygon, polygonFlags);
                g_fieldIntersection.position = *hit;
                output->x = hit->x + nx * radius;
                output->z = hit->z + nz * radius;
            } else if (ResolveFieldPolygonSphereOverlap(hit, output, &contact, radius)) {
                StoreFieldSphereIntersection(&g_fieldIntersection, polygon, polygonFlags);
                g_fieldIntersection.position = contact;
                ex = contact.x - hit->x;
                ey = contact.y - hit->y;
                ez = contact.z - hit->z;
                const std::int16_t angle = static_cast<std::int16_t>(dc::sdk::ArcTan2Fixed(ey, NativeSqrt(ex * ex + ez * ez)));
                if ((angle < 0 ? -angle : angle) > 0x38d)
                    continue;
                result = 1;
                output->x = hit->x;
                output->z = hit->z;
            }
        }
    }
    return result;
}
#endif

} // namespace s2
} // namespace shenmue

#endif
