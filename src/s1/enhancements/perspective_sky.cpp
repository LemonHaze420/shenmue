#include "s1/enhancements/perspective_sky.hpp"
#include "s1/task/scrl.hpp"
#include "s1/task/came.hpp"
#include "s1/d3t/renderer.hpp"
#include "s1/d3t/d3t_buffer.hpp"
#include "s1/d3t/d3t_texture.hpp"
#include "s1/d3t/model.hpp"
#include "s1/legacy_renderer.hpp"
#include "common/matrix_stack.hpp"
#include <d3d11.h>
#include <d3dcompiler.h>
#include <wrl/client.h>
#include <cmath>
#include <cstdio>
#include <cstring>

namespace shenmue::s1 {
namespace {
using Microsoft::WRL::ComPtr;

struct SkyPipeline {
    ComPtr<ID3D11Device> device;
    ComPtr<ID3D11VertexShader> vertex;
    ComPtr<ID3D11PixelShader> pixel;
    ComPtr<ID3D11Buffer> constants;
    ComPtr<ID3D11BlendState> blend;
    ComPtr<ID3D11DepthStencilState> depth;
    ComPtr<ID3D11RasterizerState> rasterizer;
    ComPtr<ID3D11SamplerState> sampler;
};
SkyPipeline sky;

constexpr char source[] = R"(
cbuffer NativeSky : register(b0) {
    row_major float4x4 clipFromWorld;
    float4 scroll, bands, options;
    float4 cloud[4];
    float4 shownUpper, incomingUpper;
};
Texture2D shownLowerTexture : register(t0);
Texture2D shownUpperTexture : register(t1);
Texture2D incomingLowerTexture : register(t2);
Texture2D incomingUpperTexture : register(t3);
SamplerState nativeSampler : register(s0);
struct Output { float4 position : SV_Position; float3 direction : TEXCOORD; };
Output VS(uint id : SV_VertexID) {
    uint corners[6] = {0, 1, 2, 2, 1, 3};
    uint corner = corners[id % 6], cell = id / 6;
    float yaw = ((cell % 32 + (corner & 1)) / 32.0) * 6.28318530718;
    float pitch = ((cell / 32 + (corner >> 1)) / 16.0 - .5) * 3.14159265359;
    Output output;
    output.direction = float3(sin(yaw) * cos(pitch), sin(pitch), cos(yaw) * cos(pitch));
    output.position = mul(clipFromWorld, float4(output.direction * options.w, 1));
    return output;
}
float4 Over(float4 front, float4 back) {
    return float4(front.rgb * front.a + back.rgb * (1 - front.a), front.a + back.a * (1 - front.a));
}
float4 PS(Output input) : SV_Target {
    float3 direction = normalize(input.direction);
    float yaw = dot(direction.xz, direction.xz) > 1e-12 ? atan2(direction.x, direction.z) : 0;
    float2 yawGradient = float2(ddx(yaw), ddy(yaw));
    yawGradient -= round(yawGradient / 6.28318530718) * 6.28318530718;
    float u = frac((320 - yaw * scroll.x + scroll.y) / 960);
    float elevation = asin(clamp(direction.y, -1, 1)) * scroll.z + scroll.w;
    const float period = 65536.0 * ((1048591.0 / 8523.0) * .00045775712);
    elevation -= floor((elevation + period * .5) / period) * period;
    float y = 240 - elevation;
    float2 dx = float2(-yawGradient.x * scroll.x / 960, ddx(y));
    float2 dy = float2(-yawGradient.y * scroll.x / 960, ddy(y));
    float4 shown = 0, incoming = 0;
    if (y >= -180 && y <= 300) {
        float2 uv = float2(u, lerp(.99000001, 0, (y + 180) / 480));
        shown = shownLowerTexture.SampleGrad(nativeSampler, uv, dx * float2(1, -.99000001 / 480), dy * float2(1, -.99000001 / 480));
        shown.a *= bands.x;
        if (options.z != 0) {
            incoming = incomingLowerTexture.SampleGrad(nativeSampler, uv, dx * float2(1, -.99000001 / 480), dy * float2(1, -.99000001 / 480));
            incoming.a *= bands.y;
        }
    } else if (y >= -1435.5 && y < -180) {
        float2 uv = float2(u, ((y + 1435.5) / 1255.5) * 9);
        shown = options.x != 0 ? shownUpperTexture.SampleGrad(nativeSampler, uv, dx * float2(1, 9 / 1255.5), dy * float2(1, 9 / 1255.5)) : shownUpper;
        shown.a *= bands.x;
        if (options.z != 0) {
            incoming = options.y != 0 ?
                incomingUpperTexture.SampleGrad(nativeSampler, uv, dx * float2(1, 9 / 1255.5), dy * float2(1, 9 / 1255.5)) : incomingUpper;
            incoming.a *= bands.y;
        }
    }
    float4 result = Over(incoming, Over(shown, 0));
    float v = (y + 1435.5) / (bands.z + 1435.5);
    if (bands.w != 0 && v >= 0 && v <= 1) {
        float4 fog = u + v <= 1 ? cloud[0] + u * (cloud[1] - cloud[0]) + v * (cloud[2] - cloud[0]) :
            cloud[3] + (1 - u) * (cloud[2] - cloud[3]) + (1 - v) * (cloud[1] - cloud[3]);
        result = Over(fog, result);
    }
    if (result.a <= 0) discard;
    return result;
}
)";

bool Compile(const char *entry, const char *profile, ComPtr<ID3DBlob> &code) {
    ComPtr<ID3DBlob> errors;
    const HRESULT status =
        D3DCompile(source, sizeof(source) - 1, "s1_perspective_sky", nullptr, nullptr, entry, profile, D3DCOMPILE_OPTIMIZATION_LEVEL3, 0, &code, &errors);
    if (FAILED(status))
        std::fprintf(stderr, "S1 perspective sky shader failed 0x%08lx\n", static_cast<unsigned long>(status));
    return SUCCEEDED(status);
}

bool Initialize(ID3D11Device *device) {
    if (sky.device.Get() == device && sky.vertex)
        return true;
    sky = {};
    SkyPipeline result;
    result.device = device;
    ComPtr<ID3DBlob> vertex, pixel;
    if (!Compile("VS", "vs_5_0", vertex) || !Compile("PS", "ps_5_0", pixel))
        return false;
    if (FAILED(device->CreateVertexShader(vertex->GetBufferPointer(), vertex->GetBufferSize(), nullptr, &result.vertex)) ||
        FAILED(device->CreatePixelShader(pixel->GetBufferPointer(), pixel->GetBufferSize(), nullptr, &result.pixel)))
        return false;
    const D3D11_BUFFER_DESC buffer{.ByteWidth = sizeof(PerspectiveSkyConstants), .Usage = D3D11_USAGE_DEFAULT, .BindFlags = D3D11_BIND_CONSTANT_BUFFER};
    if (FAILED(device->CreateBuffer(&buffer, nullptr, &result.constants)))
        return false;
    D3D11_BLEND_DESC blend{};
    blend.RenderTarget[0] = {.BlendEnable = TRUE,
        .SrcBlend = D3D11_BLEND_ONE,
        .DestBlend = D3D11_BLEND_INV_SRC_ALPHA,
        .BlendOp = D3D11_BLEND_OP_ADD,
        .SrcBlendAlpha = D3D11_BLEND_ONE,
        .DestBlendAlpha = D3D11_BLEND_INV_SRC_ALPHA,
        .BlendOpAlpha = D3D11_BLEND_OP_ADD,
        .RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL};
    const D3D11_DEPTH_STENCIL_DESC depth{.DepthEnable = TRUE, .DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL, .DepthFunc = D3D11_COMPARISON_GREATER_EQUAL};
    const D3D11_RASTERIZER_DESC rasterizer{.FillMode = D3D11_FILL_SOLID, .CullMode = D3D11_CULL_NONE, .DepthClipEnable = TRUE};
    const D3D11_SAMPLER_DESC sampler{.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR,
        .AddressU = D3D11_TEXTURE_ADDRESS_WRAP,
        .AddressV = D3D11_TEXTURE_ADDRESS_WRAP,
        .AddressW = D3D11_TEXTURE_ADDRESS_WRAP,
        .MaxLOD = D3D11_FLOAT32_MAX};
    if (FAILED(device->CreateBlendState(&blend, &result.blend)) || FAILED(device->CreateDepthStencilState(&depth, &result.depth)) ||
        FAILED(device->CreateRasterizerState(&rasterizer, &result.rasterizer)) || FAILED(device->CreateSamplerState(&sampler, &result.sampler)))
        return false;
    sky = std::move(result);
    return true;
}

struct SavedPipeline {
    ID3D11DeviceContext *context;
    ComPtr<ID3D11VertexShader> vertex;
    ComPtr<ID3D11PixelShader> pixel;
    ComPtr<ID3D11GeometryShader> geometry;
    ComPtr<ID3D11InputLayout> layout;
    std::array<ComPtr<ID3D11Buffer>, 32> vertices;
    std::array<UINT, 32> strides{}, offsets{};
    ComPtr<ID3D11Buffer> vertexConstant, objectConstant, pixelConstant;
    std::array<ComPtr<ID3D11ShaderResourceView>, 4> textures;
    ComPtr<ID3D11SamplerState> sampler;
    ComPtr<ID3D11BlendState> blend;
    ComPtr<ID3D11DepthStencilState> depth;
    ComPtr<ID3D11RasterizerState> rasterizer;
    D3D11_PRIMITIVE_TOPOLOGY topology{};
    std::array<D3D11_VIEWPORT, 16> viewports{};
    UINT viewportCount{16}, stencil{}, mask{};
    FLOAT factors[4]{};

