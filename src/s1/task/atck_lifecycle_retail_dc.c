#include "shenmue_dc.h"
#include "s1/task/atck_retail_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/file_loader_dc.h"
#include "s1/render_callbacks_dc.h"
#include "s1/texture_loader_dc.h"
#include "s1/task/scen/retail_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/initialization_dc.h"
#include "s1/ui_state_retail_dc.h"
#include "s1/inventory_retail_dc.h"
#include "s1/task/move_skill_retail_dc.h"
#include "s1/task/scen/flags_retail_dc.h"
#include "platform/dc/sdk_dc.h"
#include <mathf.h>

const AtckRaceDialConfig *g_RaceDial_UI = nullptr;
const float *g_pGaugeValueSrc = nullptr;
SHEN_ARRAY(int32_t, 3, g_RaceTimeSlots) = SHEN_ZERO;
uint8_t g_ATCK_flags = 0;
uint8_t g_BlinkPhase = 0;
uint8_t g_ATCK_enable_state = 0;
uint8_t g_racedial_state = 0;
int8_t g_RaceDialMode = 0;

void ATCK_Reset() {
    int32_t index;
    g_pATCK = nullptr;
    for (index = 0; index < 5; ++index)
        g_LAPTIME_sprites[index] = -1;
    for (index = 0; index < 3; ++index)
        g_RaceTimeSlots[index] = -1;
    g_RaceDial_UI = nullptr;
    g_pGaugeValueSrc = nullptr;
    g_ATCK_flags = 0;
    g_BlinkPhase = 0;
    g_ATCK_enable_state = 0;
    g_racedial_state = 0;
    g_atckSpriteParameters.halfScreenX = 0.0f;
    g_atckSpriteParameters.halfScreenY = 0.0f;
    g_atckSpriteParameters.positionScaleX = 1.0f;
    g_atckSpriteParameters.positionScaleY = 1.0f;
    g_atckSpriteParameters.scaledWidth = 16;
    g_atckSpriteParameters.scaledHeight = 16;
    g_atckSpriteParameters.depthOrScale = 2.0f;
    g_atckSpriteParameters.angle = 0;
    g_atckSpriteParameters.alignmentType = 0;
    g_atckSpriteParameters.flags14 = 0;
    g_atckSpriteParameters.pvrSurfaceIndex = 0x115;
}

void ATCK_SetFlag(int8_t bit, int8_t enabled) {
    if (enabled)
        g_ATCK_flags |= 1 << bit;
    else
        g_ATCK_flags &= ~(1 << bit);
}

void ATCK_UpdateBestRaceTime(int32_t composite, int32_t slot) {
    PlayerStatsPages *const pages = &g_playerStats.pages;
    uint32_t value;
    if (composite) {
        value = ((uint32_t)(ATCK_EncodeRaceDialCompositeValue(g_RaceTimeSlots[0], g_RaceTimeSlots[1], g_RaceTimeSlots[2])));
        if (!pages->bestCompositeTime)
            pages->bestCompositeTime = value;
        if (pages->bestCompositeTime > value)
            pages->bestCompositeTime = value;
    } else {
        value = ((uint32_t)(g_RaceTimeSlots[slot]));
        if (((int32_t)(value)) >= 0) {
            if (!pages->bestSegmentTime)
                pages->bestSegmentTime = value;
            if (pages->bestSegmentTime > value)
                pages->bestSegmentTime = value;
        }
    }
}

void ATCK_SetRaceTimeSlot(int32_t frames, int32_t slot, float fraction) {
    g_RaceTimeSlots[slot] = ATCK_EncodeRaceSlotTime(frames, fraction);
}

void ATCK_StartRaceDial() {
    if (g_RaceDial_UI)
        g_racedial_state = 1;
}

void shenStartForkliftRaceMode() {
    if (g_LAPTIME_sprites[0] == -1) {
        const uint32_t size = ((uint32_t)(shenOpenFile("sprite", "LAPTIME.SPR")));
        void *const file = ReadFile("sprite", "LAPTIME.SPR", SHEN_NAME_VALUE(TASK_LAPT));
        LoadSpriteTextureListSized(file, size, (&g_LAPTIME_sprites[0]));
        HLib_FreeTaskDataDefault(((TaskData *)(file)));
    }
    if (!g_pATCK) {
        g_pATCK = HLib_EnqueueTaskWithoutParameter(ATCK_Callback, 8, 0);
        g_ATCK_flags |= 2U;
        g_ATCK_flags |= 1U;
    }
}

void ATCK_SetRaceDialConfig(const AtckRaceDialConfig *config) {
    g_RaceDial_UI = config;
}

