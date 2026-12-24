#include "platform/dc/host/math/host_math.hpp"
#include "platform/dc/matrix.hpp"
#include "platform/dc/mt7.hpp"
#include "platform/dc/sdk.hpp"
#include "s2/event_matrix_dc.hpp"
#include "s2/model_dc.hpp"
#include "s2/modifier_volume_dc.hpp"
#include <cmath>
#include <cstring>

extern "C" void njSetPaletteData(int offset, int count, void *data);

namespace shenmue {
namespace matrix_stack {

Matrix4x4 *StoreXmtrx(Matrix4x4 *memory) {
    *memory = host_math::current;
    return memory;
}

Matrix4x4 *StoreXmtrxPairs(Matrix4x4 *memory) {
    return StoreXmtrx(memory);
}

float *StoreXmtrx3x3(float *memory) {
    for (int row = 0; row < 3; ++row)
        for (int column = 0; column < 3; ++column)
            memory[row * 3 + column] = host_math::current.rows[row][column];
    return memory;
}

Matrix4x4 *StoreXmtrxBasis(Matrix4x4 *memory) {
    for (int row = 0; row < 3; ++row)
        for (int column = 0; column < 3; ++column)
            memory->rows[row][column] = host_math::current.rows[row][column];
    return memory;
}

float *StoreXmtrx4x3(float *memory) {
    for (int row = 0; row < 4; ++row)
        for (int column = 0; column < 3; ++column)
            memory[row * 3 + column] = host_math::current.rows[row][column];
    return memory;
}

void LoadXmtrx(const Matrix4x4 *memory) {
    host_math::current = *memory;
}

void LoadXmtrxPairs(const Matrix4x4 *memory) {
    host_math::current = *memory;
}

void LoadXmtrx3x3(const float *memory) {
    for (int row = 0; row < 3; ++row) {
        for (int column = 0; column < 3; ++column)
            host_math::current.rows[row][column] = memory[row * 3 + column];
        host_math::current.rows[row].w = 0.0f;
    }
}

void LoadXmtrxBasis(const Vector4 *rows) {
    for (int row = 0; row < 3; ++row) {
        host_math::current.rows[row] = rows[row];
        host_math::current.rows[row].w = 0.0f;
    }
}

void LoadXmtrx4x3(const float *memory) {
    for (int row = 0; row < 4; ++row) {
        for (int column = 0; column < 3; ++column)
            host_math::current.rows[row][column] = memory[row * 3 + column];
        host_math::current.rows[row].w = row == 3 ? 1.0f : 0.0f;
    }
}

void UnitXmtrx3x3() {
    for (int row = 0; row < 3; ++row)
        for (int column = 0; column < 3; ++column)
            host_math::current.rows[row][column] = row == column ? 1.0f : 0.0f;
}

bool PopMatrixStackEntry(std::int32_t count, MatrixStackEntry *entry) {
    if (count <= 0)
        count = 1;
    const bool available = entry->info.index >= count;
    const std::int32_t index = available ? entry->info.index - count : 0;
    entry->info.index = static_cast<std::int16_t>(index);
    if (index < entry->info.capacity)
        entry->stack = entry->base + index;
    return available;
}

void RotateXInverseSinCos(float sine, float cosine) {
    RotateXSinCos(-sine, cosine);
}

void RotateYInverseSinCos(float sine, float cosine) {
    RotateYSinCos(-sine, cosine);
}

void RotateZInverseSinCos(float sine, float cosine) {
    RotateZSinCos(-sine, cosine);
}

bool Matrix4x4_Push(const Matrix4x4 *transform) {
    MatrixStackEntry &top = g_matrixStack.top;
    *top.stack = host_math::current;
    const bool available = top.info.capacity > top.info.index;
    ++top.info.index;
    ++top.stack;
    if (transform)
        host_math::current = *transform;
    return available;
}

void GetTranslation(Vector3 *position) {
    position->x = host_math::current.rows[3].x;
    position->y = host_math::current.rows[3].y;
    position->z = host_math::current.rows[3].z;
}

} // namespace matrix_stack

namespace s2 {

bool PopCurrentMatrix(std::int32_t count) {
    matrix_stack::MatrixStackEntry &top = matrix_stack::g_matrixStack.top;
    const bool available = matrix_stack::PopMatrixStackEntry(count, &top);
    host_math::current = top.base[top.info.index];
    return available;
}

void ApplyShadowVolumeProjection(const Matrix4x4 *projection, const Matrix4x4 *viewport) {
    host_math::current = host_math::Multiply(host_math::Multiply(host_math::current, *projection), *viewport);
}

} // namespace s2

namespace dc {
namespace sdk {

extern "C" void SetPaletteData(std::int32_t offset, const void *data, std::int32_t count) {
    njSetPaletteData(offset, count, const_cast<void *>(data));
}

extern "C" void memcpy8(void *destination, const void *source, std::uint32_t size) {
    std::memcpy(destination, source, size);
}

void MultiplyMT7WorkMatrix(const Matrix4x4 *matrix) {
    host_math::current = host_math::Multiply(host_math::current, *matrix);
}

void LoadMT7RasterXmtrx(const Matrix4x4 *matrix) {
    for (int row = 0; row < 4; ++row) {
        const Vector4 value = matrix->rows[row];
        host_math::current.rows[row][0] = value.w;
        host_math::current.rows[row][1] = value.x;
        host_math::current.rows[row][2] = value.y;
        host_math::current.rows[row][3] = -value.w;
    }
}

void ExecuteSingleLightMT7Mesh(void *mesh) {
    const std::int32_t state = reinterpret_cast<const s2::MT7MeshHeader *>(mesh)->state;
    if (state == 0 || state == 1)
        ExecuteSingleLightMT7Packets(mesh, &g_mt7LightingParameters);
    s2::PopCurrentMatrix(1);
}

void ExecuteSingleLightMT7MeshAlpha(void *mesh, float alpha) {
    const std::int32_t state = reinterpret_cast<const s2::MT7MeshHeader *>(mesh)->state;
    if (state == 0 || state == 1)
        ExecuteSingleLightMT7PacketsAlpha(mesh, &g_mt7LightingParameters, alpha);
    s2::PopCurrentMatrix(1);
}

} // namespace sdk
} // namespace dc
} // namespace shenmue

