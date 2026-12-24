#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_HATO_HPP)
#define SHENMUE_S1_TASK_HATO_HPP
#include "shenmue_dc.h"
#include "s1/hlib_dc.h"
#include "common/math_dc.h"

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

struct HatoEntity {
    SHEN_ARRAY(uint8_t, 4, reserved_00) SHEN_DEFAULT(SHEN_ZERO);
    Vector3 position SHEN_DEFAULT({});
    Vector3 velocity SHEN_DEFAULT({});
    uint16_t pitch SHEN_DEFAULT(0);
    int16_t yaw SHEN_DEFAULT(0);
    uint16_t roll SHEN_DEFAULT(0);
    int8_t modelVariant SHEN_DEFAULT(0);
    SHEN_BYTE retained23;
    float animationFrame SHEN_DEFAULT(0.0f);
    uint32_t state SHEN_DEFAULT(0);
    uint8_t turnTimer SHEN_DEFAULT(0);
    uint8_t avoidanceTimer SHEN_DEFAULT(0);
    SHEN_ARRAY(uint8_t, 2, reserved_2e) SHEN_DEFAULT(SHEN_ZERO);
    float flightAngle SHEN_DEFAULT(0.0f);
    uint32_t renderFlag SHEN_DEFAULT(0);
    float alpha SHEN_DEFAULT(0.0f);
};










struct HatoTaskData {
    Task *task SHEN_DEFAULT(nullptr);
    SHEN_ARRAY(void *, 4, models) SHEN_DEFAULT(SHEN_ZERO);
    Vector3 center SHEN_DEFAULT({});
    float maxDistance SHEN_DEFAULT(5.0f);
    SHEN_ARRAY(HatoEntity, 20, entities) SHEN_DEFAULT(SHEN_ZERO);
    uint8_t entityCount SHEN_DEFAULT(0);
    SHEN_ARRAY(uint8_t, 3, retained4d5);
};








struct HatoScriptParameters {
    int32_t mode;
    int32_t radius;
    int32_t totalNum;
};


int32_t HATO_Init();
int32_t HATO_Setup(const Vector3 *center, float maxDistance);
int32_t HATO_Enqueue(int32_t radius, int32_t totalNum);
void HATO_Callback(TaskData *taskData);
void HATO_FinishUpdate(void *unused);
void HATO_Stop();
void HATO_Release();
void HATO_Cleanup();

extern HatoTaskData *TempHATO;
extern int32_t g_bHatoEnabled;
extern int16_t g_hato_ticks;

HatoTaskData *HATO_GetTaskData() noexcept;
bool HATO_IsEnabled() noexcept;
bool HATO_ValidateLifecycle();

void Script_HATO_Funcs(ScenarioContext *context, void *rawParams);

#endif
