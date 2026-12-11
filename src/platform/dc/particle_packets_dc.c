#include "platform/dc/particle_renderer_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1 || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM))
#include <machine.h>
#include "common/types_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/particle_simulation_dc.h"
#include <stdint.h>

static void FlushParticlePacket(uint32_t cursor) {
    _builtin_prefetch((void *)cursor);
}

static void StoreParticlePacket(uint32_t cursor, uint32_t word, uint32_t value) { ((volatile uint32_t *)(cursor))[word] = value; }

static void StoreParticleFloat(uint32_t cursor, uint32_t word, float value) { StoreParticlePacket(cursor, word, floatAsU32(value)); }

static void StoreParticlePosition(uint32_t cursor, const Vector4 *position, float inverseDepth, uint32_t control) {
    StoreParticleFloat(cursor, 3, inverseDepth);
    StoreParticleFloat(cursor, 2, position->y * inverseDepth);
    StoreParticleFloat(cursor, 1, position->x * inverseDepth);
    StoreParticlePacket(cursor, 0, control);
}

static Vector4 TransformParticleCorner(float x, float y) {
    Vector3 point;
    Vector4 transformed;
    point.x = x;
    point.y = y;
    point.z = 0.0f;
    TransformPosition(&point, &transformed);
    return transformed;
}

static void StoreParticleTexcoords(uint32_t cursor, uint32_t corner, bool reverse) {
    float u = corner >= 2 ? 1.0f : 0.0f;
    float v = corner & 1U ? 1.0f : 0.0f;
    if (reverse) {
        u = 1.0f - u;
        v = 1.0f - v;
    }
    StoreParticleFloat(cursor, 5, v);
    StoreParticleFloat(cursor, 4, u);
}

static uint32_t DrawParticleQuad(uint32_t cursor, float width, float height, uint32_t colour, uint32_t mode, bool callbacks) {
    float lastInverse;
    Vector4 last;
    float inverseDepth;
    const bool textured = (mode & 2U) != 0;
    const bool delayedFlush = (mode & 1U) != 0;
    const float threshold = delayedFlush ? g_particleClipDepthThreshold : 0.0f;
    const uint32_t start = cursor;
    float x = -width;
    float y = height;
    Vector4 position;
    position = TransformParticleCorner(x, y);
    StoreParticlePacket(cursor, 6, colour);
    if (mode == 3)
        StoreParticleTexcoords(cursor, 0, true);
    if (!(position.w > threshold))
        return start;
    inverseDepth = 1.0f / position.w;
    if (mode == 2)
        StoreParticleTexcoords(cursor, 0, false);
    y -= height;
    y -= height;
    StoreParticlePosition(cursor, &position, inverseDepth, cursor + 4);
    if (!delayedFlush)
        FlushParticlePacket(cursor);

    position = TransformParticleCorner(x, y);
    cursor += 32;
    StoreParticlePacket(cursor, 6, colour);
    if (mode == 3)
        StoreParticleTexcoords(cursor, 1, true);
    if (!(position.w > threshold)) {
        if (delayedFlush) {
            StoreParticlePacket(cursor - 32, 0, UINT32_MAX);
            FlushParticlePacket(cursor - 32);
        }
        return start;
    }
    if (delayedFlush)
        FlushParticlePacket(cursor - 32);
    inverseDepth = 1.0f / position.w;
    if (mode == 2)
        StoreParticleTexcoords(cursor, 1, false);
    x += width;
    x += width;
    y += height;
    y += height;
    StoreParticlePosition(cursor, &position, inverseDepth, cursor + 4);
    if (!delayedFlush)
        FlushParticlePacket(cursor);

    position = TransformParticleCorner(x, y);
    cursor += 32;
    StoreParticlePacket(cursor, 6, colour);
    if (mode == 3)
        StoreParticleTexcoords(cursor, 2, true);
    if (!(position.w > threshold)) {
        if (delayedFlush) {
            StoreParticlePacket(cursor - 32, 0, UINT32_MAX);
            FlushParticlePacket(cursor - 32);
            FlushParticlePacket(cursor - 32);
        }
        return start;
    }
    if (delayedFlush)
        FlushParticlePacket(cursor - 32);
    inverseDepth = 1.0f / position.w;
    if (mode == 2)
        StoreParticleTexcoords(cursor, 2, false);
    y -= height;
    y -= height;
    last = TransformParticleCorner(x, y);
    if (!(last.w > threshold)) {
        if (delayedFlush) {
            StoreParticlePacket(cursor, 0, UINT32_MAX);
            FlushParticlePacket(cursor);
        }
        return mode == 2 && !callbacks ? start - 8 : start;
    }
    lastInverse = 1.0f / last.w;
    StoreParticlePosition(cursor, &position, inverseDepth, cursor + 4);
    FlushParticlePacket(cursor);
    cursor += 32;
    StoreParticlePacket(cursor, 6, colour);
    if (textured)
        StoreParticleTexcoords(cursor, 3, mode == 3);
    StoreParticlePosition(cursor, &last, lastInverse, UINT32_MAX);
    FlushParticlePacket(cursor);
    return cursor + 32;
}

