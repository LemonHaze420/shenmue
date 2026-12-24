#pragma once
#include <d3d11.h>
namespace native_material {
inline D3D11_BLEND Factor(unsigned instruction, bool destination, bool alpha) {
    static const D3D11_BLEND common[8] = {D3D11_BLEND_ZERO, D3D11_BLEND_ONE, D3D11_BLEND_DEST_COLOR, D3D11_BLEND_INV_DEST_COLOR, D3D11_BLEND_SRC_ALPHA,
        D3D11_BLEND_INV_SRC_ALPHA, D3D11_BLEND_DEST_ALPHA, D3D11_BLEND_INV_DEST_ALPHA};
    if (instruction == 2 || instruction == 3) {
        if (alpha)
            return destination ? (instruction == 2 ? D3D11_BLEND_SRC_ALPHA : D3D11_BLEND_INV_SRC_ALPHA) :
                                 (instruction == 2 ? D3D11_BLEND_DEST_ALPHA : D3D11_BLEND_INV_DEST_ALPHA);
        if (destination)
            return instruction == 2 ? D3D11_BLEND_SRC_COLOR : D3D11_BLEND_INV_SRC_COLOR;
    }
    return common[instruction & 7U];
}
inline void Blend(D3D11_BLEND_DESC &description, unsigned pcw, unsigned tsp) {
    auto &target = description.RenderTarget[0];
    const unsigned source = tsp >> 29U, destination = tsp >> 26U & 7U;
    target.BlendEnable = (pcw >> 24U & 7U) == 2U;
    target.SrcBlend = Factor(source, false, false);
    target.DestBlend = Factor(destination, true, false);
    target.BlendOp = D3D11_BLEND_OP_ADD;
    target.SrcBlendAlpha = Factor(source, false, true);
    target.DestBlendAlpha = Factor(destination, true, true);
    target.BlendOpAlpha = D3D11_BLEND_OP_ADD;
    target.RenderTargetWriteMask = 15;
}
} // namespace native_material
