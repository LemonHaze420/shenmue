#if !defined(__cplusplus) && !defined(SHENMUE_S1_COLLISION_HPP)
#define SHENMUE_S1_COLLISION_HPP
#include "shenmue_dc.h"
#include "common/math_dc.h"

struct PathConstraintState {
    Vector2 position;
    Vector2 tangent;
    Vector2 velocity;
    float time;
};

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "common/types_dc.h"
#if SHENMUE_IS_S1
SHEN_INLINE constexpr uint32_t kCollisionArcTanConstants[15] = {0x401a827a, 0x3ed413cd, 0x3f490fdb, 0x40c90fdb, 0x2edbe6ff, 0x4622f983, 0x3f000000, 0xbeaaaaab,
    0x3e4ccccd, 0xbe124925, 0x3de38e39, 0xbdba2e8c, 0x3d9d89d9, 0xbd888888, 0x3d70f0f1};
#else
SHEN_INLINE constexpr uint32_t kCollisionArcTanConstants[14] = {0x401a827a, 0x3ed413cd, 0x3f490fdb, 0x40c90fdb, 0xbeaaaaab, 0x3e4ccccd, 0xbe124925, 0x3de38e39,
    0xbdba2e8c, 0x3d9d89d9, 0xbd888888, 0x3d70f0f1, 0x4622f983, 0x3f000000};
#endif

struct MapQueryRecordPredicate {
    int32_t (*accept)(MapQueryRecordPredicate *, const void *);
};
uint16_t COLS_ArcTanFixed(float value);
uint16_t COLS_ArcTan2Fixed(float first, float second);
int32_t COLS_IntersectCircleExit(float separation, const Vector2 *direction, const Vector2 *offset, CollisionSweepResult *result);
void COLS_TestRayStripEdges(void *query, SHEN_CONST CollisionQueryLine *strip);
void COLS_TestSweptCircleLineUnchecked(void *query, const void *line);
void COLS_TestSweptCircleLineSquaredRadius(float radiusSquared, void *query, const void *line);
void COLS_TestSweptCirclePolylineScalar(void *query, const void *polyline);
int32_t COLS_TestCirclePolylineScalar(const void *circle, const void *polyline);
float COLS_GetTriangleSignedArea(const Vector2 *triangle, CollisionQueryLine *degenerateLine);
float COLS_GetParallelogramSignedArea(SHEN_CONST CollisionParallelogram *box, CollisionQueryLine *degenerateLine);
int32_t COLS_IsPolygonCollinear(const void *polygon);
void COLS_GetCollinearPolygonEndpoints(const void *polygon, CollisionQueryLine *line);
struct CollisionLineQuery {
    int32_t mode;
    Vector2 end;
    Vector2 start;
};


struct CollisionQueryVectorState {
    uint32_t enabled;
    Vector4 vector;
};
union CollisionQueryVectorStorage {
    CollisionLineQuery line;
    CollisionQueryVectorState query;
};


extern CollisionQueryVectorStorage g_collisionQueryVectorStorage;
#define g_collisionPolylineHit (g_collisionQueryVectorStorage.line)
#define g_collisionQueryVectorEnabled (g_collisionQueryVectorStorage.query.enabled)
#define g_collisionQueryVector (g_collisionQueryVectorStorage.query.vector)

struct CollisionPointQueryOutputs {
    void *value4;
    void *value8;
    void *valueC;
    void *value10;
};

SHEN_INLINE constexpr float kCollisionHeightMissing = -10000.0f;
SHEN_INLINE constexpr float kCollisionHeightLinearPlane = 10001.0f;
SHEN_INLINE constexpr float kCollisionHeightConstantPlane = 10002.0f;
SHEN_INLINE constexpr float kCollisionHeightPlaneUpperBoundary = 10000.0f;
SHEN_INLINE constexpr float kCollisionHeightPlaneLowerBoundary = -10000.0f;
int32_t COLS_FindHighestFlatHeight(const Vector3 *point, float radius, float *outY);
int32_t COLS_FindHighestSlopedHeight(const Vector3 *point, float radius, float *outY);
float COLS_GetSlopedHeightDelta(const Vector3 *position, float heightOffset);
void EvaluatePathAtTime(const PathConstraintState *path, float time, Vector3 *output);
void ComputePathCurveNormal(const Vector2 *curve, const Vector3 *position, Vector3 *normal);
void ComputePathSphereNormal(const Vector3 *sphere, const Vector3 *position, Vector3 *normal);
void ReflectPathVelocity(const Vector3 *normal, const Vector3 *velocity, float restitution, Vector3 *output);
void ApplyPathCurveConstraint(PathConstraintState *path, const Vector2 *curve);
float SolvePathQuadratic(float a, float b, float c);
int32_t IsPointOutsidePathSphere(const Vector3 *sphere, const PathConstraintState *path);
void ProjectPointOutOfPathSphere(PathConstraintState *path, const Vector2 *curve, const Vector3 *sphere);

float ComputeDistanceToPathCurve(const PathConstraintState *path, const Vector2 *curve);
float ComputeDistanceToPathSphere(const PathConstraintState *path, const Vector3 *sphere);
float CalculatePathHeight(const PathConstraintState *path, const Vector2 *curve);
bool COLS_UpdatePathWithConstraints(PathConstraintState *path, int32_t *statusBits, const Vector2 *curves, const Vector3 *spheres);

