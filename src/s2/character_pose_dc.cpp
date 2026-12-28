#include "s2/character_pose_dc.hpp"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "common/native_sqrt.hpp"
#include "platform/dc/matrix.hpp"
#include "platform/dc/sdk.hpp"
#include "s2/character_yaw_dc.hpp"
#include "s2/event_matrix_dc.hpp"
#include "s2/map_control_dc.hpp"
#include "s2/math.hpp"
#include "s2/motion_work_dc.hpp"
#include <cstring>

namespace shenmue {
namespace s2 {

#if (!SHENMUE_S2_GCC295 || SHENMUE_DC_HOST)
void GetCharacterLocalPosition(const Character *character, Vector3 *position);

// @verified - d
void TransformPointByCharacterNode(const CharacterNode *node, Vector3 *position) {
    matrix_stack::GetMatrix(&g_characterNodeSavedTransform);
    matrix_stack::UnitCurrentMatrix();
    ApplyRecursiveCharacterNodeTransforms(node);
    Vector4 transformed;
    matrix_stack::TransformPosition(position, &transformed);
    matrix_stack::LoadMatrix(&g_characterNodeSavedTransform);
    position->z = transformed.z;
    position->y = transformed.y;
    position->x = transformed.x;
}

// @verified - d
void InverseTransformPointByCharacterNode(const CharacterNode *node, Vector3 *position) {
    matrix_stack::GetMatrix(&g_characterNodeSavedTransform);
    matrix_stack::UnitCurrentMatrix();
    ApplyRecursiveCharacterNodeTransforms(node);
    Matrix4x4 transform;
    matrix_stack::GetMatrix(&transform);
    matrix_stack::LoadMatrix(&g_characterNodeSavedTransform);
    const Vector4 delta = {position->x - transform.rows[3].x, position->y - transform.rows[3].y, position->z - transform.rows[3].z, 0.0f};
    for (std::int32_t index = 2; index >= 0; --index)
        (*position)[index] = matrix_stack::InnerProduct4(delta, transform.rows[index]);
}
#endif

float RoundToTenUnitStep(float value, float unit) {
    volatile float step = unit * 10.0f;
    if (!(value > 0.0f))
        value -= unit * 5.0f;
    else
        value += unit * 5.0f;
    return dc::sdk::TruncateFloat(value / step) * step;
}

// @verified - d
void InverseTransformCharacterPoseByMatrix(const Matrix4x4 *transform, Vector3 *position, Vector3i *rotation) {
    matrix_stack::Matrix4x4_Push();
    matrix_stack::LoadMatrix(transform);
    matrix_stack::InvertMatrix(0);
    Matrix4x4::preTranslate(position->x, position->y, position->z);
    Matrix4x4::SetViewMatrixFromEuler(rotation->x, rotation->y, rotation->z);
    Matrix4x4 composed;
    matrix_stack::GetMatrix(&composed);
    matrix_stack::GetTranslation(position);
    PopCurrentMatrix(1);
    ExtractMatrixEulerAnglesFixed(&composed, rotation);
}

// @verified - d
std::int32_t CalculateCircleIntersections(const Vector2 *first, const Vector2 *second, Vector2 *intersections, float firstRadius, float secondRadius) {
    Vector3 local;
    Vector3 point;
    Vector3 delta;
    delta.x = second->x - first->x;
    delta.y = 0.0f;
    delta.z = second->y - first->y;
    float distance;
    distance = NativeSqrt(delta.x * delta.x + delta.z * delta.z);
    if (distance == 0.0f)
        return 0;
    float along = distance + (firstRadius * firstRadius - secondRadius * secondRadius) / distance;
    along *= 0.5f;
    float heightSquared = firstRadius;
    heightSquared *= firstRadius;
    heightSquared -= along * along;
    matrix_stack::PushUnitMatrix();
    Matrix4x4::preTranslate(first->x, 0.0f, first->y);
    matrix_stack::RotateYSinCos(-delta.z / distance, delta.x / distance);
    std::int32_t count;
    if (heightSquared > 0.0f) {
        count = 2;
        local.x = along;
        local.y = 0.0f;
        local.z = NativeSqrt(heightSquared);
        Matrix4x4::TransformPoint(local, point);
        intersections[0].x = point.x;
        intersections[0].y = point.z;
        local.z = -local.z;
        Matrix4x4::TransformPoint(local, point);
        intersections[1].x = point.x;
        intersections[1].y = point.z;
    } else if (heightSquared < 0.0f) {
        count = 0;
    } else {
        count = 1;
        local.x = along;
        local.y = 0.0f;
        local.z = 0.0f;
        Matrix4x4::TransformPoint(local, point);
        intersections[0].x = point.x;
        intersections[0].y = point.z;
    }
    PopCurrentMatrix(1);
    return count;
}

} // namespace s2
} // namespace shenmue
#undef SHENMUE_CHARACTER_POSE_NULL

#endif
