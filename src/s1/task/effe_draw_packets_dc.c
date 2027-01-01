#include "shenmue_dc.h"
#include "s1/task/effe_weather_dc.h"

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
#include "enhancements/misc_mods_dc.h"

void EFFE_SkipWeatherGroup(void) {
}
#endif

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1 && !SHENMUE_DC_MODS

#elif SHENMUE_IS_DC && (SHENMUE_IS_S1 || (SHENMUE_IS_DEMO && SHENMUE_DC_HOST) || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM))
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "platform/dc/ninja_dc.h"
#include "s1/task/effe_owner_dc.h"
#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>
#include "enhancements/misc_mods_dc.h"
void syCachePREF(void *address, uint32_t size);
struct WeatherPacketCursor {
    uint32_t opaque;
    uint32_t transparent;
};
static void SetWeatherStoreQueue(uint32_t address) {
    *((volatile uint32_t *)(0xff000038U)) = address;
    *((volatile uint32_t *)(0xff00003cU)) = address;
}
static void FlushWeatherStoreQueue(uint32_t address) {
    syCachePREF(((void *)(address)), 32);
}
static void WriteWeatherWord(uint32_t address, uint32_t value) {
    *((volatile uint32_t *)(address)) = value;
}
static void WriteWeatherFloat(uint32_t address, float value) {
    WriteWeatherWord(address, floatAsU32(value));
}
static void WriteWeatherMaterial(uint32_t *cursor, const ModelPolygonContext *material, uint32_t colour) {
    WriteWeatherWord(*cursor, material->flags);
    WriteWeatherWord(*cursor + 4, material->isp);
    WriteWeatherWord(*cursor + 8, material->tsp);
    WriteWeatherWord(*cursor + 12, material->texture);
    WriteWeatherWord(*cursor + 16, colour);
    FlushWeatherStoreQueue(*cursor);
    *cursor += 32;
}
static void RestoreWeatherTransform(const Matrix4x4 *matrix) {
    LoadMatrix(matrix);
}

static void DrawWeatherSnow(WeatherNodeData *node, WeatherParticlePool *pool, uint32_t flags, float size, uint32_t *cursor) {
    int32_t index;
    WeatherSnowParticle *particle = ((WeatherSnowParticle *)(pool->records));
    const bool suppressCallbacks = (flags & 0x10000000U) != 0;
    for (index = 0; index < pool->renderCount; ++index, ++particle) {
        Vector4 projected;
        float inverseDepth;
        float x;
        float y;
        float extent;
        if (!suppressCallbacks)
            particle->update(particle, node);
        if (!(particle->flags & 0x80000000U))
            continue;

        TransformPosition(&particle->position, &projected);
        if (!(projected.w > g_weatherFrameStep))
            continue;
        inverseDepth = 1.0f / projected.w;
        WriteWeatherWord(*cursor, 0xffffffffU);
        x = projected.x * inverseDepth;
        y = projected.y * inverseDepth;
        if (x > 640.0f || y > 480.0f || !(x > 0.0f) || !(y > 0.0f))
            continue;
        extent = size * inverseDepth;
        WriteWeatherFloat(*cursor + 4, x);
        WriteWeatherFloat(*cursor + 8, y);
        WriteWeatherFloat(*cursor + 12, inverseDepth);
        WriteWeatherFloat(*cursor + 16, x);
        y -= extent;
        WriteWeatherFloat(*cursor + 20, y);
        WriteWeatherFloat(*cursor + 24, inverseDepth);
        x += extent;
        WriteWeatherFloat(*cursor + 28, x);
        FlushWeatherStoreQueue(*cursor);
        *cursor += 32;
        WriteWeatherFloat(*cursor, y);
        WriteWeatherFloat(*cursor + 4, inverseDepth);
        WriteWeatherFloat(*cursor + 8, x);
        y += extent;
        WriteWeatherFloat(*cursor + 12, y);
        WriteWeatherWord(*cursor + 20, 0x00003f80U);
        WriteWeatherWord(*cursor + 24, 0);
        WriteWeatherWord(*cursor + 28, 0x3f800000U);
        FlushWeatherStoreQueue(*cursor);
        *cursor += 32;
    }
}

