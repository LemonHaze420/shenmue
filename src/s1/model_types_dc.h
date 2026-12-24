#if !defined(__cplusplus) && !defined(SHENMUE_S1_MODEL_TYPES_DC_HPP)
#define SHENMUE_S1_MODEL_TYPES_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "common/math_dc.h"
#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

struct BuiltInModelVertex {
    Vector3 position;
    Vector3 normal;
};
struct BuiltInModel {
    uint32_t flags;
    BuiltInModelVertex *vertices;
    int32_t vertexCount;
    uint16_t *polygons;
    Vector3 centre;
    float radius;
};



#endif

#endif
