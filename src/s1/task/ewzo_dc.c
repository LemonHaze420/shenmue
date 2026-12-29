#include "shenmue_dc.h"
#include "s1/task/ewzo_dc.h"
#include "s1/font_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/ctrl_dc.h"
#include "s1/task/moves_state_retail_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/task/wind_dc.h"
#include "s1/texture_loader_dc.h"
#include "s1/ui_state_retail_dc.h"
#include <stdio.h>

SHEN_INLINE SHEN_CONSTEXPR const char *kMovePopupTrainingNames[4] = {"train moves equally", "Hand move", "Leg move", "Throw move"};
SHEN_INLINE SHEN_CONSTEXPR const char *kMovePopupHandNames[19] = {"Tiger Knuckle", "Elbow Slam", "Twist Knuckle", "Elbow Assault", "Upper Knuckle",
    "Sleeve Strike", "Rain Thrust", "Big Wheel", "TwinHandWaves", "Backfist Willow", "AvalancheLance", "KatanaMistSlash", "Mistral Flash", "Pit Blow",
    "Double Blow", "Swallow Flip", "Rising Flash", "Twin Blades", "Stab Armor"};
SHEN_INLINE SHEN_CONSTEXPR const char *kMovePopupLegNames[18] = {"Crescent Kick", "Trample Kick", "SideReaperKick", "AgainstCascade", "Surplice Slash",
    "Thunder Kick", "HoldAgainstLeg", "Brutal Tiger", "Dark Moon", "Cyclone Kick", "Windmill", "Swallow Dive", "Tornado Kick", "Nothing Skill", "Crawl Cyclone",
    "Mud Spider", "TwinSwallowLeap", "Shadow Reaper"};
SHEN_INLINE SHEN_CONSTEXPR const char *kMovePopupThrowNames[14] = {"Overthrow", "Sweep Throw", "Vortex Throw", "Mist Reaper", "Demon Drop", "Shoulder Buster",
    "Tengu Drop", "DarksideHazuki", "BackTwistDrop", "Shadow Step", "Arm Break Fire", "Tiger Storm", "Shadow Blade", "Cross Charge"};

void EnqueueEWZO(uint8_t mode, uint16_t animationSetId, uint16_t moveId) {
    char text[20];
    const char *name;
    int32_t popupMode;
    if (mode & 0x80U) {
        animationSetId = g_wzogPendingPopupAnimationSet;
        moveId = g_wzogPendingPopupMoveId;
        g_wzogPendingPopupAnimationSet = 0;
        g_wzogPendingPopupMoveId = 0;
        mode &= 0x7fU;
    }
    popupMode = mode;
    if (!(popupMode & 1U)) {
        if (g_wzogPopupTask || (int16_t)animationSetId == 0)
            return;
        g_wzogPopupTask = HLib_EnqueueTaskWithoutParameter(EWZO_Callback, 15, 0);
        LoadFont("WAZA.FON");
        g_wzogPopupSurfaces[0] =
            ((int16_t)(WIND_CreateCenteredTextSurface(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->windTask, kMovePopupTrainingNames[animationSetId], 256, 0xffffU, ((int16_t)(0xb000U)), 0)));
        if ((int16_t)animationSetId == 3)
            name = kMovePopupThrowNames[moveId];
        else if ((int16_t)animationSetId == 2)
            name = kMovePopupLegNames[moveId];
        else
            name = kMovePopupHandNames[moveId];
        sprintf(text, "%s", name);
        g_wzogPopupSurfaces[1] = ((int16_t)(WIND_CreateCenteredTextSurface(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->windTask, text, 256, 0xffffU, ((int16_t)(0xb000U)), 0)));
        g_wzogPopupSavedSicnState = ((uint16_t)(UI_SICNQuery(0)));
        g_wzogPopupSurfaces[2] = ((int16_t)(WIND_CreateCenteredTextSurface(
            ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->windTask, popupMode == 2 ? "has been learned." : "has been mastered.", 256, 0xffffU, ((int16_t)(0xb000U)), 0)));
        LoadFont("DC_KANJI.FON");
        if (popupMode == 2) {
            shenExecuteAICACommand(0xaab, 0, 0);
            g_wzogPopupSoundFrames = -1;
        } else {
            shenExecuteAICACommand(0x208ab, 0, 0);
            g_wzogPopupSoundFrames = 18;
        }
    } else {
        if (g_wzogPopupTask) {
            size_t index;
            for (index = 0; index < sizeof(g_wzogPopupSurfaces) / sizeof(g_wzogPopupSurfaces[0]); ++index) {
                if (g_wzogPopupSurfaces[index] != -1)
                    ReleaseSpriteTexture(g_wzogPopupSurfaces[index]);
            }
            HLib_DestroyTask(g_wzogPopupTask);
            g_wzogPopupTask = nullptr;
            SICN_SetUiStateBits(g_wzogPopupSavedSicnState, 1);
        }
    }
}

