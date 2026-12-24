#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_SRCH_HPP)
#define SHENMUE_S1_TASK_SRCH_HPP

#include "shenmue_dc.h"

#include "common/math_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

struct SearchModelInspectionWork {
    int32_t state;
    uint32_t retained04;
    Vector3 position;
    Vector3i rotation;
    Mt5Object *model;
    PackModel *owner;
    uint16_t retained28[2];
    Vector3 savedEye;
    Vector3 savedTarget;
    int32_t savedFieldOfView;
    int32_t savedBaseFieldOfView;
    int32_t savedAuthorState;
    int32_t savedPendingState;
    int32_t savedMotionVisible;
    int32_t savedShadowVisible;
};

extern SearchModelInspectionWork g_searchModelInspectionWork;
void SRCH_ReleaseInspectionModel();
void SRCH_ShutdownInspection();
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/hlib_dc.h"
#endif

struct SearchEntry {
    uint16_t flags;
    int16_t attachmentType;
    uint32_t name;
    int16_t yaw;
    uint16_t useYaw;
    Vector3 position;
    SHEN_BYTE retained18[8];
};

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
extern uint32_t g_searchLockOnFlags;
extern float g_searchTargetDistance;
extern const SearchEntry *g_searchEntries;
extern int32_t g_searchCandidateYawConeWidth;
extern float g_maxCharacterSearchExtent;
extern float g_fallbackSearchExtent;
void SRCH_SetPrimaryCharacterSearchExtent(float value);
void SRCH_SetFallbackCharacterSearchExtent(float value);
extern int32_t g_searchAnyInputPressedLatched;
extern int32_t g_searchAPressedLatched;
extern int32_t g_currentSearchState;
extern int32_t g_searchCurrentIdentifier;
extern int32_t g_searchPendingSelectedIdentifier;
extern uint16_t g_searchSelectedEntryFlags;
extern int16_t g_searchSelectedEntryType;
extern int32_t g_searchLockCameraPhase;
extern int8_t g_searchPreviousHelpToken;
extern uint8_t g_searchPreviousHelpButton;
extern Vector3 g_searchLockTargetPosition;
extern int32_t g_searchTargetYaw;
extern int32_t g_searchTargetPitch;
extern Vector3 g_searchCameraAnchor;
extern int32_t g_searchCameraAnchorYaw;
extern int32_t g_searchCameraAnchorPitch;
extern int32_t g_searchLockEyeYaw;
extern int32_t g_searchLockEyePitch;
extern float g_searchLockEyeDistance;
extern float g_searchLockEyeVelocity;
extern int32_t g_searchLockTargetYaw;
extern int32_t g_searchLockTargetPitch;
extern float g_searchLockTargetDistance;
extern float g_searchLockTargetVelocity;
extern uint8_t g_searchLockInputLatches[4];
extern Vector3 g_searchCameraReferenceTarget;
extern uint32_t g_searchCameraReferenceYaw;
extern uint32_t g_searchShakePhases[3];
extern int16_t g_searchRetargetDelay;
extern uint16_t g_searchCameraWritesEnabled;
extern float g_searchDistanceParameter;
extern float g_searchSmoothingFactor;
extern int32_t g_searchSavedAuthorState;
extern int32_t g_searchPreviousGameState;
extern Vector3 g_searchCameraEye;
extern Vector3 g_searchCameraTarget;
int32_t SRCH_FindCandidate(const Vector3 *eye, Vector3 *target, int32_t desiredYaw, uint32_t cameraYaw, int32_t initial, const uint8_t *mask);
void SRCH_ComputeSearchCameraPose(Vector3 *eye, Vector3 *target);
int32_t SRCH_GetCameraEyeAndTarget(Vector3 *eye, Vector3 *target);
void SRCH_DecayCameraDistance(float *distance, float *velocity, float coefficient, float weight);
void SRCH_PolarToPosition(float distance, int32_t yaw, int32_t pitch, Vector3 *position);
void SRCH_ReadLockedCameraInput(int32_t *yaw, int32_t *pitch);
float SRCH_VectorToAngles(const Vector3 *direction, int32_t *yaw, int32_t *pitch);
int32_t SRCH_ExecuteCommand(int32_t command);
void SRCH_ReleaseLockOnCamera();
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
struct SearchFocusAction {
    int32_t characterId;
    const char *text;
};

