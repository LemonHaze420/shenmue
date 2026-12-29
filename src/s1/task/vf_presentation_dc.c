#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/vfma_dc.h"
#include "s1/subtitles_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/char_dc.h"
#include "s1/screen_space_dc.h"
#include "platform/dc/sdk_dc.h"
#include <mathf.h>

SHEN_ARRAY(VFAreaMask, 64, g_vfAreaMasks) = SHEN_ZERO;
int16_t g_vfDisplayedHp[4] = SHEN_ZERO;
int32_t g_vfGaugeTextures[8] = SHEN_ZERO;
uint32_t g_vfGaugeStyle = 512;
float g_vfGaugeWidth = 100.0f;
float g_vfGaugeHeight = 100.0f;
float g_vfGaugeSegmentScale = 90.0f;
VFGaugeState g_vfGaugeState = {0, 80, 0, 0, 0, 8, 1, 129, 255, 137};

bool vfAssignVoiceFor(VFMADataPrefix *game, uint8_t voice) {
    VFReact *reaction;
    if (CVWK_IsSlotActive(nullptr) || game->voiceCodeIndex != -1)
        return false;
    reaction = &(g_vfDialogueBanks[game->reactionTypeIndex][voice]);
    if (reaction->hasUsed == 1)
        return false;
    game->voiceCodeIndex = ((int8_t)(voice));
    game->voiceDelay = reaction->frameDelay;
    return true;
}

void vfMaybeAssignVoice(VFMADataPrefix *game, int8_t voice) {
    if (RandomFloat() > 0.5f)
        return;
    vfAssignVoiceFor(game, ((uint8_t)(voice)));
}

void vfTryQueueVoiceReaction(FightingMotionWorkPrefix *actor, uint8_t event) {
    int8_t bank;
    uint8_t index;
    VFMADataPrefix *const game = actor->game;
    const uint8_t *choices;
    if (CVWK_IsSlotActive(nullptr) || ((uint16_t)(game->voiceDelay)) || game->frameCount < 160)
        return;
    bank = -1;
    if (actor->fightStyleIndex == 12)
        bank = 0;
    else if (!actor->fightStyleIndex)
        bank = 1;
    if (bank == -1)
        return;
    choices = kVfVoiceEvents[bank][event];
    if (!choices || RandomFloat() > (*(const float *)&(kVfVoiceEventProbabilityBits[event])))
        return;

    for (index = 1; index < ((uint8_t)(choices[0] + 1U)); ++index) {
        if (vfAssignVoiceFor(game, choices[index]))
            return;
    }
}

void vfgwResetGauge(FightingMotionWorkPrefix *actor) {
    g_vfDisplayedHp[actor->slotIndex] = 0;
}

void vfgwUpdateGauge(FightingMotionWorkPrefix *actor) {
    VFGaugeState *gauge;
    int16_t difference;
    float width;
    float height;
    float scale;
    float segmentHp;
    uint16_t hp;
    uint8_t count;
    uint16_t remainder;
    uint16_t divisor;
    uint16_t fraction;
    uint8_t index;
    OriginalStrip strip;
    strip.flags = 0x400;
    strip.corner0 = 0xffffffffU;
    strip.vertexCount = 0;
    strip.normalizedY1 = strip.normalizedX2 = strip.normalizedY3 = 0.0f;
    strip.normalizedY2 = strip.normalizedX3 = 1.0f;
    if (actor->game->battleType == 2)
        return;
    gauge = &(g_vfGaugeState);
    if (!gauge->sweepActive)
        gauge->sweepPosition = ((int16_t)(gauge->sweepPosition + gauge->sweepStep * gauge->sweepDirection));
    if (gauge->sweepPosition >= gauge->sweepMaximum) {
        if (gauge->sweepFrames >= 0) {
            gauge->sweepDirection = 0;
            gauge->sweepPosition = gauge->sweepMaximum;
            gauge->sweepActive = 1;
        } else {
            gauge->sweepDirection = -1;
            gauge->sweepPosition = gauge->sweepMaximum;
            gauge->sweepActive = 0;
        }
        if (gauge->sweepActive == 1)
            gauge->sweepFrames = ((int16_t)(gauge->sweepFrames - gauge->sweepStep));
    } else if (gauge->sweepPosition <= gauge->sweepMinimum) {
        gauge->sweepDirection = 1;
        gauge->sweepPosition = gauge->sweepMinimum;
        gauge->sweepActive = 0;
        gauge->sweepFrames = gauge->sweepReset;
    }
    difference = ((int16_t)(actor->currentHp - g_vfDisplayedHp[actor->slotIndex]));
    if (SHEN_FABS(((float)(difference))) > 8.0f)
        difference = difference < 0 ? -8 : 8;
    g_vfDisplayedHp[actor->slotIndex] = ((int16_t)(g_vfDisplayedHp[actor->slotIndex] + difference));
    width = g_vfGaugeWidth / 100.0f;
    height = g_vfGaugeHeight / 100.0f;
    scale = g_vfGaugeSegmentScale / 100.0f;
    UILayout_BuildQuad(&strip, 5, 74, 390, 128, 128, width, width, 0);
    strip.corner0 = (((uint32_t)(gauge->backgroundAlpha)) << 24) | 0xffffffU;
    SetRenderFlags_UnmapAndDraw_0(&strip, g_vfGaugeTextures[0], 1.0f);
    segmentHp = ((float)(actor->maximumHp)) / 12.0f;
    hp = ((uint16_t)(g_vfDisplayedHp[actor->slotIndex]));
    count = ((uint8_t)(((int32_t)(((float)(hp)) / segmentHp))));
    remainder = ((uint16_t)(hp - ((uint16_t)(segmentHp)) * count));
    divisor = ((uint16_t)(segmentHp / 3.0f + 0.5f));
    fraction = remainder / divisor;
    for (index = 0; index < 12; ++index) {
        const Vector2s *position = &(kVfGaugeSegmentPositions[index]);
        uint8_t texture;
        UILayout_BuildQuad(&strip, 5, ((int32_t)(scale * position->x + 74.0f)), ((int32_t)(scale * position->y + 390.0f)), 16, 16, height, height, 0);
        strip.corner0 = (((uint32_t)(gauge->backgroundAlpha)) << 24) | 0xffffffU;
        texture = index > count ? kVfGaugeInitialTextures[0] : ((g_vfGaugeStyle & 0xffU) ? kVfGaugeBackgroundTextures[3] : kVfGaugeInitialTextures[3]);
        SetRenderFlags_UnmapAndDraw_0(&strip, g_vfGaugeTextures[texture], 2.0f);
    }
    for (index = 0; index < count; ++index) {
        uint8_t style;
        uint8_t texture;
        const Vector2s *position = &(kVfGaugeSegmentPositions[index]);
        UILayout_BuildQuad(&strip, 5, ((int32_t)(scale * position->x + 74.0f)), ((int32_t)(scale * position->y + 390.0f)), 16, 16, height, height, 0);
        strip.corner0 = (((uint32_t)(((uint16_t)(gauge->sweepPosition)))) << 24) | 0xffffffU;
        style = ((uint8_t)(g_vfGaugeStyle >> 8));
        texture = style == 0 ? kVfGaugeBackgroundTextures[1] : (style == 1 ? kVfGaugeAlternateTextures[1] : kVfGaugeFinalTextures[1]);
        SetRenderFlags_UnmapAndDraw_0(&strip, g_vfGaugeTextures[texture], 2.0f);
    }
    if (fraction > 1 && count < 12) {
        const Vector2s *position = &(kVfGaugeSegmentPositions[count]);
        UILayout_BuildQuad(&strip, 5, ((int32_t)(scale * position->x + 74.0f)), ((int32_t)(scale * position->y + 390.0f)), 16, 16, height, height, 0);
        strip.corner0 = (((uint32_t)(((uint16_t)(gauge->sweepPosition)))) << 24) | 0xffffffU;
        SetRenderFlags_UnmapAndDraw_0(&strip, g_vfGaugeTextures[kVfGaugeBackgroundTextures[2]], 2.0f);
    }
}

