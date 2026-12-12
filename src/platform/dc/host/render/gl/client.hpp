#pragma once

#include "renderer.hpp"
#include "platform/dc/host/render/native_texture_views.hpp"

struct S2HostMT7Vertex;

namespace shenmue::host::gl {
std::uint32_t CreateTexture(const std::vector<native_texture::Level> &levels);
void ReleaseTexture(std::uint32_t texture);
bool SubmitDraw(const Draw &draw, const Fog &fog, const S2HostMT7Vertex *vertices);
bool BeginShadows();
bool SubmitModifier(const Modifier &modifier, const S2HostMT7Vertex *vertices);
bool BeginTranslucentSort();
bool EndTranslucentSort();
void ClearFrame(std::uint32_t colour);
bool PresentFrame(bool readback = false);
const std::vector<std::uint8_t> &CapturedPixels(unsigned &width, unsigned &height);
} // namespace shenmue::host::gl
