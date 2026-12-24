#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_CHAR_MAP_EVENTS_DC_HPP)
#define SHENMUE_S1_TASK_CHAR_MAP_EVENTS_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/chrd_dc.h"

enum MapEventKind SHEN_ENUM_BASE(uint32_t) { MEK_OnEnter = 0, MEK_OnAction = 1, MEK_OnEnterOnce = 2, MEK_OnActionOnce = 3, MEK_WhileInside = 4 };
#define TASK_MEVE ((shen_name)(SHEN_NAME4('M', 'E', 'V', 'E')))

struct CharacterMapEventWork {
    uint32_t flags;
    uint32_t event;
    uint32_t kind;
    uint8_t mask[32];
};


void MEVW_Allocate(Character *character);
void MEVW_Callback(Character *character, void *data);
void MEVW_SetMapEventsEnabled(Character *character, int32_t enabled);
void MEVW_SetMaskBit(CharacterMapEventWork *work, uint32_t bit, int32_t enabled);
int32_t MEVW_GetMaskBit(const CharacterMapEventWork *work, uint32_t bit);
void MEVW_SetCharacterEventMask(Character *character, uint32_t bit, int32_t enabled);
int32_t MEVW_GetCharacterEventMask(Character *character, uint32_t bit);
uint32_t MEVW_GetCurrentEvent(Character *character);
Task *MEVE_Init(int16_t queue);
void MEVE_Callback(TaskData *data);
void MapEventScenario_Parse(Character *character, Task *scenarioTask);
int32_t MEVE_IsActionPressed();

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/char_dc.h"
enum MapEventKind SHEN_ENUM_BASE(uint32_t) { MEK_OnEnter = 0, MEK_OnAction = 1, MEK_OnEnterOnce = 2, MEK_OnActionOnce = 3, MEK_WhileInside = 4 };
struct CharacterMapEventWork {
    uint32_t handled : 1;
    uint32_t enabled : 1;
    uint32_t reserved : 30;
    uint32_t event;
    uint32_t kind;
    uint8_t mask[32];
};


void MEVW_Allocate(Character *character);
void MEVW_Callback(Character *character, void *data);
void MEVW_SetMapEventsEnabled(Character *character, int32_t enabled);
Task *MEVE_Init(uint16_t queue);
void MEVE_Callback(TaskData *data);
void MapEventScenario_Parse(Character *character, Task *scenarioTask);
int32_t MEVE_IsActionPressed();
void MEVW_SetMaskBit(CharacterMapEventWork *work, uint32_t bit, int32_t enabled);
int32_t MEVW_GetMaskBit(const CharacterMapEventWork *work, uint32_t bit);
void MEVW_SetCharacterEventMask(Character *character, uint32_t index, int32_t enabled);
int32_t MEVW_GetCharacterEventMask(Character *character, uint32_t index);
uint32_t MEVW_GetCurrentEvent(Character *character);
int32_t MEVW_GetMapEventsEnabled(Character *character);

#endif

#endif
