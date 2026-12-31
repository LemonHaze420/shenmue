#pragma once
#include "flat_vertices.hpp"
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
        triangles_.clear();
        // Shadow and transparency replays keep vertex pointers until the end of the pass.
        triangles_.reserve(vertices_.size() * 3);
        bool result = true, opaqueDone = false;
        for (std::size_t i = 0; i < draws_.size();) {
            Draw &draw = draws_[i];
            if (draw.list == 2 && !opaqueDone) {
                result = opaqueComplete();
                opaqueDone = true;
                if (!result)
                    break;
            }
            const auto *vertices = BatchVertices(i);
            if (!submit(draw, vertices)) {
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
    static bool CanBatch(const Draw &a, const Draw &b) {
        if ((a.material[0] & 64U) || !native_flat::CanExpand(a.count, a.primitive) || !native_flat::CanExpand(b.count, b.primitive))
            return false;
        return std::equal(a.material.begin(), a.material.begin() + 4, b.material.begin()) && a.autoSort == b.autoSort && a.alpha == b.alpha &&
            a.width == b.width && a.height == b.height && a.pixelClip == b.pixelClip;
    }

    const S2HostMT7Vertex *BatchVertices(std::size_t &next) {
        const auto begin = next++;
        Draw &draw = draws_[begin];
        while (next < draws_.size() && CanBatch(draw, draws_[next]))
            ++next;
        if (next == begin + 1)
            return vertices_.data() + draw.firstVertex;

        const auto first = triangles_.size();
        for (auto i = begin; i < next; ++i) {
            const auto &part = draws_[i];
            native_flat::Expand(vertices_.data() + part.firstVertex, part.count, part.primitive, triangles_, false);
        }
        draw.count = static_cast<unsigned>(triangles_.size() - first);
        draw.primitive |= 8U;
        return triangles_.data() + first;
    }

    std::vector<Draw> draws_;
    std::vector<S2HostMT7Vertex> vertices_;
    std::vector<S2HostMT7Vertex> triangles_;
};
} // namespace host_draw_queue
