#include "internal.hpp"
#include "platform/host.hpp"
#include <cstdio>
#include <cstring>
#include <mutex>
#include <bit>

namespace shenmue::gl {
Renderer renderer;
namespace {
std::mutex queueLock;
std::vector<Command> pending;
IDXGISwapChain *chain = nullptr;
std::mutex submitLock;
} // namespace

void QueueCommand(Command command) {
    const std::lock_guard lock(queueLock);
    if (chain)
        pending.push_back(std::move(command));
}
void ExecutePendingCommands() {
    const std::lock_guard lock(submitLock);
    std::vector<Command> batch;
    {
        const std::lock_guard guard(queueLock);
        batch.swap(pending);
    }
    if (!chain)
        return;
    SDL_Window *window = static_cast<SDL_Window *>(chain->window);
    if (SDL_GL_MakeCurrent(window, chain->context) != 0) {
        std::fprintf(stderr, "OpenGL make current failed: %s\n", SDL_GetError());
        return;
    }
    for (Command &cmd : batch)
        cmd();
    SDL_GL_MakeCurrent(window, nullptr);
}
HRESULT CreateDeviceAndSwapChain(void *handle, UINT width, UINT height, IDXGISwapChain **out, ID3D11Device **device, ID3D11DeviceContext **context) {
    SDL_Window *window = static_cast<SDL_Window *>(handle);
    SDL_GLContext gl = SDL_GL_CreateContext(window);
    if (!gl) {
        std::fprintf(stderr, "OpenGL: %s\n", SDL_GetError());
        return E_FAIL;
    }
    std::fprintf(stderr, "OpenGL renderer: %s (%s)\n", glGetString(GL_RENDERER), glGetString(GL_VERSION));
    GLint major = 0, minor = 0;
    glGetIntegerv(GL_MAJOR_VERSION, &major);
    glGetIntegerv(GL_MINOR_VERSION, &minor);
    renderer.specialize = reinterpret_cast<PFNGLSPECIALIZESHADERPROC>(SDL_GL_GetProcAddress("glSpecializeShader"));
    if (major < 4 || (major == 4 && minor < 6) || !renderer.specialize) {
        std::fputs("D3T requires OpenGL 4.6 with SPIR-V support\n", stderr);
        SDL_GL_DeleteContext(gl);
        return E_FAIL;
    }
    glClipControl(GL_UPPER_LEFT, GL_ZERO_TO_ONE);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glPixelStorei(GL_PACK_ALIGNMENT, 1);
    glEnable(GL_TEXTURE_CUBE_MAP_SEAMLESS);
    glCreateFramebuffers(1, &renderer.framebuffer);
    glCreateFramebuffers(1, &renderer.read);
    glCreateFramebuffers(1, &renderer.write);
    glCreateVertexArrays(1, &renderer.vao);
    glBindVertexArray(renderer.vao);
    glCreateProgramPipelines(1, &renderer.pipeline);
    glBindProgramPipeline(renderer.pipeline);
    SDL_GL_MakeCurrent(window, nullptr);
    chain = new IDXGISwapChain;
    chain->window = window;
    chain->context = gl;
    *out = chain;
    *device = new ID3D11Device;
    *context = new ID3D11DeviceContext;
    chain->ResizeBuffers(0, width, height, DXGI_FORMAT_R8G8B8A8_UNORM_SRGB, 0);
    return S_OK;
}

Format GetTextureFormat(DXGI_FORMAT format) {
    switch (format) {
    case DXGI_FORMAT_R32G32B32A32_FLOAT:
        return {GL_RGBA32F, GL_RGBA, GL_FLOAT, 16};
    case DXGI_FORMAT_R32G32B32_FLOAT:
        return {GL_RGB32F, GL_RGB, GL_FLOAT, 12};
    case DXGI_FORMAT_R16G16B16A16_FLOAT:
        return {GL_RGBA16F, GL_RGBA, GL_HALF_FLOAT, 8};
    case DXGI_FORMAT_R16G16B16A16_UINT:
        return {GL_RGBA16UI, GL_RGBA_INTEGER, GL_UNSIGNED_SHORT, 8};
    case DXGI_FORMAT_R32G32_FLOAT:
        return {GL_RG32F, GL_RG, GL_FLOAT, 8};
    case DXGI_FORMAT_R32G8X24_TYPELESS:
    case DXGI_FORMAT_D32_FLOAT_S8X24_UINT:
        return {GL_DEPTH32F_STENCIL8, GL_DEPTH_STENCIL, GL_FLOAT_32_UNSIGNED_INT_24_8_REV, 8};
    case DXGI_FORMAT_R10G10B10A2_UNORM:
        return {GL_RGB10_A2, GL_RGBA, GL_UNSIGNED_INT_2_10_10_10_REV, 4};
    case DXGI_FORMAT_R11G11B10_FLOAT:
        return {GL_R11F_G11F_B10F, GL_RGB, GL_UNSIGNED_INT_10F_11F_11F_REV, 4};
    case DXGI_FORMAT_R8G8B8A8_TYPELESS:
    case DXGI_FORMAT_R8G8B8A8_UNORM:
        return {GL_RGBA8, GL_RGBA, GL_UNSIGNED_BYTE, 4};
    case DXGI_FORMAT_R8G8B8A8_UNORM_SRGB:
        return {GL_SRGB8_ALPHA8, GL_RGBA, GL_UNSIGNED_BYTE, 4};
    case DXGI_FORMAT_R8G8B8A8_SNORM:
        return {GL_RGBA8_SNORM, GL_RGBA, GL_BYTE, 4};
    case DXGI_FORMAT_R16G16_FLOAT:
        return {GL_RG16F, GL_RG, GL_HALF_FLOAT, 4};
    case DXGI_FORMAT_R16G16_UNORM:
        return {GL_RG16, GL_RG, GL_UNSIGNED_SHORT, 4};
    case DXGI_FORMAT_R32_TYPELESS:
    case DXGI_FORMAT_D32_FLOAT:
        return {GL_DEPTH_COMPONENT32F, GL_DEPTH_COMPONENT, GL_FLOAT, 4};
    case DXGI_FORMAT_R32_FLOAT:
        return {GL_R32F, GL_RED, GL_FLOAT, 4};
    case DXGI_FORMAT_R32_UINT:
        return {GL_R32UI, GL_RED_INTEGER, GL_UNSIGNED_INT, 4};
    case DXGI_FORMAT_R24G8_TYPELESS:
    case DXGI_FORMAT_D24_UNORM_S8_UINT:
        return {GL_DEPTH24_STENCIL8, GL_DEPTH_STENCIL, GL_UNSIGNED_INT_24_8, 4};
    case DXGI_FORMAT_R8G8_UNORM:
        return {GL_RG8, GL_RG, GL_UNSIGNED_BYTE, 2};
    case DXGI_FORMAT_R16_FLOAT:
        return {GL_R16F, GL_RED, GL_HALF_FLOAT, 2};
    case DXGI_FORMAT_R16_UNORM:
        return {GL_R16, GL_RED, GL_UNSIGNED_SHORT, 2};
    case DXGI_FORMAT_R16_UINT:
        return {GL_R16UI, GL_RED_INTEGER, GL_UNSIGNED_SHORT, 2};
    case DXGI_FORMAT_R8_UNORM:
    case DXGI_FORMAT_A8_UNORM:
        return {GL_R8, GL_RED, GL_UNSIGNED_BYTE, 1};
    case DXGI_FORMAT_BC1_UNORM:
        return {GL_COMPRESSED_RGBA_S3TC_DXT1_EXT, 0, 0, 8, true};
    case DXGI_FORMAT_BC1_UNORM_SRGB:
        return {GL_COMPRESSED_SRGB_ALPHA_S3TC_DXT1_EXT, 0, 0, 8, true};
    case DXGI_FORMAT_BC2_UNORM:
        return {GL_COMPRESSED_RGBA_S3TC_DXT3_EXT, 0, 0, 16, true};
    case DXGI_FORMAT_BC2_UNORM_SRGB:
        return {GL_COMPRESSED_SRGB_ALPHA_S3TC_DXT3_EXT, 0, 0, 16, true};
    case DXGI_FORMAT_BC3_UNORM:
        return {GL_COMPRESSED_RGBA_S3TC_DXT5_EXT, 0, 0, 16, true};
    case DXGI_FORMAT_BC3_UNORM_SRGB:
        return {GL_COMPRESSED_SRGB_ALPHA_S3TC_DXT5_EXT, 0, 0, 16, true};
    case DXGI_FORMAT_BC4_UNORM:
        return {GL_COMPRESSED_RED_RGTC1, 0, 0, 8, true};
    case DXGI_FORMAT_BC5_UNORM:
        return {GL_COMPRESSED_RG_RGTC2, 0, 0, 16, true};
    case DXGI_FORMAT_B5G6R5_UNORM:
        return {GL_RGB565, GL_RGB, GL_UNSIGNED_SHORT_5_6_5, 2};
    case DXGI_FORMAT_B5G5R5A1_UNORM:
        return {GL_RGB5_A1, GL_BGRA, GL_UNSIGNED_SHORT_1_5_5_5_REV, 2};
    case DXGI_FORMAT_B4G4R4A4_UNORM:
        return {GL_RGBA4, GL_BGRA, GL_UNSIGNED_SHORT_4_4_4_4_REV, 2};
    case DXGI_FORMAT_B8G8R8X8_UNORM:
    case DXGI_FORMAT_B8G8R8A8_UNORM:
        return {GL_RGBA8, GL_BGRA, GL_UNSIGNED_BYTE, 4};
    case DXGI_FORMAT_B8G8R8X8_UNORM_SRGB:
    case DXGI_FORMAT_B8G8R8A8_UNORM_SRGB:
        return {GL_SRGB8_ALPHA8, GL_BGRA, GL_UNSIGNED_BYTE, 4};
    default:
        return {};
    }
}

GLuint GetTextureHandle(ID3D11View *view) {
    if (!view)
        return 0;
    ID3D11Texture2D *t = static_cast<ID3D11Texture2D *>(view->resource.get());
    if (view->array && t->target == GL_TEXTURE_CUBE_MAP) {
        if (!view->alternate) {
            glGenTextures(1, &view->alternate);
            glTextureView(view->alternate, GL_TEXTURE_2D_ARRAY, t->name, GetTextureFormat(t->desc.Format).storage, 0, t->desc.MipLevels, 0, t->desc.ArraySize);
        }
        return view->alternate;
    }
    return t->name;
}

static void UploadTextureSubresource(ID3D11DeviceContext *ctx, ID3D11Texture2D *texture, UINT sub, const void *data, UINT pitch) {
    const D3D11_TEXTURE2D_DESC &d = texture->desc;
    const UINT mip = sub % d.MipLevels, layer = sub / d.MipLevels;
    const UINT w = std::max(1u, d.Width >> mip), h = std::max(1u, d.Height >> mip);
    const Format f = GetTextureFormat(d.Format);
    const UINT row = f.bytes * (f.block ? (w + 3) / 4 : w), rows = f.block ? (h + 3) / 4 : h;
    if (!pitch)
        pitch = row;
    if (!data || pitch < row || layer >= d.ArraySize)
        return;
    std::vector<unsigned char> copy(row * rows);
    for (UINT y = 0; y < rows; ++y)
        std::memcpy(copy.data() + row * y, static_cast<const unsigned char *>(data) + pitch * y, row);
    Command upload = [t = Ref(texture), f, w, h, mip, layer, bytes = std::move(copy)] {
        if (t->target == GL_TEXTURE_2D) {
            if (f.block)
                glCompressedTextureSubImage2D(t->name, mip, 0, 0, w, h, f.storage, GLsizei(bytes.size()), bytes.data());
            else
                glTextureSubImage2D(t->name, mip, 0, 0, w, h, f.layout, f.type, bytes.data());
        } else {
            if (f.block)
                glCompressedTextureSubImage3D(t->name, mip, 0, 0, layer, w, h, 1, f.storage, GLsizei(bytes.size()), bytes.data());
            else
                glTextureSubImage3D(t->name, mip, 0, 0, layer, w, h, 1, f.layout, f.type, bytes.data());
        }
    };
    if (ctx)
        ctx->Submit(std::move(upload));
    else
        QueueCommand(std::move(upload));
}
} // namespace shenmue::gl
using namespace shenmue::gl;

