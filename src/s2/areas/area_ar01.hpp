#pragma once
#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/events/event_dc.h"
#include "s2/event_queued_dc.h"
#include "s2/event_sleep_dc.h"
#define RYO SHEN_NAME4('R', 'Y', 'O', '_')
extern unsigned int areaFlags;
void AreaMain(unsigned int parameters);
void AreaCleanup(int night);
void AR01Audio(int night);
void AR01MainLoop(void *data);
void AR01ChangeInn(void *data);
void AR01ChangeInnWaitMotion(void *data);
void AR01ChangeInnPlace(void *data);
void AR01ChangeInnFinish(void *data);
void AR01CheckSleep(void);
void AR01SetInnSide(int inside);
int AR01GetInnSide(void);
void AR01Wave(void *data);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void AR01SetupSleep(void);
#else
void AR01SetupSleep(unsigned int parameters);
#endif
void AR01Sleep(void);
void AR01SleepPromptCallback(void *data);
extern shen_name ar01SleepActors[];
void AR01SleepPrompt(void *data);
void AR01LoadSleepPackage(void);
void AR01StartSleepAuthor(void);
void AR01SelectBadEnding(void);
void AR01StartWakeAuthor(void);
void AR01PlaceAfterWake(void);
void AR01FinishSleep(void);
void AR01CancelSleep(void);
extern unsigned char sleepLatch;
extern SleepTriggerBox sleepTriggerBox;
extern const void *ar01MapCallbacks[];
extern const char ar01AudioName[];
extern Vector3 ar01Inside, ar01Outside;
extern float ar01RainClip[];

#else

#include "s2/area_event.hpp"

namespace shenmue::s2::areas {

extern const GameplayAreaDefinition areaAR01GameplayDefinition;
} // namespace shenmue::s2::areas

#endif