SHEN_INLINE SearchFocusAction kSearchFocusJOMO[] = {{SHEN_NAME4('I', 'G', 'A', 'K'), "|Be ever unyielding|"},
    {102, "|Always maintain composure\n& presence of mind|"}, {100, "|Family Altar (Buddhist)|"}, {103, "|Heaven Dragon Earth Comrade|"},
    {SHEN_NAME4('f', 'i', 'r', 'i'), "|Fukuhara|"}, {SHEN_NAME4('F', 'G', 'A', 'K'), "|Keep your mind\nas clean as a polished mirror|"},
    {SHEN_NAME4('T', 'L', 'B', 'K'), "|Telephone Directory|"}, {-1, nullptr}};

SHEN_INLINE SearchFocusAction kSearchFocusJHD0[] = {{2000, "|The Eight Principles\nof Yin and Yang|"},
    {SHEN_NAME4('G', 'A', 'R', 'T'), "|The Eight Principles\nof Yin and Yang|"},
    {SHEN_NAME4('K', 'A', 'K', '1'), "|Principles cannot\nbe expressed only by words|"}, {-1, nullptr}};

SHEN_INLINE SearchFocusAction kSearchFocusJU00[] = {{16, "Yamanose Shrine"}, {5, "Azumaya"}, {6, "Nakamura"}, {7, "Aoyama"}, {10, "Sakurada"}, {11, "Yoshioka"},
    {0, "Yamanose Apartments"}, {1, "Kitazawa"}, {2, "Sato"}, {3, "Usui"}, {4, "Morino"}, {0, "Hazuki Residence"}, {-1, nullptr}};

SHEN_INLINE SearchFocusAction kSearchFocusJD00[] = {{4000, "Abe Store"}, {4001, "Sakura Heights"}, {4002, "Sakura Park"}, {103, "Hirano"}, {104, "Kondo"},
    {105, "Iwata"}, {106, "Nomura"}, {101, "Yamamoto"}, {107, "Mitsui"}, {108, "Akasaka"}, {109, "Tajima"}, {102, "Ito"}, {110, "Yamagishi"}, {111, "Nishida"},
    {112, "Liu"}, {113, "Mishima"}, {114, "Takahashi"}, {115, "Takashima"}, {116, "Sumiya"}, {117, "Tachibana"}, {118, "Sugisawa"}, {119, "Kimura"},
    {120, "Inoue"}, {121, "Itoi"}, {122, "Motoyama"}, {123, "Udagawa"}, {124, "Aizawa"}, {125, "Iwasaki"}, {126, "Kayama"}, {127, "Sakura Heights"},
    {128, "Sakura Heights"}, {133, "Sakura Park"}, {137, "Abe Store\n9:00-19:00"}, {-1, nullptr}};

SHEN_INLINE SearchFocusAction kSearchFocusJABE[] = {{99, "Dural Gold"}, {10, "Dural Silver"}, {20, "Mr.Yukawa Happi"}, {30, "Mr.Yukawa Suit"},
    {40, "Rare Capsule Toys\nR-360"}, {41, "Rare Capsule Toys\nSpace Harrier"}, {42, "Rare Capsule Toys\nRent-A-Hero"},
    {43, "Rare Capsule Toys\nBonanza Brothers"}, {50, "Capsule Toys\nLucky Prize"}, {SHEN_NAME4('d', 'a', 'p', '1'), "Potato Chips\n120 Yen"},
    {SHEN_NAME4('d', 'c', 'h', 'r'), "Caramel\n120 Yen"}, {SHEN_NAME4('d', 'c', 'h', 'o'), "Chocolate\n120 Yen"},
    {SHEN_NAME4('d', 'a', 's', 'r'), "Salami\n90 Yen"}, {SHEN_NAME4('d', 'a', 'i', 'p'), "Squid Legs\n90 Yen"}, {-1, nullptr}};

