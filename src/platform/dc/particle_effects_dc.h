#if !defined(__cplusplus) && !defined(SHENMUE_PLATFORM_DC_PARTICLE_EFFECTS_HPP)
#define SHENMUE_PLATFORM_DC_PARTICLE_EFFECTS_HPP
#include "shenmue_dc.h"
#include "platform/dc/particles_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1 || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM))
#include "platform/dc/ninja_dc.h"

struct FftEffect {
    uint32_t flags;
    uint16_t *pixels;
    uint16_t colour;
    uint16_t retained0a;
    float speed;
    float intensity;
    float phaseStepScale;
    float amplitudes[80];
    float phases[256];
    float phaseSteps[256];
    float real[17][17];
    float imaginary[17][17];
};
typedef char ParticleEffectsLayout577[(sizeof(FftEffect) == 0x1260) ? 1 : -1];

struct TerrainPhase {
    float amplitude;
    float first;
    float firstStep;
    float second;
    float secondStep;
};
struct TerrainEffect {
    uint32_t flags;
    uint32_t colour;
    SHEN_BYTE retained08[0x58];
    TerrainPhase phases[8][8];
    float real[17][17];
    float imaginary[17][17];
};
struct TerrainChannel {
    KMSURFACEDESC surface;
    SHEN_BYTE retained20[8];
    uint32_t context[4];
    uint32_t flags;
};
typedef char ParticleEffectsLayout1294[(sizeof(TerrainPhase) == 0x14) ? 1 : -1];
typedef char ParticleEffectsLayout1339[(sizeof(KMSURFACEDESC) == 0x20) ? 1 : -1];
typedef char ParticleEffectsLayout1385[(sizeof(TerrainEffect) == 0xe68) ? 1 : -1];
typedef char ParticleEffectsLayout1603[(sizeof(TerrainChannel) == 0x3c) ? 1 : -1];

static const float kFftPhaseTurn = 6.283185f;
static const float kFftPhasePi = 3.1415925f;
static const float kFftTwiddleStep = 0.39269906f;
static const float kFftInverse16Scale = 0.0625f;
#if SHENMUE_IS_S1 || SHENMUE_IS_S2
extern const int32_t kFftPhaseModes[8][8];
#endif

#if SHENMUE_IS_S1 || SHENMUE_IS_S2
typedef FftEffect *FftEffectHandle;
#else
typedef int32_t FftEffectHandle;
extern FftEffect g_fftEffects[2];
#endif
static const float kFftDenormalEpsilon = 1.1920929e-07f;
extern TerrainEffect g_terrainEffects[2];
extern TerrainChannel g_terrainChannels[4];
extern Vector2 g_fftForwardTwiddles[32];
extern Vector2 g_fftBackwardTwiddles[32];
void InitializeFftTwiddles();
void InitializeFftPhaseSteps(float *steps, float scale);
void FftReverse16(Vector2 *values);
void FftRadix4(Vector2 *values, int32_t logSize, const Vector2 *twiddles);
void FftInverseHalves(Vector2 *values, int32_t logSize);
void FftInverseScale(Vector2 *values, int32_t logSize, const float *scale);
void FftInverse16(Vector2 *values);
void SetFftEffectActive(FftEffectHandle handle, int32_t active);
#if SHENMUE_IS_S1 || SHENMUE_IS_S2
void InitializeFftEffect(FftEffect *effect);
#endif
void UpdateFftEffect(FftEffectHandle handle);
void SetFftEffectPixels(FftEffectHandle handle, uint16_t *pixels);
void SetFftEffectColour(FftEffectHandle handle, int16_t colour);
float *BuildFftFalloff(float exponent, float *table);
float *ScaleFftFalloff(float scale, float *table);
void SetFftEffectFalloff(FftEffectHandle handle, const float *table);
void SetFftEffectPhaseScale(FftEffectHandle handle, float scale);
uint32_t GetTerrainTextureSize(uint32_t size);
uint32_t *SetTerrainChannelTexture(int8_t index, uint32_t format, int32_t width, int32_t height, uint32_t *pixels, uint32_t flags);

#endif

#endif