extern "C" int am2InflateCheckHeader(const void *source) {
    const unsigned char *const bytes = static_cast<const unsigned char *>(source);
    if (bytes[0] != 0x1f || bytes[1] != 0x8b || bytes[2] != 8 || bytes[3] & 16)
        return -1;
    return 0;
}

extern "C" int kmSetColorClampValue(unsigned int, unsigned int) {
    return 0;
}

extern "C" int kmSetModifierRenderState(void *) {
    return 0;
}

namespace {

using shenmue::Matrix4x4;
using shenmue::Vector3;

struct FaceKey {
    std::int16_t frame, incoming, outgoing, value;
};

struct FaceTrack {
    std::int16_t count, offset;
};

struct FaceJoint {
    Vector3 base;
    std::int32_t links;
    Vector3 position, rotation;
    float lengths[2];
};

struct FaceWeightTable {
    const std::int32_t *counts;
    const std::int32_t *indices;
    const float *weights;
};

float DecodeFaceKey(std::int16_t packed) {
    const std::uint32_t value = static_cast<std::uint16_t>(packed);
    if (!(value & 0x7fffU))
        return 0.0f;
    const std::uint32_t bits = ((value & 0x3fffU) << 14) + (value & 0x4000U ? 0x28000000U : 0x38000000U) | (value & 0x8000U) << 16;
    float result;
    std::memcpy(&result, &bits, sizeof(result));
    return result;
}

float SampleFaceTrack(std::int32_t count, const FaceKey *keys, std::int32_t frame) {
    std::int32_t low = 0, high = count;
    do {
        const std::int32_t middle = (low + high) >> 1;
        if (keys[middle].frame >= frame)
            high = middle;
        else
            low = middle;
    } while (high > low + 1);
    if (!high)
        return DecodeFaceKey(keys[0].value);
    const FaceKey &previous = keys[high - 1];
    if (high >= count || previous.frame == frame)
        return DecodeFaceKey(previous.value);
    const FaceKey &next = keys[high];
    const float span = static_cast<float>(next.frame - previous.frame);
    const float time = static_cast<float>(frame - previous.frame) / span;
    const float squared = time * time;
    const float difference = squared * time - squared;
    const float blend = squared - (difference + difference);
    const float tangents = DecodeFaceKey(previous.outgoing) * (time - squared + difference) + DecodeFaceKey(next.incoming) * difference;
    return tangents * span + (DecodeFaceKey(previous.value) * (1.0f - blend) + DecodeFaceKey(next.value) * blend);
}

void BuildFaceJoint(const FaceJoint &joint) {
    const float scale = 10430.3779296875f;
    shenmue::matrix_stack::UnitCurrentMatrix();
    Matrix4x4::preTranslate(joint.position.x, joint.position.y, joint.position.z);
    Matrix4x4::SetViewMatrixFromEuler(static_cast<std::int32_t>(joint.rotation.x * scale), static_cast<std::int32_t>(joint.rotation.y * scale),
        static_cast<std::int32_t>(joint.rotation.z * scale));
}

float AimFaceJoint(const Matrix4x4 &source, const Vector3 &target) {
    const float x = target.x - source.rows[3].x, y = target.y - source.rows[3].y, z = target.z - source.rows[3].z;
    float local[3];
    for (int row = 0; row < 3; ++row)
        local[row] = source.rows[row].x * x + source.rows[row].y * y + source.rows[row].z * z;
    const float horizontalSquared = local[1] * local[1] + local[0] * local[0];
    const float horizontal = std::sqrt(horizontalSquared);
    const float distance = std::sqrt(horizontalSquared + local[2] * local[2]);
    if (horizontal > 0.0f)
        shenmue::matrix_stack::RotateZSinCos(local[1] / horizontal, local[0] / horizontal);
    else
        shenmue::matrix_stack::RotateZSinCos(0.0f, 1.0f);
    if (distance > 0.0f)
        shenmue::matrix_stack::RotateYSinCos(-local[2] / distance, horizontal / distance);
    else
        shenmue::matrix_stack::RotateYSinCos(0.0f, 1.0f);
    return distance;
}

float LimitCosine(float value) {
    return value > 1.0f ? 1.0f : value < -1.0f ? -1.0f : value;
}

void SolveFaceJoint(const Matrix4x4 &matrix, Vector3 &position, const FaceJoint &target, const FaceJoint &source) {
    const float distance = AimFaceJoint(matrix, position);
    if (source.links != 1) {
        const float first = source.lengths[0], second = source.lengths[1];
        const float firstSquared = first * first, secondSquared = second * second, distanceSquared = distance * distance;
        const float bend = LimitCosine((secondSquared - distanceSquared + firstSquared) / (2.0f * first * second));
        const float aim = LimitCosine((distanceSquared + firstSquared - secondSquared) / (2.0f * first * distance));
        shenmue::matrix_stack::RotateZSinCos(-std::sqrt(1.0f - aim * aim), aim);
        Matrix4x4::preTranslate(target.lengths[0], 0.0f, 0.0f);
        shenmue::matrix_stack::RotateZSinCos(std::sqrt(1.0f - bend * bend), -bend);
        Matrix4x4::preTranslate(target.lengths[1], 0.0f, 0.0f);
    } else {
        Matrix4x4::preTranslate(target.lengths[0], 0.0f, 0.0f);
    }
    shenmue::matrix_stack::GetTranslation(&position);
}

} // namespace

