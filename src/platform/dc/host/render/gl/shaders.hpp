#pragma once

namespace shenmue::host::gl::shader {
inline constexpr char Version[] = "#version 450 core\n";
inline constexpr char Constants[] = R"(

layout(std140, binding = 0) uniform DrawConstants {
    vec2 screenSize;
    float alpha;
    uint flags;
    uint punchAlphaRef;
    float shadowScale, depthScale;
    uint nativeTsp;
};
layout(std140, binding = 1) uniform FogConstants {
    vec4 fogTableColour, fogVertexColour, fogValues[32], colourMinimum, colourMaximum;
};
layout(binding = 0) uniform sampler2D image;
)";
inline constexpr char Vertex[] = R"(

layout(location = 0) in vec4 position;
layout(location = 1) in vec2 texcoord;
layout(location = 2) in uint diffuse;
layout(location = 3) in uint specular;
out VertexData {
    vec2 uv;
    vec4 diffuse, specular;
    noperspective float nativeDepth;
    vec2 nativeScreen;
}
outputVertex;
vec4 colour(uint value) {
    return vec4((value >> 16u) & 255u, (value >> 8u) & 255u, value & 255u, value >> 24u) / 255.0;
}
void main() {
    float w = 1.0 / position.w;
    gl_Position = vec4((position.x * 2.0 / screenSize.x - 1.0) * w, (1.0 - position.y * 2.0 / screenSize.y) * w, position.z * depthScale * w, w);
    outputVertex.uv = vec2(texcoord.x, 1.0 - texcoord.y);
    outputVertex.diffuse = colour(diffuse);
    outputVertex.specular = colour(specular);
    outputVertex.nativeDepth = position.z;
    outputVertex.nativeScreen = position.xy;
}
)";
inline constexpr char Geometry[] = R"(

layout(triangles) in;
layout(triangle_strip, max_vertices = 3) out;
in VertexData {
    vec2 uv;
    vec4 diffuse, specular;
    noperspective float nativeDepth;
    vec2 nativeScreen;
}
vertices[];
out PixelData {
    vec2 uv;
    vec4 diffuse, specular;
    noperspective float nativeDepth;
    flat vec4 mipNumerators;
}
pixel;
void main() {
    vec2 edge1 = vertices[1].nativeScreen - vertices[0].nativeScreen;
    vec2 edge2 = vertices[2].nativeScreen - vertices[0].nativeScreen;
    float determinant = edge1.x * edge2.y - edge1.y * edge2.x;
    vec4 numerators = vec4(0);
    if (determinant != 0.0 && (flags & 8192u) != 0u) {
        float size = float(8u << ((nativeTsp >> 3u) & 7u));
        vec3 first = vec3(vertices[0].uv * size, 1) * vertices[0].nativeDepth;
        vec3 second = vec3(vertices[1].uv * size, 1) * vertices[1].nativeDepth;
        vec3 third = vec3(vertices[2].uv * size, 1) * vertices[2].nativeDepth;
        vec3 dx = ((second - first) * edge2.y - (third - first) * edge1.y) / determinant;
        vec3 dy = ((third - first) * edge1.x - (second - first) * edge2.x) / determinant;
        vec3 anchor = (flags & 4096u) != 0u ? first : first - dx * vertices[0].nativeScreen.x - dy * vertices[0].nativeScreen.y;
        numerators = vec4(dx.xy * anchor.z - dx.z * anchor.xy, dy.xy * anchor.z - dy.z * anchor.xy);
    }
    for (int index = 0; index < 3; ++index) {
        gl_Position = gl_in[index].gl_Position;
        gl_PrimitiveID = gl_PrimitiveIDIn;
        pixel.uv = vertices[index].uv;
        pixel.diffuse = vertices[index].diffuse;
        pixel.specular = vertices[index].specular;
        pixel.nativeDepth = vertices[index].nativeDepth;
        pixel.mipNumerators = numerators;
        EmitVertex();
    }
    EndPrimitive();
}
)";
inline constexpr char FragmentStorage[] = R"(

struct Fragment {
    vec4 rgba;
    float q, depth;
    uint submission, ordinal, tsp, isp, next, reserved;
};
layout(std430, binding = 0) buffer Heads {
    uint used;
    uint heads[];
};
layout(std430, binding = 1) buffer Fragments {
    Fragment fragments[];
};
layout(location = 8) uniform uint targetWidth;
uint pixelIndex() {
    return uint(gl_FragCoord.y) * targetWidth + uint(gl_FragCoord.x);
}
)";
inline constexpr char Material[] = R"(