int32_t ExecuteMathFnWrapper(const CollisionLineQuery *query, const uint8_t *mask);
void CopyAndClearCollisionMaskBit(uint8_t *destination, const uint8_t *source, int32_t bit);
int32_t ctrlCheckColi(const Vector3 *start, const Vector3 *end, float radius, const uint8_t *mask);
int32_t CalculateVectorDistanceAndExecuteMathFn(const Vector3 *start, const Vector3 *end, float radius, const uint8_t *mask);
typedef void (*CollisionSweepIntersection)(void *, const void *);
#define COLLISION_SWEEP_INTERSECTION(name) void COLS_Test##name(void *query, const void *shape);
COLLISION_SWEEP_INTERSECTION(RayPoint)
COLLISION_SWEEP_INTERSECTION(RayLine)
COLLISION_SWEEP_INTERSECTION(RayPolyline)
COLLISION_SWEEP_INTERSECTION(RayCircle)
COLLISION_SWEEP_INTERSECTION(RayTriangle)
COLLISION_SWEEP_INTERSECTION(RayParallelogram)
COLLISION_SWEEP_INTERSECTION(RayPolygon)
COLLISION_SWEEP_INTERSECTION(SweptCirclePoint)
COLLISION_SWEEP_INTERSECTION(SweptCircleLine)
COLLISION_SWEEP_INTERSECTION(SweptCirclePolyline)
COLLISION_SWEEP_INTERSECTION(SweptCircleCircle)
COLLISION_SWEEP_INTERSECTION(SweptCircleTriangle)
COLLISION_SWEEP_INTERSECTION(SweptCircleParallelogram)
COLLISION_SWEEP_INTERSECTION(SweptCirclePolygon)
COLLISION_SWEEP_INTERSECTION(AlternateRayPoint)
COLLISION_SWEEP_INTERSECTION(AlternateRayLine)
COLLISION_SWEEP_INTERSECTION(AlternateRayPolyline)
COLLISION_SWEEP_INTERSECTION(AlternateRayCircle)
COLLISION_SWEEP_INTERSECTION(AlternateRayTriangle)
COLLISION_SWEEP_INTERSECTION(AlternateRayParallelogram)
COLLISION_SWEEP_INTERSECTION(AlternateRayPolygon)
COLLISION_SWEEP_INTERSECTION(AlternateSweptCirclePoint)
COLLISION_SWEEP_INTERSECTION(AlternateSweptCircleLine)
COLLISION_SWEEP_INTERSECTION(AlternateSweptCirclePolyline)
COLLISION_SWEEP_INTERSECTION(AlternateSweptCircleCircle)
COLLISION_SWEEP_INTERSECTION(AlternateSweptCircleTriangle)
COLLISION_SWEEP_INTERSECTION(AlternateSweptCircleParallelogram)
COLLISION_SWEEP_INTERSECTION(AlternateSweptCirclePolygon)
#undef COLLISION_SWEEP_INTERSECTION
void COLS_SweptQueryNullsub(void *query, const void *shape);
extern const CollisionSweepIntersection kCollisionSweepIntersections[2][18];
#define TASK_MRGN ((shen_name)(SHEN_NAME4('M', 'R', 'G', 'N')))
#define TASK_iCLT ((shen_name)(SHEN_NAME4('i', 'C', 'L', 'T')))
#define COLLISION_COLI ((shen_name)(SHEN_NAME4('C', 'O', 'L', 'I')))
#define COLLISION_HGHT ((shen_name)(SHEN_NAME4('H', 'G', 'H', 'T')))
#define COLLISION_EVNT ((shen_name)(SHEN_NAME4('E', 'V', 'N', 'T')))
#define COLLISION_UNDU ((shen_name)(SHEN_NAME4('U', 'N', 'D', 'U')))
#define COLLISION_SOND ((shen_name)(SHEN_NAME4('S', 'O', 'N', 'D')))
#define COLLISION_PROP ((shen_name)(SHEN_NAME4('P', 'R', 'O', 'P')))

struct MapInfoSubchunk {
    shen_name token;
    int32_t size;
};

struct MapQuerySet {
    MapInfoSubchunk *collision;
    uint32_t collisionSize;
    MapInfoSubchunk *height;
    uint32_t heightSize;
    MapInfoSubchunk *event;
    uint32_t eventSize;
    MapInfoSubchunk *undo;
    uint32_t undoSize;
    MapInfoSubchunk *sound;
    uint32_t soundSize;
    MapInfoSubchunk *property;
    uint32_t propertySize;
    uint32_t *sectionOffsetTable;
};

struct MapQueryRuntimeEntry {
    uint32_t name;
    MapQuerySet *querySet;
};





extern const SHEN_ARRAY(Vector2, 4, kPathConstraintCurves);
extern const SHEN_ARRAY(Vector3, 4, kPathConstraintSpheres);

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/hlib_dc.h"
#include "common/math_dc.h"
#endif

enum CollisionQueryMode SHEN_ENUM_BASE(int32_t) {
    CQ_Point = 0,
    CQ_Line = 1,
    CQ_Polyline = 2,
    CQ_Circle = 3,
    CQ_Triangle = 4,
    CQ_Parallelogram = 5,
    CQ_Polygon = 6,
    CQ_Strip = 7,
    CQ_Capsule = 8,
    CQ_Unknown9 = 9,
    CQ_Unknown10 = 10,
    CQ_Quad = 11
};

struct CollisionQueryLine {
    Vector2 end;
    Vector2 start;
    float width;
};

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
struct CollisionSegment {
    Vector2 end;
    Vector2 start;
};
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
struct CollisionCircle {
    float radius;
    Vector2 center;
};
#endif

struct CollisionParallelogram {
    Vector2 origin;
    Vector2 edgeA;
    Vector2 edgeB;
};

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
struct CollisionBounds {
    Vector2 minimum;
    Vector2 maximum;
};

struct CollisionCircle {
    float radius;
    Vector2 center;
};
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
struct CollisionPolygon {
    uint32_t count;
    Vector2 vertices[4];
};
struct CollisionBounds {
    Vector2 minimum;
    Vector2 maximum;
};
#endif

struct CollisionSweepFlags {
    uint32_t result : 3;
    uint32_t hitRecordRequested : 1;
    uint32_t alternate : 1;
    uint32_t retained : 27;
};
struct CollisionSweepResult {
    CollisionSweepFlags flags;
    float fraction;
    int32_t hitRecord;
};

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#define CRQ_U
#define CRQ_U1
#define CRQ_U1_BEGIN
#define CRQ_U1_END
#define CRQ_U_BEGIN
#define CRQ_U_END
struct CollisionRayQuery {
    int32_t type;
    Vector2 direction;
    CollisionSweepResult result;
    Vector2 position;
};
#define CCSQ_U
#define CCSQ_U1
struct CollisionCircleSweepQuery {
    int32_t type;
    Vector2 direction;
    CollisionSweepResult result;
    float width;
    Vector2 position;
};

