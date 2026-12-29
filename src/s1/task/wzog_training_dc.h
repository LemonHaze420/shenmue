#pragma once
#include "s1/task/wzog_dc.h"
#include "s1/task/padc_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO



static const shen_name TRAINING_MENU_SPRITES = SHEN_NAME4('W', 'A', 'Z', '2');
extern const float kTrainingDescriptionOffsets[4];

struct TrainingMenuControl {
    float x;
    float y;
    float speed;
    float verticalSpeed;
    float depth;
    const MovesMenuEntry *entries;
    int16_t timer;
    uint8_t state;
    uint8_t category;
    uint8_t selections[4];
    uint8_t focusFlags[4];
    uint8_t counts[4];
    uint8_t blinkFrames;
    uint8_t retained29;
    uint8_t active;
    uint8_t scrollDirection;
    uint8_t selection;
    uint8_t inputLatched;
    uint8_t pulseFrames;
    uint8_t retained2f;
};
typedef char wzog_training_dc_check0[((sizeof(TrainingMenuControl) == 0x30) ? 1 : -1)];
SHEN_CHECK_LAYOUT(wzog_training_dc_check1, ((offsetof(TrainingMenuControl, state) == 0x1a) ? 1 : -1));
SHEN_CHECK_LAYOUT(wzog_training_dc_check2, ((offsetof(TrainingMenuControl, counts) == 0x24) ? 1 : -1));

union TrainingMenuWork {
    TrainingMenuControl control;
    IconMenuPosition position;
};
typedef char wzog_training_dc_check3[((sizeof(TrainingMenuWork) == 0x30) ? 1 : -1)];

extern TrainingMenuWork g_trainingMenuWork ;
#define g_movesMenuState (g_trainingMenuWork.control.state)
#define g_movesMenuDepth (g_trainingMenuWork.control.depth)
extern PadCaptureEntry *g_trainingMenuInput ;
extern PadCaptureEntry *g_trainingMenuPreviousInput ;
extern ScreenSpaceParams g_trainingCategorySprites[4] ;
extern ScreenSpaceParams g_trainingChoiceLabels[2] ;
extern ScreenSpaceParams g_trainingDescriptionText ;
extern ScreenSpaceParams g_trainingMenuText ;
extern ScreenSpaceParams g_trainingMoveText ;
extern ScreenSpaceFillParams g_trainingMenuCursor ;
extern ScreenSpaceFillParams g_trainingMenuShade ;
extern int16_t g_trainingMoveNames[16] ;
extern int16_t g_trainingMoveCommands[16] ;
extern int16_t g_trainingTextSurfaces[6] ;
extern uint16_t g_trainingPreviousHelp ;

extern const uint32_t kTrainingCategorySounds[4];
extern const uint16_t kTrainingSelectedSprites[4];
extern const uint16_t kTrainingUnselectedSprites[4];
extern const float kTrainingCategoryX[4];
extern const float kTrainingCategoryY[4];
extern const char *const kTrainingCategories[4];
#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || (defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_JP)))
extern const char *const kTrainingDescriptions[4];
extern const char *const kTrainingShortCategories[4];
#define TRAINING_ALL_TEXT "\xcf\xcd\xcc\xa1"
#if SHENMUE_IS_DEMO
static const char kTrainingAll[] = TRAINING_ALL_TEXT;
#endif
static const char kTrainingAllDetail[]  = "\xd7\xa4\xb1\xe7\xcd\xea\xcb\xfd\xb1\xbd\xb1\xd8\xb1\xcd";
static const char kTrainingChooseMove[]  = "\xcb\xf4\xc9\xcd\xb3\xb2\xd7\xa4\xb1\xe7\xcd\xdf\xce\xf0\xb1\xd6";
static const char kTrainingChooseMoveDetail[]  = "\xcd\xea\xcb\xfd\xb1\xbd\xb1\xd8\xb1\xcd\xb2\xf8\xb3\xb5\xb3\xb0";
static const char kTrainingFocus[]  = "\xb1\xe7\xcd\xdf\xce\xf0\xb1\xd6";
static const char kTrainingFocusSuffix[]  = "\xb1\xe7\xcd\xea\xcb\xfd\xb1\xbd\xb1\xd8\xb1\xcd";
static const char kTrainingSelectionFirst[]  = "\xb2\xf9\xb0\xf7";
static const char kTrainingSelectionSecond[]  = "\xb0\xf7\xb0\xf7\xb3\xac";
static const char kTrainingDescriptionFirst[]  = "\xd7\xa4\xb1\xe7\xcd\xea\xcb\xfd\xb1\xcd\xb3\xb1";

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
void WZOG_RebuildTrainingMenu() ;
void WZOG_DrawTrainingMenu(void *) ;
void WZOG_Callback(TaskData *) ;



#endif
