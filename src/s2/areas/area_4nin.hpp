#pragma once
#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/event_queued_dc.h"
#include "s2/event_library_tail_dc.h"
#include "s2/event_utility_dc.h"
typedef struct ChaseContext ChaseContext;
typedef struct ChaseRoute {
    Vector3 *points;
    unsigned int pointCount;
    float *lengths;
    short connections[8];
    float connectionLengths[8];
    float *lanes;
    int *auxiliary;
    shen_name name;
    unsigned int flags;
} ChaseRoute;
void Run4Nin(void) __attribute__((section(".text.entry")));
void UpdateMain(void *data);
void StartChase(void);
void Setup4Nin(void);
void SetupChasePositions(void);
void CheckFence(void);
void StartAuthors(void);
void QueueChaseTasks(void);
void UpdateRen(void *data);
void UpdateSam(void *data);
void UpdateLly(void *data);
void UpdateClj(void *data);
void SetupCoolJAuthor(void);
void EnableCoolJAuthor(void);
void UpdateCoolJAuthor(void *data);
void BindRoute(shen_name character, void *route, Vector3 *origin, int yaw);
void UpdateRouteCapture(ChaseContext *context);
int UpdatePace(ChaseContext *context);
shen_name GetProximityState(ChaseContext *context);
float DistanceSquared(Vector3 *first, Vector3 *second);
int SteerClj(ChaseContext *context, Vector3 *target);
void FaceTarget(shen_name character, Vector3 *target);
void ResetCharacter(shen_name character);
void SamExtra(void);
void LlyExtra(void);
void CljExtra(void);
void Initialize4Nin(void);
void InitializeChaseContext(ChaseContext *context, shen_name character);
void RetireInteractions(void);
#else
#include "s2/area_event.hpp"
namespace shenmue::s2::areas {
extern const ScriptAreaDefinition area4NinScriptDefinition;
}
#endif
