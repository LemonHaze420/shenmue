#pragma once
#include <vector>

namespace native_flat {
inline bool Expand(const S2HostMT7Vertex *vertices, unsigned count, unsigned primitive, std::vector<S2HostMT7Vertex> &output) {
    const bool list = (primitive & 8U) != 0;
    if (count < 3 || (list && count % 3))
        return false;
    const unsigned triangles = list ? count / 3 : count - 2;
    output.reserve(static_cast<std::size_t>(triangles) * 3);
    for (unsigned triangle = 0; triangle < triangles; ++triangle) {
        unsigned a = list ? triangle * 3 : triangle;
        unsigned b = a + 1;
        const unsigned c = a + 2;
        if (!list && (triangle & 1U)) {
            const unsigned swap = a;
            a = b;
            b = swap;
        }
        const unsigned indices[3] = {a, b, c};
        for (unsigned index : indices) {
            S2HostMT7Vertex vertex = vertices[index];
            vertex.diffuse = vertices[c].diffuse;
            vertex.specular = vertices[c].specular;
            output.push_back(vertex);
        }
    }
    return true;
}
} // namespace native_flat
