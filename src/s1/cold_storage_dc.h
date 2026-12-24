#if !defined(__cplusplus) && !defined(SHENMUE_S1_COLD_STORAGE_DC_HPP)
#define SHENMUE_S1_COLD_STORAGE_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "common/types_dc.h"
#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

#if defined(SHENMUE_TARGET_S1_DC_JP) || defined(SHENMUE_TARGET_S1_DC_EU)
#define kColdStorageReservation ((uintptr_t)(0x0c400000))
enum { kColdStorageReservationBytes = 0x600000 };
#define kColdStorageBuffer ((uintptr_t)(0x0c600000))
enum { kColdStorageAssetCount = 12 };
#else
#define kColdStorageReservation ((uintptr_t)(0x0c700000))
enum { kColdStorageReservationBytes = 0x600000 };
#define kColdStorageBuffer ((uintptr_t)(0x0c900000))
enum { kColdStorageAssetCount = 13 };
#endif
#define TASK_COLD ((shen_name)(SHEN_NAME4('C', 'O', 'L', 'D')))

enum SHEN_ENUM_CLASS ColdStorageAsset SHEN_ENUM_BASE(uint32_t) {
    Motion = 0,
    ScenarioTalk = 1,
    LcdImage = 2,
    Weather = 3,
    KanjiFont = 4,
    KanaFont = 5,
    RyoFont = 6,
#if defined(SHENMUE_TARGET_S1_DC_JP) || defined(SHENMUE_TARGET_S1_DC_EU)
    MoveShadow = 7,
    HandDatabase = 8,
    YukawaFaceTable = 9,
    FaceMotion = 10,
    ShadowMesh = 11
#else
    JapaneseRyoFont = 7,
    MoveShadow = 8,
    HandDatabase = 9,
    YukawaFaceTable = 10,
    FaceMotion = 11,
    ShadowMesh = 12
#endif
};

struct ColdStorageHeader {
    SHEN_BYTE reserved00[0x1c];
    uint32_t directoryOffset;
};

struct ColdStorageEntry {
    char name[8];
    shen_name type;
    uint32_t offset;
    uint32_t size;
};

struct FontStorage {
    void *kana;
    void *kanji;
    void *ryo;
#if defined(SHENMUE_TARGET_S1_DC_JP) || defined(SHENMUE_TARGET_S1_DC_EU)
    char kanjiName[16];
    char kanaName[16];
    char ryoName[16];
#else
    void *japaneseRyo;
    char kanjiName[16];
    char kanaName[16];
    char ryoName[16];
    char japaneseRyoName[16];
#endif
};








void ReadColdStorage();
void FreeColdStorage();
void *AllocateColdStorageAsset(ColdStorageAsset asset, int32_t fromEnd, shen_name token);

#endif

#endif
