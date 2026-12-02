#ifndef SHENMUE_S2_QPAM_DC_H
#define SHENMUE_S2_QPAM_DC_H
#include "s2/areas/map_stand_dc.h"
#define QPAM_RYO SHEN_NAME4('R', 'Y', 'O', '_')
void QpamMain(unsigned int request) __attribute__((section(".text.entry")));
void QpamCallback(void *data);
int QpamBuy(MapStandEventWork *work);
int QpamOwned(MapStandEventWork *work);
void QpamDescribe(MapStandEventWork *work, int mode);
void QpamExitCallback(void *data);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void QpamShowDebugMessage(const char *text);
void QpamEndDebugMessage(void *data);
enum { QPAM_BUY_ASSERT_LINE = 475, QPAM_STAND_ASSERT_LINE = 641, QPAM_MODE_ASSERT_LINE = 647, QPAM_REPLY_ASSERT_LINE = 692 };
#else
enum { QPAM_BUY_ASSERT_LINE = 478, QPAM_STAND_ASSERT_LINE = 644, QPAM_MODE_ASSERT_LINE = 650, QPAM_REPLY_ASSERT_LINE = 695 };
#endif
#endif