SHEN_INLINE SearchFocusAction kSearchFocusD000[] = {{5000, "Hirata\nTobacco Shop"}, {5001, "Smiley\nFlower Shop"}, {5002, "Parking Lot"},
    {5003, "Tamura\nButcher Shop"}, {5004, "Suzume Park"}, {5005, "Uokichi\nSeafood"}, {5006, "Yaokatsu\nProduce"}, {5007, "Hattori\nSporting Goods"},
    {5008, "Komine\nBakery"}, {5009, "Jupitor's\nJackets"}, {5010, "Mary's\nPatches & Embroidery"}, {5011, "Water Dragon\nThrift Store"},
    {5012, "Hokuhoku\nLunches"}, {5013, "Honda\nDrugstore"}, {5014, "Asia\nTravel Co."}, {5015, "Funny\nBear Burgers"}, {5016, "Water Dragon 2\nThrift Store"},
    {5017, "Kurita\nMilitary Surplus"}, {5018, "Ajiichi\nChinese Restaurant"}, {5019, "Lapis\nFortune Teller"}, {5020, "Knocking\nMotorcycle Shop"},
    {5021, "Russiya\nChina Shop"}, {5022, "You Arcade"}, {5023, "Slot House"}, {5024, "Bob's Pizzeria"}, {5025, "Manpukuken\nRamen"}, {5026, "MJQ Jazz Bar"},
    {5027, "Nana's\nKaraoke Bar"}, {5028, "Takara\nSushi"}, {5029, "Yamaji\nSoba Noodles"}, {5030, "Aida\nFlorist"}, {5031, "Maeda\nBarbershop"},
    {5032, "Global\nTravel Agency"}, {5033, "Tom's Hot Dogs"}, {5034, "New Yokosuka\nMovie Theatre"}, {5035, "Bunkado\nAntiques"},
    {5036, "Tomato\nConvenience Store"}, {5037, "Daisangen\nMahjong Parlor"}, {5038, "Heartbeats Bar"}, {5039, "Bar Linda"}, {5040, "Bar Yokosuka"},
    {5041, "Nagai Industries"}, {5042, "Liu\nBarber and Hair Salon"}, {5043, "Okayama\nHeights"}, {5044, "Oiwa\nApartments"}, {5045, "Mochizuki\nApartments"},
    {5046, "Maison de Ishikawa"}, {5047, "Wakaba\nApartments"}, {5048, "Tsukushi\nApartments"}, {100, "Hirata Tobacco Shop\n7:00-18:30"},
    {101, "Smiley Flower Shop\n7:00-18:30"}, {102, "Maeda Barbershop\n10:00-18:00"}, {103, "You Arcade\n10:00-24:00"}, {104, "Komine Bakery\n7:00-18:30"},
    {105, "Jupitor's Jacket Shop\n10:00-20:00"}, {106, "Mary Patches & Embroidery Shop\n10:00-20:00"}, {107, "Kurita Military Surplus\n10:00-21:00"},
    {108, "Global Travel Agency\n9:00-20:00"}, {109, "Water Dragon Thrift Store\n10:00-20:00"}, {110, "Hokuhoku Lunch Box shop\n10:00-20:00"},
    {111, "Bunkado Antiques\n10:00-22:00"}, {112, "Takara Sushi\n11:00-21:00"}, {113, "Aida Flower Shop\n7:00-22:30"}, {114, "Funny Bear Burgers\n10:00-20:00"},
    {115, "Lapis Fortune Teller\n10:00-24:00"}, {116, "Russiya China Shop\n10:00-21:00"}, {117, "Water Dragon 2 Thrift Store\n10:00-20:00"},
    {118, "Liu Barber and Hair Salon\n10:00-19:00"}, {119, "Honda Drugstore\n10:00-20:00"}, {120, "Ajiichi Chinese Restaurant\n10:00-21:00"},
    {121, "Hattori Sporting Goods\n7:00-18:30"}, {122, "Daisangen Mahjong Parlor\n12:00-5:00"}, {123, "Heartbeats Bar\n19:00-4:00"},
    {124, "Bar Linda \n18:30-5:00"}, {125, "Bob's Pizzeria\n17:00-4:00"}, {126, "Nana's Karaoke Bar\n19:00-4:00"}, {127, "Manpukuken Ramen\n17:00-4:00"},
    {128, "Bar Yokosuka\n17:00-3:00"}, {129, "MJQ Jazz Bar\n19:00-4:00"}, {130, "Asia Travel Co.\n10:00-20:00"}, {131, "Yamaji Soba Noodles\n11:00-21:00"},
    {132, "Slot House\n10:00-24:00"}, {432, "Aoki"}, {432, "Kurita"}, {432, "Yamamoto"}, {432, "Tattoo Parlor"}, {432, "Kikuchi"}, {432, "Ei"}, {432, "Go"},
    {432, "Sawano"}, {432, "Yamaoka"}, {432, "Stellada"}, {432, "Hayashi"}, {432, "Hato"}, {432, "Mochizuki"}, {432, "Jimmy"}, {432, "Wan"}, {432, "Minato"},
    {432, "Nito"}, {432, "Sato"}, {432, "Komine"}, {432, "Nemoto"}, {432, "Saijo"}, {432, "Hirai"}, {432, "Tatsumi"}, {432, "Tsuruoka"}, {432, "Ono"},
    {432, "Yamanaka"}, {432, "Hanging Screens"}, {SHEN_NAME4('T', 'B', 'K', '1'), "Telephone Directory"}, {-1, nullptr}};

