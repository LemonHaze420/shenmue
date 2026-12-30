#include "s2/navi_map_data_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2
static const NativeNaviFloorImage nativeNaviFloorImages0[4] = {
    {23, 48, 32, 0, 0x3fc0ULL}, {10, 33, 16, 1, 0x3800ULL}, {10, 26, 8, 2, 0xfc000ULL}, {10, 36, 8, 2, 0x3c0ULL}};
static const NativeNaviFloorImage nativeNaviFloorImages1[1] = {{-17, 12, 16, 0, 0x400ULL}};
static const NativeNaviFloorImage nativeNaviFloorImages2[1] = {{-10, -60, 16, 0, 0x9000ULL}};
static const NativeNaviFloorImage nativeNaviFloorImages3[1] = {{-43, 50, 16, 0, 0x9000ULL}};
static const NativeNaviFloorImage nativeNaviFloorImages4[1] = {{-65, -18, 16, 0, 0xff800ULL}};
static const NativeNaviFloorImage nativeNaviFloorImages5[5] = {
    {31, -25, 64, 0, 0xfffffffff0000000ULL},
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    {-12, -5, 8, 1, 0xfff4fffULL},
    {-12, -5, 8, 2, 0xb000ULL},
#else
    {-12, -5, 8, 1, 0xcff4fffULL},
    {-12, -5, 8, 2, 0x300b000ULL},
#endif
    {11, 12, 32, 3, 0xf87ffffULL},
    {11, 12, 32, 4, 0x780000ULL},
};
const NativeNaviFloorDefinition nativeNaviFloorDefinitions[6] = {{"NVPTQA.SPR", 4, nativeNaviFloorImages0, 0xfffffffffffffc00ULL},
    {"NVPTQB.SPR", 1, nativeNaviFloorImages1, 0xffffffff0fffffffULL}, {"NVPTQC.SPR", 1, nativeNaviFloorImages2, 0xffffffffffffffffULL},
    {"NVPTQD.SPR", 1, nativeNaviFloorImages3, 0xffffffffffffffffULL}, {"NVPTQE.SPR", 1, nativeNaviFloorImages4, 0xffffffffffffffffULL},
    {"NVPTQF.SPR", 5, nativeNaviFloorImages5, 0x00fffffffULL}};

#if SHENMUE_S2_GCC295
#define NAVI_MAP_DATA __attribute__((section(".rodata")))
#else
#define NAVI_MAP_DATA
#endif

const NativeNaviMapConfig nativeNaviMapConfigs[32] NAVI_MAP_DATA = {
    {6012, -1, 2.5f, 248.0f, 350.0f, "AR00"},
    {6006, -1, 2.0f, 160.0f, 110.0f, "WE00"},
    {6007, -1, 1.5f, 180.0f, 175.0f, "WR00"},
    {6008, -1, 1.5f, 105.0f, 267.0f, "WK00"},
    {6010, -1, 1.5f, 262.0f, 198.0f, "WN00"},
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    {6011, -1, 1.5f, 315.0f, 250.0f, "WB00"},
#else
    {6027, -1, 1.5f, 315.0f, 250.0f, "WB00"},
#endif
    {6011, -1, 1.5f, 65.0f, 155.0f, "WS00"},
    {6009, -1, 1.5f, 220.0f, 280.0f, "WT00"},
    {6014, -1, 2.0f, 223.0f, 531.0f, "AB00"},
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    {6003, 2, 0.5f, 170.1f, 150.3f, "QC00"},
    {6004, 3, 0.5f, 187.2f, 91.8f, "QD00"},
    {6005, 4, 0.69f, 265.5f, 86.4f, "QE00"},
    {6023, 5, 0.69f, 229.0f, 147.6f, "QF00"},
#else
    {6003, 2, 0.53f, 170.1f, 150.3f, "QC00"},
    {6004, 3, 0.53f, 187.2f, 91.8f, "QD00"},
    {6005, 4, 0.7f, 264.6f, 86.4f, "QE00"},
    {6023, 5, 0.7f, 228.6f, 147.6f, "QF00"},
#endif
    {6001, 0, 1.0f, 247.5f, 183.6f, "QA00"},
    {6000, -1, 2.0f, 222.3f, 146.7f, "Q100"},
    {-1, -1, 8.0f, -512.0f, -512.0f, 0},
    {-1, -1, 2.0f, 61.7775f, 107.275f, 0},
    {6015, -1, 2.0f, 226.0f, 245.0f, "AK00"},
    {6013, -1, 2.0f, 310.0f, 452.0f, "AS00"},
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    {6020, -1, 1.875f, 198.5f, 172.0f, "QH00"},
#else
    {6020, -1, 1.875f, 189.5f, 168.5f, "QH00"},
#endif
    {6019, -1, 1.25f, 129.0f, 165.5f, "QR00"},
    {6021, -1, 1.25f, 262.5f, 179.0f, "QT00"},
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    {6022, -1, 1.875f, 288.0f, 107.0f, "QY00"},
#else
    {6022, -1, 1.875f, 294.0f, 102.0f, "QY00"},
#endif
    {6001, 0, 1.0f, 247.5f, 183.6f, "QA99"},
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    {6003, 2, 0.5f, 170.1f, 150.3f, "QC99"},
    {6004, 3, 0.5f, 187.2f, 91.8f, "QD99"},
    {6005, 4, 0.69f, 265.5f, 86.4f, "QE99"},
    {6023, 5, 0.69f, 229.0f, 147.6f, "QF99"},
#else
    {6003, 2, 0.53f, 170.1f, 150.3f, "QC99"},
    {6004, 3, 0.53f, 187.2f, 91.8f, "QD99"},
    {6005, 4, 0.7f, 264.6f, 86.4f, "QE99"},
    {6023, 5, 0.7f, 228.6f, 147.6f, "QF99"},
#endif
    {6023, -1, 0.69f, 229.0f, 147.6f, "QF40"},
    {6001, -1, 1.0f, 247.0f, 183.0f, "QA11"},
    {6002, 1, 0.25f, 205.0f, 193.0f, "QB00"},
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    {6003, -1, 0.5f, 170.1f, 150.3f, "QC00"},
#else
    {6003, -1, 0.53f, 170.1f, 150.3f, "QC00"},
#endif
};

