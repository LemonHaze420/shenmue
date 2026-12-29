#if !defined(__cplusplus) && !defined(SHENMUE_S1_ITEM_CATALOG_HPP)
#define SHENMUE_S1_ITEM_CATALOG_HPP

#include "shenmue_dc.h"
#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

struct OwnedItemCatalogEntry {
    uint8_t iconIndex;
    const char *modelName;

    int16_t previewZoomMin;
    int16_t previewZoomMax;
    const char *cassetteNameId;
    const char *itemNameId;
};






struct CassetteCatalogEntry {
    OwnedItemCatalogEntry entry;
    const char *streamName;
    uint32_t soundCommand;
};



struct InventoryIconAtlasRect {
    uint8_t sheet;
    uint8_t left;
    uint8_t bottom;
    uint8_t right;
    uint8_t top;
};

enum { ITEM_SCROLL_STAB_ARMOR = 21 };

enum { kOwnedItemCatalogCount = 235 };
enum { kCassetteCatalogFirstItem = 255 };
enum { kCassetteCatalogCount = 28 };

enum { kInventoryIconMaskSheetOffset = 12 };

extern SHEN_ARRAY(OwnedItemCatalogEntry, kOwnedItemCatalogCount, g_ownedItemCatalog);

extern const SHEN_ARRAY(SHEN_CONST char *, 24, g_inventoryIconSheetNames);

