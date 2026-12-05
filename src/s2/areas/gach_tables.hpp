#pragma once
#include "s2/areas/area_gach.hpp"
#if !defined(SHENMUE_EVENT_OVERLAY)
namespace shenmue::s2 {
#define GACH_PRIZE(index, name, pcname, value, file) {.object = pcname, .item = value, .archive = file},
#define GACH_EMPTY_PRIZE(index, name, pcname, value, gamejam_file) {.object = pcname, .item = value, .archive = ""},
inline constexpr GachCatalogEntry gachCatalog[279]{
#include "s2/areas/gach_catalog.inc"
};
#undef GACH_EMPTY_PRIZE
#undef GACH_PRIZE
#else
static Vector3 originalPartPosition[2];
static Vector3i originalPartRotation[2];
static shen_name machineCharacter;
static unsigned char capsuleColour;
static unsigned short motionStartFrame;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
static GachHandRecord handRecord;
static GachHandRecord *handRecords;
#endif

shen_name gachCapsules[4] = {SHEN_NAME4('C', 'A', 'P', 'R'), SHEN_NAME4('C', 'A', 'P', 'G'), SHEN_NAME4('C', 'A', 'P', 'B'), SHEN_NAME4('C', 'A', 'P', 'Y')};
shen_name gachColours[4] = {SHEN_NAME4('C', 'D', 'R', 'D'), SHEN_NAME4('C', 'D', 'G', 'R'), SHEN_NAME4('C', 'D', 'B', 'L'), SHEN_NAME4('C', 'D', 'Y', 'E')};
int coinTurnFrames = 0;
int secondTurnFrames = 0;
int capsuleFallFrames = 0;
int shellFallFrames = 0;
float shellFallStep = 0.003000000026077032f;
int colourFallFrames = 0;
float colourFallStep = 0.003000000026077032f;
int rightHandFrames = 0;
int leftHandFrames = 0;
float fadeInFrames = 0.0f;
float fadeOutFrames = 0.0f;
float prizeRandom = 0.0f;
float prizeRarityCounts[6] = {0, 0, 0, 0, 0, 0};
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
#define GACH_TIER(name) GachPrizeIndexType name[]
#else
#define GACH_TIER(name) inline constexpr std::uint16_t name[]
#endif
GACH_TIER(gachPrizeTier0) = {0};
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
GACH_TIER(gachPrizeTier1) = {21, 22, 0};
#else
GACH_TIER(gachPrizeTier1) = {21, 22, 114, 0};
#endif
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
GACH_TIER(gachPrizeTier2) = {47, 48, 68, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 105, 104, 0};
#else
GACH_TIER(gachPrizeTier2) = {47, 48, 67, 68, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 104, 105, 0};
#endif
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
GACH_TIER(gachPrizeTier3) = {101, 0};
#else
GACH_TIER(gachPrizeTier3) = {101, 102, 103, 69, 70, 71, 163, 164, 165, 166, 167, 168, 0};
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
GachPrizeIndexType gachEmptyTier4[] = {0};
#endif
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
GACH_TIER(gachPrizeTier4) = {141, 142, 143, 144, 0};
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
const GachPrizeIndexType *gachSetTiers0[6] = {gachPrizeTier0, gachPrizeTier1, gachPrizeTier2, gachPrizeTier3, gachEmptyTier4, 0};
#else
const GachPrizeIndexType *gachSetTiers0[6] = {gachPrizeTier0, gachPrizeTier1, gachPrizeTier2, gachPrizeTier3, gachPrizeTier4, 0};
#endif
#endif
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
GACH_TIER(gachPrizeTier5) = {134, 0};
#else
GACH_TIER(gachPrizeTier5) = {125, 134, 0};
#endif
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
GACH_TIER(gachPrizeTier6) = {119, 122, 140, 137, 0};
#else
GACH_TIER(gachPrizeTier6) = {119, 120, 121, 122, 133, 135, 136, 137, 138, 139, 140, 0};
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
const GachPrizeIndexType *gachSetTiers1[6] = {gachPrizeTier0, gachPrizeTier5, gachPrizeTier6, gachPrizeTier3, gachEmptyTier4, 0};
#endif
GACH_TIER(gachPrizeTier7) = {61, 66, 0};
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
GACH_TIER(gachPrizeTier8) = {62, 63, 64, 65, 107, 108, 124, 0};
#else
GACH_TIER(gachPrizeTier8) = {62, 63, 64, 65, 107, 108, 109, 110, 111, 112, 113, 115, 116, 117, 118, 124, 0};
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
const GachPrizeIndexType *gachSetTiers2[6] = {gachPrizeTier0, gachPrizeTier7, gachPrizeTier8, gachPrizeTier3, gachEmptyTier4, 0};
#endif
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
GACH_TIER(gachPrizeTier9) = {45, 46, 0};
#else
GACH_TIER(gachPrizeTier9) = {45, 46, 245, 0};
#endif
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
GACH_TIER(gachPrizeTier10) = {25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 39, 40, 41, 42, 43, 44, 0};
#else
GACH_TIER(gachPrizeTier10) = {25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 0};
#endif
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
GACH_TIER(gachPrizeTier4) = {141, 142, 143, 144, 0};
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
const GachPrizeIndexType *gachSetTiers3[6] = {gachPrizeTier0, gachPrizeTier9, gachPrizeTier10, gachPrizeTier3, gachPrizeTier4, 0};
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
const GachPrizeIndexType *gachSetTiers4[6] = {gachPrizeTier0, gachPrizeTier1, gachPrizeTier2, gachPrizeTier3, gachPrizeTier4, 0};
#endif
GACH_TIER(gachPrizeTier11) = {17, 18, 19, 0};
GACH_TIER(gachPrizeTier12) = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 0};
#if defined(SHENMUE_EVENT_OVERLAY)
const GachPrizeIndexType *gachSetTiers5[6] = {gachPrizeTier0, gachPrizeTier11, gachPrizeTier12, gachPrizeTier3, gachEmptyTier4, 0};
#endif
GACH_TIER(gachPrizeTier13) = {60, 0};
GACH_TIER(gachPrizeTier14) = {49, 50, 52, 53, 54, 55, 56, 57, 58, 0};
#if defined(SHENMUE_EVENT_OVERLAY)
const GachPrizeIndexType *gachSetTiers6[6] = {gachPrizeTier0, gachPrizeTier13, gachPrizeTier14, gachPrizeTier3, gachEmptyTier4, 0};
#endif
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
GachPrizeIndexType gachSecretPrizeTier0[] = {204, 0};
GachPrizeIndexType gachSecretPrizeTier1[] = {181, 182, 183, 184, 185, 186, 187, 188, 189, 190, 0};
GachPrizeIndexType gachSecretPrizeTier2[] = {191, 192, 193, 194, 195, 196, 197, 198, 199, 200, 201, 202, 203, 0};
GachPrizeIndexType gachSecretPrizeTier3[] = {180, 0};
const GachPrizeIndexType *gachSetTiers7[6] = {gachPrizeTier0, gachSecretPrizeTier0, gachSecretPrizeTier1, gachSecretPrizeTier2, gachSecretPrizeTier3, 0};
#else
GACH_TIER(gachPrizeTier15) = {169, 175, 0};
GACH_TIER(gachPrizeTier16) = {170, 171, 172, 173, 174, 176, 177, 178, 179, 180, 107, 108, 115, 116, 117, 118, 119, 120, 121, 122, 0};
#if defined(SHENMUE_EVENT_OVERLAY)
const GachPrizeIndexType *gachSetTiers7[6] = {gachPrizeTier0, gachPrizeTier15, gachPrizeTier16, gachPrizeTier3, gachEmptyTier4, 0};
#endif
GACH_TIER(gachPrizeTier17) = {181, 182, 0};
GACH_TIER(gachPrizeTier18) = {183, 184, 185, 186, 187, 188, 189, 190, 191, 192, 193, 194, 195, 196, 197, 198, 199, 200, 201, 202, 0};
#if defined(SHENMUE_EVENT_OVERLAY)
const GachPrizeIndexType *gachSetTiers8[6] = {gachPrizeTier0, gachPrizeTier17, gachPrizeTier18, gachPrizeTier3, gachPrizeTier4, 0};
#endif
GACH_TIER(gachPrizeTier19) = {17, 18, 0};
GACH_TIER(gachPrizeTier20) = {203, 204, 205, 206, 207, 208, 209, 210, 211, 212, 213, 214, 215, 216, 217, 218, 219, 220, 221, 222, 0};
#if defined(SHENMUE_EVENT_OVERLAY)
const GachPrizeIndexType *gachSetTiers9[6] = {gachPrizeTier0, gachPrizeTier19, gachPrizeTier20, gachPrizeTier3, gachPrizeTier4, 0};
#endif
GACH_TIER(gachPrizeTier21) = {223, 224, 0};
GACH_TIER(gachPrizeTier22) = {225, 226, 227, 228, 229, 230, 231, 232, 233, 234, 235, 236, 237, 238, 239, 240, 241, 242, 243, 244, 0};
#if defined(SHENMUE_EVENT_OVERLAY)
const GachPrizeIndexType *gachSetTiers10[6] = {gachPrizeTier0, gachPrizeTier21, gachPrizeTier22, gachPrizeTier3, gachPrizeTier4, 0};
#endif
GACH_TIER(gachPrizeTier23) = {278, 0};
GACH_TIER(gachPrizeTier24) = {250, 251, 252, 253, 254, 255, 256, 257, 258, 259, 260, 261, 262, 273, 274, 276, 277, 0};
GACH_TIER(gachPrizeTier25) = {265, 266, 267, 271, 0};
#if defined(SHENMUE_EVENT_OVERLAY)
const GachPrizeIndexType *gachSetTiers11[6] = {gachPrizeTier0, gachPrizeTier23, gachPrizeTier24, gachPrizeTier25, gachEmptyTier4, 0};
#endif
#endif
#undef GACH_TIER
#if defined(SHENMUE_EVENT_OVERLAY)
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
const GachPrizeIndexType **gachSets[9] = {
    gachSetTiers0, gachSetTiers1, gachSetTiers2, gachSetTiers3, gachSetTiers4, gachSetTiers5, gachSetTiers6, gachSetTiers7, 0};
