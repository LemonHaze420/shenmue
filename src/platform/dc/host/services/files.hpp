#pragma once

#include <cstdint>
#include <vector>

namespace shenmue::host {
struct DiscSystemId {
    std::int32_t number, count;
    char product[16];
};
} // namespace shenmue::host

extern "C" {
void dc_host_set_disc_root(const wchar_t *path);
int dc_host_read_afs(long partition, long entry, std::vector<std::uint8_t> *data);
}
