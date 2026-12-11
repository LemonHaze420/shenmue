#pragma once
#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/events/event_dc.h"
#include "s2/event_utility_dc.h"
#define KESA_RYO SHEN_NAME4('R', 'Y', 'O', '_')
#define KESA_SHENHUA SHEN_NAME4('S', 'I', 'N', '_')
#define KESA_TORCH SHEN_NAME4('a', '2', '8', '7')
#define KESA_COMPANION_TORCH SHEN_NAME4('a', '2', '8', '8')
typedef struct KesaAuthorEntry {
    shen_name scene, lighting;
    unsigned int playerLight, companionLight;
    int audioScene;
    const char *cutscene, *authorPackage, *characterPackage;
} KesaAuthorEntry;
extern int kesaAuthorSelection;
extern unsigned int kesaTorchEffect;
extern int kesaFireEffect0, kesaFireEffect1, kesaSideFireEffects[3], kesaFireEffect5;
extern KesaAuthorEntry kesaAuthors[8];
extern shen_name kesaAuthorCharacters[2];
void KesaInitializeAuthor(void *data);
void KesaPrepareAuthor(int selection);
void KesaFinishAuthor(void);
void KesaParseLights(shen_name light);
void KesaOpeningTorchLoop(void *data);
void KesaOpeningWalkLoop(void *data);
void KesaTransitionWalkLoop(void *data);
void KesaCaveWalkLoop(void *data);
void KesaSwordDiscoveryLoop(void *data);
void KesaSwordPreparationLoop(void *data);
void KesaSwordActivationLoop(void *data);
void KesaEndingLoop(void *data);
void KesaSetupTorch(void);
void KesaCreateTorchEffect(void);
void KesaSetupLighting(void);
void KesaSetAuthorCharacters(void);
void KesaRestoreAuthorCharacters(void);
void KesaPrepareCharacter(shen_name character);
void KesaRestoreCharacter(shen_name character);
void KesaHideProp(shen_name character);
void KesaRestoreProp(shen_name character);
void KesaEndingFade(void *data);
void KesaEndingExit(void *data);

typedef struct KesaEnergyParticle {
    shen_name character;
    Vector3 position, scale;
    int reserved1c[3];
    float direction;
    Vector3 velocity;
    float maximumScale, scaleStep;
    int mode;
    int state;
    int delay, visible;
} KesaEnergyParticle;

int KesaMain(int selection);
void KesaInitializeAuthor(void *data);
void KesaPrepareAuthor(int selection);
void KesaFinishAuthor(void);
void KesaEndingFade(void *data);
void KesaEndingExit(void *data);
void KesaSetAuthorCharacters(void);
void KesaRestoreAuthorCharacters(void);
void KesaPrepareCharacter(shen_name character);
void KesaRestoreCharacter(shen_name character);
void KesaHideProp(shen_name character);
void KesaRestoreProp(shen_name character);
void KesaParseLights(shen_name light);
void KesaOpeningTorchLoop(void *data);
void KesaOpeningWalkLoop(void *data);
void KesaTransitionWalkLoop(void *data);
void KesaCaveWalkLoop(void *data);
void KesaSwordDiscoveryLoop(void *data);
int KesaAdvanceBeam(shen_name character, int part, int first, int last);
void KesaHideBeamObjects(void);
void KesaSwordPreparationLoop(void *data);
void KesaPrepareEnding(void *data);
void KesaSwordActivationLoop(void *data);
void KesaEndingLoop(void *data);
void KesaInitializeEnergyBall(int duration, int mode);
void CreateEnergyHierarchy(Vector3 *position, Vector3i *rotation);
void KesaInitializeFirstEnergyBall(void);
void KesaInitializeSecondEnergyBall(void);
void KesaInitializeThirdEnergyBall(void);
void KesaEnergyBallLoop(void *data);
void KesaEnergyBallRiseLoop(void *data);
void KesaEnergyBallFollowLoop(void *data);
void KesaUpdateEnergyParticles(KesaEnergyParticle *particles);
void KesaInitializeEnergyParticle(KesaEnergyParticle *particle);
void KesaFadeEnergyParticle(KesaEnergyParticle *particle);
void KesaMoveEnergyParticle(KesaEnergyParticle *particle);
void KesaInitializeEndingFire(void);
void KesaQueueFireGrowth(int effect, int positionIndex);
void KesaFireGrowthLoop(void *data);
void KesaCreateOpeningFire(void);
void KesaAttachTorch(void);
void KesaSetLight(void *data);
void KesaCreateTorchEffect(void);
void KesaSetupTorch(void);
void KesaResetLightTask(void);
void KesaLightNullsub(void);
void KesaConfigureTorchLights(void);
void KesaUpdateTorchLights(short playerLight, short companionLight);
void KesaFlickerLights(int playerLight, int companionLight);
void KesaSetupLighting(void);
void KesaSetupCaveObjects(void);
void KesaResetSparkHandles(void);
void KesaInitializeSpark(short channel, const Vector3 *position, float lifetime, float rateScale);
void KesaUpdateSpark(short channel, const Vector3 *position, int sizeMode);
void KesaStopSpark(short channel);
void KesaFreeSpark(short channel);
void KesaQueueSpark(short channel, const Vector3 *position, int duration, int delay, int sizeMode);
void KesaSparkLoop(void *data);
void KesaFreeAllSparks(void);