extern "C" void BuildFaceMorphDeltas(int frame, int count, const void *source, const void *target, const void *keys, const void *tracks, Vector3 *deltas) {
    const FaceJoint *sourceJoint = static_cast<const FaceJoint *>(source);
    const FaceJoint *targetJoint = static_cast<const FaceJoint *>(target);
    const FaceTrack *track = static_cast<const FaceTrack *>(tracks);
    shenmue::matrix_stack::Matrix4x4_Push(0);
    for (int joint = 0; joint < count; ++joint, ++sourceJoint, ++targetJoint, track += 3, ++deltas) {
        if (!track[0].count) {
            deltas->x = deltas->y = deltas->z = 0.0f;
            continue;
        }
        float samples[3];
        for (int axis = 0; axis < 3; ++axis)
            samples[axis] = SampleFaceTrack(track[axis].count,
                reinterpret_cast<const FaceKey *>(static_cast<const unsigned char *>(keys) + track[axis].offset * 16), frame);
        Vector3 position = {samples[0], samples[1], samples[2]};
        BuildFaceJoint(*sourceJoint);
        const Matrix4x4 matrix = shenmue::host_math::current;
        BuildFaceJoint(*targetJoint);
        SolveFaceJoint(matrix, position, *targetJoint, *sourceJoint);
        deltas->x = position.x - targetJoint->base.x;
        deltas->y = position.y - targetJoint->base.y;
        deltas->z = position.z - targetJoint->base.z;
    }
    shenmue::s2::PopCurrentMatrix(1);
}

extern "C" void ApplyFaceMorphWeights(Vector3 *out, const Vector3 *base, const Vector3 *deltas, const FaceWeightTable *weights, int count) {
    const std::int32_t *index = weights->indices;
    const float *weight = weights->weights;
    for (int vertex = 0; vertex < count; ++vertex) {
        Vector3 sum = {0.0f, 0.0f, 0.0f};
        for (std::int32_t influence = 0; influence < weights->counts[vertex]; ++influence, ++index, ++weight) {
            sum.x += *weight * deltas[*index].x;
            sum.y += *weight * deltas[*index].y;
            sum.z += *weight * deltas[*index].z;
        }
        out[vertex].x = sum.x + base[vertex].x;
        out[vertex].y = sum.y + base[vertex].y;
        out[vertex].z = sum.z + base[vertex].z;
    }
}

extern "C" void CompareFaceMorphPositions(int count, const Vector3 *first, const Vector3 *second, unsigned char *changed) {
    for (int vertex = 0; vertex < count; ++vertex)
        changed[vertex] = first[vertex].x == second[vertex].x && first[vertex].y == second[vertex].y && first[vertex].z == second[vertex].z ? 0 : 1;
}

extern "C" float am2SquaredMagnitude(const Vector3 *value) {
    return value->x * value->x + value->y * value->y + value->z * value->z;
}

#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
namespace shenmue {
namespace s2 {

std::int32_t nlsndStreamGetCommandResult() {
    return 0;
}

std::int32_t SOND_ReadDriverWordEC() {
    return 0;
}

} // namespace s2
} // namespace shenmue
#endif

#if defined(SHENMUE_TARGET_S2_DC_EU)
namespace shenmue {
namespace dc {
namespace sdk {

void SetBackgroundColours(std::uint32_t first, std::uint32_t second, std::uint32_t third) {
    njSetBackColor(first, second, third);
}

} // namespace sdk
} // namespace dc
} // namespace shenmue
#endif