static void SetWeatherParticleTransform(const Vector3 *position, const Vector3i *angles) {
    Matrix4x4 matrix;
    Vector4 centre;
    TransformPosition(position, &centre);

    GetMatrix(&matrix);
    matrix.rows[3] = centre;
    LoadMatrix(&matrix);
    RotateCurrentX(angles->x);
    RotateCurrentY(angles->y);
    RotateCurrentZ(angles->z);
}

static void DrawWeatherQuad(uint32_t *cursor, float width, float height, uint32_t colour, bool textured) {
    float inverseDepth;
    uint32_t previous;
    Vector4 final;
    float finalInverseDepth;
    Vector3 corner;
    Vector4 projected;
    corner.x = -width;
    corner.y = height;
    corner.z = 0.0f;
    TransformPosition(&corner, &projected);
    (*cursor) += 24;
    WriteWeatherWord((*cursor), colour);
    if (textured) {
        WriteWeatherFloat((*cursor) - 4, 1.0f);
        WriteWeatherFloat((*cursor) - 8, 1.0f);
    }
    (*cursor) -= 8;
    if (!(projected.w > g_weatherFrameStep)) {
        (*cursor) -= 16;
        return;
    }
    inverseDepth = 1.0f / projected.w;
    corner.y -= height;
    corner.y -= height;
    (*cursor) -= 4;
    WriteWeatherFloat((*cursor), inverseDepth);
    (*cursor) -= 4;
    WriteWeatherFloat((*cursor), projected.y * inverseDepth);
    (*cursor) -= 4;
    WriteWeatherFloat((*cursor), projected.x * inverseDepth);
    (*cursor) -= 4;
    WriteWeatherWord((*cursor), (*cursor));
    previous = (*cursor);

    TransformPosition(&corner, &projected);
    (*cursor) += 56;
    WriteWeatherWord((*cursor), colour);
    if (textured) {
        WriteWeatherFloat((*cursor) - 4, 0.0f);
        WriteWeatherFloat((*cursor) - 8, 1.0f);
    }
    (*cursor) -= 8;
    if (!(projected.w > g_weatherFrameStep)) {
        WriteWeatherWord(previous, 0xffffffffU);
        FlushWeatherStoreQueue(previous);
        (*cursor) -= 48;
        return;
    }
    FlushWeatherStoreQueue(previous);
    inverseDepth = 1.0f / projected.w;
    corner.x += width;
    corner.x += width;
    corner.y += height;
    corner.y += height;
    (*cursor) -= 4;
    WriteWeatherFloat((*cursor), inverseDepth);
    (*cursor) -= 4;
    WriteWeatherFloat((*cursor), projected.y * inverseDepth);
    (*cursor) -= 4;
    WriteWeatherFloat((*cursor), projected.x * inverseDepth);
    (*cursor) -= 4;
    WriteWeatherWord((*cursor), (*cursor));
    previous = (*cursor);

    TransformPosition(&corner, &projected);
    (*cursor) += 56;
    WriteWeatherWord((*cursor), colour);
    if (textured) {
        WriteWeatherFloat((*cursor) - 4, 1.0f);
        WriteWeatherFloat((*cursor) - 8, 0.0f);
    }
    (*cursor) -= 8;
    if (!(projected.w > g_weatherFrameStep)) {
        WriteWeatherWord(previous, 0xffffffffU);
        FlushWeatherStoreQueue(previous);
        (*cursor) -= 80;
        return;
    }
    FlushWeatherStoreQueue(previous);
    inverseDepth = 1.0f / projected.w;
    corner.y -= height;
    corner.y -= height;

    TransformPosition(&corner, &final);
    if (!(final.w > g_weatherFrameStep)) {
        const uint32_t failed = (*cursor) - 16;
        WriteWeatherWord(failed, 0xffffffffU);
        FlushWeatherStoreQueue(failed);
        (*cursor) -= 80;
        return;
    }
    finalInverseDepth = 1.0f / final.w;
    (*cursor) -= 4;
    WriteWeatherFloat((*cursor), inverseDepth);
    (*cursor) -= 4;
    WriteWeatherFloat((*cursor), projected.y * inverseDepth);
    (*cursor) -= 4;
    WriteWeatherFloat((*cursor), projected.x * inverseDepth);
    (*cursor) -= 4;
    WriteWeatherWord((*cursor), (*cursor));
    FlushWeatherStoreQueue((*cursor));
    (*cursor) += 56;
    WriteWeatherWord((*cursor), colour);
    if (textured) {
        WriteWeatherFloat((*cursor) - 4, 0.0f);
        WriteWeatherFloat((*cursor) - 8, 0.0f);
    }
    (*cursor) -= 12;
    WriteWeatherFloat((*cursor), finalInverseDepth);
    (*cursor) -= 4;
    WriteWeatherFloat((*cursor), final.y * finalInverseDepth);
    (*cursor) -= 4;
    WriteWeatherFloat((*cursor), final.x * finalInverseDepth);
    (*cursor) -= 4;
    WriteWeatherWord((*cursor), 0xffffffffU);
    FlushWeatherStoreQueue((*cursor));
    (*cursor) += 32;
}

