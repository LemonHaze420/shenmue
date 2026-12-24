#pragma once

#include <cerrno>
#include <cstddef>
#include <cstdint>
#include <sys/socket.h>

namespace shenmue::host::gl {
inline bool TransferSocketData(int descriptor, void *data, std::size_t bytes, bool output) {
    std::uint8_t *position = static_cast<std::uint8_t *>(data);
    while (bytes) {
        const ssize_t count = output ? send(descriptor, position, bytes, MSG_NOSIGNAL) : recv(descriptor, position, bytes, 0);
        if (count < 0 && errno == EINTR)
            continue;
        if (count <= 0)
            return false;
        position += count;
        bytes -= static_cast<std::size_t>(count);
    }
    return true;
}
} // namespace shenmue::host::gl
