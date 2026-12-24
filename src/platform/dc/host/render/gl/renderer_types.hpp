#pragma once

#include <GL/gl.h>
#include <cstddef>

namespace shenmue::host::gl {
namespace {

struct TextureResource {
    GLuint object;
    unsigned levels;
};

struct GatherDraw {
    const void *data;
    std::size_t bytes;
};

} // namespace
} // namespace shenmue::host::gl
