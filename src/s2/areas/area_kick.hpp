#pragma once
#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/events/event_dc.h"
#define KICK_PLAYER SHEN_NAME4('R', 'Y', 'O', '_')
#define KICK_YUAN SHEN_NAME4('Y', 'U', 'A', '_')
#define KICK_INPUT SHEN_NAME4('B', 'T', 'D', '2')
#define KICK_INVALID 0xffffffffU
#define KICK_COMPANION SHEN_NAME4('R', 'E', 'N', '_')
#define KICK_DOOR SHEN_NAME4('R', '1', '4', '1')
#define KICK_TASK SHEN_NAME4('k', 'i', 'c', 'k')
#define KICK_INIT SHEN_NAME4('I', 'N', 'I', 'T')
#define KICK_AUT0 SHEN_NAME4('A', 'U', 'T', '0')
#define KICK_AB18 SHEN_NAME4('a', 'b', '1', '8')
#define KICK_AB19 SHEN_NAME4('a', 'b', '1', '9')
#define KICK_CHOICE_AUTHOR SHEN_NAME4('_', '_', '_', '0')
#define KICK_CINI SHEN_NAME4('C', 'I', 'N', 'I')
#define KICK_COIN SHEN_NAME4('C', 'O', 'I', 'N')
#define KICK_OMOT SHEN_NAME4('O', 'M', 'O', 'T')
#define KICK_URA_ SHEN_NAME4('U', 'R', 'A', '_')
#define KICK_TOUT SHEN_NAME4('T', 'O', 'U', 'T')
#define KICK_STRT SHEN_NAME4('S', 'T', 'R', 'T')
#define KICK_INPUT_AUTHOR SHEN_NAME4('_', '_', '_', '1')
#define KICK_WAIT SHEN_NAME4('W', 'A', 'I', 'T')
#define KICK_QTE_ SHEN_NAME4('Q', 'T', 'E', '_')
#define KICK_BATTLE_AUTHOR SHEN_NAME4('_', '_', '_', '2')
#define KICK_REQ_ SHEN_NAME4('R', 'E', 'Q', '_')
#define KICK_RES_ SHEN_NAME4('R', 'E', 'S', '_')
#define KICK_OK__ SHEN_NAME4('O', 'K', '_', '_')
#define KICK_FADE SHEN_NAME4('F', 'A', 'D', 'E')
#define KICK_NG__ SHEN_NAME4('N', 'G', '_', '_')
#define KICK_END_ SHEN_NAME4('E', 'N', 'D', '_')
#define KICK_IDLE SHEN_NAME4('I', 'D', 'L', 'E')
#define KICK_CYCLE_TASK SHEN_NAME4('c', 'y', 'l', 'f')
#define KICK_QEDJ SHEN_NAME4('Q', 'E', 'D', 'J')
void AreaKICKMain(void);
void KICK_KickDoor_Callback(void *data);
void WaitInputAuthor_Callback(void *data);
void ChoiceAuthor_Callback(void *data);
void BattleAuthor_Callback(void *data);
void AbortKickDoor(void *data);
void Exit(void);
void LoadKickDoorSound(void);
#else
#include "s2/area_event.hpp"

namespace shenmue::s2::areas {
void AreaKICKInit();
void AreaKICKMain(std::uintptr_t parameter);
void KICK_KickDoor_Callback(void *data);
extern const ScriptAreaDefinition areaKICKScriptDefinition;
} // namespace shenmue::s2::areas
#endif