void EWZO_Callback(TaskData *unused) {
    ScreenSpaceParams *sprite;
    if (g_wzogPopupSoundFrames >= 0) {
        if (--g_wzogPopupSoundFrames == 13)
            shenExecuteAICACommand(0x208ab, 0, 0);
        if (g_wzogPopupSoundFrames < 0)
            shenExecuteAICACommand(0x208ab, 0, 0);
    }
    DrawMiddleOfScreenStretchedAdjusted(0x7f002d15U, 0.0f);
    sprite = &(g_wzogPopupTextSprite);
    sprite->scaledWidth = 256;
    sprite->scaledHeight = 32;
    sprite->positionScaleX = 1.0f;
    sprite->positionScaleY = 1.0f;
    sprite->pvrSurfaceIndex = g_wzogPopupSurfaces[0];
    sprite->halfScreenY = 184.0f;
    sprite->halfScreenX = 320.0f;
    if (sprite->pvrSurfaceIndex != -1)
        DrawScreenSpaceSprite(&g_wzogPopupTextSprite);
    sprite->pvrSurfaceIndex = g_wzogPopupSurfaces[1];
    sprite->halfScreenX = 320.0f;
    sprite->halfScreenY = 224.0f;
    if (sprite->pvrSurfaceIndex != -1)
        DrawScreenSpaceSprite(&g_wzogPopupTextSprite);
    sprite->pvrSurfaceIndex = g_wzogPopupSurfaces[2];
    sprite->halfScreenX = 320.0f;
    sprite->halfScreenY = 264.0f;
    if (sprite->pvrSurfaceIndex != -1)
        DrawScreenSpaceSprite(&g_wzogPopupTextSprite);
}
#else
#include "s1/initialization.h"
#include "s1/boot_dc.h"
#include "s1/d3t/d3t_texture.h"
#include "s1/file_loader_dc.h"
#include "s1/frame_pipeline.h"
#include "s1/subtitles_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/steam.h"
#include "s1/texture_cache.h"
#include "s1/ui_runtime.h"

#include <algorithm>
#include <array>
#include <bit>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <limits>