const char naviBackgroundSprite[] NAVI_MAP_DATA = "NVBACK.SPR";
const char naviMapSuffix[] NAVI_MAP_DATA = "NAV.SPR";
const char naviSpriteDirectory[] NAVI_MAP_DATA = "sprite";

#undef NAVI_MAP_DATA

#if defined(SHENMUE_TARGET_S2_DC_US) || defined(SHENMUE_TARGET_S2_DC_EU)
#define NAVI_LABEL(english, japanese, reading) english, 0
#else
#define NAVI_LABEL(english, japanese, reading) japanese, reading
#endif

static const NativeNaviFolderEntry nativeNaviFolder0[] = {
    {6012, 128, {0.0f, -11.0f},
        NAVI_LABEL("Worker's Pier", "労湾碼頭", "ロウワンフトウ"), 1, 0},
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    {6013, 128, {44.0f, 26.0f},
        NAVI_LABEL("Queen's St.", "Ｑ.Ｓｔ.", "クーンズストリート"), 1, 0},
    {6015, 128, {2.0f, -76.0f},
        NAVI_LABEL("Fortune's Pier", "開運埠頭", "カイウンフトウ"), 1, 0},
#else
    {6013, 128, {44.0f, 26.0f},
        NAVI_LABEL("Queen's St.", "Ｑ.Ｓｔ.", "クイーンズストリート"), 1, 0},
    {6015, 128, {2.0f, -76.0f},
        NAVI_LABEL("Fortune's Pier", "開運碼頭", "カイウンフトウ"), 1, 0},
#endif
    {6014, 128, {1.0f, 65.0f},
        NAVI_LABEL("B.H.W.", "Ｂ．Ｈ．Ｗ", "ビバリーヒルズワーフ"), 1, 0},
    {6026, 256, {0.0f, 0.0f}, NAVI_LABEL("Wong", "ウォン", 0), 4, 0},
    {6025, 256, {0.0f, 0.0f}, NAVI_LABEL("Ren", "レン", 0), 4, 0},
    {-1000, 256, {0.0f, 0.0f}, 0, 0, 2, 0},
};

