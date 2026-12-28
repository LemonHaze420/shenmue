#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#if !defined(SHENMUE_GFX_OPENGL)
#include "api/render.h"
#include "d3t/buffer.hpp"
#include "d3t/texture.hpp"
#include "d3t/ui_renderer.hpp"
#else
#include "gl/client.hpp"
#endif
#include "d3t/pvr_decoder.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#if !defined(SHENMUE_GFX_OPENGL)
#include <d3d11.h>
#include <d3dcompiler.h>
#include <windows.h>
#endif
#include <unordered_map>
#include <vector>
#if !defined(_WIN32)
#include <sys/mman.h>
#endif

#include "host_mt7.h"
extern "C" const unsigned *s2_host_get_palette(unsigned *mode, unsigned *generation);
extern "C" const float *s2_host_get_fog(unsigned *colour, unsigned *density);
extern "C" unsigned s2_host_fog_enabled();
extern "C" int s2_host_decode_bump_rgba(unsigned width, unsigned height, unsigned family, const void *pixels, unsigned bytes, void *rgba, unsigned rgbaBytes);

#if !defined(SHENMUE_GFX_OPENGL)
#include "autosort_gpu.hpp"
#include "material_state.hpp"
#endif
#include "depth_scale.hpp"
#include "draw_queue.hpp"
#include "flat_vertices.hpp"
#include "native_palette.hpp"
#include "native_sampling.hpp"
#include "native_texture_views.hpp"
#include "shadow_gpu.hpp"
extern "C" int s2_host_shadow_strength();

extern "C" int s2_host_get_vertex_list(unsigned, const void **, unsigned *);
extern "C" void s2_host_get_pixel_clip(int *);
extern "C" unsigned s2_host_auto_sort();

