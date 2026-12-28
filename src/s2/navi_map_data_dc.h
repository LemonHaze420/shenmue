#pragma once

#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2
#ifdef __cplusplus
namespace shenmue {
namespace s2 {
extern "C" {
#endif

typedef struct NativeNaviMapConfig {
    short itemId, floorDefinition;
    float scale, originX, originZ;
    const char * SHENMUE_DC_PTR32 spriteStem;
} NativeNaviMapConfig;
typedef char NativeNaviMapConfigSizeCheck[sizeof(NativeNaviMapConfig) == 0x14 ? 1 : -1];

typedef struct NativeNaviFloorImage {
    short x, z, width, textureIndex;
    unsigned long long floorMask;
} NativeNaviFloorImage;
typedef struct NativeNaviFloorDefinition {
    const char *filename;
    int imageCount;
    const NativeNaviFloorImage * SHENMUE_DC_PTR32 images;
    unsigned long long floorMask;
} NativeNaviFloorDefinition;
typedef char NativeNaviFloorImageCheck[sizeof(NativeNaviFloorImage) == 0x10 ? 1 : -1];
typedef char NativeNaviFloorDefinitionCheck[sizeof(NativeNaviFloorDefinition) == 0x14 ? 1 : -1];

typedef struct NativeNaviFolderEntry {
    short itemId, textureSize;
    struct {
        float x, y;
    } offset;
    const char * SHENMUE_DC_PTR32 label, * SHENMUE_DC_PTR32 secondaryLabel;
    unsigned short flags, retained16;
} NativeNaviFolderEntry;
typedef struct NativeNaviFolderPage {
    unsigned int area;
    float scaleX, scaleY;
    const NativeNaviFolderEntry * SHENMUE_DC_PTR32 entries;
    float originX, originY;
    const char * SHENMUE_DC_PTR32 sprite, * SHENMUE_DC_PTR32 label, * SHENMUE_DC_PTR32 secondaryLabel;
} NativeNaviFolderPage;
typedef char NativeNaviFolderEntrySizeCheck[sizeof(NativeNaviFolderEntry) == 0x18 ? 1 : -1];
typedef char NativeNaviFolderPageSizeCheck[sizeof(NativeNaviFolderPage) == 0x24 ? 1 : -1];

extern const NativeNaviFloorDefinition nativeNaviFloorDefinitions[6];
extern const NativeNaviMapConfig nativeNaviMapConfigs[32];
extern const char naviBackgroundSprite[], naviMapSuffix[], naviSpriteDirectory[];
extern const int nativeNaviFolderCounts[3];
extern const NativeNaviFolderPage nativeNaviFolderPages[3];

#ifdef __cplusplus
}
} // namespace s2
} // namespace shenmue
#endif
#endif