int32_t COLS_EncodeSweepContact(float directionX, float directionY, float offsetX, float offsetY);
int32_t COLS_IntersectCircleEntry(float separation, const Vector2 *direction, const Vector2 *offset, CollisionSweepResult *result);

struct CollisionQuery {
    int32_t mode;
    union CollisionQueryShape {
        Vector2 point;
        CollisionQueryLine line;
        CollisionCircle circle;
        Vector2 triangle[3];
        CollisionParallelogram parallelogram;
        struct {
            int32_t count;
            Vector2 vertices[4];
        } polygon;
        CollisionRayQuery extended9;
        CollisionCircleSweepQuery extended10;
    } shape;
};
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
#define CRQ_U u.
#define CRQ_U1 u1.
#define CRQ_U1_BEGIN u1 = {.
#define CRQ_U1_END }
#define CRQ_U_BEGIN u = {.
#define CRQ_U_END }
struct CollisionRayQuery {
    union {
        int32_t retained00;
        int32_t type;
    } u;
    Vector2 direction;
    union {
        SHEN_BYTE retained0c[0xc];
        CollisionSweepResult result;
    } u1;
    Vector2 position;
};
#define CCSQ_U u.
#define CCSQ_U1 u1.
struct CollisionCircleSweepQuery {
    union {
        int32_t retained00;
        int32_t type;
    } u;
    Vector2 direction;
    union {
        SHEN_BYTE retained0c[0xc];
        CollisionSweepResult result;
    } u1;
    float width;
    Vector2 position;
};

struct CollisionQuery {
    int32_t mode;
    union {
        Vector2 point;
        CollisionQueryLine line;
        CollisionCircle circle;
        CollisionParallelogram parallelogram;
        Vector2 triangle[3];
        CollisionPolygon polygon;
        CollisionRayQuery extended9;
        CollisionCircleSweepQuery extended10;
        SHEN_BYTE retained04[0x24];
    } shape;
};
#endif

struct AuxiliaryCollisionRecord {
    uint16_t kind;
    SHEN_BYTE retained02[2];
    uint32_t flags04;
    uint32_t flags08;
    uint32_t flags0c;
    float distance;
    CollisionQuery shape;
};

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
enum { kAuxiliaryCollisionCapacity = 16 };
extern AuxiliaryCollisionRecord g_auxiliaryCollisionRecords[kAuxiliaryCollisionCapacity];
extern int32_t g_auxiliaryCollisionCount;
extern int32_t g_auxiliaryCollisionIndex;

#define CCW_U
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
enum { kAuxiliaryCollisionCapacity = 32 };
extern uint32_t g_skipAuxiliaryCollisionRefresh;
void COLS_RefreshAuxiliaryCollisionShapes();
void COLS_CollectCycleCollisionShapes(Character *character);
void COLS_CollectIntersectionCollisionShapes();
void COLS_CollectCharacterCollisionShapes();
extern AuxiliaryCollisionRecord g_auxiliaryCollisionRecords[kAuxiliaryCollisionCapacity];
extern int32_t g_auxiliaryCollisionCount;
extern int32_t g_auxiliaryCollisionIndex;
struct MapQueryGridHeader {
    uint32_t retained00;
    int32_t cellIndexOffset;
    int32_t cellCount;
    int32_t width;
    int32_t height;
    float minX;
    SHEN_BYTE retained18[8];
    float zOrigin;
    float spanX;
    float spanZ;
    float cellSizeX;
    float cellSizeZ;
    float borderMargin;
};

SHEN_INLINE constexpr float kCollisionGridEpsilon = 1.1920929e-07f;
struct MapQueryGridBinding {
    const MapQueryGridHeader *header;
    const int32_t *cellOffsets;
    const int32_t *entries;
};