#define glow SHEN_NAME4('a', '9', '5', '6')
#define energy SHEN_NAME4('E', 'N', 'R', 'G')
#define ripple SHEN_NAME4('R', 'P', 'L', '3')
#define rippleRoot SHEN_NAME4('r', 'p', 'l', '3')
#define beamOne SHEN_NAME4('a', '9', '2', '2')
#define beamTwo SHEN_NAME4('a', '9', '2', '4')
#define ENERGY_BASE SHEN_NAME4('B', 'A', 'S', 'E')
#define ENERGY_PIVOT SHEN_NAME4('B', 'A', 'S', '2')
#define ENERGY_BALL SHEN_NAME4('B', 'A', 'L', 'L')
#define ENERGY_DUMMY SHEN_NAME4('d', 'u', 'm', 'y')
#define EFFECT_ONE SHEN_NAME4('E', 'F', 'F', '1')
#define EFFECT_TWO SHEN_NAME4('E', 'F', 'F', '2')
#define RIPPLE_ONE SHEN_NAME4('R', 'P', 'L', '1')
#define RIPPLE_TWO SHEN_NAME4('R', 'P', 'L', '2')
#define ENERGY_IDLE SHEN_NAME4('I', 'D', 'L', 'E')
#define ENERGY_INIT SHEN_NAME4('I', 'N', 'I', 'T')
#define ENERGY_FADE SHEN_NAME4('F', 'A', 'D', 'E')
#define ENERGY_MOVE SHEN_NAME4('M', 'O', 'V', 'E')

typedef struct Vector4 {
    float x, y, z, w;
} Vector4;
typedef struct KesaFireGrowthWork {
    unsigned int effect, frame;
    float width, height, scalar, radiusX, radiusY, gain;
} KesaFireGrowthWork;
typedef struct KesaSparkWork {
    short channel, reserved02;
    int duration, endFrame;
} KesaSparkWork;

