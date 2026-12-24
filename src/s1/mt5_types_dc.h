#if !defined(__cplusplus) && !defined(SHENMUE_S1_MT5_TYPES_HPP)
#define SHENMUE_S1_MT5_TYPES_HPP
#include "common/math_dc.h"

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

#pragma pack(push, 1)
struct Mt5RuntimeNode {
    uint16_t nodeKind;
    uint16_t nodeFlags;
    int32_t sceneBindingOffset;
    Vector3i rotation;
    Vector3 scale;
    Vector3 position;
    int32_t childOffset;
    int32_t siblingOffset;
    int32_t parentOffset;
    int32_t transformOffset;
    int32_t attachmentOffset;
};
#pragma pack(pop)











#endif