extern MapQueryGridBinding g_collisionGridBindings[6];
extern uint32_t g_collisionTransformEnabled;
extern Matrix4x4 g_collisionTransform;
void COLS_ApplyParentQueryTransform(SHEN_CONST CharacterNode *node);
int32_t COLS_BindQueryGrids(const int32_t *offsets);
int32_t COLS_SelectMapQuerySection(int32_t section);
void COLS_NormalizeQuery(void *destination, const void *source);
void COLS_GetQueryBounds(const void *query, Vector2 *minimum, Vector2 *maximum);
void COLS_OrderQueryBounds(Vector2 *minimum, Vector2 *maximum);
void COLS_GetParallelogramBounds(SHEN_CONST CollisionParallelogram *box, CollisionBounds *bounds);
void COLS_BuildStripParallelogram(const CollisionQueryLine *line, CollisionParallelogram *box);
void COLS_GetDegeneratePolygonBounds(const void *polygon, CollisionBounds *bounds);
void COLS_GetPolylineBounds(const void *polyline, CollisionBounds *bounds);
void COLS_GetPolygonBounds(const void *polygon, CollisionBounds *bounds);
void COLS_GetPolylineBoundsScalar(const void *polyline, CollisionBounds *bounds);
int32_t COLS_TestPolylinePointScalar(const void *polyline, const void *point);
int32_t COLS_TestStripPolylineScalar(const void *strip, const void *polyline);
int32_t COLS_TestCircleSegment(float radiusSquared, float dx, float dy, float vx, float vy);
SHEN_INLINE constexpr float kCollisionDegenerateSegmentTolerance = 1e-09f;
SHEN_INLINE constexpr float kCollisionDegenerateAreaTolerance = 1e-09f;
uint32_t COLS_GetSoundMaterialAt(float x, float z);
int32_t COLS_GetPointGridCell(float x, float z, int32_t section);
int32_t COLS_GetQueryGridBounds(Vector2i *minimum, Vector2i *maximum, const void *query, int32_t section);
int32_t COLS_QueryMapShape(const void *query, const uint8_t *mask);
int32_t COLS_TestMapSegment(const Vector2 *start, const Vector2 *end, const uint8_t *mask);
const int32_t *COLS_ResolveSelectedCollisionFunction();
uint32_t COLS_GetCollisionSelectionFlags();
void COLS_SetCollisionSelection(const void *shape, uint32_t flags);
CollisionLineQuery *COLS_GetPolylineHit();
void COLS_RecordPolylineSegment(const void *source);
SHEN_INLINE constexpr float kCollisionPointTolerance = 1e-05f;
int32_t COLS_TestShapeIntersection(const void *first, const void *second);
int32_t COLS_TestShapeLine(const CollisionQuery *shape, const CollisionQueryLine *line);
int32_t COLS_TestShapeCircle(const CollisionQuery *shape, const CollisionCircle *circle);
const CollisionQuery *COLS_GetNextCharacterCollisionShape(Character **character, int32_t mode);
const CollisionQuery *COLS_BeginCharacterCollisionShape(Character **character);
const CollisionQuery *COLS_NextCharacterCollisionShape(Character **character);
const CollisionQuery *COLS_BeginMovingCharacterCollisionShape(Character **character);
const CollisionQuery *COLS_NextMovingCharacterCollisionShape(Character **character);
const CollisionQuery *COLS_BeginAuxiliaryCollisionShape();
const CollisionQuery *COLS_NextAuxiliaryCollisionShape();
int32_t COLS_EncodeSweepContact(float directionX, float directionY, float offsetX, float offsetY);
int32_t COLS_IntersectCircleEntry(float separation, const Vector2 *direction, const Vector2 *offset, CollisionSweepResult *result);
void COLS_DispatchSweptQuery(const CollisionQuery *shape, void *query);
void COLS_QuerySweptMap(CollisionQuery *query, const uint8_t *mask);
typedef int32_t (*CollisionIntersection)(const void *, const void *);
#define COLLISION_INTERSECTION(name) int32_t COLS_Test##name(const void *first, const void *second);
COLLISION_INTERSECTION(PointPoint)
COLLISION_INTERSECTION(LinePoint)
COLLISION_INTERSECTION(PolylinePoint)
COLLISION_INTERSECTION(CirclePoint)
COLLISION_INTERSECTION(TrianglePoint)
COLLISION_INTERSECTION(ParallelogramPoint)
COLLISION_INTERSECTION(PolygonPoint)
COLLISION_INTERSECTION(StripPoint)
COLLISION_INTERSECTION(CapsulePoint)
COLLISION_INTERSECTION(LineLine)
COLLISION_INTERSECTION(PolylineLine)
COLLISION_INTERSECTION(CircleLine)
COLLISION_INTERSECTION(TriangleLine)
COLLISION_INTERSECTION(ParallelogramLine)
COLLISION_INTERSECTION(PolygonLine)
COLLISION_INTERSECTION(StripLine)
COLLISION_INTERSECTION(CapsuleLine)
COLLISION_INTERSECTION(PolylinePolyline)
COLLISION_INTERSECTION(CirclePolyline)
COLLISION_INTERSECTION(TrianglePolyline)
COLLISION_INTERSECTION(ParallelogramPolyline)
COLLISION_INTERSECTION(PolygonPolyline)
COLLISION_INTERSECTION(StripPolyline)
COLLISION_INTERSECTION(CapsulePolyline)
COLLISION_INTERSECTION(CircleCircle)
COLLISION_INTERSECTION(TriangleCircle)
COLLISION_INTERSECTION(ParallelogramCircle)
COLLISION_INTERSECTION(PolygonCircle)
COLLISION_INTERSECTION(StripCircle)
COLLISION_INTERSECTION(CapsuleCircle)
COLLISION_INTERSECTION(TriangleTriangle)
COLLISION_INTERSECTION(ParallelogramTriangle)
COLLISION_INTERSECTION(PolygonTriangle)
COLLISION_INTERSECTION(StripTriangle)
COLLISION_INTERSECTION(CapsuleTriangle)
COLLISION_INTERSECTION(ParallelogramParallelogram)
COLLISION_INTERSECTION(PolygonParallelogram)
COLLISION_INTERSECTION(StripParallelogram)
COLLISION_INTERSECTION(CapsuleParallelogram)
COLLISION_INTERSECTION(PolygonPolygon)
COLLISION_INTERSECTION(StripPolygon)
COLLISION_INTERSECTION(CapsulePolygon)
COLLISION_INTERSECTION(StripStrip)
COLLISION_INTERSECTION(CapsuleStrip)
COLLISION_INTERSECTION(CapsuleCapsule)
#undef COLLISION_INTERSECTION

SHEN_INLINE constexpr CollisionIntersection kCollisionIntersections[] = {COLS_TestPointPoint, COLS_TestLinePoint, COLS_TestPolylinePoint, COLS_TestCirclePoint,
    COLS_TestTrianglePoint, COLS_TestParallelogramPoint, COLS_TestPolygonPoint, COLS_TestStripPoint, COLS_TestCapsulePoint, COLS_TestLineLine,
    COLS_TestPolylineLine, COLS_TestCircleLine, COLS_TestTriangleLine, COLS_TestParallelogramLine, COLS_TestPolygonLine, COLS_TestStripLine,
    COLS_TestCapsuleLine, COLS_TestPolylinePolyline, COLS_TestCirclePolyline, COLS_TestTrianglePolyline, COLS_TestParallelogramPolyline,
    COLS_TestPolygonPolyline, COLS_TestStripPolyline, COLS_TestCapsulePolyline, COLS_TestCircleCircle, COLS_TestTriangleCircle, COLS_TestParallelogramCircle,
    COLS_TestPolygonCircle, COLS_TestStripCircle, COLS_TestCapsuleCircle, COLS_TestTriangleTriangle, COLS_TestParallelogramTriangle, COLS_TestPolygonTriangle,
    COLS_TestStripTriangle, COLS_TestCapsuleTriangle, COLS_TestParallelogramParallelogram, COLS_TestPolygonParallelogram, COLS_TestStripParallelogram,
    COLS_TestCapsuleParallelogram, COLS_TestPolygonPolygon, COLS_TestStripPolygon, COLS_TestCapsulePolygon, COLS_TestStripStrip, COLS_TestCapsuleStrip,
    COLS_TestCapsuleCapsule};

