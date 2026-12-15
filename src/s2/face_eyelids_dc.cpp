#include "s2/face_controller_dc.hpp"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "platform/dc/sdk.hpp"
#include <cmath>

namespace shenmue { namespace s2 {

// @verified - d
static void SnapshotFacialEyelidTarget(FacialMorphVertex &vertex, float duration) {
    float *first = &vertex.start.x;
    float *second = &vertex.position->x;
    if (duration != 0.0f) {
        *first++ = *second++;
        *first++ = *second++;
        *first++ = *second++;
    } else {
        *first++ = *second++;
        *first++ = *second++;
        *first++ = *second++;
        first = &vertex.target.x;
        second = &vertex.position->x;
        *second++ = *first++;
        *second++ = *first++;
        *second++ = *first++;
    }
}

// @verified - d
void SnapshotFacialTarget(FacialMorphVertex &vertex, float duration) {
    float *first = &vertex.start.x;
    float *second = &vertex.position->x;
    if (duration != 0.0f) {
        *first++ = *second++;
        *first++ = *second++;
        *first++ = *second++;
    } else {
        *first++ = *second++;
        *first++ = *second++;
        *first++ = *second++;
        first = &vertex.target.x;
        second = &vertex.position->x;
        *second++ = *first++;
        *second++ = *first++;
        *second++ = *first++;
    }
}

void PrepareOuterEyelids(FacialModelData &face, float duration, float first, float second) {
    float curves[2];
    float limit = 0.3f;
    curves[0] = limit;
    if (limit > first)
        curves[0] = first;
    limit = 0.3f;
    curves[1] = limit;
    if (limit > second)
        curves[1] = second;
    if (face.shapeCoefficients[29] != 0.0f) {
        if (first < 0.8f) {
            first += face.shapeCoefficients[29];
            if (first > 0.8f)
                first = 0.8f;
        }
        if (second < 0.8f) {
            second += face.shapeCoefficients[29];
            if (second > 0.8f)
                second = 0.8f;
        }
    }
    first *= face.shapeCoefficients[2] * 0.0024f;
    second *= face.shapeCoefficients[3] * 0.0024f;
    FacialMorphVertex *vertex;
    std::int32_t count, index;
    float curve, position, sine;
    switch (face.upperExpression) {
    case 2:
        curves[0] *= face.shapeCoefficients[2] * 0.0048f;
        curves[1] *= face.shapeCoefficients[3] * 0.0048f;
        if ((count = face.groups[1].count) != 0) {
            vertex = reinterpret_cast<FacialMorphVertex *>(face.groups[1].offset);
            for (index = 0; index < count; ++index, ++vertex) {
                curve = dc::sdk::njCos(static_cast<std::int32_t>((1.0f - vertex->weight0) * 36864.0f + 4096.0f)) + 0.7f;
                vertex->target.x = vertex->neutral.x;
                vertex->target.y = vertex->neutral.y;
                vertex->target.z = curve * curves[0] + (vertex->neutral.z - first * vertex->weight1);
                SnapshotFacialEyelidTarget(*vertex, duration);
            }
            face.flags |= 2U;
        }
        if ((count = face.groups[2].count) != 0) {
            vertex = reinterpret_cast<FacialMorphVertex *>(face.groups[2].offset);
            for (index = 0; index < count; ++index, ++vertex) {
                curve = dc::sdk::njCos(static_cast<std::int32_t>((1.0f - vertex->weight0) * 36864.0f + 4096.0f)) + 0.7f;
                vertex->target.x = vertex->neutral.x;
                vertex->target.y = vertex->neutral.y;
                vertex->target.z = curve * curves[1] + (vertex->neutral.z - second * vertex->weight1);
                SnapshotFacialEyelidTarget(*vertex, duration);
            }
            face.flags |= 4U;
        }
        break;
    case 15:
        curves[0] *= face.shapeCoefficients[2] * 0.002f;
        curves[1] *= face.shapeCoefficients[3] * 0.002f;
        if ((count = face.groups[1].count) != 0) {
            vertex = reinterpret_cast<FacialMorphVertex *>(face.groups[1].offset);
            for (index = 0; index < count; ++index, ++vertex) {
                position = 1.0f - vertex->weight0;
                if (position > 0.5f)
                    position = (position - 0.5f) + (position - 0.5f);
                else
                    position = 0.0f;
                sine = dc::sdk::njSin(static_cast<std::int32_t>(position * 16384.0f));
                vertex->target.x = vertex->neutral.x;
                vertex->target.y = vertex->neutral.y;
                vertex->target.z = (vertex->neutral.z - first * vertex->weight1) - curves[0] * sine;
                SnapshotFacialEyelidTarget(*vertex, duration);
            }
            face.flags |= 2U;
        }
        if ((count = face.groups[2].count) != 0) {
            vertex = reinterpret_cast<FacialMorphVertex *>(face.groups[2].offset);
            for (index = 0; index < count; ++index, ++vertex) {
                position = 1.0f - vertex->weight0;
                if (position > 0.5f)
                    position = (position - 0.5f) + (position - 0.5f);
                else
                    position = 0.0f;
                sine = dc::sdk::njSin(static_cast<std::int32_t>(position * 16384.0f));
                vertex->target.x = vertex->neutral.x;
                vertex->target.y = vertex->neutral.y;
                vertex->target.z = (vertex->neutral.z - second * vertex->weight1) - curves[1] * sine;
                SnapshotFacialEyelidTarget(*vertex, duration);
            }
            face.flags |= 4U;
        }
        break;
    default:
        if ((count = face.groups[1].count) != 0) {
            vertex = reinterpret_cast<FacialMorphVertex *>(face.groups[1].offset);
            for (index = 0; index < count; ++index, ++vertex) {
                vertex->target.x = vertex->neutral.x;
                vertex->target.y = vertex->neutral.y;
                vertex->target.z = vertex->neutral.z - first * vertex->weight1;
                SnapshotFacialEyelidTarget(*vertex, duration);
            }
            face.flags |= 2U;
        }
        if ((count = face.groups[2].count) != 0) {
            vertex = reinterpret_cast<FacialMorphVertex *>(face.groups[2].offset);
            for (index = 0; index < count; ++index, ++vertex) {
                vertex->target.x = vertex->neutral.x;
                vertex->target.y = vertex->neutral.y;
                vertex->target.z = vertex->neutral.z - second * vertex->weight1;
                SnapshotFacialEyelidTarget(*vertex, duration);
            }
            face.flags |= 4U;
        }
        break;
    }
}

// @verified - d
void PrepareInnerEyelids(FacialModelData &face, float duration, float first, float second) {
    first *= face.shapeCoefficients[4] * 0.0045f;
    second *= face.shapeCoefficients[5] * 0.0045f;
    FacialMorphVertex *vertex;
    std::int32_t count, index;
    float curve = first * 0.3f;
    if ((count = face.groups[4].count) != 0) {
        vertex = reinterpret_cast<FacialMorphVertex *>(face.groups[4].offset);
        for (index = 0; index < count; ++index, ++vertex) {
            vertex->target.x = curve * vertex->weight1 + vertex->neutral.x;
            *reinterpret_cast<std::uint32_t *>(&vertex->target.x) |= 1U;
            vertex->target.y = vertex->neutral.y;
            vertex->target.z = vertex->neutral.z + first * vertex->weight1;
            SnapshotFacialEyelidTarget(*vertex, duration);
        }
        face.flags |= 0x10U;
    }
    curve = second * 0.3f;
    if ((count = face.groups[5].count) != 0) {
        vertex = reinterpret_cast<FacialMorphVertex *>(face.groups[5].offset);
        for (index = 0; index < count; ++index, ++vertex) {
            vertex->target.x = curve * vertex->weight1 + vertex->neutral.x;
            *reinterpret_cast<std::uint32_t *>(&vertex->target.x) |= 1U;
            vertex->target.y = vertex->neutral.y;
            vertex->target.z = vertex->neutral.z + second * vertex->weight1;
            SnapshotFacialEyelidTarget(*vertex, duration);
        }
        face.flags |= 0x20U;
    }
}

} } // namespace shenmue::s2

#endif
