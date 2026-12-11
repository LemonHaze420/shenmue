#include "s2/areas/area_kesa.hpp"
#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/kesa_tables.hpp"
#include "s2/author.hpp"
#include "s2/camera.hpp"
#include "s2/particle_effects.hpp"
#include <bit>
#include <cmath>
namespace shenmue::s2::areas {
namespace {
struct FireGrowthWork {
    std::uint32_t effect, frame;
    float width, height, scalar, radiusX, radiusY, gain;
};
static_assert(sizeof(FireGrowthWork) == 0x20);
constexpr Vector3 firePositions[]{{136.17f, 106.64f, -10.8f}, {139.3f, 109.75f, -11.3f}, {134.07f, 107.19f, -13.497f}, {132.267f, 107.99f, -15.31f},
    {129.535f, 108.8f, -17.116f}, {125.854f, 108.26f, -17.91f}, {121.573f, 107.77f, -18.812f}, {117.73f, 110.28f, -19.855f}};
std::array<std::uint16_t, 5> sparkEffects, sparkFineEffects;
Vector3 sparkPreviousPosition;
float sparkRateScale;

} // namespace

namespace {
void ApplyFireGrowth(const FireGrowthWork &work);
void FireGrowthLoop(void *data);
} // namespace
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_KESA_FIRE_DATA)
Vector3 kesaEndingFirePositions[8] = {{136.17f, 106.64f, -10.8f}, {139.3f, 109.75f, -11.3f}, {134.07f, 107.19f, -13.497f}, {132.267f, 107.99f, -15.31f},
    {129.535f, 108.8f, -17.116f}, {125.854f, 108.26f, -17.91f}, {121.573f, 107.77f, -18.812f}, {117.73f, 110.28f, -19.855f}};
