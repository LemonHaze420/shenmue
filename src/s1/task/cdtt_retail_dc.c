#include "shenmue_dc.h"

#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_JP)
#define CDTT_JAPANESE 1
#else
#define CDTT_JAPANESE 0
#endif
#if defined(SHENMUE_S1_SHC) && !defined(SHENMUE_TARGET_S1_DC_PASSPORT)
#define CDTT_RETAIL 1
#else
#define CDTT_RETAIL 0
#endif
#define ENUM_VALUE(type, name) name
#include "s1/task/cdtt_retail_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "platform/dc/sdk_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/initialization_dc.h"
#include "s1/render_callbacks_dc.h"
#include "s1/screen_space_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/frontend_state_retail_dc.h"
#include "s1/task/paus_dc.h"
#include "s1/task/scrl_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/task/scen/flags_retail_dc.h"
#include "s1/task/time_dc.h"
#include "s1/texture_loader_dc.h"
#include "s1/texture_retail_dc.h"
#include <string.h>

#if CDTT_JAPANESE
#include "s1/player_stats_dc.h"
static int16_t g_cdttHasHeader;
static int16_t g_cdttHasDate;
static uint8_t g_cdttLoadType;
uint8_t kCdttWeekdayTextures[7] = {19, 21, 15, 20, 17, 16, 10};
static const char *kCdttSpecialDateArchives[5] = {
    "LD_0101.GZ", "LD_0214.GZ", "LD_1224.GZ", "LD_1225.GZ", "LD_1231.GZ"
};
static int32_t kCdttSpecialHeights[5] = {128, 512, 512, 512, 256};
#endif

SHEN_BYTE *g_cdttMapChunk = nullptr;
int32_t g_cdttLoadNumCount = 0;
int16_t g_cdttAlpha = 0;
int16_t g_cdttHeaderHeight = 0;
int16_t g_cdttSpecialDateHeight = 0;
uint8_t g_cdttExplicitLoadScreen = 0;
int8_t g_cdttYearTens = 0;
int8_t g_cdttYearOnes = 0;
int8_t g_cdttMonthTens = 0;
int8_t g_cdttMonthOnes = 0;
int8_t g_cdttDayTens = 0;
int8_t g_cdttDayOnes = 0;
int8_t g_cdttAmPm = 0;
int8_t g_cdttHourTens = 0;
int8_t g_cdttHourOnes = 0;
int8_t g_cdttMinuteTens = 0;
int8_t g_cdttMinuteOnes = 0;
int8_t g_cdttWeekday = 0;
uint8_t g_cdttIntroDateTimeSet = 0;

