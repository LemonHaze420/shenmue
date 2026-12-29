#if !defined(__cplusplus) && !defined(SHENMUE_PLATFORM_DC_PARTICLE_SIMULATION_HPP)
#define SHENMUE_PLATFORM_DC_PARTICLE_SIMULATION_HPP
#include "platform/dc/particles_dc.h"
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1 || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM))
#include "platform/dc/ninja_dc.h"
#if SHENMUE_IS_S1 || SHENMUE_IS_S2
struct ParticleTextureSurface {
    KMSURFACEDESC surface;
    uint8_t retained20[8];
};
typedef char ParticleSimulationLayoutCheck1[(sizeof(ParticleTextureSurface) == 0x28) ? 1 : -1];
extern ParticleTextureSurface g_particleTextureSurfaces[16];
#else
extern KMSURFACEDESC g_particleTextureSurfaces[16];
#endif
typedef void (*ParticleUpdate)(Particle *, ParticleChannel *);
struct Particle {
    uint32_t flags;
    Vector3 position;
    Vector3 velocity;
    ParticleUpdate update;
    int32_t phase0;
    int32_t phase1;
    int32_t phase2;
    int32_t attribute;
    int32_t phaseStep0;
    int32_t phaseStep1;
    uint32_t colour;
    float scale;
};
struct CompactParticle {
    uint32_t flags;
    Vector3 position;
    Vector3 velocity;
    ParticleUpdate update;
};
typedef char ParticleSimulationLayoutCheck2[(sizeof(Particle) == 0x40) ? 1 : -1];
typedef char ParticleSimulationLayoutCheck5[(sizeof(CompactParticle) == 0x20) ? 1 : -1];
void SpawnInactiveParticle(Particle *particle, ParticleChannel *channel);
extern const Particle kDefaultParticle;
extern const CompactParticle kDefaultCompactParticle;
extern uint32_t g_particleSpawnSeed;
void InitializeParticleChannelParticles(int32_t index, int32_t count, int32_t compact, void *particles);
#if defined(SHENMUE_S1_SHC)
void InitializeParticleChannelWithSpawnMode(int32_t index, int32_t count, int32_t compact, void *particles, int32_t mode);
#endif
void SetParticleChannelCallback(int32_t index, ParticleUpdate callback);
void SetParticleChannelPositionRange(int32_t index, float x, float y, float z, float rangeX, float rangeY, float rangeZ);
void SetParticleChannelVelocityRange(int32_t index, float x, float y, float z, float rangeX, float rangeY, float rangeZ);
void SetParticleChannelSize(int32_t index, float width, float height);
int32_t SetParticleChannelTexture(int32_t index, int32_t width, int32_t height, uint32_t format, uint32_t *pixels);
void SetParticleChannelBlendMode(int32_t index, int32_t mode);
void SetParticleChannelDepthMode(int32_t index, int32_t enabled);

#endif

#endif