namespace {
struct HostTexture {
    std::uint32_t handle;
    std::uint32_t width, height, type, bytes;
    std::vector<unsigned char> indices;
    unsigned paletteBank = UINT32_MAX, paletteGeneration = UINT32_MAX;
    bool dirty = false;
    native_texture::View view;
    std::vector<native_texture::Level> levels;
};
std::unordered_map<unsigned, HostTexture> textures;
void *textureMemory;
#if !defined(SHENMUE_GFX_OPENGL)
ID3D11VertexShader *vertexShader;
ID3D11PixelShader *pixelShader;
ID3D11GeometryShader *mipGeometryShader;
ID3D11InputLayout *layout;
ID3D11Buffer *vertexBuffer;
ID3D11Buffer *constants;
ID3D11Buffer *fogConstants;
std::uint32_t vertexCapacity;
std::uint32_t whiteTexture;
#endif
float nativeWidth = 640, nativeHeight = 480;
float pendingMaximumDepth = 1.0f, nativeDepthScale = 0.5f;
host_draw_queue::Queue pendingDraws;
bool decodedPacketActive;
unsigned decodedPacketList, decodedPacketEnd;

void ReleaseTexture(unsigned texture) {
#if defined(SHENMUE_GFX_OPENGL)
    shenmue::host::gl::ReleaseTexture(texture);
#else
    shen_render_release_texture(texture);
#endif
}

void InvalidateTextureView(HostTexture &texture) {
    if (texture.handle)
        ReleaseTexture(texture.handle);
    texture.handle = 0;
    std::vector<unsigned char>().swap(texture.indices);
    std::vector<native_texture::Level>().swap(texture.levels);
    texture.paletteBank = texture.paletteGeneration = UINT32_MAX;
    texture.dirty = true;
}

void InvalidateTextureRange(unsigned address, unsigned bytes) {
    for (auto &entry : textures) {
        if (entry.first < address + bytes && address < entry.first + std::max(entry.second.bytes, entry.second.view.bytes))
            InvalidateTextureView(entry.second);
    }
}

unsigned CreateMipTexture(const std::vector<native_texture::Level> &levels) {
#if defined(SHENMUE_GFX_OPENGL)
    return shenmue::host::gl::CreateTexture(levels);
#else
    using namespace shenmue::d3t;
    if (levels.empty())
        return 0;
    const ShenRenderTextureDesc description{levels[0].width, levels[0].height, 1, static_cast<unsigned>(levels.size()), 2, 1, 0, 1, 0, 0, nullptr};
    const unsigned handle = shen_render_create_texture(&description);
    if (!handle)
        return 0;
    D3TTextureBackendView backend = {};
    ID3D11Device *const device = static_cast<ID3D11Device *>(g_D3DDevice);
    if (!device || !GetTexture2DBackendView(handle, &backend) || !backend.texture || backend.mipLevels != levels.size()) {
        ReleaseTexture(handle);
        return 0;
    }
    ID3D11DeviceContext *context = nullptr;
    device->GetImmediateContext(&context);
    if (!context) {
        ReleaseTexture(handle);
        return 0;
    }
    for (unsigned mip = 0; mip < levels.size(); ++mip) {
        const auto &level = levels[mip];
        if (level.rgba.size() != static_cast<std::size_t>(level.width) * level.height * 4) {
            context->Release();
            ReleaseTexture(handle);
            return 0;
        }
        context->UpdateSubresource(
            static_cast<ID3D11Texture2D *>(backend.texture), mip, nullptr, level.rgba.data(), level.width * 4, static_cast<unsigned>(level.rgba.size()));
    }
    context->Release();
    return handle;
#endif
}

bool BuildTextureView(HostTexture &texture, const native_texture::View &view, const void *pixels, unsigned bytes) {
    std::vector<native_texture::Level> levels;
    if (!native_texture::Decode(view, pixels, bytes, levels))
        return false;
    unsigned handle = 0;
    if (levels[0].indices.empty()) {
        handle = CreateMipTexture(levels);
        if (!handle)
            return false;
    }
    if (texture.handle)
        ReleaseTexture(texture.handle);
    texture.handle = handle;
    texture.view = view;
    texture.levels = std::move(levels);
    texture.indices = texture.levels[0].indices;
    texture.paletteBank = texture.paletteGeneration = UINT32_MAX;
    texture.dirty = false;
    return true;
}

bool UpdatePaletteTexture(HostTexture &texture, unsigned tcw) {
    const unsigned family = texture.view.type >> 8;
    const bool fourBits = family == 5 || family == 6;
    const unsigned bank = fourBits ? ((tcw >> 21) & 63U) * 16 : ((tcw >> 25) & 3U) * 256;
    unsigned mode, generation;
    const unsigned *colours = s2_host_get_palette(&mode, &generation);
    if (!colours || mode > 3)
        return false;
    if (texture.handle && texture.paletteBank == bank && texture.paletteGeneration == generation)
        return true;
    std::array<unsigned char, 4096> palette = {};
    if (mode == 3) {
        for (unsigned index = 0; index < 1024; ++index) {
            const unsigned colour = colours[index];
            palette[index * 4] = static_cast<unsigned char>(colour >> 16);
            palette[index * 4 + 1] = static_cast<unsigned char>(colour >> 8);
            palette[index * 4 + 2] = static_cast<unsigned char>(colour);
            palette[index * 4 + 3] = static_cast<unsigned char>(colour >> 24);
        }
    } else {
        const shenmue::d3t::PvrHeader header{0x54525650, 2056, static_cast<unsigned char>(mode), 9, 0, 1024, 1};
        std::array<unsigned char, sizeof(header) + 2048> packed;
        std::memcpy(packed.data(), &header, sizeof(header));
        for (unsigned index = 0; index < 1024; ++index) {
            const unsigned short colour = static_cast<unsigned short>(colours[index]);
            std::memcpy(packed.data() + sizeof(header) + index * 2, &colour, 2);
        }
        shenmue::d3t::DecodePvr(palette.data(), packed.data());
    }
    std::vector<native_texture::Level> levels = texture.levels;
    for (auto &level : levels) {
        level.rgba.resize(static_cast<std::size_t>(level.width) * level.height * 4);
        for (unsigned pixel = 0; pixel < level.width * level.height; ++pixel) {
            const unsigned index = level.indices[pixel];
            std::memcpy(level.rgba.data() + pixel * 4, palette.data() + (bank + index) * 4, 4);
        }
    }
    const unsigned handle = CreateMipTexture(levels);
    if (!handle)
        return false;
    if (texture.handle)
        ReleaseTexture(texture.handle);
    texture.handle = handle;
    texture.paletteBank = bank;
    texture.paletteGeneration = generation;
    return true;
}

bool InitializeGpu() {
#if defined(SHENMUE_GFX_OPENGL)
    return shenmue::host::gl::IsRendererReady();
#else
    if (vertexShader)
        return true;
    ID3D11Device *const device = static_cast<ID3D11Device *>(shenmue::d3t::g_D3DDevice);
    if (!device)
        return false;
    static const char source[] = R"(
cbuffer Constants : register(b0) { float2 screenSize; float alpha; uint textured; uint punchAlphaRef; float shadowScale; float depthScale; uint nativeTsp; };
cbuffer Fog : register(b1) { float4 fogTableColour; float4 fogVertexColour; float4 fogValues[32]; float4 colourMinimum; float4 colourMaximum; };
Texture2D image : register(t0);
SamplerState imageSampler : register(s0);
struct Input { float4 position:POSITION; float2 uv:TEXCOORD; uint diffuse:COLOR0; uint specular:COLOR1; };
struct Output { float4 position:SV_POSITION; float2 uv:TEXCOORD; float4 diffuse:COLOR0; float4 specular:COLOR1; noperspective float nativeDepth:TEXCOORD1; nointerpolation float4 mipNumerators:TEXCOORD2; float2 nativeScreen:TEXCOORD3; };
float4 colour(uint v) { return float4((v>>16)&255,(v>>8)&255,v&255,v>>24)/255.0; }
Output vs_main(Input value) {
    Output output;
    float w = rcp(value.position.w);
    output.position = float4((value.position.x*2/screenSize.x-1)*w,(1-value.position.y*2/screenSize.y)*w,value.position.z*depthScale*w,w);
    output.uv = float2(value.uv.x,1-value.uv.y);
    output.diffuse = colour(value.diffuse);
    output.specular = colour(value.specular);
    output.nativeDepth = value.position.z;
    output.nativeScreen = value.position.xy;
    output.mipNumerators = 0;
    return output;
}
float S2BumpAlpha(float4 angles, float4 parameters) {
    const float pi = 3.14159265358979323846;
    const float elevation = (angles.a * 240.0 + angles.r * 15.0) * (0.5 * pi / 255.0);
    const float azimuth = (angles.g * 240.0 + angles.b * 15.0) * (2.0 * pi / 255.0);
    float sine, cosine;
    sincos(elevation, sine, cosine);
    return saturate(parameters.a + parameters.r * sine + parameters.g * cosine * cos(azimuth - parameters.b * (2.0 * pi)));
}
float4 S2BumpColour(float4 angles, float4 parameters, float4 colour, uint shadingMode, bool useAlpha) {
    const float illumination = S2BumpAlpha(angles, parameters);
    if (!useAlpha)
        colour.a = 1.0;
    if (shadingMode == 0)
        return float4(1.0, 1.0, 1.0, illumination);
    if (shadingMode == 1)
        return float4(colour.rgb, illumination);
    if (shadingMode == 2)
        return float4(lerp(colour.rgb, float3(1.0, 1.0, 1.0), illumination), colour.a);
    return float4(colour.rgb, colour.a * illumination);
}

float4 S2OrdinaryColour(float4 texel, float4 colour, float4 offset, uint flags) {
    if (!(flags & 16U))
        colour.a = 1.0;
    if (flags & 1U) {
        if (flags & 32U)
            texel.a = 1.0;
        const uint shadingMode = (flags >> 2U) & 3U;
        if (shadingMode == 0)
            colour = texel;
        else if (shadingMode == 1)
            colour = float4(colour.rgb * texel.rgb, texel.a);
        else if (shadingMode == 2)
            colour.rgb = lerp(colour.rgb, texel.rgb, texel.a);
        else
            colour *= texel;
    }
    if (flags & 64U)
        colour.rgb += offset.rgb;
    return saturate(colour);
}

float FogValue(uint index) {
    return fogValues[index >> 2U][index & 3U];
}
float LookupFog(float inverseDepth) {
    const float z = clamp(fogTableColour.a * inverseDepth, 1.0, 255.9999);
    const float exponent = floor(log2(z));
    const float mantissa = z * exp2(-exponent) * 16.0 - 16.0;
    const uint index = min(127U, uint(exponent) * 16U + uint(mantissa));
    return lerp(FogValue(index), FogValue(min(index + 1U, 127U)), frac(mantissa));
}

struct NativeMipOutput {
    Output value;
    uint primitiveOrdinal : SV_PrimitiveID;
};
[maxvertexcount(3)]
void gs_mip(triangle Output vertices[3], uint primitiveOrdinal : SV_PrimitiveID,
    inout TriangleStream<NativeMipOutput> stream) {
    const float2 edge1 = vertices[1].nativeScreen - vertices[0].nativeScreen;
    const float2 edge2 = vertices[2].nativeScreen - vertices[0].nativeScreen;
    const float determinant = edge1.x * edge2.y - edge1.y * edge2.x;
    float4 numerators = 0;
    if (determinant != 0) {
        const float textureSize = float(8U << ((nativeTsp >> 3U) & 7U));
        const float3 first = float3(vertices[0].uv * textureSize, 1) * vertices[0].nativeDepth;
        const float3 second = float3(vertices[1].uv * textureSize, 1) * vertices[1].nativeDepth;
        const float3 third = float3(vertices[2].uv * textureSize, 1) * vertices[2].nativeDepth;
        const float3 dx = ((second - first) * edge2.y - (third - first) * edge1.y) / determinant;
        const float3 dy = ((third - first) * edge1.x - (second - first) * edge2.x) / determinant;
        const float3 anchor = (textured & 4096U) ? first :
            first - dx * vertices[0].nativeScreen.x - dy * vertices[0].nativeScreen.y;
        numerators = float4(dx.xy * anchor.z - dx.z * anchor.xy,
            dy.xy * anchor.z - dy.z * anchor.xy);
    }
    for (uint index = 0; index < 3; ++index) {
        NativeMipOutput output;
        output.value = vertices[index];
        output.value.mipNumerators = numerators;
        output.primitiveOrdinal = primitiveOrdinal;
        stream.Append(output);
    }
}
float NativeMipD(Output value) {
    const float4 derivatives = value.mipNumerators / (value.nativeDepth * value.nativeDepth);
    const float squared = max(dot(derivatives.xy, derivatives.xy), dot(derivatives.zw, derivatives.zw));
    return sqrt(max(squared, 0)) * float((nativeTsp >> 8U) & 15U) * 0.25;
}
float NativeMipLevel(Output value, uint levels) {
    const float d = NativeMipD(value);
    return min(float(levels - 1U), max(0.0, floor(log2(max(d, 1.0)))));
}
float4 NativeTextureSample(Output value) {
    if ((textured & 8192U) && ((nativeTsp >> 13U) & 3U) >= 2U) {
        return image.Sample(imageSampler, value.uv);
    } else {
        float level = 0;
        if (textured & 8192U) {
            uint width = 1, height = 1, levels = 1;
            image.GetDimensions(0, width, height, levels);
            level = NativeMipLevel(value, levels);
        }
        return image.SampleLevel(imageSampler, value.uv, level);
    }
}

float4 ps_main(Output value):SV_TARGET {
    float4 texel = (textured & 1U) ? NativeTextureSample(value) : float4(1,1,1,1);
    const uint fogMode = (textured >> 9U) & 3U;
    float4 baseColour = value.diffuse;
    float4 offsetColour = value.specular;
    if (textured & 256U) {
        baseColour.rgb *= shadowScale;
        offsetColour.rgb *= shadowScale;
    }
    uint combineFlags = textured;
    if (fogMode == 3U) {
        baseColour = float4(fogTableColour.rgb, LookupFog(value.nativeDepth));
        combineFlags |= 16U;
    }
    float4 result;
    if (textured & 2U)
        result = S2BumpColour(texel, offsetColour, baseColour, (textured >> 2U) & 3U, (combineFlags & 16U) != 0);
    else
        result = S2OrdinaryColour(texel, baseColour, offsetColour, combineFlags);
    result.a *= alpha;
    if (textured & 2048U)
        result = clamp(result, colourMinimum, colourMaximum);
    if (fogMode == 0U)
        result.rgb = lerp(result.rgb, fogTableColour.rgb, LookupFog(value.nativeDepth));
    else if (fogMode == 1U && (textured & 64U) && !(textured & 2U))
        result.rgb = lerp(result.rgb, fogVertexColour.rgb, value.specular.a);
    const uint filter = (nativeTsp >> 13U) & 3U;
    if ((textured & 8192U) && !(textured & 128U) && filter >= 2U) {
        const float fraction = float((nativeTsp >> 8U) & 3U) * 0.25;
        result *= filter == 2U ? 1.0 - fraction : fraction;
    }
    if (textured & 128U) {
        clip(floor(saturate(result.a) * 255.0 + 0.5) - float(punchAlphaRef & 255U));
        result.a = 1.0;
    }
    return result;
})";
    if (!native_autosort::Initialize(device, source, sizeof(source) - 1))
        return false;
    ID3DBlob *mipCode = nullptr, *mipError = nullptr;
    const HRESULT mipCompiled = D3DCompile(source, sizeof(source) - 1, "Native GameJam mip coefficients", nullptr, nullptr, "gs_mip", "gs_5_0",
        D3DCOMPILE_OPTIMIZATION_LEVEL3, 0, &mipCode, &mipError);
    if (mipError) {
        std::fprintf(stderr, "%.*s", static_cast<int>(mipError->GetBufferSize()), static_cast<const char *>(mipError->GetBufferPointer()));
        mipError->Release();
    }
    if (FAILED(mipCompiled))
        return false;
    const HRESULT mipCreated = device->CreateGeometryShader(mipCode->GetBufferPointer(), mipCode->GetBufferSize(), nullptr, &mipGeometryShader);
    mipCode->Release();
    if (FAILED(mipCreated))
        return false;
    ID3DBlob *vs = nullptr, *ps = nullptr, *error = nullptr;
    HRESULT result =
        D3DCompile(source, sizeof(source) - 1, "GameJam host FVF", nullptr, nullptr, "vs_main", "vs_5_0", D3DCOMPILE_OPTIMIZATION_LEVEL3, 0, &vs, &error);
    if (error) {
        std::fprintf(stderr, "%.*s", static_cast<int>(error->GetBufferSize()), static_cast<const char *>(error->GetBufferPointer()));
        error->Release();
        error = nullptr;
    }
    if (FAILED(result))
        return false;
    result = D3DCompile(source, sizeof(source) - 1, "GameJam host FVF", nullptr, nullptr, "ps_main", "ps_5_0", D3DCOMPILE_OPTIMIZATION_LEVEL3, 0, &ps, &error);
    if (error) {
        std::fprintf(stderr, "%.*s", static_cast<int>(error->GetBufferSize()), static_cast<const char *>(error->GetBufferPointer()));
        error->Release();
    }
    if (FAILED(result)) {
        vs->Release();
        return false;
    }
    const D3D11_INPUT_ELEMENT_DESC elements[] = {{"POSITION", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0},
        {"TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 16, D3D11_INPUT_PER_VERTEX_DATA, 0},
        {"COLOR", 0, DXGI_FORMAT_R32_UINT, 0, 24, D3D11_INPUT_PER_VERTEX_DATA, 0}, {"COLOR", 1, DXGI_FORMAT_R32_UINT, 0, 28, D3D11_INPUT_PER_VERTEX_DATA, 0}};
    result = device->CreateVertexShader(vs->GetBufferPointer(), vs->GetBufferSize(), nullptr, &vertexShader);
    if (SUCCEEDED(result))
        result = device->CreatePixelShader(ps->GetBufferPointer(), ps->GetBufferSize(), nullptr, &pixelShader);
    if (SUCCEEDED(result))
        result = device->CreateInputLayout(elements, 4, vs->GetBufferPointer(), vs->GetBufferSize(), &layout);
    vs->Release();
    ps->Release();
    if (FAILED(result))
        return false;
    D3D11_BUFFER_DESC description = {};
    description.ByteWidth = 32;
    description.Usage = D3D11_USAGE_DYNAMIC;
    description.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
    description.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    if (FAILED(device->CreateBuffer(&description, nullptr, &constants)))
        return false;
    description.ByteWidth = 576;
    if (FAILED(device->CreateBuffer(&description, nullptr, &fogConstants)))
        return false;
    const unsigned white = 0xffffffffU;
    const ShenRenderTextureDesc texture{1, 1, 1, 1, 2, 1, 0, 1, 0, 0, &white};
    whiteTexture = shen_render_create_texture(&texture);
    return whiteTexture != 0;
#endif
}

#if !defined(SHENMUE_GFX_OPENGL)
void Restore(shenmue::d3t::D3TDeviceContext *context, const shenmue::d3t::D3TRenderState &saved) {
    shenmue::d3t::D3TRenderState &state = shenmue::d3t::GetRenderState(*context);
    state = saved;
    state.pipelineStateFlags = 0xff;
    state.bufferStateFlags = 0xff;
    state.vertexBufferDirtyMask = UINT32_MAX;
    state.viewportDirtyMask = 0xff;
    for (unsigned stage = 0; stage < 3; ++stage) {
        state.shaderResourceDirtyMasks[stage] = UINT32_MAX;
        state.constantBufferDirtyMasks[stage] = 0xffff;
        state.samplerDirtyMasks[stage] = 0xffff;
    }
    shen_render_prepare(context);
}
#endif
} // namespace