static void DrawWeatherRain(WeatherNodeData *node, WeatherParticlePool *pool, uint32_t flags, float width, float height, uint32_t colour,
    const Vector3i *rotation, uint32_t *cursor) {
    WeatherSnowParticle *particle;
    int32_t index;
    Matrix4x4 projection;
    GetMatrix(&projection);
    particle = ((WeatherSnowParticle *)(pool->records));
    for (index = 0; index < pool->renderCount; ++index, ++particle) {
        if (!(flags & 0x10000000U))
            particle->update(particle, node);
        if (particle->flags & 0x80000000U) {
            SetWeatherParticleTransform(&particle->position, rotation);
            DrawWeatherQuad(cursor, width, height, colour, false);
        }
        RestoreWeatherTransform(&projection);
    }
}

static void DrawWeatherRipples(WeatherNodeData *node, WeatherParticlePool *pool, uint32_t flags, float size, uint32_t *cursor) {
    WeatherRippleParticle *particle;
    int32_t index;
    Matrix4x4 projection;
    GetMatrix(&projection);
    particle = ((WeatherRippleParticle *)(pool->records));
    for (index = 0; index < pool->renderCount; ++index, ++particle) {
        if (!(flags & 0x10000000U))
            particle->update(particle, node);
        if (particle->flags & 0x80000000U) {
            float extent;
            Vector3i angles;
            angles.x = particle->angleX;
            angles.y = particle->angleY;
            angles.z = particle->angleZ;
            SetWeatherParticleTransform(&particle->position, &angles);
            extent = size * particle->scale;
            DrawWeatherQuad(cursor, extent, extent, *particle->colour, true);
        }
        RestoreWeatherTransform(&projection);
    }
}

static void ExecuteWeatherCallbacks(WeatherNodeData *node, WeatherParticlePool *pool, uint32_t flags, size_t stride) {
    Matrix4x4 projection;
    int32_t index;
    uint8_t *particle;
    if (flags & 0x10000000U)
        return;

    GetMatrix(&projection);
    particle = ((uint8_t *)(pool->records));
    for (index = 0; index < pool->renderCount; ++index, particle += stride) {
        ((WeatherSnowParticle *)(particle))->update(((WeatherSnowParticle *)(particle)), node);
        RestoreWeatherTransform(&projection);
    }
}

