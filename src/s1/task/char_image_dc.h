#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_CHAR_IMAGE_DC_HPP)
#define SHENMUE_S1_TASK_CHAR_IMAGE_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
SHEN_INLINE SHEN_CONSTEXPR const char *kImageAnimationTokens[] = {"Num", "Loop", "Wait", "Kind", nullptr};
SHEN_INLINE SHEN_CONSTEXPR const char *kCharacterBoneTypes[] = {
    "AKI", "BIG", "CHA", "DEB", "KKO", "GEN", "IWA", "JIJ", "KOD", "KOK", "OHS", "REN", "SYP", "YKI", "YUA", "SIN", "CAT", "YAG", "DOG", "PNW",
#if SHENMUE_IS_S1
    "KCT"
#endif
};

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/char_retail_dc.h"
#endif

#include "s1/task/mdlm_dc.h"

#define IMAGE_SLOT_TABLE ((shen_name)(SHEN_NAME4('H', 'I', 'M', 'G')))
enum ImageCycleMode SHEN_ENUM_BASE(uint8_t) { ICM_Stopped = 0, ICM_Forward = 1, ICM_PingPong = 2 };
enum ImageCycleFlag SHEN_ENUM_BASE(uint8_t) { ICF_Reverse = 1, ICF_Finished = 0x80 };

struct ImageModuleWork {
    Task *modelLoaderTask;
    MdlmImageSlot **images;
    uint8_t imageCount;
    uint8_t requestedImage;
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
    ImageCycleMode cycleMode;
    uint8_t cycleFlags;
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
    uint8_t previousImage;
    ImageCycleMode cycleMode;
    uint8_t cycleFlags;
    SHEN_BYTE reserved0d[3];
#endif
    int32_t repeatCount;
    uint8_t frameDelay;
    uint8_t frameCounter;
    uint16_t basePoseId;
};

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
void IMGM_InitializeWork(ImageModuleWork *work);
void *IMGM_UpdateInstances(ImageModuleWork *work, const Vector3 *position);
void IMGM_ReleaseImages(ImageModuleWork *work);
void IMGM_CreateImages(ImageModuleWork *work, Task *loader, const char *name, int32_t count);
void IMGM_SetAnimation(ImageModuleWork *work, int32_t mode, int32_t repeats, int32_t delay);
int32_t IMGM_GetBasePoseId(Character *character);
void IMGM_Release(Character *character);
void IMGM_CreateSingle(Character *character, Task *loader, const char *name);
void IMGM_Allocate(Character *character);
void IMGM_Callback(Character *character, void *data);
void IMGM_Cleanup(Character *character, void *data);
void IMGM_ApplyDefinition(Character *character, Task *loader, SHEN_CONST SceneTokenArgument *arguments, int32_t count);
void IMGM_Create(Character *character, Task *loader, const char *name, int32_t count);
void IMGM_SetCycleParameters(Character *character, int32_t mode, int32_t repeats, int32_t delay);
PackModel *IMGM_GetSelectedModel(Character *character);
uint32_t IMGM_GetSelectedModelName(Character *character);
void BONE_Allocate(Character *character, const char *name);
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
void BONE_Allocate(Character *character, const char *name);
void IMGM_ApplyDefinition(Character *character, Task *loader, SHEN_CONST SceneTokenArgument *arguments, int32_t count);
void IMGM_SetAnimation(ImageModuleWork *work, int32_t mode, int32_t repeats, int32_t delay);
void IMGM_SetCycleParameters(Character *character, int32_t mode, int32_t repeats, int32_t delay);
void IMGM_InitializeWork(ImageModuleWork *work);
void *IMGM_UpdateInstances(ImageModuleWork *work, Vector3 *position);
void IMGM_ReleaseImages(ImageModuleWork *work);
void IMGM_CreateImages(ImageModuleWork *work, Task *loader, const char *name, int32_t count);
void IMGM_Allocate(Character *character);
void IMGM_Callback(Character *character, void *data);
void IMGM_Cleanup(Character *character, void *data);
void IMGM_UpdateCharacterModel(Character *character, ImageModuleWork *work);
void IMGM_CreateSingle(Character *character, Task *loader, const char *name);
void IMGM_Release(Character *character);
int32_t IMGM_GetBasePoseId(Character *character);
void IMGM_Create(Character *character, Task *loader, const char *name, int32_t count);
void IMGM_SetRequestedImage(Character *character, int32_t image);
PackModel *IMGM_GetSelectedModel(Character *character);
uint32_t IMGM_GetSelectedModelName(Character *character);
#endif

#endif