void ATCK_SetGaugeValueSource(const float *source) {
    g_pGaugeValueSrc = source;
}

void ATCK_SetRaceDialMode(uint8_t mode) {
    g_RaceDialMode = mode;
}

void ATCK_SetBlinkEnabled(int32_t enabled) {
    if (enabled) {
        g_ATCK_enable_state = 1;
    } else {
        g_ATCK_enable_state = 0;
        g_BlinkPhase = 0;
    }
}

void FreeAtck() {
    int32_t index;
    g_RaceDial_UI = nullptr;
    g_pGaugeValueSrc = nullptr;
    g_BlinkPhase = 0;
    g_ATCK_enable_state = 0;
    if (g_pATCK) {
        HLib_DestroyTask(g_pATCK);
        g_pATCK = nullptr;
    }
    for (index = 0; index < 5; ++index) {
        if (g_LAPTIME_sprites[index] != -1) {
            ReleaseSpriteTexture(g_LAPTIME_sprites[index]);
            g_LAPTIME_sprites[index] = -1;
        }
    }
    for (index = 0; index < 3; ++index)
        g_RaceTimeSlots[index] = -1;
    g_racedial_state = 0;
}

void ATCK_Callback(TaskData *task) {
    SubmitRenderCallback(ATCK_DrawHUD, nullptr);
    if (g_ATCK_enable_state)
        g_BlinkPhase = ((uint8_t)((g_BlinkPhase + 1U) & 15U));
}

void ATCK_DrawHUD(void *unused0) {
    if (!g_framePresentationPermission)
        return;
    if ((g_ATCK_flags & 1U) && g_RaceDial_UI) {
        int32_t displayed[4];
        int32_t lap[2];
        int32_t position[2];
        int32_t bestLap;
        int32_t index;
        int32_t y;
        int32_t mode;
        for (index = 0; index < 2; ++index) {
            lap[index] = (&g_RaceDial_UI->currentLap)[index];
            position[index] = (&g_RaceDial_UI->rank)[index];
        }
        if (!g_racedial_state) {
            for (index = 0; index < 3; ++index) {
                if (g_RaceTimeSlots[index] >= 0)
                    displayed[index] = g_RaceTimeSlots[index];
                else
                    displayed[index] = ATCK_RaceFramesToEncodedTime(g_RaceDial_UI->lapFrames[index]);
            }
        } else {
            uint32_t usedFrames = 0;
            for (index = 0; index < 3; ++index) {
                if (g_RaceTimeSlots[index] != -1 && index < lap[0] - 1) {
                    usedFrames += ((uint32_t)(ATCK_EncodedTimeToFrames(g_RaceTimeSlots[index])));
                    displayed[index] = g_RaceTimeSlots[index];
                } else {
                    displayed[index] = 0;
                }
            }
            displayed[lap[0] - 1] = ATCK_FramesToEncodedTime(((int32_t)(((uint32_t)(ATCK_EncodedTimeToFrames(ATCK_RaceFramesToEncodedTime(kAtckRaceLimitFrames)))) - usedFrames)));
        }
        displayed[3] = ATCK_EncodeRaceDialCompositeValue(displayed[0], displayed[1], displayed[2]);
        if (g_RaceTimeSlots[2] == -1) {
            if (g_RaceTimeSlots[lap[0] - 1] == -1)
                displayed[lap[0] - 1] += kAtckBlinkGlyphLut[(int8_t)g_BlinkPhase];
            displayed[3] = displayed[3] / 10 * 10;
            displayed[3] += kAtckBlinkGlyphLut[(int8_t)g_BlinkPhase + 1];
        }
        bestLap = -1;
        if (g_RaceTimeSlots[0] != -1) {
            bestLap = 0;
            if (g_RaceTimeSlots[1] != -1) {
                if (g_RaceTimeSlots[0] > g_RaceTimeSlots[1])
                    bestLap = 1;
                if (g_RaceTimeSlots[2] != -1 && g_RaceTimeSlots[2] < g_RaceTimeSlots[bestLap])
                    bestLap = 2;
            }
        }
        ATCK_DrawSprite(2, 80, 20, 0, 0, 8.0f, 40.0f);
        ATCK_DrawRaceTime(96, 42, displayed[3], 1);
        ATCK_DrawSprite(1, 64, 32, 0, 0, 14.0f, 56.0f);
        ATCK_DrawRacePosition(95, 56, lap[0], lap[1]);
        y = 88;
        for (index = 0; index < 3; ++index) {
            if (index == bestLap) {
                mode = 0;
                ATCK_DrawSprite(31, 64, 16, 0, 0, 8.0f, ((float)(y)));
            } else {
                mode = 1;
                ATCK_DrawSprite(3, 64, 16, 0, 0, 8.0f, ((float)(y)));
            }
            ATCK_DrawDigit(index + 1, mode, 60.0f, ((float)(y)), 1.0f);
            ATCK_DrawRaceTime(96, y, displayed[index], mode);
            y += 20;
        }
        y -= 8;
        ATCK_DrawSprite(4, 128, 32, 0, 0, -9.0f, ((float)(y)));
        ATCK_DrawRacePosition(95, y, position[0], position[1]);
    }
    if (g_ATCK_flags & 2U)
        ATCK_DrawGauge();
}
int32_t ATCK_EncodeRaceSlotTime(int32_t frames, float fraction) {
    const int32_t hundredths = ((int32_t)(fraction * 100.0f));
    const int32_t tenths = ATCK_RaceFramesToEncodedTime(frames) / 10 * 10;
    return frames % 3 * 3 + hundredths + tenths;
}