#if SHENMUE_IS_DC && SHENMUE_IS_S1
extern const SHEN_ARRAY(CassetteCatalogEntry, kCassetteCatalogCount, g_cassetteCatalog);
#else
SHEN_INLINE const SHEN_ARRAY(CassetteCatalogEntry, kCassetteCatalogCount, g_cassetteCatalog) = {
    SHEN_ARRAY_BEGIN{.entry = {.iconIndex = 0xc4, .modelName = "MT2K6GO", .previewZoomMin = 700, .previewZoomMax = 1550, .cassetteNameId = "UICASSGOGO"},
        .streamName = "bgm045",
        .soundCommand = 0x3fa8},
    {.entry = {.iconIndex = 0xc9, .modelName = "MT2K6FE", .previewZoomMin = 700, .previewZoomMax = 1550, .cassetteNameId = "UICASSFTSO"},
        .streamName = "bgm021",
        .soundCommand = 0x3fa8},
    {.entry = {.iconIndex = 0xc7, .modelName = "MT2K6HI", .previewZoomMin = 700, .previewZoomMax = 1550, .cassetteNameId = "UICASSHIPD"},
        .streamName = "ykm002",
        .soundCommand = 0x3fa8},
    {.entry = {.iconIndex = 0xcc, .modelName = "MT2K6LI", .previewZoomMin = 700, .previewZoomMax = 1550, .cassetteNameId = "UICASSLFEE"},
        .streamName = "tsm002",
        .soundCommand = 0x3fa8},
    {.entry = {.iconIndex = 0xc5, .modelName = "MT2K6HA", .previewZoomMin = 700, .previewZoomMax = 1550, .cassetteNameId = "UICASSHEAR"},
        .streamName = "ykm003",
        .soundCommand = 0x3fa8},
    {.entry = {.iconIndex = 0xca, .modelName = "MT2K6FL", .previewZoomMin = 700, .previewZoomMax = 1550, .cassetteNameId = "UICASSFLOW"},
        .streamName = "bgm016",
        .soundCommand = 0x3fa8},
    {.entry = {.iconIndex = 0xc3, .modelName = "MT2K6AN", .previewZoomMin = 700, .previewZoomMax = 1550, .cassetteNameId = "UICASSATRE"},
        .streamName = "bgm015",
        .soundCommand = 0x3fa8},
    {.entry = {.iconIndex = 0xcb, .modelName = "MT2K6DA", .previewZoomMin = 700, .previewZoomMax = 1550, .cassetteNameId = "UICASSDOLD"},
        .streamName = "bgm014",
        .soundCommand = 0x3fa8},
    {.entry = {.iconIndex = 0xc6, .modelName = "MT2K6JA", .previewZoomMin = 700, .previewZoomMax = 1550, .cassetteNameId = "UICASSLIQU"},
        .streamName = "bgm047",
        .soundCommand = 0x3fa8},
    {.entry = {.iconIndex = 0xc8, .modelName = "MT2K6LN", .previewZoomMin = 700, .previewZoomMax = 1550, .cassetteNameId = "UICASSLIND"},
        .streamName = "bgm048",
        .soundCommand = 0x3fa8},
    {.entry = {.iconIndex = 0xd0, .modelName = "MT20GOR", .previewZoomMin = 700, .previewZoomMax = 1550, .cassetteNameId = "UICASSMSSH"},
        .streamName = "bgm061",
        .soundCommand = 0x3fa8},
    {.entry = {.iconIndex = 0xd2, .modelName = "MT20GHO", .previewZoomMin = 700, .previewZoomMax = 1550, .cassetteNameId = "UICASSHANG"},
        .streamName = "bgm058",
        .soundCommand = 0x3fa8},
    {.entry = {.iconIndex = 0xd1, .modelName = "MT20GSH", .previewZoomMin = 700, .previewZoomMax = 1550, .cassetteNameId = "UICASSSHAR"},
        .streamName = "bgm057",
        .soundCommand = 0x3fa8},
    {.entry = {.iconIndex = 0xd3, .modelName = "MT20GAB", .previewZoomMin = 700, .previewZoomMax = 1550, .cassetteNameId = "UICASSFTOF"},
        .streamName = "bgm056",
        .soundCommand = 0x3fa8},
    {.entry = {.iconIndex = 0xce, .modelName = "MT20GDY", .previewZoomMin = 700, .previewZoomMax = 1550, .cassetteNameId = "UICASSDEST"},
        .streamName = "bgm074",
        .soundCommand = 0x3fa8},
    {.entry = {.iconIndex = 0xc1, .modelName = "MT20GBZ", .previewZoomMin = 700, .previewZoomMax = 1550, .cassetteNameId = "UICASSBOZN"},
        .streamName = "bgm075",
        .soundCommand = 0x3fa8},
    {.entry = {.iconIndex = 0xcd, .modelName = "MT20GBW", .previewZoomMin = 700, .previewZoomMax = 1550, .cassetteNameId = "UICASSBEWI"},
        .streamName = "bgm072",
        .soundCommand = 0x3fa8},
    {.entry = {.iconIndex = 0xd4, .modelName = "MT2K6MJ", .previewZoomMin = 700, .previewZoomMax = 1550, .cassetteNameId = "UICASSMJQ0"},
        .streamName = "bgm010",
        .soundCommand = 0x3fa8},
    {.entry = {.iconIndex = 0xdb, .modelName = "MT2K6HL", .previewZoomMin = 700, .previewZoomMax = 1550, .cassetteNameId = "UICASSHAR1"},
        .streamName = "bgm053",
        .soundCommand = 0x3fa8},
    {.entry = {.iconIndex = 0xcf, .modelName = "MT2K6NA", .previewZoomMin = 700, .previewZoomMax = 1550, .cassetteNameId = "UICASSNANA"},
        .streamName = "bgm054",
        .soundCommand = 0x3fa8},
    {.entry = {.iconIndex = 0xd9, .modelName = "MT2K6SP", .previewZoomMin = 700, .previewZoomMax = 1550, .cassetteNameId = "UICASSSPID"},
        .streamName = "bgm060",
        .soundCommand = 0x3fa8},
    {.entry = {.iconIndex = 0xda, .modelName = "MT2K6GY", .previewZoomMin = 700, .previewZoomMax = 1550, .cassetteNameId = "UICASSGLYF"},
        .streamName = "bgm092",
        .soundCommand = 0x3fa8},
    {.entry = {.iconIndex = 0xd7, .modelName = "MT2K6YA", .previewZoomMin = 700, .previewZoomMax = 1550, .cassetteNameId = "UICASSYADA"},
        .streamName = "bgm089",
        .soundCommand = 0x3fa8},
    {.entry = {.iconIndex = 0xd5, .modelName = "MT2K6YB", .previewZoomMin = 700, .previewZoomMax = 1550, .cassetteNameId = "UICASSYBLU"},
        .streamName = "bgm090",
        .soundCommand = 0x3fa8},
    {.entry = {.iconIndex = 0xd6, .modelName = "MT2K6ST", .previewZoomMin = 700, .previewZoomMax = 1550, .cassetteNameId = "UICASSSTRO"},
        .streamName = "bgm125",
        .soundCommand = 0x3fa8},
    {.entry = {.iconIndex = 0xd8, .modelName = "MT2K6HB", .previewZoomMin = 700, .previewZoomMax = 1550, .cassetteNameId = "UICASSHAR2"},
        .streamName = "bgm124",
        .soundCommand = 0x3fa8},
    {.entry = {.iconIndex = 0xc0, .modelName = "MT2K6MT", .previewZoomMin = 700, .previewZoomMax = 1550, .cassetteNameId = "UICASSSHEN"},
        .streamName = "tsm004",
        .soundCommand = 0x3fa8},
    {.entry = {.iconIndex = 0xc2, .modelName = "MT2K6SM", .previewZoomMin = 700, .previewZoomMax = 1550, .cassetteNameId = "UICASSSHAH"},
        .streamName = "bgm136",
        .soundCommand = 0x3fa8} SHEN_ARRAY_END};
