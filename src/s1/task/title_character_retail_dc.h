#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_TITLE_CHARACTER_RETAIL_DC_HPP)
#define SHENMUE_S1_TASK_TITLE_CHARACTER_RETAIL_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/model_loader_dc.h"
#include "s1/task/char_retail_dc.h"
#include "s1/task/mdlm_dc.h"

#define COMPONENT_SPSS ((shen_name)(SHEN_NAME4('S', 'P', 'S', 'S')))
#define CHARACTER_HRSK ((shen_name)(SHEN_NAME4('H', 'R', 'S', 'K')))
#define AREA_TITLE ((shen_name)(SHEN_NAME4('T', 'I', 'T', 'L')))
#if !defined(SHENMUE_S1_SHC)
extern const uint16_t kTitleCharacterMotions[6];
#endif
enum { kTitlePendingMotionFlag = 0x80 };
enum { kTitleMotionCompleteFlag = 2 };
enum { kTitleOpenMoveListButton = 0x400 };
enum { kTitleCloseMoveListButton = 0x200 };

struct TitleCharacterWork {
    int32_t state;
    void *file;
    PackModel *model;
    Vector3 cameraPosition;
    int32_t moveListState;
};

void TitleCharacter_InitializeWork(TitleCharacterWork *work);
void TitleCharacter_Callback(Character *character, void *data);
void TitleCharacter_Cleanup(Character *character, void *data);
int32_t CreateTitleCharacter(const char *directory, const char *filename, uint32_t id, const char *imageName);
int32_t InitMTITL();

void MOTM_Allocate(Character *character, int32_t commonMotion);
void CLIP_Allocate(Character *character);
void EnqueueWZOG();
void WZOG_RequestClose();
void CAME_GetEyePosition(Vector3 *position);

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_PASSPORT)
enum {
    kTitleMotion0 = 0xb20a, kTitleMotion1 = 0xb20b, kTitleMotion2 = 0xb20c,
    kTitleMotion3 = 0xb20d, kTitleMotion4 = 0xb20e, kTitleMotion5 = 0xb20f
};
#else
enum {
    kTitleMotion0 = 0xb23f, kTitleMotion1 = 0xb23e, kTitleMotion2 = 0xb23d,
    kTitleMotion3 = 0xb206, kTitleMotion4 = 0xb205, kTitleMotion5 = 0xb204
};
#endif
#endif

#endif
