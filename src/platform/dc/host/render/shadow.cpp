#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include "host_mt7.h"
#include "shadow_gpu.hpp"
#include <array>
#include <cmath>
#include <cstdio>
#include <cstring>
#if !defined(SHENMUE_GFX_OPENGL)
#include <d3d11.h>
#include <d3dcompiler.h>
#include <windows.h>
#include <wrl/client.h>

using Microsoft::WRL::ComPtr;
#else
#include "gl/client.hpp"
#endif
#include <vector>
namespace {
struct Batch {
    unsigned pcw, isp, width, height;
    std::size_t first;
    unsigned count;
    std::array<int, 4> clip;
};
std::vector<Batch> batches;
std::vector<S2HostMT7Vertex> vertices;
#if !defined(SHENMUE_GFX_OPENGL)
ComPtr<ID3D11VertexShader> volumeShader, fullscreenShader;
ComPtr<ID3D11PixelShader> pixelShader;
ComPtr<ID3D11InputLayout> layout;
ComPtr<ID3D11Buffer> vertexBuffer, constants;
ComPtr<ID3D11BlendState> noColour;
unsigned vertexCapacity;
#endif
float maximumDepth = 1.0f, depthScale = 0.5f;

bool Error(const char *message) {
    std::fprintf(stderr, "Native GameJam modifier volume: %s\n", message);
    return false;
}
#if !defined(SHENMUE_GFX_OPENGL)
bool Initialize(ID3D11Device *device) {
    if (volumeShader && fullscreenShader && pixelShader && constants && noColour)
        return true;
    const char source[] = R"(
cbuffer Screen : register(b0) { float2 screenSize; float depthScale; float padding; };
float4 vs_volume(float3 position:POSITION):SV_POSITION {
    const float w = rcp(position.z);
    return float4((position.x*2/screenSize.x-1)*w, (1-position.y*2/screenSize.y)*w,
        position.z*depthScale*w, w);
}
float4 vs_fullscreen(uint vertex:SV_VertexID):SV_POSITION {
    return float4(vertex==2 ? 3.0 : -1.0, vertex==1 ? 3.0 : -1.0, 0.0, 1.0);
}
float4 ps_main():SV_TARGET { return 0; }
)";
    ComPtr<ID3DBlob> volume, fullscreen, pixel, error;
    const auto compile = [&](const char *entry, const char *profile, ComPtr<ID3DBlob> &code) {
        error.Reset();
        const HRESULT result = D3DCompile(
            source, sizeof(source) - 1, "Native modifier volume", nullptr, nullptr, entry, profile, D3DCOMPILE_OPTIMIZATION_LEVEL3, 0, &code, &error);
        if (FAILED(result) && error)
            std::fwrite(error->GetBufferPointer(), 1, error->GetBufferSize(), stderr);
        return SUCCEEDED(result);
    };
    if (!compile("vs_volume", "vs_5_0", volume) || !compile("vs_fullscreen", "vs_5_0", fullscreen) || !compile("ps_main", "ps_5_0", pixel))
        return false;
    const D3D11_INPUT_ELEMENT_DESC element = {"POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0};
    if (FAILED(device->CreateVertexShader(volume->GetBufferPointer(), volume->GetBufferSize(), nullptr, &volumeShader)) ||
        FAILED(device->CreateVertexShader(fullscreen->GetBufferPointer(), fullscreen->GetBufferSize(), nullptr, &fullscreenShader)) ||
        FAILED(device->CreatePixelShader(pixel->GetBufferPointer(), pixel->GetBufferSize(), nullptr, &pixelShader)) ||
        FAILED(device->CreateInputLayout(&element, 1, volume->GetBufferPointer(), volume->GetBufferSize(), &layout)))
        return Error("shader creation failed");
    D3D11_BUFFER_DESC buffer = {};
    buffer.ByteWidth = 16;
    buffer.Usage = D3D11_USAGE_DYNAMIC;
    buffer.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
    buffer.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    if (FAILED(device->CreateBuffer(&buffer, nullptr, &constants)))
        return Error("constant buffer creation failed");
    D3D11_BLEND_DESC blend = {};
    blend.RenderTarget[0].SrcBlend = blend.RenderTarget[0].SrcBlendAlpha = D3D11_BLEND_ONE;
    blend.RenderTarget[0].DestBlend = blend.RenderTarget[0].DestBlendAlpha = D3D11_BLEND_ZERO;
    blend.RenderTarget[0].BlendOp = blend.RenderTarget[0].BlendOpAlpha = D3D11_BLEND_OP_ADD;
    if (FAILED(device->CreateBlendState(&blend, &noColour)))
        return Error("colour-mask state creation failed");
    return true;
}

bool SetDepthState(ID3D11Device *device, ID3D11DeviceContext *context, bool volume, unsigned readMask, unsigned writeMask, unsigned reference,
    D3D11_COMPARISON_FUNC comparison, D3D11_STENCIL_OP operation) {
    D3D11_DEPTH_STENCIL_DESC state = {};
    state.DepthEnable = volume;
    state.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
    state.DepthFunc = D3D11_COMPARISON_GREATER_EQUAL;
    state.StencilEnable = TRUE;
    state.StencilReadMask = static_cast<unsigned char>(readMask);
    state.StencilWriteMask = static_cast<unsigned char>(writeMask);
    state.FrontFace.StencilFunc = comparison;
    state.FrontFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
    state.FrontFace.StencilDepthFailOp = D3D11_STENCIL_OP_KEEP;
    state.FrontFace.StencilPassOp = operation;
    state.BackFace = state.FrontFace;
    ComPtr<ID3D11DepthStencilState> depth;
    if (FAILED(device->CreateDepthStencilState(&state, &depth)))
        return Error("depth/stencil state creation failed");
    context->OMSetDepthStencilState(depth.Get(), reference);
    return true;
}
bool SetRaster(ID3D11Device *device, ID3D11DeviceContext *context, unsigned culling, const int *clip) {
    D3D11_RASTERIZER_DESC state = {};
    state.FillMode = D3D11_FILL_SOLID;
    state.CullMode = culling < 2 ? D3D11_CULL_NONE : culling == 2 ? D3D11_CULL_BACK : D3D11_CULL_FRONT;
    state.DepthClipEnable = TRUE;
    state.ScissorEnable = TRUE;
    ComPtr<ID3D11RasterizerState> raster;
    if (FAILED(device->CreateRasterizerState(&state, &raster)))
        return Error("raster state creation failed");
    context->RSSetState(raster.Get());
    const D3D11_RECT rectangle = {clip[0], clip[1], clip[2] + 1, clip[3] + 1};
    context->RSSetScissorRects(1, &rectangle);
    return true;
}
bool Fullscreen(ID3D11Device *device, ID3D11DeviceContext *context, const Batch &batch, unsigned readMask, unsigned writeMask, unsigned reference,
    D3D11_COMPARISON_FUNC comparison, D3D11_STENCIL_OP operation) {
    const int clip[] = {0, 0, int(batch.width) - 1, int(batch.height) - 1};
    if (!SetDepthState(device, context, false, readMask, writeMask, reference, comparison, operation) || !SetRaster(device, context, 0, clip))
        return false;
    context->IASetInputLayout(nullptr);
    context->VSSetShader(fullscreenShader.Get(), nullptr, 0);
    context->Draw(3, 0);
    return true;
}
bool DrawBatch(ID3D11Device *device, ID3D11DeviceContext *context, const Batch &batch) {
    if (!batch.count)
        return true;
    if (batch.count > vertexCapacity) {
        vertexBuffer.Reset();
        D3D11_BUFFER_DESC buffer = {};
        buffer.ByteWidth = batch.count * sizeof(S2HostMT7Vertex);
        buffer.Usage = D3D11_USAGE_DYNAMIC;
        buffer.BindFlags = D3D11_BIND_VERTEX_BUFFER;
        buffer.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
        if (FAILED(device->CreateBuffer(&buffer, nullptr, &vertexBuffer)))
            return Error("vertex buffer creation failed");
        vertexCapacity = batch.count;
    }
    D3D11_MAPPED_SUBRESOURCE mapped = {};
    if (FAILED(context->Map(vertexBuffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped)))
        return Error("vertex buffer mapping failed");
    std::memcpy(mapped.pData, vertices.data() + batch.first, batch.count * sizeof(S2HostMT7Vertex));
    context->Unmap(vertexBuffer.Get(), 0);
    const float screen[] = {float(batch.width), float(batch.height), depthScale, 0};
    if (FAILED(context->Map(constants.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped)))
        return Error("constant buffer mapping failed");
    std::memcpy(mapped.pData, screen, sizeof(screen));
    context->Unmap(constants.Get(), 0);
    if (!SetDepthState(device, context, true, 255, S2ShadowParity, 0, D3D11_COMPARISON_ALWAYS, D3D11_STENCIL_OP_INVERT) ||
        !SetRaster(device, context, batch.isp >> 27 & 3, batch.clip.data()))
        return false;
    const unsigned stride = sizeof(S2HostMT7Vertex), offset = 0;
    ID3D11Buffer *buffer = vertexBuffer.Get();
    ID3D11Buffer *constant = constants.Get();
    context->IASetInputLayout(layout.Get());
    context->IASetVertexBuffers(0, 1, &buffer, &stride, &offset);
    context->VSSetConstantBuffers(0, 1, &constant);
    context->VSSetShader(volumeShader.Get(), nullptr, 0);
    context->Draw(batch.count, 0);
    return true;
}
#endif
} // namespace

