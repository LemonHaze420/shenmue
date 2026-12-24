#if !defined(__cplusplus) && !defined(SHENMUE_S1_FLAGS_HPP)
#define SHENMUE_S1_FLAGS_HPP
#include "shenmue_dc.h"

#include <stdbool.h>
#include <stdint.h>

enum ShenmueFlag SHEN_ENUM_BASE(uint16_t) {
#define SHENMUE_S1_FLAG(name, value) SHENMUE_FLAG_##name = value,
#include "common/script_catalogue_dc.def"
#undef SHENMUE_S1_FLAG
    ShenmueFlag_EnumEnd
};

#endif