int32_t ATCK_EncodeRaceDialCompositeValue(int32_t first, int32_t second, int32_t third) {
    const int32_t a = ATCK_EncodedTimeToFrames(first);
    const int32_t b = ATCK_EncodedTimeToFrames(second);
    return ATCK_FramesToEncodedTime(ATCK_EncodedTimeToFrames(third) + (a + b));
}

int32_t ATCK_EncodedTimeToFrames(int32_t value) {
    int32_t index;
    uint32_t frames = 0;
    for (index = 0; index < 5; ++index) {
        const int32_t digit = value / kAtckTimeDecimalUnits[index];
        value -= digit * kAtckTimeDecimalUnits[index];
        frames += ((uint32_t)(digit)) * ((uint32_t)(kAtckTimeFrameUnits[index]));
    }
    return ((int32_t)(frames));
}

int32_t ATCK_FramesToEncodedTime(int32_t frames) {
    int32_t index;
    uint32_t value = 0;
    for (index = 0; index < 5; ++index) {
        const int32_t digit = frames / kAtckTimeFrameUnits[index];
        value += ((uint32_t)(digit)) * ((uint32_t)(kAtckTimeDecimalUnits[index]));
        frames -= digit * kAtckTimeFrameUnits[index];
    }
    return ((int32_t)(value));
}

int32_t ATCK_RaceFramesToEncodedTime(int32_t frames) {
    int32_t tenths;
    int32_t seconds;
    int32_t minutes;
    tenths = frames / 3;
    seconds = tenths / 10;
    tenths = tenths - seconds * 10;
    minutes = seconds / 60;
    seconds = seconds - minutes * 60;
    return minutes * 10000 + seconds * 100 + tenths * 10;
}

void ATCK_DrawRacePosition(int32_t x, int32_t y, int32_t position, int32_t count) {
    if (position < 0)
        position = 1;
    if (count < 0)
        count = 1;
    if (position >= 5)
        position = 5;
    if (count >= 5)
        count = 5;
    if (position >= count)
        position = count;
    ATCK_DrawSprite(position + 19, 16, 20, 0, 0, ((float)(x)), ((float)(y + 6)));
    x += 16;
    ATCK_DrawSprite(0, 16, 32, 0, 0, ((float)(x)), ((float)(y)));
    x += 16;
    ATCK_DrawSprite(count + 19, 16, 20, 0, 0, ((float)(x)), ((float)(y + 6)));
}

void ATCK_DrawRaceTime(int32_t x, int32_t y, int32_t value, int32_t mode) {
    int32_t divisors[7] = {10000, -1, 1000, 100, -2, 10, 1};
    int32_t index;
    for (index = 0; index < 7; ++index) {
        int32_t digit;
        if (divisors[index] < 0)
            digit = divisors[index];
        else {
            digit = 0;
            while (value >= divisors[index]) {
                ++digit;
                value -= divisors[index];
            }
        }
        g_atckSpriteParameters.halfScreenX = ((float)(x + index * 16));
        g_atckSpriteParameters.halfScreenY = ((float)(y));
        if (digit >= 0) {
            ATCK_DrawDigit(digit, mode, g_atckSpriteParameters.halfScreenX, g_atckSpriteParameters.halfScreenY, 1.0f);
        } else if (mode) {
            g_atckSpriteParameters.pvrSurfaceIndex = digit == -1 ? kAtckTimeSeparatorGlyph : kAtckTimeUnitGlyph;
            DrawIconSprite(&g_atckSpriteParameters, 0xff656565U);
        } else {
            ATCK_DrawSprite(digit == -1 ? 29 : 30, 16, 16, 0, 0, g_atckSpriteParameters.halfScreenX, g_atckSpriteParameters.halfScreenY);
        }
    }
}

