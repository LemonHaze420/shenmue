#pragma once

#include "shenmue.h"
#include <cstdint>
#include <cstring>

namespace shenmue {
namespace s2 {

#if SHENMUE_S2_GCC295
template <int Count> inline void ClearWords(std::byte *bytes) {
    ClearWords<Count - 1>(bytes);
    const std::uint32_t zero = 0;
    std::uint32_t *word = reinterpret_cast<std::uint32_t *>(bytes + (Count - 1) * sizeof(zero));
    __builtin_memcpy(word, &zero, sizeof(zero));
}

template <> inline void ClearWords<0>(std::byte *) {
}
#endif

template <typename T> inline void ClearRecord(T &record) {
#if SHENMUE_S2_GCC295
    typedef char WordSize[(sizeof(T) % sizeof(std::uint32_t) == 0) ? 1 : -1];
    ClearWords<sizeof(T) / sizeof(std::uint32_t)>(reinterpret_cast<std::byte *>(&record));
#else
    std::memset(static_cast<void *>(&record), 0, sizeof(record));
#endif
}

} // namespace s2
} // namespace shenmue