#if defined(SHENMUE_S1_SHC) && (defined(SHENMUE_TARGET_S1_DC_JP) || defined(SHENMUE_TARGET_S1_DC_PASSPORT))
#define CDTT_HEIGHT(height) 256
#else
#define CDTT_HEIGHT(height) (height)
#endif
#if !defined(SHENMUE_S1_SHC)
SHEN_INLINE
#endif
const MapLoadingScreenEntry kMapIdList[] = {{"D000", "LDDOBUIT.GZ", 256, 0}, {"DKTY", "LDBUNKAD.GZ", 256, 0}, {"KOTO", "LDBUNKAD.GZ", 256, 0},
    {"JHD0", "LDHAZUKI.GZ", CDTT_HEIGHT(512), 0}, {"JOMO", "LDOMOYA.GZ", 512, 0}, {"OMIN", "LDOMOYA.GZ", 512, 0}, {"YDB1", "LDCHIKA.GZ", 512, 0},
    {"JU00", "LDYAMANO.GZ", 256, 0}, {"JD00", "LDSAKURA.GZ", 256, 0}, {"DTAT", "LDTATOO.GZ", 512, 0}, {"TATQ", "LDTATOO.GZ", 512, 0},
    {"DAZA", "LDASIARK.GZ", 512, 0}, {"MFSY", "LDSINYKK.GZ", 512, 0}, {"ARAR", "LDASIARK.GZ", 512, 0}, {"MS08", "LDDAI8SO.GZ", CDTT_HEIGHT(512), 0},
    {"DTKY", "LDRIYOMA.GZ", 512, 0}, {"MKSG", "LDKYUSOK.GZ", CDTT_HEIGHT(512), 0}, {"DSKI", "LDSEKAIR.GZ", 512, 0}, {"DCHA", "LDAJIITI.GZ", CDTT_HEIGHT(512), 0},
    {"DBHB", "LDBARHAR.GZ", 512, 0}, {"DGCT", "LDGAMEYU.GZ", 512, 0}, {"DSBA", "LDSOBAYA.GZ", 512, 0}, {"DJAZ", "LDBARMJQ.GZ", CDTT_HEIGHT(128), 0},
    {"DBYO", "LDBARYKS.GZ", 512, 0}, {"DRSA", "LDROSIYA.GZ", 512, 0}, {"DCBN", "LDTOMATO.GZ", 512, 0}, {"DRHT", "LDRYURIH.GZ", 512, 0},
    {"DRME", "LDMANPUK.GZ", CDTT_HEIGHT(512), 0}, {"DMAJ", "LDDAISAN.GZ", 256, 0}, {"DPIZ", "LDBPIZZA.GZ", 512, 0}, {"DSUS", "LDTAKARA.GZ", 256, 0},
    {"DYKZ", "LDNAGAIK.GZ", CDTT_HEIGHT(512), 0}, {"DURN", "LDRAPISU.GZ", 256, 0}, {"DSLI", "LDLINDA.GZ", 256, 0}, {"DKPA", "LDKARAOK.GZ", 512, 0},
    {"JABE", "LDABESYO.GZ", 256, 0}, {"MN01", "LDDAI1SO.GZ", CDTT_HEIGHT(512), 0}, {"MN02", "LDDAI2SO.GZ", CDTT_HEIGHT(512), 0}, {"MN03", "LDDAI3SO.GZ", CDTT_HEIGHT(512), 0},
    {"MN04", "LDDAI4SO.GZ", CDTT_HEIGHT(512), 0}, {"MN05", "LDDAI5SO.GZ", CDTT_HEIGHT(512), 0}, {"MN06", "LDDAI6SO.GZ", CDTT_HEIGHT(512), 0}, {"MN07", "LDDAI7SO.GZ", CDTT_HEIGHT(512), 0},
    {"MN08", "LDDAI8SO.GZ", CDTT_HEIGHT(512), 0}, {"MN09", "LDDAI9SO.GZ", CDTT_HEIGHT(512), 0}, {"MN10", "LDDAI10S.GZ", CDTT_HEIGHT(512), 0}, {"MN11", "LDDAI11S.GZ", CDTT_HEIGHT(512), 0},
    {"MN12", "LDDAI12S.GZ", CDTT_HEIGHT(512), 0}, {"MN13", "LDDAI13S.GZ", CDTT_HEIGHT(512), 0}, {"MN14", "LDDAI14S.GZ", CDTT_HEIGHT(512), 0}, {"MN15", "LDDAI15S.GZ", CDTT_HEIGHT(512), 0},
    {"MN16", "LDDAI16S.GZ", CDTT_HEIGHT(512), 0}, {"MN17", "LDDAI17S.GZ", CDTT_HEIGHT(512), 0}, {"OP00", "LD4DAYAF.GZ", 512, 0}, {"JOMO", "LDKITAKU.GZ", 256, 0},
    {"DHQB", "LDBARHAR.GZ", 512, 0}, {"DSLT", "LDSLOTHO.GZ", 512, 0}, {"MS8A", "LDDAI8SO.GZ", CDTT_HEIGHT(512), 0}, {"MS8S", "LDDAI8SO.GZ", CDTT_HEIGHT(512), 0},
    {"MO01", "LDJIMSYO.GZ", CDTT_HEIGHT(512), 0}, {"MKS1", "LDDAI1SO.GZ", CDTT_HEIGHT(512), 0}, {"MKS2", "LDDAI2SO.GZ", CDTT_HEIGHT(512), 0}, {"MKS3", "LDDAI3SO.GZ", CDTT_HEIGHT(512), 0},
    {"MKS4", "LDDAI4SO.GZ", CDTT_HEIGHT(512), 0}, {"MKS5", "LDDAI5SO.GZ", CDTT_HEIGHT(512), 0}, {"MKS6", "LDDAI6SO.GZ", CDTT_HEIGHT(512), 0}, {"MKS7", "LDDAI7SO.GZ", CDTT_HEIGHT(512), 0},
    {"MKS8", "LDDAI8SO.GZ", CDTT_HEIGHT(512), 0}, {"MKS9", "LDDAI9SO.GZ", CDTT_HEIGHT(512), 0}, {"TOKI", "LDROSIYA.GZ", 512, 0}, {"JD00", "LDKOUJIG.GZ", CDTT_HEIGHT(512), 0},
    {"GMCT", "LDGAMEYU.GZ", 512, 0}, {"MN18", "LDDAI18S.GZ", CDTT_HEIGHT(512), 0}, {"MO99", "LDDAI8SO.GZ", CDTT_HEIGHT(512), 0}, {"MKS0", "LDDAI10S.GZ", CDTT_HEIGHT(512), 0},
    {"MKYU", "LDKYUKEI.GZ", 512, 0}, {"MA00", "LDSINYKK.GZ", 512, 0}, {"JOMO", "LDRYROOM.GZ", 256, 0}, {"TERY", "LDSINYKK.GZ", 512, 0},
    {"MSYO", "LDWASYOK.GZ", 512, 0}, {"BETD", "LDHAZUKI.GZ", CDTT_HEIGHT(512), 0}, {"DNOZ", "LDSAKURA.GZ", 256, 0}, {"MSBS", "LDHAZUKI.GZ", CDTT_HEIGHT(512), 0},
    {"YDMA", "LDHAZUKI.GZ", CDTT_HEIGHT(512), 0}, {"OP00", "LDOPNING.GZ", 256, 0}, {"9999", nullptr, 0, 0}};
