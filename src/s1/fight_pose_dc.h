#if !defined(__cplusplus) && !defined(SHENMUE_S1_FIGHT_POSE_DC_HPP)
#define SHENMUE_S1_FIGHT_POSE_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/model_loader_dc.h"
#if SHENMUE_IS_DEMO
#include "s1/motion_dc.h"
#else
#include "s1/task/char_retail_dc.h"
#endif

#define COMPONENT_FIGP ((shen_name)(SHEN_NAME4('F', 'I', 'G', 'P')))
struct FightPoseWork {
    char filename[16];
    uint8_t mode;
    uint8_t cacheColumns;
    uint8_t cacheRows;
    uint8_t previousMode;
    PackModel *pack;
    Mt5Object *model;
#if SHENMUE_IS_DEMO
    Matrix4x4 history[45][55];
#else
    Matrix4x4 history[45][15];
#endif
    void (*figurePoseCallback)(Character *character);
};

#if SHENMUE_IS_DEMO

void FIGP_UpdateFromMotion(Character *character, MotionInformationPrefix *motion);
#else
void FIGP_UpdateFromMotion(Character *character, MotionInformationWork *motion);
#endif
void FIGP_SetMode(Character *character, uint8_t mode);
void FIGP_SetCacheDimensions(Character *character, uint8_t columns, uint8_t rows);
#if SHENMUE_IS_S1
void FIGP_LoadBlurModel(Character *character, const char *filename);
void LoadFightPoseBlurModel(FightPoseWork *work, const char *filename);
#endif
void FIGP_Allocate(Character *character);
void FIGP_ConfigureBlur(Character *character, SHEN_CONST SceneTokenArgument *arguments, int32_t count);
void FIGP_SetDefaultTrail(Character *character);
void FIGP_DrawMotionBlur(Character *character);
void FIGP_DrawSelectedSubtree(Mt5Object *model, int16_t excludedKind);
SHEN_INLINE SHEN_CONSTEXPR const char *kFightBlurTokens[] = {"Blur", nullptr};

#if SHENMUE_IS_DEMO
SHEN_INLINE constexpr int32_t kFightBlurMotionNodes[55] = {0, 2, 37, 47, 13, 15, 16, -1, 18, 7, 9, 10, -1, 12, 20, 29, 31, 32, 34, -1, 22, 24, 25, 27, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1};
#else
#if !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1 || defined(SHENMUE_FIGP_OWNER)
SHEN_INLINE constexpr int32_t kFightBlurMotionNodes[15] = {2, 47, 15, 16, 18, 9, 10, 12, 20, 31, 32, 34, 24, 25, 27};
#endif
extern const int32_t kFightBlurModelNodes[15];
extern int32_t g_fightMotionBlurEnabled;
#endif
struct FightBlurSubtree {
    int16_t root;
    int16_t excluded;
};
extern const FightBlurSubtree kFightBlurSubtrees[9];

#endif

#endif
