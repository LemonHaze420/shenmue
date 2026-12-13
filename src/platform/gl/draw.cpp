#include "internal.hpp"
#include <cstring>
#include <cstdio>

using namespace shenmue::gl;

void ID3D11DeviceContext::IASetIndexBuffer(ID3D11Buffer *b, DXGI_FORMAT format, UINT offset) {
    state.indices = b;
    state.indexFormat = format;
    state.indexOffset = offset;
}
void ID3D11DeviceContext::IAGetIndexBuffer(ID3D11Buffer **b, DXGI_FORMAT *format, UINT *offset) {
    *b = state.indices.retain();
    *format = state.indexFormat;
    *offset = state.indexOffset;
}
void ID3D11DeviceContext::IASetVertexBuffers(UINT first, UINT count, ID3D11Buffer *const *buffers, const UINT *strides, const UINT *offsets) {
    for (UINT i = 0; i < count; ++i) {
        state.vertices[first + i] = buffers[i];
        state.strides[first + i] = strides[i];
        state.offsets[first + i] = offsets[i];
    }
}
void ID3D11DeviceContext::IAGetVertexBuffers(UINT first, UINT count, ID3D11Buffer **buffers, UINT *strides, UINT *offsets) {
    for (UINT i = 0; i < count; ++i) {
        buffers[i] = state.vertices[first + i].retain();
        strides[i] = state.strides[first + i];
        offsets[i] = state.offsets[first + i];
    }
}
void ID3D11DeviceContext::OMSetRenderTargets(UINT count, ID3D11View *const *targets, ID3D11View *depth) {
    state.depth = depth;
    for (UINT i = 0; i < 8; ++i)
        state.targets[i] = i < count ? targets[i] : nullptr;
}
void ID3D11DeviceContext::OMSetRenderTargetsAndUnorderedAccessViews(
    UINT count, ID3D11View *const *targets, ID3D11View *depth, UINT start, UINT n, ID3D11View *const *images, const UINT *) {
    OMSetRenderTargets(count, targets, depth);
    for (UINT i = 0; i < 8; ++i)
        state.images[i] = i >= start && i < start + n ? images[i - start] : nullptr;
}
void ID3D11DeviceContext::OMGetRenderTargets(UINT n, ID3D11View **views, ID3D11View **depth) {
    *depth = state.depth.retain();
    for (UINT i = 0; i < n; ++i)
        views[i] = state.targets[i].retain();
}
void ID3D11DeviceContext::OMSetBlendState(ID3D11BlendState *value, const float *factor, UINT mask) {
    state.blend = value;
    state.mask = mask;
    for (UINT i = 0; i < 4; ++i)
        state.factor[i] = factor ? factor[i] : 1.0f;
}
void ID3D11DeviceContext::OMGetBlendState(ID3D11BlendState **value, float *factor, UINT *mask) {
    *value = state.blend.retain();
    *mask = state.mask;
    std::memcpy(factor, state.factor, sizeof(state.factor));
}
void ID3D11DeviceContext::OMSetDepthStencilState(ID3D11DepthStencilState *value, UINT reference) {
    state.stencil = value;
    state.reference = reference;
}
void ID3D11DeviceContext::OMGetDepthStencilState(ID3D11DepthStencilState **value, UINT *reference) {
    *value = state.stencil.retain();
    *reference = state.reference;
}

template <class T, class D> static HRESULT CreateState(const D *desc, T **out) {
    *out = new T;
    static_cast<D &>(**out) = *desc;
    return S_OK;
}
HRESULT ID3D11Device::CreateSamplerState(const D3D11_SAMPLER_DESC *d, ID3D11SamplerState **out) {
    return CreateState(d, out);
}
HRESULT ID3D11Device::CreateRasterizerState(const D3D11_RASTERIZER_DESC *d, ID3D11RasterizerState **out) {
    return CreateState(d, out);
}
HRESULT ID3D11Device::CreateDepthStencilState(const D3D11_DEPTH_STENCIL_DESC *d, ID3D11DepthStencilState **out) {
    return CreateState(d, out);
}
HRESULT ID3D11Device::CreateBlendState(const D3D11_BLEND_DESC *d, ID3D11BlendState **out) {
    return CreateState(d, out);
}

