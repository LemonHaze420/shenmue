#if !defined(__cplusplus) && !defined(SHENMUE_S1_MOTION_REGISTRY_HPP)
#define SHENMUE_S1_MOTION_REGISTRY_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/startup_assets_dc.h"

typedef BaseMotionFile MotnFileNode;
#define TASK_UNFO ((shen_name)(SHEN_NAME4('U', 'N', 'F', 'O')))
#define MOTION_FILE_STORAGE ((shen_name)(SHEN_NAME4('M', 'O', 'T', 'I')))
void *UNFO_AllocateZeroedMemory(uint32_t size);
void UNFO_FreeMemory(void *memory);
void MOTN_InitializeMapState();
MotnFileNode *MOTN_FindFileForAnimId(uint16_t animationId);
SHEN_CONST struct MotnAnimationHeader *MOTN_GetDataForAnimId(uint16_t animationId);
int32_t MOTN_FindFileHandleForAnimId(uint16_t animationId);
int32_t MOTN_ReadMOTNHeader(void *motionData);
int32_t MOTN_AllocateMOTN(int32_t sceneId, uint32_t areaId, const char *filename);
int32_t ReallocateUNFO(int32_t handle);
int32_t AllocateUNFO_2(int32_t handle);
#if SHENMUE_IS_S1
int32_t MOTN_LoadFromDirectory(const char *directory, const char *filename);
MotnFileNode *MOTN_AllocateFileNode();
void MOTN_FreeFileNode(MotnFileNode *node);
#endif

#endif

#endif
