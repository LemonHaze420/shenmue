#ifndef SHENMUE_S2_NPC_OBSTRUCTION_DC_H
#define SHENMUE_S2_NPC_OBSTRUCTION_DC_H

typedef unsigned int shen_name;
typedef struct Vector3 {
    float x, y, z;
} Vector3;
typedef struct NpcAreaRestriction {
    shen_name name;
    Vector3 center;
    float radius;
} NpcAreaRestriction;
typedef struct NpcRouteLiveEntry {
    shen_name name;
    void *node;
    unsigned char retained08[0x0c];
    struct NpcRouteLiveEntry *next;
    unsigned char retained18[0x08];
    struct {
        unsigned char retained00[0x78];
        unsigned long flags;
    } stateContext;
    unsigned char retained9c[0x38];
    Vector3 savedSplinePosition;
    unsigned char retainede0[0x24];
    unsigned long targetYaw;
    unsigned char retained108[0x1a4];
    struct NpcRouteLiveEntry *areaPointPrevious, *areaPointNext;
    unsigned char retained2b4[0x24];
    unsigned long flags;
    unsigned char retained2dc[0x90];
    Vector3 localPosition, worldPosition;
    unsigned char retained384[0x18];
    Vector3 streamCenter;
    float streamRadius;
} NpcRouteLiveEntry;

typedef char NpcObstructionLayout0[sizeof(NpcAreaRestriction) == 0x14 ? 1 : -1];
typedef char NpcObstructionLayout1[(int)&((NpcRouteLiveEntry *)0)->stateContext.flags == 0x98 ? 1 : -1];
typedef char NpcObstructionLayout2[(int)&((NpcRouteLiveEntry *)0)->targetYaw == 0x104 ? 1 : -1];
typedef char NpcObstructionLayout3[(int)&((NpcRouteLiveEntry *)0)->flags == 0x2d8 ? 1 : -1];
typedef char NpcObstructionLayout4[(int)&((NpcRouteLiveEntry *)0)->streamRadius == 0x3a8 ? 1 : -1];

extern Vector3 npcPlayerPosition __asm__("__Q27shenmue2s2.npcPlayerPosition");
extern float npcPlayerRadius __asm__("__Q27shenmue2s2.npcPlayerRadius");
extern Vector3 npcRouteOrigin __asm__("__Q27shenmue2s2.npcRouteOrigin");
extern NpcRouteLiveEntry *npcCrowdHead __asm__("__Q27shenmue2s2.npcCrowdHead");
extern NpcRouteLiveEntry *npcCrowdBookmark __asm__("__Q27shenmue2s2.npcCrowdBookmark");

unsigned long ArcTan2Fixed(float y, float x) __asm__("_ArcTan2Fixed__Q37shenmue2dc3sdkff");
float CalculatePlanarMagnitude(float x, float z) __asm__("_CalculatePlanarMagnitude__7shenmueff");
void PushUnitMatrix(void) __asm__("_PushUnitMatrix__Q27shenmue12matrix_stackv");
void SetViewMatrixFromEuler(long rotationX, long rotationY, long rotationZ) __asm__("_SetViewMatrixFromEuler__Q27shenmue9Matrix4x4lll");
void TranslateInverseVector(const Vector3 *translation) __asm__("_TranslateInverseVector__Q27shenmue12matrix_stackPCQ27shenmuet8Vector3T1Zf");
int PopCurrentMatrix(long count) __asm__("_PopCurrentMatrix__Q27shenmue2s2l");
long GetNpcAreaRestrictionCount(void) __asm__("_GetNpcAreaRestrictionCount__Q27shenmue2s2v");
NpcAreaRestriction *GetNpcAreaRestriction(shen_name name, unsigned long index) __asm__("_GetNpcAreaRestriction__Q27shenmue2s2UlUl");
long TestNpcForwardCylinder(Vector3 position, short angle, float radius, float length)
    __asm__("_TestNpcForwardCylinder__Q27shenmue2s2GQ27shenmuet8Vector3T1Zfsff");
long QueryNpcDoorObstruction(NpcRouteLiveEntry *entry);
long QueryNpcMoveObstruction(NpcRouteLiveEntry *entry, const Vector3 *target, short angle, float probeRadius, float probeLength);

#endif