SHEN_INLINE SearchFocusAction kSearchFocusDCBN[] = {{10, "Cassette Players\nBlack"}, {11, "Cassette Players\nRed"}, {12, "Cassette Players\nSilver"},
    {20, "Game Softs\nSpace Harrier"}, {21, "Game Softs\nHang On"}, {30, "Cassette Tapes\nM.S.SHOWER"}, {31, "Cassette Tapes\nHANG ON"},
    {32, "Cassette Tapes\nS.HARRIER"}, {33, "Cassette Tapes\nF.T.OFF"}, {40, "Rare Capsule Toys\nSuper Sonic"}, {41, "Rare Capsule Toys\nMetal Sonic"},
    {42, "Rare Capsule Toys\nHot Dog Truck"}, {43, "Rare Capsule Toys\nB.B. Ultra"}, {50, "Capsule Toys\nLucky Prize"},
    {SHEN_NAME4('c', 'n', 's', '1'), "Potato Chips\n120 Yen"}, {SHEN_NAME4('c', 'n', 's', 'k'), "Caramel\n120 Yen"},
    {SHEN_NAME4('c', 'n', 's', 'c'), "Chocolate\n120 Yen"}, {SHEN_NAME4('c', 'n', 'k', 'd'), "Flashlight\n500 Yen"},
    {SHEN_NAME4('c', 'n', 'b', '1'), "C Size Batteries\n150 Yen"}, {SHEN_NAME4('c', 'n', 'b', '3'), "AA Size Batteries\n150 Yen"},
    {SHEN_NAME4('c', 'n', 'r', 's'), "Candles\n150 Yen"}, {SHEN_NAME4('c', 'n', 'd', 'g'), "Light Bulb\n90 Yen"},
    {SHEN_NAME4('c', 'n', 'm', 'k'), "Milk\n100 Yen"}, {SHEN_NAME4('c', 'n', 'm', 'p'), "Sliced Fish\n500 Yen"},
    {SHEN_NAME4('c', 'n', 'm', 'c'), "Box of Matches\n50 Yen"}, {SHEN_NAME4('c', 'n', 'n', 'p'), "Dried Fish\n300 Yen"},
    {SHEN_NAME4('c', 'n', 't', 'k'), "Canned Tuna\n180 Yen"}, {SHEN_NAME4('c', 'n', 'c', '1'), "Antiquity Tree\n300 Yen"},
    {SHEN_NAME4('c', 'n', 'c', '2'), "Flower Girl\n300 Yen"}, {SHEN_NAME4('c', 'n', 'c', '3'), "Linda\n300 Yen"},
    {SHEN_NAME4('c', 'n', 'c', '4'), "GoGo\n300 Yen"}, {SHEN_NAME4('c', 'n', 'c', '5'), "Hip De Hop\n300 Yen"},
    {SHEN_NAME4('c', 'n', 'c', '6'), "Heart Beats\n300 Yen"}, {SHEN_NAME4('c', 'n', 'c', '7'), "Like a Feeling\n300 Yen"},
    {SHEN_NAME4('c', 'n', 'c', '8'), "Feel Tired Song\n300 Yen"}, {SHEN_NAME4('c', 'n', 'c', '9'), "Dandy Old Man\n300 Yen"},
    {SHEN_NAME4('c', 'n', 'c', 'a'), "Liquor\n300 Yen"}, {SHEN_NAME4('c', 'n', 'c', 'b'), "Destiny\n300 Yen"},
    {SHEN_NAME4('c', 'n', 'c', 'c'), "Boz Nov\n300 Yen"}, {SHEN_NAME4('c', 'n', 'c', 'd'), "Be-Witch\n300 Yen"},
    {SHEN_NAME4('c', 'n', 'c', 'e'), "MJQ\n300 Yen"}, {SHEN_NAME4('c', 'n', 'c', 'f'), "Harbor Bar\n300 Yen"},
    {SHEN_NAME4('c', 'n', 'c', 'g'), "NaNa\n300 Yen"}, {SHEN_NAME4('c', 'n', 'c', 'h'), "Spider\n300 Yen"},
    {SHEN_NAME4('c', 'n', 'c', 'i'), "GLYFADA\n300 Yen"}, {SHEN_NAME4('c', 'n', 'c', 'j'), "Y.A.D.A.\n300 Yen"},
    {SHEN_NAME4('c', 'n', 'c', 'k'), "Yokosuka Blues\n300 Yen"}, {-1, nullptr}};