static uint32_t DrawParticleBillboard(uint32_t cursor, float width, float height, uint32_t colour) {
    float fourthInverse;
    Vector4 fourth;
    float thirdInverse;
    Vector4 third;
    float secondInverse;
    float firstInverse;
    uint32_t start;
    Vector4 second;
    float x = -width;
    float y = height;
    Vector4 first;
    first = TransformParticleCorner(x, y);
    y -= height;
    y -= height;
    second = TransformParticleCorner(x, y);
    if (!(first.w > 0.0f) || !(second.w > 0.0f))
        return cursor;
    start = cursor;
    firstInverse = 1.0f / first.w;
    secondInverse = 1.0f / second.w;
    x += width;
    x += width;
    y += height;
    y += height;
    StoreParticlePacket(cursor, 6, colour);
    StoreParticleTexcoords(cursor, 0, false);
    StoreParticlePosition(cursor, &first, firstInverse, cursor + 4);
    FlushParticlePacket(cursor);
    cursor += 32;
    third = TransformParticleCorner(x, y);
    StoreParticlePacket(cursor, 6, colour);
    if (!(third.w > 0.0f))
        return start;
    thirdInverse = 1.0f / third.w;
    y -= height;
    y -= height;
    StoreParticleTexcoords(cursor, 1, false);
    StoreParticlePosition(cursor, &second, secondInverse, cursor + 4);
    FlushParticlePacket(cursor);
    cursor += 32;
    fourth = TransformParticleCorner(x, y);
    StoreParticlePacket(cursor, 6, colour);
    if (!(fourth.w > 0.0f))
        return start;
    fourthInverse = 1.0f / fourth.w;
    StoreParticleTexcoords(cursor, 2, false);
    StoreParticlePosition(cursor, &third, thirdInverse, cursor + 4);
    FlushParticlePacket(cursor);
    cursor += 32;
    StoreParticlePacket(cursor, 6, colour);
    StoreParticleTexcoords(cursor, 3, false);
    StoreParticlePosition(cursor, &fourth, fourthInverse, UINT32_MAX);
    FlushParticlePacket(cursor);
    return cursor + 32;
}

static void SaveParticleMatrix(Matrix4x4 *saved) {
    Matrix4x4 matrix;
    njGetMatrix(&matrix);
    {
        uint32_t pair;
        for (pair = 0; pair < 8; ++pair) {
            uint32_t word;
            for (word = 0; word < 2; ++word)
                ((float *)&saved->rows[pair / 2])[(pair % 2) * 2 + word] = ((float *)&matrix.rows[(7 - pair) / 2])[((7 - pair) % 2) * 2 + word];
        }
    }
}

static void RestoreParticleMatrix(const Matrix4x4 *saved) {
    Matrix4x4 matrix;
    {
        uint32_t pair;
        for (pair = 0; pair < 8; ++pair) {
            uint32_t word;
            for (word = 0; word < 2; ++word)
                ((float *)&matrix.rows[pair / 2])[(pair % 2) * 2 + word] = ((float *)&saved->rows[(7 - pair) / 2])[((7 - pair) % 2) * 2 + word];
        }
    }
    njSetMatrix(0, &matrix);
}

static void SetParticleTranslation(const Vector4 *center, bool unitAxes) {
    Matrix4x4 matrix;
    njGetMatrix(&matrix);
    if (unitAxes) {
        matrix.rows[0].x = 1.0f;
        matrix.rows[0].y = 0.0f;
        matrix.rows[0].z = 0.0f;
        matrix.rows[1].x = 0.0f;
        matrix.rows[1].y = 1.0f;
        matrix.rows[1].z = 0.0f;
        matrix.rows[2].x = 0.0f;
        matrix.rows[2].y = 0.0f;
        matrix.rows[2].z = 1.0f;
    }
    matrix.rows[3] = *center;
    njSetMatrix(0, &matrix);
}

