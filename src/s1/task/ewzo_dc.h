#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_EWZO_HPP)
#define SHENMUE_S1_TASK_EWZO_HPP
#include "shenmue_dc.h"
#include "s1/hlib_dc.h"

#include <stdbool.h>
#include <stdint.h>

#if SHENMUE_IS_DC && SHENMUE_IS_S1
SHEN_INLINE SHEN_CONSTEXPR const char *kMovePopupTrainingNames[4] = {"train moves equally", "Hand move", "Leg move", "Throw move"};
SHEN_INLINE SHEN_CONSTEXPR const char *kMovePopupHandNames[19] = {"Tiger Knuckle", "Elbow Slam", "Twist Knuckle", "Elbow Assault", "Upper Knuckle",
    "Sleeve Strike", "Rain Thrust", "Big Wheel", "TwinHandWaves", "Backfist Willow", "AvalancheLance", "KatanaMistSlash", "Mistral Flash", "Pit Blow",
    "Double Blow", "Swallow Flip", "Rising Flash", "Twin Blades", "Stab Armor"};
SHEN_INLINE SHEN_CONSTEXPR const char *kMovePopupLegNames[18] = {"Crescent Kick", "Trample Kick", "SideReaperKick", "AgainstCascade", "Surplice Slash",
    "Thunder Kick", "HoldAgainstLeg", "Brutal Tiger", "Dark Moon", "Cyclone Kick", "Windmill", "Swallow Dive", "Tornado Kick", "Nothing Skill", "Crawl Cyclone",
    "Mud Spider", "TwinSwallowLeap", "Shadow Reaper"};
SHEN_INLINE SHEN_CONSTEXPR const char *kMovePopupThrowNames[14] = {"Overthrow", "Sweep Throw", "Vortex Throw", "Mist Reaper", "Demon Drop", "Shoulder Buster",
    "Tengu Drop", "DarksideHazuki", "BackTwistDrop", "Shadow Step", "Arm Break Fire", "Tiger Storm", "Shadow Blade", "Cross Charge"};
#endif

enum { kEwzoUiElementIndex = 43 };
SHEN_INLINE SHEN_CONSTEXPR const char *kEwzoUiElementName = "UI_Game_Move_Learned";
SHEN_INLINE SHEN_CONSTEXPR SHEN_ARRAY(const char *, 3, kEwzoUiLabelNames) = {"Text_Line_1", "Text_Line_2", "Text_Line_3"};

enum SHEN_ENUM_CLASS EwzoUiEvent SHEN_ENUM_BASE(uint32_t) { Activate = 0, BindLabels = 1, Close = 2 };

struct EwzoUiBinding {
    uint8_t mode;
    uint8_t animationSetId;
    uint16_t moveId;
    const int16_t (*surfaceIds)[3];
    const char (*trainingText)[256];
    const char (*moveNameText)[256];
    const char (*resultText)[256];
};

typedef int32_t (*EwzoUiHandler)(EwzoUiEvent event, SHEN_CREF(EwzoUiBinding) binding);

extern Task *g_pMovePopupTask;
extern uint8_t g_pendingMovePopupAnimSetId;
extern uint16_t g_pendingMovePopupMoveId;
extern SHEN_ARRAY(int16_t, 3, g_movePopupSurfaceIds);
extern SHEN_ARRAY(char, 256, g_movePopupTrainingText);
extern SHEN_ARRAY(char, 256, g_movePopupMoveNameText);
extern SHEN_ARRAY(char, 256, g_movePopupResultText);

void EWZO_SetUiHandler(EwzoUiHandler handler);
EwzoUiBinding EWZO_GetUiBinding();
void EnqueueEWZO(uint8_t mode, uint16_t animationSetId, uint16_t moveId);
void EWZO_Callback(TaskData *taskData);
void EWZO_Destroy();
bool EWZO_ValidateLifecycle();

#endif
