#pragma once
#ifndef NOMINMAX
#define NOMINMAX
#endif

#include <vkd3d_windows.h>
#include <vkd3d_dxgiformat.h>
#include <array>
#include <atomic>
#include <functional>
#include <vector>
#include <memory>
#include <utility>

enum D3D11_COMPARISON_FUNC {
    D3D11_COMPARISON_NEVER = 1,
    D3D11_COMPARISON_LESS,
    D3D11_COMPARISON_EQUAL,
    D3D11_COMPARISON_LESS_EQUAL,
    D3D11_COMPARISON_GREATER,
    D3D11_COMPARISON_NOT_EQUAL,
    D3D11_COMPARISON_GREATER_EQUAL,
    D3D11_COMPARISON_ALWAYS
};
enum D3D11_STENCIL_OP {
    D3D11_STENCIL_OP_KEEP = 1,
    D3D11_STENCIL_OP_ZERO,
    D3D11_STENCIL_OP_REPLACE,
    D3D11_STENCIL_OP_INCR_SAT,
    D3D11_STENCIL_OP_DECR_SAT,
    D3D11_STENCIL_OP_INVERT,
    D3D11_STENCIL_OP_INCR,
    D3D11_STENCIL_OP_DECR
};
enum D3D11_BLEND {
    D3D11_BLEND_ZERO = 1,
    D3D11_BLEND_ONE,
    D3D11_BLEND_SRC_COLOR,
    D3D11_BLEND_INV_SRC_COLOR,
    D3D11_BLEND_SRC_ALPHA,
    D3D11_BLEND_INV_SRC_ALPHA,
    D3D11_BLEND_DEST_ALPHA,
    D3D11_BLEND_INV_DEST_ALPHA,
    D3D11_BLEND_DEST_COLOR,
    D3D11_BLEND_INV_DEST_COLOR,
    D3D11_BLEND_SRC_ALPHA_SAT,
    D3D11_BLEND_BLEND_FACTOR = 14,
    D3D11_BLEND_INV_BLEND_FACTOR,
    D3D11_BLEND_SRC1_COLOR,
    D3D11_BLEND_INV_SRC1_COLOR,
    D3D11_BLEND_SRC1_ALPHA,
    D3D11_BLEND_INV_SRC1_ALPHA
};
enum D3D11_BLEND_OP { D3D11_BLEND_OP_ADD = 1, D3D11_BLEND_OP_SUBTRACT, D3D11_BLEND_OP_REV_SUBTRACT, D3D11_BLEND_OP_MIN, D3D11_BLEND_OP_MAX };
enum D3D11_FILTER : UINT { D3D11_FILTER_MIN_MAG_MIP_LINEAR = 21, D3D11_FILTER_ANISOTROPIC = 85 };
enum D3D11_DEPTH_WRITE_MASK { D3D11_DEPTH_WRITE_MASK_ZERO, D3D11_DEPTH_WRITE_MASK_ALL };
enum D3D11_MAP { D3D11_MAP_READ = 1, D3D11_MAP_WRITE_DISCARD = 4, D3D11_MAP_WRITE_NO_OVERWRITE };
enum D3D11_PRIMITIVE_TOPOLOGY { D3D11_PRIMITIVE_TOPOLOGY_LINELIST = 2, D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST = 4, D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP };
enum : UINT {
    D3D11_CULL_NONE = 1,
    D3D11_CULL_FRONT,
    D3D11_CULL_BACK,
    D3D11_FILL_WIREFRAME = 2,
    D3D11_FILL_SOLID,
    D3D11_TEXTURE_ADDRESS_WRAP = 1,
    D3D11_TEXTURE_ADDRESS_MIRROR,
    D3D11_TEXTURE_ADDRESS_CLAMP,
    D3D11_CLEAR_DEPTH = 1,
    D3D11_CLEAR_STENCIL = 2,
    D3D11_BIND_VERTEX_BUFFER = 1,
    D3D11_BIND_INDEX_BUFFER = 2,
    D3D11_BIND_CONSTANT_BUFFER = 4,
    D3D11_BIND_SHADER_RESOURCE = 8,
    D3D11_BIND_RENDER_TARGET = 32,
    D3D11_BIND_DEPTH_STENCIL = 64,
    D3D11_BIND_UNORDERED_ACCESS = 128,
    D3D11_CPU_ACCESS_READ = 0x20000,
    D3D11_CPU_ACCESS_WRITE = 0x10000,
    D3D11_USAGE_DEFAULT = 0,
    D3D11_USAGE_DYNAMIC = 2,
    D3D11_USAGE_STAGING,
    D3D11_RESOURCE_MISC_GENERATE_MIPS = 1,
    D3D11_RESOURCE_MISC_TEXTURECUBE = 4,
    D3D11_RESOURCE_MISC_RESOURCE_CLAMP = 128,
    D3D11_RESOURCE_MISC_BUFFER_STRUCTURED = 512,
    D3D11_INPUT_PER_VERTEX_DATA = 0,
    D3D11_INPUT_PER_INSTANCE_DATA,
    D3D11_QUERY_OCCLUSION = 1,
    D3D11_UAV_DIMENSION_BUFFER = 1,
    D3D11_UAV_DIMENSION_TEXTURE2D = 4,
    D3D11_UAV_DIMENSION_TEXTURE2DARRAY,
    D3D11_DSV_DIMENSION_TEXTURE2D = 3,
    D3D11_DSV_DIMENSION_TEXTURE2DMS = 5,
    D3D11_RTV_DIMENSION_TEXTURE2D = 4,
    D3D11_RTV_DIMENSION_TEXTURE2DARRAY,
    D3D11_RTV_DIMENSION_TEXTURE2DMS,
    D3D11_SRV_DIMENSION_TEXTURE2D = 4,
    D3D11_SRV_DIMENSION_TEXTURE2DARRAY,
    D3D11_SRV_DIMENSION_TEXTURE2DMS,
    D3D11_SRV_DIMENSION_TEXTURECUBE = 9,
    D3D11_SRV_DIMENSION_TEXTURECUBEARRAY
};
struct D3D11_VIEWPORT {
    float TopLeftX, TopLeftY, Width, Height, MinDepth, MaxDepth;
};
struct D3D11_RECT {
    int left, top, right, bottom;
};
struct D3D11_BUFFER_DESC {
    UINT ByteWidth, Usage, BindFlags, CPUAccessFlags, MiscFlags, StructureByteStride;
};
struct D3D11_TEXTURE2D_DESC {
    UINT Width, Height, MipLevels, ArraySize;
    DXGI_FORMAT Format;
    struct {
        UINT Count, Quality;
    } SampleDesc;
    UINT Usage, BindFlags, CPUAccessFlags, MiscFlags;
};
struct D3D11_SUBRESOURCE_DATA {
    const void *pSysMem;
    UINT SysMemPitch, SysMemSlicePitch;
};
struct D3D11_MAPPED_SUBRESOURCE {
    void *pData;
    UINT RowPitch, DepthPitch;
};
struct D3D11_INPUT_ELEMENT_DESC {
    const char *SemanticName;
    UINT SemanticIndex;
    DXGI_FORMAT Format;
    UINT InputSlot, AlignedByteOffset, InputSlotClass, InstanceDataStepRate;
};
struct D3D11_QUERY_DESC {
    UINT Query, MiscFlags;
};
struct D3D11_RENDER_TARGET_VIEW_DESC {
    DXGI_FORMAT Format;
    UINT ViewDimension;
    struct {
        UINT MipSlice;
    } Texture2D;
    struct {
        UINT MipSlice, FirstArraySlice, ArraySize;
    } Texture2DArray;
    struct {
        UINT NumElements;
    } Buffer;
};
using D3D11_DEPTH_STENCIL_VIEW_DESC = D3D11_RENDER_TARGET_VIEW_DESC;
using D3D11_UNORDERED_ACCESS_VIEW_DESC = D3D11_RENDER_TARGET_VIEW_DESC;
struct D3D11_SHADER_RESOURCE_VIEW_DESC {
    DXGI_FORMAT Format;
    UINT ViewDimension;
    struct {
        UINT MostDetailedMip, MipLevels, FirstArraySlice, ArraySize, First2DArrayFace, NumCubes;
    } Texture2D, Texture2DArray, TextureCube, TextureCubeArray;
};
struct D3D11_RASTERIZER_DESC {
    UINT FillMode, CullMode;
    BOOL FrontCounterClockwise;
    int DepthBias;
    float DepthBiasClamp, SlopeScaledDepthBias;
    BOOL DepthClipEnable, ScissorEnable, MultisampleEnable, AntialiasedLineEnable;
};
struct D3D11_SAMPLER_DESC {
    D3D11_FILTER Filter;
    UINT AddressU, AddressV, AddressW;
    float MipLODBias;
    UINT MaxAnisotropy;
    D3D11_COMPARISON_FUNC ComparisonFunc;
    float BorderColor[4], MinLOD, MaxLOD;
};
struct D3D11_DEPTH_STENCIL_DESC {
    BOOL DepthEnable;
    D3D11_DEPTH_WRITE_MASK DepthWriteMask;
    D3D11_COMPARISON_FUNC DepthFunc;
    BOOL StencilEnable;
    UINT8 StencilReadMask, StencilWriteMask;
    struct Face {
        D3D11_STENCIL_OP StencilFailOp, StencilDepthFailOp, StencilPassOp;
        D3D11_COMPARISON_FUNC StencilFunc;
    } FrontFace, BackFace;
};
struct D3D11_BLEND_DESC {
    BOOL AlphaToCoverageEnable, IndependentBlendEnable;
    struct Target {
        BOOL BlendEnable;
        D3D11_BLEND SrcBlend, DestBlend;
        D3D11_BLEND_OP BlendOp;
        D3D11_BLEND SrcBlendAlpha, DestBlendAlpha;
        D3D11_BLEND_OP BlendOpAlpha;
        UINT8 RenderTargetWriteMask;
    } RenderTarget[8];
};