SHEN_INLINE SearchFocusAction kSearchFocusDKTY[] = {{SHEN_NAME4('T', 'O', 'K', 'E'), nullptr}, {SHEN_NAME4('h', 'o', 'w', 't'), nullptr},
    {SHEN_NAME4('k', 't', 't', 'b'), nullptr}, {SHEN_NAME4('b', 'd', 'o', 'r'), nullptr},
    {SHEN_NAME4('m', 'a', '0', '1'), "A scroll of the move\n'Mud Spider.' 1000 Yen"},
    {SHEN_NAME4('m', 'a', '0', '2'), "A scroll of the move\n'Rising Flash.' 500 Yen"},
    {SHEN_NAME4('m', 'a', '0', '3'), "A scroll of the move\n'Crawl Cyclone.' 1000 Yen"},
    {SHEN_NAME4('m', 'a', '0', '4'), "A scroll of the move\n'TwinSwallowLeap.' 1000 Yen"},
    {SHEN_NAME4('m', 'a', '0', '5'), "A scroll of the move\n'Tiger Storm.' 2000 Yen"},
    {SHEN_NAME4('m', 'a', '0', '6'), "A scroll of the move\n'Arm Break Fire.' 3000 Yen"}, {-1, nullptr}};

SHEN_INLINE SearchFocusAction kSearchFocusMFSY[] = {{6000, "Hokuhoku\nLunches"}, {6001, "Alpha\nTrading Office"}, {6002, "Harbor Lounge"},
    {6003, "Harbor Cafeteria"}, {9, "menu1"}, {9, "Amihama Town"}, {9, "Central New Yokosuka"}, {9, "Central Pier"}, {9, "Amihama Wharf"},
    {9, "New Warehouse District(Depot)"}, {9, "Warehouse No.1(Depot)"}, {9, "Warehouse No.2"}, {9, "Warehouse No.3"}, {9, "Warehouse No.4"},
    {9, "Warehouse No.5"}, {9, "Warehouse No.6"}, {9, "Warehouse No.7"}, {9, "Warehouse No.8"}, {9, "Warehouse No.9"}, {9, "Warehouse No.10"},
    {9, "Warehouse No.11"}, {9, "Warehouse No.12"}, {9, "Warehouse No.13"}, {9, "Warehouse No.14"}, {9, "Warehouse No.15"}, {9, "Warehouse No.16"},
    {9, "Warehouse No.17"}, {9, "Warehouse No.18"}, {9, "Alpha Trading Office"}, {27, "Harbor Cafeteria\n8:00-20:00"}, {26, "Harbor Lounge\n8:00-22:00"},
    {9, "Yohai Company Office"}, {9, "Yokosuka Distribution Corp."}, {9, "Seaside Security"}, {9, "Old Warehouse District"}, {9, "Old Warehouse No.1(Dept)??"},
    {9, "Old Warehouse No.2"}, {9, "Old Warehouse No.3"}, {9, "Old Warehouse No.4"}, {9, "Old Warehouse No.5"}, {9, "Old Warehouse No.6"},
    {9, "Old Warehouse No.7"}, {9, "Old Warehouse No.8"}, {9, "Old Warehouse No.9"}, {9, "Old Warehouse No.10"}, {-1, nullptr}};

