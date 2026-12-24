#pragma once
#include <cstdint>
struct S2HostMT7Vertex {
    float x, y, z, rhw, u, v;
    std::uint32_t diffuse, specular;
};
static_assert(sizeof(S2HostMT7Vertex) == 32, "Host MT7 vertex ABI");
extern "C" int s2_host_submit_mt7(
    const std::uint32_t *material20, const S2HostMT7Vertex *vertices, std::uint32_t count, std::uint32_t primitiveFlags, float alpha);