#endif

#if !defined(SHENMUE_S1_SHC)
SHEN_INLINE const SHEN_ARRAY(InventoryIconAtlasRect, 254, g_inventoryIconAtlasRects) = {SHEN_ARRAY_BEGIN{3, 0, 2, 2, 4}, {2, 0, 7, 1, 8}, {2, 1, 7, 2, 8},
    {2, 2, 7, 3, 8}, {2, 3, 7, 4, 8}, {2, 0, 6, 1, 7}, {2, 1, 6, 2, 7}, {2, 3, 6, 4, 7}, {2, 0, 5, 1, 6}, {2, 1, 5, 2, 6}, {2, 2, 5, 3, 6}, {11, 4, 2, 5, 3},
    {2, 0, 4, 1, 5}, {2, 1, 4, 2, 5}, {2, 2, 4, 3, 5}, {7, 2, 4, 4, 6}, {11, 7, 1, 8, 2}, {11, 6, 1, 7, 2}, {11, 5, 1, 6, 2}, {11, 7, 3, 8, 4}, {2, 1, 3, 2, 4},
    {2, 2, 3, 3, 4}, {2, 3, 3, 4, 4}, {2, 0, 2, 1, 3}, {2, 1, 2, 2, 3}, {2, 2, 2, 3, 3}, {2, 0, 1, 1, 2}, {11, 5, 2, 6, 3}, {11, 3, 6, 4, 7}, {2, 3, 2, 4, 3},
    {11, 6, 2, 7, 3}, {11, 7, 2, 8, 3}, {11, 3, 0, 4, 1}, {2, 1, 1, 2, 2}, {2, 0, 3, 1, 4}, {11, 4, 1, 5, 2}, {2, 2, 1, 3, 2}, {2, 3, 1, 4, 2}, {2, 0, 0, 1, 1},
    {2, 1, 0, 2, 1}, {2, 2, 0, 3, 1}, {2, 3, 0, 4, 1}, {2, 4, 3, 5, 4}, {2, 5, 7, 6, 8}, {2, 6, 7, 7, 8}, {2, 7, 7, 8, 8}, {2, 6, 4, 7, 5}, {9, 0, 7, 1, 8},
    {9, 2, 7, 3, 8}, {9, 3, 7, 4, 8}, {9, 1, 3, 2, 4}, {9, 0, 6, 1, 7}, {9, 2, 6, 3, 7}, {9, 3, 6, 4, 7}, {9, 1, 2, 2, 3}, {9, 4, 7, 5, 8}, {9, 5, 7, 6, 8},
    {9, 6, 7, 7, 8}, {9, 7, 7, 8, 8}, {9, 0, 4, 1, 5}, {9, 1, 4, 2, 5}, {9, 2, 4, 3, 5}, {9, 3, 4, 4, 5}, {9, 0, 5, 1, 6}, {9, 1, 5, 2, 6}, {9, 2, 5, 3, 6},
    {9, 3, 5, 4, 6}, {9, 4, 6, 5, 7}, {9, 5, 6, 6, 7}, {9, 6, 6, 7, 7}, {9, 3, 1, 4, 2}, {9, 4, 5, 5, 6}, {9, 5, 5, 6, 6}, {9, 6, 5, 7, 6}, {9, 1, 1, 2, 2},
    {9, 4, 4, 5, 5}, {9, 5, 4, 6, 5}, {9, 6, 4, 7, 5}, {9, 3, 3, 4, 4}, {9, 7, 4, 8, 5}, {9, 3, 2, 4, 3}, {9, 7, 6, 8, 7}, {9, 7, 5, 8, 6}, {10, 1, 3, 2, 4},
    {10, 0, 3, 1, 4}, {9, 1, 0, 2, 1}, {10, 1, 7, 2, 8}, {11, 0, 0, 1, 1}, {10, 3, 7, 4, 8}, {10, 0, 6, 1, 7}, {10, 1, 6, 2, 7}, {10, 3, 5, 4, 6},
    {10, 2, 5, 3, 6}, {10, 0, 5, 1, 6}, {10, 2, 6, 3, 7}, {10, 1, 5, 2, 6}, {9, 7, 1, 8, 2}, {10, 2, 7, 3, 8}, {10, 3, 6, 4, 7}, {10, 3, 4, 4, 5},
    {9, 5, 1, 6, 2}, {9, 4, 1, 5, 2}, {10, 5, 4, 6, 5}, {10, 6, 4, 7, 5}, {9, 6, 1, 7, 2}, {10, 2, 4, 3, 5}, {9, 5, 3, 6, 4}, {9, 4, 3, 5, 4}, {9, 4, 0, 5, 1},
    {9, 6, 3, 7, 4}, {9, 7, 3, 8, 4}, {9, 4, 2, 5, 3}, {9, 2, 0, 3, 1}, {9, 3, 0, 4, 1}, {9, 6, 0, 7, 1}, {9, 7, 0, 8, 1}, {9, 5, 0, 6, 1}, {11, 7, 7, 8, 8},
    {10, 4, 6, 5, 7}, {9, 6, 2, 7, 3}, {10, 0, 2, 1, 3}, {10, 0, 4, 1, 5}, {10, 6, 7, 7, 8}, {10, 7, 7, 8, 8}, {10, 1, 4, 2, 5}, {10, 4, 7, 5, 8},
    {10, 5, 7, 6, 8}, {10, 5, 6, 6, 7}, {10, 4, 4, 5, 5}, {11, 2, 2, 3, 3}, {11, 3, 2, 4, 3}, {11, 0, 1, 1, 2}, {11, 1, 1, 2, 2}, {11, 2, 1, 3, 2},
    {11, 3, 1, 4, 2}, {10, 6, 6, 7, 7}, {10, 7, 6, 8, 7}, {10, 4, 5, 5, 6}, {9, 4, 0, 5, 1}, {9, 7, 2, 8, 3}, {10, 2, 3, 3, 4}, {10, 5, 5, 6, 6},
    {10, 6, 5, 7, 6}, {10, 7, 5, 8, 6}, {10, 1, 2, 2, 3}, {10, 3, 2, 4, 3}, {10, 0, 1, 1, 2}, {11, 5, 5, 6, 6}, {11, 6, 5, 7, 6}, {11, 4, 6, 5, 7},
    {11, 5, 6, 6, 7}, {11, 6, 6, 7, 7}, {11, 7, 6, 8, 7}, {11, 4, 5, 5, 6}, {10, 3, 1, 4, 2}, {9, 0, 1, 1, 2}, {10, 0, 0, 1, 1}, {10, 4, 0, 5, 1},
    {10, 5, 0, 6, 1}, {10, 1, 0, 2, 1}, {11, 3, 3, 4, 4}, {10, 3, 0, 4, 1}, {9, 1, 7, 2, 8}, {10, 4, 3, 5, 4}, {10, 5, 3, 6, 4}, {10, 6, 3, 7, 4},
    {10, 7, 3, 8, 4}, {10, 5, 2, 6, 3}, {10, 4, 2, 5, 3}, {10, 6, 2, 7, 3}, {10, 7, 1, 8, 2}, {10, 4, 1, 5, 2}, {10, 5, 1, 6, 2}, {10, 6, 1, 7, 2},
    {10, 6, 0, 7, 1}, {10, 7, 0, 8, 1}, {11, 0, 7, 1, 8}, {11, 1, 7, 2, 8}, {11, 2, 7, 3, 8}, {11, 3, 7, 4, 8}, {11, 0, 6, 1, 7}, {11, 1, 6, 2, 7},
    {11, 3, 5, 4, 6}, {11, 2, 5, 3, 6}, {10, 7, 4, 8, 5}, {11, 1, 2, 2, 3}, {11, 0, 2, 1, 3}, {11, 0, 4, 1, 5}, {11, 1, 4, 2, 5}, {11, 2, 4, 3, 5},
    {11, 3, 4, 4, 5}, {9, 1, 6, 2, 7}, {2, 2, 6, 3, 7}, {2, 3, 5, 4, 6}, {2, 4, 7, 5, 8}, {2, 4, 6, 5, 7}, {2, 5, 6, 6, 7}, {2, 6, 6, 7, 7}, {2, 7, 6, 8, 7},
    {2, 4, 5, 5, 6}, {2, 5, 5, 6, 6}, {2, 6, 5, 7, 6}, {2, 7, 5, 8, 6}, {2, 4, 4, 5, 5}, {2, 5, 4, 6, 5}, {2, 5, 3, 6, 4}, {2, 6, 3, 7, 4}, {2, 7, 3, 8, 4},
    {2, 4, 2, 5, 3}, {2, 5, 2, 6, 3}, {2, 6, 2, 7, 3}, {2, 7, 2, 8, 3}, {2, 4, 1, 5, 2}, {2, 5, 1, 6, 2}, {2, 6, 1, 7, 2}, {2, 7, 1, 8, 2}, {2, 4, 0, 5, 1},
    {2, 5, 0, 6, 1}, {2, 6, 0, 7, 1}, {2, 7, 0, 8, 1}, {2, 7, 4, 8, 5}, {11, 0, 5, 1, 6}, {11, 2, 6, 3, 7}, {11, 1, 5, 2, 6}, {11, 0, 3, 1, 4},
    {11, 1, 3, 2, 4}, {11, 2, 3, 3, 4}, {11, 7, 5, 8, 6}, {11, 4, 4, 5, 5}, {11, 5, 4, 6, 5}, {11, 6, 4, 7, 5}, {11, 7, 4, 8, 5}, {11, 4, 3, 5, 4},
    {11, 5, 3, 6, 4}, {11, 6, 3, 7, 4}, {11, 4, 0, 5, 1}, {11, 5, 0, 6, 1}, {11, 6, 0, 7, 1}, {11, 7, 0, 8, 1}, {9, 2, 1, 3, 2}, {9, 2, 2, 3, 3},
    {9, 0, 0, 1, 1}, {9, 2, 3, 3, 4}, {9, 0, 3, 1, 4}, {9, 0, 2, 1, 3}, {7, 0, 6, 2, 8}, {7, 2, 6, 4, 8}, {7, 4, 6, 6, 8}, {7, 0, 4, 2, 6}, {7, 6, 6, 8, 8},
    {7, 4, 4, 6, 6}, {7, 6, 4, 8, 6}, {4, 0, 0, 2, 2}, {4, 0, 4, 2, 6} SHEN_ARRAY_END};
#endif


#endif