SHEN_INLINE SearchFocusAction kSearchFocusMKYU[] = {{10, "Cassette Players\nBlack"}, {11, "Cassette Players\nRed"}, {12, "Cassette Players\nSilver"},
    {20, "Game Softs\nSpace Harrier"}, {21, "Game Softs\nHang On"}, {30, "Cassette Tapes\nM.S.SHOWER"}, {31, "Cassette Tapes\nHANG ON"},
    {32, "Cassette Tapes\nS.HARRIER"}, {33, "Cassette Tapes\nF.T.OFF"}, {40, "Rare Capsule Toys\nForklift Red"}, {41, "Rare Capsule Toys\nForklift Blue"},
    {42, "Rare Capsule Toys\nFerry"}, {43, "Rare Capsule Toys\nCrane"}, {50, "Capsule Toys\nLucky Prize"},
    {SHEN_NAME4('c', 'n', 's', '1'), "Potato Chips\n120 Yen"}, {SHEN_NAME4('c', 'n', 's', 'k'), "Caramel\n120 Yen"},
    {SHEN_NAME4('c', 'n', 's', 'c'), "Chocolate\n120 Yen"}, {SHEN_NAME4('c', 'n', 'b', '1'), "C Size Batteries\n150 Yen"},
    {SHEN_NAME4('c', 'n', 'b', '3'), "AA Size Batteries\n150 Yen"}, {SHEN_NAME4('c', 'n', 'm', 'k'), "Milk\n100 Yen"},
    {SHEN_NAME4('c', 'n', 'm', 'p'), "Sliced Fish\n500 Yen"}, {SHEN_NAME4('c', 'n', 'n', 'p'), "Dried Fish\n300 Yen"},
    {SHEN_NAME4('c', 'n', 't', 'k'), "Canned Tuna\n180 Yen"}, {SHEN_NAME4('m', 'n', 'c', '1'), "Hip De Hop\n300 Yen"},
    {SHEN_NAME4('m', 'n', 'c', '2'), "Like a Feeling\n300 Yen"}, {SHEN_NAME4('m', 'n', 'c', '3'), "NaNa\n300 Yen"},
    {SHEN_NAME4('m', 'n', 'c', '4'), "Spider\n300 Yen"}, {SHEN_NAME4('m', 'n', 'c', '5'), "Strong\n300 Yen"},
    {SHEN_NAME4('m', 'n', 'c', '6'), "Liquor\n300 Yen"}, {SHEN_NAME4('m', 'n', 'c', '7'), "Destiny\n300 Yen"},
    {SHEN_NAME4('m', 'n', 'c', '8'), "Boz Nov\n300 Yen"}, {SHEN_NAME4('m', 'n', 'c', '9'), "Harbor Beats\n300 Yen"},
    {SHEN_NAME4('m', 'n', 'c', 'a'), "Antiquity Tree\n300 Yen"}, {SHEN_NAME4('m', 'n', 'c', 'b'), "Flower Girl\n300 Yen"},
    {SHEN_NAME4('m', 'n', 'c', 'c'), "Be-Witch\n300 Yen"}, {-1, nullptr}};