unsigned short kesaEndingFirePalette[16] = {0x311, 0x311, 0x411, 0x511, 0x612, 0x712, 0xa32, 0xb32, 0xb42, 0xc50, 0xd70, 0xe70, 0xe80, 0xfa0, 0xfc3, 0xfd6};
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_KESA_SPARK_DATA)
static short kesaSparkEffects[4];
static short kesaSparkFineEffects[4];
static Vector3 kesaSparkPreviousPositions[4];
static float kesaSparkRateScales[4];
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_KESA_SPARK)
void KesaResetSparkHandles(void) {
    int i;
    for (i = 0; i < 4; ++i) {
        kesaSparkEffects[i] = -1;
        kesaSparkFineEffects[i] = -1;
    }
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
void KesaResetSparkHandles() {
    for (std::size_t index = 0; index < 4; ++index)
        sparkEffects[index] = sparkFineEffects[index] = 0xffffU;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_KESA_SPARK)
void KesaInitializeSpark(short channel, const Vector3 *position, float lifetime, float rateScale) {
    Vector3 volume = {0.1f, 0.0f, 0.1f};
    Vector3 fineVolume = {0.05f, 0.0f, 0.05f};
    Vector3 velocity = {0.0f, 0.1f, 0.0f};
    Vector3 fineVelocity = {0.05f, 0.03f, 0.0f};
    Vector3 variance = {0.5f, 0.5f, 0.5f};
    Vector3 fineVariance = {0.02f, 0.02f, 0.02f};
    if (channel < 5 && kesaSparkEffects[channel] == -1) {
        kesaSparkEffects[channel] = (short)FTBL.CreateSplashEffect(position, &volume, 300, 0.0f, 0, lifetime, 0, 0);
        FTBL.SetParticleEffectColour(1, kesaSparkEffects[channel], 255, 255, 112, 16);
        FTBL.SetParticleEffectVelocity(1, kesaSparkEffects[channel], &velocity, &variance);
        FTBL.SetParticleEffectSize(1, kesaSparkEffects[channel], 0.03f, 0.03f);
        FTBL.ResumeParticleEffect(1, kesaSparkEffects[channel]);
        kesaSparkFineEffects[channel] = (short)FTBL.CreateSplashEffect(position, &fineVolume, 1000, 0.0f, 0, lifetime, 0, 0);
        FTBL.SetParticleEffectColour(1, kesaSparkFineEffects[channel], 255, 255, 160, 32);
        FTBL.SetParticleEffectVelocity(1, kesaSparkFineEffects[channel], &fineVelocity, &fineVariance);
        FTBL.SetParticleEffectSize(1, kesaSparkFineEffects[channel], 0.03f, 0.03f);
        FTBL.ResumeParticleEffect(1, kesaSparkFineEffects[channel]);
        kesaSparkRateScales[channel] = rateScale;
        kesaSparkPreviousPositions[channel].x = position->x;
        kesaSparkPreviousPositions[channel].y = position->y;
        kesaSparkPreviousPositions[channel].z = position->z;
    }
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
void KesaInitializeSpark(const Vector3 &position, float scale) {
    if (sparkEffects[0] != 0xffffU)
        return;
    sparkEffects[0] = static_cast<std::uint16_t>(
        CreateSplashEffect(position, {.1f, 0, .1f}, 300, 0, shen_name{0}, std::bit_cast<std::int32_t>(position.y - 1), nullptr, nullptr));
    SetParticleEffectColour(1, sparkEffects[0], 255, 255, 112, 16);
    SetParticleEffectVelocity(1, sparkEffects[0], {0, .1f, 0}, {.5f, .5f, .5f});
    SetParticleEffectSize(1, sparkEffects[0], .03f, .03f);
    ResumeParticleEffect(1, sparkEffects[0]);
    sparkFineEffects[0] = static_cast<std::uint16_t>(
        CreateSplashEffect(position, {.05f, 0, .05f}, 1000, 0, shen_name{0}, std::bit_cast<std::int32_t>(position.y - 1), nullptr, nullptr));
    SetParticleEffectColour(1, sparkFineEffects[0], 255, 255, 160, 32);
    SetParticleEffectVelocity(1, sparkFineEffects[0], {.05f, .03f, 0}, {.02f, .02f, .02f});
    SetParticleEffectSize(1, sparkFineEffects[0], .03f, .03f);
    ResumeParticleEffect(1, sparkFineEffects[0]);
    sparkRateScale = scale;
    sparkPreviousPosition = position;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_KESA_SPARK)
void KesaUpdateSpark(short channel, const Vector3 *position, int sizeMode) {
    Vector3 camera;
    Vector3 volume = {0.1f, 0.0f, 0.1f};
    Vector3 fineVolume = {0.05f, 0.0f, 0.05f};
    Vector3 velocity = {0.05f, 1.03f, 0.0f};
    Vector3 variance = {0.02f, 0.02f, 0.02f};
    register float size __asm__("fr12");
    float distance, cameraDistance;
    int effect;
    if (channel < 5 && kesaSparkEffects[channel] != -1) {
        velocity.x = (position->x - kesaSparkPreviousPositions[channel].x) * 0.5f;
        velocity.y = 0.03f;
        velocity.z = (position->z - kesaSparkPreviousPositions[channel].z) * 0.5f;
        switch (sizeMode) {
        case 0:
            size = 0.0002f;
            break;
        case 1:
            size = 0.002f;
            break;
        default:
            size = 0.001f;
            break;
        }
        FTBL.camCtrlGetNextCamPos(&camera);
        cameraDistance = FTBL.GetEuclideanDistance(position, &camera);
        distance = FTBL.CalculatePlanarDistanceBetweenPoints(&kesaSparkPreviousPositions[channel], position);
        FTBL.SetParticleEffectPosition(1, kesaSparkEffects[channel], position, &volume);
        FTBL.SetParticleEffectBirthRate(1, kesaSparkEffects[channel], 0.1f);
        FTBL.SetParticleEffectBirthRate(1, kesaSparkEffects[channel], distance * distance * 0.3f * kesaSparkRateScales[channel]);
        effect = kesaSparkEffects[channel];
        size *= cameraDistance;
        FTBL.SetParticleEffectSize(1, effect, size, size);
        FTBL.SetParticleEffectPosition(1, kesaSparkFineEffects[channel], position, &fineVolume);
        FTBL.SetParticleEffectVelocity(1, kesaSparkFineEffects[channel], &velocity, &variance);
        FTBL.SetParticleEffectBirthRate(1, kesaSparkFineEffects[channel], distance * distance * 0.8f * kesaSparkRateScales[channel]);
        FTBL.SetParticleEffectBirthRate(1, kesaSparkFineEffects[channel], 0.1f);
        effect = kesaSparkFineEffects[channel];
        size += size;
        FTBL.SetParticleEffectSize(1, effect, size, size);
        kesaSparkPreviousPositions[channel].x = position->x;
        kesaSparkPreviousPositions[channel].y = position->y;
        kesaSparkPreviousPositions[channel].z = position->z;
    }
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
void KesaUpdateSpark(const Vector3 &position, std::int32_t sizeMode) {
    if (sparkEffects[0] == 0xffffU)
        return;
    const Vector3 velocity{(position.x - sparkPreviousPosition.x) * .5f, .03f, (position.z - sparkPreviousPosition.z) * .5f};
    Vector3 camera;
    camCtrlGetNextCamPos(&camera);
    const float dx = position.x - camera.x, dy = position.y - camera.y, dz = position.z - camera.z;
    const float size = std::sqrt(dx * dx + dy * dy + dz * dz) * (sizeMode == 0 ? .0002f : sizeMode == 1 ? .002f : .001f);
    const float movedX = position.x - sparkPreviousPosition.x, movedZ = position.z - sparkPreviousPosition.z;
    const float distance = std::sqrt(movedX * movedX + movedZ * movedZ);
    const Vector3 volume{.1f, 0, .1f};
    SetParticleEffectPosition(1, sparkEffects[0], &position, &volume);
    SetParticleEffectBirthRate(1, sparkEffects[0], .1f);
    SetParticleEffectBirthRate(1, sparkEffects[0], ((distance * distance) * .3f) * sparkRateScale);
    SetParticleEffectSize(1, sparkEffects[0], size, size);
    const Vector3 fineVolume{.05f, 0, .05f};
    SetParticleEffectPosition(1, sparkFineEffects[0], &position, &fineVolume);
    SetParticleEffectVelocity(1, sparkFineEffects[0], velocity, {.02f, .02f, .02f});
    SetParticleEffectBirthRate(1, sparkFineEffects[0], ((distance * distance) * .8f) * sparkRateScale);
    SetParticleEffectBirthRate(1, sparkFineEffects[0], .1f);
    SetParticleEffectSize(1, sparkFineEffects[0], size + size, size + size);
    sparkPreviousPosition = position;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_KESA_SPARK)
void KesaStopSpark(short channel) {
    if (channel < 5 && kesaSparkEffects[channel] != -1) {
        FTBL.SetParticleEffectBirthRate(1, kesaSparkEffects[channel], 0.0f);
        FTBL.SetParticleEffectBirthRate(1, kesaSparkFineEffects[channel], 0.0f);
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_KESA_SPARK)
void KesaFreeSpark(short channel) {
    if (channel < 5 && kesaSparkEffects[channel] != -1) {
        FTBL.FreeParticleEffect(1, kesaSparkEffects[channel]);
        FTBL.FreeParticleEffect(1, kesaSparkFineEffects[channel]);
        kesaSparkEffects[channel] = -1;
        kesaSparkFineEffects[channel] = -1;
    }
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
void KesaFreeSpark() {
    if (sparkEffects[0] != 0xffffU) {
        FreeParticleEffect(1, sparkEffects[0]);
        FreeParticleEffect(1, sparkFineEffects[0]);
        sparkEffects[0] = sparkFineEffects[0] = 0xffffU;
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_KESA_FREE_SPARKS)
void KesaFreeAllSparks(void) {
    int channel;
    for (channel = 0; channel < 4; ++channel)
        KesaFreeSpark(channel);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_KESA_TORCH_EFFECT)
void KesaCreateTorchEffect(void) {
    Vector3 zero = {0, 0, 0};
    if (kesaTorchEffect == 0xffffffffU) {
        kesaTorchEffect = FTBL.CreateFireEffect(&zero, .2f, .5f, 0, 4);
        FTBL.SetFirePalette(kesaTorchEffect, kesaFirePalette);
        FTBL.SetFireFalloff(kesaTorchEffect, 3.1764705f, 6.7843137f, .70588237f);
        FTBL.SetFireFalloffScalar(kesaTorchEffect, -.23529412f);
        FTBL.SetParticleEffectSize(4, kesaTorchEffect, .2f, .5f);
        FTBL.SetParticleEffectPosition(4, kesaTorchEffect, &zero, &zero);
        FTBL.ResumeParticleEffect(4, kesaTorchEffect);
        FTBL.AttachFireEffect(kesaTorchEffect, KESA_TORCH, 152, 0.0f);
        FTBL.SetFirePosition(kesaTorchEffect, 9, &zero);
        FTBL.AttachFireInstance(kesaTorchEffect, 9, KESA_COMPANION_TORCH, 152, 0.0f);
    }
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
void KesaCreateTorchEffect() {
    if (kesaTorchEffect != -1)
        return;
    const Vector3 zero{0, 0, 0};
    kesaTorchEffect = static_cast<std::int32_t>(CreateFireEffect(zero, .2f, .5f, 0, 4));
    SetFirePalette(kesaTorchEffect, kesaFirePalette.data());
    SetFireFalloff(kesaTorchEffect, 3.1764705f, 6.7843137f, .70588237f);
    SetFireFalloffScalar(kesaTorchEffect, -.23529412f);
    SetParticleEffectSize(4, kesaTorchEffect, .2f, .5f);
    SetParticleEffectPosition(4, kesaTorchEffect, &zero, &zero);
    ResumeParticleEffect(4, kesaTorchEffect);
    AttachFireEffect(kesaTorchEffect, KESA_TORCH, 152, 0);
    SetFirePosition(kesaTorchEffect, 9, &zero);
    AttachFireInstance(kesaTorchEffect, 9, KESA_COMPANION_TORCH, 152, 0);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_KESA_FIRE)
void KesaInitializeEndingFire(void) {
    Vector3 zero = {0, 0, 0};
    int index;
    {
        int *effect = &kesaFireEffect0;
        *effect = FTBL.CreateFireEffect(&zero, .5f, .5f, 0, 1);
        FTBL.SetFirePalette(*effect, kesaEndingFirePalette);
        FTBL.SetFireFalloffScalar(*effect, -.21568628f);
        FTBL.SetFireFalloff(*effect, 3.1764705f, 6.3137255f, .8627451f);
        FTBL.SetParticleEffectSize(4, *effect, .11764706f, .43137255f);
        FTBL.ResumeParticleEffect(4, kesaFireEffect0);
    }
    for (index = 0; index < 3; ++index) {
        kesaSideFireEffects[index] = FTBL.CreateFireEffect(&zero, .2f, .5f, 0, 0);
        FTBL.SetFirePalette(kesaSideFireEffects[index], kesaEndingFirePalette);
        FTBL.SetParticleEffectPosition(4, kesaSideFireEffects[index], &zero, &zero);
        FTBL.SetFireFalloff(kesaSideFireEffects[index], 3.1764705f, 6.7843137f, .70588237f);
        FTBL.SetFireFalloffScalar(kesaSideFireEffects[index], -.29803923f);
        FTBL.SetParticleEffectSize(4, kesaSideFireEffects[index], 0.0f, 0.0f);
    }
    {
        int *effect = &kesaFireEffect1;
        *effect = FTBL.CreateFireEffect(&zero, .2f, .5f, 0, 4);
        FTBL.SetFirePalette(*effect, kesaEndingFirePalette);
        FTBL.SetParticleEffectPosition(4, *effect, &zero, &zero);
        FTBL.SetFireFalloff(*effect, 3.1764705f, 6.7843137f, .70588237f);
        FTBL.SetFireFalloffScalar(*effect, -.29803923f);
        FTBL.SetParticleEffectSize(4, *effect, .98039216f, 1.5294118f);
    }
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
void KesaInitializeEndingFire() {
    const Vector3 zero{0, 0, 0};
    kesaFireEffects[0] = static_cast<std::int32_t>(CreateFireEffect(zero, .5f, .5f, 0, 1));
    SetFirePalette(kesaFireEffects[0], kesaFirePalette.data());
    SetFireFalloffScalar(kesaFireEffects[0], -.21568628f);
    SetFireFalloff(kesaFireEffects[0], 3.1764705f, 6.3137255f, .8627451f);
    SetParticleEffectSize(4, kesaFireEffects[0], .11764706f, .43137255f);
    ResumeParticleEffect(4, kesaFireEffects[0]);
    for (std::int32_t index = 2; index < 5; ++index) {
        kesaFireEffects[index] = static_cast<std::int32_t>(CreateFireEffect(zero, .2f, .5f, 0, 0));
        SetFirePalette(kesaFireEffects[index], kesaFirePalette.data());
        SetParticleEffectPosition(4, kesaFireEffects[index], &zero, &zero);
        SetFireFalloff(kesaFireEffects[index], 3.1764705f, 6.7843137f, .70588237f);
        SetFireFalloffScalar(kesaFireEffects[index], -.29803923f);
        SetParticleEffectSize(4, kesaFireEffects[index], 0, 0);
    }
    kesaFireEffects[1] = static_cast<std::int32_t>(CreateFireEffect(zero, .2f, .5f, 0, 4));
    SetFirePalette(kesaFireEffects[1], kesaFirePalette.data());
    SetParticleEffectPosition(4, kesaFireEffects[1], &zero, &zero);
    SetFireFalloff(kesaFireEffects[1], 3.1764705f, 6.7843137f, .70588237f);
    SetFireFalloffScalar(kesaFireEffects[1], -.29803923f);
    SetParticleEffectSize(4, kesaFireEffects[1], .98039216f, 1.5294118f);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_KESA_FIRE)
void KesaQueueFireGrowth(int effect, int positionIndex) {
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(KesaFireGrowthLoop, 4, 11, sizeof(KesaFireGrowthWork), SHEN_NAME4('f', 'i', 'r', 'e'));
    KesaFireGrowthWork *work = FTBL.HLib_GetTaskParameter(task);
    work->effect = effect;
    work->frame = 0;
    work->width = 0;
    work->height = 0;
    work->scalar = 0;
    work->radiusX = 0;
    work->radiusY = 0;
    work->gain = 0;
    FTBL.SetFireFalloff(effect, 3.1764705f, 6.7843137f, .70588237f);
    FTBL.SetFireFalloffScalar(effect, -.29803923f);
    FTBL.SetParticleEffectSize(4, effect, .98039216f, 1.5294118f);
    FTBL.SetParticleEffectSize(4, effect, 0.0f, 0.0f);
    FTBL.SetParticleEffectPosition(4, effect, &kesaEndingFirePositions[positionIndex], &kesaEndingFirePositions[positionIndex]);
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
void KesaQueueFireGrowth(std::int32_t effect, std::int32_t positionIndex) {
    auto *task = HLib::EnqueueTaskWithParameter(FireGrowthLoop, 4, 0x0b, sizeof(FireGrowthWork), SHEN_NAME(fire));
    auto &work = *static_cast<FireGrowthWork *>(HLib::GetTaskParameter(task));
    work.effect = effect;
    work.frame = 0;
    SetFireFalloff(effect, 3.1764705f, 6.7843137f, .70588237f);
    SetFireFalloffScalar(effect, -.29803923f);
    SetParticleEffectSize(4, effect, .98039216f, 1.5294118f);
    SetParticleEffectSize(4, effect, 0, 0);
    SetParticleEffectPosition(4, effect, &firePositions[positionIndex], &firePositions[positionIndex]);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_KESA_FIRE)
static inline void ApplyFireGrowth(KesaFireGrowthWork *work) {
    FTBL.SetFireFalloff(work->effect, work->radiusX, work->radiusY, work->gain);
    FTBL.SetParticleEffectSize(4, work->effect, work->width, work->height);
    FTBL.SetFireFalloffScalar(work->effect, work->scalar);
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
namespace {
void ApplyFireGrowth(const FireGrowthWork &work) {
    SetFireFalloff(work.effect, work.radiusX, work.radiusY, work.gain);
    SetParticleEffectSize(4, work.effect, work.width, work.height);
    SetFireFalloffScalar(work.effect, work.scalar);
}
} // namespace
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_KESA_FIRE)
void KesaFireGrowthLoop(void *data) {
    KesaFireGrowthWork *work = data;
    if (work->frame == 0) {
        work->width = 0;
        work->height = 0;
        work->radiusX = 2.3137255f;
        work->radiusY = 5.5294118f;
        work->gain = .70588237f;
        work->scalar = -.19607843f;
        ApplyFireGrowth(work);
        FTBL.ResumeParticleEffect(4, work->effect);
    } else if (work->frame == 15) {
        work->width = 2.0784314f;
        work->height = 2.1568627f;
        work->radiusX = 3.490196f;
        work->radiusY = 7.098039f;
        work->scalar = -.20980392f;
        ApplyFireGrowth(work);
    } else if (work->frame == 28) {
        work->width = .98039216f;
        work->height = 1.5294118f;
        work->radiusX = 3.1764705f;
        work->radiusY = 6.7843137f;
        work->scalar = -.29803923f;
        ApplyFireGrowth(work);
        FTBL.HLib_DestroyCurrentEventTask();
    }
    if (work->frame <= 4) {
        work->width -= -.086274512f;
        work->height -= -.10196079f;
        FTBL.SetParticleEffectSize(4, work->effect, work->width, work->height);
    } else if (work->frame - 5 <= 9) {
        work->width -= -.16470589f;
        work->height -= -.16470587f;
        work->scalar -= .001372549f;
        work->radiusX -= -.11764705f;
        work->radiusY -= -.15686274f;
        FTBL.SetParticleEffectSize(4, work->effect, work->width, work->height);
        FTBL.SetFireFalloff(work->effect, work->radiusX, work->radiusY, work->gain);
        FTBL.SetFireFalloffScalar(work->effect, work->scalar);
    } else if (work->frame - 15 <= 12) {
        work->width -= .08446455f;
        work->height -= .048265457f;
        work->scalar -= .0067873308f;
        work->radiusX -= .024132729f;
        work->radiusY -= .030165892f;
        FTBL.SetFireFalloff(work->effect, work->radiusX, work->radiusY, work->gain);
        FTBL.SetParticleEffectSize(4, work->effect, work->width, work->height);
        FTBL.SetFireFalloffScalar(work->effect, work->scalar);
    }
    ++work->frame;
    if (!FTBL.EV_authSceneCtrl(-1))
        FTBL.HLib_DestroyCurrentEventTask();
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
namespace {
void FireGrowthLoop(void *data) {
    auto &work = *static_cast<FireGrowthWork *>(data);
    if (work.frame == 0) {
        work.width = 0;
        work.height = 0;
        work.radiusX = 2.3137255f;
        work.radiusY = 5.5294118f;
        work.gain = .70588237f;
        work.scalar = -.19607843f;
        ApplyFireGrowth(work);
        ResumeParticleEffect(4, work.effect);
    } else if (work.frame == 15) {
        work.width = 2.0784314f;
        work.height = 2.1568627f;
        work.radiusX = 3.490196f;
        work.radiusY = 7.098039f;
        work.scalar = -.20980392f;
        ApplyFireGrowth(work);
    } else if (work.frame == 28) {
        work.width = .98039216f;
        work.height = 1.5294118f;
        work.radiusX = 3.1764705f;
        work.radiusY = 6.7843137f;
        work.scalar = -.29803923f;
        ApplyFireGrowth(work);
        HLib::DestroyCurrentTask();
    }
    if (work.frame <= 4) {
        work.width += .086274512f;
        work.height += .10196079f;
        SetParticleEffectSize(4, work.effect, work.width, work.height);
    } else if (work.frame - 5 <= 9) {
        work.width += .16470589f;
        work.height += .16470587f;
        work.radiusX += .11764705f;
        work.radiusY += .15686274f;
        work.scalar -= .001372549f;
        SetParticleEffectSize(4, work.effect, work.width, work.height);
        SetFireFalloff(work.effect, work.radiusX, work.radiusY, work.gain);
        SetFireFalloffScalar(work.effect, work.scalar);
    } else if (work.frame - 15 <= 12) {
        work.width -= .08446455f;
        work.height -= .048265457f;
        work.radiusX -= .024132729f;
        work.radiusY -= .030165892f;
        work.scalar -= .0067873308f;
        SetFireFalloff(work.effect, work.radiusX, work.radiusY, work.gain);
        SetParticleEffectSize(4, work.effect, work.width, work.height);
        SetFireFalloffScalar(work.effect, work.scalar);
    }
    ++work.frame;
    if (!EV_authSceneCtrl(AuthSceneCtrl::IsLoaded))
        HLib::DestroyCurrentTask();
}
} // namespace
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_KESA_SPARK_TASK)
void KesaQueueSpark(short channel, const Vector3 *position, int duration, int delay, int sizeMode) {
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(KesaSparkLoop, 6, 11, sizeof(KesaSparkWork), SHEN_NAME4('s', 'p', 'r', 'k'));
    KesaSparkWork *work;
    if (delay > 0)
        FTBL.HLib_SetupTimedTask(task, delay);
    work = FTBL.HLib_GetTaskParameter(task);
    work->channel = channel;
    work->duration = duration;
    work->endFrame = duration + 60;
    KesaInitializeSpark(channel, position, position->y - 1.0f, 2.0f);
    KesaUpdateSpark(channel, position, sizeMode);
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
void KesaQueueSpark(const Vector3 &position, std::int32_t duration, std::int32_t sizeMode) {
    auto *task = HLib::EnqueueTaskWithParameter(KesaSparkLoop, 6, 0x0b, sizeof(KesaSparkWork), SHEN_NAME(sprk));
    auto &work = *static_cast<KesaSparkWork *>(HLib::GetTaskParameter(task));
    work.state = 0;
    work.duration = duration;
    work.endFrame = duration + 60;
    KesaInitializeSpark(position, 2);
    KesaUpdateSpark(position, sizeMode);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_KESA_SPARK_TASK)
void KesaSparkLoop(void *data) {
    KesaSparkWork *work = data;
    if (--work->duration <= 0) {
        if (work->duration == 0)
            KesaStopSpark(work->channel);
        if (--work->endFrame <= 0) {
            KesaFreeSpark(work->channel);
            FTBL.HLib_DestroyCurrentTask();
        }
    }
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
void KesaSparkLoop(void *data) {
    auto &work = *static_cast<KesaSparkWork *>(data);
    if (--work.duration <= 0) {
        if (work.duration == 0 && work.state <= 4 && sparkEffects[work.state] != 0xffffU) {
            SetParticleEffectBirthRate(1, sparkEffects[work.state], 0);
            SetParticleEffectBirthRate(1, sparkFineEffects[work.state], 0);
        }
        if (--work.endFrame <= 0) {
            KesaFreeSpark();
            HLib::DestroyCurrentTask();
        }
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_KESA_OPENING_FIRE)
void KesaCreateOpeningFire(void) {
    Vector3 position = {53.98f, 96.2f, 117.3f};
    int *effect = &kesaFireEffect5;
    *effect = FTBL.CreateFireEffect(&position, .2f, .5f, 0, 0);
    FTBL.SetFirePalette(*effect, kesaFirePalette);
    FTBL.SetFireFalloff(*effect, 3.14f, 4.94f, .78f);
    FTBL.SetFireFalloffScalar(*effect, -.15f);
    FTBL.SetParticleEffectSize(4, *effect, 0.0f, 0.0f);
    FTBL.SetParticleEffectPosition(4, *effect, &position, &position);
    FTBL.ResumeParticleEffect(4, kesaFireEffect5);
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
void KesaResetSparkState() {
    sparkEffects = {};
    sparkFineEffects = {};
    sparkPreviousPosition = {};
    sparkRateScale = 0;
}
} // namespace shenmue::s2::areas
#endif
