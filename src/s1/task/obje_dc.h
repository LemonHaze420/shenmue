#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_OBJE_HPP)
#define SHENMUE_S1_TASK_OBJE_HPP
#include "shenmue_dc.h"
#include "s1/hlib_dc.h"
#include "common/math_dc.h"

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

struct ObjeTaskData {
    SHEN_BYTE reserved00[8];
    int32_t state08;
    SHEN_BYTE reserved0c[4];
};


struct ObjeFrameDiagnostics {
    uint32_t mapOwners;
    uint32_t transformedOwners;
    uint32_t visibleRuns;
    uint32_t candidateRecords;
    uint32_t submittedRecords;
};
struct ObjectLightParameters {
    uint32_t enabled;
    uint32_t type;
    Vector4 colour;
    Vector3 direction;
    Vector3 position;
    float range;
    float intensity;
    float falloff;
};




extern ObjectLightParameters g_objectLightParameters;
void InitializeMapLightParameters();
#if SHENMUE_IS_DEMO || SHENMUE_IS_S1
Task *OBJE_Init_int16_t(int16_t queue);
#endif
#if SHENMUE_IS_DEMO || SHENMUE_IS_S1
int32_t OBJE_ShouldReflectCharacter(Character *character);
const Matrix4x4 *OBJE_GetReflectionMatrix();
#endif

extern int32_t g_ActiveGridTier;
extern int32_t g_occlusionLUTUpdateCount;
extern int32_t g_shouldUseLODVisibilityThisFrame;
extern uint32_t g_objeOcclusionLookupMask;
extern int16_t g_objeCameraGridX;
extern int16_t g_objeCameraGridZ;
extern int32_t g_dbg_draw_enabled;
extern int32_t g_is_busy_transform;
extern uint8_t g_useCachedMapMatrices;

extern Matrix4x4 g_objectDebugMatrix;

extern void *g_objectDebugAllocation;

extern Vector4 g_tempOverrideLighting;

void BuildFrustumOcclusionTable();
bool shenIsLocalSphereInsideViewCullVolume(SHEN_CREF(Vector3) localCenter, float radius) noexcept;
bool shenIsLocalSphereVisibleInScreenDepthTable(SHEN_CREF(Vector3) localCenter, float radius) noexcept;
bool shenIsViewSphereVisibleInScreenDepthTable(SHEN_CREF(Vector3) viewCenter, float radius) noexcept;

Task *OBJE_Init();
void OBJE_Shutdown();
Task *OBJE_GetTask();
ObjeTaskData *OBJE_GetWork();
const ObjeFrameDiagnostics *OBJE_GetFrameDiagnostics(void);
void OBJE_ApplyPivotedReflection(Matrix4x4 *plane, const Vector3i *rotation);
void Shenmue_InitEffectByIndexExact();
void OBJE_Callback(TaskData *taskData);

#endif
