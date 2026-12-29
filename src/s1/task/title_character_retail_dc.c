#include "shenmue_dc.h"
#include "s1/task/title_character_retail_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "platform/dc/sdk_dc.h"
#if defined(SHENMUE_S1_SHC)
#include "s1/cloth_model_dc.h"
#endif
#include "s1/file_loader_dc.h"
#include "s1/input_dc.h"
#include "s1/motion_registry_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/char_image_dc.h"
#include "s1/task/ctrl_dc.h"

void TitleCharacter_InitializeWork(TitleCharacterWork *work) {
    work->state = 0;
    work->file = nullptr;
    work->model = nullptr;
    work->moveListState = 0;
}

#if !defined(SHENMUE_S1_SHC) || !defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void TitleCharacter_NoOp_0() {
}
#endif

void TitleCharacter_Cleanup(Character *character, void *data) {
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_PASSPORT)
    TitleCharacterWork *const work = (TitleCharacterWork *)data;
    void **const model = &character->model;
    *model = nullptr;
    CHAR_SetRenderOpacity(character, 0.0f);
    if (work->model) {
        PAKF_ReleaseCharacterModel(work->model);
        work->model = nullptr;
    }
#endif
}

int32_t CreateTitleCharacter(const char *directory, const char *filename, uint32_t id, const char *imageName) {
    MapControlData *control;
    Character *const character = CHAR_AddMapCharacter(3);
    if (!character)
        return 0;
    {
    TitleCharacterWork *const work =
        ((TitleCharacterWork *)(AllocateHeapMemoryMODL(character, SHEN_NAME_VALUE(COMPONENT_SPSS), sizeof(TitleCharacterWork), TitleCharacter_Callback)));
    if (!work)
        return 0;
    TitleCharacter_InitializeWork(work);
    control = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    CHID_Init(control->scenarioTask, id, character);
    SetHeapMemoryFreeCallback(character, SHEN_NAME_VALUE(COMPONENT_SPSS), TitleCharacter_Cleanup);
    work->file = ReadFile(directory, filename, SHEN_NAME_VALUE(COMPONENT_SPSS));
    work->model = PAKF_ReadStandalone(((PakChunkHeader *)(work->file)));
    control = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    MDLM_RegisterStandaloneModel(control->modelLoaderTask, imageName, directory, filename);
    IMGM_Allocate(character);
    control = ((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    IMGM_CreateSingle(character, control->modelLoaderTask, imageName);
    character->model = work->model->model;
    CHAR_SetRenderOpacity(character, 1.0f);
    CHAR_SetDefaultShadow(character);
    MOTM_Allocate(character, 0);
    CLIP_Allocate(character);
#if defined(SHENMUE_S1_SHC)
    CLMD_Allocate(character, 0);
#else
    CLMD_Setup(character, 0);
#endif
    OSAG_Allocate(character);
    return 1;
}
}

int32_t InitMTITL() {
    MOTN_AllocateMOTN(80, SHEN_NAME_VALUE(AREA_TITLE), "M_TITL.BIN");
    return CreateTitleCharacter("/scene/80/model/chara", "NZM_M.MT5", SHEN_NAME_VALUE(CHARACTER_HRSK), "NZM_M");
}

void TitleCharacter_Callback(Character *character, void *data) {
    TitleCharacterWork *const work = ((TitleCharacterWork *)(data));
    register MotionInformationWork *const motion = MOTN_getMOTM(character);
    switch (work->state) {
    case 0: {
        Vector3 position;
        work->state = 1;
        position.x = -2.1999998f;
        position.y = 0.0f;
        position.z = 0.7f;
        CHAR_SetWorldPosition(character, &position);
        CHAR_SetWorldYaw(character, 0x8000);
        CAME_GetEyePosition(&work->cameraPosition);
        SetNewAuthorGameState(9);
        CHAR_SetMotionFlags(character, 3, 1);
        MOTM_SetActive(character, 1);
        motion->motionFlags |= kTitlePendingMotionFlag;
        motion->pendingAnimId = kTitleMotion0;
        break;
    }
    case 1:
        if (((float)(MOTN_GetFrameCountFromAnimId(motion->currentAnimId))) / 2.0f > motion->frameTimer) {
            motion->motionFlags |= kTitlePendingMotionFlag;
            motion->pendingAnimId = kTitleMotion1;
            ++work->state;
        }
        break;
    case 2:
        if (motion->motionFlags & kTitleMotionCompleteFlag) {
            motion->motionFlags |= kTitlePendingMotionFlag;
            motion->pendingAnimId = kTitleMotion2;
            ++work->state;
        }
        break;
    case 3:
        if (motion->motionFlags & kTitleMotionCompleteFlag) {
            SetLookPointDetails(character, 16, &work->cameraPosition, 0);
            motion->motionFlags |= kTitlePendingMotionFlag;
            motion->pendingAnimId = kTitleMotion3;
            ++work->state;
        }
        break;
    case 4:
        if ((motion->motionFlags & kTitleMotionCompleteFlag) && RandomFloat() < 0.25f) {
            motion->motionFlags |= kTitlePendingMotionFlag;
            motion->pendingAnimId = kTitleMotion4;
            ++work->state;
        }
        break;
    case 5:
        if (motion->motionFlags & kTitleMotionCompleteFlag) {
            motion->motionFlags |= kTitlePendingMotionFlag;
            motion->pendingAnimId = kTitleMotion5;
            work->state = 3;
        }
        break;
    }
    if (!work->moveListState) {
        if (g_inputState.slots[0].pressedPriority == kTitleOpenMoveListButton) {
            CHAR_SetMotionFlags(character, 3, 0);
            work->moveListState = 1;
        }
    } else if (work->moveListState == 1) {
        EnqueueWZOG();
        work->moveListState = 2;
    } else if (g_inputState.slots[0].pressedPriority == kTitleCloseMoveListButton) {
        CHAR_SetMotionFlags(character, 3, 1);
        WZOG_RequestClose();
        work->moveListState = 0;
    }
}

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void TitleCharacter_NoOp_2() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void TitleCharacter_NoOp_3() {
}
#endif

#if SHENMUE_IS_S1
void TitleCharacter_NoOp_1() {
}
#endif

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1 && !defined(SHENMUE_S1_SHC)
const uint16_t kTitleCharacterMotions[6] = { kTitleMotion0, kTitleMotion1, kTitleMotion2, kTitleMotion3, kTitleMotion4, kTitleMotion5 };
#endif
