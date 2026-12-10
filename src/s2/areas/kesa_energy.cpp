#include "s2/areas/area_kesa.hpp"
#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/camera.hpp"
#include "s2/character.hpp"
#include "s2/event_characters.hpp"
#include "s2/event_runtime.hpp"
#include "s2/motion_work.hpp"
#include "s2/world_render.hpp"
#include <algorithm>
#include <cmath>
#include <cstring>
namespace shenmue::s2::areas {
std::array<KesaEnergyParticle, 40> kesaEnergyParticles;
std::int32_t kesaEnergyFrame, kesaEnergyDuration, kesaEnergyActiveParticles;
float kesaEnergyLifetime;
namespace {
constexpr shen_name idle{SHEN_NAME(IDLE)}, initialize{SHEN_NAME(INIT)}, fade{SHEN_NAME(FADE)}, move{SHEN_NAME(MOVE)};

} // namespace

namespace {
void CreateEnergyHierarchy(const Vector3 &position, const Vector3i &rotation);
void InitializeParticle(KesaEnergyParticle &particle);
void MoveParticle(KesaEnergyParticle &particle);
void ActivateParticles(std::int32_t count);
void UpdateParticles();
} // namespace
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_KESA_ENERGY_DATA)
Vector3 kesaEnergyPivotPosition = {0.0f, 0.02f, 0.0f};
Vector3i kesaEnergyPivotRotation = {0, 0, 0};
Vector3 kesaEnergyFirstPosition = {125.618f, 106.583f, 3.684f};
Vector3i kesaEnergyFirstRotation = {49152, 5188, 0};
Vector3 kesaEnergyEffectPosition = {0.0f, 0.02f, 0.0f};
Vector3i kesaEnergyEffectRotation = {0, 0, 0};
Vector3 kesaEnergySecondPosition = {115.74f, 106.3f, -14.93f};
Vector3i kesaEnergySecondRotation = {0, 0, 0};
Vector3i kesaEnergyThirdRotation = {32768, 0, 0};
static KesaEnergyParticle kesaEnergyParticles[40];
static float kesaEnergyWork[6];
static int kesaEnergyDuration;
static int kesaEnergyFrame;
static int kesaEnergyActiveParticles;
static float kesaEnergyLifetime;
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_KESA_ENERGY)
void KesaInitializeEnergyBall(int duration, int mode) {
    kesaEnergyDuration = duration;
    switch (mode) {
    case 0:
        KesaInitializeFirstEnergyBall();
        FTBL.HLib_EnqueueTaskWithoutParameter(KesaEnergyBallLoop, 6, 11, SHEN_NAME4('e', 'n', 'g', 'y'));
        break;
    case 1:
        KesaInitializeSecondEnergyBall();
        FTBL.HLib_EnqueueTaskWithoutParameter(KesaEnergyBallRiseLoop, 6, 11, SHEN_NAME4('e', 'n', 'g', 'y'));
        break;
    default:
        KesaInitializeThirdEnergyBall();
        FTBL.HLib_EnqueueTaskWithoutParameter(KesaEnergyBallFollowLoop, 6, 11, SHEN_NAME4('e', 'n', 'g', 'y'));
        break;
    }
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
void KesaInitializeEnergyBall(std::int32_t mode) {
    Vector3 position;
    Vector3i rotation;
    if (mode == 2) {
        EV_GetCharaPosition(SHEN_NAME(aa39), CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::World);
        rotation = {32768, 0, 0};
    } else if (mode == 1) {
        position = {115.74f, 106.3f, -14.93f};
        rotation = {-1, -1, -1};
    } else {
        position = {125.618f, 106.583f, 3.684f};
        rotation = {49152, 5188, 0};
    }
    CreateEnergyHierarchy(position, rotation);
    kesaEnergyFrame = 0;
    kesaEnergyDuration = mode == 0 ? 315 : (mode == 1 ? 180 : 264);
    if (mode == 0) {
        AT_SetLocalBaseChara(KESA_EFFECT_ONE, KESA_ENERGY_PIVOT);
        EV_AT_SetPos(KESA_EFFECT_ONE, EventTransformFlags::AllAxes, {0, 0, 0});
        EV_AT_SetAngY(KESA_EFFECT_ONE, EventTransformFlags::AllAxes, {16384, 0, 0});
        const Vector3 zeroScale{0, 0, 0};
        mtwkSetMotionworkScale3(KESA_EFFECT_ONE, &zeroScale);
        SetScenarioCharacterTransparency(KESA_EFFECT_ONE, 0);
        EV_EnableCharacterDisplay(KESA_EFFECT_ONE);
        AT_SetLocalBaseChara(KESA_EFFECT_ONE, KESA_INVALID);
        for (shen_name name : {KESA_RIPPLE_ONE, KESA_RIPPLE_TWO}) {
            AT_SetLocalBaseChara(name, KESA_ENERGY_PIVOT);
            EV_AT_SetPos(name, EventTransformFlags::AllAxes, {0, 0, 0});
            EV_AT_SetAngY(name, EventTransformFlags::AllAxes, {16384, name.name == KESA_RIPPLE_ONE.name ? 0 : 8192, 0});
            AT_SetLocalBaseChara(name, KESA_INVALID);
        }
        AT_SetLocalBaseChara(KESA_EFFECT_TWO, KESA_ENERGY_PIVOT);
        EV_AT_SetPos(KESA_EFFECT_TWO, EventTransformFlags::AllAxes, {0, .1f, 0});
        EV_AT_SetAngY(KESA_EFFECT_TWO, EventTransformFlags::AllAxes, {32768, 0, 0});
        const Vector3 effectScale{.09f, .15f, .09f};
        mtwkSetMotionworkScale3(KESA_EFFECT_TWO, &effectScale);
    }
    kesaEnergyLifetime = 50;
    kesaEnergyActiveParticles = mode == 0 ? 10 : 20;
    for (std::int32_t index = 0; index < 40; ++index) {
        auto &particle = kesaEnergyParticles[index];
        if (mode == 0) {
            particle.position = {0, .1f, 0};
            std::memset(particle.reserved1c, 0, sizeof(particle.reserved1c));
            particle.direction = -1;
            particle.mode = 0;
            particle.character = GetRandomNumberInRange(1) < .2f ? SHEN_NAME(EB_6) : SHEN_NAME(EB_7);
        } else {
            std::memset(particle.reserved1c, 0, sizeof(particle.reserved1c));
            particle.direction = 1;
            particle.mode = mode;
            particle.character = mode == 2 ? SHEN_NAME(KIRA) : (GetRandomNumberInRange(1) < .2f ? SHEN_NAME(EB_2) : SHEN_NAME(EB_0));
        }
        particle.visible = 0;
        if (index < kesaEnergyActiveParticles) {
            particle.state = initialize;
            particle.delay = shenGetRandomInt32(static_cast<std::int32_t>(kesaEnergyLifetime));
        } else {
            particle.state = idle;
            particle.delay = 0;
        }
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_KESA_ENERGY)
void CreateEnergyHierarchy(Vector3 *position, Vector3i *rotation) {
    FTBL.CreateEventCharacter(3, 0, ENERGY_BASE);
    FTBL.EV_AT_SetPos(ENERGY_BASE, 0x38000000, position);
    FTBL.EV_AT_SetAngY_0(ENERGY_BASE, 0x38000000, rotation, 0);
    FTBL.CreateEventCharacter(3, 0, ENERGY_PIVOT);
    FTBL.AT_SetLocalBaseChara(ENERGY_PIVOT, ENERGY_BASE);
    FTBL.EV_AT_SetPos(ENERGY_PIVOT, 0x38000000, &kesaEnergyPivotPosition);
    FTBL.EV_AT_SetAngY_0(ENERGY_PIVOT, 0x38000000, &kesaEnergyPivotRotation, 0);
    FTBL.CreateEventCharacter(3, 0, ENERGY_BALL);
    FTBL.AT_SetLocalBaseChara(ENERGY_BALL, ENERGY_PIVOT);
    FTBL.CreateEventCharacter(3, 0, ENERGY_DUMMY);
    kesaEnergyFrame = 0;
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
namespace {
void CreateEnergyHierarchy(const Vector3 &position, const Vector3i &rotation) {
    CreateEventCharacter(CharacterCreationHighModel, nullptr, KESA_ENERGY_BASE);
    EV_AT_SetPos(KESA_ENERGY_BASE, EventTransformFlags::AllAxes, position);
    EV_AT_SetAngY(KESA_ENERGY_BASE, EventTransformFlags::AllAxes, rotation);
    CreateEventCharacter(CharacterCreationHighModel, nullptr, KESA_ENERGY_PIVOT);
    AT_SetLocalBaseChara(KESA_ENERGY_PIVOT, KESA_ENERGY_BASE);
    EV_AT_SetPos(KESA_ENERGY_PIVOT, EventTransformFlags::AllAxes, {0, .02f, 0});
    EV_AT_SetAngY(KESA_ENERGY_PIVOT, EventTransformFlags::AllAxes, {-1, -1, -1});
    CreateEventCharacter(CharacterCreationHighModel, nullptr, KESA_ENERGY_BALL);
    AT_SetLocalBaseChara(KESA_ENERGY_BALL, KESA_ENERGY_PIVOT);
    CreateEventCharacter(CharacterCreationHighModel, nullptr, KESA_ENERGY_DUMMY);
}
} // namespace
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_KESA_ENERGY)
void KesaInitializeFirstEnergyBall(void) {
    KesaEnergyParticle *particle;
    Vector3 scale;
    Vector3 *effectPosition;
    int index;
    CreateEnergyHierarchy(&kesaEnergyFirstPosition, &kesaEnergyFirstRotation);
    FTBL.AT_SetLocalBaseChara(EFFECT_ONE, ENERGY_PIVOT);
    effectPosition = &kesaEnergyEffectPosition;
    effectPosition->y = 0;
    kesaEnergyEffectRotation.x = 16384;
    FTBL.EV_AT_SetPos(EFFECT_ONE, 0x38000000, effectPosition);
    FTBL.EV_AT_SetAngY_0(EFFECT_ONE, 0x38000000, &kesaEnergyEffectRotation, 0);
    scale.x = scale.y = scale.z = 0;
    FTBL.mtwkSetMotionworkScale3(EFFECT_ONE, &scale);
    FTBL.SetScenarioCharacterTransparency(EFFECT_ONE, 0.0f);
    FTBL.EV_EnableCharacterDisplay(EFFECT_ONE);
    FTBL.AT_SetLocalBaseChara(EFFECT_ONE, 0xffffffffU);
    FTBL.AT_SetLocalBaseChara(RIPPLE_ONE, ENERGY_PIVOT);
    FTBL.AT_SetLocalBaseChara(RIPPLE_TWO, ENERGY_PIVOT);
    FTBL.EV_AT_SetPos(RIPPLE_ONE, 0x38000000, effectPosition);
    FTBL.EV_AT_SetPos(RIPPLE_TWO, 0x38000000, effectPosition);
    FTBL.EV_AT_SetAngY_0(RIPPLE_ONE, 0x38000000, &kesaEnergyEffectRotation, 0);
    kesaEnergyEffectRotation.y = 8192;
    FTBL.EV_AT_SetAngY_0(RIPPLE_TWO, 0x38000000, &kesaEnergyEffectRotation, 0);
    FTBL.AT_SetLocalBaseChara(RIPPLE_ONE, 0xffffffffU);
    FTBL.AT_SetLocalBaseChara(RIPPLE_TWO, 0xffffffffU);
    FTBL.AT_SetLocalBaseChara(EFFECT_TWO, ENERGY_PIVOT);
    kesaEnergyEffectRotation.x = 32768;
    kesaEnergyEffectRotation.y = 0;
    effectPosition->y = 0.1f;
    FTBL.EV_AT_SetPos(EFFECT_TWO, 0x38000000, effectPosition);
    FTBL.EV_AT_SetAngY_0(EFFECT_TWO, 0x38000000, &kesaEnergyEffectRotation, 0);
    scale.x = scale.z = 0.09f;
    scale.y = 0.15f;
    FTBL.mtwkSetMotionworkScale3(EFFECT_TWO, &scale);
    particle = kesaEnergyParticles;
    kesaEnergyLifetime = 50;
    kesaEnergyActiveParticles = 10;
    for (index = 0; index < 40; index++, particle++) {
        particle->position = kesaEnergyEffectPosition;
        particle->reserved1c[0] = particle->reserved1c[1] = particle->reserved1c[2] = 0;
        particle->direction = -1;
        particle->mode = 0;
        particle->visible = 0;
        if (FTBL.GetRandomNumberInRange(1.0f) < 0.2f)
            particle->character = SHEN_NAME4('E', 'B', '_', '6');
        else
            particle->character = SHEN_NAME4('E', 'B', '_', '7');
        if (index < kesaEnergyActiveParticles) {
            particle->state = ENERGY_INIT;
            particle->delay = FTBL.shenGetRandomInt32((int)kesaEnergyLifetime);
        } else {
            particle->state = ENERGY_IDLE;
            particle->delay = 0;
        }
    }
    kesaEnergyWork[0] = 0.0f;
    kesaEnergyWork[1] = 0.0f;
    kesaEnergyWork[2] = 0.0f;
    kesaEnergyWork[3] = 0.0f;
    kesaEnergyWork[4] = 0.0f;
    kesaEnergyWork[5] = 0.0f;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_KESA_ENERGY)
void KesaInitializeSecondEnergyBall(void) {
    KesaEnergyParticle *particle;
    int index;
    CreateEnergyHierarchy(&kesaEnergySecondPosition, &kesaEnergySecondRotation);
    particle = kesaEnergyParticles;
    kesaEnergyLifetime = 50;
    kesaEnergyActiveParticles = 20;
    for (index = 0; index < 40; index++, particle++) {
        particle->reserved1c[0] = particle->reserved1c[1] = particle->reserved1c[2] = 0;
        particle->direction = 1;
        particle->mode = 1;
        particle->visible = 0;
        if (FTBL.GetRandomNumberInRange(1.0f) < 0.2f)
            particle->character = SHEN_NAME4('E', 'B', '_', '2');
        else
            particle->character = SHEN_NAME4('E', 'B', '_', '0');
        if (index < 20) {
            particle->state = ENERGY_INIT;
            particle->delay = FTBL.shenGetRandomInt32((int)kesaEnergyLifetime);
        } else {
            particle->state = ENERGY_IDLE;
            particle->delay = 0;
        }
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_KESA_ENERGY)
void KesaInitializeThirdEnergyBall(void) {
    KesaEnergyParticle *particle;
    Vector3 position;
    int index;
    FTBL.GetCharaPosition(SHEN_NAME4('a', 'a', '3', '9'), 0xffffffffU, &position, 0x40000000);
    CreateEnergyHierarchy(&position, &kesaEnergyThirdRotation);
    particle = kesaEnergyParticles;
    kesaEnergyLifetime = 50;
    kesaEnergyActiveParticles = 20;
    for (index = 0; index < 40; index++, particle++) {
        particle->reserved1c[0] = particle->reserved1c[1] = particle->reserved1c[2] = 0;
        particle->direction = 1;
        particle->mode = 2;
        particle->visible = 0;
        particle->character = SHEN_NAME4('K', 'I', 'R', 'A');
        if (index < 20) {
            particle->state = ENERGY_INIT;
            particle->delay = FTBL.shenGetRandomInt32((int)kesaEnergyLifetime);
        } else {
            particle->state = ENERGY_IDLE;
            particle->delay = 0;
        }
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_KESA_ENERGY)
static __inline__ void ActivateEnergyParticles(void) {
    int i;
    for (i = kesaEnergyActiveParticles - 1; i >= 0; i--) {
        if (kesaEnergyParticles[i].state != ENERGY_IDLE)
            break;
        kesaEnergyParticles[i].state = ENERGY_INIT;
    }
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
namespace {
void ActivateParticles(std::int32_t count) {
    kesaEnergyActiveParticles = count;
    for (std::int32_t index = count - 1; index >= 0; --index) {
        auto &particle = kesaEnergyParticles[index];
        if (particle.state.name != idle.name)
            break;
        particle.state = initialize;
    }
}
} // namespace
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_KESA_ENERGY)
void KesaEnergyBallLoop(void *data) {
    Vector3 zero, scale;
    Vector3i rotation;
    float alpha;
    int bone;
    FTBL.GetScenarioCharacterEulerAngles(ENERGY_PIVOT, &rotation, 0);
    rotation.y += 182;
    FTBL.EV_AT_SetAngY_0(ENERGY_PIVOT, 0x38000000, &rotation, 0);
    zero.x = zero.y = zero.z = 0;
    rotation.x = rotation.z = 0;
    rotation.y = 65354;
    for (bone = 152; bone < 155; bone++)
        FTBL.scenApplyPosOrRotToChildId(EFFECT_TWO, bone, &zero, &rotation, 1);
    if (kesaEnergyFrame <= 285) {
        kesaEnergyActiveParticles = kesaEnergyFrame / 10 + 10;
        kesaEnergyLifetime = 50 - kesaEnergyFrame * 0.1f;
        for (bone = kesaEnergyActiveParticles - 1; bone >= 0; --bone) {
            if (kesaEnergyParticles[bone].state != ENERGY_IDLE)
                break;
            kesaEnergyParticles[bone].state = ENERGY_INIT;
        }
    }
    alpha = kesaEnergyFrame * 0.0033333334f;
    scale.x = scale.y = alpha;
    scale.z = 1;
    FTBL.mtwkSetMotionworkScale3(EFFECT_ONE, &scale);
    FTBL.SetScenarioCharacterTransparency(EFFECT_ONE, alpha > 1.0f ? 1.0f : alpha);
    KesaUpdateEnergyParticles(kesaEnergyParticles);
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
void KesaEnergyBallLoop(void *) {
    Vector3i rotation;
    GetScenarioCharacterEulerAngles(KESA_ENERGY_PIVOT, &rotation, EventTransformFlags::Local);
    rotation.y += 182;
    EV_AT_SetAngY(KESA_ENERGY_PIVOT, EventTransformFlags::AllAxes, rotation);
    Vector3 zero{0, 0, 0};
    const Vector3i effectRotation{0, 65354, 0};
    for (std::uint16_t bone = 152; bone < 155; ++bone)
        EV_scenApplyPosOrRotToPartOf(KESA_EFFECT_TWO, bone, &zero, const_cast<Vector3i *>(&effectRotation), EventCharacterPartTransformMode::Relative);
    if (kesaEnergyFrame <= 285) {
        kesaEnergyLifetime = 50 - kesaEnergyFrame * .1f;
        ActivateParticles(kesaEnergyFrame / 10 + 10);
    }
    const float scale = kesaEnergyFrame * .0033333334f;
    const Vector3 effectScale{scale, scale, 1};
    mtwkSetMotionworkScale3(KESA_EFFECT_ONE, &effectScale);
    SetScenarioCharacterTransparency(KESA_EFFECT_ONE, std::min(1.0f, scale));
    UpdateParticles();
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_KESA_ENERGY)
void KesaEnergyBallRiseLoop(void *data) {
    if (kesaEnergyFrame <= 100) {
        kesaEnergyActiveParticles = kesaEnergyFrame / 5 + 20;
        ActivateEnergyParticles();
    }
    KesaUpdateEnergyParticles(kesaEnergyParticles);
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
void KesaEnergyBallRiseLoop(void *) {
    if (kesaEnergyFrame <= 100)
        ActivateParticles(kesaEnergyFrame / 5 + 20);
    UpdateParticles();
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_KESA_ENERGY)
void KesaEnergyBallFollowLoop(void *data) {
    Vector3 position;
    FTBL.GetCharaPosition(SHEN_NAME4('a', 'a', '3', '9'), 0xffffffffU, &position, 0x40000000);
    FTBL.EV_AT_SetPos(ENERGY_BASE, 0x78000000, &position);
    if (kesaEnergyFrame <= 200) {
        kesaEnergyActiveParticles = kesaEnergyFrame / 10 + 20;
        ActivateEnergyParticles();
    }
    KesaUpdateEnergyParticles(kesaEnergyParticles);
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
void KesaEnergyBallFollowLoop(void *) {
    Vector3 position;
    EV_GetCharaPosition(SHEN_NAME(aa39), CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::World);
    EV_AT_SetPos(KESA_ENERGY_BASE, EventTransformFlags::World | EventTransformFlags::AllAxes, position);
    if (kesaEnergyFrame <= 200)
        ActivateParticles(kesaEnergyFrame / 10 + 20);
    UpdateParticles();
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_KESA_ENERGY)
void KesaUpdateEnergyParticles(KesaEnergyParticle *particles) {
    Vector3 position;
    Vector3i rotation;
    short camera[3];
    int i;
    ++kesaEnergyFrame;
    FTBL.camCtrlGetRot(camera);
    rotation.x = camera[0];
    rotation.y = camera[1];
    rotation.z = camera[2];
    i = 0;
    do {
        switch (particles->state) {
        case ENERGY_INIT:
            KesaInitializeEnergyParticle(particles);
            break;
        case ENERGY_FADE:
            KesaFadeEnergyParticle(particles);
        case ENERGY_MOVE:
            KesaMoveEnergyParticle(particles);
            break;
        case ENERGY_IDLE:
            particles->visible = 0;
            break;
        default:
            FTBL.EventAssertNullsub("./src/et_energy_ball.c", 457);
            break;
        }
        if (particles->visible) {
            FTBL.EV_AT_SetPos(ENERGY_BALL, 0x38000000, &particles->position);
            FTBL.GetCharaPosition(ENERGY_BALL, 0xffffffffU, &position, 0x40000000);
            FTBL.Shenmue_ApplyTranslationRotationScaleXYZ_ToCharaByID(particles->character, 1, &position, &rotation, &particles->scale);
        }
        i++;
        particles++;
    } while (i < 40);
    if (kesaEnergyFrame > kesaEnergyDuration) {
        FTBL.AT_SetLocalBaseChara(ENERGY_PIVOT, 0xffffffffU);
        FTBL.AT_SetLocalBaseChara(ENERGY_BALL, 0xffffffffU);
        if (FTBL.DoesScenarioCharacterExist(EFFECT_TWO))
            FTBL.AT_SetLocalBaseChara(EFFECT_TWO, 0xffffffffU);
        FTBL.SetScenarioCharacterKillMode(ENERGY_BASE, 1);
        FTBL.SetScenarioCharacterKillMode(ENERGY_PIVOT, 1);
        FTBL.SetScenarioCharacterKillMode(ENERGY_BALL, 1);
        FTBL.SetScenarioCharacterKillMode(ENERGY_DUMMY, 1);
        FTBL.HLib_DestroyCurrentTask();
    }
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
namespace {
void UpdateParticles() {
    ++kesaEnergyFrame;
    EulerRotation16 cameraRotation;
    camCtrlGetRot(&cameraRotation);
    const Vector3i rotation{cameraRotation.pitch, cameraRotation.yaw, cameraRotation.roll};
    for (auto &particle : kesaEnergyParticles) {
        if (particle.state.name == fade.name) {
            if (particle.maximumScale <= particle.scale.x)
                particle.state = move;
            else {
                particle.scale.x += particle.scaleStep;
                particle.scale.y += particle.scaleStep;
                particle.scale.z += particle.scaleStep;
            }
            MoveParticle(particle);
        } else if (particle.state.name == idle.name)
            particle.visible = 0;
        else if (particle.state.name == move.name)
            MoveParticle(particle);
        else if (particle.state.name == initialize.name)
            InitializeParticle(particle);
        if (particle.visible) {
            EV_AT_SetPos(KESA_ENERGY_BALL, EventTransformFlags::AllAxes, particle.position);
            Vector3 position;
            EV_GetCharaPosition(KESA_ENERGY_BALL, CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::World);
            ApplyTranslationRotationScaleXYZToCharaByID(particle.character, 1, &position, &rotation, &particle.scale);
        }
    }
    if (kesaEnergyFrame > kesaEnergyDuration) {
        AT_SetLocalBaseChara(KESA_ENERGY_PIVOT, KESA_INVALID);
        AT_SetLocalBaseChara(KESA_ENERGY_BALL, KESA_INVALID);
        if (DoesScenarioCharacterExist(KESA_EFFECT_TWO))
            AT_SetLocalBaseChara(KESA_EFFECT_TWO, KESA_INVALID);
        for (shen_name name : {KESA_ENERGY_BASE, KESA_ENERGY_PIVOT, KESA_ENERGY_BALL, KESA_ENERGY_DUMMY})
            SetScenarioCharacterKillMode(name, 1);
        HLib::DestroyCurrentTask();
    }
}
} // namespace
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_KESA_ENERGY)
void KesaInitializeEnergyParticle(KesaEnergyParticle *particle) {
    if (--particle->delay > 0)
        return;
    particle->maximumScale = FTBL.GetRandomNumberInRange(0.59999996f) + 0.1f;
    switch (particle->mode) {
    case 0: {
        particle->position.x = FTBL.GetRandomNumberInRange(1.0f) - 0.5f;
        particle->position.z = FTBL.GetRandomNumberInRange(1.0f) - 0.5f;
        particle->position.y = (__builtin_fabsf(particle->position.x) + __builtin_fabsf(particle->position.z)) * 0.5f + 0.05f;
        particle->velocity.x = particle->direction * particle->position.x * (1.0f / kesaEnergyLifetime);
        particle->velocity.y = particle->direction * particle->position.y * (1.0f / kesaEnergyLifetime);
        particle->velocity.z = particle->direction * particle->position.z * (1.0f / kesaEnergyLifetime);
        break;
    }
    case 1: {
        particle->position.x = FTBL.GetRandomNumberInRange(0.4f) - 0.2f;
        particle->position.z = FTBL.GetRandomNumberInRange(0.4f) - 0.2f;
        particle->position.y = FTBL.GetRandomNumberInRange(0.1f);
        particle->velocity.x = 0;
        particle->velocity.y = 1 / kesaEnergyLifetime;
        particle->velocity.z = 0;
        particle->maximumScale *= 0.5f;
        break;
    }
    default: {
        particle->position.x = FTBL.GetRandomNumberInRange(0.2f) - 0.1f;
        particle->position.z = FTBL.GetRandomNumberInRange(0.2f) - 0.1f;
        particle->position.y = FTBL.GetRandomNumberInRange(0.5f) + 0.2f;
        particle->velocity.x = 0;
        particle->velocity.y = 1 / kesaEnergyLifetime;
        particle->velocity.z = 0;
        particle->maximumScale += particle->maximumScale;
    }
    }
    particle->scale.x = 0;
    particle->scale.y = 0;
    particle->scale.z = 0;
    particle->scaleStep = particle->maximumScale * 0.1f;
    particle->visible = 1;
    particle->state = ENERGY_FADE;
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
namespace {
void InitializeParticle(KesaEnergyParticle &particle) {
    if (--particle.delay > 0)
        return;
    particle.maximumScale = GetRandomNumberInRange(.59999996f) + .1f;
    if (particle.mode != 0) {
        const float spread = particle.mode == 1 ? .4f : .2f;
        particle.position.x = GetRandomNumberInRange(spread) - spread * .5f;
        particle.position.z = GetRandomNumberInRange(spread) - spread * .5f;
        particle.position.y = GetRandomNumberInRange(particle.mode == 1 ? .1f : .5f) + (particle.mode == 1 ? 0 : .2f);
        particle.velocity.x = 0;
        particle.velocity.z = 0;
        particle.velocity.y = 1 / kesaEnergyLifetime;
        particle.maximumScale *= particle.mode == 1 ? .5f : 2;
    } else {
        particle.position.x = GetRandomNumberInRange(1) - .5f;
        particle.position.z = GetRandomNumberInRange(1) - .5f;
        const float inverseLifetime = 1 / kesaEnergyLifetime;
        particle.position.y = (std::fabs(particle.position.x) + std::fabs(particle.position.z)) * .5f + .05f;
        particle.velocity.x = (particle.direction * particle.position.x) * inverseLifetime;
        particle.velocity.y = (particle.position.y * particle.direction) * inverseLifetime;
        particle.velocity.z = (particle.direction * particle.position.z) * inverseLifetime;
    }
    particle.scale.x = 0;
    particle.scale.z = 0;
    particle.scaleStep = particle.maximumScale * .1f;
    particle.visible = 1;
    particle.state = fade;
}
} // namespace
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_KESA_ENERGY)
void KesaFadeEnergyParticle(KesaEnergyParticle *particle) {
    if (particle->scale.x < particle->maximumScale) {
        particle->scale.x += particle->scaleStep;
        particle->scale.y += particle->scaleStep;
        particle->scale.z += particle->scaleStep;
    } else
        particle->state = ENERGY_MOVE;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_KESA_ENERGY)
void KesaMoveEnergyParticle(KesaEnergyParticle *particle) {
    if (particle->position.y > 0.5f / kesaEnergyLifetime && particle->position.y < 1.5f) {
        particle->position.x += particle->velocity.x;
        particle->position.y += particle->velocity.y;
        particle->position.z += particle->velocity.z;
    } else {
        if ((float)kesaEnergyFrame <= (float)kesaEnergyDuration - 50.0f)
            particle->state = ENERGY_INIT;
        else {
            particle->state = ENERGY_IDLE;
            particle->visible = 0;
        }
    }
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
namespace {
void MoveParticle(KesaEnergyParticle &particle) {
    if (particle.position.y <= .5f / kesaEnergyLifetime || particle.position.y >= 1.5f) {
        if (kesaEnergyDuration - 50.0f < kesaEnergyFrame) {
            particle.state = idle;
            particle.visible = 0;
        } else
            particle.state = initialize;
    } else {
        particle.position.x += particle.velocity.x;
        particle.position.y += particle.velocity.y;
        particle.position.z += particle.velocity.z;
    }
}
} // namespace
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace shenmue::s2::areas
#endif