void ATCK_DrawGauge() {
    const float *source = g_pGaugeValueSrc;
    uint32_t angle;
    float y;
    if (!source)
        return;
    angle = (uint16_t)(int32_t)(49152.0f + *source * (g_RaceDialMode == 1 ? 409.0f : 102.0f));
    y = 345.0f;
    if ((int8_t)GetVideoMode() == 'P')
        y = 355.0f;
    if (g_RaceDialMode == 1)
        ATCK_DrawSprite(8, 128, 128, 0, 0, -20.0f, y);
    else
        ATCK_DrawSprite(7, 128, 128, 0, 0, -20.0f, y);
    ATCK_DrawSprite(6, 100, 8, angle, 4, 2.0f, y + 108.0f);
}

void Script_atckUtils(ScenarioContext *context, void *rawParams) {
    switch (*((const uint32_t *)(rawParams))) {
    case 0:
        shenStartForkliftRaceMode();
        break;
    case 1:
        ATCK_SetRaceDialConfig(((const AtckRaceDialConfig *)(((const uint32_t *)(rawParams))[1])));
        break;
    case 2:
        FreeAtck();
        break;
    case 3:
        ATCK_SetFlag(((const uint32_t *)(rawParams))[1], ((const uint32_t *)(rawParams))[2]);
        break;
    case 4:
        ATCK_SetGaugeValueSource(((const float *)(((const uint32_t *)(rawParams))[1])));
        break;
    case 5:
        ATCK_SetRaceDialMode(((const uint32_t *)(rawParams))[1]);
        break;
    case 6:
        ATCK_SetRaceTimeSlot(((const uint32_t *)(rawParams))[1], ((const uint32_t *)(rawParams))[3], ((const float *)(rawParams))[2]);
        break;
    case 7:
        ATCK_SetBlinkEnabled(((const uint32_t *)(rawParams))[1] ? 1 : 0);
        break;
    case 8:
        ATCK_UpdateBestRaceTime(((const uint32_t *)(rawParams))[1], ((const uint32_t *)(rawParams))[2]);
        break;
    case 9:
        ATCK_StartRaceDial();
        break;
    }
}

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
const int32_t kAtckTimeDecimalUnits[] = {10000, 1000, 100, 10, 1};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
const int32_t kAtckTimeFrameUnits[] = {18000, 3000, 300, 30, 3};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
const int8_t kAtckBlinkGlyphLut[] = {0, 0, 6, 3, 5, 1, 7, 2, 4, 0, 8, 1, 6, 2, 0, 1, 7};
#endif

#include "shenmue_dc.h"
#include "s1/task/atck_retail_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/initialization_dc.h"

#include <mathf.h>
#include <stddef.h>

Task *g_pATCK = nullptr;
SHEN_ARRAY(int32_t, 5, g_LAPTIME_sprites) = SHEN_ZERO;
ScreenSpaceParams g_atckSpriteParameters = SHEN_ZERO;

void ATCK_DrawSprite(int32_t index, int32_t width, int32_t height, uint32_t angle, int32_t alignment, float x, float y) {
    uint8_t offset;
    const IconSpriteFrame *frame;
    OriginalStrip strip;
    float depth;
    if (!g_framePresentationPermission)
        return;
    offset = ((uint8_t)(((uint32_t)(index)) * 5U));
    frame = ((const IconSpriteFrame *)(((const SHEN_BYTE *)(kAtckSpriteFrames)) + offset));

    (&strip)->flags = 0;
    (&strip)->corner0 = 0xffffffffU;
    (&strip)->vertexCount = 0;
    (&strip)->normalizedX2 = 0.0f;
    (&strip)->normalizedY1 = 0.0f;
    (&strip)->normalizedX3 = 1.0f;
    (&strip)->normalizedY2 = 1.0f;
    (&strip)->normalizedY3 = 0.0f;
    (&strip)->normalizedY1 = ((float)(frame->u0)) * 0.125f;
    (&strip)->normalizedX2 = ((float)(frame->v0)) * 0.125f;
    (&strip)->normalizedY2 = ((float)(frame->u1)) * 0.125f;
    (&strip)->normalizedX3 = ((float)(frame->v1)) * 0.125f;
    (&strip)->flags |= 0x400U;
    UILayout_BuildQuad(&strip, alignment, ((int32_t)(x)), ((int32_t)(y)), width, height, 1.0f, 1.0f, angle);
    depth = 2.0f;
    if (index == 6)
        depth += 1.0f;
    SetRenderFlags_UnmapAndDraw_0(&strip, g_LAPTIME_sprites[frame->bank], depth);
}

