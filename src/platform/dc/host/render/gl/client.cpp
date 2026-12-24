#include "client.hpp"
#include "platform/dc/host/render/host_mt7.h"
#include <cstdlib>
#include <cstring>

namespace shenmue::host::gl {
namespace {
std::vector<std::uint8_t> pending;
Capture captured;
std::uint32_t nextTexture;

bool AppendBytes(const void *data, std::size_t bytes) {
    if (bytes > MaximumFrameBytes || pending.size() > MaximumFrameBytes - bytes)
        return false;
    const std::size_t offset = pending.size();
    pending.resize(offset + bytes);
    if (bytes)
        std::memcpy(pending.data() + offset, data, bytes);
    return true;
}
bool AppendCommand(Command command, const void *data, std::size_t bytes) {
    if (bytes > MaximumFrameBytes - sizeof(Header) || pending.size() > MaximumFrameBytes - sizeof(Header) - bytes)
        return false;
    const Header header{command, static_cast<std::uint32_t>(bytes)};
    return AppendBytes(&header, sizeof(header)) && AppendBytes(data, bytes);
}
} // namespace

std::uint32_t CreateTexture(const std::vector<native_texture::Level> &levels) {
    if (levels.empty())
        return 0;
    std::size_t bytes = sizeof(Texture);
    for (const native_texture::Level &level : levels) {
        if (!level.width || !level.height || level.rgba.size() != std::size_t(level.width) * level.height * 4 || bytes > MaximumFrameBytes - sizeof(Mip) ||
            level.rgba.size() > MaximumFrameBytes - bytes - sizeof(Mip))
            return 0;
        bytes += sizeof(Mip) + level.rgba.size();
    }
    if (bytes > MaximumFrameBytes - sizeof(Header) || pending.size() > MaximumFrameBytes - sizeof(Header) - bytes)
        return 0;
    const Texture texture{++nextTexture, static_cast<std::uint32_t>(levels.size())};
    const Header header{Command::Texture, static_cast<std::uint32_t>(bytes)};
    if (!AppendBytes(&header, sizeof(header)) || !AppendBytes(&texture, sizeof(texture)))
        return 0;
    for (const native_texture::Level &level : levels) {
        const Mip mip{level.width, level.height, static_cast<std::uint32_t>(level.rgba.size())};
        if (!AppendBytes(&mip, sizeof(mip)) || !AppendBytes(level.rgba.data(), level.rgba.size()))
            return 0;
    }
    return texture.id;
}
void ReleaseTexture(std::uint32_t texture) {
    if (!AppendCommand(Command::DeleteTexture, &texture, sizeof(texture)))
        std::abort();
}
bool SubmitDraw(const Draw &draw, const Fog &fog, const S2HostMT7Vertex *vertices) {
    const std::size_t bytes = sizeof(draw) + sizeof(fog) + std::size_t(draw.count) * sizeof(*vertices);
    if (bytes > MaximumFrameBytes - sizeof(Header) || pending.size() > MaximumFrameBytes - sizeof(Header) - bytes)
        return false;
    const Header header{Command::Draw, static_cast<std::uint32_t>(bytes)};
    return AppendBytes(&header, sizeof(header)) && AppendBytes(&draw, sizeof(draw)) && AppendBytes(&fog, sizeof(fog)) &&
        AppendBytes(vertices, std::size_t(draw.count) * sizeof(*vertices));
}
bool BeginShadows() {
    return AppendCommand(Command::BeginShadows, nullptr, 0);
}
bool SubmitModifier(const Modifier &modifier, const S2HostMT7Vertex *vertices) {
    const std::size_t bytes = sizeof(modifier) + std::size_t(modifier.count) * sizeof(*vertices);
    if (bytes > MaximumFrameBytes - sizeof(Header) || pending.size() > MaximumFrameBytes - sizeof(Header) - bytes)
        return false;
    const Header header{Command::Modifier, static_cast<std::uint32_t>(bytes)};
    return AppendBytes(&header, sizeof(header)) && AppendBytes(&modifier, sizeof(modifier)) &&
        AppendBytes(vertices, std::size_t(modifier.count) * sizeof(*vertices));
}
bool BeginTranslucentSort() {
    return AppendCommand(Command::BeginSort, nullptr, 0);
}
bool EndTranslucentSort() {
    return AppendCommand(Command::EndSort, nullptr, 0);
}
void ClearFrame(std::uint32_t colour) {
    if (!AppendCommand(Command::Clear, &colour, sizeof(colour)))
        std::abort();
}
bool PresentFrame(bool readback) {
    const std::uint32_t requested = readback;
    if (!AppendCommand(Command::Present, &requested, sizeof(requested)))
        return false;
    const bool ok = RenderFrame(pending, readback ? &captured : nullptr);
    pending.clear();
    return ok;
}
const std::vector<std::uint8_t> &CapturedPixels(unsigned &width, unsigned &height) {
    width = captured.image.width;
    height = captured.image.height;
    return captured.pixels;
}
} // namespace shenmue::host::gl
