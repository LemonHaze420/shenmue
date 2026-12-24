#pragma once
#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <vector>

namespace host_draw_queue {
struct Draw {
    std::array<unsigned, 20> material;
    std::size_t firstVertex;
    unsigned count, primitive;
    float alpha, width, height;
    std::array<int, 4> pixelClip;
    unsigned list, cursor, autoSort;
    bool decoded;
};

class Queue {
  public:
    bool Append(const unsigned *material, const S2HostMT7Vertex *vertices, unsigned count, unsigned primitive, float alpha, float width, float height,
        const int *pixelClip, unsigned cursor, bool decoded, unsigned autoSort, const S2HostMT7Vertex *alternate = nullptr) {
        const unsigned list = material[0] >> 24 & 7U;
        if (list != 0 && list != 2 && list != 4)
            return false;
        if (((material[0] & 64U) != 0) != (alternate != nullptr))
            return false;
        Draw draw = {};
        std::memcpy(draw.material.data(), material, sizeof(draw.material));
        draw.firstVertex = vertices_.size();
        draw.count = count;
        draw.primitive = primitive;
        draw.alpha = alpha;
        draw.width = width;
        draw.height = height;
        std::copy(pixelClip, pixelClip + 4, draw.pixelClip.begin());
        draw.list = list;
        draw.cursor = cursor;
        draw.decoded = decoded;
        draw.autoSort = autoSort;
        vertices_.insert(vertices_.end(), vertices, vertices + count);
        if (alternate)
            vertices_.insert(vertices_.end(), alternate, alternate + count);
        draws_.push_back(draw);
        return true;
    }

    template <class Submit> bool Flush(Submit submit) {
        return Flush(submit, []() { return true; });
    }

    template <class Submit, class OpaqueComplete> bool Flush(Submit submit, OpaqueComplete opaqueComplete) {
        return Flush(submit, opaqueComplete, []() { return true; });
    }
    template <class Submit, class OpaqueComplete, class TranslucentComplete>
    bool Flush(Submit submit, OpaqueComplete opaqueComplete, TranslucentComplete translucentComplete) {
        std::stable_sort(draws_.begin(), draws_.end(), [](const Draw &a, const Draw &b) {
            const unsigned rankA = a.list == 0 ? 0 : a.list == 4 ? 1 : 2;
            const unsigned rankB = b.list == 0 ? 0 : b.list == 4 ? 1 : 2;
            if (rankA != rankB)
                return rankA < rankB;
            if (a.cursor != b.cursor)
                return a.cursor < b.cursor;
            return a.decoded && !b.decoded;
        });
        bool result = true, opaqueDone = false;
        for (const auto &draw : draws_) {
            if (draw.list == 2 && !opaqueDone) {
                result = opaqueComplete();
                opaqueDone = true;
                if (!result)
                    break;
            }
            if (!submit(draw, vertices_.data() + draw.firstVertex)) {
                result = false;
                break;
            }
        }
        if (result && !opaqueDone)
            result = opaqueComplete();
        if (result)
            result = translucentComplete();
        Clear();
        return result;
    }

    void Clear() {
        draws_.clear();
        vertices_.clear();
    }
    std::size_t Size() const {
        return draws_.size();
    }
    const std::vector<Draw> &Draws() const {
        return draws_;
    }

  private:
    std::vector<Draw> draws_;
    std::vector<S2HostMT7Vertex> vertices_;
};
} // namespace host_draw_queue