void shenmue::gl::AttachFramebufferView(GLuint fbo, GLenum attachment, ID3D11View *view) {
    if (view && view->array)
        glNamedFramebufferTextureLayer(fbo, attachment, view->resource->name, view->mip, view->layer);
    else
        glNamedFramebufferTexture(fbo, attachment, view ? view->resource->name : 0, view ? view->mip : 0);
}
namespace {
GLenum DepthAttachment(ID3D11View *view) {
    const ID3D11Texture2D *tex = static_cast<ID3D11Texture2D *>(view->resource.get());
    return GetTextureFormat(tex->desc.Format).layout == GL_DEPTH_STENCIL ? GL_DEPTH_STENCIL_ATTACHMENT : GL_DEPTH_ATTACHMENT;
}
void SetCapability(GLenum cap, bool enabled) {
    if (enabled)
        glEnable(cap);
    else
        glDisable(cap);
}
GLenum ComparisonFunction(UINT value) {
    return value ? GL_NEVER + value - 1 : GL_ALWAYS;
}
GLuint GetOrCreateSampler(ID3D11SamplerState *s) {
    if (!s)
        return 0;
    if (s->name)
        return s->name;
    GLuint &id = s->name;
    glCreateSamplers(1, &id);
    constexpr GLenum wrap[] = {GL_REPEAT, GL_REPEAT, GL_MIRRORED_REPEAT, GL_CLAMP_TO_EDGE, GL_CLAMP_TO_BORDER, GL_MIRROR_CLAMP_TO_EDGE};
    glSamplerParameterfv(id, GL_TEXTURE_BORDER_COLOR, s->BorderColor);
    glSamplerParameteri(id, GL_TEXTURE_WRAP_S, wrap[s->AddressU]);
    glSamplerParameteri(id, GL_TEXTURE_WRAP_T, wrap[s->AddressV]);
    glSamplerParameteri(id, GL_TEXTURE_WRAP_R, wrap[s->AddressW]);
    glSamplerParameteri(id, GL_TEXTURE_MAG_FILTER, (s->Filter & 4) ? GL_LINEAR : GL_NEAREST);
    const GLenum filter = (s->Filter & 16) ? GL_LINEAR_MIPMAP_NEAREST : GL_NEAREST_MIPMAP_NEAREST;
    glSamplerParameteri(id, GL_TEXTURE_MIN_FILTER, filter + ((s->Filter & 1) ? 2 : 0));
    glSamplerParameterf(id, GL_TEXTURE_MIN_LOD, s->MinLOD);
    glSamplerParameterf(id, GL_TEXTURE_MAX_LOD, s->MaxLOD);
    glSamplerParameterf(id, GL_TEXTURE_LOD_BIAS, s->MipLODBias);
    if (s->Filter & 64)
        glSamplerParameterf(id, GL_TEXTURE_MAX_ANISOTROPY, float(s->MaxAnisotropy));
    if (s->Filter & 128) {
        glSamplerParameteri(id, GL_TEXTURE_COMPARE_MODE, GL_COMPARE_REF_TO_TEXTURE);
        glSamplerParameteri(id, GL_TEXTURE_COMPARE_FUNC, ComparisonFunction(s->ComparisonFunc));
    }
    return id;
}
void BindShaderStage(const Stage &stage, GLbitfield bit, UINT base) {
    ID3D11VertexShader *shader = stage.shader;
    glUseProgramStages(renderer.pipeline, bit, GetOrCreateProgram(shader));
    if (!shader)
        return;
    for (UINT slot : shader->constants) {
        ID3D11Buffer *buffer = stage.constants[slot];
        glBindBufferBase(GL_UNIFORM_BUFFER, base + slot, buffer ? buffer->name : 0);
    }
    for (const Binding &b : shader->textures) {
        ID3D11View *v = stage.views[b.slot];
        GLuint texture = 0;
        if (v && b.buffer) {
            if (!v->alternate)
                glCreateTextures(GL_TEXTURE_BUFFER, 1, &v->alternate);
            glTextureBuffer(v->alternate, GL_R32UI, v->resource->name);
            texture = v->alternate;
        } else if (v)
            texture = GetTextureHandle(v);
        glBindTextureUnit(b.unit, texture);
        glBindSampler(b.unit, b.sampler < 16 ? GetOrCreateSampler(stage.samplers[b.sampler]) : 0);
    }
}
void BindRenderTargets(const State &s) {
    const GLuint fbo = renderer.framebuffer;
    GLenum buffers[8]{};
    UINT count = 0;
    for (UINT i = 0; i < 8; ++i) {
        AttachFramebufferView(fbo, GL_COLOR_ATTACHMENT0 + i, s.targets[i]);
        if (s.targets[i]) {
            buffers[i] = GL_COLOR_ATTACHMENT0 + i;
            count = i + 1;
        }
    }
    glNamedFramebufferDrawBuffers(fbo, count, buffers);
    glNamedFramebufferTexture(fbo, GL_DEPTH_STENCIL_ATTACHMENT, 0, 0);
    if (s.depth)
        AttachFramebufferView(fbo, DepthAttachment(s.depth), s.depth);
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, fbo);
    glEnable(GL_FRAMEBUFFER_SRGB);
    if (s.ps.shader) {
        for (UINT slot : s.ps.shader->images) {
            ID3D11View *v = s.images[slot];
            if (!v) {
                glBindImageTexture(slot, 0, 0, GL_FALSE, 0, GL_READ_WRITE, GL_R32UI);
                continue;
            }
            ID3D11Texture2D *t = dynamic_cast<ID3D11Texture2D *>(v->resource.get());
            if (t)
                glBindImageTexture(slot, t->name, 0, t->desc.ArraySize > 1, 0, GL_READ_WRITE, GetTextureFormat(t->desc.Format).storage);
            else {
                if (!v->alternate)
                    glCreateTextures(GL_TEXTURE_BUFFER, 1, &v->alternate);
                glTextureBuffer(v->alternate, GL_R32UI, v->resource->name);
                glBindImageTexture(slot, v->alternate, 0, GL_FALSE, 0, GL_READ_WRITE, GL_R32UI);
            }
        }
    }
}
void ApplyRasterDepthAndBlendState(const State &s) {
    const ID3D11RasterizerState *r = s.raster;
    const D3D11_VIEWPORT &v = s.viewport;
    glViewportIndexedf(0, v.TopLeftX, v.TopLeftY, v.Width, v.Height);
    glDepthRangef(v.MinDepth, v.MaxDepth);
    SetCapability(GL_SCISSOR_TEST, r && r->ScissorEnable);
    if (r && r->ScissorEnable) {
        const D3D11_RECT &rect = s.scissor;
        glScissor(rect.left, rect.top, std::max(0, rect.right - rect.left), std::max(0, rect.bottom - rect.top));
    }
    glPolygonMode(GL_FRONT_AND_BACK, r && r->FillMode == D3D11_FILL_WIREFRAME ? GL_LINE : GL_FILL);
    SetCapability(GL_CULL_FACE, !r || r->CullMode != D3D11_CULL_NONE);
    glFrontFace(r && r->FrontCounterClockwise ? GL_CCW : GL_CW);
    glCullFace(r && r->CullMode == D3D11_CULL_FRONT ? GL_FRONT : GL_BACK);
    SetCapability(GL_DEPTH_CLAMP, r && !r->DepthClipEnable);
    SetCapability(GL_POLYGON_OFFSET_FILL, r && r->DepthBias);
    if (r && r->DepthBias)
        glPolygonOffset(r->SlopeScaledDepthBias, float(r->DepthBias));
    const ID3D11DepthStencilState *d = s.stencil;
    SetCapability(GL_DEPTH_TEST, !d || d->DepthEnable);
    glDepthMask(!d || d->DepthWriteMask);
    glDepthFunc(d ? ComparisonFunction(d->DepthFunc) : GL_LESS);
    SetCapability(GL_STENCIL_TEST, d && d->StencilEnable);
    if (d && d->StencilEnable) {
        constexpr GLenum op[] = {GL_KEEP, GL_KEEP, GL_ZERO, GL_REPLACE, GL_INCR, GL_DECR, GL_INVERT, GL_INCR_WRAP, GL_DECR_WRAP};
        glStencilMask(d->StencilWriteMask);
        for (GLenum face : {GL_FRONT, GL_BACK}) {
            const D3D11_DEPTH_STENCIL_DESC::Face &f = face == GL_FRONT ? d->FrontFace : d->BackFace;
            glStencilFuncSeparate(face, ComparisonFunction(f.StencilFunc), s.reference, d->StencilReadMask);
            glStencilOpSeparate(face, op[f.StencilFailOp], op[f.StencilDepthFailOp], op[f.StencilPassOp]);
        }
    }
    const ID3D11BlendState *b = s.blend;
    SetCapability(GL_SAMPLE_ALPHA_TO_COVERAGE, b && b->AlphaToCoverageEnable);
    SetCapability(GL_SAMPLE_MASK, s.mask != ~0u);
    if (s.mask != ~0u)
        glSampleMaski(0, s.mask);
    glBlendColor(s.factor[0], s.factor[1], s.factor[2], s.factor[3]);
    constexpr GLenum factor[] = {GL_ZERO, GL_ZERO, GL_ONE, GL_SRC_COLOR, GL_ONE_MINUS_SRC_COLOR, GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA, GL_DST_ALPHA,
        GL_ONE_MINUS_DST_ALPHA, GL_DST_COLOR, GL_ONE_MINUS_DST_COLOR, GL_SRC_ALPHA_SATURATE, GL_ZERO, GL_ZERO, GL_CONSTANT_COLOR, GL_ONE_MINUS_CONSTANT_COLOR,
        GL_SRC1_COLOR, GL_ONE_MINUS_SRC1_COLOR, GL_SRC1_ALPHA, GL_ONE_MINUS_SRC1_ALPHA};
    constexpr GLenum op[] = {GL_FUNC_ADD, GL_FUNC_ADD, GL_FUNC_SUBTRACT, GL_FUNC_REVERSE_SUBTRACT, GL_MIN, GL_MAX};
    for (UINT i = 0; i < 8; ++i) {
        if (!s.targets[i])
            continue;
        const UINT index = b && b->IndependentBlendEnable ? i : 0;
        UINT mask = b ? b->RenderTarget[index].RenderTargetWriteMask : 15;
        glColorMaski(i, (mask & 1) != 0, (mask & 2) != 0, (mask & 4) != 0, (mask & 8) != 0);
        if (!b || !b->RenderTarget[index].BlendEnable) {
            glDisablei(GL_BLEND, i);
            continue;
        }
        glEnablei(GL_BLEND, i);
        const D3D11_BLEND_DESC::Target &rt = b->RenderTarget[index];
        glBlendFuncSeparatei(i, factor[rt.SrcBlend], factor[rt.DestBlend], factor[rt.SrcBlendAlpha], factor[rt.DestBlendAlpha]);
        glBlendEquationSeparatei(i, op[rt.BlendOp], op[rt.BlendOpAlpha]);
    }
}
void BindVertexAttributes(const State &s) {
    for (UINT i = 0; i < 16; ++i)
        glDisableVertexAttribArray(i);
    if (!s.layout)
        return;
    for (const Attribute &a : s.layout->attributes) {
        const ID3D11Buffer *b = s.vertices[a.slot];
        if (!b || !b->name)
            continue;
        Format f = GetTextureFormat(a.format);
        if (!f.storage)
            continue;
        GLenum type = f.type;
        GLint size = f.layout == GL_RGBA || f.layout == GL_RGBA_INTEGER ? 4 : f.layout == GL_RGB ? 3 : f.layout == GL_RG ? 2 : 1;
        if (f.layout == GL_BGRA)
            size = GL_BGRA;
        const UINT i = a.location;
        glBindVertexBuffer(i, b->name, s.offsets[a.slot], s.strides[a.slot]);
        glVertexBindingDivisor(i, a.divisor);
        glVertexAttribBinding(i, i);
        if (f.layout == GL_RED_INTEGER || f.layout == GL_RGBA_INTEGER)
            glVertexAttribIFormat(i, size, type, a.offset);
        else
            glVertexAttribFormat(i, size, type, type != GL_FLOAT && type != GL_HALF_FLOAT, a.offset);
        glEnableVertexAttribArray(i);
    }
}
} // namespace
void ID3D11DeviceContext::ClearDepthStencilView(ID3D11View *view, UINT flags, float depth, UINT8 stencil) {
    if (!view)
        return;
    Submit([v = Ref(view), flags, depth, stencil] {
        GLuint f = renderer.write;
        glNamedFramebufferTexture(f, GL_COLOR_ATTACHMENT0, 0, 0);
        glNamedFramebufferTexture(f, GL_DEPTH_STENCIL_ATTACHMENT, 0, 0);
        AttachFramebufferView(f, DepthAttachment(v), v);
        glDisable(GL_SCISSOR_TEST);
        glDepthMask(GL_TRUE);
        glStencilMask(255);
        if (flags & D3D11_CLEAR_DEPTH)
            glClearNamedFramebufferfv(f, GL_DEPTH, 0, &depth);
        if (flags & D3D11_CLEAR_STENCIL) {
            GLint value = stencil;
            glClearNamedFramebufferiv(f, GL_STENCIL, 0, &value);
        }
        glNamedFramebufferTexture(f, GL_DEPTH_STENCIL_ATTACHMENT, 0, 0);
    });
}
void ID3D11DeviceContext::ClearRenderTargetView(ID3D11View *view, const float *value) {
    if (!view)
        return;
    Submit([v = Ref(view), color = std::array{value[0], value[1], value[2], value[3]}] {
        glDisable(GL_SCISSOR_TEST);
        glEnable(GL_FRAMEBUFFER_SRGB);
        glColorMaski(0, 1, 1, 1, 1);
        AttachFramebufferView(renderer.write, GL_COLOR_ATTACHMENT0, v);
        glClearNamedFramebufferfv(renderer.write, GL_COLOR, 0, color.data());
    });
}
void ID3D11DeviceContext::ClearUnorderedAccessViewFloat(ID3D11View *view, const float *value) {
    if (!view)
        return;
    Submit([v = Ref(view), color = std::array{value[0], value[1], value[2], value[3]}] {
        ID3D11Texture2D *t = static_cast<ID3D11Texture2D *>(v->resource.get());
        Format f = GetTextureFormat(t->desc.Format);
        if (f.layout == GL_RED_INTEGER) {
            UINT u = UINT(color[0]);
            glClearTexImage(t->name, 0, f.layout, GL_UNSIGNED_INT, &u);
        } else
            glClearTexImage(t->name, 0, f.layout, GL_FLOAT, color.data());
        glMemoryBarrier(GL_SHADER_IMAGE_ACCESS_BARRIER_BIT);
    });
}
void ID3D11DeviceContext::SubmitDraw(bool indexed, UINT count, UINT instances, UINT first, int base, UINT start) {
    if (!count || !instances || !state.vs.shader)
        return;
    Submit([s = state, indexed, count, instances, first, base, start] {
        BindRenderTargets(s);
        ApplyRasterDepthAndBlendState(s);
        BindShaderStage(s.vs, GL_VERTEX_SHADER_BIT, 0);
        BindShaderStage(s.ps, GL_FRAGMENT_SHADER_BIT, 16);
        BindVertexAttributes(s);
        GLenum mode = s.topology == D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST ? GL_TRIANGLES :
            s.topology == D3D11_PRIMITIVE_TOPOLOGY_LINELIST               ? GL_LINES :
                                                                            GL_TRIANGLE_STRIP;
        if (indexed) {
            if (!s.indices || !s.indices->name)
                return;
            glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, s.indices->name);
            const bool shortIndex = s.indexFormat == DXGI_FORMAT_R16_UINT;
            const uintptr_t offset = s.indexOffset + first * (shortIndex ? 2u : 4u);
            glDrawElementsInstancedBaseVertexBaseInstance(
                mode, count, shortIndex ? GL_UNSIGNED_SHORT : GL_UNSIGNED_INT, reinterpret_cast<const void *>(offset), instances, base, start);
        } else
            glDrawArrays(mode, first, count);
        if (s.ps.shader && !s.ps.shader->images.empty())
            glMemoryBarrier(GL_SHADER_IMAGE_ACCESS_BARRIER_BIT | GL_TEXTURE_FETCH_BARRIER_BIT | GL_TEXTURE_UPDATE_BARRIER_BIT);
    });
}
void ID3D11DeviceContext::Draw(UINT count, UINT first) {
    SubmitDraw(false, count, 1, first, 0, 0);
}
void ID3D11DeviceContext::DrawIndexed(UINT count, UINT first, int base) {
    SubmitDraw(true, count, 1, first, base, 0);
}
void ID3D11DeviceContext::DrawIndexedInstanced(UINT count, UINT instances, UINT first, int base, UINT start) {
    SubmitDraw(true, count, instances, first, base, start);
}
