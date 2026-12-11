#if !defined(__cplusplus) && !defined(SHENMUE_S1_OSAGE_DC_HPP)
#define SHENMUE_S1_OSAGE_DC_HPP
#include "shenmue_dc.h"
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/model_loader_dc.h"
#include "s1/model_types_dc.h"
#include "s1/task/char_dc.h"
#if SHENMUE_IS_S1
#define COMPONENT_OSAG ((shen_name)(SHEN_NAME4('O', 'S', 'A', 'G')))
#endif
struct OsageAccessoryState {
    float offsetX;
    float offsetZ;
    float scale;
    float scaleProduct;
#if SHENMUE_IS_S1
    float yawOffset;
    float retained[13];
#else
    float retained[14];
#endif
};
struct OsageBounceState {
    float upperHeight;
    float retained04;
    float upperTimer;
    float upperActive;
    float lowerHeight;
    float retained14;
    float lowerTimer;
    float lowerActive;
    float heightDifference;
    float retained24;
    float period;
    float retained2c;
    float amplitude;
    float retained34;
    float cycleLength;
    float retained3c[3];
};
struct OsageHairTuning {
    float lengthScale;
    float gravity;
    float collisionTolerance;
    float damping;
    int16_t mode;
};
struct OsageProfilePoint {
    int8_t x, y, z, radius;
};
struct OsageReference {
    int32_t nodeId;
    Vector3 base;
    Vector3 positive;
    Vector3 negative;
};


struct OsageSegment {
    shen_name tag;
    OsageWork *owner;
    Mt5Object *model;
    int16_t nodeKind;
    int8_t linkFlags;
    uint8_t updateFlags;
    Matrix4x4 transform;
    Vector3 localEndpoint;
    Vector3 previousEndpoint;
    Vector3 worldEndpoint;
    int32_t baseRotation;
    Vector3i rotation;
    float motionMagnitude;
    Vector3 motionAccumulator;
    float windPhaseX, windPhaseZ;
    float angleX, angleZ;
    float oscillatedAngleX, oscillatedAngleZ;
    union {
        float history[18];
        OsageAccessoryState accessory;
        OsageBounceState bounce;
    } u;
    int32_t state;
#if SHENMUE_IS_S1
    BuiltInModelVertex *savedVertices;
#endif
    OsageSegment *parent;
    OsageSegment *child;
    OsageSegment *next;
};
struct OsageSegmentPairs {
    SHEN_BYTE head[0xa4];
    Vector2 pairs[10];
};
struct OsageWork {
    uint32_t imageName;
    Character *character;
    Character *targetCharacter;
#if SHENMUE_IS_S1
    int32_t referenceAngles[5];
#else
    int32_t referenceAngles[3];
#endif
    const OsageProfilePoint *profile;
    const OsageProfilePoint *targetProfile;
    Vector4 collisionPoints[28];
    float deltaOverride;
#if SHENMUE_IS_S1
    float distanceLimit;
#endif
    OsageSegment *segments;
};




#if SHENMUE_IS_S1










#else





SHEN_INLINE constexpr int16_t kOsageNodeKinds[14] = {120, 121, 122, 123, 124, 125, 126, 127, 128, 129, 130, 141, 65, -1};
SHEN_INLINE constexpr uint16_t kOsageCollisionNodeIds[28] = {
    47, 47, 47, 47, 2, 2, 2, 2, 7, 7, 13, 13, 9, 9, 15, 15, 10, 10, 16, 16, 20, 20, 20, 20, 24, 24, 31, 31};