#undef CDTT_HEIGHT

#if !defined(SHENMUE_S1_SHC)
SHEN_INLINE
#endif
const MapLoadingScreenEntry kDebugMapIdList[] = {"9999", nullptr, 0, 0};

#if CDTT_RETAIL
static int8_t kScenarioFlagBitMasks[8] = {1, 2, 4, 8, 16, 32, 64, -128};
#else
static const int8_t kScenarioFlagBitMasks[8] = {1, 2, 4, 8, 16, 32, 64, -128};
#endif

void EndLoadingScreen() {
    int32_t active = 0;
    if (g_cdttLoadNumCount) {
        active = 1;
    } else {
        const int32_t mode = g_cdttMode;
        if (mode == ENUM_VALUE(CDTTMode, SkipLoadScreenRenderAlt))
            active = 1;
        else if (mode == ENUM_VALUE(CDTTMode, SkipLoadScreenRender))
            active = 1;
    }
    if (active) {
        Task **task = &g_cdttTask;
        TaskCallback release = ((TaskCallback)(CDTT_FreeCallback));
        if (!*task) {
            *task = HLib_EnqueueTaskWithoutParameter(g_cdttMapChunk ? ((TaskCallback)(CDTT_Callback)) : release, 4, 0);
            g_cdttAlpha = 255;
        } else {
            HLib_SetTaskMainCallback(*task, release);
        }
    }
}

void Script_cdttLoadScrUtils(ScenarioContext *unused, void *params) {
    switch (*((const int32_t *)(params))) {
    case 0:
        CDTT_Init(0, 0);
        break;
    case 1:
        EndLoadingScreen();
        break;
    case 2:
        CDTT_Init(1, *((const int32_t *)((const uint32_t *)(params) + 1)));
        break;
    }
}

bool GetFlag(int32_t rawFlag) {
    ScenarioFlagTables tables;
    int16_t flag;
    SCEN_GetFlagTablePointers(&tables);
    flag = ((int16_t)(rawFlag));
    if (flag < 0x2000)
        return (tables.globalFlagBits[flag >> 3] & kScenarioFlagBitMasks[flag & 7]) != 0;
    return false;
}

#if CDTT_JAPANESE
extern int32_t g_loadingSprite;

void DrawLoadingGraphics(uint32_t colour) {
    OriginalStrip strip;

    (&strip)->flags = 0;
    (&strip)->corner0 = 0xffffffff;
    (&strip)->vertexCount = 0;
    (&strip)->normalizedY1 = (&strip)->normalizedX2 = 0.0f;
    (&strip)->normalizedY2 = (&strip)->normalizedX3 = 1.0f;
    (&strip)->normalizedY3 = 0.0f;

    (&strip)->corner0 = colour | 0x00ffffffU;
    (&strip)->flags |= 0x400;
    PlaceScreenQuad(&strip, 5, 128, 432, 160, 168);
    SetRenderFlags_UnmapAndDraw_0(&strip, g_loadingSprite, 6.0f);
}
#elif CDTT_RETAIL
#include "s1/task/pack_retail_dc.h"
extern int32_t g_loadingSprite;
#include "s1/loading_sprite_dc.inc"
#endif

int32_t CDTT_RecordLeavingArea() {
    char area[5];
    union {
        uint32_t value;
        char bytes[4];
    } id;
    id.value = g_areaId;
    area[0] = id.bytes[0];
    area[1] = id.bytes[1];
    area[2] = id.bytes[2];
    area[3] = id.bytes[3];
    area[4] = 0;
    g_cdttPresentation = 0;
    if (!SIMM_CompareNames(area, "JOMO"))
        g_cdttPresentation = 1;
    else if (!SIMM_CompareNames(area, "JHD0"))
        g_cdttPresentation = 2;
    else if (!SIMM_CompareNames(area, "YDB1"))
        g_cdttPresentation = 3;
    return g_cdttPresentation;
}

void IncrementCurrentDateTime_Wrapper() {
    GameDateTime date;
    date.year = 0;
    date.month = 0;
    date.day = 0;
    date.hours = 0;
    date.minutes = 0;
    date.seconds = 0;
    IncrementCurrentDateTime(&(g_currentDateTime), &date);
    if (g_sceneId != 80) {
        uint32_t id;
        char area[5];
        const char *bytes = (const char *)&id;
        id = g_areaId;
        area[0] = bytes[0];
        area[1] = bytes[1];
        area[2] = bytes[2];
        area[3] = bytes[3];
        area[4] = 0;
        if (g_cdttMode == ENUM_VALUE(CDTTMode, GameplayDateSetup) || g_cdttMode == ENUM_VALUE(CDTTMode, TitleOrIntroDateSetup)) {
            if (g_sceneId == 1 && !SIMM_CompareNames("OP00", area)) {
                date.year = 86;
                date.month = 11;
                date.day = 29;
                date.hours = 16;
                date.minutes = 0;
                date.seconds = 0;
                SetNewDateTime(&(date));
                g_cdttIntroDateTimeSet = 1;
            } else if (g_cdttMode == ENUM_VALUE(CDTTMode, GameplayDateSetup)) {
                date.year = 86;
                date.month = 12;
                date.day = 3;
                TIME_UpdateDateTime(&date, 0);
                date.hours = 8;
                date.minutes = 30;
                date.seconds = 0;
                TIME_UpdateDateTime(&date, 2);
            }
        }
    }
}

