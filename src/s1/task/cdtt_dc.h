#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_CDTT_HPP)
#define SHENMUE_S1_TASK_CDTT_HPP

#include "shenmue_dc.h"
#include "s1/cdtt_mode_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/cdtt_mode_dc.h"
#endif

#include "s1/hlib_dc.h"
#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

struct MapLoadingScreenEntry {
    const char *area;
    const char *filename;
    int16_t height;
    int16_t reserved;
};

#define TASK_LDTD ((shen_name)(SHEN_NAME4('L', 'D', 'T', 'D')))
#define TASK_LDAR ((shen_name)(SHEN_NAME4('L', 'D', 'A', 'R')))

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#define TASK_LDGJ ((shen_name)(SHEN_NAME4('L', 'D', 'G', 'J')))
SHEN_INLINE constexpr shen_name MAPINFO_LSCN = SHEN_NAME4('L', 'S', 'C', 'N');
#ifndef CDTT_JAPANESE
#define CDTT_JAPANESE 0
#endif
#if !CDTT_JAPANESE
SHEN_INLINE SHEN_CONSTEXPR const char *kCdttSpecialDateArchives[4] = {"LD_0101.GZ", "LD_1224.GZ", "LD_1225.GZ", "LD_1231.GZ"};
#endif
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_JP)
extern uint8_t kCdttWeekdayTextures[7];
#else
extern const uint8_t kCdttWeekdayTextures[7];
extern const uint8_t kCdttMonthTextures[7];
#endif

extern CDTTMode g_cdttMode;
extern int8_t g_cdttPresentation;
extern SHEN_BYTE *g_cdttMapChunk;
extern int32_t g_cdttLoadNumCount;
extern int16_t g_cdttAlpha;
extern int16_t g_cdttHeaderHeight;
extern int16_t g_cdttSpecialDateHeight;
extern uint8_t g_cdttExplicitLoadScreen;
extern int8_t g_cdttDateDigits[6];
extern int8_t g_cdttAmPm;
extern int8_t g_cdttTimeDigits[4];
extern int8_t g_cdttWeekday;
extern uint8_t g_cdttIntroDateTimeSet;
void CDTT_SetMode(CDTTMode mode);
void ResetSceneClock();
void InternalInit();
void IncrementCurrentDateTime_Wrapper();
int32_t CDTT_RecordLeavingArea();
void CDTT_PrepareLoadScreen(int32_t area);
void RenderLoadingScreen();
void CDTT_Init(int32_t mode, int32_t area);
void EndLoadingScreen();
void CDTT_Callback(TaskData *data);
void CDTT_FreeCallback(TaskData *data);
void CDTT_DrawLoadScreen(void *data);
#elif SHENMUE_IS_DC && SHENMUE_IS_DEMO
enum { kCdttSurfaceCount = 18 };
SHEN_INLINE constexpr MapLoadingScreenEntry kMapIdList[] = {{"D000", "LDDOBUIT.SPR", 256, 0},
    {"DKTY", "LDBUNKAD.SPR", 256, 0}, {"KOTO", "LDBUNKAD.SPR", 256, 0},
    {"JHD0", "LDHAZUKI.SPR", 256, 0}, {"JOMO", "LDOMOYA.SPR", 512, 0},
    {"OMIN", "LDOMOYA.SPR", 512, 0}, {"YDB1", "LDCHIKA.SPR", 512, 0},
    {"JU00", "LDYAMANO.SPR", 256, 0}, {"JD00", "LDSAKURA.SPR", 256, 0},
    {"DTAT", "LDTATOO.SPR", 512, 0}, {"TATQ", "LDTATOO.SPR", 512, 0},
    {"DAZA", "LDASIARK.SPR", 512, 0}, {"MFSY", "LDSINYKK.SPR", 512, 0},
    {"ARAR", "LDASIARK.SPR", 512, 0}, {"MS08", "LDDAI8SO.SPR", 512, 0},
    {"DTKY", "LDRIYOMA.SPR", 512, 0}, {"MKSG", "LDSOUKOG.SPR", 256, 0},
    {"DSKI", "LDSEKAIR.SPR", 512, 0}, {"DCHA", "LDAJIITI.SPR", 256, 0},
    {"DBHB", "LDBARHAR.SPR", 512, 0}, {"DGCT", "LDGAMEYU.SPR", 512, 0},
    {"DSBA", "LDSOBAYA.SPR", 512, 0}, {"DJAZ", "LDBARMJQ.SPR", 256, 0},
    {"DBYO", "LDBARYKS.SPR", 512, 0}, {"DRSA", "LDROSIYA.SPR", 512, 0},
    {"DCBN", "LDTOMATO.SPR", 512, 0}, {"DRHT", "LDRYURIH.SPR", 512, 0},
    {"DRME", "LDMANPUK.SPR", 256, 0}, {"DMAJ", "LDDAISAN.SPR", 256, 0},
    {"DPIZ", "LDBPIZZA.SPR", 512, 0}, {"DSUS", "LDTAKARA.SPR", 256, 0},
    {"DYKZ", "LDNAGAIK.SPR", 256, 0}, {"DURN", "LDRAPISU.SPR", 256, 0},
    {"DSLI", "LDLINDA.SPR", 256, 0}, {"DKPA", "LDKARAOK.SPR", 512, 0},
    {"JABE", "LDABESYO.SPR", 512, 0}, {"MN02", "LDDAI2SO.SPR", 512, 0},
    {"MN03", "LDDAI3SO.SPR", 512, 0}, {"MN04", "LDDAI4SO.SPR", 512, 0},
    {"MN12", "LDDAI12S.SPR", 512, 0}, {"MN13", "LDDAI13S.SPR", 512, 0},
    {"MN14", "LDDAI14S.SPR", 512, 0}, {"JOMO", "LDRROOMK.SPR", 512, 0},
    {"JOMO", "LD4DAYAF.SPR", 512, 0}, {"JOMO", "LDKITAKU.SPR", 256, 0},
    {"DHQB", "LDBARHAR.SPR", 512, 0}, {"99", nullptr, 0, 0}};