extern int kesaAuthorSelection;
extern unsigned int kesaTorchEffect;
extern int kesaFireEffect0, kesaFireEffect1, kesaSideFireEffects[3], kesaFireEffect5;
extern shen_name kesaAuthorCharacters[2];
extern KesaAuthorEntry kesaAuthors[8];
extern Vector3 kesaOpeningEndPosition;
extern Vector3i kesaOpeningEndRotation;
extern Vector3 kesaCaveEndPosition;
extern Vector3i kesaCaveEndRotation;
extern Vector3 kesaBeamHiddenScale;
extern Vector3 kesaBeamVisibleScale;
extern Vector3i kesaPreparationRotation;
extern Vector3 kesaPreparationZero;
extern Vector3 kesaHiddenTorchPosition;
extern Vector3 kesaVisibleSpecularScale;
extern Vector3 kesaHiddenSpecularScale;
extern unsigned short kesaEndingFirePalette[16];
extern Vector3 sunPosition, sparkPosition, firePosition;
extern Vector3 kesaEndingFirePositions[8];
extern int kesaEndingLight;
extern float kesaEndingFog;
extern Vector3 kesaEnergyPivotPosition;
extern Vector3i kesaEnergyPivotRotation;
extern Vector3 kesaEnergyFirstPosition;
extern Vector3i kesaEnergyFirstRotation;
extern Vector3 kesaEnergyEffectPosition;
extern Vector3i kesaEnergyEffectRotation;
extern Vector3 kesaEnergySecondPosition;
extern Vector3i kesaEnergySecondRotation;
extern Vector3i kesaEnergyThirdRotation;
extern unsigned short kesaFirePalette[16];
extern Vector3 kesaTorchPosition;
extern Vector3i kesaTorchRotation;
extern int kesaFlickerStep, kesaFlickerPhase;
extern int kesaTorchLightEnabled;
extern Vector3 kesaCaveEntryPosition;
extern Vector3 kesaCaveEndingPosition;
extern Vector3i kesaCaveEntryRotation;
extern Vector3i kesaCaveEndingRotation;
#else
#include "s2/area_event.hpp"
#include "s2/hlib.hpp"
#include "common/math.hpp"
#include <array>
#include "s2/area_names.hpp"
namespace shenmue::s2::areas {
inline constexpr shen_name KESA_RYO{SHEN_NAME(RYO_)}, KESA_SHENHUA{SHEN_NAME(SIN_)}, KESA_INVALID{0xffffffffU};
inline constexpr shen_name KESA_TORCH{SHEN_NAME(a287)}, KESA_COMPANION_TORCH{SHEN_NAME(a288)};
inline constexpr shen_name KESA_ENERGY_BASE{SHEN_NAME(BASE)}, KESA_ENERGY_PIVOT{SHEN_NAME(BAS2)}, KESA_ENERGY_BALL{SHEN_NAME(BALL)},
    KESA_ENERGY_DUMMY{SHEN_NAME(dumy)};
inline constexpr shen_name KESA_EFFECT_ONE{SHEN_NAME(EFF1)}, KESA_EFFECT_TWO{SHEN_NAME(EFF2)}, KESA_RIPPLE_ONE{SHEN_NAME(RPL1)},
    KESA_RIPPLE_TWO{SHEN_NAME(RPL2)};
struct KesaAuthorEntry {
    shen_name scene, lighting;
    std::uint32_t playerLight, companionLight;
    std::int32_t audioScene;
    std::uint32_t reserved14;
    const char *cutscene;
    const char *authorPackage;
    const char *characterPackage;
};
static_assert(sizeof(KesaAuthorEntry) == 0x30 && offsetof(KesaAuthorEntry, cutscene) == 0x18);
struct KesaEnergyParticle {
    shen_name character;
    Vector3 position, scale;
    std::byte reserved1c[12];
    float direction;
    Vector3 velocity;
    float maximumScale, scaleStep;
    std::int32_t mode;
    shen_name state;
    std::int32_t delay, visible;
};
static_assert(sizeof(KesaEnergyParticle) == 0x50 && offsetof(KesaEnergyParticle, state) == 0x44);
struct KesaSparkWork {
    std::uint16_t state;
    std::uint16_t reserved02;
    std::int32_t duration, endFrame;
};
static_assert(sizeof(KesaSparkWork) == 0xc);
extern std::int32_t kesaAuthorSelection, kesaTorchEffect;
extern std::array<std::int32_t, 6> kesaFireEffects;
extern std::array<KesaEnergyParticle, 40> kesaEnergyParticles;
extern std::int32_t kesaEnergyFrame, kesaEnergyDuration, kesaEnergyActiveParticles;
extern float kesaEnergyLifetime;
extern const std::array<KesaAuthorEntry, 8> kesaAuthors;
void AreaKESAInit();
void AreaKESAMain(std::uintptr_t argument);
void KesaCreateTorchEffect();
void KesaSetLight(void *);
void KesaSetupLighting();
void KesaUpdateTorchLights(std::uint32_t playerLight, std::uint32_t companionLight);
void KesaParseLights(shen_name light);
void KesaSetupTorch();
void KesaResetTorchLightState();
void KesaRestoreCharacter(shen_name character);
void KesaInitializeAuthor(void *);
void KesaFinishAuthor();
void KesaUpdateAuthorPostEffects(std::int32_t frame);
void KesaOpeningTorchLoop(void *);
void KesaOpeningWalkLoop(void *);
void KesaTransitionWalkLoop(void *);
void KesaCaveWalkLoop(void *);
void KesaSwordDiscoveryLoop(void *);
void KesaSwordPreparationLoop(void *);
void KesaSwordActivationLoop(void *);
void KesaEndingLoop(void *);
void KesaPrepareEnding(void *);
void KesaInitializeEnergyBall(std::int32_t mode);
void KesaEnergyBallLoop(void *);
void KesaEnergyBallRiseLoop(void *);
void KesaEnergyBallFollowLoop(void *);
void KesaInitializeEndingFire();
void KesaQueueFireGrowth(std::int32_t effect, std::int32_t light);
void KesaQueueSpark(const Vector3 &position, std::int32_t duration, std::int32_t sizeMode);
void KesaSparkLoop(void *);
void KesaInitializeSpark(const Vector3 &position, float scale);
void KesaUpdateSpark(const Vector3 &position, std::int32_t sizeMode);
void KesaFreeSpark();
void KesaResetSparkHandles();
void KesaResetSparkState();
void KesaResetSwordEffects();
void KesaResetAuthoredState();
extern const ScriptAreaDefinition areaKESAScriptDefinition;
} // namespace shenmue::s2::areas
#endif