    explicit SavedPipeline(ID3D11DeviceContext *native) : context(native) {
        context->VSGetShader(&vertex, nullptr, nullptr);
        context->PSGetShader(&pixel, nullptr, nullptr);
        context->GSGetShader(&geometry, nullptr, nullptr);
        context->IAGetInputLayout(&layout);
        context->IAGetPrimitiveTopology(&topology);
        std::array<ID3D11Buffer *, 32> buffers{};
        context->IAGetVertexBuffers(0, 32, buffers.data(), strides.data(), offsets.data());
        for (unsigned slot = 0; slot < 32; ++slot)
            vertices[slot].Attach(buffers[slot]);
        context->VSGetConstantBuffers(0, 1, &vertexConstant);
        context->VSGetConstantBuffers(1, 1, &objectConstant);
        context->PSGetConstantBuffers(0, 1, &pixelConstant);
        std::array<ID3D11ShaderResourceView *, 4> resources{};
        context->PSGetShaderResources(0, 4, resources.data());
        for (unsigned slot = 0; slot < 4; ++slot)
            textures[slot].Attach(resources[slot]);
        context->PSGetSamplers(0, 1, &sampler);
        context->OMGetBlendState(&blend, factors, &mask);
        context->OMGetDepthStencilState(&depth, &stencil);
        context->RSGetState(&rasterizer);
        context->RSGetViewports(&viewportCount, viewports.data());
    }
    ~SavedPipeline() {
        context->VSSetShader(vertex.Get(), nullptr, 0);
        context->PSSetShader(pixel.Get(), nullptr, 0);
        context->IASetInputLayout(layout.Get());
        context->IASetPrimitiveTopology(topology);
        std::array<ID3D11Buffer *, 32> buffers{};
        for (unsigned slot = 0; slot < 32; ++slot)
            buffers[slot] = vertices[slot].Get();
        context->IASetVertexBuffers(0, 32, buffers.data(), strides.data(), offsets.data());
        ID3D11Buffer *constant = vertexConstant.Get();
        context->VSSetConstantBuffers(0, 1, &constant);
        constant = objectConstant.Get();
        context->VSSetConstantBuffers(1, 1, &constant);
        constant = pixelConstant.Get();
        context->PSSetConstantBuffers(0, 1, &constant);
        std::array<ID3D11ShaderResourceView *, 4> resources{};
        for (unsigned slot = 0; slot < 4; ++slot)
            resources[slot] = textures[slot].Get();
        context->PSSetShaderResources(0, 4, resources.data());
        ID3D11SamplerState *sample = sampler.Get();
        context->PSSetSamplers(0, 1, &sample);
        context->OMSetBlendState(blend.Get(), factors, mask);
        context->OMSetDepthStencilState(depth.Get(), stencil);
        context->RSSetState(rasterizer.Get());
        context->RSSetViewports(viewportCount, viewports.data());
    }
};

std::array<float, 4> Colour(std::uint32_t argb) {
    return {static_cast<float>((argb >> 16) & 255) / 255, static_cast<float>((argb >> 8) & 255) / 255, static_cast<float>(argb & 255) / 255,
        static_cast<float>(argb >> 24) / 255};
}

ID3D11ShaderResourceView *Texture(std::int32_t surface) {
    const SurfaceRecord *const record = GetPVRSurfaceRecord(surface);
    D3TTextureBackendView texture{};
    return record && GetTexture2DBackendView(ResolveStripTextureHandle(record->secondary.extraParam), &texture) ?
        static_cast<ID3D11ShaderResourceView *>(texture.shaderResourceView) :
        nullptr;
}
} // namespace

