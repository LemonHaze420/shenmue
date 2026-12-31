#pragma once
#include "host_mt7.h"
#include <vector>

namespace native_flat {
inline bool CanExpand(unsigned count, unsigned primitive) {
    return count >= 3 && (!(primitive & 8U) || count % 3 == 0);
}
inline bool Expand(const S2HostMT7Vertex *vertices, unsigned count, unsigned primitive, std::vector<S2HostMT7Vertex> &output, bool flat = true) {
    if (!CanExpand(count, primitive))
        return false;
    const bool list = (primitive & 8U) != 0;
    if (list && !flat) {
        output.insert(output.end(), vertices, vertices + count);
        return true;
    }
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
            if (flat) {
                vertex.diffuse = vertices[c].diffuse;
                vertex.specular = vertices[c].specular;
            }
            output.push_back(vertex);
        }
    }
    return true;
}
} // namespace native_flat