void COLS_TransformCharacterParallelogram(Character *character, const CollisionQuery *input, CollisionQuery *output);
extern CollisionQuery g_characterCollisionShapeScratch;
enum { kCollisionLineMode = 1 };
SHEN_INLINE constexpr float kCollisionPathEpsilon = 0.0009999999f;
int32_t COLS_TestSegmentAgainstCharacters(float endX, float endZ, float startX, float startZ);
int32_t COLS_TestSegmentAgainstAuxiliaryShapes(float endX, float endZ, float startX, float startZ);
#define COMPONENT_CCOW ((shen_name)(SHEN_NAME4('C', 'C', 'O', 'W')))
SHEN_INLINE constexpr float kDefaultCharacterCollisionRadius = 0.39999998f;
SHEN_INLINE constexpr float kUnspecifiedCharacterGroundDropLimit = -68342.0f;
SHEN_INLINE constexpr float kCharacterCollisionUnsetPosition = -99999.9f;

#define CCW_U u.
#endif

struct CharacterCollisionWork {
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
    uint32_t retained00;
    float radius;
    float groundOffset;
#endif
    float groundDropLimit;
    uint8_t level;
    uint8_t stateByte;
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
    uint8_t interactionState;
    SHEN_BYTE retained13;
    float adjustmentScale;
    uint32_t stateFlags;
    uint32_t interactionFlags;
    uint32_t maxAngle;
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
    SHEN_BYTE retained006[2];
    uint32_t stateFlags;
    uint32_t interactionFlags;
    int32_t maxAngle;
#endif
    float distanceLimit;
    float interactionHeight;
    float width;
    float height;
    float depth;
    float radialExtent;
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
    CollisionQuery shape;
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
    union {
        int32_t shapeMode;
        CollisionQuery shape;
    } u;
#endif
    Vector3 targetPosition;
    uint32_t cachedYaw;
    int32_t avoidanceMode;
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
    void *avoidanceTarget;
    int32_t avoidanceParameter;
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
    const void *intersectionContext;
    Character *movementCharacter;
    int32_t steeringAngle;
#endif
    int32_t candidateObjectCount;
    uint32_t candidateObjects[8];
    uint32_t proximityCooldown;
    uint32_t proximityObject;
    float proximityDistance;
    uint32_t proximityFlags;
    float weight;
    float lateralDamp;
    float lastAdjustMagnitude;
    float forwardDamp;
    Vector3 carryDelta;
    uint32_t avoidanceResult;
    float verticalClampLimit;
    float verticalClampAcceleration;
    CharacterCollisionWork *next;
    CharacterCollisionWork *previous;
    Character *character;
    uint32_t publishedFlags;
    uint32_t avoidanceLock;
    float previousY;
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
    uint8_t changed;
    SHEN_BYTE retainedf5[3];
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
    float movementFailTimer;
    int32_t lastRepositionYaw;
    Vector3 lastRepositionPosition;
    uint8_t changed;
    SHEN_BYTE retained0fd[3];
    float groundYOffset;
#endif
};

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#define COMPONENT_CCOW ((shen_name)(SHEN_NAME4('C', 'C', 'O', 'W')))
int32_t CCOW_HasComponent(Character *character);
int32_t CCOW_GetCharacterShape(Character *character, const Vector3 *position, CollisionQuery *shape);
SHEN_INLINE SHEN_CONSTEXPR const char *kCharacterCollisionTokens[] = {"Level", "Adjust", "Contact", "Size", "Weight", nullptr};
SHEN_INLINE SHEN_CONSTEXPR const char *kCharacterCollisionContactTokens[] = {"Range", "Radius", "Height", nullptr};
void CCOW_Allocate(Character *character);
float CCOW_GetRadialExtent(Character *character);
void CCOW_Callback(Character *character, void *data);
void CCOW_Cleanup(Character *character, void *data);
void CCOW_ApplyDefaultDefinition(Character *character);
void CCOW_ApplyDefinition(Character *character, SHEN_CONST SceneTokenArgument *arguments, int32_t count);
void CCOW_ApplyContactDefinition(Character *character, CharacterCollisionWork *work, SHEN_CONST SceneTokenArgument *arguments, int32_t count);
void CCOW_UpdateShape(CharacterCollisionWork *work, const Vector3 *position, uint32_t yaw);
void CCOW_BuildShape(CollisionQuery *shape, const Vector3 *position, uint32_t yaw, const Vector3 *extents);
int32_t CCOW_ControlCandidateObjects(Character *character, int32_t mode, uint32_t object);
int32_t CCOW_SetProximityState(Character *character, uint32_t flags, uint32_t object, float distance);
int32_t CCOW_CheckStateFlags(Character *character, uint32_t mask);
int32_t CCOW_IsPositionChanged(Character *character);
uint32_t CCOW_GetAvoidanceResult(Character *character);
Character *CCOW_FindInteractionTarget(Character *character, const Vector3 *position, uint32_t flags);
void CCOW_SetInteractionFlags(Character *character, uint32_t flags);
int32_t CCOW_GetFacingTargetNullsub(Character *character);
extern CharacterCollisionWork *g_characterCollisionHead;
extern CharacterCollisionWork *g_characterCollisionIterator;
struct MapQueryWordPredicate {
    MapQueryRecordPredicate header;
    const uint32_t *word;
};

int32_t COLS_QueryPointProperties(float x, float z, MapQueryRecordPredicate *predicate, void *output);
int32_t CheckIsPointIntersectWith(const Vector3 *point, const CollisionPointQueryOutputs *outputs, uint32_t token);
float mapUpdateIntersectionStateAtLocalPoint(const Vector3 *localPoint);
float MapProbe_UpdateIntersectionStateAtPoint(const Vector3 *worldPoint);
int32_t FindHighestPointBelow100ForIKMotion(const Vector3 *point, float heightRadius, float undoRadius, float *outY);
const int32_t *COLS_ResolveSelectedCollisionFunction();
uint32_t COLS_GetCollisionSelectionFlags();
void COLS_SetCollisionSelection(const void *shape, uint32_t flags);
float COLS_GetFlatHeightDelta(const Vector3 *position);
int32_t COLS_GetPointGridCell(float x, float z, int32_t section);
const void *COLS_FindPointRecord(
    void *result, const Vector3 *position, int32_t section, MapQueryRecordPredicate *predicate, const void *records, uint32_t size, int32_t prefixWords);
