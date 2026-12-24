#pragma once
#if !defined(SHENMUE_GFX_OPENGL)
#include <d3d11.h>
#endif

struct S2HostMT7Vertex;
constexpr unsigned S2ShadowCoverage = 1;
constexpr unsigned S2ShadowParity = 2;
constexpr unsigned S2ShadowReceiver = 128;

extern "C" int s2_host_submit_modifier(
    unsigned list, unsigned pcw, unsigned isp, const S2HostMT7Vertex *vertices, unsigned count, unsigned width, unsigned height, const int *clip);
extern "C" int s2_host_shadow_begin_frame(void *context);
extern "C" int s2_host_shadow_accumulate(void *device, void *context);
extern "C" int s2_host_shadow_has_geometry();
extern "C" void s2_host_shadow_end_frame();

#if !defined(SHENMUE_GFX_OPENGL)
inline void S2ShadowReceiverState(D3D11_DEPTH_STENCIL_DESC &state, unsigned pcw, bool shaded) {
    const unsigned list = pcw >> 24 & 7U;
    state.StencilEnable = list == 0 || list == 4;
    state.StencilReadMask = shaded ? S2ShadowCoverage | S2ShadowReceiver : 255;
    state.StencilWriteMask = shaded ? 0 : S2ShadowReceiver;
    state.FrontFace.StencilFunc = shaded ? D3D11_COMPARISON_EQUAL : D3D11_COMPARISON_ALWAYS;
    state.FrontFace.StencilFailOp = D3D11_STENCIL_OP_KEEP;
    state.FrontFace.StencilDepthFailOp = D3D11_STENCIL_OP_KEEP;
    state.FrontFace.StencilPassOp = shaded ? D3D11_STENCIL_OP_KEEP : D3D11_STENCIL_OP_REPLACE;
    state.BackFace = state.FrontFace;
    if (shaded) {
        state.DepthFunc = D3D11_COMPARISON_EQUAL;
        state.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
    }
}

#endif
extern "C" float s2_host_shadow_maximum_depth();
extern "C" void s2_host_shadow_depth_scale(float value);
