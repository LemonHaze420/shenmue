#if defined(BKW0_SMOKE) || defined(SYW0_SMOKE)
#define LARGE_SMOKE_COUNT 2
#define SMOKE_COUNT (sizeof(smokePositions) / sizeof(smokePositions[0]))
#define LARGE_SMOKE_PARTICLES 40
#define LARGE_SMOKE_SIZE 0.05f
#if defined(SYW0_SMOKE)
#define smokePositions syw0SmokePositions
#define smokeIds syw0SmokeEffects
#define LARGE_SMOKE_ID (*(unsigned *)((char *)ids + offset))
void Syw0CreateSmoke(void)
#else
#define smokePositions bkw0SmokePositions
#define smokeIds bkw0Effects
void Bkw0CreateSmoke(void)
#endif
#else
#define LARGE_SMOKE_COUNT 1
#define SMOKE_COUNT 15
#define LARGE_SMOKE_PARTICLES 70
#define LARGE_SMOKE_SIZE 0.08f
void InitializeSmoke(void)
#endif
{
#if !defined(SYW0_SMOKE)
#define LARGE_SMOKE_ID smokeIds[i]
#endif
    int i;
    for (i = 0; i < LARGE_SMOKE_COUNT; i++) {
        Vector3 position = {333.1507873535156f, 127.98090362548828f, 247.7050018310547f};
        Vector3 volume = {0.1f, 0.0f, 0.1f};
        Vector3 variance = {0.0f, 0.0f, 0.0f};
        Vector3 velocity = {0.0f, 0.016f, 0.0f};
#if defined(SYW0_SMOKE)
        unsigned effect, offset, *ids;
#endif
        position.x = smokePositions[i].x;
        position.y = smokePositions[i].y;
        position.z = smokePositions[i].z;
#if defined(SYW0_SMOKE)
        effect = FTBL.CreateSmokeEffect(&position, &volume, LARGE_SMOKE_PARTICLES, LARGE_SMOKE_SIZE, 0, 0);
        ids = smokeIds;
        offset = i * sizeof(*ids);
        LARGE_SMOKE_ID = effect;
#else
        smokeIds[i] = FTBL.CreateSmokeEffect(&position, &volume, LARGE_SMOKE_PARTICLES, LARGE_SMOKE_SIZE, 0, 0);
#endif
        FTBL.SetSmokeEffectFadeFactor(LARGE_SMOKE_ID, 21);
        FTBL.SetSmokeEffectFalloff(LARGE_SMOKE_ID, 110);
        FTBL.SetParticleEffectColour(0, LARGE_SMOKE_ID, 0, 144, 144, 144);
        FTBL.SetParticleEffectInitialScale(0, LARGE_SMOKE_ID, 0.329f);
        FTBL.SetParticleEffectSize(0, LARGE_SMOKE_ID, 1.56f, 1.41f);
        FTBL.SetParticleEffectBirthRate(0, LARGE_SMOKE_ID, 0.0078f);
        FTBL.SetParticleEffectVelocity(0, LARGE_SMOKE_ID, &velocity, &variance);
        FTBL.ResumeParticleEffect(0, LARGE_SMOKE_ID);
    }
    for (i = LARGE_SMOKE_COUNT; i < SMOKE_COUNT; i++) {
        Vector3 position;
        Vector3 volume = {0.0f, 0.0f, 0.0f};
        Vector3 velocity;
        Vector3 variance;
        position.x = smokePositions[i].x;
        position.y = smokePositions[i].y;
        position.z = smokePositions[i].z;
        velocity.x = 0.0f;
        velocity.y = 0.0117647061124444f;
        velocity.z = 0.0f;
        variance.x = 0.0f;
        variance.y = 0.005098039284348488f;
        variance.z = 0.0f;
        smokeIds[i] = FTBL.CreateSmokeEffect(&position, &volume, 40, 0.06f, 0, 0);
        FTBL.SetSmokeEffectFadeFactor(smokeIds[i], 13);
        FTBL.SetSmokeEffectFalloff(smokeIds[i], 188);
        FTBL.SetParticleEffectColour(0, smokeIds[i], 0, 191, 194, 170);
        FTBL.SetParticleEffectInitialScale(0, smokeIds[i], 0.027450980618596077f);
        FTBL.SetParticleEffectSize(0, smokeIds[i], 0.6666666865348816f, 0.3921568691730499f);
        FTBL.SetParticleEffectBirthRate(0, smokeIds[i], 0.0235294122248888f);
        FTBL.SetParticleEffectVelocity(0, smokeIds[i], &velocity, &variance);
        FTBL.ResumeParticleEffect(0, smokeIds[i]);
    }
}
#undef LARGE_SMOKE_COUNT
#undef SMOKE_COUNT
#undef LARGE_SMOKE_PARTICLES
#undef LARGE_SMOKE_SIZE
#if defined(BKW0_SMOKE) || defined(SYW0_SMOKE)
#undef smokePositions
#undef smokeIds
#endif
#undef LARGE_SMOKE_ID
