#if !defined(__cplusplus) && !defined(SHENMUE_S1_MODULES_INTRO_DC_HPP)
#define SHENMUE_S1_MODULES_INTRO_DC_HPP
#include "shenmue_dc.h"
#include "s1/hlib_dc.h"
#include "s1/screen_space_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO

#define TASK_LOGO ((shen_name)(SHEN_NAME4('L', 'O', 'G', 'O')))

struct IntroModuleState {
    Task *film;
    Task *sprites;
    int32_t delay;
    uint32_t reserved0c;
    const int32_t *script;
    int32_t image;
    int32_t tintMode;
    int32_t tintStep;
};

struct IntroSpriteState {
    int32_t textures[6];
    OriginalStrip strip;
    uint32_t colour;
    uint32_t tint;
};

SHEN_INLINE constexpr int32_t kIntroBootImages[] = {0, 1, -1};
SHEN_INLINE constexpr int32_t kIntroReturnImages[] = {3, 1, -1};
SHEN_INLINE constexpr int32_t kIntroGameImages[] = {4, 3, 2, 5, -1};
SHEN_INLINE SHEN_CONSTEXPR const int32_t *kIntroScripts[] = {kIntroBootImages, kIntroReturnImages, kIntroGameImages};

void SetToDisplayModule(TaskData *data);

#endif

#endif
