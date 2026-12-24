#if !defined(__cplusplus) && !defined(SHENMUE_S1_MODULES_SPRITE_TEST_DC_HPP)
#define SHENMUE_S1_MODULES_SPRITE_TEST_DC_HPP
#include "s1/hlib_dc.h"
#include "s1/screen_space_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO

struct SpriteTestData {
    float x;
    float y;
    float scale;
    OriginalStrip strip;
    uint32_t fading;
    float alpha;
};

void SpriteTestModule(TaskData *data);

#endif

#endif
