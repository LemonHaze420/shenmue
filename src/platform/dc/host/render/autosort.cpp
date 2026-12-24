#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include "autosort_gpu.hpp"
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <d3dcompiler.h>
#include <limits>
#include <string>
#include <wrl/client.h>

namespace native_autosort {
using Microsoft::WRL::ComPtr;
namespace {
struct Parameters {
    unsigned width, height, capacity, submission, tsp, isp, used, reserved;
};
struct Fragment {
    float rgba[4], q, depth;
    unsigned submission, triangle, tsp, isp, next, reserved;
};
static_assert(sizeof(Fragment) == 48);
static_assert(sizeof(Parameters) == 32);
ComPtr<ID3D11Device> device;
ComPtr<ID3D11PixelShader> gatherShader, resolveShader, copyDepthShader;
ComPtr<ID3D11VertexShader> resolveVertexShader;
ComPtr<ID3D11Buffer> parameters, fragments, counter, counterRead;
ComPtr<ID3D11Texture2D> heads, originalColour, originalDepth, depthMask;
ComPtr<ID3D11UnorderedAccessView> headsUav, fragmentsUav, counterUav;
ComPtr<ID3D11ShaderResourceView> headsSrv, fragmentsSrv, colourSrv, depthSrv, depthMaskSrv;
ComPtr<ID3D11RenderTargetView> originalTarget, depthMaskRtv;
ComPtr<ID3D11DepthStencilView> originalDsv;
ComPtr<ID3D11Texture2D> targetTexture, depthTexture;
ComPtr<ID3D11DepthStencilState> noDepth, copyDepth;
ComPtr<ID3D11BlendState> noBlend;
ComPtr<ID3D11RasterizerState> noCull;
Parameters state = {};
bool active, initialized;

#if defined(_WIN32)
constexpr UINT GatherUavSlot = 1;
#else
constexpr UINT GatherUavSlot = 2;
#endif
bool Error(const char *message) {
    std::fprintf(stderr, "Native GameJam auto-sort: %s\n", message);
    return false;
}
bool Compile(const std::string &source, const char *entry, const char *profile, ComPtr<ID3DBlob> &code) {
    ComPtr<ID3DBlob> errors;
#if defined(_WIN32)
    const std::string &text = source;
#else
    const std::string text = std::string("#define SHENMUE_SORT_TYPED_COUNTER 1\n#define SHENMUE_SORT_GATHER ") + (std::strcmp(entry, "ps_gather") ? "0\n" : "1\n") + source;
#endif
    const HRESULT status = D3DCompile(
        text.data(), text.size(), "Native GameJam auto-sort", nullptr, nullptr, entry, profile, D3DCOMPILE_OPTIMIZATION_LEVEL3, 0, &code, &errors);
    if (errors)
        std::fprintf(stderr, "%.*s", static_cast<int>(errors->GetBufferSize()), static_cast<const char *>(errors->GetBufferPointer()));
    return SUCCEEDED(status);
}
bool Update(ID3D11DeviceContext *context) {
    D3D11_MAPPED_SUBRESOURCE mapped = {};
    if (FAILED(context->Map(parameters.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped)))
        return Error("parameter mapping failed");
    std::memcpy(mapped.pData, &state, sizeof(state));
    context->Unmap(parameters.Get(), 0);
    ID3D11Buffer *buffer = parameters.Get();
    context->PSSetConstantBuffers(2, 1, &buffer);
    return true;
}
void Clear(ID3D11DeviceContext *context) {
    const unsigned empty[4] = {UINT32_MAX, UINT32_MAX, UINT32_MAX, UINT32_MAX};
    const unsigned zero[4] = {};
    context->ClearUnorderedAccessViewUint(headsUav.Get(), empty);
    context->ClearUnorderedAccessViewUint(counterUav.Get(), zero);
    state.used = 0;
}
bool MakeNodes(unsigned capacity) {
    if (!capacity || capacity > UINT32_MAX / sizeof(Fragment))
        return Error("fragment count exceeds D3D11 buffer range");
    fragments.Reset();
    fragmentsUav.Reset();
    fragmentsSrv.Reset();
    D3D11_BUFFER_DESC description = {};
    description.ByteWidth = capacity * sizeof(Fragment);
    description.BindFlags = D3D11_BIND_UNORDERED_ACCESS | D3D11_BIND_SHADER_RESOURCE;
    description.MiscFlags = D3D11_RESOURCE_MISC_BUFFER_STRUCTURED;
    description.StructureByteStride = sizeof(Fragment);
    if (FAILED(device->CreateBuffer(&description, nullptr, &fragments)))
        return Error("fragment allocation failed; frame is not resolved");
    D3D11_UNORDERED_ACCESS_VIEW_DESC uav = {};
    uav.ViewDimension = D3D11_UAV_DIMENSION_BUFFER;
    uav.Buffer.NumElements = capacity;
    D3D11_SHADER_RESOURCE_VIEW_DESC srv = {};
    srv.ViewDimension = D3D11_SRV_DIMENSION_BUFFER;
    srv.Buffer.NumElements = capacity;
    if (FAILED(device->CreateUnorderedAccessView(fragments.Get(), &uav, &fragmentsUav)) ||
        FAILED(device->CreateShaderResourceView(fragments.Get(), &srv, &fragmentsSrv)))
        return Error("fragment views failed");
    state.capacity = capacity;
    return true;
}
bool MakeTexture(D3D11_TEXTURE2D_DESC description, DXGI_FORMAT format, ComPtr<ID3D11Texture2D> &texture, ComPtr<ID3D11ShaderResourceView> &srv) {
    texture.Reset();
    srv.Reset();
    description.BindFlags = D3D11_BIND_SHADER_RESOURCE;
    description.CPUAccessFlags = 0;
    description.Usage = D3D11_USAGE_DEFAULT;
    description.MiscFlags = 0;
    if (FAILED(device->CreateTexture2D(&description, nullptr, &texture)))
        return false;
    D3D11_SHADER_RESOURCE_VIEW_DESC view = {};
    view.Format = format;
    view.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
    view.Texture2D.MipLevels = 1;
    return SUCCEEDED(device->CreateShaderResourceView(texture.Get(), &view, &srv));
}
bool ReadCounter(ID3D11DeviceContext *context, unsigned *values) {
    context->CopyResource(counterRead.Get(), counter.Get());
    D3D11_MAPPED_SUBRESOURCE mapped = {};
    if (FAILED(context->Map(counterRead.Get(), 0, D3D11_MAP_READ, 0, &mapped)))
        return Error("fragment counter readback failed");
    std::memcpy(values, mapped.pData, 16);
    context->Unmap(counterRead.Get(), 0);
    return true;
}
} // namespace

bool Initialize(ID3D11Device *newDevice, const char *ordinaryShader, std::size_t bytes) {
    if (device)
        return initialized && device.Get() == newDevice;
    if (!newDevice || !ordinaryShader || !bytes)
        return Error("missing native material shader");
    device = newDevice;
    static const char extension[] =
#include "autosort_shader.inc"
        ;
    std::string shader(ordinaryShader, bytes);
    shader += extension;
    ComPtr<ID3DBlob> gather, resolve, vertex, depth;
    if (!Compile(shader, "ps_gather", "ps_5_0", gather) || !Compile(shader, "ps_resolve", "ps_5_0", resolve) ||
        !Compile(shader, "vs_resolve", "vs_5_0", vertex) || !Compile(shader, "ps_copy_depth", "ps_5_0", depth) ||
        FAILED(device->CreatePixelShader(gather->GetBufferPointer(), gather->GetBufferSize(), nullptr, &gatherShader)) ||
        FAILED(device->CreatePixelShader(resolve->GetBufferPointer(), resolve->GetBufferSize(), nullptr, &resolveShader)) ||
        FAILED(device->CreateVertexShader(vertex->GetBufferPointer(), vertex->GetBufferSize(), nullptr, &resolveVertexShader)) ||
        FAILED(device->CreatePixelShader(depth->GetBufferPointer(), depth->GetBufferSize(), nullptr, &copyDepthShader))) {
        device.Reset();
        return Error("auto-sort shader creation failed");
    }
    D3D11_BUFFER_DESC buffer = {};
    buffer.ByteWidth = sizeof(Parameters);
    buffer.Usage = D3D11_USAGE_DYNAMIC;
    buffer.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
    buffer.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    if (FAILED(device->CreateBuffer(&buffer, nullptr, &parameters)))
        return false;
    buffer = {};
    buffer.ByteWidth = 16;
    buffer.BindFlags = D3D11_BIND_UNORDERED_ACCESS;
    buffer.MiscFlags = D3D11_RESOURCE_MISC_BUFFER_ALLOW_RAW_VIEWS;
    if (FAILED(device->CreateBuffer(&buffer, nullptr, &counter)))
        return false;
    D3D11_UNORDERED_ACCESS_VIEW_DESC counterView = {};
#if defined(_WIN32)
    counterView.Format = DXGI_FORMAT_R32_TYPELESS;
    counterView.Buffer.Flags = D3D11_BUFFER_UAV_FLAG_RAW;
#else
    counterView.Format = DXGI_FORMAT_R32_UINT;
#endif
    counterView.ViewDimension = D3D11_UAV_DIMENSION_BUFFER;
    counterView.Buffer.NumElements = 4;
    if (FAILED(device->CreateUnorderedAccessView(counter.Get(), &counterView, &counterUav)))
        return false;
    buffer.BindFlags = buffer.MiscFlags = 0;
    buffer.Usage = D3D11_USAGE_STAGING;
    buffer.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
    if (FAILED(device->CreateBuffer(&buffer, nullptr, &counterRead)))
        return false;
    D3D11_DEPTH_STENCIL_DESC ds = {};
    ds.DepthFunc = D3D11_COMPARISON_ALWAYS;
    if (FAILED(device->CreateDepthStencilState(&ds, &noDepth)))
        return false;
    ds.DepthEnable = TRUE;
    ds.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
    if (FAILED(device->CreateDepthStencilState(&ds, &copyDepth)))
        return false;
    D3D11_BLEND_DESC blend = {};
    blend.RenderTarget[0].RenderTargetWriteMask = 15;
    blend.RenderTarget[0].SrcBlend = blend.RenderTarget[0].SrcBlendAlpha = D3D11_BLEND_ONE;
    blend.RenderTarget[0].DestBlend = blend.RenderTarget[0].DestBlendAlpha = D3D11_BLEND_ZERO;
    blend.RenderTarget[0].BlendOp = blend.RenderTarget[0].BlendOpAlpha = D3D11_BLEND_OP_ADD;
    if (FAILED(device->CreateBlendState(&blend, &noBlend)))
        return false;
    D3D11_RASTERIZER_DESC raster = {};
    raster.FillMode = D3D11_FILL_SOLID;
    raster.CullMode = D3D11_CULL_NONE;
    raster.DepthClipEnable = TRUE;
    initialized = SUCCEEDED(device->CreateRasterizerState(&raster, &noCull));
    return initialized;
}

bool Begin(ID3D11DeviceContext *context, unsigned width, unsigned height, unsigned initialCapacity) {
    if (active || !device || !context || !width || !height || width > UINT32_MAX / height)
        return Error("invalid auto-sort pass");
    originalTarget.Reset();
    originalDsv.Reset();
    targetTexture.Reset();
    depthTexture.Reset();
    context->OMGetRenderTargets(1, &originalTarget, &originalDsv);
    if (!originalTarget || !originalDsv)
        return Error("auto-sort requires opaque colour and depth/stencil");
    ComPtr<ID3D11Resource> resource;
    originalTarget->GetResource(&resource);
    if (FAILED(resource.As(&targetTexture)))
        return false;
    originalDsv->GetResource(&resource);
    if (FAILED(resource.As(&depthTexture)))
        return false;
    D3D11_TEXTURE2D_DESC colourDescription, depthDescription;
    targetTexture->GetDesc(&colourDescription);
    depthTexture->GetDesc(&depthDescription);
    if (colourDescription.Width != width || colourDescription.Height != height || colourDescription.SampleDesc.Count != 1 ||
        depthDescription.SampleDesc.Count != 1 || depthDescription.Width != width || depthDescription.Height != height ||
        depthDescription.Format != DXGI_FORMAT_R32G8X24_TYPELESS)
        return Error("auto-sort requires the current single-sample native D32S8 targets");
    if (state.width != width || state.height != height || !heads) {
        heads.Reset();
        headsSrv.Reset();
        headsUav.Reset();
        depthMask.Reset();
        depthMaskSrv.Reset();
        depthMaskRtv.Reset();
        D3D11_TEXTURE2D_DESC description = {};
        description.Width = width;
        description.Height = height;
        description.MipLevels = description.ArraySize = description.SampleDesc.Count = 1;
        description.Format = DXGI_FORMAT_R32_UINT;
        description.BindFlags = D3D11_BIND_UNORDERED_ACCESS | D3D11_BIND_SHADER_RESOURCE;
        if (FAILED(device->CreateTexture2D(&description, nullptr, &heads)) || FAILED(device->CreateUnorderedAccessView(heads.Get(), nullptr, &headsUav)) ||
            FAILED(device->CreateShaderResourceView(heads.Get(), nullptr, &headsSrv)))
            return Error("pixel head allocation failed");
        description.Format = DXGI_FORMAT_R32G32_FLOAT;
        description.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;
        if (FAILED(device->CreateTexture2D(&description, nullptr, &depthMask)) ||
            FAILED(device->CreateRenderTargetView(depthMask.Get(), nullptr, &depthMaskRtv)) ||
            FAILED(device->CreateShaderResourceView(depthMask.Get(), nullptr, &depthMaskSrv)))
            return Error("depth-write mask allocation failed");
        D3D11_RENDER_TARGET_VIEW_DESC view;
        originalTarget->GetDesc(&view);
        if (!MakeTexture(colourDescription, view.Format, originalColour, colourSrv) ||
            !MakeTexture(depthDescription, DXGI_FORMAT_R32_FLOAT_X8X24_TYPELESS, originalDepth, depthSrv))
            return Error("opaque snapshot allocation failed");
    }
    state.width = width;
    state.height = height;
    if (!initialCapacity)
        initialCapacity = (std::min)(width * height, UINT32_MAX / 2U) * 2U;
    if (initialCapacity > state.capacity && !MakeNodes(initialCapacity))
        return false;
    context->OMSetRenderTargets(0, nullptr, nullptr);
    context->CopyResource(originalColour.Get(), targetTexture.Get());
    context->CopyResource(originalDepth.Get(), depthTexture.Get());
    ID3D11RenderTargetView *target = originalTarget.Get();
    context->OMSetRenderTargets(1, &target, originalDsv.Get());
    Clear(context);
    active = true;
    return true;
}

bool BindGather(ID3D11DeviceContext *context, unsigned submission, unsigned tsp, unsigned isp) {
    if (!active)
        return Error("gather outside a native auto-sort pass");
    state.submission = submission;
    state.tsp = tsp;
    state.isp = isp;
    if (!Update(context))
        return false;
    ID3D11UnorderedAccessView *views[] = {headsUav.Get(), fragmentsUav.Get(), counterUav.Get()};
    ID3D11RenderTargetView *target = originalTarget.Get();
    context->OMSetRenderTargetsAndUnorderedAccessViews(1, &target, originalDsv.Get(), GatherUavSlot, 3, views, nullptr);
    context->PSSetShader(gatherShader.Get(), nullptr, 0);
    return true;
}
void UnbindGather(ID3D11DeviceContext *context) {
    ID3D11UnorderedAccessView *empty[3] = {};
    context->OMSetRenderTargetsAndUnorderedAccessViews(D3D11_KEEP_RENDER_TARGETS_AND_DEPTH_STENCIL, nullptr, nullptr, GatherUavSlot, 3, empty, nullptr);
}
Completion FinishGather(ID3D11DeviceContext *context) {
    UnbindGather(context);
    unsigned values[4];
    if (!active || !ReadCounter(context, values))
        return Completion::Failed;
    if (values[2]) {
        Error("invalid native fragment; frame is not resolved");
        return Completion::Failed;
    }
    if (values[1] || values[0] > state.capacity) {
        const std::uint64_t wanted = std::uint64_t(values[0]) + values[0] / 4U + 32U;
        if (wanted > UINT32_MAX || !MakeNodes(static_cast<unsigned>(wanted)))
            return Completion::Failed;
        Clear(context);
        return Completion::Retry;
    }
    state.used = values[0];
    return Completion::Ready;
}
bool Resolve(ID3D11DeviceContext *context) {
    if (!active || !Update(context))
        return false;
    if (!state.used)
        return true;
    const float clear[4] = {};
    context->ClearRenderTargetView(depthMaskRtv.Get(), clear);
    ID3D11RenderTargetView *targets[] = {originalTarget.Get(), depthMaskRtv.Get()};
    ID3D11UnorderedAccessView *status = counterUav.Get();
    context->OMSetRenderTargetsAndUnorderedAccessViews(2, targets, nullptr, 2, 1, &status, nullptr);
    context->OMSetDepthStencilState(noDepth.Get(), 0);
    context->OMSetBlendState(noBlend.Get(), nullptr, UINT32_MAX);
    const D3D11_VIEWPORT viewport = {0, 0, static_cast<float>(state.width), static_cast<float>(state.height), 0, 1};
    context->RSSetViewports(1, &viewport);
    context->RSSetState(noCull.Get());
    context->IASetInputLayout(nullptr);
    context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    context->GSSetShader(nullptr, nullptr, 0);
    context->VSSetShader(resolveVertexShader.Get(), nullptr, 0);
    context->PSSetShader(resolveShader.Get(), nullptr, 0);
    ID3D11ShaderResourceView *inputs[] = {colourSrv.Get(), depthSrv.Get(), headsSrv.Get(), fragmentsSrv.Get()};
    context->PSSetShaderResources(1, 4, inputs);
    context->Draw(3, 0);
    UnbindGather(context);
    ID3D11ShaderResourceView *empty[6] = {};
    context->PSSetShaderResources(0, 6, empty);
    unsigned values[4];
    if (!ReadCounter(context, values) || values[2])
        return Error("unsupported or invalid native accumulation state; do not "
                     "present this frame");
    context->OMSetRenderTargets(0, nullptr, originalDsv.Get());
    context->OMSetDepthStencilState(copyDepth.Get(), 0);
    context->PSSetShader(copyDepthShader.Get(), nullptr, 0);
    ID3D11ShaderResourceView *mask = depthMaskSrv.Get();
    context->PSSetShaderResources(5, 1, &mask);
    context->Draw(3, 0);
    context->PSSetShaderResources(0, 6, empty);
    ID3D11RenderTargetView *target = originalTarget.Get();
    context->OMSetRenderTargets(1, &target, originalDsv.Get());
    return true;
}
void End() {
    active = false;
    originalTarget.Reset();
    originalDsv.Reset();
    targetTexture.Reset();
    depthTexture.Reset();
}
ID3D11PixelShader *GatherShader() {
    return gatherShader.Get();
}
unsigned Capacity() {
    return state.capacity;
}
unsigned Used() {
    return state.used;
}
} // namespace native_autosort