extern "C" int s2_host_submit_modifier(
    unsigned list, unsigned pcw, unsigned isp, const S2HostMT7Vertex *input, unsigned count, unsigned width, unsigned height, const int *clip) {
    if (list != 1)
        return Error("translucent modifier geometry requires native auto-sort layers");
    const unsigned instruction = isp >> 29;
    const bool last = (pcw & 64) != 0;
    if ((!input && count) || (!count && !last) || count % 3 || count > UINT32_MAX / sizeof(*input) || !width || !height || !clip || instruction > 2 ||
        last != (instruction != 0))
        return Error("invalid modifier header or triangle batch");
    for (unsigned index = 0; index < count; ++index) {
        if (!std::isfinite(input[index].x) || !std::isfinite(input[index].y) || !std::isfinite(input[index].z) || input[index].z <= 0)
            return Error("invalid projected modifier vertex");
        if (input[index].z > maximumDepth)
            maximumDepth = input[index].z;
    }
    Batch batch = {pcw, isp, width, height, vertices.size(), count, {clip[0], clip[1], clip[2], clip[3]}};
    if (count)
        vertices.insert(vertices.end(), input, input + count);
    batches.push_back(batch);
    return 1;
}
extern "C" int s2_host_shadow_begin_frame(void *rawContext) {
#if defined(SHENMUE_GFX_OPENGL)
    return shenmue::host::gl::BeginShadows();
#else
    auto *context = static_cast<ID3D11DeviceContext *>(rawContext);
    if (!context)
        return Error("null device context");
    ComPtr<ID3D11DepthStencilView> view;
    context->OMGetRenderTargets(0, nullptr, &view);
    if (!view)
        return Error("scene has no depth/stencil view");
    D3D11_DEPTH_STENCIL_VIEW_DESC description;
    view->GetDesc(&description);
    if (description.Format != DXGI_FORMAT_D32_FLOAT_S8X24_UINT && description.Format != DXGI_FORMAT_D24_UNORM_S8_UINT)
        return Error("scene depth target has no stencil plane");
    context->ClearDepthStencilView(view.Get(), D3D11_CLEAR_STENCIL, 0, 0);
    return 1;
#endif
}
extern "C" int s2_host_shadow_accumulate(void *rawDevice, void *rawContext) {
#if defined(SHENMUE_GFX_OPENGL)
    bool open = false;
    for (const auto &batch : batches) {
        shenmue::host::gl::Modifier modifier{batch.pcw, batch.isp, batch.width, batch.height, batch.count, {}, depthScale};
        std::copy(batch.clip.begin(), batch.clip.end(), modifier.clip);
        if (!shenmue::host::gl::SubmitModifier(modifier, vertices.data() + batch.first))
            return 0;
        open = (batch.isp >> 29) == 0;
    }
    return !open || Error("modifier volume has no last triangle");
#else
    auto *device = static_cast<ID3D11Device *>(rawDevice);
    auto *context = static_cast<ID3D11DeviceContext *>(rawContext);
    if (!device || !context)
        return Error("null device or context");
    if (batches.empty())
        return 1;
    if (!Initialize(device))
        return 0;
    context->OMSetBlendState(noColour.Get(), nullptr, UINT32_MAX);
    context->PSSetShader(pixelShader.Get(), nullptr, 0);
    context->GSSetShader(nullptr, nullptr, 0);
    context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    bool open = false;
    for (const auto &batch : batches) {
        if (!DrawBatch(device, context, batch))
            return 0;
        const unsigned instruction = batch.isp >> 29;
        open = true;
        if (instruction) {
            const unsigned reference = S2ShadowParity | (instruction == 1 ? S2ShadowCoverage : 0);
            if (!Fullscreen(device, context, batch, S2ShadowParity, S2ShadowCoverage, reference, D3D11_COMPARISON_EQUAL, D3D11_STENCIL_OP_REPLACE) ||
                !Fullscreen(device, context, batch, 255, S2ShadowParity, 0, D3D11_COMPARISON_ALWAYS, D3D11_STENCIL_OP_ZERO))
                return 0;
            open = false;
        }
    }
    if (open)
        return Error("modifier volume has no last triangle");
    return 1;
#endif
}
extern "C" int s2_host_shadow_has_geometry() {
    return !batches.empty();
}
extern "C" void s2_host_shadow_end_frame() {
    batches.clear();
    vertices.clear();
    maximumDepth = 1.0f;
}
extern "C" float s2_host_shadow_maximum_depth() {
    return maximumDepth;
}
extern "C" void s2_host_shadow_depth_scale(float value) {
    depthScale = value;
}
