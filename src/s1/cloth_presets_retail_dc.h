#if !defined(__cplusplus) && !defined(SHENMUE_S1_CLOTH_PRESETS_RETAIL_DC_HPP)
#define SHENMUE_S1_CLOTH_PRESETS_RETAIL_DC_HPP
#include "shenmue_dc.h"
#include "s1/cloth_model_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1

struct ClothNamePreset {
    shen_name name;
    const ClothSphereSource *spheres;
    uint8_t pinMode;
    int8_t pivotMode;
    uint8_t gravityMode;
    uint8_t secondaryGravityMode;
    uint8_t secondaryGravityStartRow;
    uint8_t inertiaMode;
    uint8_t retained0e[2];
};

#define CLOTH_PRESET_END 0xffffffffU

extern const ClothSphereSource kClothSpheresMode1[15];
extern const ClothSphereSource kClothSpheresMode2[15];
extern const ClothSphereSource kClothSpheresMode4[13];
extern const ClothSphereSource kClothSpheresMode6[15];
extern const ClothSphereSource kClothSpheresMode7[11];
extern const ClothNamePreset kClothNamePresets[];

#endif

#endif