ID3D11Texture2D::~ID3D11Texture2D() {
    if (name)
        QueueCommand([id = name] { glDeleteTextures(1, &id); });
}
ID3D11View::~ID3D11View() {
    if (alternate)
        QueueCommand([id = alternate] { glDeleteTextures(1, &id); });
}
ID3D11Buffer::~ID3D11Buffer() {
    if (name)
        QueueCommand([id = name] { glDeleteBuffers(1, &id); });
}
ID3D11Query::~ID3D11Query() {
    if (name)
        QueueCommand([id = name] { glDeleteQueries(1, &id); });
}
ID3D11SamplerState::~ID3D11SamplerState() {
    if (name)
        QueueCommand([id = name] { glDeleteSamplers(1, &id); });
}

HRESULT ID3D11Device::CreateTexture2D(const D3D11_TEXTURE2D_DESC *desc, const D3D11_SUBRESOURCE_DATA *data, ID3D11Texture2D **out) {
    *out = nullptr;
    D3D11_TEXTURE2D_DESC d = *desc;
    const Format format = GetTextureFormat(d.Format);
    if (!d.Width || !d.Height || !d.ArraySize || !format.storage)
        return E_INVALIDARG;
    if (!d.MipLevels)
        d.MipLevels = std::bit_width(std::max(d.Width, d.Height));
    ID3D11Texture2D *texture = new ID3D11Texture2D;
    *out = texture;
    texture->desc = d;
    texture->target = d.ArraySize > 1 ? GL_TEXTURE_2D_ARRAY : GL_TEXTURE_2D;
    if (d.MiscFlags & D3D11_RESOURCE_MISC_TEXTURECUBE)
        texture->target = d.ArraySize == 6 ? GL_TEXTURE_CUBE_MAP : GL_TEXTURE_CUBE_MAP_ARRAY;
    if (d.SampleDesc.Count > 1)
        texture->target = GL_TEXTURE_2D_MULTISAMPLE;
    QueueCommand([t = Ref(texture), d, format] {
        glCreateTextures(t->target, 1, &t->name);
        if (t->target == GL_TEXTURE_2D_MULTISAMPLE) {
            glTextureStorage2DMultisample(t->name, d.SampleDesc.Count, format.storage, d.Width, d.Height, GL_TRUE);
            return;
        }
        if (t->target == GL_TEXTURE_2D || t->target == GL_TEXTURE_CUBE_MAP)
            glTextureStorage2D(t->name, d.MipLevels, format.storage, d.Width, d.Height);
        else
            glTextureStorage3D(t->name, d.MipLevels, format.storage, d.Width, d.Height, d.ArraySize);
        if (d.Format == DXGI_FORMAT_A8_UNORM) {
            constexpr GLint swizzle[] = {GL_ZERO, GL_ZERO, GL_ZERO, GL_RED};
            glTextureParameteriv(t->name, GL_TEXTURE_SWIZZLE_RGBA, swizzle);
        } else if (d.Format == DXGI_FORMAT_B8G8R8X8_UNORM || d.Format == DXGI_FORMAT_B8G8R8X8_UNORM_SRGB)
            glTextureParameteri(t->name, GL_TEXTURE_SWIZZLE_A, GL_ONE);
    });
    if (data) {
        const UINT count = d.Usage == D3D11_USAGE_STAGING ? d.MipLevels * d.ArraySize : 1;
        for (UINT i = 0; i < count; ++i)
            UploadTextureSubresource(nullptr, texture, i, data[i].pSysMem, data[i].SysMemPitch);
    }
    return S_OK;
}
HRESULT ID3D11Device::CreateRenderTargetView(ID3D11Resource *t, const D3D11_RENDER_TARGET_VIEW_DESC *desc, ID3D11View **out) {
    if (!t)
        return E_INVALIDARG;
    ID3D11View *view = new ID3D11View;
    view->resource = t;
    if (desc) {
        view->array = desc->ViewDimension == D3D11_RTV_DIMENSION_TEXTURE2DARRAY;
        view->mip = view->array ? desc->Texture2DArray.MipSlice : desc->Texture2D.MipSlice;
        view->layer = desc->Texture2DArray.FirstArraySlice;
    }
    *out = view;
    return S_OK;
}
HRESULT ID3D11Device::CreateShaderResourceView(ID3D11Resource *t, const D3D11_SHADER_RESOURCE_VIEW_DESC *d, ID3D11View **out) {
    if (!t)
        return E_INVALIDARG;
    *out = new ID3D11View;
    (*out)->resource = t;
    (*out)->array = d && d->ViewDimension == D3D11_SRV_DIMENSION_TEXTURE2DARRAY;
    return S_OK;
}
HRESULT ID3D11Device::CreateDepthStencilView(ID3D11Resource *t, const D3D11_DEPTH_STENCIL_VIEW_DESC *d, ID3D11View **out) {
    return CreateRenderTargetView(t, d, out);
}
HRESULT ID3D11Device::CreateUnorderedAccessView(ID3D11Resource *t, const D3D11_UNORDERED_ACCESS_VIEW_DESC *d, ID3D11View **out) {
    return CreateRenderTargetView(t, d, out);
}
void ID3D11DeviceContext::UpdateSubresource(ID3D11Texture2D *t, UINT sub, const void *, const void *data, UINT pitch, UINT) {
    UploadTextureSubresource(this, t, sub, data, pitch);
}
void ID3D11DeviceContext::CopySubresourceRegion(ID3D11Texture2D *dst, UINT level, UINT x, UINT y, UINT z, ID3D11Texture2D *src, UINT mip, const void *) {
    if (!dst || !src)
        return;
    Submit([a = Ref(src), b = Ref(dst), level, x, y, z, mip] {
        glCopyImageSubData(a->name, a->target, mip, 0, 0, 0, b->name, b->target, level, x, y, z, std::max(1u, a->desc.Width >> mip),
            std::max(1u, a->desc.Height >> mip), a->desc.ArraySize);
    });
}
void ID3D11DeviceContext::CopyResource(ID3D11Texture2D *dst, ID3D11Texture2D *src) {
    if (!dst || !src)
        return;
    for (UINT i = 0; i < src->desc.MipLevels; ++i)
        CopySubresourceRegion(dst, i, 0, 0, 0, src, i, nullptr);
}
void ID3D11DeviceContext::ResolveSubresource(ID3D11Texture2D *dst, UINT level, ID3D11Texture2D *src, UINT mip, DXGI_FORMAT) {
    Submit([a = Ref(src), b = Ref(dst), level, mip] {
        glNamedFramebufferTexture(renderer.read, GL_COLOR_ATTACHMENT0, a->name, mip);
        glNamedFramebufferTexture(renderer.write, GL_COLOR_ATTACHMENT0, b->name, level);
        glDisable(GL_SCISSOR_TEST);
        glDisable(GL_FRAMEBUFFER_SRGB);
        glBlitNamedFramebuffer(
            renderer.read, renderer.write, 0, 0, a->desc.Width, a->desc.Height, 0, 0, b->desc.Width, b->desc.Height, GL_COLOR_BUFFER_BIT, GL_NEAREST);
    });
}
void ID3D11DeviceContext::GenerateMips(ID3D11View *view) {
    if (view)
        Submit([v = Ref(view)] { glGenerateTextureMipmap(GetTextureHandle(v)); });
}
void ID3D11DeviceContext::SetResourceMinLOD(ID3D11Texture2D *tex, float lod) {
    if (tex)
        Submit([t = Ref(tex), lod] { glTextureParameteri(t->name, GL_TEXTURE_BASE_LEVEL, std::min(UINT(lod), t->desc.MipLevels - 1)); });
}
void IDXGISwapChain::ResizeBuffers(UINT, UINT w, UINT h, DXGI_FORMAT, UINT) {
    if (back)
        back->Release();
    D3D11_TEXTURE2D_DESC d{};
    d.Width = w;
    d.Height = h;
    d.MipLevels = d.ArraySize = d.SampleDesc.Count = 1;
    d.Format = DXGI_FORMAT_R8G8B8A8_UNORM_SRGB;
    ID3D11Device device;
    device.CreateTexture2D(&d, nullptr, &back);
}
void IDXGISwapChain::Present(UINT interval, UINT) {
    QueueCommand([this, interval] {
        SDL_Window *win = static_cast<SDL_Window *>(window);
        int w, h;
        SDL_GL_GetDrawableSize(win, &w, &h);
        glNamedFramebufferTexture(renderer.read, GL_COLOR_ATTACHMENT0, back->name, 0);
        glDisable(GL_SCISSOR_TEST);
        glDisable(GL_FRAMEBUFFER_SRGB);
        glBlitNamedFramebuffer(renderer.read, 0, 0, 0, back->desc.Width, back->desc.Height, 0, h, w, 0, GL_COLOR_BUFFER_BIT, GL_NEAREST);
        if (renderer.interval != int(interval)) {
            SDL_GL_SetSwapInterval(interval);
            renderer.interval = interval;
        }
        SDL_GL_SwapWindow(win);
    });
    ExecutePendingCommands();
}
IDXGISwapChain::~IDXGISwapChain() {
    back->Release();
    ExecutePendingCommands();
    SDL_GL_DeleteContext(context);
    shenmue::host::Shutdown();
    renderer = {};
    std::vector<Command> retired;
    const std::lock_guard lock(queueLock);
    chain = nullptr;
    retired.swap(pending);
}