namespace shenmue::s1 {

Task *g_pMovePopupTask = nullptr;
uint8_t g_pendingMovePopupAnimSetId = 0;
uint16_t g_pendingMovePopupMoveId = 0;
std::array<int16_t, 3> g_movePopupSurfaceIds{-1, -1, -1};
std::array<char, 256> g_movePopupTrainingText{};
std::array<char, 256> g_movePopupMoveNameText{};
std::array<char, 256> g_movePopupResultText{};
extern void *g_pFont;
extern int32_t g_busy_reset;
int32_t shenExecuteAICACommand(uint32_t command, uint32_t bank, int32_t volume);

namespace {

constexpr int32_t makeToken(char a, char b, char c, char d) noexcept {
    return ((int32_t)(((uint8_t)(a)))) | (((int32_t)(((uint8_t)(b)))) << 8) |
        (((int32_t)(((uint8_t)(c)))) << 16) | (((int32_t)(((uint8_t)(d)))) << 24);
}

template <size_t Size> constexpr SubtitleStringId makeStringId(const char (&text)[Size]) noexcept {
    SubtitleStringId result= {0};
    { size_t index = 0;
for (; index + 1 < Size && index < sizeof(SubtitleStringId); ++index) {
        const uint32_t value = ((uint32_t)(((uint8_t)(text[index])))) << ((uint32_t)((index & 3U) * 8U));
        if (index < 4) {
            result.word0 |= value;
        } else if (index < 8) {
            result.word1 |= value;
        } else {
            result.word2 |= value;
        }
    }
}
    return result;
}

constexpr int16_t kInvalidSurface = -1;
constexpr int32_t kEwzoSurfaceWidth = 256;
constexpr int32_t kEwzoSurfaceHeight = 16;
constexpr std::array<int32_t, 3> kEwzoTextureIds{makeToken('E', 'W', 'Z', '0'), makeToken('E', 'W', 'Z', '1'), makeToken('E', 'W', 'Z', '2')};
constexpr int32_t kEwzoTextureBank = makeToken('W', 'A', 'Z', 'A');

constexpr std::array<SubtitleStringId, 3> kTrainingHeadingIds{{
    makeStringId("UIWAZAHAN1"), // @text EN: "Hand move" | JA: "手技"
    makeStringId("UIWAZALEG1"), // @text EN: "Leg move" | JA: "足技"
    makeStringId("UIWAZATHR1"), // @text EN: "Throw move" | JA: "投技"
}};

// Native EnqueueEWZO reads a move name through the second field of the set's {name, string id, move} rows. The hand rows follow the
// throw rows in memory, which is why kThrowMoveIds runs on into them.
constexpr std::array<SubtitleStringId, 19> kHandMoveIds{{
    makeStringId("UIMOVETGKN"), // @text EN: "Tiger Knuckle" | JA: "虎菱"
    makeStringId("UIMOVEELSL"), // @text EN: "Elbow Slam" | JA: "小車打ち"
    makeStringId("UIMOVETWKN"), // @text EN: "Twist Knuckle" | JA: "捻り菱"
    makeStringId("UIMOVEELAS"), // @text EN: "Elbow Assault" | JA: "裡門頂肘"
    makeStringId("UIMOVEUPKN"), // @text EN: "Upper Knuckle" | JA: "昇り菱"
    makeStringId("UIMOVESLST"), // @text EN: "Sleeve Strike" | JA: "袖突き"
    makeStringId("UIMOVERATH"), // @text EN: "Rain Thrust" | JA: "村雨突き"
    makeStringId("UIMOVEBIWH"), // @text EN: "Big Wheel" | JA: "大車"
    makeStringId("UIMOVETWHA"), // @text EN: "Twin Hand Waves" | JA: "双手波"
    makeStringId("UIMOVEBAWI"), // @text EN: "Backfist Willow" | JA: "裏柳"
    makeStringId("UIMOVEAVLA"), // @text EN: "Avalanche Lance" | JA: "崩山槍"
    makeStringId("UIMOVEKAMI"), // @text EN: "Katana Mist Slash" | JA: "太刀霞"
    makeStringId("UIMOVEMIFL"), // @text EN: "Mistral Flash" | JA: "薙風"
    makeStringId("UIMOVEPITB"), // @text EN: "Pit Blow" | JA: "水月突き"
    makeStringId("UIMOVEDBLB"), // @text EN: "Double Blow" | JA: "重ね当て"
    makeStringId("UIMOVESWAL"), // @text EN: "Swallow Flip" | JA: "燕旋擺柳"
    makeStringId("UIMOVERISF"), // @text EN: "Rising Flash" | JA: "裂晃閃"
    makeStringId("UIMOVETWIB"), // @text EN: "Twin Blades" | JA: "双刃"
    makeStringId("UIMOVESTBA"), // @text EN: "Stab Armor" | JA: "鎧通"
}};

constexpr std::array<SubtitleStringId, 18> kLegMoveIds{{
    makeStringId("UIMOVECRKI"), // @text EN: "Crescent Kick" | JA: "三日月蹴り"
    makeStringId("UIMOVETRKI"), // @text EN: "Trample Kick" | JA: "踏み蹴り"
    makeStringId("UIMOVESIRE"), // @text EN: "Side Reaper Kick" | JA: "払い薙"
    makeStringId("UIMOVEAGCA"), // @text EN: "Against Cascade" | JA: "瀧昇り"
    makeStringId("UIMOVESUSL"), // @text EN: "Surplice Slash" | JA: "袈裟斬り"
    makeStringId("UIMOVETHKI"), // @text EN: "Thunder Kick" | JA: "雷蹴り"
    makeStringId("UIMOVEHOAG"), // @text EN: "Hold Against Leg" | JA: "出足止め"
    makeStringId("UIMOVEBRTI"), // @text EN: "Brutal Tiger" | JA: "虎乱"
    makeStringId("UIMOVEDAMO"), // @text EN: "Dark Moon" | JA: "新月"
    makeStringId("UIMOVECYKI"), // @text EN: "Cyclone Kick" | JA: "疾風"
    makeStringId("UIMOVEWIND"), // @text EN: "Windmill" | JA: "風車"
    makeStringId("UIMOVESWDI"), // @text EN: "Swallow Dive" | JA: "燕旋降脚"
    makeStringId("UIMOVETOKI"), // @text EN: "Tornado Kick" | JA: "竜巻キック"
    makeStringId("UIMOVENOSK"), // @text EN: "Nothing Skill" | JA: "未修得"
    makeStringId("UIMOVECRCY"), // @text EN: "Crawl Cyclone" | JA: "旋風"
    makeStringId("UIMOVEMUDS"), // @text EN: "Mud Spider" | JA: "土蜘蛛"
    makeStringId("UIMOVETWSW"), // @text EN: "Twin Swallow Leap" | JA: "飛燕連刈"
    makeStringId("UIMOVESHRE"), // @text EN: "Shadow Reaper" | JA: "影狩り"
}};

constexpr std::array<SubtitleStringId, 33> kThrowMoveIds{{
    makeStringId("UIMOVEOVER"), // @text EN: "Overthrow" | JA: "背負い投げ"
    makeStringId("UIMOVESWTH"), // @text EN: "Sweep Throw" | JA: "払い腰"
    makeStringId("UIMOVEVOTH"), // @text EN: "Vortex Throw" | JA: "巴投げ"
    makeStringId("UIMOVEMIRE"), // @text EN: "Mist Reaper" | JA: "霞刈り"
    makeStringId("UIMOVEDEDR"), // @text EN: "Demon Drop" | JA: "羅刹落とし"
    makeStringId("UIMOVESHBU"), // @text EN: "Shoulder Buster" | JA: "巻き固め"
    makeStringId("UIMOVETEDR"), // @text EN: "Tengu Drop" | JA: "天狗勝"
    makeStringId("UIMOVEDAHA"), // @text EN: "Darkside Hazuki" | JA: "裏芭月"
    makeStringId("UIMOVEBATW"), // @text EN: "Back Twist Drop" | JA: "裏落とし"
    makeStringId("UIMOVESHTE"), // @text EN: "Shadow Step" | JA: "影身"
    makeStringId("UIMOVEARBR"), // @text EN: "Arm Break Fire" | JA: "朧無双"
    makeStringId("UIMOVETIST"), // @text EN: "Tiger Storm" | JA: "虎身崩し"
    makeStringId("UIMOVESHBL"), // @text EN: "Shadow Blade" | JA: "影刀"
    makeStringId("UIMOVECRCH"), // @text EN: "Cross Charge" | JA: "残月"
    makeStringId("UIMOVETGKN"), // @text EN: "Tiger Knuckle" | JA: "虎菱"
    makeStringId("UIMOVEELSL"), // @text EN: "Elbow Slam" | JA: "小車打ち"
    makeStringId("UIMOVETWKN"), // @text EN: "Twist Knuckle" | JA: "捻り菱"
    makeStringId("UIMOVEELAS"), // @text EN: "Elbow Assault" | JA: "裡門頂肘"
    makeStringId("UIMOVEUPKN"), // @text EN: "Upper Knuckle" | JA: "昇り菱"
    makeStringId("UIMOVESLST"), // @text EN: "Sleeve Strike" | JA: "袖突き"
    makeStringId("UIMOVERATH"), // @text EN: "Rain Thrust" | JA: "村雨突き"
    makeStringId("UIMOVEBIWH"), // @text EN: "Big Wheel" | JA: "大車"
    makeStringId("UIMOVETWHA"), // @text EN: "Twin Hand Waves" | JA: "双手波"
    makeStringId("UIMOVEBAWI"), // @text EN: "Backfist Willow" | JA: "裏柳"
    makeStringId("UIMOVEAVLA"), // @text EN: "Avalanche Lance" | JA: "崩山槍"
    makeStringId("UIMOVEKAMI"), // @text EN: "Katana Mist Slash" | JA: "太刀霞"
    makeStringId("UIMOVEMIFL"), // @text EN: "Mistral Flash" | JA: "薙風"
    makeStringId("UIMOVEPITB"), // @text EN: "Pit Blow" | JA: "水月突き"
    makeStringId("UIMOVEDBLB"), // @text EN: "Double Blow" | JA: "重ね当て"
    makeStringId("UIMOVESWAL"), // @text EN: "Swallow Flip" | JA: "燕旋擺柳"
    makeStringId("UIMOVERISF"), // @text EN: "Rising Flash" | JA: "裂晃閃"
    makeStringId("UIMOVETWIB"), // @text EN: "Twin Blades" | JA: "双刃"
    makeStringId("UIMOVESTBA"), // @text EN: "Stab Armor" | JA: "鎧通"
}};

constexpr SubtitleStringId kMoveLearnedId = makeStringId("UIWAZALEAR"); // @text EN: "has been learned." | JA: "を修得しました。"
constexpr SubtitleStringId kMoveMasteredId = makeStringId("UIWAZAMAST"); // @text EN: "has been mastered." | JA: "を修得しました。"

constexpr std::array<uint8_t, 8> kGlyphBitMasks{1, 2, 4, 8, 16, 32, 64, 128};
constexpr std::array<uint8_t, 91> kGlyphStamp{0, 1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1, 0, 1, 2, 2, 4, 4, 4, 4, 4, 4, 4, 2, 2, 1, 1, 2, 4, 8, 8, 16, 16, 16, 8,
    8, 4, 2, 1, 1, 2, 4, 8, 16, 32, 128, 64, 16, 8, 4, 2, 1, 1, 2, 4, 8, 8, 16, 16, 64, 64, 8, 4, 2, 1, 1, 2, 2, 4, 4, 4, 4, 4, 4, 4, 2, 2, 1, 0, 1, 2, 2, 2, 2,
    2, 2, 2, 4, 2, 1, 0};

struct FontStorage {
    const uint8_t *kana;
    const uint8_t *kanji;
    const uint8_t *ryou;
};

int8_t g_movePopupSfxTimer = -1;
uint8_t g_movePopupMode = 0;
uint8_t g_movePopupAnimSetId = 0;
uint16_t g_movePopupMoveId = 0;
uint16_t g_movePopupSavedSicnState = 0;
EwzoUiHandler g_ewzoUiHandler = nullptr;

const uint8_t *glyphSource(const FontStorage &font, uint16_t glyphCode, bool usePrimaryKanji) {
    if ((glyphCode & 0x8080U) == 0x8080U || (glyphCode & 0xff00U) == 0x0100U) {
        return font.kana ? font.kana + 30U * ((uint8_t)(glyphCode)) : nullptr;
    }

    const int32_t glyphIndex = 94 * ((uint8_t)(glyphCode >> 8)) + ((uint8_t)(glyphCode)) - 3135;
    const uint8_t *const base = usePrimaryKanji || !font.ryou ? font.kanji : font.ryou;
    return base ? base + 45 * glyphIndex : nullptr;
}

uint32_t expandPaletteColour(uint16_t colour) {
    uint32_t expanded = colour >> 12;
    expanded = (expanded << 8) + ((colour >> 8) & 0x0fU);
    expanded = (expanded << 8) + ((colour >> 4) & 0x0fU);
    expanded = (expanded << 8) + (colour & 0x0fU);
    return expanded * 17U;
}

const SubtitleStringId *trainingHeadingId(uint16_t animationSetId) {
    if (animationSetId == 0 || animationSetId > kTrainingHeadingIds.size()) {
        return nullptr;
    }
    return &kTrainingHeadingIds[animationSetId - 1];
}

const SubtitleStringId *trainingMoveId(uint16_t animationSetId, uint16_t moveId) {
    switch (animationSetId) {
    case 1:
        return moveId < kHandMoveIds.size() ? &kHandMoveIds[moveId] : nullptr;
    case 2:
        return moveId < kLegMoveIds.size() ? &kLegMoveIds[moveId] : nullptr;
    case 3:
        return moveId < kThrowMoveIds.size() ? &kThrowMoveIds[moveId] : nullptr;
    default:
        return nullptr;
    }
}

const char *localizedText(const SubtitleStringId *id) {
    return id ? ReadStringFromStringTableById(*id) : "";
}

template <size_t Capacity> void copySecure(std::array<char, Capacity> &destination, const char *source) {
    destination.fill(0);
    if (!source)
        return;
    const size_t length = strlen(source);
    if (length >= Capacity)
        return;
    memcpy(destination.data(), source, length + 1);
}

void rasterizeEwzoSentinel(const FontStorage &font, uint32_t *pixels) {
    constexpr uint16_t kGlyphCode = 0x012e;
    constexpr std::array<uint16_t, 4> kPalette{0, 0xffff, 0xb000, 0xb000};
    const uint8_t *const source = glyphSource(font, kGlyphCode, true);
    if (!source)
        return;

    std::array<uint8_t, 25 * 16> coverage{};
    { int32_t sourcePixel = 0;
for (; sourcePixel < 240; ++sourcePixel) {
        if ((source[sourcePixel >> 3] & kGlyphBitMasks[sourcePixel & 7]) == 0) {
            continue;
        }
        const int32_t x = sourcePixel & 0x0f;
        const int32_t y = sourcePixel >> 4;
        coverage[25 * y + x] |= 2;
        coverage[25 * y + x + 1] |= 1;
        coverage[25 * (y + 1) + x] |= 1;
        coverage[25 * (y + 1) + x + 1] |= 1;
    }
}

    constexpr int32_t startX = (kEwzoSurfaceWidth - 12) / 2;
    { int32_t sourceY = 0;
for (; sourceY < kEwzoSurfaceHeight; ++sourceY) {
        uint32_t *const destination = pixels + (kEwzoSurfaceHeight - sourceY - 1) * kEwzoSurfaceWidth + startX;
        const uint8_t *const sourceRow = coverage.data() + 25 * sourceY;
        { int32_t x = 0;
for (; x < 13; ++x) {
            destination[x] = expandPaletteColour(kPalette[sourceRow[x]]);
        }
}
    }
}
}

int16_t allocateEwzoTextSurface(const FontStorage &font, const char *text, size_t slot) {
    if (slot >= g_movePopupSurfaceIds.size())
        return kInvalidSurface;

    // PC v1.07 binds authored text through the three UI label buffers.
    // Its AllocatePVRSurface still receives that text, but rasterizes the
    // fixed "." sentinel into the owned 256x16 surface.
    static_cast<void>(text);
    constexpr size_t kPixelBytes = kEwzoSurfaceWidth * kEwzoSurfaceHeight * sizeof(uint32_t);
    auto *const pixels = ((uint32_t *)(HLib_AllocHeapMemBlock(kPixelBytes, makeToken('E', 'W', 'Z', 'P'))));
    if (!pixels)
        return kInvalidSurface;
    memset(pixels, 0, kPixelBytes);
    rasterizeEwzoSentinel(font, pixels);

    int16_t surface = kInvalidSurface;
    if (g_pFirstTaskData) {
        const intptr_t arenaOffset = ((intptr_t)(pixels)) - ((intptr_t)(g_pFirstTaskData)) - 0x40;
        if (arenaOffset >= std::numeric_limits<int32_t>::min() && arenaOffset <= std::numeric_limits<int32_t>::max() && arenaOffset != 0) {
            const int32_t allocated = PVR_FindOrAllocateSurface(kEwzoTextureIds[slot], kEwzoTextureBank);
            if (allocated >= 0) {
                const TextureUploadDescription upload{((int16_t)(kEwzoSurfaceWidth)), ((int16_t)(kEwzoSurfaceHeight)), 0x8089,
                    ((int32_t)(arenaOffset))};
                if (d3t_UploadTexture2DToGPU(allocated, &upload, pixels) >= 0) {
                    surface = ((int16_t)(allocated));
                } else {
                    PVR_FreeAllocatedSurfaceByIndex(allocated);
                }
            }
        }
    }
    HLib_FreeTaskDataDefault(((TaskData *)(pixels)));
    return surface;
}

void authorEwzoTextResources(uint8_t mode, uint16_t animationSetId, uint16_t moveId) {
    auto *const font = ((FontStorage *)(g_pFont));
    if (!font)
        return;

    LoadFont("WAZA.FON");

    const SubtitleStringId *const heading = trainingHeadingId(animationSetId);
    const char *text = localizedText(heading);
    g_movePopupSurfaceIds[0] = allocateEwzoTextSurface(*font, text, 0);
    copySecure(g_movePopupTrainingText, localizedText(heading));

    const SubtitleStringId *const move = trainingMoveId(animationSetId, moveId);
    std::array<char, 32> formattedMove{};
    copySecure(formattedMove, localizedText(move));
    g_movePopupSurfaceIds[1] = allocateEwzoTextSurface(*font, formattedMove.data(), 1);
    copySecure(g_movePopupMoveNameText, localizedText(move));

    const SubtitleStringId *const result = mode == 2 ? &kMoveLearnedId : &kMoveMasteredId;
    text = localizedText(result);
    g_movePopupSurfaceIds[2] = allocateEwzoTextSurface(*font, text, 2);
    copySecure(g_movePopupResultText, localizedText(result));

    LoadFont("DC_KANJI.FON");
}

void releaseEwzoTextResources() {
    for (int16_t surface : g_movePopupSurfaceIds) {
        if (surface != kInvalidSurface) {
            PVR_FreeAllocatedSurfaceByIndex(surface);
        }
    }
}

bool destroyUiElement(size_t index) {
    UIBaseRuntime &element = g_uiElements[index];
    if (!element.isVisible)
        return true;
    if (element.destroy && element.destroy() != 1 && g_busy_reset != 1) {
        return false;
    }
    element.isVisible = 0;
    return true;
}

EwzoUiBinding currentBinding() {
    return EwzoUiBinding{g_movePopupMode, g_movePopupAnimSetId, g_movePopupMoveId, &g_movePopupSurfaceIds, &g_movePopupTrainingText, &g_movePopupMoveNameText,
        &g_movePopupResultText};
}

void clearPopupState() {
    g_movePopupMode = 0;
    g_movePopupAnimSetId = 0;
    g_movePopupMoveId = 0;
    g_movePopupSfxTimer = -1;
}
std::array<EwzoUiEvent, 8> g_ewzoValidationEvents{};
std::array<EwzoUiBinding, 8> g_ewzoValidationBindings{};
size_t g_ewzoValidationEventCount = 0;
int32_t EWZO_ValidationUiHandler(EwzoUiEvent event, const EwzoUiBinding &binding) {
    if (g_ewzoValidationEventCount < g_ewzoValidationEvents.size()) {
        g_ewzoValidationEvents[g_ewzoValidationEventCount] = event;
        g_ewzoValidationBindings[g_ewzoValidationEventCount] = binding;
        ++g_ewzoValidationEventCount;
    }
    return 1;
}

} // namespace

void EWZO_SetUiHandler(EwzoUiHandler handler) {
    g_ewzoUiHandler = handler;
}

EwzoUiBinding EWZO_GetUiBinding() {
    return currentBinding();
}
bool EWZO_ValidateLifecycle() {
    EWZO_Destroy();
    EwzoUiHandler const previousHandler = g_ewzoUiHandler;
    g_ewzoUiHandler = EWZO_ValidationUiHandler;
    g_ewzoValidationEvents = {0};
    g_ewzoValidationBindings = {0};
    g_ewzoValidationEventCount = 0;

    g_pendingMovePopupAnimSetId = 2;
    g_pendingMovePopupMoveId = 3;
    EnqueueEWZO(0x82U, 0, 0);
    Task *const learnedTask = g_pMovePopupTask;
    bool valid = learnedTask && learnedTask->taskIndex == 15 && learnedTask->r8b == 0 && !learnedTask->task_data_ptr &&
        learnedTask->mainTaskCallbackFnPtr == EWZO_Callback && learnedTask->taskToken == makeToken('E', 'W', 'Z', 'O') && g_pendingMovePopupAnimSetId == 0 &&
        g_pendingMovePopupMoveId == 0 && g_movePopupSfxTimer == -1 && g_ewzoValidationEventCount == 2 && g_ewzoValidationEvents[0] == Activate &&
        g_ewzoValidationEvents[1] == BindLabels && g_ewzoValidationBindings[0].mode == 2 && g_ewzoValidationBindings[0].animationSetId == 2 &&
        g_ewzoValidationBindings[0].moveId == 3;

    EnqueueEWZO(0, 1, 0);
    valid = valid && g_pMovePopupTask == learnedTask && g_ewzoValidationEventCount == 2;
    const auto learnedSurfaceIds = g_movePopupSurfaceIds;
    EnqueueEWZO(1, 0, 0);
    valid = valid && !g_pMovePopupTask && !learnedTask->mainTaskCallbackFnPtr && !learnedTask->task_data_ptr && g_ewzoValidationEventCount == 3 &&
        g_ewzoValidationEvents[2] == Close && g_movePopupSurfaceIds == learnedSurfaceIds;

    EnqueueEWZO(0, 3, 0);
    Task *const masteredTask = g_pMovePopupTask;
    valid = valid && masteredTask && g_movePopupSfxTimer == 18 && g_ewzoValidationEventCount == 5 && g_ewzoValidationBindings[3].mode == 0 &&
        g_ewzoValidationBindings[3].animationSetId == 3;
    { int32_t frame = 0;
for (; frame < 19; ++frame)
        EWZO_Callback(nullptr);
}
    valid = valid && g_movePopupSfxTimer == -1;

    EWZO_Destroy();
    valid = valid && !g_pMovePopupTask && !masteredTask->mainTaskCallbackFnPtr && !masteredTask->task_data_ptr && g_ewzoValidationEventCount == 6 &&
        g_ewzoValidationEvents[5] == Close && EWZO_GetUiBinding().mode == 0 && EWZO_GetUiBinding().animationSetId == 0 &&
        EWZO_GetUiBinding().moveId == 0;
    g_ewzoUiHandler = previousHandler;
    return valid;
}

void EnqueueEWZO(uint8_t mode, uint16_t animationSetId, uint16_t moveId) {
    if ((mode & 0x80U) != 0) {
        animationSetId = g_pendingMovePopupAnimSetId;
        moveId = g_pendingMovePopupMoveId;
        g_pendingMovePopupAnimSetId = 0;
        g_pendingMovePopupMoveId = 0;
        mode &= 0x7fU;
    }

    if ((mode & 1U) != 0) {
        if (!g_pMovePopupTask)
            return;

        releaseEwzoTextResources();
        const EwzoUiBinding binding = currentBinding();
        if (g_ewzoUiHandler) {
            g_ewzoUiHandler(Close, binding);
        }
        if (g_currUIState == -1 || g_currUIState == kEwzoUiElementIndex) {
            static_cast<void>(destroyUiElement(kEwzoUiElementIndex));
        }
        HLib_DestroyTask(g_pMovePopupTask);
        g_pMovePopupTask = nullptr;
        UI_SICNSetState(g_movePopupSavedSicnState, UISicnPausePolicy::KeepOnPause);
        return;
    }

    SteamStatDefinition &stat = g_steamTemporaryStats[Stat_Moves_Learned];
    if (stat.type == SS_Set)
        stat.value = 1;
    else if (stat.type == SS_Add)
        stat.value = std::bit_cast<int32_t>(((uint32_t)(stat.value)) + 1U);
    UpdateSteamStat(Stat_Moves_Learned);
    UpdateSteamAchievement(Stat_Moves_Learned);
    if (g_pMovePopupTask || animationSetId == 0)
        return;

    d3t::ActivateElementByIdx(kEwzoUiElementIndex);
    g_movePopupMode = mode;
    g_movePopupAnimSetId = ((uint8_t)(animationSetId));
    g_movePopupMoveId = moveId;
    g_movePopupSavedSicnState = UI_GetPresentationSnapshot().sicnState;
    if (g_ewzoUiHandler) {
        g_ewzoUiHandler(Activate, currentBinding());
    }

    g_pMovePopupTask = HLib_EnqueueTaskWithoutParameter(EWZO_Callback, 15, 0);
    authorEwzoTextResources(mode, animationSetId, moveId);
    if (g_ewzoUiHandler) {
        g_ewzoUiHandler(BindLabels, currentBinding());
    }

    if (mode == 2) {
        shenExecuteAICACommand(0x0aabU, 0, 0);
        g_movePopupSfxTimer = -1;
    } else {
        shenExecuteAICACommand(0x208abU, 0, 0);
        g_movePopupSfxTimer = 18;
    }
}

void EWZO_Callback(TaskData *) {
    if (g_movePopupSfxTimer < 0)
        return;

    --g_movePopupSfxTimer;
    if (g_movePopupSfxTimer == 13) {
        shenExecuteAICACommand(0x208abU, 0, 0);
    }
    if (g_movePopupSfxTimer < 0) {
        shenExecuteAICACommand(0x208abU, 0, 0);
    }
}

void EWZO_Destroy() {
    releaseEwzoTextResources();
    if (g_ewzoUiHandler) {
        g_ewzoUiHandler(Close, currentBinding());
    }
    if (g_currUIState == -1 || g_currUIState == kEwzoUiElementIndex) {
        UIBaseRuntime &element = g_uiElements[kEwzoUiElementIndex];
        element.isVisible = 0;
    }
    if (g_pMovePopupTask) {
        HLib_DestroyTask(g_pMovePopupTask);
        g_pMovePopupTask = nullptr;
    }
    clearPopupState();
}

} // namespace shenmue::s1
#endif