struct ID3D11DeviceChild {
    std::atomic_uint refs{1};
    virtual ~ID3D11DeviceChild() = default;
    void AddRef() {
        refs.fetch_add(1, std::memory_order_relaxed);
    }
    void Release() {
        if (refs.fetch_sub(1, std::memory_order_acq_rel) == 1)
            delete this;
    }
};

namespace shenmue::gl {
template <class T> class Ref {
    T *ptr = nullptr;

  public:
    Ref() = default;
    Ref(T *p) : ptr(p) {
        if (p)
            p->AddRef();
    }
    Ref(const Ref &other) : Ref(other.ptr) {
    }
    Ref(Ref &&other) noexcept : ptr(std::exchange(other.ptr, nullptr)) {
    }
    ~Ref() {
        if (ptr)
            ptr->Release();
    }
    Ref &operator=(Ref other) {
        std::swap(ptr, other.ptr);
        return *this;
    }
    T *get() const {
        return ptr;
    }
    T *operator->() const {
        return ptr;
    }
    operator T *() const {
        return ptr;
    }
    T *retain() const {
        if (ptr)
            ptr->AddRef();
        return ptr;
    }
};
using Command = std::function<void()>;
struct Attribute {
    UINT location, slot, offset, divisor;
    DXGI_FORMAT format;
};
struct Binding {
    UINT slot, sampler, unit;
    bool buffer;
};
} // namespace shenmue::gl
using ID3DUserDefinedAnnotation = ID3D11DeviceChild;
struct ID3D11Resource : ID3D11DeviceChild {
    UINT name = 0;
    std::vector<unsigned char> bytes;
};
struct ID3D11Buffer : ID3D11Resource {
    UINT size = 0;
    ~ID3D11Buffer() override;
};
struct ID3D11Texture2D : ID3D11Resource {
    D3D11_TEXTURE2D_DESC desc{};
    UINT target = 0;
    void GetDesc(D3D11_TEXTURE2D_DESC *output) {
        *output = desc;
    }
    ~ID3D11Texture2D() override;
};
struct ID3D11View : ID3D11DeviceChild {
    shenmue::gl::Ref<ID3D11Resource> resource;
    UINT mip = 0, layer = 0, alternate = 0;
    bool array = false;
    ~ID3D11View() override;
};
using ID3D11RenderTargetView = ID3D11View;
using ID3D11DepthStencilView = ID3D11View;
using ID3D11UnorderedAccessView = ID3D11View;
using ID3D11ShaderResourceView = ID3D11View;
struct ID3D11VertexShader : ID3D11DeviceChild {
    UINT program = 0, stage = 0;
    std::vector<UINT> words;
    std::vector<shenmue::gl::Binding> textures;
    std::vector<UINT> constants, images;
    ~ID3D11VertexShader() override;
};
using ID3D11PixelShader = ID3D11VertexShader;
using ID3D11ComputeShader = ID3D11VertexShader;
struct ID3D11InputLayout : ID3D11DeviceChild {
    std::vector<shenmue::gl::Attribute> attributes;
};
struct ID3D11Query : ID3D11DeviceChild {
    UINT name = 0;
    bool active = false;
    ~ID3D11Query() override;
};
struct ID3D11CommandList : ID3D11DeviceChild {
    std::vector<shenmue::gl::Command> commands;
};
struct ID3D11SamplerState : ID3D11DeviceChild, D3D11_SAMPLER_DESC {
    UINT name = 0;
    ~ID3D11SamplerState() override;
};
struct ID3D11RasterizerState : ID3D11DeviceChild, D3D11_RASTERIZER_DESC {};
struct ID3D11DepthStencilState : ID3D11DeviceChild, D3D11_DEPTH_STENCIL_DESC {};
struct ID3D11BlendState : ID3D11DeviceChild, D3D11_BLEND_DESC {};

