#pragma once
#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/events/event_dc.h"
enum { ryo = SHEN_NAME4('R', 'Y', 'O', '_'), npc = SHEN_NAME4('K', 'N', 'K', '_'), invalid = 0xffffffffU };
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#define BOK2_EXIT_Z 278.55f
enum { BOK2_PREPARE_MOTION = 0x2b8b, BOK2_PREPARE_DELAY = 200 };
extern unsigned int itemIndex, itemId;
#else
#define BOK2_EXIT_Z 275.56f
enum { BOK2_PREPARE_MOTION = 0x1897, BOK2_PREPARE_DELAY = 185 };
#endif
extern unsigned int items[];
extern Vector3i holdRotation, bowRotation;
extern int handHold[];
extern const char *voices[];
extern shen_name localBase, itemModel, loaded[];
void AreaBOK2Main(void *parameter);
void MoveBokCharacter(shen_name name, const Vector3 *position, int yaw);
void RequestBokMotion(shen_name name, int motion);
void MoveBokXYZ(shen_name name, float x, float y, float z, int yaw);
void StopBokPlayer_Callback(void *parameter);
void Initialize_Callback(void *parameter);
void Setup_Callback(void *parameter);
void Prepare_Callback(void *parameter);
void ItemWait_Callback(void *parameter);
void Start_Callback(void *parameter);
void Walk_Callback(void *parameter);
void Walk2_Callback(void *parameter);
void Walk3_Callback(void *parameter);
void EndFade_Callback(void *parameter);
void End_Callback(void *parameter);
void Restore(void);
int BokDialogue(int phase, int parameter);
#else
#include "s2/area_event.hpp"
namespace shenmue::s2::areas {
void AreaBOK2Init();
void AreaBOK2Main(std::uintptr_t parameter);
extern const ScriptAreaDefinition areaBOK2ScriptDefinition;
} // namespace shenmue::s2::areas

#endif