extern "C" void *s2_host_map_texture_memory(unsigned bytes) {
    if (bytes > 0x800000U)
        return nullptr;
    if (!textureMemory) {
#if defined(_WIN32)
        textureMemory = VirtualAlloc(reinterpret_cast<void *>(0x04000000), 0x800000, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
        if (!textureMemory)
            std::fprintf(stderr, "Native VRAM reservation failed: error=%lu\n", GetLastError());
#else
        textureMemory = mmap(reinterpret_cast<void *>(0x04000000), 0x800000, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0);
        if (textureMemory != reinterpret_cast<void *>(0x04000000)) {
            std::fprintf(stderr, "Native VRAM reservation failed: error=%d\n", errno);
            textureMemory = nullptr;
        }
#endif
    }
    return textureMemory;
}

static int UploadTextureView(unsigned address, unsigned width, unsigned height, unsigned type, const void *pixels, unsigned bytes, bool written) {
    native_texture::View view;
    if (!pixels || !bytes || !native_texture::Describe(width, height, type, width, view) || view.bytes > bytes || address >= 0x800000U ||
        bytes > 0x800000U - address) {
        std::fprintf(stderr, "Unsupported texture upload type=%08x %ux%u bytes=%u\n", type, width, height, bytes);
        return -5;
    }
    if (written)
        InvalidateTextureRange(address, bytes);
    HostTexture replacement{0, width, height, type, bytes};
    if (!BuildTextureView(replacement, view, pixels, bytes))
        return -1;
    const auto old = textures.find(address);
    if (old != textures.end() && old->second.handle)
        ReleaseTexture(old->second.handle);
    textures[address] = std::move(replacement);
    return 0;
}

extern "C" int s2_host_upload_texture(unsigned address, unsigned width, unsigned height, unsigned type, const void *pixels, unsigned bytes) {
    return UploadTextureView(address, width, height, type, pixels, bytes, true);
}

static bool PrepareTextureView(unsigned address, const native_texture::View &view) {
    auto entry = textures.find(address);
    if (entry == textures.end()) {
        if (!textureMemory || address >= 0x800000U || view.bytes > 0x800000U - address)
            return false;
        entry = textures.emplace(address, HostTexture{0, view.width, view.height, view.type, 0}).first;
        entry->second.dirty = true;
    }
    if (!entry->second.dirty && native_texture::Same(entry->second.view, view))
        return true;
    if (!textureMemory || address >= 0x800000U || view.bytes > 0x800000U - address)
        return false;
    const void *pixels = static_cast<const unsigned char *>(textureMemory) + address;
    return BuildTextureView(entry->second, view, pixels, view.bytes);
}
static bool PrepareTextureView(unsigned address) {
    const auto entry = textures.find(address);
    if (entry == textures.end())
        return false;
    native_texture::View view;
    return native_texture::Describe(entry->second.width, entry->second.height, entry->second.type, entry->second.width, view) &&
        PrepareTextureView(address, view);
}
static bool PrepareTextureView(unsigned address, unsigned tcw, unsigned tsp) {
    native_texture::View view;
    return native_texture::FromMaterial(tcw, tsp, *reinterpret_cast<volatile unsigned *>(0xa05f80e4U), view) && PrepareTextureView(address, view);
}

extern "C" void s2_host_release_texture(unsigned address) {
    const auto entry = textures.find(address);
    if (entry != textures.end()) {
        InvalidateTextureView(entry->second);
    }
}

extern "C" int s2_host_render_to_texture(unsigned, unsigned, unsigned, unsigned) {
    return -3;
}

extern "C" void s2_host_set_native_dimensions(unsigned width, unsigned height) {
    if (!width || !height)
        std::abort();
    nativeWidth = static_cast<float>(width);
    nativeHeight = static_cast<float>(height);
}

static int DrawImmediate(const std::uint32_t *material, const S2HostMT7Vertex *vertices, std::uint32_t count, std::uint32_t primitive, float alpha, float width,
    float height, const int *pixelClip, float shadowScale = 1.0f, bool shadowPass = false, bool gather = false, unsigned submission = 0,
    bool intensityShadow = true) {
    static unsigned traced = 0;
    if (traced++ < 12)
        std::fprintf(stderr,
            "DRAW: %u vertices PCW=%08x ISP=%08x TSP=%08x TCW=%08x "
            "first=(%g,%g,%g) colour=%08x alpha=%g\n",
            count, material[0], material[1], material[2], material[3], vertices[0].x, vertices[0].y, vertices[0].rhw, vertices[0].diffuse, alpha);
#if !defined(SHENMUE_GFX_OPENGL)
    using namespace shenmue::d3t;
    D3TDeviceContext *const context = DX11::g_ppD3DDeviceContext;
    if (!context || !context->deviceContext || !vertices || count < 3 || count > UINT32_MAX / sizeof(S2HostMT7Vertex) || !InitializeGpu())
        return 0;
#else
    if (!vertices || count < 3 || count > UINT32_MAX / sizeof(S2HostMT7Vertex) || !InitializeGpu())
        return 0;
#endif
    for (unsigned index = 0; index < count; ++index) {
        if (vertices[index].rhw <= 0)
            return 0;
    }
    std::vector<S2HostMT7Vertex> flatVertices;
    if (!(material[0] & 2U)) {
        if (!native_flat::Expand(vertices, count, primitive, flatVertices))
            return 0;
        vertices = flatVertices.data();
        count = static_cast<unsigned>(flatVertices.size());
        primitive |= 8U;
    }
#if !defined(SHENMUE_GFX_OPENGL)
    const D3TRenderState saved = GetRenderState(*context);
    if (!BindSceneFrameRenderTarget())
        return 0;
    shen_render_prepare(context);
    ID3D11Device *const device = static_cast<ID3D11Device *>(g_D3DDevice);
    ID3D11DeviceContext *const native = static_cast<ID3D11DeviceContext *>(context->deviceContext);
    if (count > vertexCapacity) {
        if (vertexBuffer)
            vertexBuffer->Release();
        vertexBuffer = nullptr;
        vertexCapacity = count;
        D3D11_BUFFER_DESC description = {};
        description.ByteWidth = count * sizeof(S2HostMT7Vertex);
        description.Usage = D3D11_USAGE_DYNAMIC;
        description.BindFlags = D3D11_BIND_VERTEX_BUFFER;
        description.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
        if (FAILED(device->CreateBuffer(&description, nullptr, &vertexBuffer))) {
            Restore(context, saved);
            return 0;
        }
    }
    D3D11_MAPPED_SUBRESOURCE mapped = {};
    if (FAILED(native->Map(vertexBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped))) {
        Restore(context, saved);
        return 0;
    }
    std::memcpy(mapped.pData, vertices, count * sizeof(S2HostMT7Vertex));
    native->Unmap(vertexBuffer, 0);
#endif
    const auto restore = [&] {
#if !defined(SHENMUE_GFX_OPENGL)
        Restore(context, saved);
#endif
    };
    const unsigned textureAddress = (material[3] & 0x1fffffU) << 3U;
    const bool textured = (material[0] & 8U) != 0;
    if (textured && !PrepareTextureView(textureAddress, material[3], material[2])) {
        std::fprintf(stderr,
            "Missing GPU texture at VRAM %08x, PCW=%08x TSP=%08x "
            "TCW=%08x, cache=%zu\n",
            textureAddress, material[0], material[2], material[3], textures.size());
        restore();
        return 0;
    }
    const auto texture = textures.find(textureAddress);
    if (textured && !texture->second.indices.empty() && !UpdatePaletteTexture(texture->second, material[3])) {
        restore();
        return 0;
    }
#if !defined(SHENMUE_GFX_OPENGL)
    D3TTextureBackendView textureView = {};
    if (!GetTexture2DBackendView(textured ? texture->second.handle : whiteTexture, &textureView)) {
        restore();
        return 0;
    }
#endif
    const bool bump = textured && ((material[3] >> 27U) & 7U) == 4U;
    if (bump && (texture->second.view.type & 255U) != 4U) {
        restore();
        return 0;
    }
    const bool mipmapped = textured && texture->second.view.mipLevels > 1;
    const unsigned textureFlags = (mipmapped ? 8192U : 0U) | ((material[1] & (1U << 20U)) ? 4096U : 0U) | (textured ? 1U : 0U) | (bump ? 2U : 0U) |
        (((material[2] >> 6U) & 3U) << 2U) | (((material[2] >> 20U) & 1U) << 4U) | (((material[2] >> 19U) & 1U) << 5U) | (((material[0] >> 2U) & 1U) << 6U) |
        ((((material[0] >> 24U) & 7U) == 4U) ? 128U : 0U) | (((material[2] >> 22U) & 3U) << 9U) | ((shadowPass && intensityShadow) ? 256U : 0U) |
        (((material[2] >> 21U) & 1U) << 11U);
    struct Constants {
        float width, height, alpha;
        unsigned textured, punchAlphaRef;
        float shadowScale, depthScale;
        unsigned reserved;
    } values{width, height, alpha, textureFlags, *reinterpret_cast<volatile unsigned *>(0xa05f811cU) & 255U, shadowScale, nativeDepthScale, material[2]};
#if !defined(SHENMUE_GFX_OPENGL)
    if (FAILED(native->Map(constants, 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped))) {
        restore();
        return 0;
    }
    std::memcpy(mapped.pData, &values, sizeof(values));
    native->Unmap(constants, 0);
#endif
    struct FogConstants {
        float colour[4], vertexColour[4], table[128], minimum[4], maximum[4];
    } fog = {};
    static_assert(sizeof(FogConstants) == 576);
    unsigned fogColour, fogDensity;
    const float *const table = s2_host_get_fog(&fogColour, &fogDensity);
    fog.colour[0] = static_cast<float>((fogColour >> 16) & 255U) / 255.0f;
    fog.colour[1] = static_cast<float>((fogColour >> 8) & 255U) / 255.0f;
    fog.colour[2] = static_cast<float>(fogColour & 255U) / 255.0f;
    fog.colour[3] = std::ldexp(static_cast<float>((fogDensity >> 8) & 255U) / 128.0f, static_cast<std::int8_t>(fogDensity));
    const unsigned vertexFog = *reinterpret_cast<volatile unsigned *>(0xa05f80b4U);
    fog.vertexColour[0] = static_cast<float>((vertexFog >> 16) & 255U) / 255.0f;
    fog.vertexColour[1] = static_cast<float>((vertexFog >> 8) & 255U) / 255.0f;
    fog.vertexColour[2] = static_cast<float>(vertexFog & 255U) / 255.0f;
    for (unsigned index = 0; index < 128; ++index)
        fog.table[index] = static_cast<float>(static_cast<unsigned>(std::isfinite(table[index]) ? static_cast<int>(table[index] * 255.0f) : 0) & 255U) / 255.0f;
    const unsigned minimum = *reinterpret_cast<volatile unsigned *>(0xa05f80c0U);
    const unsigned maximum = *reinterpret_cast<volatile unsigned *>(0xa05f80bcU);
    const unsigned channelShift[4] = {16, 8, 0, 24};
    for (unsigned channel = 0; channel < 4; ++channel) {
        fog.minimum[channel] = static_cast<float>((minimum >> channelShift[channel]) & 255U) / 255.0f;
        fog.maximum[channel] = static_cast<float>((maximum >> channelShift[channel]) & 255U) / 255.0f;
    }
#if defined(SHENMUE_GFX_OPENGL)
    shenmue::host::gl::Draw draw{{width, height, alpha, textureFlags, values.punchAlphaRef, shadowScale, nativeDepthScale, material[2]},
        textured ? texture->second.handle : 0, count, primitive, material[0], material[1], submission, shadowPass, {}};
    std::copy(pixelClip, pixelClip + 4, draw.clip);
    shenmue::host::gl::Fog parameters;
    std::memcpy(&parameters, &fog, sizeof(parameters));
    return shenmue::host::gl::SubmitDraw(draw, parameters, vertices);
#else
    if (FAILED(native->Map(fogConstants, 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped))) {
        restore();
        return 0;
    }
    std::memcpy(mapped.pData, &fog, sizeof(fog));
    native->Unmap(fogConstants, 0);
    D3D11_BLEND_DESC blend = {};
    native_material::Blend(blend, material[0], material[2]);
    ID3D11BlendState *blendState = nullptr;
    D3D11_DEPTH_STENCIL_DESC depth = {};
    static const D3D11_COMPARISON_FUNC comparisons[8] = {D3D11_COMPARISON_NEVER, D3D11_COMPARISON_LESS, D3D11_COMPARISON_EQUAL, D3D11_COMPARISON_LESS_EQUAL,
        D3D11_COMPARISON_GREATER, D3D11_COMPARISON_NOT_EQUAL, D3D11_COMPARISON_GREATER_EQUAL, D3D11_COMPARISON_ALWAYS};
    depth.DepthEnable = TRUE;
    depth.DepthWriteMask = (material[1] & (1U << 26U)) ? D3D11_DEPTH_WRITE_MASK_ZERO : D3D11_DEPTH_WRITE_MASK_ALL;
    depth.DepthFunc = ((material[0] >> 24U) & 7U) == 4U ? D3D11_COMPARISON_GREATER_EQUAL : comparisons[(material[1] >> 29U) & 7U];
    S2ShadowReceiverState(depth, material[0], shadowPass);
    if (gather) {
        depth.DepthFunc = D3D11_COMPARISON_GREATER_EQUAL;
        depth.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
        depth.StencilEnable = FALSE;
    }
    ID3D11DepthStencilState *depthState = nullptr;
    D3D11_RASTERIZER_DESC raster = {};
    raster.FillMode = D3D11_FILL_SOLID;
    const unsigned culling = (material[1] >> 27U) & 3U;
    raster.CullMode = culling < 2 ? D3D11_CULL_NONE : culling == 2 ? D3D11_CULL_BACK : D3D11_CULL_FRONT;
    raster.DepthClipEnable = TRUE;
    raster.ScissorEnable = TRUE;
    ID3D11RasterizerState *rasterState = nullptr;
    D3D11_SAMPLER_DESC sampler = {};
    native_sampling::Plan sampling = {};
    const auto samplingResult = native_sampling::Describe(textured ? texture->second.view.mipLevels : 1U, material[2], sampling, (textureFlags & 128U) != 0);
    if (samplingResult != native_sampling::Result::Accepted) {
        std::fprintf(stderr,
            "Unported native mip sampling mode: TSP=%08x TCW=%08x "
            "filter=%u DAdjust=%u\n",
            material[2], material[3], (material[2] >> 13U) & 3U, (material[2] >> 8U) & 15U);
        restore();
        return 0;
    }
    sampler.Filter = sampling.trilinear ? D3D11_FILTER_MIN_MAG_MIP_LINEAR :
        sampling.bilinear               ? D3D11_FILTER_MIN_MAG_LINEAR_MIP_POINT :
                                          D3D11_FILTER_MIN_MAG_MIP_POINT;
    sampler.MipLODBias = sampling.lodBias;
    sampler.AddressU = material[2] & (1U << 16U) ? D3D11_TEXTURE_ADDRESS_CLAMP :
        material[2] & (1U << 18U)                ? D3D11_TEXTURE_ADDRESS_MIRROR :
                                                   D3D11_TEXTURE_ADDRESS_WRAP;
    sampler.AddressV = material[2] & (1U << 15U) ? D3D11_TEXTURE_ADDRESS_CLAMP :
        material[2] & (1U << 17U)                ? D3D11_TEXTURE_ADDRESS_MIRROR :
                                                   D3D11_TEXTURE_ADDRESS_WRAP;
    sampler.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
    sampler.MinLOD = 0;
    sampler.MaxLOD = static_cast<float>(sampling.maximumLod);
    ID3D11SamplerState *samplerState = nullptr;
    bool ready = SUCCEEDED(device->CreateBlendState(&blend, &blendState)) && SUCCEEDED(device->CreateDepthStencilState(&depth, &depthState)) &&
        SUCCEEDED(device->CreateRasterizerState(&raster, &rasterState)) && SUCCEEDED(device->CreateSamplerState(&sampler, &samplerState));
    if (ready) {
        ID3D11Buffer *previousFog = nullptr;
        native->PSGetConstantBuffers(1, 1, &previousFog);
        const unsigned stride = sizeof(S2HostMT7Vertex), offset = 0;
        ID3D11ShaderResourceView *const view = static_cast<ID3D11ShaderResourceView *>(textureView.shaderResourceView);
        native->IASetInputLayout(layout);
        native->IASetVertexBuffers(0, 1, &vertexBuffer, &stride, &offset);
        native->IASetPrimitiveTopology(primitive & 8U ? D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST : D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);
        native->VSSetShader(vertexShader, nullptr, 0);
        native->PSSetShader(pixelShader, nullptr, 0);
        native->GSSetShader(mipmapped ? mipGeometryShader : nullptr, nullptr, 0);
        native->GSSetConstantBuffers(0, 1, &constants);
        native->VSSetConstantBuffers(0, 1, &constants);
        native->PSSetConstantBuffers(0, 1, &constants);
        native->PSSetConstantBuffers(1, 1, &fogConstants);
        native->PSSetShaderResources(0, 1, &view);
        native->PSSetSamplers(0, 1, &samplerState);
        native->OMSetBlendState(blendState, nullptr, UINT32_MAX);
        native->OMSetDepthStencilState(depthState, shadowPass ? S2ShadowCoverage | S2ShadowReceiver : (material[0] & S2ShadowReceiver));
        native->RSSetState(rasterState);
        const D3D11_RECT scissor = {pixelClip[0], pixelClip[1], pixelClip[2] + 1, pixelClip[3] + 1};
        native->RSSetScissorRects(1, &scissor);
        if (gather && !native_autosort::BindGather(native, submission, material[2], material[1]))
            ready = false;
        if (ready)
            native->Draw(count, 0);
        if (gather)
            native_autosort::UnbindGather(native);
        native->PSSetConstantBuffers(1, 1, &previousFog);
        if (previousFog)
            previousFog->Release();
    }
    if (blendState)
        blendState->Release();
    if (depthState)
        depthState->Release();
    if (rasterState)
        rasterState->Release();
    if (samplerState)
        samplerState->Release();
    restore();
    return ready ? 1 : 0;
#endif
}

extern "C" void s2_host_pvr_packet_begin(unsigned list, unsigned end) {
    if (decodedPacketActive)
        std::abort();
    decodedPacketActive = true;
    decodedPacketList = list;
    decodedPacketEnd = end;
}
extern "C" void s2_host_pvr_packet_end() {
    decodedPacketActive = false;
}

static int EnqueueNativeDraw(const std::uint32_t *material, const S2HostMT7Vertex *vertices, const S2HostMT7Vertex *alternate, std::uint32_t count,
    std::uint32_t primitive, float alpha) {
    if (!material || !vertices || count < 3 || count > UINT32_MAX / sizeof(S2HostMT7Vertex))
        return 0;
    const unsigned list = (material[0] >> 24) & 7U;
    const unsigned autoSort = s2_host_auto_sort();
    for (unsigned index = 0; index < count; ++index) {
        if (vertices[index].rhw <= 0)
            return 0;
        if (alternate &&
            (alternate[index].x != vertices[index].x || alternate[index].y != vertices[index].y || alternate[index].z != vertices[index].z ||
                alternate[index].rhw != vertices[index].rhw))
            return 0;
        if (std::isfinite(vertices[index].z) && vertices[index].z > pendingMaximumDepth)
            pendingMaximumDepth = vertices[index].z;
    }
    unsigned cursor = decodedPacketEnd;
    if (decodedPacketActive) {
        if (decodedPacketList != list)
            return 0;
    } else {
        const void *data = nullptr;
        if (s2_host_get_vertex_list(list, &data, &cursor) != 0)
            return 0;
    }
    int pixelClip[4];
    s2_host_get_pixel_clip(pixelClip);
    return pendingDraws.Append(
               material, vertices, count, primitive, alpha, nativeWidth, nativeHeight, pixelClip, cursor, decodedPacketActive, autoSort, alternate) ?
        1 :
        0;
}

extern "C" int s2_host_submit_mt7(const std::uint32_t *material, const S2HostMT7Vertex *vertices, std::uint32_t count, std::uint32_t primitive, float alpha) {
    return EnqueueNativeDraw(material, vertices, nullptr, count, primitive, alpha);
}

extern "C" int s2_host_submit_two_volume(const std::uint32_t *material, const S2HostMT7Vertex *vertices, const S2HostMT7Vertex *alternate, std::uint32_t count,
    std::uint32_t primitive, float alpha) {
    if (!material || !(material[0] & 64U) || !(material[0] & S2ShadowReceiver) || !alternate)
        return 0;
    return EnqueueNativeDraw(material, vertices, alternate, count, primitive, alpha);
}

extern "C" int s2_host_flush_gpu() {
    nativeDepthScale = native_depth::Scale((std::max)(pendingMaximumDepth, s2_host_shadow_maximum_depth()));
    if (!nativeDepthScale) {
        std::fputs("Native GameJam GPU: unsupported native reciprocal-depth range\n", stderr);
        return 0;
    }
    s2_host_shadow_depth_scale(nativeDepthScale);
#if !defined(SHENMUE_GFX_OPENGL)
    using namespace shenmue::d3t;
    D3TDeviceContext *const context = DX11::g_ppD3DDeviceContext;
    if (pendingDraws.Size() || s2_host_shadow_has_geometry()) {
        if (!context || !InitializeGpu() || !BindSceneFrameRenderTarget())
            return 0;
        shen_render_prepare(context);
        if (!s2_host_shadow_begin_frame(static_cast<ID3D11DeviceContext *>(context->deviceContext)))
            return 0;
    }
#endif
#if defined(SHENMUE_GFX_OPENGL)
    if ((pendingDraws.Size() || s2_host_shadow_has_geometry()) && (!InitializeGpu() || !s2_host_shadow_begin_frame(nullptr)))
        return 0;
#endif
    struct Receiver {
        const host_draw_queue::Draw *draw;
        const S2HostMT7Vertex *vertices;
    };
    std::vector<Receiver> receivers;
    struct AutoDraw {
        const host_draw_queue::Draw *draw;
        const S2HostMT7Vertex *vertices;
        unsigned submission;
    };
    std::vector<AutoDraw> autoDraws;
    bool sorting = false;
#if !defined(SHENMUE_GFX_OPENGL)
    D3TRenderState sortSaved = {};
#endif
    int passSortMode = -1;
    for (const auto &draw : pendingDraws.Draws()) {
        if (draw.list != 2)
            continue;
        if (passSortMode != -1 && passSortMode != static_cast<int>(draw.autoSort)) {
            std::fputs("Native GameJam GPU: mixed auto/pre sort modes require "
                       "distinct native passes\n",
                stderr);
            return 0;
        }
        passSortMode = draw.autoSort;
    }
    const bool result = pendingDraws.Flush(
        [&](const host_draw_queue::Draw &draw, const S2HostMT7Vertex *vertices) {
            const bool gather = draw.list == 2 && draw.autoSort;
            unsigned submission = 0;
            if (gather) {
                if (!sorting) {
#if !defined(SHENMUE_GFX_OPENGL)
                    sortSaved = GetRenderState(*context);
                    if (!native_autosort::Begin(
                            static_cast<ID3D11DeviceContext *>(context->deviceContext), static_cast<unsigned>(draw.width), static_cast<unsigned>(draw.height)))
                        return false;
#endif
#if defined(SHENMUE_GFX_OPENGL)
                    if (!shenmue::host::gl::BeginTranslucentSort())
                        return false;
#endif
                    sorting = true;
                }
                submission = static_cast<unsigned>(autoDraws.size());
                autoDraws.push_back({&draw, vertices, submission});
            }
            if (!DrawImmediate(draw.material.data(), vertices, draw.count, draw.primitive, draw.alpha, draw.width, draw.height, draw.pixelClip.data(), 1.0f,
                    false, gather, submission))
                return true;
            if ((draw.list == 0 || draw.list == 4) && (draw.material[0] & S2ShadowReceiver))
                receivers.push_back({&draw, vertices});
            return true;
        },
        [&]() {
            if (!s2_host_shadow_has_geometry())
                return true;
            const int strength = s2_host_shadow_strength();
            if (strength > 255) {
                std::fputs("Native GameJam GPU: invalid modifier shadow strength\n", stderr);
                return false;
            }
#if !defined(SHENMUE_GFX_OPENGL)
            const D3TRenderState saved = GetRenderState(*context);
            if (!BindSceneFrameRenderTarget())
                return false;
            shen_render_prepare(context);
            const bool covered =
                s2_host_shadow_accumulate(static_cast<ID3D11Device *>(g_D3DDevice), static_cast<ID3D11DeviceContext *>(context->deviceContext)) != 0;
            Restore(context, saved);
#else
            const bool covered = s2_host_shadow_accumulate(nullptr, nullptr) != 0;
#endif
            if (!covered)
                return false;
            const float scale = static_cast<float>(strength) / 256.0f;
            for (const auto &receiver : receivers) {
                const auto &draw = *receiver.draw;
                if (strength < 0) {
                    if (!(draw.material[0] & 64U)) {
                        std::fputs("Native GameJam GPU: parameter-selection receiver "
                                   "lacks two-volume data\n",
                            stderr);
                        return false;
                    }
                    auto material = draw.material;
                    material[2] = material[4];
                    material[3] = material[5];
                    if (!DrawImmediate(material.data(), receiver.vertices + draw.count, draw.count, draw.primitive, draw.alpha, draw.width, draw.height,
                            draw.pixelClip.data(), 1.0f, true, false, 0, false))
                        return false;
                } else if (!DrawImmediate(draw.material.data(), receiver.vertices, draw.count, draw.primitive, draw.alpha, draw.width, draw.height,
                               draw.pixelClip.data(), scale, true))
                    return false;
            }
            return true;
        },
        [&]() {
            if (!sorting)
                return true;
#if defined(SHENMUE_GFX_OPENGL)
            return shenmue::host::gl::EndTranslucentSort();
#else
            ID3D11DeviceContext *const native = static_cast<ID3D11DeviceContext *>(context->deviceContext);
            for (;;) {
                const auto complete = native_autosort::FinishGather(native);
                if (complete == native_autosort::Completion::Failed)
                    return false;
                if (complete == native_autosort::Completion::Ready)
                    break;
                for (const auto &job : autoDraws) {
                    const auto &draw = *job.draw;
                    if (!DrawImmediate(draw.material.data(), job.vertices, draw.count, draw.primitive, draw.alpha, draw.width, draw.height,
                            draw.pixelClip.data(), 1.0f, false, true, job.submission))
                        return false;
                }
            }
            return native_autosort::Resolve(native);
#endif
        });
#if !defined(SHENMUE_GFX_OPENGL)
    if (sorting) {
        native_autosort::End();
        Restore(context, sortSaved);
    }
#endif
    s2_host_shadow_end_frame();
    pendingMaximumDepth = 1.0f;
    return result ? 1 : 0;
}

extern "C" int s2_host_draw_polygon(const void *data, int count, int transparent) {
    struct PolygonVertex {
        float x, y, z;
        unsigned colour;
    };
    if (!data || count < 3)
        return 0;
    const PolygonVertex *const source = static_cast<const PolygonVertex *>(data);
    std::vector<S2HostMT7Vertex> vertices(static_cast<unsigned>(count));
    for (int index = 0; index < count; ++index) {
        const PolygonVertex &vertex = source[index];
        if (!(vertex.z > 0))
            return 0;
        vertices[index] = {vertex.x, vertex.y, vertex.z, vertex.z, 0, 0, vertex.colour, 0};
    }
    unsigned material[20] = {};
    material[0] = transparent ? 0x82000002U : 0x80000002U;
    material[1] = 7U << 29U;
    material[2] = (4U << 29U) | (5U << 26U) | (transparent ? 1U << 20U : 0U) | (s2_host_fog_enabled() ? 0U : 2U << 22U);
    return s2_host_submit_mt7(material, vertices.data(), static_cast<unsigned>(count), 0, 1.0f);
}