namespace shenmue::gl {
struct Stage {
    Ref<ID3D11VertexShader> shader;
    Ref<ID3D11Buffer> constants[16];
    Ref<ID3D11View> views[32];
    Ref<ID3D11SamplerState> samplers[16];
};
struct State {
    Stage vs, ps, cs;
    Ref<ID3D11View> targets[8], depth, images[8];
    Ref<ID3D11Buffer> vertices[32], indices;
    Ref<ID3D11InputLayout> layout;
    Ref<ID3D11BlendState> blend;
    Ref<ID3D11DepthStencilState> stencil;
    Ref<ID3D11RasterizerState> raster;
    UINT strides[32]{}, offsets[32]{}, indexOffset = 0, mask = ~0u, reference = 0;
    float factor[4]{1, 1, 1, 1};
    DXGI_FORMAT indexFormat{};
    D3D11_PRIMITIVE_TOPOLOGY topology{};
    D3D11_VIEWPORT viewport{};
    D3D11_RECT scissor{};
};
} // namespace shenmue::gl
struct ID3D11DeviceContext : ID3D11DeviceChild {
    bool deferred = false;
    shenmue::gl::State state;
    std::vector<shenmue::gl::Command> commands;
    void Submit(shenmue::gl::Command);
    void ClearState();
    HRESULT FinishCommandList(BOOL, ID3D11CommandList **);
    void ExecuteCommandList(ID3D11CommandList *, BOOL);
    void Begin(ID3D11Query *);
    void End(ID3D11Query *);
    HRESULT GetData(ID3D11Query *, void *, UINT, UINT);
    HRESULT Map(ID3D11Resource *, UINT, D3D11_MAP, UINT, D3D11_MAPPED_SUBRESOURCE *);
    void Unmap(ID3D11Resource *, UINT);
    void CopyResource(ID3D11Texture2D *, ID3D11Texture2D *);
    void CopySubresourceRegion(ID3D11Texture2D *, UINT, UINT, UINT, UINT, ID3D11Texture2D *, UINT, const void *);
    void ResolveSubresource(ID3D11Texture2D *, UINT, ID3D11Texture2D *, UINT, DXGI_FORMAT);
    void UpdateSubresource(ID3D11Texture2D *, UINT, const void *, const void *, UINT, UINT);
    void GenerateMips(ID3D11View *);
    void SetResourceMinLOD(ID3D11Texture2D *, float);
    void ClearDepthStencilView(ID3D11View *, UINT, float, UINT8);
    void ClearRenderTargetView(ID3D11View *, const float *);
    void ClearUnorderedAccessViewFloat(ID3D11View *, const float *);
    void IASetIndexBuffer(ID3D11Buffer *, DXGI_FORMAT, UINT);
    void IAGetIndexBuffer(ID3D11Buffer **, DXGI_FORMAT *, UINT *);
    void IASetVertexBuffers(UINT, UINT, ID3D11Buffer *const *, const UINT *, const UINT *);
    void IAGetVertexBuffers(UINT, UINT, ID3D11Buffer **, UINT *, UINT *);
    void IASetInputLayout(ID3D11InputLayout *v) {
        state.layout = v;
    }
    void IAGetInputLayout(ID3D11InputLayout **v) {
        *v = state.layout.retain();
    }
    void IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY v) {
        state.topology = v;
    }
    void IAGetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY *v) {
        *v = state.topology;
    }
    void OMSetRenderTargets(UINT, ID3D11View *const *, ID3D11View *);
    void OMSetRenderTargetsAndUnorderedAccessViews(UINT, ID3D11View *const *, ID3D11View *, UINT, UINT, ID3D11View *const *, const UINT *);
    void OMGetRenderTargets(UINT, ID3D11View **, ID3D11View **);
    void OMSetBlendState(ID3D11BlendState *, const float *, UINT);
    void OMGetBlendState(ID3D11BlendState **, float *, UINT *);
    void OMSetDepthStencilState(ID3D11DepthStencilState *, UINT);
    void OMGetDepthStencilState(ID3D11DepthStencilState **, UINT *);
    void RSSetState(ID3D11RasterizerState *v) {
        state.raster = v;
    }
    void RSGetState(ID3D11RasterizerState **v) {
        *v = state.raster.retain();
    }
    void RSSetViewports(UINT n, const D3D11_VIEWPORT *v) {
        state.viewport = n ? *v : D3D11_VIEWPORT{};
    }
    void RSGetViewports(UINT *n, D3D11_VIEWPORT *v) {
        if (*n)
            *v = state.viewport;
        *n = 1;
    }
    void RSSetScissorRects(UINT n, const D3D11_RECT *v) {
        state.scissor = n ? *v : D3D11_RECT{};
    }
    void RSGetScissorRects(UINT *n, D3D11_RECT *v) {
        if (*n)
            *v = state.scissor;
        *n = 1;
    }
    void Draw(UINT, UINT);
    void DrawIndexed(UINT, UINT, int);
    void DrawIndexedInstanced(UINT, UINT, UINT, int, UINT);
    void SubmitDraw(bool, UINT, UINT, UINT, int, UINT);
    void VSSetShader(ID3D11VertexShader *v, void *, UINT) {
        state.vs.shader = v;
    }
    void VSGetShader(ID3D11VertexShader **v, void *, void *) {
        *v = state.vs.shader.retain();
    }
    void VSSetConstantBuffers(UINT start, UINT count, ID3D11Buffer *const *values) {
        for (UINT i = 0; i < count; ++i)
            state.vs.constants[start + i] = values[i];
    }
    void VSGetConstantBuffers(UINT start, UINT count, ID3D11Buffer **values) {
        for (UINT i = 0; i < count; ++i)
            values[i] = state.vs.constants[start + i].retain();
    }
    void VSSetShaderResources(UINT start, UINT count, ID3D11View *const *values) {
        for (UINT i = 0; i < count; ++i)
            state.vs.views[start + i] = values[i];
    }
    void VSGetShaderResources(UINT start, UINT count, ID3D11View **values) {
        for (UINT i = 0; i < count; ++i)
            values[i] = state.vs.views[start + i].retain();
    }
    void VSSetSamplers(UINT start, UINT count, ID3D11SamplerState *const *values) {
        for (UINT i = 0; i < count; ++i)
            state.vs.samplers[start + i] = values[i];
    }
    void PSSetShader(ID3D11VertexShader *v, void *, UINT) {
        state.ps.shader = v;
    }
    void PSGetShader(ID3D11VertexShader **v, void *, void *) {
        *v = state.ps.shader.retain();
    }
    void PSSetConstantBuffers(UINT start, UINT count, ID3D11Buffer *const *values) {
        for (UINT i = 0; i < count; ++i)
            state.ps.constants[start + i] = values[i];
    }
    void PSGetConstantBuffers(UINT start, UINT count, ID3D11Buffer **values) {
        for (UINT i = 0; i < count; ++i)
            values[i] = state.ps.constants[start + i].retain();
    }
    void PSSetShaderResources(UINT start, UINT count, ID3D11View *const *values) {
        for (UINT i = 0; i < count; ++i)
            state.ps.views[start + i] = values[i];
    }
    void PSGetShaderResources(UINT start, UINT count, ID3D11View **values) {
        for (UINT i = 0; i < count; ++i)
            values[i] = state.ps.views[start + i].retain();
    }
    void PSSetSamplers(UINT start, UINT count, ID3D11SamplerState *const *values) {
        for (UINT i = 0; i < count; ++i)
            state.ps.samplers[start + i] = values[i];
    }
    void PSGetSamplers(UINT start, UINT count, ID3D11SamplerState **values) {
        for (UINT i = 0; i < count; ++i)
            values[i] = state.ps.samplers[start + i].retain();
    }
    void CSSetShader(ID3D11VertexShader *v, void *, UINT) {
        state.cs.shader = v;
    }
    void CSSetConstantBuffers(UINT start, UINT count, ID3D11Buffer *const *values) {
        for (UINT i = 0; i < count; ++i)
            state.cs.constants[start + i] = values[i];
    }
    void CSSetShaderResources(UINT start, UINT count, ID3D11View *const *values) {
        for (UINT i = 0; i < count; ++i)
            state.cs.views[start + i] = values[i];
    }
    void CSGetShaderResources(UINT start, UINT count, ID3D11View **values) {
        for (UINT i = 0; i < count; ++i)
            values[i] = state.cs.views[start + i].retain();
    }
    void CSSetSamplers(UINT start, UINT count, ID3D11SamplerState *const *values) {
        for (UINT i = 0; i < count; ++i)
            state.cs.samplers[start + i] = values[i];
    }
};
struct ID3D11Device : ID3D11DeviceChild {
    HRESULT CreateBuffer(const D3D11_BUFFER_DESC *, const D3D11_SUBRESOURCE_DATA *, ID3D11Buffer **);
    HRESULT CreateTexture2D(const D3D11_TEXTURE2D_DESC *, const D3D11_SUBRESOURCE_DATA *, ID3D11Texture2D **);
    HRESULT CreateRenderTargetView(ID3D11Resource *, const D3D11_RENDER_TARGET_VIEW_DESC *, ID3D11View **);
    HRESULT CreateDepthStencilView(ID3D11Resource *, const D3D11_DEPTH_STENCIL_VIEW_DESC *, ID3D11View **);
    HRESULT CreateUnorderedAccessView(ID3D11Resource *, const D3D11_UNORDERED_ACCESS_VIEW_DESC *, ID3D11View **);
    HRESULT CreateShaderResourceView(ID3D11Resource *, const D3D11_SHADER_RESOURCE_VIEW_DESC *, ID3D11View **);
    HRESULT CreateInputLayout(const D3D11_INPUT_ELEMENT_DESC *, UINT, const void *, SIZE_T, ID3D11InputLayout **);
    HRESULT CreateVertexShader(const void *, SIZE_T, void *, ID3D11VertexShader **);
    HRESULT CreatePixelShader(const void *, SIZE_T, void *, ID3D11PixelShader **);
    HRESULT CreateComputeShader(const void *, SIZE_T, void *, ID3D11ComputeShader **);
    HRESULT CreateDeferredContext(UINT, ID3D11DeviceContext **);
    HRESULT CreateQuery(const D3D11_QUERY_DESC *, ID3D11Query **);
    HRESULT CreateSamplerState(const D3D11_SAMPLER_DESC *, ID3D11SamplerState **);
    HRESULT CreateRasterizerState(const D3D11_RASTERIZER_DESC *, ID3D11RasterizerState **);
    HRESULT CreateDepthStencilState(const D3D11_DEPTH_STENCIL_DESC *, ID3D11DepthStencilState **);
    HRESULT CreateBlendState(const D3D11_BLEND_DESC *, ID3D11BlendState **);
    HRESULT GetDeviceRemovedReason();
};
struct IDXGISwapChain : ID3D11DeviceChild {
    void *window = nullptr, *context = nullptr;
    ID3D11Texture2D *back = nullptr;
    ID3D11Texture2D *GetBuffer() {
        back->AddRef();
        return back;
    }
    void ResizeBuffers(UINT, UINT, UINT, DXGI_FORMAT, UINT);
    void Present(UINT, UINT);
    ~IDXGISwapChain() override;
};
namespace shenmue::gl {
HRESULT CreateDeviceAndSwapChain(void *, UINT, UINT, IDXGISwapChain **, ID3D11Device **, ID3D11DeviceContext **);
}