uint32_t mevwCheckEventArea(float x, float z);
uint32_t COLS_GetSoundMaterialAt(float x, float z);
void COLS_SelectCharacterMapQuery(CharacterNodePrefix *node);
int32_t COLS_TestMapSegment(const Vector2 *start, const Vector2 *end, const uint8_t *mask);
int32_t COLS_TestSegmentAgainstCharacters(float endX, float endZ, float startX, float startZ);
const CollisionQuery *COLS_BeginCharacterCollisionShape(Character **character);
const CollisionQuery *COLS_NextCharacterCollisionShape(Character **character);
const CollisionQuery *COLS_GetNextCharacterCollisionShape(Character **character, int32_t mode);
const CollisionQuery *COLS_BeginMovingCharacterCollisionShape(Character **character);
const CollisionQuery *COLS_NextMovingCharacterCollisionShape(Character **character);
const CollisionQuery *COLS_BeginAuxiliaryCollisionShape();
const CollisionQuery *COLS_NextAuxiliaryCollisionShape();
void COLS_DispatchSweptQuery(const CollisionQuery *shape, void *query);
void COLS_QuerySweptMap(CollisionQuery *query, const uint8_t *mask);
extern int32_t g_sceneRaycastSource;
extern int32_t g_sceneRaycastHitKind;
void COLS_TraceSweptMap(CollisionQuery *query, int32_t *hitKind, float *fraction);
int32_t COLS_TraceSweptCharacters(CollisionQuery *query, int32_t *hitKind, float *fraction);
void COLS_TraceSweptAuxiliary(CollisionQuery *query, int32_t *hitKind, float *fraction);
int32_t COLS_IsSceneRaycastCharacter(Character *character);

int32_t COLS_TestShapeLine(const CollisionQuery *shape, const CollisionQueryLine *line);
int32_t COLS_TestShapeCircle(const CollisionQuery *shape, const CollisionCircle *circle);

struct MapQueryGridHeader {
    uint32_t retained00;
    int32_t cellIndexOffset;
    int32_t cellCount;
    int32_t width;
    int32_t height;
    float minX;
    SHEN_BYTE retained18[8];
    float zOrigin;
    float spanX;
    float spanZ;
    float cellSizeX;
    float cellSizeZ;
    float borderMargin;
};

struct MapQueryGridBinding {
    const MapQueryGridHeader *header;
    const int32_t *cellOffsets;
    const int32_t *entries;
};

extern MapQuerySet *g_activeMapQuerySet;
extern uint32_t g_collisionSelectionFlags;
SHEN_INLINE constexpr float kDefaultCharacterGroundDropLimit = 0.06999999f;
SHEN_INLINE constexpr float kUnspecifiedCharacterGroundDropLimit = -68342.0f;
float CCOW_ProcessGroundDropLimit(Character *character, int32_t mode, float value);
float CCOW_ProcessGlobalGroundDropLimit(int32_t mode, float value);
MapQuerySet *COLS_FindQuerySet(uint32_t name);
extern float g_characterGroundDropLimit;
extern uint32_t g_collisionTransformEnabled;
extern Matrix4x4 g_collisionTransform;
extern MapQueryGridBinding g_collisionGridBindings[6];
extern const int32_t *g_selectedCollisionFunction;
void COLS_ApplyParentQueryTransform(SHEN_CONST CharacterNodePrefix *node);
void COLS_BindQueryGrids(const int32_t *offsets);
void COLS_NormalizeQuery(void *destination, const void *source);
void COLS_MakeStripParallelogram(const CollisionQueryLine *line, CollisionParallelogram *box);
void COLS_BuildStripParallelogram(const CollisionQueryLine *line, CollisionParallelogram *box);
int32_t COLS_TestCircleSegment(float radiusSquared, float dx, float dy, float vx, float vy);
void COLS_GetParallelogramBounds(SHEN_CONST CollisionParallelogram *box, CollisionBounds *bounds);
void COLS_OrderQueryBounds(Vector2 *minimum, Vector2 *maximum);
void COLS_GetQueryBounds(const void *query, Vector2 *minimum, Vector2 *maximum);
int32_t COLS_GetQueryGridBounds(Vector2i *minimum, Vector2i *maximum, const void *query, int32_t section);
int32_t COLS_TestShapeIntersection(const void *first, const void *second);
void COLS_RecordPolylineSegment(const void *segment);
void COLS_GetPolylineBounds(const void *polyline, CollisionBounds *bounds);
void COLS_GetPolygonBounds(const void *polygon, CollisionBounds *bounds);
void COLS_GetDegeneratePolygonBounds(const void *polygon, CollisionBounds *bounds);
int32_t COLS_TestLinePointScalar(const void *line, const void *point);
int32_t COLS_TestPolylinePointScalar(const void *polyline, const void *point);
int32_t COLS_TestStripPolylineSqrt(const void *strip, const void *polyline);

typedef int32_t (*CollisionIntersection)(const void *, const void *);
#define COLLISION_INTERSECTION(name) int32_t COLS_Test##name(const void *first, const void *second);
COLLISION_INTERSECTION(PointPoint)
COLLISION_INTERSECTION(LinePoint)
COLLISION_INTERSECTION(PolylinePoint)
COLLISION_INTERSECTION(CirclePoint)
COLLISION_INTERSECTION(TrianglePoint)
COLLISION_INTERSECTION(ParallelogramPoint)
COLLISION_INTERSECTION(PolygonPoint)
COLLISION_INTERSECTION(StripPoint)
COLLISION_INTERSECTION(CapsulePoint)
COLLISION_INTERSECTION(LineLine)
COLLISION_INTERSECTION(PolylineLine)
COLLISION_INTERSECTION(CircleLine)
COLLISION_INTERSECTION(TriangleLine)
COLLISION_INTERSECTION(ParallelogramLine)
COLLISION_INTERSECTION(PolygonLine)
COLLISION_INTERSECTION(StripLine)
COLLISION_INTERSECTION(CapsuleLine)
COLLISION_INTERSECTION(PolylinePolyline)
COLLISION_INTERSECTION(CirclePolyline)
COLLISION_INTERSECTION(TrianglePolyline)
COLLISION_INTERSECTION(ParallelogramPolyline)
COLLISION_INTERSECTION(PolygonPolyline)
COLLISION_INTERSECTION(StripPolyline)
COLLISION_INTERSECTION(CapsulePolyline)
COLLISION_INTERSECTION(CircleCircle)
COLLISION_INTERSECTION(TriangleCircle)
COLLISION_INTERSECTION(ParallelogramCircle)
COLLISION_INTERSECTION(PolygonCircle)
COLLISION_INTERSECTION(StripCircle)
COLLISION_INTERSECTION(CapsuleCircle)
COLLISION_INTERSECTION(TriangleTriangle)
COLLISION_INTERSECTION(ParallelogramTriangle)
COLLISION_INTERSECTION(PolygonTriangle)
COLLISION_INTERSECTION(StripTriangle)
COLLISION_INTERSECTION(CapsuleTriangle)
COLLISION_INTERSECTION(ParallelogramParallelogram)
COLLISION_INTERSECTION(PolygonParallelogram)
COLLISION_INTERSECTION(StripParallelogram)
COLLISION_INTERSECTION(CapsuleParallelogram)
COLLISION_INTERSECTION(PolygonPolygon)
COLLISION_INTERSECTION(StripPolygon)
COLLISION_INTERSECTION(CapsulePolygon)
COLLISION_INTERSECTION(StripStrip)
COLLISION_INTERSECTION(CapsuleStrip)
COLLISION_INTERSECTION(CapsuleCapsule)
#undef COLLISION_INTERSECTION

