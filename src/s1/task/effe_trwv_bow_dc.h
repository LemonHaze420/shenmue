#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_EFFE_TRWV_BOW_DC_HPP)
#define SHENMUE_S1_TASK_EFFE_TRWV_BOW_DC_HPP
#include "shenmue_dc.h"
#include "s1/task/effe_trwv_dc.h"
#include "platform/dc/particle_simulation_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)


struct TrwvBowSprayEmitter {
    Vector3 origin, range, velocity, velocityRange;
    float probability, width, height, sway;
    int32_t runtimeSlot, particleCount;
    Particle *particles;
};


#define TRWV_BOW_SPRAY_DEFAULTS { \
    {{96.2f, 0.01f, 109.90999f}, {0.39999998f, 0.29999998f, 0.39999998f}, {0.19999999f, 0.06f, -0.14999999f}, {0.0019999999f, 0.01f, 0.0019999999f}, \
        0.59999996f, 1.7299999f, 1.65f, 0.59999996f, 0, 100, nullptr}, \
    {{95.5f, 0.01f, 109.90999f}, {0.39999998f, 0.29999998f, 0.39999998f}, {-0.19999999f, 0.06f, -0.14999999f}, {0.0019999999f, 0.01f, 0.0019999999f}, \
        0.59999996f, 1.7299999f, 1.65f, 0.59999996f, 0, 100, nullptr}, \
    {{98.899994f, 0.0f, 107.7f}, {0.39999998f, 0.29999998f, 0.39999998f}, {0.14999999f, 0.03f, -0.17999999f}, {0.0019999999f, 0.01f, 0.0019999999f}, \
        0.59999996f, 1.4899999f, 1.02f, 0.59999996f, 0, 75, nullptr}, \
    {{92.6f, 0.0f, 107.7f}, {0.39999998f, 0.29999998f, 0.39999998f}, {-0.14999999f, 0.03f, -0.17999999f}, {0.0019999999f, 0.01f, 0.0019999999f}, 0.59999996f, \
        1.4899999f, 1.02f, 0.59999996f, 0, 75, nullptr}, \
    {{100.799995f, 0.0f, 105.0f}, {0.39999998f, 0.29999998f, 0.39999998f}, {0.089999996f, 0.03f, -0.22f}, {0.0019999999f, 0.01f, 0.0019999999f}, 0.59999996f, \
        1.0999999f, 0.85999995f, 0.59999996f, 0, 50, nullptr}, \
    {{90.5f, 0.0f, 105.0f}, {0.39999998f, 0.29999998f, 0.39999998f}, {-0.089999996f, 0.03f, -0.22f}, {0.0019999999f, 0.01f, 0.0019999999f}, 0.59999996f, \
        1.0999999f, 0.85999995f, 0.59999996f, 0, 50, nullptr}}
SHEN_INLINE constexpr TrwvBowSprayEmitter kTrwvBowSprayDefaults[6] = TRWV_BOW_SPRAY_DEFAULTS;
extern TrwvBowSprayEmitter g_trwvBowSprayEmitters[6];
extern Vector3 g_trwvBowSprayOrigin;
extern uint32_t g_trwvBowSprayColour;
extern void *g_trwvBowSprayFile;
int32_t TRWV_LoadBowSprayEmitters(int32_t index, const Vector3 *origin, const char *directory, const char *filename);
void TRWV_FreeBowSprayEmitters();
void TRWV_SetBowSprayColour(int32_t unused, uint32_t alpha, uint32_t red, uint32_t green, uint32_t blue);

#endif

#endif
