#include "s1/task/effe_particle_test_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)

#define EFFE_TEST_FLOAT(value) (*((const float *)(&(value))))
#define EFFE_TEST_BITS(value) (*((const int32_t *)(&(value))))

float g_particleTestScaleStep = 0.0f;

void EFFE_ParticleTestMove(Particle *particle, ParticleChannel *channel) {
    float alpha;
    particle->position.x += particle->velocity.x;
    particle->position.y += particle->velocity.y;
    particle->position.z += particle->velocity.z;
    particle->scale += g_particleTestScaleStep;
    alpha = EFFE_TEST_FLOAT(particle->attribute);
    alpha += EFFE_TEST_FLOAT(particle->phaseStep0);
    particle->attribute = EFFE_TEST_BITS(alpha);
    if (EFFE_TEST_FLOAT(particle->phaseStep1) > alpha) {

        particle->flags &= 0x7fffffffU;
        particle->update = SpawnInactiveParticle;
    }
    particle->colour = (particle->colour & 0x00ffffffU) | (((uint32_t)(((int32_t)(alpha * 255.0f)))) << 24);
}

#endif