char gachMachineArchives[5][9] = {"GACH2H0G", "GACH2H1G", "GACH2H2G", "GACH2H5G", "GACHTH0G"};
#else
const GachPrizeIndexType **gachSets[13] = {gachSetTiers0, gachSetTiers1, gachSetTiers2, gachSetTiers3, gachSetTiers4, gachSetTiers5, gachSetTiers6,
    gachSetTiers7, gachSetTiers8, gachSetTiers9, gachSetTiers10, gachSetTiers11, 0};
char gachMachineArchives[10][9] = {"GACH2H0G", "GACH2H1G", "GACH2H2G", "GACH2H3G", "GACH2H4G", "GACH2H5G", "GACH2H6G", "GACH2H7G", "GACH2H8G", "GACH2H9G"};
#endif
#define GACH_PRIZE(index, name, pcname, value, file) file,
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#define GACH_EMPTY_PRIZE(index, name, pcname, value, gamejam_file) gamejam_file,
#else
#define GACH_EMPTY_PRIZE(index, name, pcname, value, gamejam_file) "\000        ",
#endif
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
char gachPrizeArchives[206][9] = {
#else
char gachPrizeArchives[280][9] = {
#endif
#include "s2/areas/gach_catalog.inc"
    "\000        "};
#undef GACH_EMPTY_PRIZE
#undef GACH_PRIZE
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#define GACH_ARCHIVE_INDEX(index) ((index) >= 250 ? (index)-70 : (index))
#define GACH_ITEM_VALUE(index, value) ((index) >= 169 && (index) < 180 ? 4167 : (value))
#else
#define GACH_ARCHIVE_INDEX(index) (index)
#define GACH_ITEM_VALUE(index, value) (value)
#endif
#define GACH_PRIZE(index, name, pcname, value, file) {name, GACH_ITEM_VALUE(index, value), gachPrizeArchives[GACH_ARCHIVE_INDEX(index)]},
#define GACH_EMPTY_PRIZE(index, name, pcname, value, gamejam_file) {name, value, gachPrizeArchives[index]},
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
GachCatalogEntry gachCatalog[205] = {
#else
GachCatalogEntry gachCatalog[279] = {
#endif
#include "s2/areas/gach_catalog.inc"
};
#undef GACH_EMPTY_PRIZE
#undef GACH_PRIZE
int gachInitialHandPose[57] = {1456, 2548, 60438, 0, 63716, 62989, 2912, 545, 3640, 726, 182, 906, 0, 65175, 56811, 0, 274, 58065, 0, 182, 182, 0, 0, 56796, 0,
    0, 47878, 0, 0, 50427, 0, 0, 0, 0, 0, 48970, 0, 0, 47332, 0, 0, 51155, 0, 0, 0, 0, 0, 46058, 0, 0, 47150, 0, 64444, 52611, 0, 0, 64990};
int gachCoinHandPose[57] = {0, 0, 2730, 0, 0, 546, 0, 0, 1820, 0, 0, 60804, 0, 0, 62260, 0, 546, 56982, 0, 0, 364, 0, 0, 62806, 0, 364, 63534, 0, 0, 56072, 0,
    0, 0, 0, 0, 63352, 0, 0, 64809, 0, 64444, 55344, 0, 0, 0, 0, 0, 62806, 0, 0, 546, 0, 0, 54434, 0, 0, 0};
unsigned int gachTurnHandPose[57] = {1456, 3640, 46606, 58256, 63534, 64809, 2912, 909, 2002, 727, 64080, 46422, 0, 64809, 46240, 0, 364, 49699, 0, 0, 0, 0, 0,
    48060, 0, 0, 47878, 0, 0, 50427, 0, 0, 0, 0, 0, 48970, 0, 0, 47332, 0, 0, 51155, 0, 0, 0, 0, 0, 46058, 0, 0, 47150, 0, 64444, 52611, 0, 0, 64990};
int gachOpenShellPose[57] = {0, 726, 63534, 0, 0, 65354, 0, 62624, 3822, 0, 0, 60258, 0, 0, 61168, 0, 0, 64080, 0, 546, 1820, 0, 0, 58802, 0, 0, 54252, 0, 0,
    59894, 0, 546, 1456, 0, 0, 56436, 0, 0, 56072, 0, 0, 59166, 0, 546, 909, 0, 0, 52978, 0, 0, 56800, 0, 0, 59348, 0, 546, 1092};
int gachHandPose4[57] = {0, 726, 59530, 0, 0, 61350, 0, 62624, 2548, 0, 0, 59530, 0, 0, 53160, 0, 0, 60258, 0, 546, 1638, 0, 0, 59166, 0, 0, 54616, 0, 0, 59348,
    0, 546, 1456, 0, 0, 52614, 0, 0, 53160, 0, 0, 56072, 0, 546, 909, 0, 0, 51704, 0, 0, 54070, 0, 0, 56618, 0, 546, 1092};
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
int gachPrizeHandPose[57] = {
#else
int gachHandPose5[57] = {
#endif
    0, 908, 62078, 0, 0, 62806, 0, 62078, 4004, 0, 0, 56618, 0, 0, 59258, 0, 0, 61812, 0, 546, 1458, 0, 0, 55904, 0, 0, 51127, 0, 0, 61536, 0, 546, 1456, 0, 0,
    50248, 0, 0, 52978, 0, 0, 56072, 0, 546, 909, 0, 182, 51158, 0, 182, 53524, 0, 0, 55890, 0, 546, 65354};
int gachHandPose6[57] = {0, 908, 60440, 0, 1456, 62260, 0, 63534, 4368, 0, 364, 54434, 0, 727, 54890, 0, 364, 58354, 0, 546, 1, 0, 0, 54994, 0, 0, 50035, 0, 0,
    59716, 0, 546, 727, 0, 0, 52978, 0, 0, 52978, 0, 0, 56072, 0, 546, 909, 0, 182, 51158, 0, 182, 53524, 0, 0, 53706, 0, 546, 65354};
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
int gachHandPose7[57] = {0, 908, 62624, 0, 1456, 0, 0, 62078, 6188, 0, 0, 61714, 0, 0, 63808, 0, 0, 63632, 0, 546, 1458, 0, 0, 62820, 0, 0, 63867, 0, 0, 62810,
    0, 546, 1456, 0, 0, 50248, 0, 0, 52978, 0, 0, 56072, 0, 546, 909, 0, 182, 51158, 0, 182, 53524, 0, 0, 55890, 0, 546, 65354};
int gachHandPose8[57] = {0, 1636, 60804, 0, 2912, 59348, 0, 62442, 4368, 0, 0, 57528, 0, 546, 55800, 0, 364, 55624, 0, 546, 1458, 0, 0, 60090, 0, 0, 52037, 0,
    0, 55530, 0, 546, 909, 0, 0, 50248, 0, 0, 52978, 0, 0, 56072, 0, 546, 909, 0, 182, 51158, 0, 182, 53524, 0, 0, 55890, 0, 546, 65354};
int gachPrizeHandPose[57] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 50248, 0, 0, 52978, 0, 0,
    56072, 0, 546, 909, 0, 182, 51158, 0, 182, 53524, 0, 0, 55890, 0, 546, 65354};
#endif
#undef GACH_ARCHIVE_INDEX
#undef GACH_ITEM_VALUE
#else
inline constexpr GachSetInfo gachSets[12]{
    {.tiers = {gachPrizeTier0, gachPrizeTier1, gachPrizeTier2, gachPrizeTier3, gachPrizeTier4}},
    {.tiers = {gachPrizeTier0, gachPrizeTier5, gachPrizeTier6, gachPrizeTier3, gachPrizeTier0}},
    {.tiers = {gachPrizeTier0, gachPrizeTier7, gachPrizeTier8, gachPrizeTier3, gachPrizeTier0}},
    {.tiers = {gachPrizeTier0, gachPrizeTier9, gachPrizeTier10, gachPrizeTier3, gachPrizeTier4}},
    {.tiers = {gachPrizeTier0, gachPrizeTier1, gachPrizeTier2, gachPrizeTier3, gachPrizeTier4}},
    {.tiers = {gachPrizeTier0, gachPrizeTier11, gachPrizeTier12, gachPrizeTier3, gachPrizeTier0}},
    {.tiers = {gachPrizeTier0, gachPrizeTier13, gachPrizeTier14, gachPrizeTier3, gachPrizeTier0}},
    {.tiers = {gachPrizeTier0, gachPrizeTier15, gachPrizeTier16, gachPrizeTier3, gachPrizeTier0}},
    {.tiers = {gachPrizeTier0, gachPrizeTier17, gachPrizeTier18, gachPrizeTier3, gachPrizeTier4}},
    {.tiers = {gachPrizeTier0, gachPrizeTier19, gachPrizeTier20, gachPrizeTier3, gachPrizeTier4}},
    {.tiers = {gachPrizeTier0, gachPrizeTier21, gachPrizeTier22, gachPrizeTier3, gachPrizeTier4}},
    {.tiers = {gachPrizeTier0, gachPrizeTier23, gachPrizeTier24, gachPrizeTier25, gachPrizeTier0}},
};
inline std::int32_t gachInitialHandPose[57]{1456, 2547, 60438, 0, 63716, 62988, 2912, 544, 3639, 725, 182, 906, 0, 65175, 56811, 0, 274, 58064, 0, 182, 182, 0,
    0, 56795, 0, 0, 47878, 0, 0, 50426, 0, 0, 0, 0, 0, 48969, 0, 0, 47331, 0, 0, 51155, 0, 0, 0, 0, 0, 46057, 0, 0, 47150, 0, 64445, 52610, 0, 0, 64990};
inline std::int32_t gachTurnHandPose[57]{1456, 3639, 46606, 58257, 63535, 64809, 2912, 909, 2001, 727, 64080, 46422, 0, 64809, 46240, 0, 364, 49700, 0, 0, 0, 0,
    0, 48061, 0, 0, 47879, 0, 0, 50427, 0, 0, 0, 0, 0, 48970, 0, 0, 47332, 0, 0, 51156, 0, 0, 0, 0, 0, 46058, 0, 0, 47151, 0, 64445, 52611, 0, 0, 64990};
inline std::int32_t gachOpenShellPose[57]{0, 726, 63534, 0, 0, 65353, 0, 62623, 3821, 0, 0, 60257, 0, 0, 61167, 0, 0, 64079, 0, 546, 1820, 0, 0, 58801, 0, 0,
    54252, 0, 0, 59893, 0, 546, 1456, 0, 0, 56435, 0, 0, 56071, 0, 0, 59166, 0, 546, 908, 0, 0, 52978, 0, 0, 56800, 0, 0, 59348, 0, 546, 1091};
inline std::int32_t gachCoinHandPose[57]{0, 0, 2730, 0, 0, 546, 0, 0, 1820, 0, 0, 60805, 0, 0, 62261, 0, 546, 56983, 0, 0, 364, 0, 0, 62806, 0, 364, 63535, 0,
    0, 56072, 0, 0, 0, 0, 0, 63353, 0, 0, 64809, 0, 64445, 55345, 0, 0, 0, 0, 0, 62806, 0, 0, 546, 0, 0, 54435, 0, 0, 0};
inline std::int32_t gachPrizeHandPose[57]{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 50249, 0, 0,
    52979, 0, 0, 56072, 0, 546, 908, 0, 182, 51158, 0, 182, 53524, 0, 0, 55890, 0, 546, 65354};
inline constexpr shen_name gachCapsules[]{SHEN_NAME(CAPR), SHEN_NAME(CAPG), SHEN_NAME(CAPB), SHEN_NAME(CAPY)};
inline constexpr shen_name gachColours[]{SHEN_NAME(CDRD), SHEN_NAME(CDGR), SHEN_NAME(CDBL), SHEN_NAME(CDYE)};

inline constexpr float gachFallSamples[]{0.001f, 0.002f, 0.004f, 0.007f, 0.011f, 0.015f, 0.02f, 0.026f, -0.001f, -0.006f, -0.003f, -0.001f, 0.001f, 0.003f,
    0.006f, 0.01f, -0.002f, -0.001f, 0.001f, 0.0002f, 4.4483361574433514e-24f};
static_assert(sizeof(gachCatalog) == 279 * 0x10 && sizeof(gachSets) == 12 * 0x28);
} // namespace shenmue::s2
#endif