#define SEARCH_AREA_JABE ((shen_name)(SHEN_NAME4('J', 'A', 'B', 'E')))
#define SEARCH_AREA_DCBN ((shen_name)(SHEN_NAME4('D', 'C', 'B', 'N')))
#define SEARCH_AREA_MKYU ((shen_name)(SHEN_NAME4('M', 'K', 'Y', 'U')))
extern const SearchEntry *g_searchEntries;
extern int32_t g_searchCandidateYawConeWidth;
extern float g_maxCharacterSearchExtent;
extern float g_fallbackSearchExtent;
extern int32_t g_searchPendingExplicitMapInfoId;
extern int32_t g_searchCameraTransitionActive;
extern float g_searchAccumulatedOffset;
extern SearchFocusAction *g_searchFocusedAction;
extern int32_t g_searchCurrentIdentifier;
extern int32_t g_searchEntrySelectorFilter;
extern int32_t g_searchFocusPhase;
extern int16_t g_searchFocusHoldFrames;
extern int16_t g_searchFocusStickX;
extern int16_t g_searchFocusStickY;
extern int16_t g_searchFocusTrigger;
extern Vector3 g_searchFocusReferencePosition;
extern Vector3 g_searchFocusEye;
extern Vector3 g_searchFocusTarget;
extern Vector3 g_searchScriptTarget;
extern uint32_t g_searchScriptTargetYaw;
extern uint32_t g_searchCameraOffsets[3];
void SRCH_ComputeSearchCameraPose(Vector3 *eye, Vector3 *fullEye, const Vector3 *target, int32_t yaw, int32_t identifier);
int32_t SRCH_GetCameraEyeAndTarget(Vector3 *eye, Vector3 *target);
int32_t SRCH_GetScriptedFocusIdentifier();
int32_t SRCH_FindWorldFocusTarget(const Vector3 *position, const Vector3 *eye, const Vector3 *target);
SearchFocusAction *SRCH_FindFocusAction(int32_t characterId);
extern uint32_t g_searchLockOnFlags;
extern int32_t g_currentSearchState;
extern int32_t g_searchCandidateId;
typedef struct SearchLockSelection {
    uint16_t selectedEntryFlags;
    int16_t selectedEntryType;
    int32_t pendingSelectedIdentifier;
    Vector3 lockTargetPosition;
    int32_t targetYaw;
    int32_t targetPitch;
} SearchLockSelection;
extern SearchLockSelection g_searchLockSelection;
extern int32_t g_searchLockCameraPhase;
extern int32_t g_searchAnyInputPressedLatched;
extern int32_t g_searchAPressedLatched;
extern int8_t g_searchPreviousHelpToken;
extern uint8_t g_searchPreviousHelpButton;
extern int32_t g_searchTemporaryFocusedCharacter;
extern int32_t g_searchTickCount;
extern int32_t g_searchUpdatesThisFrame;
extern int32_t g_searchCachedResult;
extern int32_t g_searchCachedFocused;
extern int32_t g_searchCachedUpdateResult;
extern float g_searchTargetDistance;
void SRCH_SetPrimaryCharacterSearchExtent(float value);
void SRCH_SetFallbackCharacterSearchExtent(float value);
void SRCH_SetTargetDistance(float value);
void SRCH_InitEx(SHEN_CONST SearchEntry *entries);
void SRCH_Init();
void SRCH_Callback(TaskData *data);
void SRCH_UpdateFocusedItem();
#endif

