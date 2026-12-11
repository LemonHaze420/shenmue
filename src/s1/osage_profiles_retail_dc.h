#if !defined(__cplusplus) && !defined(SHENMUE_S1_OSAGE_PROFILES_RETAIL_DC_HPP)
#define SHENMUE_S1_OSAGE_PROFILES_RETAIL_DC_HPP
#include "shenmue_dc.h"
#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/osage_dc.h"
SHEN_INLINE constexpr int16_t kOsageNodeKinds[15] = {120, 121, 122, 123, 124, 125, 126, 127, 128, 129, 130, 141, 131, 65, -1};
SHEN_INLINE constexpr uint16_t kOsageCollisionNodeIds[28] = {
    47, 47, 47, 47, 2, 2, 2, 2, 7, 7, 13, 13, 9, 9, 15, 15, 10, 10, 16, 16, 20, 20, 20, 20, 24, 24, 31, 31};
SHEN_INLINE constexpr OsageReference kOsageReferences[5] = {{47, {1.0f, 0.0f, 0.0f}, {1.0f, 0.0f, -1.0f}, {1.0f, 0.0f, 1.0f}},
    {2, {0.0f, -1.0f, 0.0f}, {-1.0f, -1.0f, 0.0f}, {1.0f, -1.0f, 0.0f}}, {20, {0.0f, 1.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, {-1.0f, 1.0f, 0.0f}},
    {10, {1.0f, 0.0f, 0.0f}, {1.0f, -1.0f, 0.0f}, {1.0f, 1.0f, 0.0f}}, {16, {1.0f, 0.0f, 0.0f}, {1.0f, -1.0f, 0.0f}, {1.0f, 1.0f, 0.0f}}};
extern const shen_name kOsageLongModelNames[2];
extern const OsageProfilePoint kOsageCollisionProfile0[28];
extern const OsageProfilePoint kOsageCollisionProfile1[28];
extern const OsageProfilePoint kOsageCollisionProfile2[28];
extern const OsageProfilePoint kOsageCollisionProfile3[28];
extern const OsageProfilePoint kOsageCollisionProfile4[28];
extern const OsageProfilePoint kOsageCollisionProfile5[28];
extern const OsageProfilePoint kOsageCollisionProfile6[28];
extern const OsageProfilePoint kOsageCollisionProfile7[28];
extern const OsageProfilePoint kOsageCollisionProfile8[28];
extern const OsageProfilePoint kOsageCollisionProfile9[28];
extern const OsageProfilePoint kOsageCollisionProfile10[28];
extern const OsageProfilePoint kOsageCollisionProfile11[28];
extern const OsageProfilePoint kOsageCollisionProfile12[28];
extern const OsageProfilePoint kOsageCollisionProfile13[28];
extern const OsageProfilePoint kOsageCollisionProfile14[28];
extern const OsageProfilePoint kOsageCollisionProfile15[28];
extern const OsageProfilePoint kOsageCollisionProfile16[28];
extern const OsageProfilePoint kOsageCollisionProfile17[28];
extern const OsageProfilePoint kOsageCollisionProfile18[28];
extern const OsageProfilePoint kOsageCollisionProfile19[28];
extern const OsageProfilePoint kOsageCollisionProfile20[28];
extern const OsageProfilePoint kOsageCollisionProfile21[28];
extern const OsageProfilePoint kOsageCollisionProfile22[28];
extern const OsageProfilePoint kOsageCollisionProfile23[28];
extern const OsageProfilePoint kOsageCollisionProfile24[28];
extern const OsageProfilePoint kOsageCollisionProfile25[28];
extern const OsageProfilePoint kOsageCollisionProfile26[28];
extern const OsageProfilePoint kOsageCollisionProfile27[28];
extern const OsageProfilePoint kOsageCollisionProfile28[28];

#endif

#endif
