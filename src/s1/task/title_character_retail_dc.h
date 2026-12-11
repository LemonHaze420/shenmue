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
extern const uint16_t kTitleCharacterMotions[6];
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

#endif