SHEN_INLINE constexpr OsageReference kOsageReferences[3] = {{47, {1.0f, 0.0f, 0.0f}, {1.0f, 0.0f, -1.0f}, {1.0f, 0.0f, 1.0f}},
    {2, {0.0f, -1.0f, 0.0f}, {-1.0f, -1.0f, 0.0f}, {1.0f, -1.0f, 0.0f}}, {20, {0.0f, 1.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, {-1.0f, 1.0f, 0.0f}}};
SHEN_INLINE constexpr OsageProfilePoint kOsageCollisionProfiles[24][28] = {
    {{1, 0, 9, 10}, {4, 0, 4, 8}, {0, 0, 4, 7}, {0, 0, -8, 7}, {22, -1, -7, 10}, {22, -1, 7, 10}, {16, -4, 4, 10}, {16, -4, -4, 10}, {-1, 0, -7, 8},
        {0, 0, 6, 10}, {-1, 0, 7, 8}, {0, 0, -6, 10}, {2, 0, 1, 6}, {18, 0, 1, 6}, {2, 0, -1, 6}, {18, 0, -1, 6}, {0, 0, 0, 6}, {29, 0, 0, 6}, {0, 0, 0, 6},
        {29, 0, 0, 6}, {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}},
    {{3, 0, 13, 10}, {5, 0, 9, 8}, {2, 0, 8, 7}, {0, 0, -3, 7}, {22, -1, -8, 10}, {22, -1, 8, 10}, {15, -3, 3, 12}, {15, -3, -3, 12}, {-1, 0, -6, 8},
        {0, 0, 5, 10}, {-1, 0, 6, 8}, {0, 0, -5, 10}, {4, 0, 0, 6}, {24, 0, 0, 5}, {4, 0, 0, 6}, {24, 0, 0, 5}, {0, 0, 0, 5}, {30, 0, 0, 5}, {0, 0, 0, 5},
        {30, 0, 0, 5}, {-8, 3, -2, 10}, {-8, 3, 2, 10}, {8, 2, 4, 11}, {8, 2, -4, 11}, {-3, 2, 0, 10}, {32, 1, 1, 8}, {-3, 2, 0, 10}, {32, 1, -1, 8}},
    {{1, 0, 16, 11}, {4, 0, 9, 8}, {1, 0, 8, 10}, {1, 0, -4, 10}, {25, 0, -12, 13}, {25, 0, 12, 13}, {8, -2, 7, 12}, {8, -2, -7, 12}, {0, 0, -14, 10},
        {5, 1, 4, 13}, {0, 0, 14, 10}, {5, 1, -4, 13}, {2, 0, 1, 9}, {20, 0, 1, 8}, {2, 0, -1, 9}, {20, 0, -1, 8}, {0, 0, 0, 7}, {35, 0, 0, 6}, {0, 0, 0, 7},
        {35, 0, 0, 6}, {-2, 2, -5, 11}, {-2, 2, 5, 11}, {16, 0, 6, 12}, {16, 0, -6, 12}, {0, 0, 1, 11}, {34, 1, 0, 10}, {0, 0, -1, 11}, {34, 1, 0, 10}},
    {{3, 0, 16, 10}, {6, 0, 11, 7}, {2, 0, 12, 10}, {0, 0, -3, 8}, {24, 0, -11, 10}, {24, 0, 11, 10}, {3, -4, 4, 10}, {3, -4, -4, 10}, {1, 0, -7, 9},
        {6, 0, 4, 9}, {1, 0, 7, 9}, {6, 0, -4, 9}, {2, 0, 0, 8}, {22, 0, -1, 7}, {2, 0, 0, 8}, {22, 0, 1, 7}, {0, 0, 0, 7}, {26, -2, 0, 12}, {0, 0, 0, 7},
        {26, -2, 0, 12}, {1, 4, -5, 9}, {1, 4, 5, 9}, {13, 1, 4, 16}, {13, 1, -4, 16}, {-1, 1, 1, 16}, {30, -6, -1, 18}, {-1, 1, -1, 16}, {30, -6, 1, 18}},
    {{1, 0, 12, 11}, {4, 0, 4, 8}, {1, 0, 8, 8}, {1, 0, -7, 9}, {25, 0, -12, 14}, {25, 0, 12, 14}, {-1, 1, 7, 11}, {-1, -1, -7, 11}, {-1, 0, -15, 10},
        {4, 1, 5, 12}, {-1, 0, 15, 10}, {4, 1, -5, 12}, {2, 0, 1, 9}, {24, 0, 0, 8}, {2, 0, -1, 9}, {24, 0, 0, 8}, {0, 0, 0, 8}, {32, -2, 0, 9}, {0, 0, 0, 8},
        {32, -2, 0, 9}, {-1, 0, -6, 12}, {-1, 0, 6, 12}, {20, -2, 4, 18}, {20, -2, -4, 18}, {0, 1, 1, 14}, {34, -1, 2, 13}, {0, 1, -1, 14}, {34, -1, -2, 13}},
    {{2, 0, 11, 10}, {6, 0, 4, 5}, {2, 0, 8, 8}, {1, 0, -4, 6}, {16, 0, -7, 8}, {16, 0, 7, 8}, {1, -3, 6, 9}, {1, -3, -6, 9}, {0, 0, -7, 7}, {1, 0, 2, 8},
        {0, 0, 7, 7}, {1, 0, -2, 8}, {0, 0, 1, 6}, {15, 0, 0, 6}, {0, 0, -1, 6}, {15, 0, 0, 6}, {0, 0, 0, 6}, {18, 0, 0, 5}, {0, 0, 0, 6}, {18, 0, 0, 5},
        {0, 0, -4, 1}, {0, 0, 4, 1}, {4, 0, 4, 1}, {4, 0, -4, 1}, {0, 0, 0, 1}, {4, 0, 0, 1}, {0, 0, 0, 1}, {4, 0, 0, 1}},
    {{1, 0, 14, 11}, {4, 0, 7, 8}, {0, 0, 8, 9}, {1, 0, -8, 12}, {25, 0, -10, 15}, {25, 0, 10, 15}, {0, -3, 4, 18}, {0, -3, -4, 18}, {-1, 0, -12, 11},
        {0, 1, 4, 16}, {-1, 0, 12, 11}, {0, 1, -4, 16}, {1, 0, 1, 9}, {24, -1, -3, 8}, {1, 0, -1, 9}, {24, -1, 3, 8}, {0, -1, -3, 8}, {30, 0, 0, 8},
        {0, -1, 3, 8}, {30, 0, 0, 8}, {0, 3, -4, 18}, {0, 3, 4, 18}, {18, 2, 6, 17}, {18, 2, -6, 17}, {0, 2, 2, 17}, {44, -1, -2, 16}, {0, 2, -2, 17},
        {44, -1, 2, 16}},
    {{2, 0, 13, 12}, {6, 0, 6, 8}, {1, 0, 8, 9}, {2, 0, -6, 10}, {26, 0, -14, 12}, {26, 0, 14, 12}, {0, -3, 5, 14}, {0, -3, -5, 14}, {0, 0, -12, 10},
        {4, 0, 4, 13}, {0, 0, 12, 10}, {4, 0, -4, 13}, {2, 0, 2, 9}, {24, 0, 0, 8}, {2, 0, -2, 9}, {24, 0, 0, 8}, {0, 0, 0, 8}, {32, 0, 0, 6}, {0, 0, 0, 8},
        {32, 0, 0, 6}, {0, 3, -7, 14}, {0, 3, 7, 14}, {20, 2, 9, 16}, {20, 2, -9, 16}, {0, 2, 0, 16}, {36, 0, -4, 16}, {0, 2, 0, 16}, {36, 0, 4, 16}},
    {{1, 0, 16, 10}, {4, 0, 10, 7}, {0, 0, 8, 6}, {0, 0, 0, 8}, {20, 1, -10, 10}, {20, 1, 10, 10}, {4, -1, 2, 11}, {4, -1, -2, 11}, {0, 1, -8, 8},
        {2, 1, 2, 10}, {0, 1, 8, 8}, {2, 1, -2, 10}, {3, -1, 3, 7}, {20, 0, 0, 7}, {3, -1, -3, 7}, {20, 0, 0, 7}, {0, 0, 0, 7}, {24, 0, 0, 6}, {0, 0, 0, 7},
        {24, 0, 0, 6}, {0, 1, -2, 11}, {0, 1, 2, 11}, {13, 1, 6, 11}, {13, 1, -6, 11}, {0, 1, 0, 12}, {26, 0, -2, 12}, {0, 1, 0, 12}, {26, 0, 2, 12}},
    {{1, 0, 10, 13}, {5, 0, 2, 11}, {1, 0, 3, 12}, {0, 0, -19, 18}, {38, 2, -14, 24}, {38, 2, 14, 24}, {0, -1, 6, 38}, {0, -1, -6, 38}, {3, 2, -14, 16},
        {2, 6, 8, 22}, {3, 2, 14, 16}, {2, 6, -8, 22}, {4, 0, 0, 14}, {30, 1, -1, 11}, {4, 0, 0, 14}, {30, 1, 1, 11}, {4, -1, -1, 11}, {38, 0, 3, 8},
        {4, -1, 1, 11}, {38, 0, -3, 8}, {0, 2, -6, 38}, {0, 2, 6, 38}, {6, 4, 8, 38}, {6, 4, -8, 38}, {6, 0, 0, 22}, {46, 0, 0, 20}, {6, 0, 0, 22},
        {46, 0, 0, 20}},
    {{1, 0, 14, 12}, {5, 0, 10, 8}, {1, 0, 9, 9}, {0, 0, -8, 12}, {23, -1, -12, 16}, {23, -1, 12, 16}, {-1, 1, 8, 15}, {-1, 1, -8, 15}, {0, 0, -14, 11},
        {2, 1, 4, 14}, {0, 0, 14, 11}, {2, 1, -4, 14}, {0, 0, 2, 10}, {24, 1, -1, 9}, {0, 0, -2, 10}, {24, 1, 1, 9}, {0, 1, -2, 9}, {34, 1, 0, 7}, {0, 1, 2, 9},
        {34, 1, 0, 7}, {-1, -2, -8, 15}, {-1, -2, 8, 15}, {20, -1, 7, 16}, {20, -1, -7, 16}, {0, 0, 1, 14}, {34, -2, 0, 10}, {0, 1, -1, 14}, {34, -2, 0, 10}},
    {{3, 0, 11, 10}, {7, 0, 3, 6}, {2, 0, 4, 8}, {2, 0, -6, 10}, {26, 0, -14, 12}, {26, 0, 14, 12}, {0, -3, 5, 14}, {0, -3, -5, 14}, {0, 0, -12, 11},
        {1, 0, 4, 14}, {0, 0, 12, 11}, {1, 0, -4, 14}, {2, 0, 2, 9}, {24, 0, 0, 8}, {2, 0, -2, 9}, {24, 0, 0, 8}, {0, 0, 0, 8}, {32, 0, 0, 6}, {0, 0, 0, 8},
        {32, 0, 0, 6}, {0, 3, -7, 14}, {0, 3, 7, 14}, {20, 2, 9, 16}, {20, 2, -9, 16}, {0, 2, 0, 16}, {36, 0, -4, 16}, {0, 2, 0, 16}, {36, 0, 4, 16}},
    {{2, 0, 11, 8}, {6, 0, 4, 5}, {2, 0, 8, 8}, {1, 0, -4, 6}, {16, 0, -7, 8}, {16, 0, 7, 8}, {1, -3, 6, 9}, {1, -3, -6, 9}, {0, 0, -7, 7}, {1, 0, 2, 8},
        {0, 0, 7, 7}, {1, 0, -2, 8}, {0, 0, 1, 6}, {15, 0, 0, 6}, {0, 0, -1, 6}, {15, 0, 0, 6}, {0, 0, 0, 6}, {18, 0, 0, 5}, {0, 0, 0, 6}, {18, 0, 0, 5},
        {0, 0, -4, 1}, {0, 0, 4, 1}, {4, 0, 4, 1}, {4, 0, -4, 1}, {0, 0, 0, 1}, {4, 0, 0, 1}, {0, 0, 0, 1}, {4, 0, 0, 1}},
    {{7, 0, 16, 12}, {11, 0, 8, 8}, {4, 0, 7, 7}, {-4, 0, -3, 8}, {27, 3, -10, 14}, {27, 3, 10, 14}, {0, 8, 2, 15}, {0, 8, -2, 15}, {3, 1, -14, 10},
        {1, 5, 3, 16}, {3, 1, 14, 10}, {1, 5, -3, 16}, {1, 0, 1, 9}, {28, 0, 0, 5}, {1, 0, -1, 9}, {28, 0, 0, 5}, {3, -1, 0, 5}, {33, 1, 2, 6}, {3, -1, 0, 5},
        {33, 1, -2, 6}, {0, -8, -3, 14}, {0, -8, 3, 14}, {17, -4, 6, 14}, {17, -4, -6, 14}, {0, -1, 1, 12}, {38, -1, 0, 8}, {0, -1, -1, 12}, {38, -1, 0, 8}},
    {{4, 0, 14, 11}, {9, 0, 7, 6}, {2, 0, 8, 7}, {1, 0, -4, 8}, {23, -1, -8, 12}, {23, -1, 8, 12}, {1, -2, 7, 11}, {1, -2, -7, 11}, {-2, 0, -7, 9},
        {-2, 0, 6, 12}, {-2, 0, 7, 9}, {-2, 0, -6, 12}, {3, 0, 2, 7}, {24, 0, 1, 7}, {3, 0, -2, 7}, {24, 0, -1, 7}, {0, 0, 0, 6}, {27, 0, 0, 5}, {0, 0, 0, 6},
        {27, 0, 0, 5}, {0, 0, -4, 1}, {0, 0, 4, 1}, {4, 0, 4, 1}, {4, 0, -4, 1}, {0, 0, 0, 1}, {4, 0, 0, 1}, {0, 0, 0, 1}, {4, 0, 0, 1}},
    {{3, 0, 13, 11}, {8, 0, 4, 6}, {2, 0, 8, 6}, {1, 0, -1, 6}, {25, -1, -13, 12}, {25, -1, 13, 12}, {1, -1, 6, 12}, {1, -1, -6, 12}, {-1, 0, -12, 11},
        {6, 0, 4, 12}, {-1, 0, 12, 11}, {6, 0, -4, 12}, {1, 1, 3, 8}, {24, 0, 0, 7}, {1, 1, -3, 8}, {24, 0, 0, 7}, {0, 0, 0, 7}, {33, 0, 0, 6}, {0, 0, 0, 7},
        {33, 0, 0, 6}, {0, 0, -4, 1}, {0, 0, 4, 1}, {4, 0, 4, 1}, {4, 0, -4, 1}, {0, 0, 0, 1}, {4, 0, 0, 1}, {0, 0, 0, 1}, {4, 0, 0, 1}},
    {{1, 0, 15, 10}, {5, 0, 9, 7}, {2, 0, 9, 7}, {-1, 0, -3, 7}, {23, 0, -10, 11}, {23, 0, 10, 11}, {0, -3, 4, 10}, {0, -3, -4, 10}, {-1, 1, -9, 7},
        {2, 1, 5, 9}, {-1, 1, 9, 7}, {2, 1, -5, 9}, {4, -1, 2, 7}, {26, 0, 0, 6}, {4, -1, -2, 7}, {26, 0, 0, 6}, {0, 0, 0, 6}, {26, 0, 0, 4}, {0, 0, 0, 6},
        {26, 0, 0, 4}, {0, 3, -4, 10}, {0, 3, 4, 10}, {22, 3, 3, 14}, {22, 3, -3, 14}, {0, 0, 0, 1}, {20, 0, 0, 1}, {0, 0, 0, 1}, {20, 0, 0, 1}},
    {{1, 0, 12, 11}, {4, 0, 4, 9}, {2, 0, 6, 9}, {2, 0, -5, 8}, {23, 0, -8, 14}, {23, 0, 8, 14}, {0, -3, 5, 16}, {0, -3, -5, 16}, {-3, 0, -7, 11},
        {-2, 1, 5, 13}, {-3, 0, 7, 11}, {-2, 1, -5, 13}, {3, 0, 2, 9}, {25, 1, 0, 7}, {3, 0, -2, 9}, {25, 1, 0, 7}, {0, 1, 0, 8}, {30, 0, 1, 6}, {0, 1, 0, 8},
        {30, 0, -1, 6}, {0, 3, -5, 16}, {0, 3, 5, 16}, {18, 0, 6, 16}, {18, 0, -6, 16}, {0, 1, 1, 14}, {34, -2, 0, 11}, {0, 1, -1, 14}, {34, -2, 0, 11}},
    {{4, 0, 13, 11}, {8, 0, 5, 7}, {3, 0, 10, 9}, {1, 0, -4, 8}, {25, -1, -10, 13}, {25, -1, 10, 13}, {0, -1, 7, 14}, {0, -1, -7, 14}, {-1, 0, -9, 11},
        {2, 1, 5, 13}, {-1, 0, 9, 11}, {2, 1, -5, 13}, {3, 1, 1, 9}, {27, 0, 0, 8}, {3, 1, -1, 9}, {27, 0, 0, 8}, {0, 0, 0, 8}, {31, 0, 0, 6}, {0, 0, 0, 8},
        {31, 0, 0, 6}, {0, 1, -7, 14}, {0, 1, 7, 14}, {18, 0, 8, 15}, {18, 0, -8, 15}, {0, 0, 1, 15}, {40, 0, 0, 11}, {0, 0, -1, 15}, {40, 0, 0, 11}},
    {{3, 0, 15, 13}, {9, 0, 7, 7}, {3, 0, 10, 8}, {0, 0, -4, 9}, {28, 1, -10, 14}, {28, 1, 10, 14}, {0, -2, 7, 14}, {0, -2, -7, 14}, {-1, -1, -11, 12},
        {4, 2, 5, 14}, {-1, -1, 11, 12}, {4, 2, -5, 14}, {2, 0, 1, 9}, {27, 1, 0, 8}, {2, 0, -1, 9}, {27, 1, 0, 8}, {0, 1, 0, 8}, {31, 0, 1, 6}, {0, 1, 0, 8},
        {31, 0, -1, 6}, {0, 2, -7, 14}, {0, 2, 7, 14}, {18, 0, 8, 15}, {18, 0, -8, 15}, {0, 0, 1, 15}, {40, -5, 0, 12}, {0, 0, -1, 15}, {40, -5, 0, 12}},
    {{1, 0, 14, 9}, {5, 0, 8, 6}, {1, 0, 9, 6}, {-1, 0, -3, 7}, {22, 1, -8, 10}, {22, 1, 8, 10}, {0, -1, 3, 10}, {0, -1, -3, 10}, {-1, 0, -6, 8}, {0, 1, 4, 10},
        {-1, 0, 6, 8}, {0, 1, -4, 10}, {5, 0, 1, 7}, {26, 0, 0, 6}, {5, 0, -1, 7}, {26, 0, 0, 6}, {0, 0, 0, 6}, {30, 0, 0, 4}, {0, 0, 0, 6}, {30, 0, 0, 4},
        {0, 0, -10, 1}, {0, 0, 10, 1}, {10, 0, 10, 1}, {10, 0, -10, 1}, {0, 0, 0, 1}, {20, 0, 0, 1}, {0, 0, 0, 1}, {20, 0, 0, 1}},
    {{1, 0, 9, 9}, {4, 0, 4, 7}, {0, 0, 4, 7}, {0, 0, -8, 8}, {24, 0, -7, 10}, {24, 0, 7, 10}, {16, -3, 4, 11}, {16, -3, -4, 11}, {-1, 1, -3, 10},
        {0, -1, 6, 11}, {-1, -1, 3, 10}, {0, -1, -6, 11}, {2, 0, 1, 6}, {22, 0, 1, 6}, {2, 0, -1, 6}, {22, 0, -1, 6}, {0, 0, 0, 6}, {29, 0, 0, 6}, {0, 0, 0, 6},
        {29, 0, 0, 6}, {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}, {0, 0, 0, 1}},
    {{1, 0, 13, 9}, {5, 0, 6, 5}, {2, 0, 9, 7}, {0, 0, -4, 7}, {21, 1, -11, 10}, {21, 1, 11, 10}, {0, -2, 6, 11}, {0, -2, -6, 11}, {-1, 1, -8, 8}, {0, 1, 4, 9},
        {-1, 1, 8, 8}, {0, 1, -4, 9}, {2, -1, 2, 6}, {20, 0, 0, 7}, {2, -1, -2, 6}, {20, 0, 0, 7}, {0, 0, 0, 7}, {26, 0, 0, 5}, {0, 0, 0, 7}, {26, 0, 0, 5},
        {0, 0, -4, 1}, {0, 0, 4, 1}, {4, 0, 4, 1}, {4, 0, -4, 1}, {0, 0, 0, 1}, {4, 0, 0, 1}, {0, 0, 0, 1}, {4, 0, 0, 1}},
    {{1, 0, 17, 10}, {5, 0, 9, 6}, {2, 0, 11, 7}, {-1, 0, -4, 8}, {22, -1, -8, 10}, {22, -1, 8, 10}, {15, -3, 3, 12}, {15, -3, -3, 12}, {0, 0, -5, 8},
        {1, 0, 5, 10}, {0, 0, 5, 8}, {1, 0, -5, 10}, {3, 0, 1, 7}, {24, 0, 0, 6}, {3, 0, -1, 7}, {24, 0, 0, 6}, {0, 0, 0, 6}, {32, 0, 0, 5}, {0, 0, 0, 6},
        {32, 0, 0, 5}, {-8, 3, -2, 10}, {-8, 3, 2, 10}, {8, 2, 4, 11}, {8, 2, -4, 11}, {-3, 2, 0, 10}, {32, 1, 1, 8}, {-3, 2, 0, 10}, {32, 1, -1, 8}}};
#endif
extern float g_osageFrameDelta;
extern float g_osageInverseDelta;
extern float g_osageRandomX, g_osageRandomZ;
#if SHENMUE_IS_S1
extern float g_osageScaleControls[2];
extern float g_osageAngleOffsets[2][3];
extern float g_osageHairDelta;
extern float g_osageCameraDistanceSquared;
#else
extern float g_osageAngleControls[6];
#endif
extern float g_osageHairOffset;
extern int32_t g_osageHasTargetCollision;
extern Vector4 g_osageTargetCollisionPoints[28];
extern int32_t g_osageSharedStateReady;
extern float g_osageGroundHeight;
void OSAG_Allocate(Character *character);
#if SHENMUE_IS_S1
void OSAG_Refresh(Character *character);
#endif
void OSAG_Callback(Character *character, void *payload);
void OSAG_Cleanup(Character *character, void *payload);
void OSAG_FreeSegments(OsageWork *work);
const OsageProfilePoint *OSAG_SelectCollisionProfile(uint32_t imageName);
void OSAG_AllocateSegments(OsageWork *work, Mt5Object *model);
void OSAG_AllocateSegment(OsageWork *work, Mt5Object *model);
void OSAG_UpdatePose(Mt5Object *model, Character *character);
void OSAG_UpdateNodeTree(Mt5Object *node);
void OSAG_SetBaseRotation(OsageSegment *segment, int16_t reference, int32_t offset);
void OSAG_UpdateLocalEndpoint(OsageSegment *segment, Mt5Object *model);
void OSAG_ApplyEulerTransform(Mt5Object *model, OsageSegment *segment);
void OSAG_ApplyTransform(Mt5Object *model, OsageSegment *segment);
float OSAG_GetMotionMagnitude(OsageSegment *segment);
float OSAG_GetWindMagnitude(Vector3 *direction);
void OSAG_ApproachWindPhases(OsageSegment *segment, float stepX, float stepZ, float targetX, float targetZ);
void OSAG_AdvanceAngles(OsageSegment *segment, float deltaX, float deltaZ);
void OSAG_ResetSegment(OsageSegment *segment, Mt5Object *model);
int16_t ResolveSphereChainPoint(const Vector4 *points, Vector3 *position, int32_t count, float tolerance);
void OSAG_SetEndpointLength(const Vector3 *origin, Vector3 *endpoint, float length);
void OSAG_CoupleHairEndpoint(const Vector3 *origin, Vector3 *endpoint, const Vector3 *parentOrigin, float length);
bool OSAG_ConstrainHairToBody(const Vector4 *points, const Vector3 *origin, Vector3 *endpoint, float length, float tolerance);
void OSAG_AlignEndpoint(const Vector3 *origin, const Vector3 *endpoint);
#if SHENMUE_IS_S1
void OSAG_ProjectEndpoint(float pitch, float length, OsageSegment *segment, Mt5Object *model, const Mt5Object *endpoint, Vector3 *position);
#endif
bool OSAG_TestProjectedEndpoint(float pitch, float roll, float length, float tolerance, const Vector4 *points, int32_t count, OsageSegment *segment,
    Mt5Object *model, const Mt5Object *endpoint);
void OSAG_UpdateHair(OsageSegment *segment, Mt5Object *model);
void OSAG_UpdatePendant(OsageSegment *segment, Mt5Object *model);
void OSAG_UpdateBodyChain(OsageSegment *segment, Mt5Object *model);
void OSAG_UpdateAccessory(OsageSegment *segment, Mt5Object *model);
void OSAG_UpdateNode124(OsageSegment *segment, Mt5Object *model);
void OSAG_UpdateNode125(OsageSegment *segment, Mt5Object *model);
void OSAG_UpdateNode126(OsageSegment *segment, Mt5Object *model);
void OSAG_UpdateNode127(OsageSegment *segment, Mt5Object *model);
void OSAG_UpdateNode128(OsageSegment *segment, Mt5Object *model);
void OSAG_UpdateNode129(OsageSegment *segment, Mt5Object *model);
void OSAG_UpdateNode130(OsageSegment *segment, Mt5Object *model);
#if SHENMUE_IS_S1
void OSAG_UpdateNode131(OsageSegment *segment, Mt5Object *model);
#endif
void OSAG_UpdateNode141(OsageSegment *segment, Mt5Object *model);

#endif

#endif