SHEN_INLINE constexpr MapLoadingScreenEntry kDebugMapIdList[] = {{"TIKN", "LDDOBUIT.SPR", 256, 0},
    {"GSEN", "LDGAMEYU.SPR", 512, 0}, {"EPLG", "LDGAMEYU.SPR", 512, 0},
    {"TOUR", "LDSEKAIR.SPR", 512, 0}, {"SUSI", "LDTAKARA.SPR", 256, 0},
    {"99", nullptr, 0, 0}};
SHEN_INLINE SHEN_CONSTEXPR const char *kCdttForkliftAreas[4] = {"SYPF", "CHAF", "KOTF", "GICF"};
SHEN_INLINE SHEN_CONSTEXPR const char *kCdttRaceAreas[4] = {"HGRF", "HGYF", "HGMF", "HGSF"};

extern CDTTMode g_cdttMode;
extern Task *g_cdttTask;
extern int32_t g_cdttSurfaces[kCdttSurfaceCount];
extern int32_t g_cdttHeaderSurface;
extern int32_t g_cdttLoadNumCount;
extern int16_t g_cdttAlpha;
extern int16_t g_cdttHasHeader;
extern int16_t g_cdttHeaderHeight;
extern int8_t g_cdttPresentation;
extern int8_t g_cdttDateDigits[6];
extern int8_t g_cdttAmPm;
extern int8_t g_cdttTimeDigits[4];
extern int32_t g_cdttIntroDateTimeSet;

void CDTT_SetMode(CDTTMode mode);
void IncrementCurrentDateTime_Wrapper();
void RenderLoadingScreen();
void BeginLoadingScreen();
void EndLoadingScreen();
void CDTT_Init();
void CDTT_Callback(TaskData *data);
void CDTT_FreeCallback(TaskData *data);
void CDTT_DrawLoadScreen();
#endif

#endif
