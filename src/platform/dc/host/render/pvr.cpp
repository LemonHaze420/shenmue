#include "host_mt7.h"
#include "host_pvr.h"
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

extern "C" int s2_host_get_vertex_list(unsigned index, const void **data, unsigned *bytes);
extern "C" void s2_host_set_native_dimensions(unsigned width, unsigned height);
extern "C" void s2_host_get_pixel_clip(int *rectangle);
extern "C" unsigned s2_host_auto_sort();
extern "C" void s2_host_pvr_packet_begin(unsigned list, unsigned end);
extern "C" void s2_host_pvr_packet_end();
extern "C" int s2_host_submit_two_volume(const unsigned *, const S2HostMT7Vertex *, const S2HostMT7Vertex *, unsigned, unsigned, float);

extern "C" int s2_host_submit_modifier(unsigned, unsigned, unsigned, const S2HostMT7Vertex *, unsigned, unsigned, unsigned, const int *);

namespace {
struct Rect {
    float left, top, right, bottom;
};
struct State {
    unsigned material[20];
    unsigned kind, colour, clipMode;
    bool textured, compactUv, offset, active, twoVolume;
    unsigned face, faceOffset, spriteFace, spriteOffset;
    bool twoFacesValid;
    Rect userClip, pixelClip;
};
struct Strip {
    S2HostMT7Vertex *vertices;
    unsigned count, capacity;
    std::vector<S2HostMT7Vertex> alternate;
};
int Fail(const char *message, unsigned value = 0, unsigned offset = 0) {
    std::fprintf(stderr, "Native GameJam PVR: %s (value=0x%08x, offset=%u)\n", message, value, offset);
    std::fflush(stderr);
    return -1;
}
template <typename T> T Read(const unsigned char *data, unsigned offset = 0) {
    T value;
    std::memcpy(&value, data + offset, sizeof(value));
    return value;
}
float FloatBits(unsigned bits) {
    float value;
    std::memcpy(&value, &bits, 4);
    return value;
}
float Uv16(unsigned value) {
    return FloatBits((value & 0xffffU) << 16);
}
float Clamp(float v) {
    return v < 0.0f ? 0.0f : v > 1.0f ? 1.0f : v;
}
unsigned Channel(float value) {
    return static_cast<unsigned>(Clamp(value) * 255.0f);
}
unsigned FloatingColour(const unsigned char *p) {
    return (Channel(Read<float>(p)) << 24) | (Channel(Read<float>(p, 4)) << 16) | (Channel(Read<float>(p, 8)) << 8) | Channel(Read<float>(p, 12));
}
unsigned Intensity(unsigned colour, float value) {
    const unsigned intensity = Channel(value);
    return (colour & 0xff000000U) | ((((colour >> 16) & 255U) * intensity >> 8) << 16) | ((((colour >> 8) & 255U) * intensity >> 8) << 8) |
        ((colour & 255U) * intensity >> 8);
}
unsigned MixColour(unsigned a, unsigned b, float t) {
    unsigned result = 0;
    for (unsigned shift = 0; shift < 32; shift += 8) {
        const float x = static_cast<float>((a >> shift) & 255U), y = static_cast<float>((b >> shift) & 255U);
        result |= static_cast<unsigned>(x + (y - x) * t) << shift;
    }
    return result;
}
S2HostMT7Vertex Mix(const S2HostMT7Vertex &a, const S2HostMT7Vertex &b, float t) {
    S2HostMT7Vertex out;
    out.x = a.x + (b.x - a.x) * t;
    out.y = a.y + (b.y - a.y) * t;
    out.z = a.z + (b.z - a.z) * t;
    out.rhw = a.rhw + (b.rhw - a.rhw) * t;
    out.u = (a.u * a.rhw + (b.u * b.rhw - a.u * a.rhw) * t) / out.rhw;
    out.v = (a.v * a.rhw + (b.v * b.rhw - a.v * a.rhw) * t) / out.rhw;
    out.diffuse = MixColour(a.diffuse, b.diffuse, t);
    out.specular = MixColour(a.specular, b.specular, t);
    return out;
}
int ClipPlane(const S2HostMT7Vertex *input, int count, S2HostMT7Vertex *output, unsigned axis, float edge, bool lower) {
    if (!count)
        return 0;
    int size = 0;
    S2HostMT7Vertex previous = input[count - 1];
    float previousValue = axis ? previous.y : previous.x;
    bool previousInside = lower ? previousValue >= edge : previousValue <= edge;
    for (int i = 0; i < count; ++i) {
        const S2HostMT7Vertex current = input[i];
        const float value = axis ? current.y : current.x;
        const bool inside = lower ? value >= edge : value <= edge;
        if (inside != previousInside)
            output[size++] = Mix(previous, current, (edge - previousValue) / (value - previousValue));
        if (inside)
            output[size++] = current;
        previous = current;
        previousValue = value;
        previousInside = inside;
    }
    return size;
}
Rect Intersect(const Rect &a, const Rect &b) {
    return {a.left > b.left ? a.left : b.left, a.top > b.top ? a.top : b.top, a.right < b.right ? a.right : b.right, a.bottom < b.bottom ? a.bottom : b.bottom};
}
bool Empty(const Rect &r) {
    return r.left >= r.right || r.top >= r.bottom;
}
int Append(Strip &strip, const S2HostMT7Vertex &v) {
    if (strip.count == 1048576U)
        return Fail("strip exceeds vertex limit");
    if (strip.count == strip.capacity) {
        const unsigned capacity = strip.capacity ? strip.capacity * 2U : 64U;
        void *memory = std::realloc(strip.vertices, capacity * sizeof(v));
        if (!memory)
            return Fail("out of memory buffering strip");
        strip.vertices = static_cast<S2HostMT7Vertex *>(memory);
        strip.capacity = capacity;
    }
    strip.vertices[strip.count++] = v;
    return 0;
}
bool ValidVertex(const S2HostMT7Vertex &v, bool textured) {
    return std::isfinite(v.x) && std::isfinite(v.y) && std::isfinite(v.z) && v.z > 0.0f && (!textured || (std::isfinite(v.u) && std::isfinite(v.v)));
}
int SubmitTriangles(const State &state, const S2HostMT7Vertex *input, unsigned count, bool list, const Rect &clip, const S2HostMT7Vertex *alternate = 0) {
    if (Empty(clip))
        return 0;
    const unsigned triangles = list ? count / 3U : count - 2U;
    const std::size_t capacity = static_cast<std::size_t>(triangles) * 21U;
    S2HostMT7Vertex *out = static_cast<S2HostMT7Vertex *>(std::malloc(capacity * sizeof(*out) * (state.twoVolume ? 2U : 1U)));
    if (!out)
        return Fail("out of memory clipping geometry");
    S2HostMT7Vertex *secondOut = state.twoVolume ? out + capacity : 0;
    unsigned result = 0;
    for (unsigned triangle = 0; triangle < triangles; ++triangle) {
        unsigned a = list ? triangle * 3U : triangle, b = a + 1U, c = a + 2U;
        if (!list && (triangle & 1U)) {
            unsigned swap = a;
            a = b;
            b = swap;
        }
        S2HostMT7Vertex x[12] = {input[a], input[b], input[c]}, y[12];
        if (!(state.material[0] & 2U)) {
            for (unsigned vertex = 0; vertex < 3; ++vertex) {
                x[vertex].diffuse = input[c].diffuse;
                x[vertex].specular = input[c].specular;
            }
        }
        int n = ClipPlane(x, 3, y, 0, clip.left, true);
        n = ClipPlane(y, n, x, 0, clip.right, false);
        n = ClipPlane(x, n, y, 1, clip.top, true);
        n = ClipPlane(y, n, x, 1, clip.bottom, false);
        if (state.twoVolume) {
            if (!alternate) {
                std::free(out);
                return Fail("missing second-volume vertex data");
            }
            S2HostMT7Vertex ax[12] = {alternate[a], alternate[b], alternate[c]}, ay[12];
            if (!(state.material[0] & 2U))
                for (unsigned vertex = 0; vertex < 3; ++vertex) {
                    ax[vertex].diffuse = alternate[c].diffuse;
                    ax[vertex].specular = alternate[c].specular;
                }
            int an = ClipPlane(ax, 3, ay, 0, clip.left, true);
            an = ClipPlane(ay, an, ax, 0, clip.right, false);
            an = ClipPlane(ax, an, ay, 1, clip.top, true);
            an = ClipPlane(ay, an, ax, 1, clip.bottom, false);
            if (an != n) {
                std::free(out);
                return Fail("two-volume clipping topology differs");
            }
            unsigned secondResult = result;
            for (int i = 1; i + 1 < an; ++i) {
                secondOut[secondResult++] = ax[0];
                secondOut[secondResult++] = ax[i];
                secondOut[secondResult++] = ax[i + 1];
            }
        }
        for (int i = 1; i + 1 < n; ++i) {
            out[result++] = x[0];
            out[result++] = x[i];
            out[result++] = x[i + 1];
        }
    }
    unsigned material[20];
    std::memcpy(material, state.material, sizeof(material));
    material[0] &= ~0x30000U;
    const int ok = !result ||
        (state.twoVolume ? s2_host_submit_two_volume(material, out, secondOut, result, 8U, 1.0f) : s2_host_submit_mt7(material, out, result, 8U, 1.0f));
    std::free(out);
    return ok ? 0 : Fail("GPU rejected clipped geometry");
}
int SubmitStrip(const State &state, Strip &strip, unsigned width, unsigned height) {
    if (strip.count < 3)
        return Fail("strip ended before three vertices", strip.count);
    const S2HostMT7Vertex *alternate = state.twoVolume ? strip.alternate.data() : 0;
    if (state.twoVolume && strip.alternate.size() < strip.count)
        return Fail("incomplete second-volume strip");
    const Rect full = {0, 0, static_cast<float>(width), static_cast<float>(height)};
    const Rect global = Intersect(state.pixelClip, full);
    if (state.clipMode == 1)
        return Fail("reserved user clip mode", state.clipMode);
    if (state.clipMode == 2)
        return SubmitTriangles(state, strip.vertices, strip.count, false, Intersect(global, state.userClip), alternate);
    if (state.clipMode == 3) {
        const Rect excluded = Intersect(global, state.userClip);
        if (Empty(excluded))
            return SubmitTriangles(state, strip.vertices, strip.count, false, global, alternate);
        const Rect outside[4] = {{global.left, global.top, global.right, excluded.top}, {global.left, excluded.bottom, global.right, global.bottom},
            {global.left, excluded.top, excluded.left, excluded.bottom}, {excluded.right, excluded.top, global.right, excluded.bottom}};
        for (unsigned i = 0; i < 4; ++i)
            if (SubmitTriangles(state, strip.vertices, strip.count, false, outside[i], alternate))
                return -1;
        return 0;
    }
    if (global.left != full.left || global.top != full.top || global.right != full.right || global.bottom != full.bottom)
        return SubmitTriangles(state, strip.vertices, strip.count, false, global, alternate);
    return (state.twoVolume ? s2_host_submit_two_volume(state.material, strip.vertices, alternate, strip.count, 0, 1.0f) :
                              s2_host_submit_mt7(state.material, strip.vertices, strip.count, 0, 1.0f)) ?
        0 :
        Fail("GPU rejected polygon strip");
}
int ReadPolygonVertex(const State &state, const unsigned char *p, unsigned bytes, S2HostMT7Vertex &v, unsigned &size) {
    size = state.textured && state.colour == 1 ? 64U : 32U;
    if (bytes < size)
        return Fail("truncated polygon vertex", bytes);
    v = {Read<float>(p, 4), Read<float>(p, 8), Read<float>(p, 12), Read<float>(p, 12), 0, 0, 0, 0};
    if (state.textured) {
        if (state.compactUv) {
            const unsigned uv = Read<unsigned>(p, 16);
            v.u = Uv16(uv >> 16);
            v.v = Uv16(uv);
        } else {
            v.u = Read<float>(p, 16);
            v.v = Read<float>(p, 20);
        }
    }
    if (state.colour == 0) {
        v.diffuse = Read<unsigned>(p, 24);
        if (state.textured && state.offset)
            v.specular = Read<unsigned>(p, 28);
    } else if (state.colour == 1) {
        v.diffuse = FloatingColour(p + (state.textured ? 32U : 16U));
        if (state.textured && state.offset)
            v.specular = FloatingColour(p + 48);
    } else {
        v.diffuse = Intensity(state.face, Read<float>(p, 24));
        if (state.textured && state.offset)
            v.specular = Intensity(state.faceOffset, Read<float>(p, 28));
    }
    return ValidVertex(v, state.textured) ? 0 : Fail("invalid polygon position/depth/UV");
}
int ReadTwoVolumeVertex(const State &state, const unsigned char *p, unsigned bytes, S2HostMT7Vertex &first, S2HostMT7Vertex &second, unsigned &size) {
    size = state.textured ? 64U : 32U;
    if (bytes < size)
        return Fail("truncated two-volume vertex", bytes);
    first = {Read<float>(p, 4), Read<float>(p, 8), Read<float>(p, 12), Read<float>(p, 12), 0, 0, 0, 0};
    second = first;
    S2HostMT7Vertex *outputs[] = {&first, &second};
    for (unsigned volume = 0; volume < 2; ++volume) {
        S2HostMT7Vertex &v = *outputs[volume];
        const unsigned base = state.textured ? 16U + volume * 16U : 16U + volume * 4U;
        if (state.textured) {
            if (state.compactUv) {
                const unsigned uv = Read<unsigned>(p, base);
                v.u = Uv16(uv >> 16);
                v.v = Uv16(uv);
            } else {
                v.u = Read<float>(p, base);
                v.v = Read<float>(p, base + 4);
            }
        }
        const unsigned colour = state.textured ? base + 8U : base;
        if (state.colour == 0) {
            v.diffuse = Read<unsigned>(p, colour);
            if (state.textured && state.offset)
                v.specular = Read<unsigned>(p, colour + 4);
        } else {
            const unsigned face = volume ? state.faceOffset : state.face;
            v.diffuse = Intensity(face, Read<float>(p, colour));
            if (state.textured && state.offset)
                v.specular = Intensity(face, Read<float>(p, colour + 4));
        }
        if (!ValidVertex(v, state.textured))
            return Fail("invalid two-volume position/depth/UV", volume);
    }
    return 0;
}
int ReadSprite(const State &state, const unsigned char *p, unsigned bytes, Strip &strip) {
    if (bytes < 64)
        return Fail("truncated sprite vertex", bytes);
    S2HostMT7Vertex v[4];
    for (unsigned i = 0; i < 3; ++i) {
        v[i] = {Read<float>(p, 4 + i * 12), Read<float>(p, 8 + i * 12), Read<float>(p, 12 + i * 12), Read<float>(p, 12 + i * 12), 0, 0, state.spriteFace,
            state.spriteOffset};
        if (state.textured) {
            const unsigned uv = Read<unsigned>(p, 52 + i * 4);
            v[i].u = Uv16(uv >> 16);
            v[i].v = Uv16(uv);
        }
        if (!ValidVertex(v[i], state.textured))
            return Fail("invalid sprite position/depth/UV");
    }
    v[3] = v[0];
    v[3].x = Read<float>(p, 40);
    v[3].y = Read<float>(p, 44);
    const float abx = v[1].x - v[0].x, aby = v[1].y - v[0].y, acx = v[2].x - v[0].x, acy = v[2].y - v[0].y;
    const float dx = v[3].x - v[0].x, dy = v[3].y - v[0].y, det = abx * acy - aby * acx;
    if (det == 0.0f)
        return Fail("degenerate sprite plane");
    const float b = (dx * acy - dy * acx) / det, c = (abx * dy - aby * dx) / det;
    v[3].z = v[0].z + b * (v[1].z - v[0].z) + c * (v[2].z - v[0].z);
    v[3].rhw = v[3].z;
    v[3].u = v[0].u + b * (v[1].u - v[0].u) + c * (v[2].u - v[0].u);
    v[3].v = v[0].v + b * (v[1].v - v[0].v) + c * (v[2].v - v[0].v);
    if (!ValidVertex(v[3], state.textured))
        return Fail("invalid reconstructed sprite corner");
    const unsigned order[4] = {3, 2, 0, 1};
    for (unsigned i = 0; i < 4; ++i)
        if (Append(strip, v[order[i]]))
            return -1;
    return 0;
}
State InitialState(unsigned width, unsigned height) {
    State state = {};
    state.face = state.faceOffset = 0xffffffffU;
    state.userClip = state.pixelClip = {0, 0, static_cast<float>(width), static_cast<float>(height)};
    return state;
}
int DecodeModifierList(unsigned list, const unsigned char *input, unsigned bytes, unsigned width, unsigned height, State &shared) {
    State state = shared;
    std::vector<S2HostMT7Vertex> triangles;
    unsigned pcw = 0, isp = 0, rawCount = 0;
    bool active = false, lastUsed = false;
    const auto flush = [&]() -> int {
        if (!rawCount)
            return 0;
        if (list != 1)
            return Fail("translucent modifier geometry requires native auto-sort layers", list);
        const unsigned instruction = isp >> 29;
        if (instruction > 2 || ((pcw & 64U) != 0) != (instruction != 0) || (instruction && rawCount != 1))
            return Fail("invalid modifier last-triangle instruction", isp);
        const int clip[] = {0, 0, static_cast<int>(width) - 1, static_cast<int>(height) - 1};
        const bool accepted = (!instruction && triangles.empty()) ||
            s2_host_submit_modifier(list, pcw, isp, triangles.empty() ? 0 : triangles.data(), static_cast<unsigned>(triangles.size()), width, height, clip);
        triangles.clear();
        rawCount = 0;
        if (instruction)
            lastUsed = true;
        return accepted ? 0 : Fail("GPU rejected modifier triangles", isp);
    };
    for (unsigned offset = 0; offset < bytes;) {
        const unsigned char *packet = input + offset;
        const unsigned word = Read<unsigned>(packet), kind = word >> 29;
        if (kind == 0) {
            const int result = flush();
            if (result)
                return result;
            active = false;
            offset += 32;
            continue;
        }
        if (kind == 1) {
            const int result = flush();
            if (result)
                return result;
            const unsigned x0 = Read<unsigned>(packet, 16) & 63U, y0 = Read<unsigned>(packet, 20) & 31U;
            const unsigned x1 = Read<unsigned>(packet, 24) & 63U, y1 = Read<unsigned>(packet, 28) & 31U;
            if (x1 < x0 || y1 < y0)
                return Fail("inverted modifier-list tile clip", word, offset);
            state.userClip = {
                static_cast<float>(x0 * 32U), static_cast<float>(y0 * 32U), static_cast<float>((x1 + 1U) * 32U), static_cast<float>((y1 + 1U) * 32U)};
            offset += 32;
            continue;
        }
        if (kind == 4) {
            const int result = flush();
            if (result)
                return result;
            if (((word >> 24) & 7U) != list)
                return Fail("modifier global header/list mismatch", word, offset);
            if (word & 128U)
                return Fail("reserved modifier shadow flag", word, offset);
            pcw = word;
            isp = Read<unsigned>(packet, 4);
            state.clipMode = (word >> 16) & 3U;
            if (state.clipMode == 1)
                return Fail("reserved modifier user clip mode", word, offset);
            active = true;
            lastUsed = false;
            offset += 32;
            continue;
        }
        if (kind != 7 || !active)
            return Fail("modifier triangle without global header", word, offset);
        if (bytes - offset < 64)
            return Fail("truncated modifier triangle", word, offset);
        if (lastUsed || ((pcw & 64U) && rawCount))
            return Fail("multiple triangles under last-volume header", word, offset);
        S2HostMT7Vertex inputVertices[3] = {};
        for (unsigned vertex = 0; vertex < 3; ++vertex) {
            const unsigned base = 4 + vertex * 12;
            inputVertices[vertex].x = Read<float>(packet, base);
            inputVertices[vertex].y = Read<float>(packet, base + 4);
            inputVertices[vertex].z = inputVertices[vertex].rhw = Read<float>(packet, base + 8);
            if (!ValidVertex(inputVertices[vertex], false))
                return Fail("invalid projected modifier vertex", word, offset);
        }
        ++rawCount;
        const Rect full = {0, 0, static_cast<float>(width), static_cast<float>(height)};
        const Rect global = Intersect(state.pixelClip, full);
        Rect rectangles[4];
        unsigned rectangleCount = 1;
        rectangles[0] = state.clipMode == 2 ? Intersect(global, state.userClip) : global;
        if (state.clipMode == 3) {
            const Rect excluded = Intersect(global, state.userClip);
            if (!Empty(excluded)) {
                rectangles[0] = {global.left, global.top, global.right, excluded.top};
                rectangles[1] = {global.left, excluded.bottom, global.right, global.bottom};
                rectangles[2] = {global.left, excluded.top, excluded.left, excluded.bottom};
                rectangles[3] = {excluded.right, excluded.top, global.right, excluded.bottom};
                rectangleCount = 4;
            }
        }
        for (unsigned rectangle = 0; rectangle < rectangleCount; ++rectangle) {
            const Rect clip = rectangles[rectangle];
            if (Empty(clip))
                continue;
            S2HostMT7Vertex first[12] = {inputVertices[0], inputVertices[1], inputVertices[2]}, second[12];
            int count = ClipPlane(first, 3, second, 0, clip.left, true);
            count = ClipPlane(second, count, first, 0, clip.right, false);
            count = ClipPlane(first, count, second, 1, clip.top, true);
            count = ClipPlane(second, count, first, 1, clip.bottom, false);
            for (int vertex = 1; vertex + 1 < count; ++vertex) {
                triangles.push_back(first[0]);
                triangles.push_back(first[vertex]);
                triangles.push_back(first[vertex + 1]);
            }
        }
        offset += 64;
    }
    const int result = flush();
    if (result)
        return result;
    shared.active = false;
    shared.userClip = state.userClip;
    return 0;
}
int Decode(unsigned list, const void *data, unsigned bytes, unsigned width, unsigned height, State &state) {
    if (list >= 5 || !width || !height || (!data && bytes) || (bytes & 31U))
        return Fail("invalid vertex list", list, bytes);
    if (!bytes)
        return 0;
    if (list == 1 || list == 3)
        return DecodeModifierList(list, static_cast<const unsigned char *>(data), bytes, width, height, state);
    state.active = false;
    const unsigned char *input = static_cast<const unsigned char *>(data);
    Strip strip = {};
    int result = 0;
    for (unsigned offset = 0; offset < bytes;) {
        const unsigned char *packet = input + offset;
        const unsigned pcw = Read<unsigned>(packet), kind = pcw >> 29;
        if (kind == 0) {
            if (strip.count) {
                result = Fail("end-of-list before strip end", pcw, offset);
                break;
            }
            state.active = false;
            offset += 32;
            continue;
        }
        if (kind == 1) {
            if (strip.count) {
                result = Fail("user clip changed inside strip", pcw, offset);
                break;
            }
            const unsigned x0 = Read<unsigned>(packet, 16) & 63U, y0 = Read<unsigned>(packet, 20) & 31U;
            const unsigned x1 = Read<unsigned>(packet, 24) & 63U, y1 = Read<unsigned>(packet, 28) & 31U;
            if (x1 < x0 || y1 < y0) {
                result = Fail("inverted tile clip", pcw, offset);
                break;
            }
            state.userClip = {
                static_cast<float>(x0 * 32U), static_cast<float>(y0 * 32U), static_cast<float>((x1 + 1U) * 32U), static_cast<float>((y1 + 1U) * 32U)};
            offset += 32;
            continue;
        }
        if (kind == 4 || kind == 5) {
            if (strip.count) {
                result = Fail("new polygon header before strip end", pcw, offset);
                break;
            }
            if (((pcw >> 24) & 7U) != list) {
                result = Fail("polygon header/list mismatch", pcw, offset);
                break;
            }
            state.twoVolume = (pcw & 0x40U) != 0;
            if (state.twoVolume && (kind != 4 || !(pcw & 0x80U) || ((pcw >> 4) & 3U) == 1)) {
                result = Fail("reserved two-volume global format", pcw, offset);
                break;
            }
            state.kind = kind;
            state.colour = (pcw >> 4) & 3U;
            state.textured = (pcw & 8U) != 0;
            state.compactUv = (pcw & 1U) != 0;
            state.offset = (pcw & 4U) != 0;
            state.clipMode = (pcw >> 16) & 3U;
            state.active = true;
            const unsigned headerBytes = kind == 4 && state.colour == 2 && (state.offset || state.twoVolume) ? 64U : 32U;
            if (bytes - offset < headerBytes) {
                result = Fail("truncated global parameter", pcw, offset);
                break;
            }
            std::memset(state.material, 0, sizeof(state.material));
            std::memcpy(state.material, packet, headerBytes);
            if (kind == 5) {
                state.spriteFace = Read<unsigned>(packet, 16);
                state.spriteOffset = state.offset ? Read<unsigned>(packet, 20) : 0;
                state.material[1] ^= 1U << 27;
            } else if (state.twoVolume && state.colour == 2) {
                state.face = FloatingColour(packet + 32);
                state.faceOffset = FloatingColour(packet + 48);
                state.twoFacesValid = true;
            } else if (state.twoVolume && state.colour == 3) {
                if (!state.twoFacesValid) {
                    result = Fail("two-volume intensityB without prior intensityA", pcw, offset);
                    break;
                }
            } else if (state.colour == 2) {
                state.face = FloatingColour(packet + (state.offset ? 32U : 16U));
                if (state.offset) {
                    state.faceOffset = FloatingColour(packet + 48);
                    state.twoFacesValid = true;
                }
            }
            state.material[0] &= ~0x31U;
            state.material[1] &= ~(1U << 22);
            offset += headerBytes;
            continue;
        }
        if (kind != 7 || !state.active) {
            result = Fail("vertex without a supported global parameter", pcw, offset);
            break;
        }
        if (state.kind == 5) {
            result = ReadSprite(state, packet, bytes - offset, strip);
            if (!result) {
                s2_host_pvr_packet_begin(list, offset + 64);
                result = SubmitStrip(state, strip, width, height);
                s2_host_pvr_packet_end();
            }
            if (result)
                break;
            strip.count = 0;
            offset += 64;
            continue;
        }
        unsigned vertexBytes = 0;
        S2HostMT7Vertex vertex, alternate;
        result = state.twoVolume ? ReadTwoVolumeVertex(state, packet, bytes - offset, vertex, alternate, vertexBytes) :
                                   ReadPolygonVertex(state, packet, bytes - offset, vertex, vertexBytes);
        if (!result)
            result = Append(strip, vertex);
        if (!result && state.twoVolume) {
            if (strip.alternate.size() < strip.count)
                strip.alternate.push_back(alternate);
            else
                strip.alternate[strip.count - 1] = alternate;
        }
        if (result)
            break;
        offset += vertexBytes;
        if (pcw & 0x10000000U) {
            s2_host_pvr_packet_begin(list, offset);
            result = SubmitStrip(state, strip, width, height);
            s2_host_pvr_packet_end();
            if (result)
                break;
            strip.count = 0;
        }
    }
    if (!result && state.kind == 4 && strip.count) {
        strip.count = 0;
    }
    if (!result && strip.count)
        result = Fail("list ended inside a polygon strip", strip.count);
    std::free(strip.vertices);
    return result;
}
} // namespace
extern "C" int s2_host_decode_pvr_list(unsigned list, const void *data, unsigned bytes, unsigned width, unsigned height) {
    State state = InitialState(width, height);
    return Decode(list, data, bytes, width, height, state);
}
extern "C" int s2_host_flush_pvr(unsigned width, unsigned height) {
    if (!width || !height)
        return Fail("invalid native display dimensions");
    s2_host_set_native_dimensions(width, height);
    State state = InitialState(width, height);
    int pixels[4];
    s2_host_get_pixel_clip(pixels);
    state.pixelClip = {static_cast<float>(pixels[0]), static_cast<float>(pixels[1]), static_cast<float>(pixels[2] + 1), static_cast<float>(pixels[3] + 1)};
    const unsigned order[5] = {0, 1, 4, 2, 3};
    int failure = 0;
    for (unsigned i = 0; i < 5; ++i) {
        const void *data = 0;
        unsigned bytes = 0;
        const unsigned list = order[i];
        if (s2_host_get_vertex_list(list, &data, &bytes))
            return Fail("unable to query native vertex list", list);
        const int result = Decode(list, data, bytes, width, height, state);
        if (result && !failure)
            failure = result;
    }
    return failure;
}