static void RotateParticle(int32_t angle, uint32_t axis) {
    Vector2 rotation;
    CalculateFixedSinCos((uint32_t)(angle), &rotation);
    switch (axis) {
    case 0:
        RotateXSinCos(rotation.x, rotation.y);
        break;
    case 1:
        RotateYSinCos(rotation.x, rotation.y);
        break;
    case 2:
        RotateZSinCos(rotation.x, rotation.y);
        break;
    }
}

static uint32_t DrawParticleQuads(ParticleChannel *channel, uint32_t cursor, uint32_t mode, bool callbacks) {
    uint32_t count;
    Particle *particle;
    float height;
    float width;
    Matrix4x4 *saved;
    if (callbacks) {
        if (mode == 0)
            saved = g_particleFullSecondMatrix;
        else if (mode == 1)
            saved = &g_particleXyMatrix;
        else if (mode == 2)
            saved = g_particleFullMatrix;
        else
            saved = &g_particleXyzMatrix;
    } else {
        if (mode == 0)
            saved = g_particleCompactSecondMatrix;
        else if (mode == 1)
            saved = &g_particleCompactXyMatrix;
        else if (mode == 2)
            saved = g_particleCompactMatrix;
        else
            saved = &g_particleCompactXyzMatrix;
    }
    SaveParticleMatrix(saved);
    width = channel->scaleX;
    height = channel->scaleY;
    if (!(mode & 1U))
        GetPreviousMatrix(saved + 1);
    particle = (Particle *)(channel->particles);
    count = (uint32_t)(channel->count);
    do {
        if (!(mode & 1U))
            GetPreviousMatrix(0);
        if (callbacks)
            particle->update(particle, channel);
        if (particle->flags & 0x80000000U) {
            float particleHeight;
            float particleWidth;
            Vector4 center;
            TransformPosition(&particle->position, &center);
            SetParticleTranslation(&center, !(mode & 1U));
            if (mode & 1U) {
                RotateParticle(particle->phase0, 0);
                RotateParticle(particle->phase1, 1);
                RotateParticle(particle->phase2, 2);
            } else {
                RotateParticle(particle->phase1, 2);
                if (mode == 0 || !callbacks)
                    RotateParticle(particle->phase2, 1);
                Matrix4x4_Push(&g_particleRenderMatrix);
                MultiplyPreviousMatrix();
                DiscardParticleMatrix(1);
            }
            particleWidth = width * particle->scale;
            particleHeight = height * particle->scale;
            cursor = mode == 2 && callbacks ? DrawParticleBillboard(cursor, particleWidth, particleHeight, particle->colour)
                                            : DrawParticleQuad(cursor, particleWidth, particleHeight, particle->colour, mode, callbacks);
        }
        RestoreParticleMatrix(saved);
        ++particle;
    } while (--count);
    return cursor;
}

static uint32_t DrawParticleSprites(ParticleChannel *channel, uint32_t cursor, bool textured, bool callbacks, float width, float height) {
    CompactParticle *particle = (CompactParticle *)(channel->particles);
    uint32_t count = (uint32_t)(channel->count);
    do {
        if (callbacks)
            particle->update((Particle *)(particle), channel);
        if (particle->flags & 0x80000000U) {
            Vector4 position;
            TransformPosition(&particle->position, &position);
            if (position.w > 0.0f) {
                const float inverseDepth = 1.0f / position.w;
                float x = position.x * inverseDepth;
                float y = position.y * inverseDepth;
                const float spriteWidth = width * inverseDepth;
                const float spriteHeight = height * inverseDepth;
                if (textured && callbacks) {
                    const float right = x + spriteWidth;
                    const float top = y - spriteHeight;
                    StoreParticleFloat(cursor, 6, inverseDepth);
                    StoreParticleFloat(cursor, 7, right);
                    StoreParticleFloat(cursor, 4, x);
                    StoreParticleFloat(cursor, 5, top);
                    StoreParticleFloat(cursor, 2, y);
                    StoreParticleFloat(cursor, 3, inverseDepth);
                    StoreParticleFloat(cursor, 1, x);
                    StoreParticlePacket(cursor, 0, UINT32_MAX);
                    FlushParticlePacket(cursor);
                    cursor += 32;
                    StoreParticlePacket(cursor, 6, 0);
                    StoreParticleFloat(cursor, 7, 1.0f);
                    StoreParticleFloat(cursor, 4, x);
                    StoreParticlePacket(cursor, 5, 0x00003f80U);
                    StoreParticleFloat(cursor, 2, right);
                    StoreParticleFloat(cursor, 3, top + spriteHeight);
                    StoreParticleFloat(cursor, 0, top);
                    StoreParticleFloat(cursor, 1, inverseDepth);
                    FlushParticlePacket(cursor);
                    cursor += 32;
                } else {
                    StoreParticlePacket(cursor, 0, UINT32_MAX);
                    StoreParticleFloat(cursor, 1, x);
                    StoreParticleFloat(cursor, 2, y);
                    StoreParticleFloat(cursor, 3, inverseDepth);
                    StoreParticleFloat(cursor, 4, x);
                    y -= spriteHeight;
                    StoreParticleFloat(cursor, 5, y);
                    StoreParticleFloat(cursor, 6, inverseDepth);
                    x += spriteWidth;
                    StoreParticleFloat(cursor, 7, x);
                    FlushParticlePacket(cursor);
                    cursor += 32;
                    StoreParticleFloat(cursor, 0, y);
                    StoreParticleFloat(cursor, 1, inverseDepth);
                    StoreParticleFloat(cursor, 2, x);
                    y += spriteHeight;
                    StoreParticleFloat(cursor, 3, y);
                    if (textured) {
                        StoreParticlePacket(cursor, 5, 0x00003f80U);
                        StoreParticlePacket(cursor, 6, 0);
                        StoreParticleFloat(cursor, 7, 1.0f);
                    }
                    FlushParticlePacket(cursor);
                    cursor += 32;
                }
            }
        }
        ++particle;
    } while (--count);
    return cursor;
}

