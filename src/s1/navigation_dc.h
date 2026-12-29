#pragma once
#ifndef SHENMUE_S1_NAVIGATION_HPP
#define SHENMUE_S1_NAVIGATION_HPP
#include "shenmue_dc.h"
#include "common/math_dc.h"

struct NavNamedPoint {
    Vector3 position;
    int32_t yaw;
    uint32_t code;
};
#include "common/types_dc.h"
#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

#define NAVIGATION_ALLOCATOR ((shen_name)(SHEN_NAME4('P', 'C', ' ', ' ')))
struct NavAnchorPoint {
    float x;
    float y;
    float z;
    float radius;
};

struct NavRegionControlPoint {
    Vector3 position;
    float radius;
    uint32_t regionId;
    uint32_t flags;
    Vector3 origin;
    int32_t yaw;
};

struct NavQuad {
    SHEN_ARRAY(Vector2, 4, vertices);
};

struct NavTriangle {
    float centerY;
    NavQuad quad;
};

struct NavCircle {
    Vector3 center;
    float radius;
};

struct NavSectionBinding {
    int32_t count;
    void *data;
};

struct NavRegion {
    uint32_t id;
    uint32_t active;
    Vector3 origin;
    int32_t yaw;
    NavSectionBinding anchors;
    NavSectionBinding controlPoints;
    NavSectionBinding namedCircles;
    NavSectionBinding movementRanges;
    NavSectionBinding includePolygons;
    NavSectionBinding includeCircles;
    NavSectionBinding excludePolygons;
    NavSectionBinding excludeCircles;
    SHEN_ARRAY(NavSectionBinding, 3, auxiliarySections);
    NavAnchorPoint *activeAnchors;
    NavAnchorPoint *transformedAnchors;
    NavRegion *next;
};

struct NavRawSection {
    uint32_t name;
    uint32_t nextOffset;
    int32_t count;
};

extern const SHEN_ARRAY(uint32_t, 11, kNavSectionNames);
extern NavRegion *g_navRegionListHead;
extern const SHEN_BYTE *g_navigationCollisionDataTable;
extern int32_t g_navigationRegionCount;
extern const NavQuad *g_currentNavTriangle;

void navRebuildTransformFor(NavRegion *region);
void navRebuildWorldGeometry(NavRegion *region);
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
extern NavRegion *g_currentNavRegion;
NavRegion *navBeginRegion();
NavRegion *navNextRegion();
bool IsPointInsideNavCircle(const Vector3 *point, const NavCircle *circle);

#endif
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO

struct NavSteeringProbe {
    SHEN_BYTE retained00[0x14];
    NavAnchorPoint *anchor;
    SHEN_BYTE retained18[4];
};

struct NavCubicAxis {
    float value[4];
    float secondDerivative[4];
};
struct NavCubicPath {
    NavCubicAxis axis[3];
    float distance[4];
};

extern NavCubicPath g_navigationCubicPath;
void navBuildCubicAxisCoefficients(NavCubicAxis *axis, const float *knots);
void navBuildCubicCoefficients(NavCubicAxis *axes, const float *knots, int32_t count);
void navParameterizeCubicPath(NavCubicPath *path, float *length);
void navInitializeCubicPath(const Vector3 *points);
int32_t navEvaluateCubicPath(Vector3 *output, float distance, float offset);
extern NavSteeringProbe g_navigationSteeringProbes[3];
extern NavAnchorPoint g_navigationSteeringAnchors[3];
void navInitializeSteeringProbes();
extern int32_t g_skipNavRegionFiltering;
void navEnableRegionFilterBypass();
void navDisableRegionFilterBypass();
extern int32_t g_navigationRegionsReady;
void navInitializeRegions(void *mapInfo);
bool navHasRegionData();
int32_t navBindRegionSectionsById(NavRegion *region, uint32_t regionId);
NavRegion *navCreateRegion(uint32_t regionId, const Vector3 *origin, int32_t yaw, uint32_t active);
bool IsPointInsideTransformedNavCircle(const Vector3 *origin, int32_t yaw, const NavCircle *circle, const Vector3 *point);
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
bool navHasRegionData();
extern int32_t g_skipNavRegionFiltering;
int32_t navGetRegionFilterBypass();
extern int32_t g_navigationRegionsReady;
void navInitializeRegions(void *mapInfo);
int32_t navBindRegionSectionsById(NavRegion *region, uint32_t regionId);
NavRegion *navCreateRegion(uint32_t regionId, const Vector3 *origin, int32_t yaw, uint32_t active);
#endif
void navUpsertRegionTransform(uint32_t previousRegionId, uint32_t regionId, const Vector3 *origin, int32_t yaw, uint32_t flags);
void navUpdateRegionsFromControlPoints();
bool IsPointInsideTriXZ_YBand(const Vector3 *point, const NavTriangle *triangle);
bool navIsPointInsideRegion(const NavRegion *region, const Vector3 *point);

#if SHENMUE_IS_DC && (SHENMUE_IS_S1 || SHENMUE_IS_DEMO)
typedef struct NavPolylineCursor {
    int8_t state;
    int8_t mode;
    const Vector3 *first;
    const Vector3 *last;
    const Vector3 *base;
    const Vector3 *segment;
    const Vector3 *previous;
    Vector3 position;
    float distance;
    float offset;
    const Vector3 *savedSegment;
    const Vector3 *savedPrevious;
    float step;
    float savedOffset;
} NavPolylineCursor;
#endif

#endif
