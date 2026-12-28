#include "platform/dc/host/math/host_math.hpp"
#include "platform/dc/am2_vector.hpp"
#include "s2/hand_dc.hpp"
#include <cstring>
using shenmue::Vector3;
using shenmue::Matrix4x4;
namespace hm = shenmue::host_math;
extern "C" {
float am2Vector3DistanceSquared(const Vector3 *a, const Vector3 *b) {
    const Vector3 d = {a->x - b->x, a->y - b->y, a->z - b->z};
    return hm::Dot3(d, d);
}
float am2NegativeSineFixed(int a) {
    return -hm::SinFixed(a);
}
float am2NegativeCosineFixed(int a) {
    return -hm::CosFixed(a);
}
void am2StoreXmtrx(Matrix4x4 *m) {
    *m = hm::current;
}
void am2LoadXmtrx(const Matrix4x4 *m) {
    hm::current = *m;
}
void am2LoadXmtrxPairs(const Matrix4x4 *m) {
    hm::current = *m;
}
void hmtStoreXmtrx(Matrix4x4 *m) {
    *m = hm::current;
}
void hmtLoadXmtrxPairs(const Matrix4x4 *m) {
    hm::current = *m;
}
std::uint32_t am2ReadUnalignedLe32(const void *base, int end) {
    const unsigned char *p = static_cast<const unsigned char *>(base) + end - 4;
    return p[0] | std::uint32_t(p[1]) << 8 | std::uint32_t(p[2]) << 16 | std::uint32_t(p[3]) << 24;
}
void am2ScaleXmtrxRows(const Vector3 *scale) {
    for (int r = 0; r < 3; ++r)
        for (int c = 0; c < 4; ++c)
            hm::current.rows[r][c] *= (*scale)[r];
}
void am2Vector3AddInPlace(Vector3 *a, const Vector3 *b) {
    a->x += b->x;
    a->y += b->y;
    a->z += b->z;
}
void am2Vector3Add(Vector3 *out, const Vector3 *a, const Vector3 *b) {
    *out = {a->x + b->x, a->y + b->y, a->z + b->z};
}
void am2Vector3Combine(const Vector3 *a, const Vector3 *b, float as, float bs, Vector3 *out) {
    *out = {hm::Fmac(bs, b->x, as * a->x), hm::Fmac(bs, b->y, as * a->y), hm::Fmac(bs, b->z, as * a->z)};
}
float am2Vector3Dot(const Vector3 *a, const Vector3 *b) {
    return hm::Dot3(*a, *b);
}
float am2Vector3Distance(const Vector3 *a, const Vector3 *b) {
    return ::sqrtf(am2Vector3DistanceSquared(a, b));
}
void am2Vector3Cross(const Vector3 *first, const Vector3 *second, Vector3 *out) {
    const Vector3 a = *first, b = *second;
    *out = {hm::Fmac(a.y, b.z, -a.z * b.y), hm::Fmac(a.z, b.x, -a.x * b.z), hm::Fmac(a.x, b.y, -a.y * b.x)};
}
float am2Vector3CrossLength(const Vector3 *a, const Vector3 *b) {
    Vector3 v;
    am2Vector3Cross(a, b, &v);
    return ::sqrtf(hm::Dot3(v, v));
}
void am2Vector3Scale(Vector3 *out, const Vector3 *v, float scale) {
    *out = {v->x * scale, v->y * scale, v->z * scale};
}
float am2Vector3Length(const Vector3 *v) {
    return ::sqrtf(hm::Dot3(*v, *v));
}
float am2Vector3LengthSquared(const Vector3 *v) {
    return hm::Dot3(*v, *v);
}
void am2Vector3SubtractInPlace(Vector3 *a, const Vector3 *b) {
    a->x -= b->x;
    a->y -= b->y;
    a->z -= b->z;
}
void am2Vector3Subtract(Vector3 *out, const Vector3 *a, const Vector3 *b) {
    *out = {a->x - b->x, a->y - b->y, a->z - b->z};
}
float am2Vector3NormalizeInPlace(Vector3 *v) {
    const float len = am2Vector3Length(v);
    const float inverse = 1.0f / len;
    am2Vector3Scale(v, v, inverse);
    return len;
}
float am2Vector3Normalize(const Vector3 *v, Vector3 *out) {
    const float len = am2Vector3Length(v);
    am2Vector3Scale(out, v, 1.0f / len);
    return len;
}
void am2Vector3NormalizeFast(Vector3 *v) {
    am2Vector3NormalizeInPlace(v);
}
void am2MultiplyPlaneProjection(const Vector3 *plane, const Vector3 *direction) {
    const Vector3 &normal = plane[1];
    const float denominator = hm::Dot3(normal, *direction);
    const float inverse = 1.0f / denominator;
    const float distance = hm::Dot3(plane[0], normal) * inverse;
    Matrix4x4 p;
    for (int r = 0; r < 3; ++r)
        for (int c = 0; c < 4; ++c)
            p.rows[r][c] = (r == c ? 1.0f : 0.0f) - (c < 3 ? normal[r] * (*direction)[c] * inverse : 0.0f);
    p.rows[3] = {direction->x * distance, direction->y * distance, direction->z * distance, 1.0f};
    hm::MultiplyCurrent(p);
    const shenmue::Vector4 translation = {direction->x, direction->y, direction->z, 1.0f};
    shenmue::Vector4 output;
    hm::Transform(translation, output);
    hm::current.rows[3] = output;
}
}
namespace shenmue {
namespace s2 {
const HandSkinRemapHeader *NormalizeHandSkinVertices(HandSkinVertex *vertices, const HandSkinNormalHeader *header) {
    const int normalCount = header->normalCount > 0 ? header->normalCount : 0;
    for (int i = 0; i < normalCount; ++i) {
        Vector3 &normal = vertices[i].deformedNormal;
        const float inverse = host_math::InverseSqrt(host_math::Dot3(normal, normal));
        normal.x *= inverse;
        normal.y *= inverse;
        normal.z *= inverse;
        std::uint32_t word;
        std::memcpy(&word, &vertices[i].deformedPosition.x, 4);
        word |= 1U;
        std::memcpy(&vertices[i].deformedPosition.x, &word, 4);
    }
    for (int i = normalCount; i < normalCount + header->markedCount; ++i) {
        std::uint32_t word;
        std::memcpy(&word, &vertices[i].deformedPosition.x, 4);
        word |= 1U;
        std::memcpy(&vertices[i].deformedPosition.x, &word, 4);
    }
    return reinterpret_cast<const HandSkinRemapHeader *>(header + 1);
}
} // namespace s2
} // namespace shenmue