SHEN_INLINE constexpr CollisionIntersection kCollisionIntersections[] = {COLS_TestPointPoint, COLS_TestLinePoint, COLS_TestPolylinePoint, COLS_TestCirclePoint,
    COLS_TestTrianglePoint, COLS_TestParallelogramPoint, COLS_TestPolygonPoint, COLS_TestStripPoint, COLS_TestCapsulePoint, COLS_TestLineLine,
    COLS_TestPolylineLine, COLS_TestCircleLine, COLS_TestTriangleLine, COLS_TestParallelogramLine, COLS_TestPolygonLine, COLS_TestStripLine,
    COLS_TestCapsuleLine, COLS_TestPolylinePolyline, COLS_TestCirclePolyline, COLS_TestTrianglePolyline, COLS_TestParallelogramPolyline,
    COLS_TestPolygonPolyline, COLS_TestStripPolyline, COLS_TestCapsulePolyline, COLS_TestCircleCircle, COLS_TestTriangleCircle, COLS_TestParallelogramCircle,
    COLS_TestPolygonCircle, COLS_TestStripCircle, COLS_TestCapsuleCircle, COLS_TestTriangleTriangle, COLS_TestParallelogramTriangle, COLS_TestPolygonTriangle,
    COLS_TestStripTriangle, COLS_TestCapsuleTriangle, COLS_TestParallelogramParallelogram, COLS_TestPolygonParallelogram, COLS_TestStripParallelogram,
    COLS_TestCapsuleParallelogram, COLS_TestPolygonPolygon, COLS_TestStripPolygon, COLS_TestCapsulePolygon, COLS_TestStripStrip, COLS_TestCapsuleStrip,
    COLS_TestCapsuleCapsule};

void COLS_ResetQueryState();
void COLS_SetQueryVector(const Vector4 *vector);
MapQuerySet *COLS_CreateMapQuerySet(MapInfoSubchunk *subchunk);
void COLS_Process(void *chunk);
void COLS_ClearMapQuerySets();
void InitializeCharacterGroundDropLimit();
#elif SHENMUE_IS_DC && SHENMUE_IS_S1
extern CharacterCollisionWork *g_characterCollisionIterator;
SHEN_INLINE SHEN_CONSTEXPR const char *kCharacterCollisionTokens[] = {"Level", "Adjust", "Contact", "Size", "Weight", nullptr};
SHEN_INLINE SHEN_CONSTEXPR const char *kCharacterCollisionContactTokens[] = {"Range", "Radius", "Height", nullptr};
void CCOW_ApplyDefinition(Character *character, SHEN_CONST SceneTokenArgument *arguments, int32_t count);
void CCOW_ApplyContactDefinition(Character *character, CharacterCollisionWork *work, SHEN_CONST SceneTokenArgument *arguments, int32_t count);
void CCOW_UpdateShape(CharacterCollisionWork *work, const Vector3 *position, uint32_t yaw);
void CCOW_BuildShape(CollisionQuery *shape, const Vector3 *position, uint32_t yaw, const Vector3 *extents);
int32_t COLS_HasMapQueryData(int32_t section);
uint32_t mevwCheckEventArea(float x, float z);
const void *COLS_FindPointRecord(
    void *result, const Vector3 *position, int32_t section, MapQueryRecordPredicate *predicate, const void *records, uint32_t size, int32_t prefixWords);
