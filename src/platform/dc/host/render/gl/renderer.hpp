#pragma once

#include "protocol.hpp"
#include <vector>

namespace shenmue::host::gl {
struct Capture {
    Image image{};
    std::vector<std::uint8_t> pixels;
};

bool OpenRenderer(const char *title);
bool IsRendererReady();
void CloseRenderer();
bool RenderFrame(std::vector<std::uint8_t> &commands, Capture *capture);
} // namespace shenmue::host::gl
