#ifndef SHENMUE_S2_HPAM_DC_H
#define SHENMUE_S2_HPAM_DC_H
#include "s2/areas/map_stand_dc.h"
void HPAM_main_func(unsigned int request) __attribute__((section(".text.entry")));
void MapStandEventCallback(void *data);
int MapStandBuy(MapStandEventWork *work);
int MapStandOwned(MapStandEventWork *work);
void MapStandDescribe(MapStandEventWork *work, int mode);
void MapStandExitCallback(void *data);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
enum { HPAM_BUY_ASSERT_LINE = 543, HPAM_STAND_ASSERT_LINE = 731, HPAM_MODE_ASSERT_LINE = 737, HPAM_REPLY_ASSERT_LINE = 782 };
#else
enum { HPAM_BUY_ASSERT_LINE = 546, HPAM_STAND_ASSERT_LINE = 734, HPAM_MODE_ASSERT_LINE = 740, HPAM_REPLY_ASSERT_LINE = 785 };
#endif
#endif
