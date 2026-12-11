#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_COMPASS_DC_HPP)
#define SHENMUE_S1_TASK_COMPASS_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/hlib_dc.h"

struct CompassWork {
    int32_t enabled;
    int32_t transitionDirection;
    float offset;
    int32_t yaw;
    float retained10;
    PackModel *model;
    int32_t modelPinned;
};


SHEN_INLINE constexpr float kCompassMaximumOffset = 0.33200002f;
SHEN_INLINE constexpr float kCompassOffsetStep = 0.022133334f;

Task *Compass_Init(int16_t queue);
void Compass_Callback(TaskData *data);
void Compass_Enable();
void Compass_Disable();
int32_t Compass_IsEnabled();
void Compass_PinModel(int32_t pinned);
void Compass_LoadModel(CompassWork *work);
void Compass_ReleaseModel(CompassWork *work);
int32_t Compass_CheckTransition();
int32_t SCNF_AllowsCompassTransition();
void Compass_Draw(CompassWork *work);

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include <stdbool.h>
#include <stdint.h>
void Compass_Enable();
void Compass_Disable();
int32_t Compass_IsEnabled();

#endif

#endif