void vfUpdateBattleCamTargets(VFMADataPrefix *game) {
    Vector3 playerPosition;
    Vector3 positions[4];
    uint8_t index;
    uint8_t first;
    uint8_t second;
    float farthest;
    uint8_t left;
    Vector3 *a;
    Vector3 *b;
    uint16_t angle;
    bool nearby[4] = SHEN_ZERO;
    int8_t player = game->playerSlot;
    Character *targetA;
    Character *targetB;
    if (player == -1 || !game->characters[player] || (game->actors[player]->moveFlags & 0x20U)) {
        player = 0;
        while (!game->characters[player] || (game->actors[player]->moveFlags & 0x20U)) {
            if (++player >= 4)
                return;
        }
    }

    CHAR_GetPosition(game->characters[player], &playerPosition);

    for (index = 0; index < 4; ++index) {
        if (game->characters[index])
            CHAR_GetPosition(game->characters[index], &positions[index]);
    }
    for (index = 0; index < 4; ++index) {
        if (game->characters[index] && !(game->actors[index]->moveFlags & 0x20U)) {
            const float x = positions[index].x - playerPosition.x;
            const float z = positions[index].z - playerPosition.z;
            if (x * x + z * z < 16.0f)
                nearby[index] = true;
        }
    }
    first = 0;
    second = 0;
    farthest = 0.0f;
    for (left = 0; left < 4; ++left) {
        uint8_t right;
        if (!nearby[left])
            continue;
        for (right = left + 1; right < 4; ++right) {
            float x;
            float z;
            float distance;
            if (!nearby[right])
                continue;
            x = positions[right].x - positions[left].x;
            z = positions[right].z - positions[left].z;
            distance = x * x + z * z;
            if (farthest < distance) {
                farthest = distance;
                first = left;
                second = right;
            }
        }
    }
    if (farthest == 0.0f)
        return;
    targetA = game->characters[first];
    targetB = game->characters[second];
    if ((targetA == game->primaryCameraTarget && targetB == game->secondaryCameraTarget) ||
        (targetA == game->secondaryCameraTarget && targetB == game->primaryCameraTarget))
        return;
    game->primaryCameraTarget = targetA;
    game->secondaryCameraTarget = targetB;
    a = &(game->actors[first]->u1.position);
    b = &(game->actors[second]->u1.position);
    angle = ((uint16_t)(ArcTan2Fixed(a->z - b->z, a->x - b->x) + ReturnCurrentFixed16Angle()));
    if (angle & 0x8000U)
        CAME_BindTwoCharacterSubjects(targetA, targetB);
    else
        CAME_BindTwoCharacterSubjects(targetB, targetA);
    if (!game->cameraTargetToggled) {
        CAME_InitializeTwoCharacterCamera();
        CAME_SetCombatCameraActive(1);
        CAME_SetOverrideActive(0);
        if (game->battleType != 1)
            SetNewAuthorGameState(10);
        game->cameraTargetToggled = 1;
    }
}

void vfSetupAreaMaskTable() {
    uint8_t first;
    uint8_t count = 0;
    uint32_t rangeIndex;
    for (rangeIndex = 0; rangeIndex < sizeof(g_vfAreaMasks) / sizeof((g_vfAreaMasks)[0]); ++rangeIndex) {
        if ((g_vfAreaMasks)[rangeIndex].active == 1 && (g_vfAreaMasks)[rangeIndex].shapeMode == 1) {
            uint32_t neighborIndex;
            ++count;
            for (neighborIndex = 0; neighborIndex < sizeof((g_vfAreaMasks)[rangeIndex].neighbors) / sizeof(((g_vfAreaMasks)[rangeIndex].neighbors)[0]); ++neighborIndex) {
                ((g_vfAreaMasks)[rangeIndex].neighbors)[neighborIndex] = -1;
            }
        }
    }
    for (first = 0; first < count; ++first) {
        uint8_t second;
        VFAreaMask *area = &(g_vfAreaMasks[first]);
        const Vector2 *const a = area->vertices;
        for (second = first + 1; second < count; ++second) {
            VFAreaMask *other = &(g_vfAreaMasks[second]);
            const Vector2 *const b = other->vertices;
            if (b[0].x == a[3].x && b[0].y == a[3].y && b[1].x == a[2].x && b[1].y == a[2].y) {
                other->neighbors[0] = first;
                area->neighbors[2] = second;
            } else if (b[3].x == a[0].x && b[3].y == a[0].y && b[2].x == a[1].x && b[2].y == a[1].y) {
                other->neighbors[2] = first;
                area->neighbors[0] = second;
            } else if (b[1].x == a[0].x && b[1].y == a[0].y && b[2].x == a[3].x && b[2].y == a[3].y) {
                other->neighbors[3] = first;
                area->neighbors[1] = second;
            } else if (b[0].x == a[1].x && b[0].y == a[1].y && b[3].x == a[2].x && b[3].y == a[2].y) {
                other->neighbors[1] = first;
                area->neighbors[3] = second;
            }
        }
    }
}

void vfInitReactTable(VFMADataPrefix *game) {
    int32_t index;
    int8_t kind = -1;
    game->voiceCodeIndex = -1;
    game->voiceDelay = 0;
    for (index = 0; index < 4; ++index) {
        if (!game->characters[index])
            continue;
        if (game->formations[index]->fightStyle == 12) {
            kind = 0;
            break;
        }
        if (game->formations[index]->fightStyle == 29) {
            kind = 1;
            break;
        }
    }
    game->reactionTypeIndex = kind;
    if (kind != -1) {
        VFReact *record = g_vfDialogueBanks[kind];
        uint8_t index;
        for (index = 0; record[index].voice; ++index)
            record[index].hasUsed = 0;
    }
}

void vfQueueVoiceReaction(VFMADataPrefix *game) {
    VFReact *record;
    VFReact *bank;
    if (game->voiceCodeIndex == -1)
        return;
    if (((uint16_t)(game->voiceDelay)) > 0) {
        game->voiceDelay = ((int16_t)(((uint16_t)(game->voiceDelay)) - 1U));
        return;
    }
    bank = g_vfDialogueBanks[game->reactionTypeIndex];
    record = &(bank[game->voiceCodeIndex]);
    CVWK_SetVolume(CVWK_OpenSequenceVoice(record->voice), 0);
    record->hasUsed = 1;
    game->voiceCodeIndex = record->nextVoiceCode;
    game->voiceDelay = record->nextVoiceCode == -1 ? 0 : bank[record->nextVoiceCode].frameDelay;
}

