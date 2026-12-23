#pragma once

#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2
#ifdef __cplusplus
#include "common/math.hpp"
#include "common/types.hpp"

namespace shenmue {
namespace s2 {
struct MT7Model;
extern "C" {
#else
#include "s2/npc_data_dc.h"
typedef struct MT7Model MT7Model;
typedef struct Vector2 {
    float x, y;
} Vector2;
#endif

typedef struct AuthoredUnit {
    const char *model;
    const Vector2 *const *paths;
    int areaIndex;
} AuthoredUnit;

typedef struct MazeAuthoredObject {
    shen_name name;
    const char *resource;
    MT7Model *model;
    unsigned int flags;
} MazeAuthoredObject;

typedef struct MazeAuxiliaryModel {
    shen_name area;
    const char *name;
} MazeAuxiliaryModel;

extern const char mazePackageKmz4[];
extern const char mazePackageKmz3[];
extern const char mazePackageKmz2[];
extern const char mazePackageKmz1[];
extern const char mazePackageQte[];
extern const char mazeEndName[];
extern const char mazeMarkerDummyName[];
extern const char *mazeMapNames[6];
extern const char *mazeMarkerNames[6];
extern const char *mazeTerrainNames[2];
extern const char *mazeRoadNames[24];
extern const char *mazeMediumNames[36];
extern const AuthoredUnit authoredUnits[63];
extern const char mazeMapFileFormat[];
extern const char mazeUnitAreaFile[];
extern const char mazeForestTableFile[];
extern const char mazeWoodTableFile[];
extern const char mazeRockTableFile[];
extern const char mazeRoadFileFormat[];
extern const char mazeUnitFileFormat[];
extern const char mazeSceneDirectory[];
extern const char mazeRoadAliasPrefix[];
extern const char mazeMarkerFileFormat[];

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
extern const char *mazeAuxiliaryModelNames[13];
#else
extern MazeAuxiliaryModel mazeAuxiliaryModelTable[13];
#if SHENMUE_S2_GCC295
typedef struct MazeAuxiliaryPosition {
    shen_name area;
    Vector3 point;
} MazeAuxiliaryPosition;
extern MazeAuxiliaryPosition mazeAuxiliaryPositions[];
#endif
#endif
extern MazeAuthoredObject g_mazeAuthoredObjects[];
extern const char *mazeTreeNames[9];
extern const char mazeResourceNameFormat[];
extern const char mazeTreeFileFormat[];
extern const char mazeModelEndName[];
extern const char mazeHangingUnitArchName[];
extern const char mazeHangingUnitStoneName[];

#ifdef __cplusplus
}
} // namespace s2
} // namespace shenmue
#endif
#endif
