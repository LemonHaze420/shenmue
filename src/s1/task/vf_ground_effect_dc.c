#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/vf_ground_effect_dc.h"
#include "s1/task/effe_particle_instance_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/time_dc.h"
#include "s1/collision_dc.h"
#include "s1/lighting_dc.h"

void vfSpawnGroundImpactEffect(uint8_t event, void *actorOrCharacter) {
    int32_t fadeIndex;
    Character *character;
    FightingMotionWorkPrefix *actor;
    Vector3 position;
    Vector3 range;
    Vector3 velocity;
    Vector3 velocityRange;
    int32_t effect;
    Vector3 world;
    int8_t quadrant;
    GameDateTime date;
    int32_t band;
    int32_t colourIndex;
    Vector3 *colour;
    VFGroundEffectParameters *parameters;
    int32_t instance;
    VFFightEffectFade *fade;
    if (LGHT_GetMode() == 2)
        return;
    fadeIndex = 0;
    while (fadeIndex < 10 && g_vfFightEffectFades[fadeIndex].instance != -1)
        ++fadeIndex;
    if (fadeIndex >= 10)
        return;

    actor = ((FightingMotionWorkPrefix *)(actorOrCharacter));

    if (event == 99) {
        character = ((Character *)(actorOrCharacter));
        CHAR_GetPosition(character, &position);
    } else {
        character = actor->character;
    }
    COLS_SelectCharacterMapQuery(CHAR_GetTransformNode(character));
    {
    range.x = 0.099999994f;
    range.y = 0.0f;
    range.z = 0.099999994f;
}

    velocity.y = 0.00049999997f;

    velocityRange.y = 0.00049999997f;

    switch (event) {
    case 0:
        position.x = actor->u3.primaryGroundImpactPoint.x;
        position.z = actor->u3.primaryGroundImpactPoint.z;
        velocity.x = actor->forwardX * 0.03f;
        velocity.z = actor->forwardZ * 0.03f;
        effect = 0;
        break;
    case 1:
        position.x = actor->u4.secondaryGroundImpactPoint.x;
        position.z = actor->u4.secondaryGroundImpactPoint.z;
        velocity.x = actor->forwardX * 0.03f;
        velocity.z = actor->forwardZ * 0.03f;
        effect = 1;
        break;
    case 3:
    case 4:
        position.x = actor->u2.cameraPosition.x;
        position.z = actor->u2.cameraPosition.z;
        velocity.x = 0.0f;
        velocity.z = 0.0f;
        effect = event == 3 ? 2 : 3;
        break;
    case 99:
        velocity.x = 0.0f;
        velocity.z = 0.0f;
        effect = 4;
        break;
    }

    CHAR_GetPosition(character, &world);
    quadrant = ((int8_t)(vfStageFindQuadrantForPointXZ(world.x, world.z)));

    shenGetCurrentDateTime(&date);

    if (date.hours < 7)
        band = 0;
    else if (date.hours < 11)
        band = 1;
    else if (date.hours < 15)
        band = 2;
    else if (date.hours < 19)
        band = 3;
    else if (date.hours < 24)
        band = 0;
    else
        band = 4;

    if (band == 4)
        colourIndex = 0;
    else if (quadrant == -1)
        colourIndex = band == 0 ? 0 : band == 3 ? 5 : 2;
    else {
        const uint8_t variant = g_vfAreaMasks[quadrant].groundEffectVariant;
        if (variant == 0)
            colourIndex = band == 0 ? 1 : band == 1 ? 3 : band == 2 ? 4 : 6;
        else if (variant == 1)
            colourIndex = band == 0 ? 1 : band == 3 ? 5 : 2;
    }
    colour = &(kVfGroundEffectColours[colourIndex]);
    parameters = &(kVfGroundEffectParameters[effect]);
    velocityRange.x = parameters->velocityRangeX;
    velocityRange.z = parameters->velocityRangeZ;
    position.y = vfGetCharacterGroundHeight(character, &position) + 0.049999997f;
    instance = EFFE_CreateParticleInstance(&position, &range, parameters->count, parameters->probability, 0, 4);
    if (instance == -1)
        return;
    EFFE_SetInstanceFadeParameters(instance, 2.0f, 2.0f);
    EFFE_SetInstanceRadialParameters(instance, 0.0f, 3.0f);
    EFFE_SetInstanceColour(0, instance, 0, ((int32_t)(colour->x * 16.0f)), ((int32_t)(colour->y * 16.0f)), ((int32_t)(colour->z * 16.0f)));
    EFFE_SetInstanceVelocityRange(0, instance, &velocity, &velocityRange);
    EFFE_SetInstanceSize(0, instance, 2.0f);
    EFFE_StartInstance(0, instance);
    fade = &(g_vfFightEffectFades[fadeIndex]);
    fade->instance = instance;
    fade->frames = parameters->frames;
    fade->opacity = parameters->probability;
}

#endif