void vfmaUpdateActorTriggerFlags(VFMADataPrefix *game) {
    int32_t index;
    for (index = 0; index < 4; ++index) {
        uint32_t mask;
        FightingMotionWorkPrefix *actor;
        if (!game->characters[index])
            continue;
        actor = game->actors[index];
        mask = actor->triggerMask;
        if ((mask & 0x10U) && actor->fighterRankId != 0xffU)
            actor->triggerState |= 0x10U;
        if ((mask & 4U) && ((int8_t)(actor->fighterRankId)) == actor->requiredFighterRank)
            actor->triggerState |= 4U;
        if ((mask & 0x40U) && (actor->u10.cameraStateFlags & 0x2000U))
            actor->triggerState |= 0x40U;
        if ((mask & 0x80U) && (actor->u10.cameraStateFlags & 0x4000U))
            actor->triggerState |= 0x80U;
        if ((mask & 0x100U) && actor->cameraActiveCounterFrames == actor->cameraActiveTriggerFrames) {
            actor->triggerState |= 0x100U;
            actor->cameraActiveCounterFrames = 0;
        }
        if ((mask & 0x200U) && actor->cameraIdleCounterFrames == actor->cameraIdleTriggerFrames) {
            actor->triggerState |= 0x200U;
            actor->cameraIdleCounterFrames = 0;
        }
    }
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/vf_setup_dc.h"
#include "s1/task/moves_state_retail_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/lcdm_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/task/wind_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/texture_loader_dc.h"
#include <string.h>
#include "s1/initialization_dc.h"
#include "s1/screen_space_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/char_dc.h"
#include "s1/subtitles_dc.h"
#include <mathf.h>
#include "platform/dc/sdk_dc.h"

#if !MATCHING
int32_t LoadSpriteTextureList(void *data, uint32_t size, int32_t *surfaces);
#endif
#define vfInitAnimTypeLUT vfInitAnimTypeLUTForGame
struct VFReact {
    int16_t frameDelay;
    uint8_t hasUsed;
    uint8_t reserved03;
    const char *voice;
    int8_t nextVoiceCode;
    uint8_t reserved09[3];
};

static VFReact g_vfDialogueBank0[] = {{0, 0, 0, "E1031A012", -1},
    {60, 0, 0, "E1031A013", -1}, {30, 0, 0, "E1031A014", -1},
    {45, 0, 0, "E1031A015", -1}, {45, 0, 0, "E1031A016", -1},
    {45, 0, 0, "E1031A017", -1}, {0, 0, 0, "E1031A018", -1},
    {0, 0, 0, "E1031B016", -1}, {0, 0, 0, "E1031B017", -1},
    {0, 0, 0, "E1031B018", -1}, {0, 0, 0, "E1031B019", -1},
    {0, 0, 0, "E1031B020", -1}, {0, 0, 0, "E1031B021", -1},
    {30, 0, 0, "E1031B022", -1}, {0, 0, 0, "E1031B023", -1},
    {0, 0, 0, "E1031B024", -1}, {0, 0, 0, "E1031B025", -1},
    {0, 0, 0, "E1031B026", -1}, {52, 0, 0, "E1031B027", 1},
    {30, 0, 0, "E1031B028", -1}, {30, 0, 0, "E1031B029", -1},
    {30, 0, 0, "E1031B030", -1}, {0, 0, 0, nullptr, -1}};
static VFReact g_vfDialogueBank1[] = {{30, 0, 0, "E1037A001", -1},
    {60, 0, 0, "E1037A002", -1}, {30, 0, 0, "E1037A003", -1},
    {0, 0, 0, "E1037A004", 17}, {20, 0, 0, "E1037A005", 15},
    {20, 0, 0, "E1037A006", 15}, {20, 0, 0, "E1037A007", 16},
    {0, 0, 0, "E1037A008", -1}, {0, 0, 0, "E1037A009", -1},
    {0, 0, 0, "E1037A010", -1}, {30, 0, 0, "E1037B001", -1},
    {30, 0, 0, "E1037B002", -1}, {30, 0, 0, "E1037B003", -1},
    {0, 0, 0, "E1037B004", -1}, {30, 0, 0, "E1037B005", -1},
    {50, 0, 0, "E1037B006", -1}, {50, 0, 0, "E1037B007", -1},
    {65, 0, 0, "E1037B008", -1}, {50, 0, 0, "E1037B009", -1},
    {0, 0, 0, "E1037B010", -1}, {0, 0, 0, "E1037B011", -1},
    {0, 0, 0, "E1037B012", -1}, {40, 0, 0, "E1037A007", 18},
    {0, 0, 0, nullptr, -1}};
static VFReact g_vfDialogueBank2[] = {{70, 0, 0, "E1047A007", 1},
    {75, 0, 0, "E1047B001", 2}, {50, 0, 0, "E1047A008", 3},
    {95, 0, 0, "E1047B002", -1}, {0, 0, 0, "E1047B003", 5},
    {70, 0, 0, "E1047A003", 6}, {45, 0, 0, "E1047B004", -1},
    {40, 0, 0, "E1047A004", 8}, {90, 0, 0, "E1047B005", -1},
    {0, 0, 0, "E1047A005", 10}, {45, 0, 0, "E1047B006", 11},
    {45, 0, 0, "E1047A006", 12}, {45, 0, 0, "E1047B007", -1},
    {60, 0, 0, "E1047A007", 14}, {70, 0, 0, "E1047B001", 15},
    {55, 0, 0, "E1047A008", 16}, {65, 0, 0, "E1047B002", -1},
    {65, 0, 0, "E1047A004", 18}, {105, 0, 0, "E1047B005", -1},
    {0, 0, 0, nullptr, -1}};
static VFReact *const g_vfDialogueBanks[] = {g_vfDialogueBank0, g_vfDialogueBank1, g_vfDialogueBank2};
struct MFBTSurface {
    int32_t index;
    int32_t width;
    int32_t height;
};
#if defined(SHENMUE_TARGET_S1_DC_JP) || defined(SHENMUE_TARGET_S1_DC_PASSPORT)
static MFBTSurface g_mfbtTextSurfaces[6] = SHEN_ZERO;
#else
static MFBTSurface g_mfbtTextSurfaces[14] = SHEN_ZERO;
#endif
static int32_t g_mfbtDigitSurfaces[24] = SHEN_ZERO;
static uint32_t g_mfbtPreviousTime = 0xffffffffU;

void vfInitReactTable(VFMAData *game);
void vfInitAnimTypeLUT(VFMAData *game);
void LCDM_ClearFightText();
void MFBT_CreateTextSurface(int32_t index, const char *text, int32_t width, int32_t height);
static void PrepareFightStrip(OriginalStrip *strip);
void MFBT_DrawFightResultTransition(void *unused0);
void MFBT_ResetSurfaceIds();
static void MFBT_DrawText(int32_t index, int32_t x, int32_t y, float depth);
void MFBT_ReleaseTextSurfaces();
void MFBT_ReleaseResources();
static void MFBT_DrawTime(uint32_t ticks, int32_t x, int32_t y, float depth);
void MFBT_Init();
bool vfAssignVoiceFor(VFMAData *game, uint8_t code);
static void DrawGaugeSegment(OriginalStrip *strip, uint16_t index, int32_t alpha, uint8_t texture);
bool vfmaAssignVoiceReactForFrame(VFMAData *game, uint8_t code);

#if !defined(SHENMUE_S1_SHC)
void vfInitAnimTypeLUT(VFMAData *game) {
    uint8_t bank;
    for (bank = 0; bank < 3; ++bank) {
        int8_t entry;
        const MoveSetRuntimeState *moves;
        memset(&g_vfMoveAnimTypeLut[bank][0], 0, sizeof(g_vfMoveAnimTypeLut[bank]));
        moves = &g_playerStats.moveSets[bank];
        for (entry = 0; entry < 20; ++entry) {
            int32_t progress;
            int32_t index;
            uint8_t type;
            const int8_t move = entry < ((int8_t)(moves->count)) ? ((int8_t)(moves->moveValue[entry])) : -1;
            if (move == -1)
                continue;
            progress = 0;
            for (index = 0; index < ((int8_t)(moves->count)); ++index) {
                if (moves->moveValue[index] != ((uint16_t)(move)))
                    continue;
                progress = ((int16_t)(moves->learnValue[index]));
                if (((int16_t)(g_wzogUsageCounts[bank][index])) > 0)
                    progress += ((int16_t)(g_wzogUsageCounts[bank][index]));
                break;
            }

            if (progress < 12 && game->battleType != 4)
                type = 0;
            else if (progress < 56)
                type = 1;
            else if (progress < 100)
                type = 2;
            else
                type = 3;
            g_vfMoveAnimTypeLut[bank][((uint8_t)(move))] = type;
        }
    }
}
#endif

VFGW *g_pVFGW_Widget = nullptr;

static constexpr Vector2s kGaugeSegmentPositions[] = {
    {-38, 0}, {-34, -17}, {-21, -31}, {-4, -38}, {14, -35}, {29, -25}, {38, -8}, {38, 9}, {29, 26}, {14, 36}, {-4, 39}, {-21, 32}};

int32_t g_70mbLastRankIndex = 0;
uint32_t g_70mbLastTimeTicks = 0xffffffffU;

struct DigitPosition {
    uint16_t x, y, size;
};

static const uint32_t kMfbtTimeDivisors[6] = {1800000, 180000, 30000, 3000, 300, 30};
static const DigitPosition kMfbtTimeDigits[6] = {{18, 0, 32}, {46, 0, 32}, {100, 0, 32}, {132, 0, 32}, {178, 8, 16}, {194, 8, 16}};

#if !defined(SHENMUE_S1_SHC)
void LCDM_ClearFightText() {
    LcdmTaskData *work = g_lcdmTaskData;
    if (work)
        lcdmInit(((uintptr_t)(work->startText)));
}
#endif

#if defined(SHENMUE_S1_SHC)
#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void CAME_NoOp_7(Character *first, Character *second);
#define CAME_BindTwoCharacterSubjects CAME_NoOp_7
#else
void CAME_NoOp_0(Character *first, Character *second);
#define CAME_BindTwoCharacterSubjects CAME_NoOp_0
#endif
#endif

void vfUpdateBattleCamTargets(VFMAData *game) {
    Vector3 positions[6];
    Vector3 playerPosition;
    int8_t nearby[6];
    float ax;
    float az;
    float bx;
    float bz;
    int8_t index;
    int8_t left;
    uint8_t first;
#if defined(SHENMUE_S1_SHC)
    uint8_t second;
#else
    register uint8_t second;
#endif
    float farthest;
    int8_t player;
    Character *a;
    Character *b;
    int16_t angle;
    for (index = 0; index < 6; ++index)
        nearby[index] = 0;
    player = game->playerSlot;
    if (player == -1 || !game->characters[player] || (game->actors[player]->moveFlags & 0x20U) != 0) {
        player = 99;
        for (index = 0; index < 6; ++index) {
            if (game->characters[index] && (game->actors[index]->moveFlags & 0x20U) == 0) {
                player = index;
                break;
            }
        }
        if (player == 99)
            return;
    }

    CHAR_GetPosition(game->characters[player], &playerPosition);

    for (index = 0; index < 6; ++index) {
        if (game->characters[index])
            CHAR_GetPosition(game->characters[index], &positions[index]);
    }
#if defined(SHENMUE_S1_SHC)
    for (index = 0; index < 6; ++index) {
        if (game->characters[index] && (game->actors[index]->moveFlags & 0x20U) == 0) {
            const float x = positions[index].x - playerPosition.x;
            const float z = positions[index].z - playerPosition.z;
            const float distance = x * x + z * z;
            if (distance < 16.0f)
                nearby[index] = 1;
        }
    }
#else
    {
        Vector3 *position = positions;
        int8_t *flag = nearby;
        for (index = 0; index < 6; ++index, ++position, ++flag) {
            if (game->characters[index] && (game->actors[index]->moveFlags & 0x20U) == 0) {
                const float x = position->x - playerPosition.x;
                const float z = position->z - playerPosition.z;
                if (x * x + z * z < 16.0f)
                    *flag = 1;
            }
        }
    }
    first = 0;
    second = 0;
#endif
    farthest = 0.0f;
    for (left = 0; left < 6; ++left) {
#if defined(SHENMUE_S1_SHC)
        if (nearby[left] && left + 1 < 6) {
#else
        if (nearby[left]) {
#endif
            int8_t right;
            for (right = left + 1; right < 6; ++right) {
                if (nearby[right]) {
                    const float x = positions[right].x - positions[left].x;
                    const float z = positions[right].z - positions[left].z;
                    const float distance = x * x + z * z;
                    if (farthest < distance) {
                        farthest = distance;
                        first = left;
                        second = right;
                    }
                }
            }
        }
    }
    if (farthest == 0.0f)
        return;
    a = game->characters[first];
    b = game->characters[second];
#if defined(SHENMUE_S1_SHC)
    if (a == game->primaryCameraTarget && b == game->secondaryCameraTarget)
        return;
    if (a == game->secondaryCameraTarget && b == game->primaryCameraTarget)
        return;
#else
    if ((a == game->primaryCameraTarget && b == game->secondaryCameraTarget) || (a == game->secondaryCameraTarget && b == game->primaryCameraTarget))
        return;
#endif
    game->primaryCameraTarget = a;
    game->secondaryCameraTarget = b;
    ax = game->actors[first]->position.x;
    az = game->actors[first]->position.z;
    bx = game->actors[second]->position.x;
    bz = game->actors[second]->position.z;
    angle = (int16_t)(ArcTan2Fixed(ax - bx, az - bz) + ReturnCurrentFixed16Angle());
#if defined(SHENMUE_S1_SHC)
    if (angle & 0x8000)
        CAME_BindTwoCharacterSubjects(a, b);
    else
        CAME_BindTwoCharacterSubjects(b, a);
#else
    (void)angle;
#endif
    if (!game->cameraTargetToggled) {
        CAME_InitializeTwoCharacterCamera();
        CAME_SetCombatCameraActive(1);
        CAME_SetConversationInactive(0);
        if (game->battleType != 1)
            SetNewAuthorGameState(10);
        game->cameraTargetToggled = 1;
    }
}

#if defined(SHENMUE_S1_SHC)
#undef CAME_BindTwoCharacterSubjects

int8_t g_vfBattleSoundMode = 0;
uint16_t g_vfBattleSoundParameter = 0;

void vfSetBattleSoundMode(int8_t mode, uint16_t parameter) {
    g_vfBattleSoundMode = mode;
    g_vfBattleSoundParameter = parameter;
}

int32_t vfGetBattleSoundMode(void) {
    Task *task;
    VFMAData *game;
    if ((task = HLib_FindTaskByOrder(9, 1)) != nullptr) {
        game = (VFMAData *)HLib_GetTaskDataForTask(task);
        if (game)
            return g_vfBattleSoundMode;
    }
    return 0;
}

int32_t vfGetCharacterFacingAngleStep(Character *character) {
    uint8_t slot;
    VFMAData *game;
    Task *task;
    if ((task = HLib_FindTaskByOrder(9, 1)) != nullptr) {
        game = (VFMAData *)HLib_GetTaskDataForTask(task);
        if (game) {
            slot = vfFindCharacterSlot(game, character);
            if (slot != 99)
                return (int16_t)game->actors[slot]->facingAngleStep;
        }
    }
    return 0;
}
#endif

void MFBT_ResetSurfaceIds() {
    int32_t rangeIndex;
    for (rangeIndex = 0; rangeIndex < (int32_t)(sizeof(g_mfbtTextSurfaces) / sizeof((g_mfbtTextSurfaces)[0])); ++rangeIndex) {
        (g_mfbtTextSurfaces)[rangeIndex].index = -1;
    }
}
void MFBT_CreateTextSurface(int32_t index, const char *text, int32_t width, int32_t height) {
    g_mfbtTextSurfaces[index].width = width;
    g_mfbtTextSurfaces[index].height = height;
    if (g_mfbtTextSurfaces[index].index != -1)
        ReleaseSpriteTexture(g_mfbtTextSurfaces[index].index);
    g_mfbtTextSurfaces[index].index = WIND_CreateCenteredTextSurface(((MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->windTask, text, width, 0xffff, -4096, 1);
}
static void MFBT_DrawText(int32_t index, int32_t x, int32_t y, float depth) {
    OriginalStrip strip;
#if !defined(SHENMUE_TARGET_S1_DC_JP)
    if (!g_framePresentationPermission)
        return;
#endif
    if (g_mfbtTextSurfaces[index].index == -1)
        return;

    (&strip)->flags = 0;
    (&strip)->corner0 = 0xffffffffU;
    (&strip)->vertexCount = 0;
    (&strip)->normalizedX2 = 0;
    (&strip)->normalizedY1 = 0;
    (&strip)->normalizedX3 = 1;
    (&strip)->normalizedY2 = 1;
    (&strip)->normalizedY3 = 0;
    PlaceScreenQuad(&strip, 5, x, y, g_mfbtTextSurfaces[index].width, g_mfbtTextSurfaces[index].height);
    (&strip)->flags |= 0x400U;
    SetRenderFlags_UnmapAndDraw_0(&strip, g_mfbtTextSurfaces[index].index, depth);
}
void MFBT_ReleaseTextSurfaces() {
    int32_t rangeIndex;
    for (rangeIndex = 0; rangeIndex < (int32_t)(sizeof(g_mfbtTextSurfaces) / sizeof((g_mfbtTextSurfaces)[0])); ++rangeIndex) {
        if ((g_mfbtTextSurfaces)[rangeIndex].index != -1) {
            ReleaseSpriteTexture((g_mfbtTextSurfaces)[rangeIndex].index);
            (g_mfbtTextSurfaces)[rangeIndex].index = -1;
        }
    }
}
void MFBT_Init() {
#if defined(SHENMUE_TARGET_S1_DC_JP) || defined(SHENMUE_TARGET_S1_DC_PASSPORT)
    char defeated[] = "\xbf\xcd\xc8\xb4\xa4\xad";
    char colon[] = "\xa1\xa7";
    char rank[] = "\xb0\xcc\xa4\xcb\xa5\xe9\xa5\xf3\xa5\xaf\xa5\xa4\xa5\xf3";
#else
    char defeated[] = "Defeated";
    char colon[] = "\xa1\xa7";
    char rank[] = "\xa3\xd2\xa3\xe1\xa3\xee\xa3\xeb";
    char first[] = "\xa3\xf3\xa3\xf4";
    char second[] = "\xa3\xee\xa3\xe4";
    char third[] = "\xa3\xf2\xa3\xe4";
    char other[] = "\xa3\xf4\xa3\xe8";
    char your[] = "\xa3\xd9\xa3\xef\xa3\xf5\xa3\xf2";
    char is[] = "\xa3\xe9\xa3\xf3";
    char you[] = "\xa3\xd9\xa3\xef\xa3\xf5";
    char did[] = "\xa3\xe4\xa3\xe9\xa3\xe4";
    char notText[] = "\xa3\xee\xa3\xef\xa3\xf4";
    char in[] = "\xa3\xe9\xa3\xee";
#endif
    uint32_t defaults[5] = {18000, 36000, 54000, 72000, 90000};
    int32_t index;
    uint32_t size;
    void *data;
    extern uint32_t g_70mbBestTimesTicks[5];
    extern uint32_t g_mfbtCurrentDefeatedEnemies;
    g_mfbtCurrentDefeatedEnemies = 0;
    if (((const uint32_t *)(g_playerStats.pages.save70MBSamples))[0] <= 100) {
        for (index = 0; index < 5; ++index)
            g_70mbBestTimesTicks[index] = defaults[index];
    } else {
        for (index = 0; index < 5; ++index)
            g_70mbBestTimesTicks[index] = ((const uint32_t *)(g_playerStats.pages.save70MBSamples))[index];
    }
#if defined(SHENMUE_TARGET_S1_DC_JP) || defined(SHENMUE_TARGET_S1_DC_PASSPORT)
    MFBT_CreateTextSurface(1, defeated, 128, 32);
    MFBT_CreateTextSurface(3, colon, 32, 32);
    MFBT_CreateTextSurface(4, rank, 256, 32);
#else
    MFBT_CreateTextSurface(0, defeated, 256, 32);
    MFBT_CreateTextSurface(1, colon, 32, 32);
    MFBT_CreateTextSurface(2, rank, 256, 32);
    MFBT_CreateTextSurface(3, first, 128, 32);
    MFBT_CreateTextSurface(4, second, 128, 32);
    MFBT_CreateTextSurface(5, third, 128, 32);
    MFBT_CreateTextSurface(6, other, 128, 32);
    MFBT_CreateTextSurface(7, your, 128, 32);
    MFBT_CreateTextSurface(8, is, 128, 32);
    MFBT_CreateTextSurface(9, you, 128, 32);
    MFBT_CreateTextSurface(10, did, 128, 32);
    MFBT_CreateTextSurface(11, notText, 128, 32);
    MFBT_CreateTextSurface(12, in, 128, 32);
#endif
    size = shenOpenFile("sprite", "LOADNUM.SPR");
    data = HLib_AllocHeapMemBlock(size, SHEN_NAME4('L', 'D', 'T', 'D'));
    shenLoadFile("sprite", "LOADNUM.SPR", data, ((int32_t)(size)));
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    LoadSpriteTextureListSized(data, size, g_mfbtDigitSurfaces);
#else
    LoadSpriteTextureList(data, size, g_mfbtDigitSurfaces);
#endif
    HLib_FreeTaskDataDefault(((TaskData *)(data)));
    g_mfbtPreviousTime = g_70mbLastTimeTicks;
}
void MFBT_DrawElapsedTime(uint32_t ticks) {
    extern uint32_t g_mfbtCurrentDefeatedEnemies;
    OriginalStrip strip;
    int32_t count;
    int8_t digits[3];
    register int32_t first;
    register int32_t index;
#if !defined(SHENMUE_TARGET_S1_DC_JP)
    if (!g_framePresentationPermission)
        return;
#endif

    (&strip)->flags = 0;
    (&strip)->corner0 = 0xffffffffU;
    (&strip)->vertexCount = 0;
    (&strip)->normalizedX2 = 0;
    (&strip)->normalizedY1 = 0;
    (&strip)->normalizedX3 = 1;
    (&strip)->normalizedY2 = 1;
    (&strip)->normalizedY3 = 0;
    strip.flags |= 0x400U;
    count = ((int32_t)(g_mfbtCurrentDefeatedEnemies));
    if (count > 999)
        count = 999;

    first = 2;
    for (index = 2; index >= 0; --index) {
        digits[index] = ((int8_t)(count % 10));
        count /= 10;
        if (digits[index] > 0)
            first = index;
    }
    for (index = first; index < 3; ++index) {
        PlaceScreenQuad(&strip, 5, index * 32 + 120, 432, 32, 32);
        SetRenderFlags_UnmapAndDraw_0(&strip, g_mfbtDigitSurfaces[digits[index]], 1.0f);
    }
#if defined(SHENMUE_TARGET_S1_DC_JP) || defined(SHENMUE_TARGET_S1_DC_PASSPORT)
    MFBT_DrawTime(ticks, 350, 432, 1.0f);
    MFBT_DrawText(1, 244, 432, 1.0f);
#else
    MFBT_DrawTime(ticks, 420, 432, 1.0f);
    MFBT_DrawText(0, 340, 432, 1.0f);
#endif
}
int32_t MFBT_InsertTime(uint32_t ticks) {
    extern uint32_t g_mfbtCurrentDefeatedEnemies;
    int32_t rank;
    extern uint32_t g_70mbBestTimesTicks[5];
    g_70mbLastRankIndex = 5;
    for (rank = 0; rank < 5; ++rank) {
        int32_t destination;
        if (ticks >= g_70mbBestTimesTicks[rank])
            continue;
        g_mfbtCurrentDefeatedEnemies = g_70mbBestTimesTicks[4];
        for (destination = 4; destination > rank; --destination)
            g_70mbBestTimesTicks[destination] = g_70mbBestTimesTicks[destination - 1];
        g_70mbBestTimesTicks[rank] = ticks;
        g_70mbLastRankIndex = rank;
        break;
    }
    g_70mbLastTimeTicks = ticks;
    return g_70mbLastRankIndex;
}
void MFBT_DrawRankResult() {
    OriginalStrip strip;
#if !defined(SHENMUE_TARGET_S1_DC_JP) && !defined(SHENMUE_TARGET_S1_DC_PASSPORT)
    int32_t suffix;
#endif
#if !defined(SHENMUE_TARGET_S1_DC_JP)
    if (!g_framePresentationPermission)
        return;
#endif
    if ((uint32_t)g_70mbLastRankIndex >= 5U)
        return;

    (&strip)->flags = 0;
    (&strip)->corner0 = 0xffffffffU;
    (&strip)->vertexCount = 0;
    (&strip)->normalizedX2 = 0;
    (&strip)->normalizedY1 = 0;
    (&strip)->normalizedX3 = 1;
    (&strip)->normalizedY2 = 1;
    (&strip)->normalizedY3 = 0;
    strip.flags |= 0x400U;
#if defined(SHENMUE_TARGET_S1_DC_JP) || defined(SHENMUE_TARGET_S1_DC_PASSPORT)
    PlaceScreenQuad(&strip, 5, 230, 300, 32, 32);
    SetRenderFlags_UnmapAndDraw_0(&strip, g_mfbtDigitSurfaces[g_70mbLastRankIndex + 1], 1.0f);
    MFBT_DrawText(4, 342, 300, 1.0f);
#else
    PlaceScreenQuad(&strip, 5, 430, 300, 32, 32);
    SetRenderFlags_UnmapAndDraw_0(&strip, g_mfbtDigitSurfaces[g_70mbLastRankIndex + 1], 1.0f);
    MFBT_DrawText(7, 196, 300, 1.0f);
    MFBT_DrawText(2, 378, 300, 1.0f);
    MFBT_DrawText(8, 426, 300, 1.0f);
    suffix = g_70mbLastRankIndex == 0 ? 3 : g_70mbLastRankIndex == 1 ? 4 : g_70mbLastRankIndex == 2 ? 5 : 6;
    MFBT_DrawText(suffix, 512, 300, 1.0f);
#endif
}
#if !defined(SHENMUE_TARGET_S1_DC_JP) && !defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void MFBT_DrawResult() {
    OriginalStrip strip;
    if (!g_framePresentationPermission)
        return;
    MFBT_DrawText(9, 160, 300, 1.0f);
    MFBT_DrawText(10, 256, 300, 1.0f);
    MFBT_DrawText(11, 348, 300, 1.0f);
    MFBT_DrawText(2, 506, 300, 1.0f);
    MFBT_DrawText(12, 558, 300, 1.0f);
}
#endif
void MFBT_ReleaseResources() {
    int32_t rangeIndex;
    for (rangeIndex = 0; rangeIndex < (int32_t)(sizeof(g_mfbtDigitSurfaces) / sizeof(g_mfbtDigitSurfaces[0])); ++rangeIndex) {
        ReleaseSpriteTexture(g_mfbtDigitSurfaces[rangeIndex]);
    }
}
void MFBT_DrawFightResultTransition(void *unused0) {
    extern uint32_t g_70mbBestTimesTicks[5];
#if defined(SHENMUE_TARGET_S1_DC_JP) || defined(SHENMUE_TARGET_S1_DC_PASSPORT)
    char place[] = "\xb0\xcc";
#else
    char first[] = "\xa3\xf3\xa3\xf4";
    char second[] = "\xa3\xee\xa3\xe4";
    char third[] = "\xa3\xf2\xa3\xe4";
    char other[] = "\xa3\xf4\xa3\xe8";
#endif
    OriginalStrip strip;
    int32_t index;
#if !defined(SHENMUE_TARGET_S1_DC_JP)
    if (!g_framePresentationPermission)
        return;
#endif

    (&strip)->flags = 0;
    (&strip)->corner0 = 0xffffffffU;
    (&strip)->vertexCount = 0;
    (&strip)->normalizedX2 = 0;
    (&strip)->normalizedY1 = 0;
    (&strip)->normalizedX3 = 1;
    (&strip)->normalizedY2 = 1;
    (&strip)->normalizedY3 = 0;
    strip.flags |= 0x400U;
#if defined(SHENMUE_TARGET_S1_DC_JP) || defined(SHENMUE_TARGET_S1_DC_PASSPORT)
    MFBT_CreateTextSurface(1, place, 32, 32);
    for (index = 0; index < 5; ++index) {
        PlaceScreenQuad(&strip, 5, 192, index * 32 + 192, 32, 32);
        SetRenderFlags_UnmapAndDraw_0(&strip, g_mfbtDigitSurfaces[index + 1], 1.0f);
        MFBT_DrawText(1, 224, index * 32 + 192, 1.0f);
        MFBT_DrawTime(g_70mbBestTimesTicks[index], 320, index * 32 + 192, 1.0f);
    }
#else
    MFBT_CreateTextSurface(3, first, 64, 32);
    MFBT_CreateTextSurface(4, second, 64, 32);
    MFBT_CreateTextSurface(5, third, 64, 32);
    MFBT_CreateTextSurface(6, other, 64, 32);
    for (index = 0; index < 5; ++index) {
        PlaceScreenQuad(&strip, 5, 176, index * 32 + 192, 32, 32);
        SetRenderFlags_UnmapAndDraw_0(&strip, g_mfbtDigitSurfaces[index + 1], 1.0f);
        if (index == 4)
            MFBT_DrawText(index + 2, 224, index * 32 + 192, 1.0f);
        else
            MFBT_DrawText(index + 3, 224, index * 32 + 192, 1.0f);
        MFBT_DrawTime(g_70mbBestTimesTicks[index], 304, index * 32 + 192, 1.0f);
    }
#endif
}
static void MFBT_DrawTime(uint32_t ticks, int32_t x, int32_t y, float depth) {
    OriginalStrip strip;
    uint32_t remainder;
    uint8_t index;
#if !defined(SHENMUE_TARGET_S1_DC_JP)
    if (!g_framePresentationPermission)
        return;
#endif

    (&strip)->flags = 0;
    (&strip)->corner0 = 0xffffffffU;
    (&strip)->vertexCount = 0;
    (&strip)->normalizedX2 = 0;
    (&strip)->normalizedY1 = 0;
    (&strip)->normalizedX3 = 1;
    (&strip)->normalizedY2 = 1;
    (&strip)->normalizedY3 = 0;
    (&strip)->flags |= 0x400U;
#if defined(SHENMUE_TARGET_S1_DC_JP) || defined(SHENMUE_TARGET_S1_DC_PASSPORT)
    MFBT_DrawText(3, x + 74, y, depth);
    MFBT_DrawText(3, x + 162, y, depth);
#else
    MFBT_DrawText(1, x + 74, y, depth);
    MFBT_DrawText(1, x + 162, y, depth);
#endif
    if (ticks > 108000U)
        ticks = 108000U;
    remainder = ticks * 100U;
    for (index = 0; index < 6; ++index) {
        const DigitPosition *position;
        uint8_t size;
        const uint32_t digit = remainder / kMfbtTimeDivisors[index];
        remainder %= kMfbtTimeDivisors[index];
        position = &kMfbtTimeDigits[index];
        size = (uint8_t)position->size;
#if defined(SHENMUE_S1_SHC)
        PlaceScreenQuad(&strip, 5, x + position->x, y + position->y, size, size);
#else
        UILayout_BuildQuad(&strip, 5, x + position->x, y + position->y, size, size, 1.0f, 1.0f, 0);
#endif
        SetRenderFlags_UnmapAndDraw_0(&strip, g_mfbtDigitSurfaces[digit], depth);
    }
}

#if SHENMUE_IS_S1
extern uint32_t g_mfbtCurrentDefeatedEnemies;
uint32_t MFBT_GetCurrentDefeatedEnemies() {
    return g_mfbtCurrentDefeatedEnemies;
}
#endif
void vfInitReactTable(VFMAData *game) {
    uint8_t index;
    Character **character;
    VFFormationGroup **wave;
    VFReact *table;
    int8_t kind = -1;
    game->voiceCodeIndex = -1;
    game->voiceDelay = 0;
    character = game->characters;
    wave = game->battleMeta.waves;
    for (index = 0; index < 6; ++index, ++character, ++wave) {
        if (*character) {
            uint8_t style = (*wave)->fightStyle;
            if (style == 12 || style == 57) {
                kind = 0;
                break;
            }
            if (style == 29) {
                kind = 1;
                break;
            }
            if (style == 28) {
                kind = 2;
                break;
            }
        }
    }
    game->reactionTypeIndex = kind;
    if (kind != -1)
        for (table = g_vfDialogueBanks[kind], index = 0; table[index].voice; ++index)
            table[index].hasUsed = 0;
}
bool vfAssignVoiceFor(VFMAData *game, uint8_t code) {
    VFReact *reaction;
    if (CVWK_IsSlotActive(nullptr) || game->voiceCodeIndex != -1 || (game->flags & 4U))
        return false;
    reaction = &(g_vfDialogueBanks[game->reactionTypeIndex][code]);
    if (reaction->hasUsed == 1)
        return false;
    game->voiceCodeIndex = ((int8_t)(code));
    game->voiceDelay = reaction->frameDelay;
    return true;
}
bool vfmaAssignVoiceReactForFrame(VFMAData *game, uint8_t code) {
    return game->frameCount >= 450U && !game->timer6 && RandomFloat() <= 0.5f && vfAssignVoiceFor(&((*game)), code);
}
void vfQueueVoiceReaction_VFMADataPtr(VFMAData *game) {
    VFReact *reaction;
    int8_t code = game->voiceCodeIndex;
    VFReact *table;
    if (game->flags & 4U) {
        code = -1;
        game->voiceDelay = 0;
    }
    if (code == -1)
        return;
    if (game->voiceDelay) {
        --game->voiceDelay;
        return;
    }
    table = g_vfDialogueBanks[game->reactionTypeIndex];
    reaction = &(table[code]);
    ProcessSubtitleFile(reaction->voice, 0, 0, nullptr);
    reaction->hasUsed = 1;
    code = reaction->nextVoiceCode;
    game->voiceCodeIndex = code;
    game->voiceDelay = code == -1 ? 0 : table[code].frameDelay;
}
void InitVFGW_s1() {
    VFGW *const gauge = ((VFGW *)(HLib_AllocHeapMemBlock(sizeof(VFGW), SHEN_NAME4('V', 'F', 'G', 'W'))));
    g_pVFGW_Widget = gauge;
    HLib_EnableTokenCheck(gauge);
    gauge->hp = 0;
    gauge->field0 = 100.0f;
    gauge->field4 = 100.0f;
    gauge->field8 = 90.0f;
    gauge->sweepPos = 0;
    gauge->sweepPhaseReset = 80;
    gauge->sweepPhase = 0;
    gauge->sweepActive = 0;
    gauge->sweepPhaseStep = 8;
    gauge->sweepDir = 1;
    gauge->field18 = 129;
    gauge->sweepPosMax = 255;
    gauge->sweepPosMin = 137;
    *((uint32_t *)(&gauge->field20)) = 0;
    gauge->pulsePos = 0;
    gauge->pulseAmpBase = 80;
    gauge->pulseAmp = 0;
    gauge->pulseLocked = 0;
    gauge->pulseStep = 30;
    gauge->pulseDir = 1;
    gauge->pulsePosMax = 255;
    gauge->pulsePosMin = 66;
}
void vfReleaseGauge() {
    HLib_DisableTokenCheck(g_pVFGW_Widget);
    HLib_FreeTaskDataDefault(((TaskData *)(g_pVFGW_Widget)));
    g_pVFGW_Widget = nullptr;
}

static void PrepareFightStrip(OriginalStrip *strip) {
    strip->flags = 0x400;
    strip->corner0 = 0xffffffffU;
    strip->vertexCount = 0;
    strip->normalizedY1 = strip->normalizedX2 = strip->normalizedY3 = 0.0f;
    strip->normalizedY2 = strip->normalizedX3 = 1.0f;
}

void vfgwUpdateGauge_FightingMotionWork(FightingMotionWork *actor) {
    VFMAData *game;
    OriginalStrip strip;
    int16_t difference;
    float scale;
    float segmentHp;
    uint16_t hp;
    uint8_t count;
    uint16_t remainder;
    uint16_t divisor;
    uint16_t third;
    uint8_t style;
    uint8_t index;
    uint16_t selection;
    VFGW *gauge;
    if (!g_framePresentationPermission)
        return;
    game = &(*actor->game);
    if (game->battleType == 2 || game->battleType == 4 || (game->flags & 0x18U))
        return;
    gauge = g_pVFGW_Widget;
    if (!gauge)
        return;

    PrepareFightStrip(&(strip));
    if (!gauge->sweepActive)
        gauge->sweepPos = ((int16_t)(gauge->sweepPos + gauge->sweepPhaseStep * gauge->sweepDir));
    if (gauge->sweepPos >= gauge->sweepPosMax) {
        gauge->sweepPos = gauge->sweepPosMax;
        if (gauge->sweepPhase >= 0) {
            gauge->sweepDir = 0;
            gauge->sweepActive = 1;
        } else {
            gauge->sweepDir = -1;
            gauge->sweepActive = 0;
        }
        if (gauge->sweepActive == 1)
            gauge->sweepPhase = ((int16_t)(gauge->sweepPhase - gauge->sweepPhaseStep));
    } else if (gauge->sweepPos <= gauge->sweepPosMin) {
        gauge->sweepDir = 1;
        gauge->sweepPos = gauge->sweepPosMin;
        gauge->sweepActive = 0;
        gauge->sweepPhase = gauge->sweepPhaseReset;
    }
    if (!gauge->pulseLocked)
        gauge->pulsePos = ((int16_t)(gauge->pulsePos + gauge->pulseStep * gauge->pulseDir));
    if (gauge->pulsePos >= gauge->pulsePosMax) {
        gauge->pulsePos = gauge->pulsePosMax;
        if (gauge->pulseAmp >= 0) {
            gauge->pulseDir = 0;
            gauge->pulseLocked = 1;
        } else {
            gauge->pulseDir = -1;
            gauge->pulseLocked = 0;
        }
        if (gauge->pulseLocked == 1)
            gauge->pulseAmp = ((int16_t)(gauge->pulseAmp - gauge->pulseStep));
    } else if (gauge->pulsePos <= gauge->pulsePosMin) {
        gauge->pulseDir = 1;
        gauge->pulsePos = gauge->pulsePosMin;
        gauge->pulseLocked = 0;
        gauge->pulseAmp = gauge->pulseAmpBase;
    }
    difference = ((int16_t)(actor->currentHp - gauge->hp));
    if (SHEN_FABS(((float)(difference))) > 8.0f)
        difference = difference < 0 ? -8 : 8;
    gauge->hp = ((int16_t)(gauge->hp + difference));
    scale = gauge->field0 / 100.0f;
    UILayout_BuildQuad(&strip, 5, 72, 404, 128, 128, scale, scale, 0);
    strip.corner0 = ((uint32_t)(((uint16_t)(gauge->field18)))) << 24 | 0xffffffU;
    SetRenderFlags_UnmapAndDraw_0(&strip, g_vfGaugeTextures[0], 1.0f);
    segmentHp = ((float)(actor->maximumHp)) / 12.0f;
    hp = ((uint16_t)(gauge->hp));
    count = ((uint8_t)(((int32_t)(((float)(hp)) / segmentHp))));
    remainder = ((uint16_t)(hp - ((uint16_t)(segmentHp)) * count));
    divisor = ((uint16_t)(segmentHp / 3.0f + 0.5f));
    third = ((uint16_t)(remainder / divisor));
    style = (actor->triggerMask & 0x40000U) ? 5 : (game->gameFlags & 0x400000U) ? 2 : 3;
    for (index = 0; index < 12; ++index) {
        if (index < count) {
            DrawGaugeSegment(&(strip), index, ((uint16_t)(gauge->field18)), 6);
            DrawGaugeSegment(&(strip), index, gauge->sweepPos, style);
        } else {
            DrawGaugeSegment(&(strip), index, ((uint16_t)(gauge->field18)), 4);
        }
    }
    selection = ((uint16_t)(g_sdkVertexBufferPointers[2]));
    if (count < 12) {
        if (third > 1)
            selection = third == 2 ? 2 : 1;
        else if ((third == 1 || third == 0) && count != 12 && count != 0)
            selection = 2;
        else if (third == 1 && count == 0)
            selection = 2;
    } else if (third == 1 && count == 12) {
        selection = 0;
    }
    index = count;
    if (selection == 0)
        index = ((uint16_t)(count - 1U));
    if (selection <= 2) {
        DrawGaugeSegment(&(strip), index, ((uint16_t)(gauge->field18)), 6);
        DrawGaugeSegment(&(strip), index, gauge->pulsePos, selection == 2 ? 7 : style);
    }
}

static void DrawGaugeSegment(OriginalStrip *strip, uint16_t index, int32_t alpha, uint8_t texture) {
    VFGW *gauge;
    float spacing;
    float scale;
    const Vector2s *point;
    uint16_t x;
    uint16_t y;
    if (!g_framePresentationPermission)
        return;
    gauge = g_pVFGW_Widget;
    spacing = gauge->field8 / 100.0f;
    scale = gauge->field4 / 100.0f;
    point = &(kGaugeSegmentPositions[index]);
    x = ((uint16_t)(((int32_t)(SHEN_FMA(spacing, ((float)(point->x)), 72.0f)))));
    y = ((uint16_t)(((int32_t)(SHEN_FMA(spacing, ((float)(point->y)), 404.0f)))));
    UILayout_BuildQuad(strip, 5, x, y, 16, 16, scale, scale, 0);
    strip->corner0 = ((uint32_t)(alpha)) << 24 | 0xffffffU;
    SetRenderFlags_UnmapAndDraw_0(strip, g_vfGaugeTextures[texture], 2.0f);
}
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const uint32_t kVfVoiceEventProbabilityBits[5] = {0x3e999999U, 0x3e999999U, 0x3f800000U, 0x3e4cccccU, 0x3f800000U};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const Vector2s kVfGaugeSegmentPositions[12] = {
    {-38, 0}, {-34, -17}, {-21, -31}, {-4, -38}, {14, -35}, {29, -25}, {38, -8}, {38, 9}, {29, 26}, {14, 36}, {-4, 39}, {-21, 32}};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const uint8_t kVfGaugeBackgroundTextures[4] = {4, 5, 7, 1};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const uint8_t kVfGaugeInitialTextures[4] = {4, 5, 7, 6};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const uint8_t kVfGaugeAlternateTextures[4] = {4, 2, 7, 6};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const uint8_t kVfGaugeFinalTextures[4] = {4, 3, 7, 6};
#endif
