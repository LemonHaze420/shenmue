#if !defined(__cplusplus) && !defined(SHENMUE_PLATFORM_DC_PARTICLES_HPP)
#define SHENMUE_PLATFORM_DC_PARTICLES_HPP
#include "platform/dc/sdk_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1 || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM))

struct ParticleChannel {
    uint32_t flags;
    int32_t count;
    void *particles;
    ModelPolygonContext context;
    Callback callback;
    int32_t spawnProbabilityQ15;
    Vector3 position;
#if SHENMUE_IS_DEMO || SHENMUE_IS_S1
    Vector3 velocity;
    Vector3 range;
#endif
    Vector3 velocityRange;
    float scaleX;
    float scaleY;
    uint32_t colour;
    void *textureSurface;
    union {
        uint32_t *texturePixels;
        void *user;
    } u;
};
typedef char ParticleChannelLayoutCheck1[(sizeof(ParticleChannel) == 0x68) ? 1 : -1];

void ParticleChannelCallbackNullsub();
extern const ParticleChannel kDefaultParticleChannel;
extern ParticleChannel g_particleChannels[16];
extern float g_particleClipDepthThreshold;
void DrawParticleChannels();
void ReleaseParticleChannelTextures();
void ReleaseParticleChannelTexture(int32_t index);
void SetParticleChannelActive(int32_t index, int32_t active);
void SetParticleChannelSpawnProbability(int32_t index, float probability);

#endif

#endif