static void DrawWeatherGroup(WeatherNodeData *node, WeatherParticlePool *pool, uint32_t flags, const ModelPolygonContext *material, uint32_t colour,
    float width, float height, const Vector3i *rotation, float projectionScale, struct WeatherPacketCursor *cursors, size_t stride) {
    uint32_t *cursor;
    if (!(flags & 0x80000000U) || !pool->renderCount || !pool->records)
        return;
    cursor = flags & 0x40000000U ? &cursors->transparent : &cursors->opaque;
    SetWeatherStoreQueue(flags & 0x40000000U ? 12 : 16);
    WriteWeatherMaterial(cursor, material, colour);
    if (flags & 0x20000000U) {
        ExecuteWeatherCallbacks(node, pool, flags, stride);
        return;
    }
    switch ((flags >> 25) & 7U) {
    case 1:
        DrawWeatherRain(node, pool, flags, width, height, colour, rotation, cursor);
        break;
    case 3:
        DrawWeatherRipples(node, pool, flags, width, cursor);
        break;
    case 6:
    case 7:
        DrawWeatherSnow(node, pool, flags, projectionScale * width, cursor);
        break;
    default:
        break;
    }
}

void EFFE_DrawWeatherNodes(void *parameter) {
    static const Matrix4x4 screen = {{{320.0f, 0, 0, 0}, {0, -240.0f, 0, 0}, {0, 0, -0.5f, 0}, {320.0f, 240.0f, 0.5f, 1.0f}}};
    static const Vector3i zeroRotation = {0, 0, 0};
    Matrix4x4 projection;
    struct WeatherPacketCursor cursors;
    WeatherNodeData *node;
    Matrix4x4_Push(&screen);
    Matrix4x4_Multiply(g_matrixStack.entries[2].stack);
    GetMatrix(&projection);
    MultiplyPreviousMatrix();
    cursors.opaque = (g_sdkVertexBufferPointers[0] & 0x03ffffffU) | 0xe0000000U;
    cursors.transparent = (g_sdkVertexBufferPointers[2] & 0x03ffffffU) | 0xe0000000U;
    node = ((WeatherNodeData *)(parameter));
    do {
#if SHENMUE_DC_MODS && SHENMUE_IS_S1
        const int32_t rainCount = node->rain.pool.renderCount;
        uint32_t alpha = (node->rain.colour >> 24) * (uint32_t)MOD_VALUE(RainOpacity) / 100U;
        if (alpha > 255U)
            alpha = 255U;
        node->rain.pool.renderCount = rainCount * MOD_VALUE(RainDensity) / 100;
        DrawWeatherGroup(node, &node->rain.pool, node->rain.flags, &node->rain.material, (node->rain.colour & 0xffffffU) | (alpha << 24), node->rain.width,
            node->rain.height, &node->rain.rotation, projection.rows[0].x, &cursors, sizeof(WeatherSnowParticle));
        node->rain.pool.renderCount = rainCount;
#else
        DrawWeatherGroup(node, &node->rain.pool, node->rain.flags, &node->rain.material, node->rain.colour, node->rain.width, node->rain.height,
            &node->rain.rotation, projection.rows[0].x, &cursors, sizeof(WeatherSnowParticle));
#endif
        DrawWeatherGroup(node, &node->snow.pool, node->snow.flags, &node->snow.material, node->snow.colour, node->snow.size, 0.0f, &zeroRotation,
            projection.rows[0].x, &cursors, sizeof(WeatherSnowParticle));
        DrawWeatherGroup(node, &node->ripple.pool, node->ripple.flags, &node->ripple.material, node->ripple.colour, node->ripple.size, 0.0f, &zeroRotation,
            projection.rows[0].x, &cursors, sizeof(WeatherRippleParticle));
        node = node->next;
    } while (node);
    Matrix4x4_Pop(1);
    g_sdkVertexBufferPointers[2] = (cursors.transparent & 0x03ffffffU) | (g_sdkVertexBufferPointers[2] & -(uint32_t)0x03ffffffU);
    SetWeatherStoreQueue(12);
}

#endif
