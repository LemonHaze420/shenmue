#include "platform/dc/host/render/host_mt7.h"
#include "platform/dc/host/math/host_math.hpp"
#include "platform/dc/mt7.hpp"
#include "s2/model_dc.hpp"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <climits>
#if defined(_WIN32)
extern "C" __declspec(dllimport) std::size_t __stdcall VirtualQuery(const void *, void *, std::size_t);
struct HostMemoryRegion {
    void *BaseAddress, *AllocationBase;
    unsigned AllocationProtect;
    std::size_t RegionSize;
    unsigned State, Protect, Type;
};
static_assert(sizeof(HostMemoryRegion) == 28, "Windows x86 memory region ABI");
#else
extern "C" int dc_host_readable(const void *memory, std::size_t bytes);
#endif

namespace shenmue {
namespace s2 {
namespace HLib {
void *GetDynamicUseStoragePtr();
}
} // namespace s2
} // namespace shenmue
namespace shenmue {
namespace dc {
namespace sdk {
namespace {
const std::size_t maxPayload = 16U * 1024U * 1024U;
const std::uint32_t maxVertices = 1048576U;
struct Colour {
    float a, r, g, b;
};
struct Vertex {
    Vector4 projected;
    float u, v;
    Colour diffuse, specular;
    std::uint32_t sourceDiffuse, sourceSpecular, sourceNormal;
    bool packedColour;
    std::uint32_t packedDiffuse, packedSpecular;
    bool nativeNearBoundary;
    float nativeNearReciprocal;
};
struct VertexBuffer {
    Vertex *values;
    std::uint32_t count, capacity;
};
struct DrawContext {
    const std::uint32_t *material;
    const MT7LightingParameters *lighting;
    bool multiple;
    bool alternate;
    float inverseScale;
    VertexBuffer *vertices;
    const std::byte *meshBase, *materialBase, *primitiveBase, *streamRecord, *payloadEnd;
    std::uint32_t materialIndex, primitiveFlags, vertexCount, vertexIndex;
    bool nativeFastPath;
    std::uint32_t drawFlags;
};
DrawContext *colourContext;

[[noreturn]] void Error(const char *message, std::int32_t value = 0) {
    std::fprintf(stderr, "Native GameJam MT7: %s (%d)\n", message, value);
    std::fflush(stderr);
    std::abort();
}
template <typename T> T Read(const std::byte *data, std::size_t offset = 0) {
    T value;
    std::memcpy(&value, data + offset, sizeof(value));
    return value;
}
float WordFloat(std::uint32_t word) {
    float value;
    std::memcpy(&value, &word, 4);
    return value;
}
float Clamp(float v) {
    return v < 0.0f ? 0.0f : v > 1.0f ? 1.0f : v;
}
Colour Unpack(std::uint32_t argb) {
    const float scale = 1.0f / 255.0f;
    return {static_cast<float>(argb >> 24) * scale, static_cast<float>((argb >> 16) & 255) * scale, static_cast<float>((argb >> 8) & 255) * scale,
        static_cast<float>(argb & 255) * scale};
}
std::uint32_t Pack(const Colour &v) {
    return (static_cast<std::uint32_t>(Clamp(v.a) * 255.0f) << 24) | (static_cast<std::uint32_t>(Clamp(v.r) * 255.0f) << 16) |
        (static_cast<std::uint32_t>(Clamp(v.g) * 255.0f) << 8) | static_cast<std::uint32_t>(Clamp(v.b) * 255.0f);
}
Colour MaterialColour(const std::uint32_t *material, std::uint32_t offset, const Vector4 &scale) {
    return {WordFloat(material[offset]), WordFloat(material[offset + 1]) * scale.x, WordFloat(material[offset + 2]) * scale.y,
        WordFloat(material[offset + 3]) * scale.z};
}
void Append(VertexBuffer &buffer, const Vertex &vertex) {
    if (buffer.count == maxVertices)
        Error("primitive exceeds vertex limit");
    if (buffer.count == buffer.capacity) {
        std::uint32_t capacity = buffer.capacity ? buffer.capacity * 2U : 64U;
        if (capacity > maxVertices)
            capacity = maxVertices;
        void *memory = std::realloc(buffer.values, sizeof(Vertex) * capacity);
        if (!memory)
            Error("out of memory decoding geometry");
        buffer.values = static_cast<Vertex *>(memory);
        buffer.capacity = capacity;
    }
    buffer.values[buffer.count++] = vertex;
}

void Shade(const DrawContext &context, const Vector3 &position, const Vector3 &normal, std::int32_t format, Vertex &vertex) {
    vertex.diffuse = MaterialColour(context.material, 11, g_mt7DiffuseChannels);
    vertex.specular = {0, 0, 0, 0};
    if (format == -1)
        return;
    const float strength = WordFloat(context.material[10]);
    float red, green, blue;
    if (!context.multiple) {
        const float dot = host_math::Dot3(normal, context.lighting->lightDirection) * context.inverseScale;
        float amount = strength * context.lighting->ambient + (dot > 0.0f ? dot : 0.0f);
        if (g_mt7ReflectedDirection) {
            const float reflected = host_math::Dot3(normal, *g_mt7ReflectedDirection);
            amount += reflected > 0.0f ? reflected : 0.0f;
        }
        red = green = blue = amount;
    } else {
        red = g_ambientLight.y * strength;
        green = g_ambientLight.z * strength;
        blue = g_ambientLight.w * strength;
        for (std::uint32_t index = 0; index < kLightCount; ++index) {
            if (!(g_enabledLightMask & (1U << index)))
                continue;
            const std::uint32_t *record = g_lightRecords[index];
            if (!(record[0] & 0xffffU))
                continue;
            const std::uint32_t type = (record[0] >> 16) & 7U;
            float amount = 0.0f;
            const Vector3 direction = {WordFloat(record[0x80 / 4]), WordFloat(record[0x84 / 4]), WordFloat(record[0x88 / 4])};
            if (type == 2) {
                amount = -host_math::Dot3(normal, direction);
            } else if (type == 3 || type == 4) {
                const Vector3 light = {WordFloat(record[0x74 / 4]), WordFloat(record[0x78 / 4]), WordFloat(record[0x7c / 4])};
                const Vector3 delta = {light.x - position.x, light.y - position.y, light.z - position.z};
                const float square = host_math::Dot3(delta, delta);
                const float range = WordFloat(record[0x98 / 4]);
                if (!(range > square))
                    continue;
                if (!(square > 0.0f))
                    continue;
                const float inverse = host_math::InverseSqrt(square);
                amount = host_math::Dot3(normal, delta) * inverse;
                if (!(amount > 0.0f))
                    continue;
                float attenuation = inverse * inverse;
                attenuation *= attenuation;
                attenuation *= attenuation;
                attenuation *= WordFloat(record[0x4c / 4]);
                if (attenuation > 1.0f)
                    attenuation = 1.0f;
                amount *= attenuation;
                if (type == 4) {
                    const float cone = -host_math::Dot3(delta, direction) * inverse;
                    const float threshold = WordFloat(record[0x58 / 4]);
                    if (cone < threshold)
                        continue;
                    amount *= (cone - threshold) * WordFloat(record[0x9c / 4]);
                }
            } else {
                continue;
            }
            if (amount > 0.0f) {
                red += WordFloat(record[0x18 / 4]) * amount;
                green += WordFloat(record[0x1c / 4]) * amount;
                blue += WordFloat(record[0x20 / 4]) * amount;
            }
        }
    }
    vertex.diffuse.r *= red;
    vertex.diffuse.g *= green;
    vertex.diffuse.b *= blue;
    if (context.multiple) {
        if (context.alternate) {
            vertex.specular = MaterialColour(context.material, 15, g_mt7SpecularChannels);
            vertex.specular.a = 0.0f;
            vertex.specular.r *= red - 1.0f;
            vertex.specular.g *= green - 1.0f;
            vertex.specular.b *= blue - 1.0f;
        }
        return;
    }
    if (format > 0) {
        const float projection = host_math::Dot3(normal, context.lighting->viewDirection);
        if (projection > 309.0f) {
            std::int32_t sample = static_cast<std::int32_t>(projection) - 309;
            if (sample > 127)
                sample = 127;
            const float specular = g_mt7SpecularLookup[format][sample];
            vertex.specular = MaterialColour(context.material, 15, g_mt7SpecularChannels);
            vertex.specular.r *= specular;
            vertex.specular.g *= specular;
            vertex.specular.b *= specular;
        }
    }
}

void ConvertVertexColours(bool floating, bool modulate) {
    if (!colourContext)
        Error("vertex colour callback has no active packet");
    for (std::uint32_t index = 0; index < colourContext->vertices->count; ++index) {
        Vertex &vertex = colourContext->vertices->values[index];
        vertex.diffuse = Unpack(vertex.sourceDiffuse);
        vertex.specular = floating ? Colour{0, 0, 0, 0} : Unpack(vertex.sourceSpecular);
        if (modulate) {
            if (static_cast<std::int8_t>(vertex.sourceNormal >> 24) > 0)
                Error("additional directional lighting on a packed colour vertex is not ported");
            vertex.diffuse.r *= g_mt7DiffuseChannels.x;
            vertex.diffuse.g *= g_mt7DiffuseChannels.y;
            vertex.diffuse.b *= g_mt7DiffuseChannels.z;
            vertex.specular.r *= g_mt7SpecularChannels.x;
            vertex.specular.g *= g_mt7SpecularChannels.y;
            vertex.specular.b *= g_mt7SpecularChannels.z;
        }
        if (!floating) {
            vertex.packedColour = true;
            vertex.packedDiffuse = Pack(vertex.diffuse);
            vertex.packedSpecular = Pack(vertex.specular);
        }
    }
}

std::int32_t TruncateSH4(float value) {
    if (std::isnan(value) || value <= -2147483648.0f)
        return INT32_MIN;
    if (value >= 2147483648.0f)
        return INT32_MAX;
    return static_cast<std::int32_t>(value);
}
std::uint32_t PackBumpLighting(const DrawContext &context, const std::byte *record) {
    const Vector3 normal = Read<Vector3>(record, 12);
    const Vector3 tangent = Read<Vector3>(record, 24);
    const Vector3 bitangent = Read<Vector3>(record, 36);
    Vector3 light = context.multiple ? g_mt7LightingParameters.lightDirection : context.lighting->lightDirection;
    const float scale = WordFloat(context.material[17]);
    if (!context.multiple) {
        light.x *= context.inverseScale;
        light.y *= context.inverseScale;
        light.z *= context.inverseScale;
    }
    light.x *= scale;
    light.y *= scale;
    light.z *= scale;
    const float normalDot = host_math::Dot3(normal, light);
    const float normalAmount = normalDot > 0.0f ? normalDot : 0.0f;
    float along = host_math::Dot3(tangent, light);
    float across = host_math::Dot3(bitangent, light);
    unsigned octant = along < 0.0f ? 1U : 0U;
    if (along < 0.0f)
        along = -along;
    if (across < 0.0f) {
        across = -across;
        octant |= 4U;
    }
    if (across > along) {
        const float swap = across;
        across = along;
        along = swap;
        octant |= 2U;
    }
    static const std::uint16_t angleOctants[8] = {0x0000, 0x0101, 0x0081, 0x0080, 0x01ff, 0x0100, 0x0180, 0x0181};
    const std::uint16_t quadrant = angleOctants[octant];
    const float ratio = across / along;
    const unsigned sample = static_cast<std::uint32_t>(TruncateSH4(host_math::Fmac(128.0f, ratio, 0.5f))) & 255U;
    if (sample > 128)
        Error("bump angle table index outside native range", sample);
    const unsigned delta = sample == 128 ? 32U : g_mt7VertexAngleLookup[sample];
    const std::uint32_t encoded = static_cast<std::uint32_t>(TruncateSH4(WordFloat(context.material[15]) * 255.0f));
    const float intensity = static_cast<float>(encoded & 255U);
    std::uint32_t packed = static_cast<std::uint32_t>(TruncateSH4(WordFloat(context.material[16]) * 255.0f)) << 24;
    packed |= encoded & 0xffff0000U;
    packed += static_cast<std::uint32_t>(TruncateSH4(normalAmount * intensity)) << 16;
    packed += static_cast<std::uint32_t>(TruncateSH4(::sqrtf(1.0f - normalAmount * normalAmount) * intensity)) << 8;
    return packed + (quadrant >> 1) + ((quadrant & 1U) ? 0U - delta : delta);
}

bool Readable(const void *memory, std::size_t bytes) {
#if !defined(_WIN32)
    return memory && dc_host_readable(memory, bytes);
#else
    HostMemoryRegion region = {};
    if (!memory || !VirtualQuery(memory, &region, sizeof(region)) || region.State != 0x1000U || (region.Protect & (0x100U | 1U)))
        return false;
    const std::uintptr_t start = reinterpret_cast<std::uintptr_t>(memory);
    const std::uintptr_t base = reinterpret_cast<std::uintptr_t>(region.BaseAddress);
    return start >= base && bytes <= region.RegionSize && start - base <= region.RegionSize - bytes;
#endif
}
void TraceWords(const char *label, const void *memory, unsigned words) {
    std::fprintf(stderr, "MT7_TRACE_%s addr=%p words=", label, memory);
    if (!Readable(memory, words * 4)) {
        std::fprintf(stderr, "UNREADABLE\n");
        return;
    }
    for (unsigned word = 0; word < words; ++word) {
        std::uint32_t value;
        std::memcpy(&value, static_cast<const std::byte *>(memory) + word * 4, 4);
        std::fprintf(stderr, "%s%08x", word ? "," : "", value);
    }
    std::fprintf(stderr, "\n");
}
void TraceAllocation(const void *memory) {
    const std::uintptr_t wanted = reinterpret_cast<std::uintptr_t>(memory);
    void *const firstData = s2::HLib::GetDynamicUseStoragePtr();
    if (!firstData) {
        std::fprintf(stderr, "MT7_TRACE_OWNER unavailable\n");
        return;
    }
    const std::byte *block = static_cast<const std::byte *>(firstData) - 32;
    for (unsigned count = 0; count < 8192; ++count) {
        if (!Readable(block, 32))
            break;
        const std::uintptr_t previous = Read<std::uint32_t>(block, 8);
        if (!previous || previous >= reinterpret_cast<std::uintptr_t>(block))
            break;
        const std::byte *next = reinterpret_cast<const std::byte *>(previous);
        if (!Readable(next, 32))
            break;
        block = next;
    }
    for (unsigned count = 0; count < 65536; ++count) {
        if (!Readable(block, 32))
            break;
        const std::uint32_t bytes = Read<std::uint32_t>(block, 4);
        const std::uintptr_t begin = reinterpret_cast<std::uintptr_t>(block) + 32;
        if (bytes >= 32 && wanted >= begin && wanted - begin < bytes - 32) {
            const std::uint32_t tag = Read<std::uint32_t>(block);
            std::fprintf(stderr, "MT7_TRACE_OWNER header=%p data=%p bytes=%u offset=%llu tag=%08x(%c%c%c%c) status=%08x alignment=%08x\n", block,
                reinterpret_cast<const void *>(begin), bytes - 32, static_cast<unsigned long long>(wanted - begin), tag, static_cast<char>(tag),
                static_cast<char>(tag >> 8), static_cast<char>(tag >> 16), static_cast<char>(tag >> 24), Read<std::uint32_t>(block, 16),
                Read<std::uint32_t>(block, 20));
            TraceWords("OWNER", reinterpret_cast<const void *>(begin), static_cast<unsigned>((bytes - 32) < 64 ? (bytes - 32) / 4 : 16));
            return;
        }
        const std::uintptr_t next = Read<std::uint32_t>(block, 12);
        if (!next || next <= reinterpret_cast<std::uintptr_t>(block))
            break;
        block = reinterpret_cast<const std::byte *>(next);
    }
    std::fprintf(stderr, "MT7_TRACE_OWNER not_found pointer=%p\n", memory);
}
void TraceBadVertex(const std::byte *record, const DrawContext &context, std::int32_t format) {
    const unsigned stride = format == -2 ? 56 : 32;
    const bool inlineRecord = context.streamRecord == record;
    std::fprintf(stderr,
        "MT7_TRACE_CONTEXT mesh=%p material=%p materialIndex=%u primitive=%p flags=%08x count=%u vertexIndex=%u stream=%p record=%p format=%d stride=%u reference=%u meshOffset=%lld materialOffset=%lld payloadBytes=%lld\n",
        context.meshBase, context.materialBase, context.materialIndex, context.primitiveBase, context.primitiveFlags, context.vertexCount, context.vertexIndex,
        context.streamRecord, record, format, stride, !inlineRecord, static_cast<long long>(record - context.meshBase),
        static_cast<long long>(record - context.materialBase), static_cast<long long>(context.payloadEnd - context.materialBase - 80));
    TraceWords("MESH", context.meshBase, 6);
    TraceWords("MATERIAL", context.materialBase, 20);
    TraceWords("PRIMITIVE", context.primitiveBase, 2);
    TraceWords("STREAM", context.streamRecord, inlineRecord ? stride / 4 : 2);
    TraceWords("RECORD", record, stride / 4);
    TraceAllocation(record);
    std::fflush(stderr);
}

bool NativeFastPath(const std::uint32_t *material, const MT7LightingParameters &lighting, float scale) {
    const Vector4 sphere = {WordFloat(material[4]), WordFloat(material[5]), WordFloat(material[6]), 1.0f};
    Vector4 projected;
    host_math::Transform(sphere, projected);
    const float radius = WordFloat(material[7]) * scale;
    return std::isfinite(projected.x) && std::isfinite(projected.y) && std::isfinite(projected.z) && std::isfinite(projected.w) && std::isfinite(radius) &&
        radius >= 0.0f && !(projected.w + radius > lighting.negativeNearClip);
}
Vertex DecodeVertex(const std::byte *record, const DrawContext &context, std::int32_t format) {
    Vertex vertex = {};
    const Vector3 position = Read<Vector3>(record);
    const Vector4 source = {position.x, position.y, position.z, 1.0f};
    host_math::Transform(source, vertex.projected);
    if (!std::isfinite(vertex.projected.x) || !std::isfinite(vertex.projected.y) || !std::isfinite(vertex.projected.z)) {
        static unsigned tracedNonfinite;
        if (tracedNonfinite++ < 4) {
            TraceBadVertex(record, context, format);
            std::fprintf(stderr, "MT7 nonfinite source=(%g,%g,%g), projected=(%g,%g,%g,%g), format=%d\n", position.x, position.y, position.z,
                vertex.projected.x, vertex.projected.y, vertex.projected.z, vertex.projected.w, format);
            const float *matrix = reinterpret_cast<const float *>(&host_math::current);
            for (unsigned row = 0; row < 4; ++row)
                std::fprintf(stderr, "MT7 matrix[%u]=(%g,%g,%g,%g)\n", row, matrix[row * 4], matrix[row * 4 + 1], matrix[row * 4 + 2], matrix[row * 4 + 3]);
        }
    }
    const unsigned uvOffset = format == -2 ? 48 : 24;
    vertex.u = Read<float>(record, uvOffset);
    vertex.v = Read<float>(record, uvOffset + 4);
    if (context.material[0] & 8U) {
        if (!std::isfinite(vertex.u) || !std::isfinite(vertex.v))
            Error("nonfinite texture coordinates");
    } else {
        vertex.u = vertex.v = 0.0f;
    }
    if (format == -2) {
        vertex.diffuse = MaterialColour(context.material, 11, g_mt7DiffuseChannels);
        vertex.packedColour = true;
        vertex.packedDiffuse = Pack(vertex.diffuse);
        vertex.packedSpecular = PackBumpLighting(context, record);
        vertex.specular = Unpack(vertex.packedSpecular);
    } else if (format == -3) {
        vertex.sourceNormal = Read<std::uint32_t>(record, 12);
        vertex.sourceDiffuse = Read<std::uint32_t>(record, 16);
        vertex.sourceSpecular = Read<std::uint32_t>(record, 20);
    } else {
        const Vector3 normal = Read<Vector3>(record, 12);
        Shade(context, position, normal, format, vertex);
    }
    return vertex;
}
Colour Mix(const Colour &first, const Colour &second, float t) {
    return {first.a + (second.a - first.a) * t, first.r + (second.r - first.r) * t, first.g + (second.g - first.g) * t, first.b + (second.b - first.b) * t};
}
Vertex Mix(const Vertex &first, const Vertex &second, float t) {
    Vertex result = first;
    result.packedColour = false;
    result.nativeNearBoundary = false;
    for (int i = 0; i < 4; ++i)
        result.projected[i] += (second.projected[i] - first.projected[i]) * t;
    result.u += (second.u - first.u) * t;
    result.v += (second.v - first.v) * t;
    result.diffuse = Mix(first.diffuse, second.diffuse, t);
    result.specular = Mix(first.specular, second.specular, t);
    return result;
}
int Clip(const Vertex *input, int count, Vertex *output, float plane, bool near, const float *nativeNearReciprocal = nullptr) {
    int result = 0;
    Vertex previous = input[count - 1];
    bool previousInside = near ? previous.projected.x >= plane : previous.projected.x <= plane;
    for (int i = 0; i < count; ++i) {
        const Vertex current = input[i];
        const bool inside = near ? current.projected.x >= plane : current.projected.x <= plane;
        if (inside != previousInside) {
            const float t = (plane - previous.projected.x) / (current.projected.x - previous.projected.x);
            Vertex boundary = Mix(previous, current, t);
            if (nativeNearReciprocal) {
                boundary.projected.x = plane;
                boundary.nativeNearBoundary = true;
                boundary.nativeNearReciprocal = *nativeNearReciprocal;
            }
            output[result++] = boundary;
        }
        if (inside)
            output[result++] = current;
        previous = current;
        previousInside = inside;
    }
    return result;
}
S2HostMT7Vertex Project(const Vertex &v, bool nativeFastPath = false) {
    if (!(v.projected.x > 0.0f) && !(nativeFastPath && !std::isfinite(v.projected.x)))
        Error("nonpositive homogeneous depth after clipping");
    const float inverse = v.nativeNearBoundary ? v.nativeNearReciprocal : 1.0f / v.projected.x;
    return {v.projected.y * inverse, v.projected.z * inverse, inverse, inverse, v.u, v.v, v.packedColour ? v.packedDiffuse : Pack(v.diffuse),
        v.packedColour ? v.packedSpecular : Pack(v.specular)};
}
bool NativeNearRunAccepted(const DrawContext &context, const VertexBuffer &run, std::uint32_t flags) {
    const bool list = (flags & 8U) != 0;
    const bool strip = (flags & 0x10U) != 0;
    if (list == strip || static_cast<std::int8_t>(context.material[9]) != 0) {
        std::fprintf(stderr, "MT7_NATIVE_NEAR_UNPORTED mesh=%p material=%u flags=%08x format=%d vertices=%u primitive=%p\n", context.meshBase,
            context.materialIndex, flags, static_cast<std::int8_t>(context.material[9]), run.count, context.primitiveBase);
        std::fflush(stderr);
        Error("unported native near-clipped nonfinite primitive");
    }
    if (list && run.count % 3U)
        Error("triangle list has incomplete triangle");
    std::uint32_t nearWord;
    std::memcpy(&nearWord, &context.lighting->negativeNearClip, sizeof(nearWord));
    nearWord |= 1U;
    for (std::uint32_t index = 0; index < run.count; ++index) {
        std::uint32_t depthWord;
        std::memcpy(&depthWord, &run.values[index].projected.w, sizeof(depthWord));
        if (nearWord > depthWord)
            Error("unsupported native near-boundary comparison");
    }
    return true;
}
void Submit(const DrawContext &context, VertexBuffer &run, std::uint32_t flags, float alpha) {
    if (run.count < 3)
        return;
    if (static_cast<std::int8_t>(context.material[9]) == -3) {
        DrawContext local = context;
        local.vertices = &run;
        DrawContext *saved = colourContext;
        colourContext = &local;
        if (g_mt7VertexColourCallback) {
            if (g_mt7VertexColourCallback != ProcessMT7FloatVertexColours && g_mt7VertexColourCallback != ProcessMT7PackedVertexColours)
                Error("unported custom vertex colour callback");
            g_mt7VertexColourCallback();
        } else
            ConvertVertexColours(false, true);
        colourContext = saved;
    }
    const float near = context.lighting->nearClip;
    const float far = context.lighting->farClip;
    if (!(near > 0.0f) || !(far > near))
        Error("invalid MT7 near/far range");
    bool clipped = false;
    for (std::uint32_t i = 0; i < run.count; ++i)
        if (run.values[i].projected.x < near || run.values[i].projected.x > far)
            clipped = true;
    unsigned invalid = 0;
    for (std::uint32_t index = 0; index < run.count; ++index) {
        const Vector4 &position = run.values[index].projected;
        if (!std::isfinite(position.x) || !std::isfinite(position.y) || !std::isfinite(position.z))
            ++invalid;
    }
    bool nativePayload = context.nativeFastPath;
    if (invalid) {
        if (clipped)
            Error("nonfinite position mixed with unsupported near/far clipping");
        if (!nativePayload)
            nativePayload = NativeNearRunAccepted(context, run, flags);
        static unsigned tracedRuns;
        if (tracedRuns++ < 16) {
            std::fprintf(stderr, "MT7_NATIVE_%s_NONFINITE vertices=%u invalid=%u mesh=%p material=%u flags=%08x; submitting actual native arithmetic payload\n",
                context.nativeFastPath ? "FAST" : "NEAR_ACCEPTED", run.count, invalid, context.meshBase, context.materialIndex, flags);
            std::fflush(stderr);
        }
    }
    S2HostMT7Vertex *output = static_cast<S2HostMT7Vertex *>(std::malloc(sizeof(S2HostMT7Vertex) * (clipped ? run.count * 9U : run.count)));
    if (!output)
        Error("out of memory preparing draw");
    std::uint32_t count = 0;
    if (!clipped) {
        for (std::uint32_t i = 0; i < run.count; ++i)
            output[count++] = Project(run.values[i], nativePayload);
    } else {
        const bool list = (flags & 8U) != 0;
        if (list && run.count % 3U)
            Error("triangle list has incomplete triangle");
        const std::uint32_t triangles = list ? run.count / 3U : run.count - 2U;
        for (std::uint32_t t = 0; t < triangles; ++t) {
            std::uint32_t a = list ? t * 3U : t;
            std::uint32_t b = a + 1U, c = a + 2U;
            if (!list && (t & 1U)) {
                const std::uint32_t swap = a;
                a = b;
                b = swap;
            }
            Vertex input[3] = {run.values[a], run.values[b], run.values[c]};
            const bool flat = (flags & 0x40U) == 0;
            std::uint32_t flatDiffuse = 0, flatSpecular = 0;
            if (flat) {
                const Vertex &provoking = input[2];
                flatDiffuse = provoking.packedColour ? provoking.packedDiffuse : Pack(provoking.diffuse);
                flatSpecular = provoking.packedColour ? provoking.packedSpecular : Pack(provoking.specular);
                for (unsigned index = 0; index < 2; ++index) {
                    input[index].diffuse = provoking.diffuse;
                    input[index].specular = provoking.specular;
                    input[index].packedColour = provoking.packedColour;
                    input[index].packedDiffuse = provoking.packedDiffuse;
                    input[index].packedSpecular = provoking.packedSpecular;
                }
            }
            Vertex nearVertices[5], farVertices[6];
            const bool floatVertexColours = static_cast<std::int8_t>(context.material[9]) == -3 && g_mt7VertexColourCallback == ProcessMT7FloatVertexColours;
            const int nearCount = Clip(input, 3, nearVertices, near, true, floatVertexColours ? &context.lighting->inverseNearClip : nullptr);
            if (!nearCount)
                continue;
            const int farCount = Clip(nearVertices, nearCount, farVertices, far, false);
            for (int i = 1; i + 1 < farCount; ++i) {
                output[count++] = Project(farVertices[0]);
                output[count++] = Project(farVertices[i]);
                output[count++] = Project(farVertices[i + 1]);
                if (flat) {
                    for (unsigned vertex = count - 3; vertex < count; ++vertex) {
                        output[vertex].diffuse = flatDiffuse;
                        output[vertex].specular = flatSpecular;
                    }
                }
            }
        }
        flags |= 8U;
    }
    std::uint32_t material[20];
    std::memcpy(material, context.material, sizeof(material));
    material[0] = (material[0] & ~2U) | ((flags & 0x40U) >> 5U);
    const std::uint32_t cull = (flags & 3U) ^ (context.drawFlags >> 31U);
    material[1] = (material[1] & ~(3U << 27U)) | (cull << 27U);
    if (count && !s2_host_submit_mt7(material, output, count, flags & ~0x80U, alpha))
        Error("host GPU submission failed");
    std::free(output);
}

void Execute(void *mesh, MT7LightingParameters *lighting, float alpha, bool multiple, bool alternate = false) {
    if (!mesh || !lighting)
        Error("null mesh or lighting");
    if (!std::isfinite(alpha))
        Error("nonfinite mesh alpha");
    const s2::MT7MeshHeader *header = static_cast<const s2::MT7MeshHeader *>(mesh);
    if (header->state < 0)
        return;
    const std::byte *base = static_cast<const std::byte *>(mesh);
    const std::byte *material = base + sizeof(*header);
    const float absoluteScale = ::fabsf(g_modelScale);
    float inverseScale = 1.0f / g_modelScale;
    g_modelScale = 1.0f;
    const MT7DrawControls controls = g_mt7DrawControls;
    for (std::uint32_t materialCount = 0; materialCount < 4096; ++materialCount) {
        if (!Read<std::uint32_t>(material))
            return;
        if (Read<std::int32_t>(material) >= 0)
            Error("expected material command");
        std::uint32_t words[20];
        std::memcpy(words, material, sizeof(words));
        const std::uint32_t payload = words[19];
        if (!payload || payload > maxPayload)
            Error("invalid material payload bytes", payload);
        const std::int32_t format = static_cast<std::int8_t>(words[9]);
        if (format < -3 || format > 31)
            Error("unsupported material vertex shader", format);
        words[0] |= controls.flags;
        words[2] |= controls.tsp;
        if (alpha < 1.0f) {
            words[0] = (words[0] | 0x02000000U) & ~0x04000000U;
            words[2] = (words[2] | 0xfc1000c0U) ^ (g_mt7AlphaBlendMask << 24U);
        }
        DrawContext context = {words, lighting, multiple, alternate, inverseScale, 0};
        context.nativeFastPath = NativeFastPath(words, *lighting, absoluteScale);
        context.drawFlags = controls.flags;
        const std::byte *cursor = material + 80, *end = cursor + payload;
        context.meshBase = base;
        context.materialBase = material;
        context.payloadEnd = end;
        context.materialIndex = materialCount;
        VertexBuffer run = {};
        std::uint32_t runFlags = 0;
        while (cursor < end) {
            if (end - cursor < 8)
                Error("truncated primitive header");
            context.primitiveBase = cursor;
            const std::int32_t command = Read<std::int32_t>(cursor);
            if (!command)
                break;
            if (command < 0)
                Error("material command inside declared vertex payload");
            const std::uint32_t flags = static_cast<std::uint32_t>(command);
            std::uint32_t count = Read<std::uint32_t>(cursor, 4);
            cursor += 8;
            if (!count || count > maxVertices / 3U)
                Error("invalid primitive vertex count", count);
            if (flags & 8U)
                count *= 3U;
            context.primitiveFlags = flags;
            context.vertexCount = count;
            if (run.count) {
                Submit(context, run, runFlags, alpha);
                run.count = 0;
            }
            runFlags = flags;
            for (std::uint32_t index = 0; index < count; ++index) {
                if (end - cursor < 8)
                    Error("truncated vertex record");
                context.vertexIndex = index;
                context.streamRecord = cursor;
                const std::byte *record;
                const unsigned vertexBytes = format == -2 ? 56 : 32;
                if (Read<std::uint32_t>(cursor) & 1U) {
                    if (end - cursor < vertexBytes)
                        Error("truncated inline vertex");
                    record = cursor;
                    cursor += vertexBytes;
                } else {
                    const std::int32_t offset = Read<std::int32_t>(cursor, 4);
                    cursor += 8;
                    const std::intptr_t target = reinterpret_cast<std::intptr_t>(cursor) + offset;
                    if (target < reinterpret_cast<std::intptr_t>(base) || target + vertexBytes > reinterpret_cast<std::intptr_t>(end))
                        Error("vertex reference outside mesh", offset);
                    record = reinterpret_cast<const std::byte *>(target);
                    if (!(Read<std::uint32_t>(record) & 1U))
                        Error("vertex reference does not identify inline data");
                }
                Append(run, DecodeVertex(record, context, format));
            }
        }
        if (run.count)
            Submit(context, run, runFlags, alpha);
        std::free(run.values);
        material = end;
    }
    Error("too many material commands");
}
} // namespace

void ProcessMT7FloatVertexColours() {
    ConvertVertexColours(true, false);
}
void ProcessMT7PackedVertexColours() {
    ConvertVertexColours(false, false);
}
void ExecuteSingleLightMT7Packets(void *mesh, MT7LightingParameters *lighting) {
    Execute(mesh, lighting, 1.0f, false);
}
void ExecuteSingleLightMT7PacketsAlpha(void *mesh, MT7LightingParameters *lighting, float alpha) {
    Execute(mesh, lighting, alpha, false);
}
void ExecuteLitMT7Packets(void *mesh, MT7LightingParameters *lighting) {
    Execute(mesh, lighting, 1.0f, true);
}
void ExecuteLitMT7PacketsAlpha(void *mesh, MT7LightingParameters *lighting, float alpha) {
    Execute(mesh, lighting, alpha, true);
}
void ExecuteAlternateLitMT7Packets(void *mesh, MT7LightingParameters *lighting) {
    Execute(mesh, lighting, 1.0f, true, true);
}
void ExecuteAlternateLitMT7PacketsAlpha(void *mesh, MT7LightingParameters *lighting, float alpha) {
    Execute(mesh, lighting, alpha, true, true);
}
} // namespace sdk
} // namespace dc
} // namespace shenmue