static void RunParticleCallbacks(ParticleChannel *channel, bool compact, bool callbacks) {
    SHEN_BYTE *particle;
    uint32_t count;
    SaveParticleMatrix(&g_particleCallbackMatrix);
    particle = (SHEN_BYTE *)(channel->particles);
    count = (uint32_t)(channel->count);
    do {
        if (callbacks)
            ((Particle *)(particle))->update((Particle *)(particle), channel);
        particle += compact ? sizeof(CompactParticle) : sizeof(Particle);
        RestoreParticleMatrix(&g_particleCallbackMatrix);
    } while (--count);
}

void DrawParticleChannels() {
    uint32_t cursors[2];
    uint32_t *vertexBuffers;
    PrepareParticleTransform();
    vertexBuffers = g_sdkVertexBufferPointers;
    cursors[0] = (vertexBuffers[0] & 0x03ffffffU) | 0xe0000000U;
    cursors[1] = (vertexBuffers[2] & 0x03ffffffU) | 0xe0000000U;
    {
        size_t channelIndex;
        for (channelIndex = 0; channelIndex < 16; ++channelIndex) {
            bool callbacks;
            uint32_t queue;
            uint32_t cursor;
            uint32_t list;
            float height;
            float width;
            ParticleChannel *channel = &g_particleChannels[channelIndex];
            const uint32_t flags = channel->flags;
            if (!(flags & 0x80000000U))
                continue;
            width = g_particleProjectionScales.x * channel->scaleX;
            height = g_particleProjectionScales.w * channel->scaleY;
            list = flags >> 30U & 1U;
            cursor = cursors[list];
            queue = list ? 12 : 16;
            *(volatile uint32_t *)(0xff000038U) = queue;
            *(volatile uint32_t *)(0xff00003cU) = queue;
            StoreParticlePacket(cursor, 4, channel->colour);
            StoreParticlePacket(cursor, 3, channel->context.texture);
            StoreParticlePacket(cursor, 2, channel->context.tsp);
            StoreParticlePacket(cursor, 1, channel->context.isp);
            StoreParticlePacket(cursor, 0, channel->context.flags);
            FlushParticlePacket(cursor);
            cursor += 32;
            callbacks = !(flags & 0x02000000U);
            if (flags & 0x04000000U)
                RunParticleCallbacks(channel, flags & 0x20000000U, callbacks);
            else {
                const uint32_t mode = flags >> 27U & 7U;
                cursor =
                    mode < 4 ? DrawParticleQuads(channel, cursor, mode, callbacks) : DrawParticleSprites(channel, cursor, mode >= 6, callbacks, width, height);
            }
            cursors[list] = cursor;
        }
    }
    Matrix4x4_Pop(1);
    vertexBuffers[2] = (cursors[1] & 0x03ffffffU) | (vertexBuffers[2] & 0xfc000001U);
    *(volatile uint32_t *)(0xff000038U) = 12;
    *(volatile uint32_t *)(0xff00003cU) = 12;
}

#endif