#ifdef GATHER
layout(early_fragment_tests) in;
layout(location = 4) uniform uint submission;
layout(location = 5) uniform uint nativeIsp;
#endif
in PixelData {
    vec2 uv;
    vec4 diffuse, specular;
    noperspective float nativeDepth;
    flat vec4 mipNumerators;
}
pixel;
layout(location = 0) out vec4 outputColour;
float bumpAlpha(vec4 angles, vec4 parameters) {
    const float pi = 3.14159265358979323846;
    float elevation = (angles.a * 240.0 + angles.r * 15.0) * (0.5 * pi / 255.0);
    float azimuth = (angles.g * 240.0 + angles.b * 15.0) * (2.0 * pi / 255.0);
    return clamp(parameters.a + parameters.r * sin(elevation) + parameters.g * cos(elevation) * cos(azimuth - parameters.b * (2.0 * pi)), 0.0, 1.0);
}
vec4 bumpColour(vec4 angles, vec4 parameters, vec4 colour, uint mode, bool useAlpha) {
    float illumination = bumpAlpha(angles, parameters);
    if (!useAlpha)
        colour.a = 1.0;
    if (mode == 0u)
        return vec4(1, 1, 1, illumination);
    if (mode == 1u)
        return vec4(colour.rgb, illumination);
    if (mode == 2u)
        return vec4(mix(colour.rgb, vec3(1), illumination), colour.a);
    return vec4(colour.rgb, colour.a * illumination);
}
vec4 ordinaryColour(vec4 texel, vec4 colour, vec4 offset, uint combineFlags) {
    if ((combineFlags & 16u) == 0u)
        colour.a = 1.0;
    if ((combineFlags & 1u) != 0u) {
        if ((combineFlags & 32u) != 0u)
            texel.a = 1.0;
        uint mode = (combineFlags >> 2u) & 3u;
        if (mode == 0u)
            colour = texel;
        else if (mode == 1u)
            colour = vec4(colour.rgb * texel.rgb, texel.a);
        else if (mode == 2u)
            colour.rgb = mix(colour.rgb, texel.rgb, texel.a);
        else
            colour *= texel;
    }
    if ((combineFlags & 64u) != 0u)
        colour.rgb += offset.rgb;
    return clamp(colour, 0.0, 1.0);
}
float fogValue(uint index) {
    return fogValues[index >> 2u][index & 3u];
}
float lookupFog(float inverseDepth) {
    float z = clamp(fogTableColour.a * inverseDepth, 1.0, 255.9999);
    float exponent = floor(log2(z));
    float mantissa = z * exp2(-exponent) * 16.0 - 16.0;
    uint index = min(127u, uint(exponent) * 16u + uint(mantissa));
    return mix(fogValue(index), fogValue(min(index + 1u, 127u)), fract(mantissa));
}
vec4 nativeTextureSample(float depth) {
    if ((flags & 8192u) != 0u && ((nativeTsp >> 13u) & 3u) >= 2u)
        return texture(image, pixel.uv);
    float level = 0.0;
    if ((flags & 8192u) != 0u) {
        vec4 derivatives = pixel.mipNumerators / (depth * depth);
        float squared = max(dot(derivatives.xy, derivatives.xy), dot(derivatives.zw, derivatives.zw));
        float d = sqrt(max(squared, 0.0)) * float((nativeTsp >> 8u) & 15u) * 0.25;
        level = min(float(textureQueryLevels(image) - 1), max(0.0, floor(log2(max(d, 1.0)))));
    }
    return textureLod(image, pixel.uv, level);
}
void main() {
    float depth = pixel.nativeDepth;
    if (isnan(depth) || isinf(depth))
        depth = gl_FragCoord.z / depthScale;
    vec4 texel = (flags & 1u) != 0u ? nativeTextureSample(depth) : vec4(1);
    uint fogMode = (flags >> 9u) & 3u;
    vec4 baseColour = pixel.diffuse, offsetColour = pixel.specular;
    if ((flags & 256u) != 0u) {
        baseColour.rgb *= shadowScale;
        offsetColour.rgb *= shadowScale;
    }
    uint combineFlags = flags;
    if (fogMode == 3u) {
        baseColour = vec4(fogTableColour.rgb, lookupFog(depth));
        combineFlags |= 16u;
    }
    vec4 result = (flags & 2u) != 0u ? bumpColour(texel, offsetColour, baseColour, (flags >> 2u) & 3u, (combineFlags & 16u) != 0u) :
                                       ordinaryColour(texel, baseColour, offsetColour, combineFlags);
    result.a *= alpha;
    if ((flags & 2048u) != 0u)
        result = clamp(result, colourMinimum, colourMaximum);
    if (fogMode == 0u)
        result.rgb = mix(result.rgb, fogTableColour.rgb, lookupFog(depth));
    else if (fogMode == 1u && (flags & 64u) != 0u && (flags & 2u) == 0u)
        result.rgb = mix(result.rgb, fogVertexColour.rgb, pixel.specular.a);
    uint filterMode = (nativeTsp >> 13u) & 3u;
    if ((flags & 8192u) != 0u && (flags & 128u) == 0u && filterMode >= 2u) {
        float fraction = float((nativeTsp >> 8u) & 3u) * 0.25;
        result *= filterMode == 2u ? 1.0 - fraction : fraction;
    }
    if ((flags & 128u) != 0u) {
        if (floor(clamp(result.a, 0.0, 1.0) * 255.0 + 0.5) < float(punchAlphaRef & 255u))
            discard;
        result.a = 1.0;
    }
#ifdef GATHER
    if (depth <= 0.0 || isnan(depth) || isinf(depth))
        discard;
    uint index = atomicAdd(used, 1u) + 1u;
    if (index >= fragments.length())
        return;
    uint previous = atomicExchange(heads[pixelIndex()], index);
    fragments[index] = Fragment(result, depth, gl_FragCoord.z, submission, uint(gl_PrimitiveID), nativeTsp, nativeIsp, previous, 0u);
#else
    outputColour = result;
#endif
}
)";
inline constexpr char Fullscreen[] = R"(