static const NativeNaviFolderEntry nativeNaviFolder1[] = {
    {6011, 128, {-84.0f, -28.0f},
        NAVI_LABEL("Green Market Qr.", "菜珍街", "サイチンガイ"), 1, 0},
    {6008, 128, {-57.0f, 47.0f},
        NAVI_LABEL("South Carmain Qr.", "紅南街", "コウナンガイ"), 1, 0},
    {6009, 128, {20.0f, 55.0f}, NAVI_LABEL("Wise Men's Qr.", "太老街", "タイロウガイ"), 1, 0},
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    {6011, 128, {84.0f, 36.0f}, NAVI_LABEL("Scarlet Hills", "紅華台", "コウカダイ"), 1, 0},
#else
    {6027, 128, {84.0f, 36.0f}, NAVI_LABEL("Scarlet Hills", "紅華台", "コウカダイ"), 1, 0},
#endif
    {6010, 128, {48.0f, 1.0f}, NAVI_LABEL("Lucky Charm Qr.", "福仙街", "フクセンガイ"), 1, 0},
    {6006, 256, {-21.0f, -50.0f}, NAVI_LABEL("Golden Qr.", "詠黄街", "エイコウガイ"), 1, 0},
    {6007, 128, {-7.0f, -15.0f},
        NAVI_LABEL("White Dynasty Qr.", "白秦街", "ハクシンガイ"), 1, 0},
    {6018, 256, {0.0f, 0.0f}, NAVI_LABEL("Xiuying", "大元楼", "タイゲンロウ"), 4, 0},
};

static const NativeNaviFolderEntry nativeNaviFolder2[] = {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    {6020, 256, {-34.0f, 27.0f}, "白千街", "ハクセンガイ", 1, 0},
    {6019, 128, {-89.0f, 21.0f}, "龍影街", "リュウエイガイ", 1, 0},
    {6021, 128, {17.0f, 32.0f}, "点心街", "テンシンガイ", 1, 0},
    {6022, 256, {37.0f, -25.0f}, "屋台街", "ヤタイガイ", 1, 0},
    {6017, 256, {0.0f, 0.0f}, "白千楼", "ハクセンロウ", 4, 0},
#else
    {6019, 128, {-89.0f, 21.0f},
        NAVI_LABEL("Dragon St.", "龍影街", "リュウエイガイ"), 1, 0},
    {6020, 256, {-34.0f, 27.0f},
        NAVI_LABEL("Thousand White Qr.", "白千街", "ハクセンガイ"), 1, 0},
    {6022, 256, {37.0f, -25.0f}, NAVI_LABEL("Stand Qr.", "屋台街", "ヤタイガイ"), 1, 0},
    {6021, 128, {17.0f, 32.0f}, NAVI_LABEL("Dimsum Qr.", "点心街", "テンシンガイ"), 1, 0},
    {6001, 256, {37.0f, -25.0f}, NAVI_LABEL("A Bldg.", "Ａビル", "エー"), 4, 0},
    {6002, 256, {37.0f, -25.0f}, NAVI_LABEL("B Bldg.", "Ｂビル", "ビー"), 4, 0},
    {6003, 256, {37.0f, -25.0f}, NAVI_LABEL("C Bldg.", "Ｃビル", "シー"), 4, 0},
    {6004, 256, {37.0f, -25.0f}, NAVI_LABEL("D Bldg.", "Ｄビル", "ディー"), 4, 0},
    {6005, 256, {37.0f, -25.0f}, NAVI_LABEL("E Bldg.", "Ｅビル", "イー"), 4, 0},
    {6023, 256, {37.0f, -25.0f}, NAVI_LABEL("F Bldg.", "Ｆビル", "エフ"), 4, 0},
    {6017, 256, {0.0f, 0.0f}, NAVI_LABEL("Scout", "白千楼", "ハクセンロウ"), 4, 0},
#endif
};

const int nativeNaviFolderCounts[3] = {
    sizeof(nativeNaviFolder0) / sizeof(nativeNaviFolder0[0]),
    sizeof(nativeNaviFolder1) / sizeof(nativeNaviFolder1[0]),
    sizeof(nativeNaviFolder2) / sizeof(nativeNaviFolder2[0]),
};

const NativeNaviFolderPage nativeNaviFolderPages[3] = {
    {0x30303041U, 2.02f, 0.67f, nativeNaviFolder0, 223.0f, 400.0f, "A000_G.SPR",
        NAVI_LABEL("Aberdeen", "香港仔", "アバディーン")},
    {0x30303057U, 1.5f, 0.67f, nativeNaviFolder1, 188.0f, 196.0f, "W000_G.SPR",
        NAVI_LABEL("Wan Chai", "湾仔", "ワンチャイ")},
    {0x30303051U, 1.25f, 0.67f, nativeNaviFolder2, 240.0f, 140.0f, "Q000_G.SPR",
        NAVI_LABEL("Kowloon", "九龍城", "クーロンジョウ")},
};

#undef NAVI_LABEL
#endif
