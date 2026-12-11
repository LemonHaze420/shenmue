#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_GULL_HPP)
#define SHENMUE_S1_TASK_GULL_HPP
#include "shenmue_dc.h"

#include "s1/hlib_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/spline_dc.h"
#include "s1/model_loader_dc.h"
#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

#define GULL_RUNTIME ((shen_name)(SHEN_NAME4('G', 'U', 'L', 'L')))
#define GULL_EASY_MODEL SHEN_NAME4('G', 'U', 'L', 'E')
#define GULL_MEDIUM_MODEL SHEN_NAME4('G', 'U', 'L', 'M')
#define GULL_HIGH_MODEL SHEN_NAME4('G', 'U', 'L', 'H')
SHEN_INLINE constexpr char kGullModelDirectory[] = "model/object/gull";
SHEN_INLINE SHEN_CONSTEXPR const char *kGullModelNames[3] = {"E160201P.MT3", "M160201P.MT3", "H160201P.MT3"};
SHEN_INLINE constexpr shen_name kGullModelTokens[3] = {GULL_EASY_MODEL, GULL_MEDIUM_MODEL, GULL_HIGH_MODEL};
struct GullActor {
    Vector3 position;
    Vector3 basePosition;
    int32_t yaw;
    int32_t wingFrame;
    int32_t routeIndex;
    int32_t bobAngle;
    int32_t flapCooldown;
    int32_t trailIndex;
    int32_t modelType;
    int32_t renderPending;
};
struct GullTrailPoint {
    Vector3 position;
    int32_t yaw;
};
struct GullTrailCursor {
    uint32_t index;
    uint32_t retained04;
};
struct GullWork {
    Task *task;
    Mt5Object *models[3];
    Mt5Object *frameNodes[3][17];
    GullActor actors[64];
    GullTrailPoint trails[10][256];
    GullTrailCursor trailCursors[10];
    CyclicSplineReader readers[10];
    CyclicSplineRoute routes[10];
    int32_t routeCount;
    int32_t actorCount;
    float routeStep[10];
};

extern GullWork *g_gullWork;
extern uint32_t g_gullEnabled;
int32_t GULL_FindRoute(const Vector3 *points);
uint32_t GULL_Enqueue();
uint32_t GULL_Create(const Vector3 *position, const Vector3 *points, float speed);
void GULL_TaskCallback(TaskData *taskData);
void GULL_Draw(void *parameter);
void GULL_Destroy();
void GULL_ClearMapState();
void GULL_ToggleEnabled();
void Script_GULLProgram_Utils(ScenarioContext *context, void *rawParams);
#else
#include "common/math_dc.h"

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

typedef void (*GullSequenceCallback)(GullSequencePayload *sequence);

#pragma pack(push, 1)
struct GullSequencePayload {
    GullSequenceCallback callback;
    Vector3 previousPosition;
    Vector3 nextPosition;
    uint8_t wingFrame;
    uint8_t frameDelay;
    uint8_t flapCooldown;
    uint8_t flapVariant;
    SHEN_BYTE reserved24[0x10];
    Vector3 basePosition;
    float time;
    GullSplinePayload *spline;
};

struct GullSplinePayload {
    int32_t keyCount[SHENMUE_IS_DC ? 1 : 2];
    float *keyTimes;
    float *keyValues[3];
    float *endpointSlopes[3];
    float *keySlopes[3];
    float duration;
};

struct GullScriptParameters {
    int32_t mode;
    int32_t positionOffsetOrMaxGulls;
    int32_t keyCountOrMaxSplines;
    int32_t splineOffset;
    int32_t xValuesOffset;
    int32_t yValuesOffset;
    int32_t zValuesOffset;
};
#pragma pack(pop)

uint32_t GULL_Enqueue(int32_t maxGulls, int32_t maxSplines);
GullSplinePayload *GULL_Create(
    const Vector3 *position, int32_t keyCount, GullSplinePayload *existingSpline, const float *xValues, const float *yValues, const float *zValues);
void SPLI_Alloc(GullSplinePayload *spline);
int32_t HermiteSpline_InterpolateFCVKey(float *output, float time, int32_t keyCount, const float *keyTimes, const float *keyValues, const float *keySlopes);
int32_t HermiteSpline_GetInterpolated3D(const GullSplinePayload *spline, float time, Vector3 *output);
void GULL_UpdateInternal(GullSequencePayload *sequence);
void GULL_SequenceCallback(GullSequencePayload *sequence);
void GULL_TaskCallback(TaskData *taskData);
void GULL_Destroy();
void GULL_ClearMapState();
bool GULL_ValidateLifecycle();
void Script_GULLProgram_Utils(ScenarioContext *context, void *rawParams);

enum { kGullModelCount = 3 };
enum { kGullFrameNodeCount = 17 };

extern Task *g_pGULLTaskPtr;
extern GullSequencePayload *ActiveGULLData;
extern GullSplinePayload *g_gullSplines;
extern SHEN_ARRAY(PackModel *, kGullModelCount, g_birdTypes);
extern SHEN_ARRAY(void *, kGullModelCount, g_birdTypeHmdls);
extern SHEN_ARRAY(Mt5Object *, kGullModelCount *kGullFrameNodeCount, g_gullFrameNodes);
extern int8_t CurrentGULL;
extern uint8_t CurrentMaxGULLs;
extern int8_t curr_GULL_index;
extern uint8_t GULL_max;
#endif

#endif
