#include "renderer.hpp"
#include "socket.hpp"
#include "platform/host.hpp"
#include <array>
#include <cerrno>
#include <csignal>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <spawn.h>
#include <string>
#include <sys/wait.h>
#include <unistd.h>

extern char **environ;

namespace shenmue::host::gl {
namespace {
int descriptor = -1;
pid_t process = -1;
Input input{};
bool quit;
} // namespace

bool OpenRenderer(const char *title) {
    if (descriptor >= 0)
        return true;
    std::array<char, 4096> executable{};
    const ssize_t length = readlink("/proc/self/exe", executable.data(), executable.size() - 1);
    if (length <= 0 || static_cast<std::size_t>(length) >= executable.size() - 1)
        return false;
    char *leaf = std::strrchr(executable.data(), '/');
    if (!leaf)
        return false;
    const std::string renderer(executable.data(), static_cast<std::size_t>(leaf + 1 - executable.data()));
    const std::string path = renderer + RendererFilename;
    int sockets[2];
    if (socketpair(AF_UNIX, SOCK_STREAM | SOCK_CLOEXEC, 0, sockets))
        return false;
    posix_spawn_file_actions_t actions;
    if (posix_spawn_file_actions_init(&actions)) {
        close(sockets[0]);
        close(sockets[1]);
        return false;
    }
    posix_spawn_file_actions_adddup2(&actions, sockets[1], 3);
    if (sockets[0] != 3)
        posix_spawn_file_actions_addclose(&actions, sockets[0]);
    if (sockets[1] != 3)
        posix_spawn_file_actions_addclose(&actions, sockets[1]);
    std::vector<char *> environment;
    for (char **entry = environ; *entry; ++entry) {
        if (std::strncmp(*entry, "LD_LIBRARY_PATH=", 16) && std::strncmp(*entry, "LD_PRELOAD=", 11))
            environment.push_back(*entry);
    }
    environment.push_back(nullptr);
    const char *arguments[] = {path.c_str(), "--fd", "3", "--title", title, nullptr};
    const int result = posix_spawn(&process, path.c_str(), &actions, nullptr, const_cast<char **>(arguments), environment.data());
    posix_spawn_file_actions_destroy(&actions);
    close(sockets[1]);
    if (result) {
        close(sockets[0]);
        process = -1;
        std::fprintf(stderr, "Could not start %s: %s\n", RendererFilename, std::strerror(result));
        return false;
    }
    descriptor = sockets[0];
    std::uint32_t version = 0;
    if (!TransferSocketData(descriptor, &version, sizeof(version), false) || version != ProtocolVersion ||
        !TransferSocketData(descriptor, &input, sizeof(input), false)) {
        CloseRenderer();
        return false;
    }
    std::atexit(CloseRenderer);
    return true;
}
bool IsRendererReady() {
    return descriptor >= 0;
}
void CloseRenderer() {
    if (descriptor >= 0) {
        shutdown(descriptor, SHUT_RDWR);
        close(descriptor);
        descriptor = -1;
    }
    if (process > 0) {
        int status;
        for (unsigned attempt = 0; attempt < 500; ++attempt) {
            const pid_t done = waitpid(process, &status, WNOHANG);
            if (done == process || (done < 0 && errno != EINTR)) {
                process = -1;
                return;
            }
            usleep(10000);
        }
        kill(process, SIGTERM);
        while (waitpid(process, &status, 0) < 0 && errno == EINTR) {
        }
        process = -1;
    }
}

bool RenderFrame(std::vector<std::uint8_t> &commands, Capture *capture) {
    auto bytes = static_cast<std::uint32_t>(commands.size());
    if (!TransferSocketData(descriptor, &bytes, sizeof(bytes), true) || !TransferSocketData(descriptor, commands.data(), bytes, true) ||
        !TransferSocketData(descriptor, &input, sizeof(input), false))
        return false;
    if (capture) {
        Image &image = capture->image;
        if (!TransferSocketData(descriptor, &image, sizeof(image), false) || !image.width || !image.height || image.bytes > MaximumFrameBytes ||
            std::uint64_t(image.width) * image.height * 4 != image.bytes)
            return false;
        capture->pixels.resize(image.bytes);
        if (!TransferSocketData(descriptor, capture->pixels.data(), image.bytes, false))
            return false;
    }
    return true;
}
} // namespace shenmue::host::gl

namespace shenmue::host {
bool Initialize() {
    return true;
}
void PollInput(InputSnapshot &result, bool consumeEvents) {
    const gl::Input &source = gl::input;
    result = {};
    for (std::size_t index = 0; index < result.keys.size(); ++index)
        result.keys[index] = source.keys[index] != 0;
    for (std::size_t index = 0; index < result.controllers.size(); ++index)
        ReadController(index, result.controllers[index]);
    result.mouseX = source.mouseX;
    result.mouseY = source.mouseY;
    result.width = source.width;
    result.height = source.height;
    result.leftClicks = source.leftClicks;
    result.wheel = source.wheel;
    result.focused = (source.flags & 1U) != 0;
    result.changed = (source.flags & 2U) != 0;
    if (consumeEvents) {
        gl::input.leftClicks = 0;
        gl::input.wheel = 0;
        gl::input.flags &= ~2U;
    }
}
void ReadController(std::size_t index, Controller &controller) {
    controller = {};
    if (index >= ControllerCount)
        return;
    const gl::Controller &source = gl::input.controllers[index];
    controller.connected = source.connected != 0;
    controller.buttons = static_cast<std::uint16_t>(source.buttons);
    controller.leftTrigger = source.leftTrigger;
    controller.rightTrigger = source.rightTrigger;
    controller.leftX = source.leftX;
    controller.leftY = source.leftY;
    controller.rightX = source.rightX;
    controller.rightY = source.rightY;
}
void RequestQuit() {
    gl::quit = true;
}
bool QuitRequested() {
    return gl::quit || (gl::input.flags & 4U) != 0;
}
} // namespace shenmue::host