void RenderLoadingScreen() {
    CDTT_PrepareLoadScreen(0);
    g_cdttAlpha = 0;
    while (g_cdttAlpha <= 255) {
        CDTT_DrawLoadScreen(nullptr);
        SubmitFrame();
        g_cdttAlpha = ((int16_t)(g_cdttAlpha + 8));
    }
}

void CDTT_PrepareLoadScreen(int32_t area) {
    char idName[4];
#if !CDTT_JAPANESE
    int32_t found;
#endif
    int32_t specialDate;
    GameDateTime date;
    int8_t hours;
    const MapLoadingScreenEntry *entries;
    int32_t index;
    uint32_t luminance;
    IncrementCurrentDateTime_Wrapper();
    g_cdttTask = nullptr;
    g_cdttLoadNumCount = 0;
    g_cdttExplicitLoadScreen = 0;
    g_cdttMapChunk = MAPINFO_FindNativeChunk(&MAPINFO_LSCN, MAPCTRL_GetMapInfo());
#if !CDTT_JAPANESE
    found = 0;
#endif
    specialDate = 0;
    if (((int8_t)(g_cdttMode)) >= 9)
        g_cdttMode = ENUM_VALUE(CDTTMode, None);
    if (g_cdttMode == ENUM_VALUE(CDTTMode, SkipLoadScreenRenderAlt) || g_cdttMode == ENUM_VALUE(CDTTMode, SkipLoadScreenRender))
        return;

    shenGetCurrentDateTime(&date);
    g_cdttYearTens = ((int8_t)(date.year)) / 10;
    g_cdttYearOnes = ((int8_t)(date.year)) % 10;
    g_cdttMonthTens = ((int8_t)(date.month)) / 10;
    g_cdttMonthOnes = ((int8_t)(date.month)) % 10;
    g_cdttDayTens = ((int8_t)(date.day)) / 10;
    g_cdttDayOnes = ((int8_t)(date.day)) % 10;
#if CDTT_JAPANESE
    g_cdttHasDate = 0;
#endif
    if (g_cdttMode == ENUM_VALUE(CDTTMode, SpecialDate)) {
        if (((int8_t)(date.month)) == 1 && ((int8_t)(date.day)) == 1)
            specialDate = 1;
#if CDTT_JAPANESE
        else if (((int8_t)(date.month)) == 12 && ((int8_t)(date.day)) == 24)
            specialDate = 3;
        else if (((int8_t)(date.month)) == 12 && ((int8_t)(date.day)) == 25)
            specialDate = 4;
        else if (((int8_t)(date.month)) == 12 && ((int8_t)(date.day)) == 31)
            specialDate = 5;

        if (specialDate) {
            g_cdttHasDate = 1;
            --specialDate;
        }
#else
        else if (((int8_t)(date.month)) == 12 && ((int8_t)(date.day)) == 24)
            specialDate = 2;
        else if (((int8_t)(date.month)) == 12 && ((int8_t)(date.day)) == 25)
            specialDate = 3;
        else if (((int8_t)(date.month)) == 12 && ((int8_t)(date.day)) == 31)
            specialDate = 4;
#endif
    }
    hours = ((int8_t)(date.hours));
    if (hours < 12) {
        g_cdttAmPm = CDTT_JAPANESE ? 13 : 18;
    } else {
        g_cdttAmPm = CDTT_JAPANESE ? 12 : 17;
        if (hours != 12)
            hours -= 12;
    }
    g_cdttHourTens = hours / 10;
    g_cdttHourOnes = hours % 10;
    g_cdttMinuteTens = ((int8_t)(date.minutes)) / 10;
    g_cdttMinuteOnes = ((int8_t)(date.minutes)) % 10;
    g_cdttWeekday = ((int8_t)(date.dayOfWeek));
    {
    char areaName[5];
    *((int32_t *)(idName)) = area ? area : ((int32_t)(g_areaId));
    areaName[0] = idName[0];
    areaName[1] = idName[1];
    areaName[2] = idName[2];
    areaName[3] = idName[3];
    areaName[4] = 0;

#if CDTT_JAPANESE
    g_cdttHasHeader = 0;
    g_cdttLoadType = 0;
#endif
    if (g_sceneId != 0 && g_cdttMode != ENUM_VALUE(CDTTMode, SpecialDate)) {
#if CDTT_JAPANESE
        if (g_sceneId == 80) {
            g_cdttLoadType = 2;
            entries = kDebugMapIdList;
        } else {
            entries = kMapIdList;
        }
#else
        entries = g_sceneId == 80 ? kDebugMapIdList : kMapIdList;
#endif
        index = 0;
        for (;;) {
            if (!SIMM_CompareNames("9999", entries[index].area))
                break;
            if (!SIMM_CompareNames(areaName, entries[index].area)) {
#if CDTT_JAPANESE
                g_cdttHasHeader = 1;
#else
                found = 1;
#endif
                break;
            }
            ++index;
        }
    }
    if (g_cdttIntroDateTimeSet) {
#if CDTT_JAPANESE
        entries = kMapIdList;
        g_cdttHasHeader = 1;
#else
        found = 1;
#endif
        index = 84;
    }
    g_cdttIntroDateTimeSet = 0;
    luminance = SCRL_GetLuminanceEnabled();
    SCRL_SetLuminanceEnabled(0);
    if (!SIMM_CompareNames("JOMO", areaName)) {
        if (g_entryPoint == 3 || g_entryPoint == 4) {
            if (g_cdttMode == ENUM_VALUE(CDTTMode, TitleOrIntroDateSetup) || g_cdttMode == ENUM_VALUE(CDTTMode, GameplayDateSetup) || g_cdttPresentation)
                index = 77;
            else
                index = 54;
        } else if (g_entryPoint == 1) {
            index = 77;
        }
    }
    g_cdttPresentation = 0;
    if (!SIMM_CompareNames("JD00", areaName) && g_entryPoint == 20)
        index = 70;
#if CDTT_JAPANESE

    if (g_cdttLoadType == 2) {
        const char *filename;
        uint32_t size;
        void *data;
        g_cdttHasHeader = 0;
        filename = GetLanguage() == 1 ? "TNLOAD02.SPR" : "TNLOAD00.SPR";
        size = shenOpenFile("sprite", filename);
        data = HLib_AllocHeapMemBlock(size, TASK_LDTD);
        shenLoadFile("sprite", filename, data, size);
        g_cdttLoadNumCount = LoadSpriteTextureListSized(data, size, g_cdttLoadNumSurfaces);
        goto restoreLuminance;
    }
    if (g_cdttHasHeader) {
#else
    if (found) {
#endif
        void *const data = LoadGzippedSpriteIntoHeapMem("sprite", entries[index].filename, TASK_LDAR);
        LoadSpriteTextureList(data, &g_cdttHeaderSurface);
        HLib_FreeTaskDataDefault(((TaskData *)(data)));
        g_cdttHeaderHeight = entries[index].height;
    }
#if CDTT_JAPANESE
    if (g_cdttHasDate) {
        void *const data = LoadGzippedSpriteIntoHeapMem("sprite", kCdttSpecialDateArchives[specialDate], TASK_LDGJ);
#else
    if (specialDate) {
        void *const data = LoadGzippedSpriteIntoHeapMem("sprite", kCdttSpecialDateArchives[specialDate - 1], TASK_LDGJ);
#endif
        LoadSpriteTextureList(data, &g_cdttSpecialDateSurface);
        HLib_FreeTaskDataDefault(((TaskData *)(data)));
#if CDTT_JAPANESE
        g_cdttSpecialDateHeight = (int16_t)kCdttSpecialHeights[specialDate];
#else
        g_cdttSpecialDateHeight = 512;
#endif
    }
    {
        void *const data = LoadGzippedSpriteIntoHeapMem("sprite", "LOADNUM.GZ", TASK_LDTD);
        g_cdttLoadNumCount = LoadSpriteTextureList(data, (&g_cdttLoadNumSurfaces[0]));
        HLib_FreeTaskDataDefault(((TaskData *)(data)));
    }
#if CDTT_JAPANESE
restoreLuminance:
#endif
    SCRL_SetLuminanceEnabled(luminance);
}
}

typedef void (*CdttAspectFn)(OriginalStrip *, int32_t, int32_t, int32_t, int32_t, int32_t);

void CDTT_DrawLoadScreen(void *unused) {
    OriginalStrip strip;
#if CDTT_RETAIL
    const int16_t *alpha;
#if !CDTT_JAPANESE
    if (!g_framePresentationPermission)
        return;
#endif

    (&strip)->flags = 0;
    (&strip)->corner0 = 0xffffffff;
    (&strip)->vertexCount = 0;
    (&strip)->normalizedY1 = (&strip)->normalizedX2 = 0.0f;
    (&strip)->normalizedY2 = (&strip)->normalizedX3 = 1.0f;
    (&strip)->normalizedY3 = 0.0f;
    alpha = &g_cdttAlpha;
    (&strip)->corner0 = ((uint32_t)*alpha << 24) | 0x00ffffff;
#else
    if (!g_framePresentationPermission)
        return;

    (&strip)->flags = 0;
    (&strip)->corner0 = 0xffffffff;
    (&strip)->vertexCount = 0;
    (&strip)->normalizedY1 = 0.0f;
    (&strip)->normalizedX2 = 0.0f;
    (&strip)->normalizedY2 = 1.0f;
    (&strip)->normalizedX3 = 1.0f;
    (&strip)->normalizedY3 = 0.0f;
    strip.corner0 = (((uint32_t)(g_cdttAlpha)) << 24) | 0x00ffffff;
#endif
    (&strip)->flags |= 0x400;
    if (g_cdttMode == ENUM_VALUE(CDTTMode, SkipLoadScreenRender) || g_cdttMode == ENUM_VALUE(CDTTMode, SkipLoadScreenRenderAlt)) {
        if (g_cdttMode == ENUM_VALUE(CDTTMode, SkipLoadScreenRenderAlt))
#if CDTT_RETAIL
            (&strip)->corner0 = ((uint32_t)*alpha << 24);
#else
            strip.corner0 = ((uint32_t)(g_cdttAlpha)) << 24;
#endif
        ((CdttAspectFn)(AdjustAspectRatioMatrix))(&strip, 5, 320, 240, 640, 480);
        DrawOriginalStrip(&strip, 11.0f);
    } else if (g_cdttMode == ENUM_VALUE(CDTTMode, LoadingIndicator)) {
#if CDTT_RETAIL
        DrawLoadingGraphics((uint32_t)*alpha << 24);
#else
        DrawLoadingGraphics(((uint32_t)(g_cdttAlpha)) << 24);
#endif
    } else {
#if CDTT_JAPANESE
        if (g_cdttHasHeader) {
            PlaceScreenQuad(&strip, 5, 536, 228, g_cdttHeaderHeight, g_cdttHeaderHeight);
            SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttHeaderSurface, 6.0f);
        }
        if (g_cdttHasDate) {
            PlaceScreenQuad(&strip, 5, 320, 188, g_cdttSpecialDateHeight, g_cdttSpecialDateHeight);
            SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttSpecialDateSurface, 6.0f);
        }
#else
        if (g_cdttHeaderSurface != -1) {
            ((CdttAspectFn)(AdjustAspectRatioMatrix))(&strip, 5, 320, 160, g_cdttHeaderHeight, g_cdttHeaderHeight);
            SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttHeaderSurface, 6.0f);
        }
        if (g_cdttSpecialDateSurface != -1) {
            ((CdttAspectFn)(AdjustAspectRatioMatrix))(&strip, 5, 320, 160, g_cdttSpecialDateHeight, g_cdttSpecialDateHeight);
            SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttSpecialDateSurface, 6.0f);
        }
