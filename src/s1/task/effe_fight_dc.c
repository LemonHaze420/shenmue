#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/effe_fight_dc.h"
#include "s1/task/effe_particle_instance_dc.h"
#include "s1/task/vfma_base_dc.h"
#include "s1/task/vf_setup_dc.h"
#include "s1/task/char_retail_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/time_dc.h"
#include "s1/task/wexe_dc.h"
#include "s1/collision_dc.h"
#include <mathf.h>
#include "s1/file_loader_dc.h"
#include "s1/texture_loader_dc.h"
#include <stdio.h>
#include <string.h>
#include "s1/task/char_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/task/move_skill_retail_dc.h"
#include "s1/task/vf_stage_utils_dc.h"
#include "s1/task/pack_base_dc.h"
#include "s1/model_loader_dc.h"

void vfInitializeFightEffects() {
    uint8_t i;
    for (i = 0; i < 5; ++i)
        g_vfFightEffectFades[i].instance = -1;
    {
        Vector3 origin = {0.0f, 0.0f, 0.0f};
        for (i = 0; i < 5; ++i)
            g_vfFightGroundTaskSlots[i] = EFFE_CreateParticleInstance(&origin, &origin, 40, 0.0f, 0, 4);
    }
    g_vfFightGroundEffectCount = 0;
}

#if defined(SHENMUE_S1_SHC)
void EFFE_SpawnVFFightGroundEffect(uint8_t type, void *source) {
    FightingMotionWork *actor;
#else
void EFFE_SpawnVFFightGroundEffect(uint8_t type, FightingMotionWork *actor, Character *stageCharacter) {
#endif
    const VFFightGroundEffectConfig *config;
    VFFightEffectFade *fade;
    Vector3 range;
    Vector3 position;
    Vector3 characterPosition;
    Vector3 velocity;
    Vector3 velocityRange;
    GameDateTime date;
    float red;
    float green;
    float blue;
    Character *character;
    int8_t quadrant;
    uint8_t band;
    uint8_t colourIndex;
    int32_t slot;
    int8_t index;
    uint8_t fadeIndex;
    int32_t found;
    const uint8_t *row;
    float probability;
    int32_t count;
    uint8_t variant;
    float tenth;
    tenth = 0.099999994f;
    if (g_areaId != SHEN_NAME4('M', 'A', '0', '0')) {
        if (g_areaId == SHEN_NAME4('J', 'H', 'D', '0'))
            return;
        if (g_areaId != SHEN_NAME4('M', '3', 'F', 'B') && g_areaId != SHEN_NAME4('G', 'M', 'C', 'T')) {
            if (g_areaId == SHEN_NAME4('M', 'F', 'S', 'Y')) {
                const VFMAData *const game = (const VFMAData *)VFMA_GetActiveTaskData();
                if ((!game || game->battleType != 4) && WEXE_GetRainIntensity() > tenth)
                    return;
            } else if (WEXE_GetRainIntensity() > tenth) {
                return;
            }
        }
    }
    found = -1;
    for (fadeIndex = 0; fadeIndex < 5; ++fadeIndex) {
        if (g_vfFightEffectFades[fadeIndex].instance == -1) {
            fade = &g_vfFightEffectFades[fadeIndex];
            found = fadeIndex;
            break;
        }
    }
    if (found == -1)
        return;

    if (type == 5) {
#if defined(SHENMUE_S1_SHC)
        character = (Character *)source;
#else
        character = stageCharacter;
#endif
        actor = nullptr;
        CHAR_GetPosition(character, &position);
    } else {
#if defined(SHENMUE_S1_SHC)
        actor = (FightingMotionWork *)source;
#endif
        character = actor->character;
    }
    COLS_SelectCharacterMapQuery(CHAR_GetTransformNode(character));
    range.x = tenth;
    range.y = 0.0f;
    range.z = tenth;
    velocityRange.y = velocity.y = 0.00049999997f;
    switch (type) {
    case 0:
        position.x = actor->rightWristPosition.x;
        position.z = actor->rightWristPosition.z;
        velocity.x = actor->forwardX * 0.03f;
        velocity.z = actor->forwardZ * 0.03f;
        break;
    case 1:
        position.x = actor->leftWristPosition.x;
        position.z = actor->leftWristPosition.z;
        velocity.x = actor->forwardX * 0.03f;
        velocity.z = actor->forwardZ * 0.03f;
        break;
    case 3:
    case 4:
        position.x = actor->u2.contactCurrentPosition.x;
        position.z = actor->u2.contactCurrentPosition.z;
        SHEN_ATTR(fallthrough);
    case 5:
        velocity.x = 0.0f;
        velocity.z = 0.0f;
        break;
    }

    CHAR_GetPosition(character, &characterPosition);
    if (actor)
        quadrant = vfStageResolveQuadrantForPointXZ(characterPosition.x, characterPosition.z, actor->cachedQuadrant);
    else
        quadrant = 2;

    shenGetCurrentDateTime(&date);
    {
#if defined(SHENMUE_S1_SHC)
        uint8_t hour = (uint8_t)date.hours;
#else
        int8_t hour = date.hours;
#endif
        band = hour < 7 ? 0 : hour < 11 ? 1 : hour < 15 ? 2 : hour < 19 ? 3 : 0;
    }

    row = &kVFFightGroundEffectColourByTimeAndArea[(int8_t)(band * 3)];
    if (quadrant != -1) {
        colourIndex = g_pFightStage->areaMasks[quadrant].groundEffectVariant;
        if (colourIndex == 0)
            colourIndex = row[1];
        else if (colourIndex == 1)
            colourIndex = row[2];
    } else {
        colourIndex = row[0];
    }
    red = kVFFightGroundEffectColours[colourIndex].x;
    green = kVFFightGroundEffectColours[colourIndex].y;
    blue = kVFFightGroundEffectColours[colourIndex].z;
    config = &kVFFightGroundEffectConfigs[type];
    velocityRange.x = config->velocityRange;
    velocityRange.z = config->velocityRange;
    probability = config->probability;
    count = config->particleCount;
    variant = config->variant;
    position.y = shenCheckIntersectionWithOffset(character, &(position)) + 0.049999997f;
    for (index = 0; index < 5; ++index) {
        if (g_vfFightEffectFades[index].instance == -1)
            break;
    }
    if (index < 5) {
        slot = g_vfFightGroundTaskSlots[index];
        EFFE_ConfigureParticleInstance(4, slot, &position, &range, count, probability, 0);
        ++g_vfFightGroundEffectCount;
    }
    if (slot != -1) {
        EFFE_SetInstanceFadeParameters(slot, 2.0f, 2.0f);
        EFFE_SetInstanceRadialParameters(slot, 0.0f, 3.0f);
        EFFE_SetInstanceColour(0, slot, 0, ((int32_t)(red * 16.0f)), ((int32_t)(green * 16.0f)), ((int32_t)(blue * 16.0f)));
        EFFE_SetInstanceVelocityRange(0, slot, &velocity, &velocityRange);
        EFFE_SetInstanceSize(0, slot, 2.0f);
        EFFE_StartInstance(0, slot);
        fade->instance = ((int16_t)(slot));
        fade->frames = variant;
        fade->opacity = probability;
    }
}

#endif

const SHEN_ARRAY(uint8_t, 12, kVFFightGroundEffectColourByTimeAndArea) = {9, 8, 9, 7, 7, 7, 7, 7, 7, 8, 7, 8};