void main() {
    gl_Position = vec4(gl_VertexID == 2 ? 3 : -1, gl_VertexID == 1 ? 3 : -1, 0, 1);
}
)";
inline constexpr char Resolve[] = R"(

layout(binding = 1) uniform sampler2D original;
layout(binding = 2) uniform sampler2D previousDepth;
layout(location = 0) out vec4 outputColour;
bool before(Fragment a, Fragment b) {
    if (a.q != b.q)
        return a.q < b.q;
    if (a.submission != b.submission)
        return a.submission < b.submission;
    return a.ordinal < b.ordinal;
}
vec4 factor(uint mode, vec4 source, vec4 destination, bool target) {
    if (mode == 0u)
        return vec4(0);
    if (mode == 1u)
        return vec4(1);
    if (mode == 2u)
        return target ? source : destination;
    if (mode == 3u)
        return 1.0 - (target ? source : destination);
    if (mode == 4u)
        return vec4(source.a);
    if (mode == 5u)
        return vec4(1.0 - source.a);
    if (mode == 6u)
        return vec4(destination.a);
    return vec4(1.0 - destination.a);
}
void main() {
    uint head = heads[pixelIndex()];
    if (head == 0u)
        discard;
    ivec2 position = ivec2(gl_FragCoord.xy);
    vec4 primary = texelFetch(original, position, 0), secondary = vec4(0);
    float depth = texelFetch(previousDepth, position, 0).r;
    uint last = 0u;
    for (;;) {
        uint best = 0u;
        for (uint index = head; index != 0u; index = fragments[index].next) {
            if (last != 0u && !before(fragments[last], fragments[index]))
                continue;
            if (best == 0u || before(fragments[index], fragments[best]))
                best = index;
        }
        if (best == 0u)
            break;
        Fragment fragment = fragments[best];
        bool target = (fragment.tsp & (1u << 24u)) != 0u;
        vec4 source = (fragment.tsp & (1u << 25u)) != 0u ? secondary : fragment.rgba;
        vec4 destination = target ? secondary : primary;
        vec4 mixed =
            source * factor(fragment.tsp >> 29u, source, destination, false) + destination * factor((fragment.tsp >> 26u) & 7u, source, destination, true);
        vec4 rgba = roundEven(clamp(mixed, 0.0, 1.0) * 255.0) / 255.0;
        if (target)
            secondary = rgba;
        else
            primary = rgba;
        if ((fragment.isp & (1u << 26u)) == 0u)
            depth = max(depth, fragment.depth);
        last = best;
    }
    outputColour = primary;
    gl_FragDepth = depth;
}
)";
inline constexpr char Volume[] = R"(

layout(location = 0) in vec3 position;
void main() {
    float w = 1.0 / position.z;
    gl_Position = vec4((position.x * 2.0 / screenSize.x - 1.0) * w, (1.0 - position.y * 2.0 / screenSize.y) * w, position.z * depthScale * w, w);
}
)";
inline constexpr char NoColour[] = "layout(location=0) out vec4 colour; void main(){colour=vec4(0);}";
} // namespace shenmue::host::gl::shader