#endif
        if (g_sceneId != 80) {
#if CDTT_JAPANESE
            int16_t x = 88;
            int16_t y = 208;
            int32_t *surfaces = g_cdttLoadNumSurfaces;
            int8_t digit;

            if (g_cdttMode == ENUM_VALUE(CDTTMode, SpecialDate)) {
                x = 176;
                if (g_cdttHasDate)
                    y = 128;
                else
                    y = 160;
            } else if ((int8_t)g_cdttMode >= 3) {

                PlaceScreenQuad(&strip, 5, 40, 208, 32, 32);
                SetRenderFlags_UnmapAndDraw_0(&strip, surfaces[g_cdttYearTens], 9.0f);
                PlaceScreenQuad(&strip, 5, 72, 208, 32, 32);
                SetRenderFlags_UnmapAndDraw_0(&strip, surfaces[g_cdttYearOnes], 9.0f);
                PlaceScreenQuad(&strip, 5, 116, 208, 64, 64);
                SetRenderFlags_UnmapAndDraw_0(&strip, surfaces[18], 7.0f);
                x = 160;
            }

            PlaceScreenQuad(&strip, 5, x, y, 32, 32);
            digit = g_cdttMonthTens;
            if (digit != 0)
                SetRenderFlags_UnmapAndDraw_0(&strip, surfaces[digit], 9.0f);
            x += 32;
            PlaceScreenQuad(&strip, 5, x, y, 32, 32);
            SetRenderFlags_UnmapAndDraw_0(&strip, surfaces[g_cdttMonthOnes], 9.0f);
            x += 44.0f;
            PlaceScreenQuad(&strip, 5, x, y, 64, 64);
            SetRenderFlags_UnmapAndDraw_0(&strip, surfaces[21], 9.0f);
            x += 44.0f;
            PlaceScreenQuad(&strip, 5, x, y, 32, 32);
            digit = g_cdttDayTens;
            if (digit != 0)
                SetRenderFlags_UnmapAndDraw_0(&strip, surfaces[digit], 9.0f);
            x += 32;
            PlaceScreenQuad(&strip, 5, x, y, 32, 32);
            SetRenderFlags_UnmapAndDraw_0(&strip, surfaces[g_cdttDayOnes], 9.0f);
            x += 44.0f;
            PlaceScreenQuad(&strip, 5, x, y, 64, 64);
            SetRenderFlags_UnmapAndDraw_0(&strip, surfaces[19], 9.0f);
            x += 68.0f;
            PlaceScreenQuad(&strip, 5, x, y, 128, 128);
            SetRenderFlags_UnmapAndDraw_0(&strip, surfaces[22], 9.0f);
            PlaceScreenQuad(&strip, 5, x, y, 64, 64);
            SetRenderFlags_UnmapAndDraw_0(&strip, surfaces[kCdttWeekdayTextures[g_cdttWeekday]], 9.0f);

            x = 108;
            y = 272;
            if (g_cdttMode == ENUM_VALUE(CDTTMode, SpecialDate)) {
                x = 192;
                if (g_cdttHasDate)
                    y = 272;
                else
                    y = 240;
            }
            PlaceScreenQuad(&strip, 5, x, y, 128, 128);
            SetRenderFlags_UnmapAndDraw_0(&strip, surfaces[g_cdttAmPm], 7.0f);
            x += 72.0f;
            PlaceScreenQuad(&strip, 5, x, y, 32, 32);
            if (g_cdttHourTens)
                SetRenderFlags_UnmapAndDraw_0(&strip, surfaces[g_cdttHourTens], 8.0f);
            x += 32;
            PlaceScreenQuad(&strip, 5, x, y, 32, 32);
            SetRenderFlags_UnmapAndDraw_0(&strip, surfaces[g_cdttHourOnes], 9.0f);
            x += 48.0f;
            PlaceScreenQuad(&strip, 5, x, y, 64, 64);
            SetRenderFlags_UnmapAndDraw_0(&strip, surfaces[14], 7.0f);
            x += 48.0f;
            PlaceScreenQuad(&strip, 5, x, y, 32, 32);
            SetRenderFlags_UnmapAndDraw_0(&strip, surfaces[g_cdttMinuteTens], 8.0f);
            x += 32;
            PlaceScreenQuad(&strip, 5, x, y, 32, 32);
            SetRenderFlags_UnmapAndDraw_0(&strip, surfaces[g_cdttMinuteOnes], 9.0f);
            x += 48.0f;
            PlaceScreenQuad(&strip, 5, x, y, 64, 64);
            SetRenderFlags_UnmapAndDraw_0(&strip, surfaces[11], 7.0f);
#else
#if CDTT_RETAIL
            const uint8_t *month;
            int8_t day;
            int8_t hour;
            int16_t timeX;
#else
            register uint8_t monthTexture;
            register int16_t timeX;
#endif
            ((CdttAspectFn)(AdjustAspectRatioMatrix))(&strip, 5, 144, 344, 128, 128);
#if CDTT_RETAIL

            month = &kCdttMonthTextures[1] + (g_cdttMonthOnes - 1);
            SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttLoadNumSurfaces[g_cdttMonthTens ? *month : month[2]], 9.0f);
