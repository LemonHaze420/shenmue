#include "renderer.hpp"
#include "socket.hpp"
#include "platform/host.hpp"
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <stdexcept>
#include <unistd.h>

namespace shenmue::host::gl {
namespace {
void Require(bool condition, const char *message) {
    if (!condition)
        throw std::runtime_error(message);
}
Input PollInput() {
    InputSnapshot snapshot{};
    shenmue::host::PollInput(snapshot);
    Input input{};
    std::copy(snapshot.keys.begin(), snapshot.keys.end(), input.keys);
    for (unsigned index = 0; index < 4; ++index) {
        const auto &controller = snapshot.controllers[index];
        input.controllers[index] = {controller.buttons, controller.leftX, controller.leftY, controller.rightX, controller.rightY, controller.leftTrigger,
            controller.rightTrigger, controller.connected, 0};
    }
    input.mouseX = snapshot.mouseX;
    input.mouseY = snapshot.mouseY;
    input.width = snapshot.width;
    input.height = snapshot.height;
    input.leftClicks = snapshot.leftClicks;
    input.wheel = snapshot.wheel;
    input.flags = unsigned(snapshot.focused) | (unsigned(snapshot.changed) << 1) | (unsigned(QuitRequested()) << 2);
    return input;
}
} // namespace

int RunRenderer(int argc, char **argv) {
    int descriptor = -1;
    const char *title = "Shenmue";
    for (int index = 1; index < argc; ++index) {
        if (std::strcmp(argv[index], "--fd") == 0 && index + 1 < argc) {
            char *end;
            const long value = std::strtol(argv[++index], &end, 10);
            Require(!*end && value >= 0 && value <= std::numeric_limits<int>::max(), "Invalid renderer socket");
            descriptor = static_cast<int>(value);
        } else if (std::strcmp(argv[index], "--title") == 0 && index + 1 < argc)
            title = argv[++index];
        else
            throw std::runtime_error("Invalid renderer arguments");
    }
    Require(descriptor >= 0, "Missing renderer socket");
    if (!OpenRenderer(title))
        return 1;
    unsigned version = ProtocolVersion;
    Input input = PollInput();
    Require(TransferSocketData(descriptor, &version, sizeof(version), true) && TransferSocketData(descriptor, &input, sizeof(input), true),
        "Game connection closed");
    unsigned bytes;
    std::vector<unsigned char> data;
    while (TransferSocketData(descriptor, &bytes, sizeof(bytes), false)) {
        Require(bytes && bytes <= MaximumFrameBytes, "Invalid frame size");
        data.resize(bytes);
        Require(TransferSocketData(descriptor, data.data(), data.size(), false), "Truncated frame");
        Capture capture;
        if (!RenderFrame(data, &capture))
            return 1;
        input = PollInput();
        Require(TransferSocketData(descriptor, &input, sizeof(input), true), "Game connection closed");
        if (!capture.pixels.empty()) {
            Require(TransferSocketData(descriptor, &capture.image, sizeof(capture.image), true) &&
                    TransferSocketData(descriptor, capture.pixels.data(), capture.pixels.size(), true),
                "Capture connection closed");
        }
    }
    close(descriptor);
    return 0;
}
} // namespace shenmue::host::gl
int main(int argc, char **argv) {
    try {
        return shenmue::host::gl::RunRenderer(argc, argv);
    } catch (const std::exception &error) {
        std::fprintf(stderr, "OpenGL renderer: %s\n", error.what());
        return 1;
    }
}
