#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_DRWP_HPP)
#define SHENMUE_S1_TASK_DRWP_HPP
#include "shenmue_dc.h"
#include "s1/hlib_dc.h"

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

struct DRWPEntitySlot {
    float renderDistance;
    Character *character;
};


#if SHENMUE_IS_DC && SHENMUE_IS_DEMO

extern DRWPEntitySlot g_characterDrawSlots[33];
extern int32_t g_characterDrawCount;
extern int32_t g_characterAcceptedDrawCount;
extern int32_t g_characterObjectDrawCount;
extern int32_t g_MaxEntitiesPerType;
extern Character *g_CEWP_Ptr_0;
extern float g_fLightingIntensity;

int32_t DRWP_DispatchCharacter(Character *character, int32_t parameter);
int32_t DRWP_CollectCharacter(Character *character, int32_t parameter);
int32_t DRWP_DrawObject(Character *character, int32_t parameter);
int32_t DRWP_SetMaximumCharacters(int32_t count);
void DRWP_DrawSortedCharacters();
void CharDraw_DRWP(TaskData *taskData);

#else

struct DRWP_t {
    SHEN_BYTE reserved000[sizeof(void *) * 2];
    DRWPEntitySlot entitySlots[33];
    int32_t entityCount;
    int32_t reserved224;
    int32_t acceptedCandidateCount;
    int32_t frameCount;
};






Task *DRWP_Init(int16_t queue);
int32_t DRWP_SetMaximumCharacters(int32_t count);
void charaSetupLightOverride(Character *character);

void CharDraw_DRWP(TaskData *taskData);

extern Task *g_DRWP_MainTask;
extern int32_t g_MaxEntitiesPerType;
extern int32_t g_bShouldDraw;
extern Character *g_CEWP_Ptr_0;
extern int32_t g_bDisableGlobalLightingAdjustment;
extern int32_t g_restoreCharacterLightMask;
extern float g_fLightingIntensity;

void UpdateGlobalLighting();
void charaEvaluateLightOverride();
void charaRestoreLightOverride();

#endif

#endif