#else
            monthTexture = g_cdttMonthTens ? kCdttMonthTextures[g_cdttMonthOnes] : kCdttMonthTextures[g_cdttMonthOnes + 2];
            SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttLoadNumSurfaces[monthTexture], 9.0f);
#endif
            ((CdttAspectFn)(AdjustAspectRatioMatrix))(&strip, 5, 202, 352, 16, 16);
            SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttLoadNumSurfaces[14], 9.0f);
            ((CdttAspectFn)(AdjustAspectRatioMatrix))(&strip, 5, 230, 344, 32, 32);
#if CDTT_RETAIL
            day = g_cdttDayTens;
            if (day)
                SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttLoadNumSurfaces[day], 9.0f);
#else
            if (g_cdttDayTens)
                SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttLoadNumSurfaces[g_cdttDayTens], 9.0f);
#endif
            ((CdttAspectFn)(AdjustAspectRatioMatrix))(&strip, 5, 258, 344, 32, 32);
            SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttLoadNumSurfaces[g_cdttDayOnes], 9.0f);
            ((CdttAspectFn)(AdjustAspectRatioMatrix))(&strip, 5, 288, 352, 16, 16);
            SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttLoadNumSurfaces[12], 9.0f);
            ((CdttAspectFn)(AdjustAspectRatioMatrix))(&strip, 5, 316, 344, 32, 32);
            SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttLoadNumSurfaces[1], 9.0f);
            ((CdttAspectFn)(AdjustAspectRatioMatrix))(&strip, 5, 344, 344, 32, 32);
            SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttLoadNumSurfaces[9], 9.0f);
            ((CdttAspectFn)(AdjustAspectRatioMatrix))(&strip, 5, 372, 344, 32, 32);
            SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttLoadNumSurfaces[g_cdttYearTens], 9.0f);
            ((CdttAspectFn)(AdjustAspectRatioMatrix))(&strip, 5, 400, 344, 32, 32);
            SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttLoadNumSurfaces[g_cdttYearOnes], 9.0f);
            ((CdttAspectFn)(AdjustAspectRatioMatrix))(&strip, 5, 476, 344, 128, 128);
            SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttLoadNumSurfaces[28], 9.0f);
            ((CdttAspectFn)(AdjustAspectRatioMatrix))(&strip, 5, 476, 344, 128, 128);
            SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttLoadNumSurfaces[kCdttWeekdayTextures[g_cdttWeekday]], 9.0f);