void ATCK_DrawDigit(int32_t digit, int32_t mode, float x, float y, float scale) {
    uint32_t index;
    uint8_t offset;
    const IconSpriteFrame *frame;
    OriginalStrip strip;
    if (!g_framePresentationPermission)
        return;
    index = ((uint32_t)(mode)) * 10U + ((uint32_t)(digit)) + 9U;
    offset = ((uint8_t)(index * 5U));
    frame = ((const IconSpriteFrame *)(((const SHEN_BYTE *)(kAtckSpriteFrames)) + offset));

    (&strip)->flags = 0;
    (&strip)->corner0 = 0xffffffffU;
    (&strip)->vertexCount = 0;
    (&strip)->normalizedX2 = 0.0f;
    (&strip)->normalizedY1 = 0.0f;
    (&strip)->normalizedX3 = 1.0f;
    (&strip)->normalizedY2 = 1.0f;
    (&strip)->normalizedY3 = 0.0f;
    (&strip)->normalizedY1 = ((float)(frame->u0)) * 0.125f;
    (&strip)->normalizedX2 = ((float)(frame->v0)) * 0.125f;
    (&strip)->normalizedY2 = ((float)(frame->u1)) * 0.125f;
    (&strip)->normalizedX3 = ((float)(frame->v1)) * 0.125f;
    (&strip)->flags |= 0x400U;
    UILayout_BuildQuad(&strip, 0, ((int32_t)(x)), ((int32_t)(y)), 16, 16, scale, scale, 0);
    SetRenderFlags_UnmapAndDraw_0(&strip, g_LAPTIME_sprites[frame->bank], 2.0f);
}

void ATCK_DrawTimeLimit(int32_t seconds, float x, float y) {
    int32_t divisors[6] = {1000, 100, -1, 10, 1, -2};
    int32_t minutes;
    int32_t value;
    int32_t i;
    x = 222.0f;
    y = 68.0f;
    if (!g_pATCK)
        return;
    minutes = seconds / 60;
    seconds -= minutes * 60;
    value = minutes * 100 + seconds;
    ATCK_DrawSprite(5, 128, 32, 0, 9, x, y);
    for (i = 0; i < 6; ++i) {
        ScreenSpaceParams params;
        int32_t digit;
        if (divisors[i] >= 0) {
            digit = value / divisors[i];
            value -= digit * divisors[i];
        } else
            digit = divisors[i];
        params = g_atckSpriteParameters;
        params.positionScaleX = 1.5f;
        params.positionScaleY = 1.5f;
        params.halfScreenX = SHEN_FMA(16.0f, params.positionScaleX * ((float)(i)), x) + 64.0f;
        params.halfScreenY = 44.0f;
        if (digit >= 0) {
            ATCK_DrawDigit(digit, 1, params.halfScreenX, params.halfScreenY, 1.5f);
            continue;
        }
        params.pvrSurfaceIndex = digit == -1 ? kAtckTimeSeparatorGlyph : kAtckTimeUnitGlyph;
        DrawIconSprite(&params, 0xff656565U);
    }
}

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_S1)
const IconSpriteFrame kAtckSpriteFrames[] = {{0, 5, 6, 6, 8}, {0, 0, 4, 4, 6}, {0, 4, 5, 8, 6}, {0, 4, 4, 8, 5}, {0, 0, 2, 8, 4},
    {0, 0, 0, 8, 2}, {0, 6, 7, 7, 8}, {3, 0, 0, 8, 8}, {4, 0, 0, 8, 8}, {1, 0, 6, 2, 8}, {1, 2, 6, 4, 8}, {1, 4, 6, 6, 8}, {1, 6, 6, 8, 8}, {1, 0, 4, 2, 6},
    {1, 2, 4, 4, 6}, {1, 4, 4, 6, 6}, {1, 6, 4, 8, 6}, {1, 0, 2, 2, 4}, {1, 2, 2, 4, 4}, {2, 0, 6, 2, 8}, {2, 2, 6, 4, 8}, {2, 4, 6, 6, 8}, {2, 0, 4, 2, 6},
    {2, 2, 4, 4, 6}, {2, 4, 4, 6, 6}, {2, 0, 2, 2, 4}, {2, 2, 2, 4, 4}, {2, 4, 2, 6, 4}, {2, 0, 0, 2, 2}, {1, 4, 2, 6, 4}, {1, 6, 2, 8, 4}, {1, 0, 0, 8, 2}};
#endif