void srchUpdateForCurrentDetected();
int32_t SRCH_CanSelectTarget(int32_t scripted);
void srchUpdate();
int32_t srchUpdateLockOnCamTargetPosRot();
void srchComputeCameraForLockOnObject();
int32_t srchUpdateLockOnCam();

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
void SRCH_UpdateLockedCameraInput();
void SRCH_InitEx(SHEN_CONST SearchEntry *entries);
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
void SRCH_SetPendingSelectedIdentifier(int32_t identifier);
void SRCH_SetPendingExplicitMapInfoId(int32_t identifier);
void SRCH_ReleaseLockOnCamera();
int32_t SRCH_ExecuteCommand(int32_t command);
#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
extern Vector3 g_searchCameraAnchor;
extern int32_t g_searchCameraAnchorYaw;
extern int32_t g_searchCameraAnchorPitch;
extern int32_t g_searchLockEyeYaw;
extern int32_t g_searchLockEyePitch;
extern float g_searchLockEyeDistance;
extern float g_searchLockEyeVelocity;
extern int32_t g_searchLockTargetYaw;
extern int32_t g_searchLockTargetPitch;
extern float g_searchLockTargetDistance;
extern float g_searchLockTargetVelocity;

void SRCH_DecayCameraDistance(float *distance, float *velocity, float coefficient, float weight);
void SRCH_PolarToPosition(float distance, int32_t yaw, int32_t pitch, Vector3 *position);
float SRCH_VectorToAngles(const Vector3 *direction, int32_t *yaw, int32_t *pitch);

#endif

#if !SHENMUE_IS_DC || SHENMUE_IS_S1
enum SHEN_ENUM_CLASS SearchState SHEN_ENUM_BASE(int32_t) {
    Inactive = 0,
    IdleAwaitingTarget = 1,
    PendingScriptedLockOn = 2,
    ScriptedLockOnActive = 3,
    AutoCharacterLockOn = 4,
    RecenterAndFlipToScript = 5,
    ExitAndRestoreState = 6
};

struct SearchBlockingQuery {
    float lengthSquared;
    Vector2 start;
    Vector2 direction;
};


struct SearchScreenConstraint {
    float x;
    float z;
    uint32_t angle;
    int32_t value;
};

extern const SearchScreenConstraint kSearchScreenConstraints[63];

#endif

#if !SHENMUE_IS_DC || SHENMUE_IS_S1
bool IsOutsideViewCone(const Vector3 *destination, const Vector3 *source);
uint32_t srchFindClosestCharacterToScreenCenter(Vector3 *worldStart, const Vector3 *destination);
int32_t srchGetTransformedEntityPosition(Vector3 *position, const Vector3 *origin);
bool srchCheckCanLockon(int32_t id, const Vector3 *cameraPosition, const Vector3 *target);
void srchFindClosestPointOnMapWithinAngle(int32_t center);
void srchResolveFocusedTarget();
int32_t FindCandidateInWorldOrScreen(const Vector3 *cameraPoint, Vector3 *position, const Vector3 *yawReference, const Vector3 *origin, int16_t searchCenterYaw,
    int16_t cameraYaw, bool screenSpace);

#endif

#endif