#if CDTT_RETAIL
            hour = g_cdttHourTens;
            timeX = 232;
            if (!hour)
                timeX = 220;
            if (hour) {
#else
            timeX = g_cdttHourTens ? 232 : 220;
            if (g_cdttHourTens) {
#endif
                ((CdttAspectFn)(AdjustAspectRatioMatrix))(&strip, 5, timeX, 296, 32, 32);
                SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttLoadNumSurfaces[g_cdttHourTens], 8.0f);
            }
#if CDTT_RETAIL
#define CDTT_PLACE_TIME_QUAD(step, offset, y, size) \
    do { \
        timeX += (step); \
        ((CdttAspectFn)(AdjustAspectRatioMatrix))(&strip, 5, timeX, (y), (size), (size)); \
    } while (0)
#else
#define CDTT_PLACE_TIME_QUAD(step, offset, y, size) \
    ((CdttAspectFn)(AdjustAspectRatioMatrix))(&strip, 5, timeX + (offset), (y), (size), (size))
#endif
            CDTT_PLACE_TIME_QUAD(32, 32, 296, 32);
            SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttLoadNumSurfaces[g_cdttHourOnes], 9.0f);
            CDTT_PLACE_TIME_QUAD(26, 58, 296, 32);
            SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttLoadNumSurfaces[11], 7.0f);
            CDTT_PLACE_TIME_QUAD(26, 84, 296, 32);
            SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttLoadNumSurfaces[g_cdttMinuteTens], 8.0f);
            CDTT_PLACE_TIME_QUAD(28, 112, 296, 32);
            SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttLoadNumSurfaces[g_cdttMinuteOnes], 9.0f);
            CDTT_PLACE_TIME_QUAD(48, 160, 300, 64);
            SetRenderFlags_UnmapAndDraw_0(&strip, g_cdttLoadNumSurfaces[g_cdttAmPm], 7.0f);
