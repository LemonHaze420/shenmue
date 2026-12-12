#pragma once

#include <cstddef>
#include <cstdint>

namespace shenmue::host::gl {
inline constexpr std::uint32_t ProtocolVersion = 1;
inline constexpr std::uint32_t MaximumFrameBytes = 256U * 1024U * 1024U;
inline constexpr const char *RendererFilename = "shenmue-gl";

enum class Command : std::uint32_t { Texture, DeleteTexture, Draw, Clear, Present, BeginShadows, Modifier, BeginSort, EndSort, Stop };

struct Header {
    Command command;
    std::uint32_t bytes;
};
struct Texture {
    std::uint32_t id, levels;
};
struct Mip {
    std::uint32_t width, height, bytes;
};
struct DrawConstants {
    float width, height, alpha;
    std::uint32_t flags, punchAlphaRef;
    float shadowScale, depthScale;
    std::uint32_t tsp;
};
struct Fog {
    float colour[4], vertexColour[4], table[128], minimum[4], maximum[4];
};
struct Draw {
    DrawConstants constants;
    std::uint32_t texture, count, primitive, pcw, isp, submission, shaded;
    std::int32_t clip[4];
};
struct Modifier {
    std::uint32_t pcw, isp, width, height, count;
    std::int32_t clip[4];
    float depthScale;
};
struct Controller {
    std::uint32_t buttons;
    std::int16_t leftX, leftY, rightX, rightY;
    std::uint8_t leftTrigger, rightTrigger, connected, reserved;
};
struct Input {
    std::uint8_t keys[264];
    Controller controllers[4];
    std::int32_t mouseX, mouseY, width, height, leftClicks;
    float wheel;
    std::uint32_t flags;
};
struct Image {
    std::uint32_t width, height, bytes;
};
static_assert(sizeof(Header) == 8 && sizeof(DrawConstants) == 32 && sizeof(Fog) == 576);
static_assert(sizeof(Draw) == 76 && sizeof(Modifier) == 40);
static_assert(sizeof(Controller) == 16 && sizeof(Input) == 356 && sizeof(Image) == 12);
} // namespace shenmue::host::gl