bool ReadPerspectiveSkyCamera(SkyMatrix &projection, SkyMatrix &view) {
    using namespace matrix_stack;
    const auto read = [](MatrixStackType type, SkyMatrix &output) {
        const std::uint16_t index = static_cast<std::uint16_t>(type);
        const Matrix4x4 &matrix = g_CurrentMatrixStackIdx == index ? workTransformMatrix : *g_matrixStack.entries[index - 1].stack;
        for (unsigned row = 0; row < 4; ++row)
            for (unsigned column = 0; column < 4; ++column)
                output[row * 4 + column] = matrix.rows[column][row];
    };
    read(MatrixStackType::Transparent, projection);
    read(MatrixStackType::PostRender, view);
    return projection[0] != 0 && projection[5] != 0;
}

bool DrawPerspectiveSky(const SkyMatrix &projection, const SkyMatrix &view) {
    if (!DX11::g_ppD3DDeviceContext)
        return false;
    D3TDeviceContext *const wrapper = DX11::g_ppD3DDeviceContext;
    ID3D11DeviceContext *const context = static_cast<ID3D11DeviceContext *>(wrapper->deviceContext);
    if (!context)
        return false;
    ComPtr<ID3D11Device> device;
    context->GetDevice(&device);
    if (!device || !Initialize(device.Get()))
        return false;
    const SkyTextureRecord &shown = g_skyTextures[0], &incoming = g_skyTextures[1];
    std::array<ID3D11ShaderResourceView *, 4> textures{Texture(shown.surface), shown.hasUpper ? Texture(shown.upperSurface) : nullptr,
        g_skyMode ? Texture(incoming.surface) : nullptr, g_skyMode && incoming.hasUpper ? Texture(incoming.upperSurface) : nullptr};
    if (!textures[0] || (shown.hasUpper && !textures[1]) || (g_skyMode && (!textures[2] || (incoming.hasUpper && !textures[3]))))
        return false;
    DX11_ResetMappedResources(wrapper);
    DX11_UnmapAndSyncShaderBindings(wrapper);
    DX11_SetupShadersForDXAndSetViewports(wrapper);
    constexpr float angleUnits = 65536 / 6.28318530718f;
    PerspectiveSkyConstants constants{};
    SkyMatrix rotation = view;
    rotation[3] = rotation[7] = rotation[11] = 0;
    for (unsigned row = 0; row < 4; ++row)
        for (unsigned column = 0; column < 4; ++column)
            for (unsigned index = 0; index < 4; ++index)
                constants.clipFromWorld[row * 4 + column] += projection[row * 4 + index] * rotation[index * 4 + column];
    constants.scroll = {kSkyYawToPixels * angleUnits, g_spriteHorizontalOffset * kSkyYawToPixels, kSkyVerticalPixels * angleUnits,
        static_cast<std::int16_t>(g_spriteVerticalOffset) * kSkyVerticalPixels};
    const float verticalScale = kSkyVerticalProjection / static_cast<float>(computedCameraPitch);
    const float cloudBottom = std::fmax(300.0f, (620 - 240) / verticalScale + 240 - g_skyScrollY);
    std::array<std::uint32_t, 4> cloud{};
    std::memcpy(cloud.data(), g_cloudXY, sizeof(cloud));
    constants.bands = {static_cast<std::uint8_t>(static_cast<std::int32_t>(shown.alpha)) / 255.0f,
        static_cast<std::uint8_t>(static_cast<std::int32_t>(incoming.alpha)) / 255.0f, cloudBottom, (cloud[0] >> 24) || (cloud[2] >> 24) ? 1.0f : 0.0f};
    float farPlane = 2200;
    const float depth0 = projection[10] != 0 ? std::fabs(projection[11] / projection[10]) : 0;
    const float depth1 = projection[10] != projection[14] ? std::fabs((projection[15] - projection[11]) / (projection[10] - projection[14])) : 0;
    if (std::isfinite(depth0) && std::isfinite(depth1) && std::fmax(depth0, depth1) > 1)
        farPlane = std::fmax(depth0, depth1);
    constants.options = {shown.hasUpper ? 1.0f : 0.0f, incoming.hasUpper ? 1.0f : 0.0f, g_skyMode ? 1.0f : 0.0f, farPlane * .25f};
    for (unsigned corner = 0; corner < 4; ++corner)
        constants.cloud[corner] = Colour(cloud[corner]);
    constants.shownUpper = Colour(shown.upperColour | 0xff000000U);
    constants.incomingUpper = Colour(incoming.upperColour | 0xff000000U);
    SavedPipeline previous(context);
    if (!previous.viewportCount || previous.geometry)
        return false;
    context->UpdateSubresource(sky.constants.Get(), 0, nullptr, &constants, 0, 0);
    context->VSSetShader(sky.vertex.Get(), nullptr, 0);
    context->PSSetShader(sky.pixel.Get(), nullptr, 0);
    context->IASetInputLayout(nullptr);
    context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    const std::array<ID3D11Buffer *, 32> buffers{};
    const std::array<UINT, 32> zeros{};
    context->IASetVertexBuffers(0, 32, buffers.data(), zeros.data(), zeros.data());
    ID3D11Buffer *buffer = sky.constants.Get();
    context->VSSetConstantBuffers(0, 1, &buffer);
    ID3D11Buffer *object = nullptr;
    context->VSSetConstantBuffers(1, 1, &object);
    context->PSSetConstantBuffers(0, 1, &buffer);
    context->PSSetShaderResources(0, 4, textures.data());
    ID3D11SamplerState *sampler = sky.sampler.Get();
    context->PSSetSamplers(0, 1, &sampler);
    context->OMSetBlendState(sky.blend.Get(), nullptr, ~0U);
    context->OMSetDepthStencilState(sky.depth.Get(), 0);
    context->RSSetState(sky.rasterizer.Get());
    D3D11_VIEWPORT viewport = previous.viewports[0];
    viewport.MinDepth = viewport.MaxDepth = .0000001f;
    context->RSSetViewports(1, &viewport);
    context->Draw(kPerspectiveSkyColumns * kPerspectiveSkyRows * 6, 0);
    for (const std::uint32_t setting : {1U, 0U, 4U, 3U}) {
        SetAlphaFlags(0, setting, static_cast<std::uint32_t>(g_alphaRenderDefaults[0].values[setting]));
        g_currentAlphaRenderFlags[0].values[setting] = g_alphaRenderDefaults[0].values[setting];
    }
    return true;
}

void ReleasePerspectiveSky() {
    sky = {};
}
} // namespace shenmue::s1