int32_t CCOW_IsPositionChanged(Character *character);
int32_t COLS_FindHighestLocalHeight(const Vector3 *point, float heightRadius, float undoRadius, float *outY);
void Script_GetHighestCollisionBelow(ScenarioContext *context, void *rawParams);
int32_t FindHighestPointBelow100ForIKMotion(const Vector3 *point, float heightRadius, float undoRadius, float *outY);
void CCOW_Allocate(Character *character);
int32_t CCOW_ControlCandidateObjects(Character *character, int32_t mode, uint32_t object);
int32_t CCOW_SetProximityState(Character *character, uint32_t flags, uint32_t object, float distance);
void CCOW_ApplyDefaultDefinition(Character *character);
void CCOW_Callback(Character *character, void *work);
void CCOW_Cleanup(Character *character, void *work);
int32_t CCOW_CheckStateFlags(Character *character, uint32_t mask);
void COLS_SelectCharacterMapQuery(CharacterNode *node);
int32_t CheckIsPointIntersectWith(const Vector3 *point, const CollisionPointQueryOutputs *outputs, uint32_t token);
float CCOW_GetRadialExtent(Character *character);
extern MapQuerySet *g_activeMapQuerySet;
extern const int32_t *g_selectedCollisionFunction;
extern uint32_t g_collisionSelectionFlags;
extern int32_t g_taskCollisionCache[2];
uint32_t COLS_UpdateTaskCollisionCache(int32_t slot, int32_t onlyIfChanged, const Vector3 *point);
extern uint32_t g_collisionForecastFlag02;
void COLS_SetQueryVector(const Vector4 *vector);
void COLS_ResetQueryState();
MapQuerySet *COLS_CreateMapQuerySet(MapInfoSubchunk *subchunk);
void COLS_Process(void *chunk);
void COLS_Free();
MapQuerySet *COLS_FindQuerySet(uint32_t name);
int32_t coneCheck(const Vector3 *end, const Vector3 *point);
bool COLS_SearchSegmentHitsCycleCharacter(Character *character, const Vector2 *start, const Vector2 *direction);
float mapUpdateIntersectionStateAtLocalPoint(const Vector3 *localPoint);
float MapProbe_UpdateIntersectionStateAtPoint(const Vector3 *position);
float mapUpdateIntersectionStateAtLocalPoint(const Vector3 *position);
int32_t coliTestPlane(const Vector3 *start, const Vector3 *end, float radius, Vector3 *output);
void COLS_ReloadMapChunk();
#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
struct CharacterMovementCandidate {
    Character *character;
    CharacterCollisionWork *collision;
    float distance;
    uint32_t flags;
    int32_t yawError;
    float bottom;
    float top;
};
struct CharacterMovementWork {
    Character *character;
    CharacterCollisionWork *collision;
    uint32_t grounded;
    uint32_t queryFlags;
    int32_t yawTolerance;
    uint32_t yaw;
    float verticalOffset;
    Vector3 basePosition;
    Vector3 movement;
    float movementLength;
    Vector3 intersection;
    Vector3 extents;
    float radialExtent;
    CollisionQuery shape;
    float bottom;
    float top;
    uint8_t candidateCount;
    uint8_t blocked;
    SHEN_BYTE retained86[2];
    CharacterMovementCandidate candidates[20];
    uint8_t indices[20];
#if SHENMUE_IS_S1
    int8_t controlledPlayer;
    SHEN_BYTE retained2cd[3];
    Vector3 reposition;
#endif
};











struct CharacterMovementContext {
    CharacterMovementWork *work;
    int32_t adjust;
};

typedef int32_t (*CharacterMovementCandidatePredicate)(CharacterMovementWork *, CharacterMovementCandidate *);
Character *CCOW_SelectMovementCandidate(
    CharacterMovementWork *work, CharacterMovementCandidatePredicate predicate, float distanceWeight, float yawWeight, float heightWeight);
void CCOW_BuildMovementShape(CharacterMovementWork *work);
void CCOW_UpdateMovementHeightBounds(CharacterMovementWork *work);
void CCOW_PrepareMovementCircleSweep(CharacterMovementWork *work, CollisionQuery *query);
void CCOW_PrepareMovementRaySweep(CharacterMovementWork *work, CollisionQuery *query);
void CCOW_PrepareMovementAlternateRaySweep(CharacterMovementWork *work, CollisionQuery *query);
int32_t CCOW_TestCharacterAvoidanceSweep(CharacterMovementWork *work, const CollisionQuery *shape);
int32_t CCOW_TestMapAvoidanceSweep(CharacterMovementWork *work);
int32_t CCOW_GetMovementAngleToTarget(const Vector3 *position, const Vector3 *target, const Vector3 *movement);
int32_t CCOW_RecoverCircleFacingMovement(CharacterMovementWork *work);
uint8_t CCOW_GatherMovementCandidates(CharacterMovementWork *work, int32_t adjust);
uint32_t CCOW_GatherMapMovementCandidates(CharacterMovementWork *work, int32_t adjust);
int32_t CCOW_GatherCharacterMovementCandidate(Character *character, CharacterMovementContext *context);
uint32_t CCOW_ResolveMovementContact(CharacterMovementWork *work);
int32_t CCOW_TestMovementAuxiliaryCollision(CharacterMovementWork *work);
int32_t CCOW_TestMovementMapCollision(CharacterMovementWork *work);
int32_t CCOW_AdjustAvoidanceMovement(CharacterMovementWork *work);
int32_t CCOW_RecoverFacingMovement(CharacterMovementWork *work);

#if SHENMUE_IS_S1
void COLS_GetLineRepresentativePoint(Vector2 *point, const CollisionQueryLine *line);
void COLS_GetTriangleRepresentativePoint(Vector2 *point, const Vector2 *vertices);
void COLS_GetParallelogramRepresentativePoint(Vector2 *point, const CollisionParallelogram *shape);
void COLS_GetPolygonRepresentativePoint(Vector2 *point, const CollisionPolygon *shape);
int32_t COLS_GetShapeRepresentativePoint(Vector2 *point, const CollisionQuery *shape);
int32_t CCOW_RepositionFromFacing(CharacterMovementWork *work, int32_t normalYaw, int32_t tangentYaw, float displacement);
int32_t CCOW_RepositionFromPoint(CharacterMovementWork *work, const CollisionQuery *shape, int32_t mapCoordinates);
int32_t CCOW_RepositionFromLine(CharacterMovementWork *work, const CollisionQueryLine *line);
int32_t CCOW_AdjustMovementAroundAuxiliary(CharacterMovementWork *work);
int32_t CCOW_RecoverControlledMovement(CharacterMovementWork *work);
int32_t CCOW_ShouldClampVerticalMovement(CharacterCollisionWork *collision, CharacterMovementWork *work);
#endif

#endif

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#define CHARACTER_ABAG ((shen_name)(SHEN_NAME4('A', 'B', 'A', 'G')))
Character *CCOW_FindInteractionTarget(Character *character, const Vector3 *position, uint32_t flags);
void CCOW_SetInteractionFlags(Character *character, uint32_t flags);
uint32_t CCOW_GetAvoidanceResult(Character *character);
extern int32_t g_sceneRaycastSource;
extern int32_t g_sceneRaycastHitKind;
void COLS_TraceSweptMap(CollisionQuery *query, int32_t *hitKind, float *fraction);
int32_t COLS_IsSceneRaycastCharacter(Character *character);
int32_t COLS_TraceSweptCharacters(CollisionQuery *query, int32_t *hitKind, float *fraction);
void COLS_TraceSweptAuxiliary(CollisionQuery *query, int32_t *hitKind, float *fraction);

#endif

#endif