HRESULT ID3D11Device::CreateBuffer(const D3D11_BUFFER_DESC *d, const D3D11_SUBRESOURCE_DATA *data, ID3D11Buffer **out) {
    if (!d->ByteWidth)
        return E_INVALIDARG;
    ID3D11Buffer *b = new ID3D11Buffer;
    b->size = d->ByteWidth;
    if (data && data->pSysMem) {
        const unsigned char *ptr = static_cast<const unsigned char *>(data->pSysMem);
        b->bytes.assign(ptr, ptr + b->size);
        QueueCommand([buffer = Ref(b), bytes = b->bytes] {
            glCreateBuffers(1, &buffer->name);
            glNamedBufferData(buffer->name, buffer->size, bytes.data(), GL_STATIC_DRAW);
        });
    }
    *out = b;
    return S_OK;
}
HRESULT ID3D11DeviceContext::Map(ID3D11Resource *resource, UINT mip, D3D11_MAP mode, UINT, D3D11_MAPPED_SUBRESOURCE *mapped) {
    if (!resource)
        return E_INVALIDARG;
    if (mode == D3D11_MAP_READ) {
        ID3D11Texture2D *t = static_cast<ID3D11Texture2D *>(resource);
        Format f = GetTextureFormat(t->desc.Format);
        UINT pitch = t->desc.Width * f.bytes;
        t->bytes.resize(pitch * t->desc.Height);
        QueueCommand([t, mip, f] { glGetTextureImage(t->name, mip, f.layout, f.type, GLsizei(t->bytes.size()), t->bytes.data()); });
        ExecutePendingCommands();
        *mapped = {.pData = t->bytes.data(), .RowPitch = pitch, .DepthPitch = UINT(t->bytes.size())};
    } else {
        ID3D11Buffer *b = static_cast<ID3D11Buffer *>(resource);
        b->bytes.resize(b->size);
        *mapped = {.pData = b->bytes.data(), .RowPitch = b->size, .DepthPitch = b->size};
    }
    return S_OK;
}
void ID3D11DeviceContext::Unmap(ID3D11Resource *r, UINT) {
    ID3D11Buffer *buffer = dynamic_cast<ID3D11Buffer *>(r);
    if (!buffer || buffer->bytes.empty())
        return;
    Submit([b = Ref(buffer), bytes = buffer->bytes] {
        if (b->name)
            glDeleteBuffers(1, &b->name);
        glCreateBuffers(1, &b->name);
        glNamedBufferStorage(b->name, b->size, bytes.data(), 0);
    });
}
void ID3D11DeviceContext::Submit(Command cmd) {
    if (deferred)
        commands.push_back(std::move(cmd));
    else
        QueueCommand(std::move(cmd));
}
void ID3D11DeviceContext::ClearState() {
    state = State{};
}
HRESULT ID3D11DeviceContext::FinishCommandList(BOOL restore, ID3D11CommandList **out) {
    *out = new ID3D11CommandList;
    (*out)->commands.swap(commands);
    if (!restore)
        ClearState();
    return S_OK;
}
void ID3D11DeviceContext::ExecuteCommandList(ID3D11CommandList *list, BOOL restore) {
    QueueCommand([batch = Ref(list)] {
        for (const Command &cmd : batch->commands)
            cmd();
    });
    if (!restore)
        ClearState();
}
HRESULT ID3D11Device::CreateDeferredContext(UINT, ID3D11DeviceContext **out) {
    *out = new ID3D11DeviceContext;
    (*out)->deferred = true;
    return S_OK;
}
HRESULT ID3D11Device::CreateQuery(const D3D11_QUERY_DESC *, ID3D11Query **out) {
    *out = new ID3D11Query;
    return S_OK;
}
void ID3D11DeviceContext::Begin(ID3D11Query *query) {
    Submit([q = Ref(query)] {
        if (!q->name)
            glCreateQueries(GL_SAMPLES_PASSED, 1, &q->name);
        glBeginQuery(GL_SAMPLES_PASSED, q->name);
        q->active = true;
    });
}
void ID3D11DeviceContext::End(ID3D11Query *query) {
    Submit([q = Ref(query)] {
        if (q->active) {
            glEndQuery(GL_SAMPLES_PASSED);
            q->active = false;
        }
    });
}
HRESULT ID3D11DeviceContext::GetData(ID3D11Query *q, void *out, UINT, UINT) {
    QueueCommand([q, out] {
        GLuint64 samples = 0;
        if (q->name && !q->active)
            glGetQueryObjectui64v(q->name, GL_QUERY_RESULT, &samples);
        std::memcpy(out, &samples, sizeof(samples));
    });
    ExecutePendingCommands();
    return S_OK;
}
HRESULT ID3D11Device::GetDeviceRemovedReason() {
    return chain ? S_OK : E_FAIL;
}