#undef CDTT_PLACE_TIME_QUAD
#endif
            if (g_cdttMode != ENUM_VALUE(CDTTMode, SpecialDate) && !g_cdttExplicitLoadScreen)
#if CDTT_RETAIL
                DrawLoadingGraphics((uint32_t)*alpha << 24);
#else
                DrawLoadingGraphics(((uint32_t)(g_cdttAlpha)) << 24);
#endif
        }
    }
}

void CDTT_Init(int32_t mode, int32_t area) {
    if (!g_cdttTask) {
        CDTT_PrepareLoadScreen(area);
        g_cdttTask = HLib_EnqueueTaskWithoutParameter(CDTT_Callback, 4, 0);
        g_cdttExplicitLoadScreen = 1;
    }
}

void CDTT_Callback(TaskData *unused) {
    if (!(g_pauseActiveState & (PAUSE_STATE_PAUSED | PAUSE_STATE_AUDIO_PAUSED))) {
        g_cdttAlpha = ((int16_t)(g_cdttAlpha + 8));
        if (g_cdttAlpha > 255)
            g_cdttAlpha = 255;
    }
    SubmitRenderCallback(CDTT_DrawLoadScreen, nullptr);
}

void CDTT_FreeCallback(TaskData *unused) {
    int32_t index;
    if (!(g_pauseActiveState & (PAUSE_STATE_PAUSED | PAUSE_STATE_AUDIO_PAUSED)))
        g_cdttAlpha = ((int16_t)(g_cdttAlpha - 8));
    if (g_cdttAlpha >= 0) {
        SubmitRenderCallback(CDTT_DrawLoadScreen, nullptr);
        return;
    }
    if (g_cdttHeaderSurface != -1)
        ReleaseSpriteTexture(g_cdttHeaderSurface);
    g_cdttHeaderSurface = -1;
    if (g_cdttSpecialDateSurface != -1)
        ReleaseSpriteTexture(g_cdttSpecialDateSurface);
    g_cdttSpecialDateSurface = -1;
    for (index = 0; index < g_cdttLoadNumCount; ++index) {
        if (g_cdttLoadNumSurfaces[index] != -1)
            ReleaseSpriteTexture(g_cdttLoadNumSurfaces[index]);
        g_cdttLoadNumSurfaces[index] = -1;
    }
    g_cdttLoadNumCount = 0;
    g_cdttMode = ENUM_VALUE(CDTTMode, None);
    HLib_DestroyTask(g_cdttTask);
    g_cdttTask = nullptr;
}

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
#if !CDTT_JAPANESE
const uint8_t kCdttWeekdayTextures[7] = {24, 21, 26, 27, 25, 16, 23};
const uint8_t kCdttMonthTextures[7] = {23, 22, 13, 19, 15, 20, 10};
#endif
#endif
