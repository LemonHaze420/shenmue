#if !defined(__cplusplus) && !defined(SHENMUE_S1_CLOTH_WIND_DC_HPP)
#define SHENMUE_S1_CLOTH_WIND_DC_HPP
#include "shenmue_dc.h"
#include "s1/cloth_model_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
extern uint32_t g_clothNoisePhase;
extern uint32_t g_clothWavePhase;
extern uint32_t g_clothNoiseStep;
extern uint32_t g_clothWindYaw;
extern float g_clothWindBase;
extern float g_clothWindNoiseScale;
extern uint32_t g_clothWaveSpatialStep;
extern float g_clothWaveAmplitude;
extern uint32_t g_clothWaveStep;
extern float g_clothWindSine;
extern float g_clothWindGust;
#if SHENMUE_IS_S1
extern uint32_t g_clothWindYawBias;
#endif
float CLMD_CalculateWindGust(uint32_t phase);

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1
extern const float kClothMode4WindProfile[8][20];
extern const float kClothMode4ColumnEnvelope[20];
extern const float kClothMode4RowEnvelope[8];
extern const float kClothMode7WindProfile[4][10];
extern const float kClothMode9RowEnvelope[6];

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
SHEN_INLINE constexpr float kClothMode4WindProfile[8][20] = {
    {0.00000000f, 0.00000000f, 0.00000000f, 0.00000000f, 0.00000000f, 0.00000000f, 0.00000000f, 0.00000000f, 0.00000000f, 0.00000000f, 0.00000000f, 0.00000000f,
        0.00000000f, 0.00000000f, 0.00000000f, 0.00000000f, 0.00000000f, 0.00000000f, 0.00000000f, 0.00000000f},
    {0.29999998f, 0.39999998f, 0.39999998f, 0.29999998f, 0.29999998f, 0.099999994f, 0.29999998f, 0.29999998f, 0.39999998f, 0.39999998f, 0.39999998f,
        0.29999998f, 0.19999999f, 0.099999994f, 0.099999994f, 0.00000000f, 0.00000000f, 0.099999994f, 0.099999994f, 0.19999999f},
    {0.29999998f, 0.5f, 0.5f, 0.39999998f, 0.29999998f, 0.19999999f, 0.29999998f, 0.29999998f, 0.5f, 0.5f, 0.5f, 0.29999998f, 0.19999999f, 0.19999999f,
        0.099999994f, 0.00000000f, 0.00000000f, 0.099999994f, 0.19999999f, 0.19999999f},
    {0.39999998f, 0.59999996f, 0.59999996f, 0.39999998f, 0.39999998f, 0.29999998f, 0.39999998f, 0.39999998f, 0.59999996f, 0.59999996f, 0.59999996f, 0.39999998f,
        0.29999998f, 0.19999999f, 0.099999994f, 0.00000000f, 0.00000000f, 0.099999994f, 0.19999999f, 0.29999998f},
    {0.5f, 0.7f, 0.7f, 0.5f, 0.59999996f, 0.59999996f, 0.59999996f, 0.59999996f, 0.7f, 0.7f, 0.7f, 0.5f, 0.39999998f, 0.29999998f, 0.19999999f, 0.00000000f,
        0.00000000f, 0.19999999f, 0.29999998f, 0.39999998f},
    {0.79999995f, 0.79999995f, 0.79999995f, 0.79999995f, 0.79999995f, 0.9f, 0.79999995f, 0.79999995f, 0.79999995f, 0.79999995f, 0.79999995f, 0.79999995f, 0.7f,
        0.59999996f, 0.5f, 0.00000000f, 0.00000000f, 0.5f, 0.59999996f, 0.7f},
    {0.79999995f, 0.9f, 0.9f, 0.79999995f, 0.9f, 1.00000000f, 0.9f, 0.79999995f, 0.9f, 0.9f, 0.9f, 0.79999995f, 0.79999995f, 0.79999995f, 0.59999996f,
        0.099999994f, 0.099999994f, 0.59999996f, 0.79999995f, 0.79999995f},
    {1.00000000f, 1.00000000f, 1.00000000f, 1.00000000f, 1.00000000f, 1.19999993f, 1.00000000f, 1.00000000f, 1.00000000f, 1.00000000f, 1.00000000f, 1.00000000f,
        0.9f, 0.9f, 0.79999995f, 0.19999999f, 0.19999999f, 0.79999995f, 0.9f, 0.9f}};
SHEN_INLINE constexpr float kClothMode4ColumnEnvelope[20] = {1.00000000f, 1.00000000f, 1.00000000f, 1.00000000f, 1.00000000f, 0.79999995f, 1.00000000f,
    1.00000000f, 1.00000000f, 1.00000000f, 1.00000000f, 1.00000000f, 0.79999995f, 0.5f, 0.00000000f, 0.5f, 0.79999995f, 1.00000000f, 1.00000000f, 1.00000000f};
SHEN_INLINE constexpr float kClothMode4RowEnvelope[10] = {
    0.00000000f, 0.19999999f, 0.5f, 0.79999995f, 1.00000000f, 1.00000000f, 1.00000000f, 1.00000000f, 4.00000000f, 0.00000000f};
#if defined(SHENMUE_S1_SHC)
void CLMD_ConstrainDistance(const Vector3 *anchor, const Vector3 *point, Vector3 *out, float length);
#else
Vector3 CLMD_ConstrainDistance(const Vector3 *point, const Vector3 *anchor, float length);
#endif

#endif

#endif
