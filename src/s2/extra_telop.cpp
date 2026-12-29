#include "shenmue.h"
#include "s2/legacy_sprite_types.hpp"

#if SHENMUE_IS_DC && SHENMUE_IS_S2
#include "s2/extra_telop.hpp"
#include "s2/conversation_playback_dc.hpp"
#include "s2/file_loader_dc.hpp"
#include "s2/legacy_sprite_dc.hpp"
#include "s2/map_control_dc.hpp"
#include "s2/moves_scroll.hpp"
#include "s2/pause.hpp"
#include "s2/texture_dc.hpp"
#include "s2/title_sprite_dc.hpp"
#include "s2/window.hpp"
#include <cstring>
#include "s2/hlib.hpp"
#include "s2/help_icon_dc.hpp"
#include "s2/input_dc.hpp"
#include "s2/npc_data_dc.hpp"
#include "s2/date_time.hpp"
#include "s2/camera_state_query_dc.hpp"
#include "s2/player_stats_dc.hpp"
#include "s2/save_load_dc.hpp"
#include "s2/camera_dc.hpp"
#include "s2/camera_roll_dc.hpp"
#include "s2/character_dc.hpp"
#include "s2/character_placement_dc.hpp"
#include "s2/character_components_dc.hpp"
#include "s2/character_state_flags_dc.hpp"
#include "s2/character_draw_tasks_dc.hpp"
#include "s2/character_model_dc.hpp"
#include "s2/model_dc.hpp"
#include "s2/model_image_dc.hpp"
#include "s2/model_image_component_dc.hpp"
#include "s2/motion_work_dc.hpp"
#include "s2/motion_registry_dc.hpp"
#include "s2/lcdm_dc.hpp"
#include "s2/reflector_board_dc.hpp"
#include "s2/player_ground_state_dc.hpp"
#include "s2/player_model_dc.hpp"
#include "s2/player_state_dc.hpp"
#include "s2/scenario_dc.hpp"
#include "s2/time_hud_dc.hpp"
#include "s2/scene_state_dc.hpp"
#include "platform/dc/matrix.hpp"
#include "platform/dc/sdk.hpp"
#include "common/math.hpp"
#include <stdio.h>
#include <string.h>
#else
#include "s2/extra_telop.hpp"

#include "s2/archive_data.hpp"
#include "s2/sound_program.hpp"
#include "s2/conversation.hpp"
#include "s2/legacy_sprite.hpp"
#include "s2/moves_scroll.hpp"
#include "s2/npc_package.hpp"
#include "s2/pak.hpp"
#include "s2/pause.hpp"
#include <bit>
#include <cmath>
#include <cstdio>
#include <cstring>
#endif

namespace shenmue {
namespace s2 {

#if !(SHENMUE_IS_DC && SHENMUE_IS_S2)

HLib::Task *g_extraTelopTask{};

std::int32_t g_extraTelopMode;

std::int32_t g_extraTelopPhase;

std::int32_t g_extraTelopRemainingFrames;

std::int32_t g_extraTelopGlyphCount;

std::int32_t g_extraTelopActiveGlyph{};

std::array<LegacyIconSprite, 8> g_extraTelopSprites{};

std::array<std::uint32_t, 8> g_extraTelopColours{};

std::array<float, 8> g_extraTelopOffsets{};

std::array<char, 24> g_extraTelopText;

const char *g_extraTelopDisplayedText{};

#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_S2)
namespace {

void PublishExtraTelopGlyph(std::int32_t index, std::uint32_t colour);
void PositionExtraTelopGlyphs();
std::int32_t UpdateProgressiveExtraTelop();
std::int32_t UpdateFadingExtraTelop();
std::int32_t UpdateSixGlyphExtraTelop();
void ExtraTelopControl_Callback(void *);

} // namespace

std::int64_t ShowBigKanjiText(const char *text);
void QueueExtraTelop(const char *text, std::int32_t mode);
#endif

#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM

namespace {

void ExtraTelopControl_Callback(void *);

} // namespace

std::int32_t ShowBigKanjiText(const char *text);

HLib::Task *g_extraTelopTask = 0;

std::int32_t g_extraTelopMode, g_extraTelopPhase, g_extraTelopRemainingFrames, g_extraTelopGlyphCount = 0;

std::int32_t g_extraTelopTextures[8];

ExtraTelopGlyph g_extraTelopGlyphs[8] = {};

#if SHENMUE_S2_GCC295
char g_extraTelopText[12];
#else
char g_extraTelopText[24];
#endif

const char *g_extraTelopDisplayedText = 0;

void sondExecuteAICACommand(std::uint32_t command, std::uint32_t bank, std::int32_t value);
void DrawMainIconOverlay(std::uint32_t colour, float depth);
void ReleaseNamedTexture_Wrapper(std::int32_t index);
void ExecuteAicaCommand(std::uint32_t command, std::uint32_t bank, std::int32_t value);

namespace {

std::int32_t extraTelopRevealFrames;

} // namespace

#endif

#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM

namespace {

// @verified - d
void PublishExtraTelopGlyph(std::uint32_t colour) {
    LegacySpritePacket packet;
    INIT_LEGACY_SPRITE_PACKET(packet);
    TransformScreenSpace(packet.quad, static_cast<ScreenAlignment>(moveAndTelopSprite.alignment), static_cast<std::int32_t>(moveAndTelopSprite.x),
        static_cast<std::int32_t>(moveAndTelopSprite.y), moveAndTelopSprite.width, moveAndTelopSprite.height, moveAndTelopSprite.scaleX,
        moveAndTelopSprite.scaleY, static_cast<std::int32_t>(moveAndTelopSprite.rotation));
    packet.quad.flags |= 0x400U;
    packet.colour = colour;
    DrawLegacySpritePacket(packet, static_cast<std::uint32_t>(static_cast<std::int16_t>(moveAndTelopSprite.icon)), moveAndTelopSprite.depth);
}

} // namespace

#elif !(SHENMUE_IS_DC && SHENMUE_IS_S2)

namespace {

// @verified - p
void PublishExtraTelopGlyph(std::int32_t index, std::uint32_t colour) {
    const LegacyIconSprite &sprite = g_extraTelopSprites[index];
    if (sprite.icon == 0xffffU)
        return;
    LegacySpritePacket packet{.quad = {.flags = 0}, .colour = 0xffffffffU, .secondaryColour = 0, .uv = {0.0f, 0.0f, 1.0f, 1.0f}, .reservedTail = 0};
    TransformScreenSpace(packet.quad, static_cast<ScreenAlignment>(sprite.alignment), TruncateSpriteCoordinate(sprite.x), TruncateSpriteCoordinate(sprite.y),
        sprite.width, sprite.height, sprite.scaleX, sprite.scaleY, std::bit_cast<std::int32_t>(sprite.rotation), ScreenMode::Centered);
    packet.quad.flags |= 0x400U;
    packet.colour = colour;
    LegacySpriteNullsub(packet, static_cast<std::uint32_t>(static_cast<std::int16_t>(sprite.icon)), sprite.depth);
    PublishBigKanjiGlyph(index, colour);
}

} // namespace

#endif

#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM

namespace {

// @verified - d
void PositionExtraTelopGlyphs() {
    const float rows[9] = {0.0f, 240.0f, 340.0f, 340.0f, 340.0f, 340.0f, 340.0f, 340.0f, 340.0f};
    const float spacing = static_cast<float>(640 / g_extraTelopGlyphCount);
    float x = spacing * 0.5f;
    for (std::int32_t index = 0; index < g_extraTelopGlyphCount; ++index) {
        g_extraTelopGlyphs[index].x = x;
        g_extraTelopGlyphs[index].y = rows[g_extraTelopGlyphCount];
        g_extraTelopGlyphs[index].scaleY = 1.0f;
        g_extraTelopGlyphs[index].scaleX = 1.0f;
        x += spacing;
    }
}

} // namespace

#elif !(SHENMUE_IS_DC && SHENMUE_IS_S2)

namespace {

// @verified - p
void PositionExtraTelopGlyphs() {
    const float spacing = 640.0f / static_cast<float>(g_extraTelopGlyphCount);
    float x = spacing * 0.5f;
    for (std::int32_t i = 0; i < g_extraTelopGlyphCount; ++i) {
        LegacyIconSprite &sprite = g_extraTelopSprites[i];
        sprite.x = x;
        x += spacing;
        sprite.y = extraTelopRowPositions[g_extraTelopGlyphCount];
        sprite.scaleX = sprite.scaleY = 1.0f;
    }
}

} // namespace

#endif

#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM

namespace {

// @verified - d
std::int32_t UpdateProgressiveExtraTelop() {
    switch (g_extraTelopPhase) {
    case 0:
        g_extraTelopRemainingFrames = 90;
        PositionExtraTelopGlyphs();
        g_extraTelopPhase = 1;
        break;
    case 1:
        for (std::int32_t index = 0; index < g_extraTelopGlyphCount; ++index) {
            if (g_extraTelopTextures[index] == -1)
                continue;
            const std::int32_t revealFrame = index * (60 / g_extraTelopGlyphCount);
            const std::int32_t elapsed = 90 - g_extraTelopRemainingFrames;
            if (elapsed < revealFrame)
                continue;
            if (elapsed == revealFrame)
                ExecuteAicaCommand(0x208ab, 0, 0);
            moveAndTelopSprite.icon = static_cast<std::uint16_t>(g_extraTelopTextures[index]);
            moveAndTelopSprite.x = g_extraTelopGlyphs[index].x;
            moveAndTelopSprite.y = g_extraTelopGlyphs[index].y;
            moveAndTelopSprite.scaleX = g_extraTelopGlyphs[index].scaleX;
            moveAndTelopSprite.scaleY = g_extraTelopGlyphs[index].scaleY;
            PublishExtraTelopGlyph(0xffffffffU);
        }
        if (--g_extraTelopRemainingFrames == 0)
            return 1;
        break;
    default:
        return 0;
    }
    return 0;
}

} // namespace

#elif !(SHENMUE_IS_DC && SHENMUE_IS_S2)

namespace {

// @verified - p
std::int32_t UpdateProgressiveExtraTelop() {
    if (g_extraTelopPhase == 0) {
        g_extraTelopRemainingFrames = 90;
        g_extraTelopPhase = 1;
    } else if (g_extraTelopPhase == 1) {
        for (std::int32_t i = 0; i < g_extraTelopGlyphCount; ++i) {
            if (g_extraTelopSprites[i].icon == 0xffffU)
                continue;
            const std::int32_t revealFrame = i * (60 / g_extraTelopGlyphCount);
            const std::int32_t elapsed = 90 - g_extraTelopRemainingFrames;
            if (elapsed < revealFrame)
                continue;
            if (elapsed == revealFrame)
                ExecuteAicaCommand(0x208abU, 0, 0);
            PublishExtraTelopGlyph(i, 0xffffffffU);
        }
        if (--g_extraTelopRemainingFrames == 0)
            return 1;
    }
    return 0;
}

} // namespace

#endif

#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM

// @verified - d
void QueueExtraTelop(const char *text, std::int32_t mode) {
    if (g_extraTelopTask)
        return;
    if (!g_extraTelopDisplayedText)
        for (std::int32_t index = 0; index < 8; ++index)
            g_extraTelopTextures[index] = -1;
    if (mode == 99) {
        g_extraTelopDisplayedText = 0;
        ShowBigKanjiText(text);
    } else {
        g_extraTelopTask = HLib::EnqueueTaskWithoutParameter(ExtraTelopControl_Callback, 15, 0, SHEN_NAME(XTLP));
        g_extraTelopMode = mode;
        g_extraTelopPhase = 0;
        extraTelopRevealFrames = 60;
        moveAndTelopSprite.alignment = 5;
        moveAndTelopSprite.depth = 0.5f;
        moveAndTelopSprite.rotation = 0;
        if (mode >= 0)
            RequestFightTelopPause();
        ShowBigKanjiText(text);
    }
}

#elif !(SHENMUE_IS_DC && SHENMUE_IS_S2)

// @verified - p
void QueueExtraTelop(const char *text, std::int32_t mode) {
    if (g_extraTelopTask)
        return;
    if (!g_extraTelopDisplayedText) {
        for (LegacyIconSprite &sprite : g_extraTelopSprites)
            sprite.icon = 0xffffU;
    }
    if (mode == 99) {
        g_extraTelopDisplayedText = nullptr;
        ShowBigKanjiText(text);
    } else {
        SetNewEwzoTypeForMoveLearned(1, 0, 0);
        g_extraTelopTask = HLib::EnqueueTaskWithoutParameter(ExtraTelopControl_Callback, 15, 0, static_cast<std::int32_t>(TASK_XTLP.name));
        g_extraTelopMode = mode;
        g_extraTelopPhase = 0;
        g_extraTelopRemainingFrames = 0;
        g_extraTelopActiveGlyph = 0;
        if (mode >= 0)
            RequestFightTelopPause();
        ShowBigKanjiText(text);
        PositionExtraTelopGlyphs();
    }
}

#endif

#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM

namespace {

// @verified - d
std::int32_t UpdateFadingExtraTelop() {
    switch (g_extraTelopPhase) {
    case 0:
        g_extraTelopRemainingFrames = 60;
        g_extraTelopPhase = 1;
        PositionExtraTelopGlyphs();
        moveAndTelopSprite.icon = static_cast<std::uint16_t>(g_extraTelopTextures[0]);
        moveAndTelopSprite.x = g_extraTelopGlyphs[0].x;
        moveAndTelopSprite.y = g_extraTelopGlyphs[0].y;
        moveAndTelopSprite.scaleX = g_extraTelopGlyphs[0].scaleX;
        moveAndTelopSprite.scaleY = g_extraTelopGlyphs[0].scaleY;
        break;
    case 1: {
        float fraction = static_cast<float>(60 - g_extraTelopRemainingFrames) / 60.0f;
        if (fraction > 1.0f)
            fraction = 1.0f;
        PublishExtraTelopGlyph((static_cast<std::uint32_t>(static_cast<std::int32_t>(fraction * 255.0f)) << 24) | 0xffffffU);
        if (--g_extraTelopRemainingFrames != 0) {
            if (g_extraTelopRemainingFrames == 50)
                shenPlayAudioWithFlags("JINGURU01", 2);
        } else {
            g_extraTelopRemainingFrames = 20;
            g_extraTelopPhase = 2;
        }
        break;
    }
    case 2: {
        float fraction = static_cast<float>(g_extraTelopRemainingFrames) / 20.0f;
        if (fraction > 1.0f)
            fraction = 1.0f;
        PublishExtraTelopGlyph((static_cast<std::uint32_t>(static_cast<std::int32_t>(fraction * 255.0f)) << 24) | 0xffffffU);
        if (--g_extraTelopRemainingFrames == 0) {
            g_extraTelopRemainingFrames = 10;
            g_extraTelopPhase = 3;
        }
        break;
    }
    case 3:
        if (--g_extraTelopRemainingFrames == 0)
            return 1;
        break;
    }
    return 0;
}

} // namespace

#elif !(SHENMUE_IS_DC && SHENMUE_IS_S2)

namespace {

// @verified - p
std::int32_t UpdateFadingExtraTelop() {
    switch (g_extraTelopPhase) {
    case 0:
        g_extraTelopPhase = 1;
        g_extraTelopRemainingFrames = 60;
        break;
    case 1: {
        const float fraction = static_cast<float>(60 - g_extraTelopRemainingFrames) / 60.0f;
        const std::uint8_t alpha = static_cast<std::uint8_t>(static_cast<std::int32_t>(std::fmin(1.0f, fraction) * 255.0f));
        PublishExtraTelopGlyph(0, (static_cast<std::uint32_t>(alpha) << 24U) | 0xffffffU);
        if (--g_extraTelopRemainingFrames == 0) {
            g_extraTelopRemainingFrames = 20;
            g_extraTelopPhase = 2;
        } else if (g_extraTelopRemainingFrames == 50) {
            shenPlayAudioWithFlags("JINGURU01", 2);
        }
        break;
    }
    case 2: {
        const float fraction = static_cast<float>(g_extraTelopRemainingFrames) / 20.0f;
        const std::uint8_t alpha = static_cast<std::uint8_t>(static_cast<std::int32_t>(std::fmin(1.0f, fraction) * 255.0f));
        PublishExtraTelopGlyph(0, (static_cast<std::uint32_t>(alpha) << 24U) | 0xffffffU);
        if (--g_extraTelopRemainingFrames == 0) {
            g_extraTelopRemainingFrames = 10;
            g_extraTelopPhase = 3;
        }
        break;
    }
    case 3:
        if (--g_extraTelopRemainingFrames == 0)
            return 1;
        break;
    }
    return 0;
}

} // namespace

#endif

#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM

namespace {

// @verified - d
std::int32_t UpdateSixGlyphExtraTelop() {
    return 0;
}

} // namespace

#elif !(SHENMUE_IS_DC && SHENMUE_IS_S2)

namespace {

// @verified - p
std::int32_t UpdateSixGlyphExtraTelop() {
    std::uint8_t overlay = 0;
    switch (g_extraTelopPhase) {
    case 0:
        g_extraTelopRemainingFrames = 1;
        for (std::int32_t i = 0; i < 6; ++i)
            g_extraTelopColours[i] = 0x00ffffffU;
        break;
    case 1:
    case 3: {
        const std::int32_t frame = g_extraTelopRemainingFrames - 1;
        const std::int32_t index = g_extraTelopActiveGlyph;
        LegacyIconSprite &sprite = g_extraTelopSprites[index];
        g_extraTelopOffsets[index] *= 0.5f;
        sprite.y = (sprite.y + 340.0f) * 0.5f;
        sprite.rotation = 12288U * static_cast<std::uint32_t>(frame);
        g_extraTelopColours[index] = (0xff000000U - (static_cast<std::uint32_t>(frame) << 28U)) | 0xffffffU;
        sprite.scaleX = sprite.scaleY = static_cast<float>(frame) * 0.5f + 1.0f;
        break;
    }
    case 2:
    case 4:
    case 8: {
        float offset = static_cast<float>(g_extraTelopRemainingFrames) * 3.0f;
        if (g_extraTelopRemainingFrames & 1)
            offset = -offset;
        for (std::int32_t i = 0; i < 6; ++i)
            g_extraTelopOffsets[i] = offset;
        if (g_extraTelopPhase == 8)
            overlay = static_cast<std::uint8_t>(12 * g_extraTelopRemainingFrames);
        break;
    }
    case 5:
    case 6:
    case 7: {
        const float duration = static_cast<float>(extraTelopSixGlyphFrames[g_extraTelopPhase]);
        const float remaining = static_cast<float>(g_extraTelopRemainingFrames);
        g_extraTelopOffsets[0] = (127.0f / duration) * remaining;
        g_extraTelopOffsets[1] = (301.0f / duration) * remaining;
        for (std::int32_t i = 2; i < 6; ++i)
            g_extraTelopOffsets[i] = (735.0f / duration) * remaining;
        overlay = static_cast<std::uint8_t>(g_extraTelopPhase == 7 ? ~(31 * g_extraTelopRemainingFrames) : 95 - 11 * g_extraTelopRemainingFrames);
        break;
    }
    }
    for (std::int32_t i = 0; i < 6; ++i) {
        LegacyIconSprite &sprite = g_extraTelopSprites[i];
        const float x = sprite.x;
        sprite.x += g_extraTelopOffsets[i];
        PublishExtraTelopGlyph(i, g_extraTelopColours[i]);
        sprite.x = x;
    }
    vfSubmitQuad(0x01010101U * overlay, 1.0f);
    if (--g_extraTelopRemainingFrames != 0)
        return 0;
    switch (g_extraTelopPhase) {
    case 0:
        g_extraTelopSprites[0].x = 180.0f;
        g_extraTelopOffsets[0] = 540.0f;
        g_extraTelopSprites[0].y = -240.0f;
        break;
    case 1:
    case 3:
        g_extraTelopSprites[g_extraTelopActiveGlyph].y = 340.0f;
        ExecuteAicaCommand(0x208abU, 0, 0);
        break;
    case 2:
        ++g_extraTelopActiveGlyph;
        g_extraTelopSprites[1].x = 460.0f;
        g_extraTelopOffsets[1] = -540.0f;
        g_extraTelopSprites[1].y = -240.0f;
        break;
    case 4:
        PositionExtraTelopGlyphs();
        for (std::int32_t i = 2; i < 6; ++i)
            g_extraTelopColours[i] = 0xffffffffU;
        break;
    case 7:
        ExecuteAicaCommand(0x208abU, 0, 0);
        [[fallthrough]];
    case 5:
    case 6:
        ExecuteAicaCommand(0x1100abU, 0, 0);
        break;
    case 9:
        return 1;
    }
    ++g_extraTelopPhase;
    g_extraTelopRemainingFrames = extraTelopSixGlyphFrames[g_extraTelopPhase];
    return 0;
}

} // namespace

#endif

#if !(SHENMUE_IS_DC && SHENMUE_IS_S2)

namespace {

// @verified - p
std::int32_t UpdateFiveGlyphExtraTelop() {
    const std::int32_t remaining = --g_extraTelopRemainingFrames;
    switch (g_extraTelopPhase) {
    case 0:
        for (std::int32_t i = 0; i < 5; ++i) {
            g_extraTelopColours[i] = 0;
            g_extraTelopOffsets[i] = 0;
            g_extraTelopSprites[i].x = extraTelopFiveGlyphPositions[i].x;
            g_extraTelopSprites[i].y = extraTelopFiveGlyphPositions[i].y;
        }
        g_extraTelopRemainingFrames = 60;
        g_extraTelopPhase = 1;
        break;
    case 1:
        if (remaining == 0) {
            g_extraTelopRemainingFrames = 16;
            g_extraTelopPhase = 2;
        }
        break;
    case 2: {
        const std::int32_t alpha = 255 - 16 * remaining;
        g_extraTelopColours[0] = (static_cast<std::uint32_t>(alpha < 0 ? 0 : alpha) << 24U) | 0xffffffU;
        g_extraTelopSprites[0].scaleX = g_extraTelopSprites[0].scaleY = static_cast<float>(remaining) * 0.80000001f + 1.5f;
        if (remaining == 0) {
            ExecuteAicaCommand(0x208abU, 0, 0);
            g_extraTelopRemainingFrames = 10;
            ++g_extraTelopPhase;
        }
        break;
    }
    case 3: {
        float offset = static_cast<float>(remaining) * 0.5f;
        if (remaining & 1)
            offset = -offset;
        g_extraTelopOffsets[0] = offset;
        if (remaining == 0) {
            g_extraTelopRemainingFrames = 230;
            g_extraTelopPhase = 4;
        }
        break;
    }
    case 4:
        if (remaining < 230) {
            const std::int32_t alpha = static_cast<std::int32_t>(g_extraTelopColours[0] >> 24U) - 16;
            g_extraTelopColours[0] = (static_cast<std::uint32_t>(alpha < 0 ? 0 : alpha) << 24U) | 0xffffffU;
        }
        if (remaining == 0) {
            g_extraTelopRemainingFrames = 15;
            g_extraTelopActiveGlyph = 1;
            g_extraTelopPhase = 5;
        }
        break;
    case 5:
        if (remaining == 0) {
            ExecuteAicaCommand(0x208abU, 0, 0);
            g_extraTelopColours[g_extraTelopActiveGlyph] = 0xffffffffU;
            if (++g_extraTelopActiveGlyph == 5) {
                g_extraTelopRemainingFrames = 45;
                ++g_extraTelopPhase;
            } else {
                g_extraTelopRemainingFrames = 15;
            }
        }
        break;
    case 6:
        if (remaining == 0)
            return 1;
        break;
    }
    for (std::int32_t i = 0; i < 5; ++i) {
        LegacyIconSprite &sprite = g_extraTelopSprites[i];
        const float y = sprite.y;
        sprite.y += g_extraTelopOffsets[i];
        PublishExtraTelopGlyph(i, g_extraTelopColours[i]);
        sprite.y = y;
    }
    return 0;
}

} // namespace

#endif

#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM

namespace {

// @verified - d
void ExtraTelopControl_Callback(void *) {
    if (!(g_extraTelopMode & 0x40000000))
        DrawMainIconOverlay(0xa0000000U, 0.0f);
    std::int32_t completed;
    switch (g_extraTelopMode & 0xff) {
    case 0:
        completed = UpdateProgressiveExtraTelop();
        break;
    case 1:
        completed = UpdateFadingExtraTelop();
        break;
    case 2:
        completed = UpdateSixGlyphExtraTelop();
        break;
    default:
        completed = 1;
        break;
    }
    if (completed) {
        for (std::int32_t index = 0; index < 8; ++index) {
            if (g_extraTelopTextures[index] != -1)
                ReleaseNamedTexture_Wrapper(g_extraTelopTextures[index]);
            g_extraTelopTextures[index] = -1;
        }
        g_extraTelopDisplayedText = 0;
        if (g_extraTelopMode >= 0)
            RequestFightTelopResume();
        HLib::DestroyTaskInternal(g_extraTelopTask);
        g_extraTelopTask = 0;
    }
}

} // namespace

#elif !(SHENMUE_IS_DC && SHENMUE_IS_S2)

namespace {

// @verified - p
void ExtraTelopControl_Callback(void *) {
    if (!(static_cast<std::uint32_t>(g_extraTelopMode) & 0x40000000U))
        vfSubmitQuad(0xa0000000U, 0.0f);
    std::int32_t complete = 1;
    switch (static_cast<std::uint8_t>(g_extraTelopMode)) {
    case 0:
        complete = UpdateProgressiveExtraTelop();
        break;
    case 1:
        complete = UpdateFadingExtraTelop();
        break;
    case 2:
        complete = UpdateSixGlyphExtraTelop();
        break;
    case 3:
        complete = UpdateFiveGlyphExtraTelop();
        break;
    }
    if (!complete)
        return;
    for (LegacyIconSprite &sprite : g_extraTelopSprites) {
        if (sprite.icon != 0xffffU)
            ReleaseNamedTexture(static_cast<std::int16_t>(sprite.icon));
        sprite.icon = 0xffffU;
    }
    g_extraTelopDisplayedText = nullptr;
    if (g_extraTelopMode >= 0)
        RequestFightTelopResume();
    HLib::DestroyTaskInternal(g_extraTelopTask);
    g_extraTelopTask = nullptr;
    ReleaseBigKanjiText();
    DestroyElementByIndex(UIElement::BigKanjiText);
}

} // namespace

#endif

#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM

// @verified - d
std::int32_t ShowBigKanjiText(const char *text) {
    const char *spriteName = 0;
    const char *glyphText = text;
    g_extraTelopGlyphCount = static_cast<std::int32_t>(std::strlen(text) >> 1);
    if (g_extraTelopDisplayedText)
        return 0;
    std::int16_t size = 256;
    if (!std::strcmp(text, "³°ÌçÄºÉª")) {
        spriteName = "GAIMON.SPR";
        size = 128;
    } else if (!std::strcmp(text, "Ä°Ò¦")) {
        spriteName = "CHOUKEI.SPR";
        size = 128;
    } else if (!std::strcmp(text, "Ï¢¼êË¤")) {
        spriteName = "RENSYUHO.SPR";
        size = 128;
    } else if (!std::strcmp(text, "µÁ")) {
        spriteName = "BTK_GI.SPR";
    } else if (!std::strcmp(text, "²ü")) {
        spriteName = "BTK_KAI.SPR";
    } else if (!std::strcmp(text, "¸ù")) {
        spriteName = "BTK_KOU.SPR";
    } else if (!std::strcmp(text, "ÃÀ")) {
        spriteName = "BTK_TAN.SPR";
    }
    if (spriteName) {
        const std::uint32_t bytes = shenOpenFile("sprite", spriteName);
        void *const source = SafeTryLoadFile("sprite", spriteName, SHEN_NAME(TLPF), 0x20000);
        ReadTitleSpriteTextures(source, bytes, g_extraTelopTextures);
        HLib::FreeTaskData(source);
        std::strcpy(g_extraTelopText, text);
        g_extraTelopDisplayedText = g_extraTelopText;
        moveAndTelopSprite.width = moveAndTelopSprite.height = size;
        return 1;
    }
    moveAndTelopSprite.width = 32;
    moveAndTelopSprite.height = 32;
    char glyph[32];
    glyph[2] = 0;
    for (std::int32_t index = 0; index < g_extraTelopGlyphCount; ++index) {
        std::strncpy(glyph, glyphText, 2);
        glyphText += 2;
        MapControlData *const map = static_cast<MapControlData *>(HLib::GetTaskParameter(g_mapControlTask));
        g_extraTelopTextures[index] = SetupUIElement(map->retainedTaskD, glyph, 32, 0xffff, 0xf000, 1);
    }
    return 0;
}

void ExtraTelopObjectNullsub() {
}

#elif !(SHENMUE_IS_DC && SHENMUE_IS_S2)

std::int64_t ShowBigKanjiText(const char *text) {
    g_extraTelopGlyphCount = static_cast<std::int32_t>(std::strlen(text) / 2);
    if (g_extraTelopDisplayedText)
        return 0;
    const char *spriteName = nullptr;
    std::int16_t size = 32;
    for (const ExtraTelopDefinition &definition : extraTelopDefinitions) {
        if (!definition.text)
            break;
        if (std::strcmp(text, definition.text) != 0)
            continue;
        spriteName = definition.spriteName;
        size = definition.glyphSize;
        break;
    }
    for (std::int32_t i = 0; i < g_extraTelopGlyphCount; ++i) {
        LegacyIconSprite &sprite = g_extraTelopSprites[i];
        sprite.alignment = 5;
        sprite.depth = 0.5f;
        sprite.rotation = 0;
        sprite.height = sprite.width = size;
    }
    if (!spriteName)
        return 0;
    char filename[256];
    std::snprintf(filename, sizeof(filename), "%s.spr", spriteName);
    char path[260];
    std::snprintf(path, sizeof(path), "/sprite/%s", filename);
    const std::uint32_t resourceSize = static_cast<std::uint32_t>(ArchiveData_GetFileSize(path));
    const std::uint32_t npcLoadState = static_cast<std::uint32_t>(GetNpcNewLoadState());
    EV_NPC_NewLoadSw(0);
    EV_ResetFreeTalkFlags();
    const std::uint32_t allocationSize = static_cast<std::uint32_t>(ArchiveData_GetFileSize(path));
    void *allocation = nullptr;
    if (allocationSize && HLib::WouldAllocationFail(0x20000U, allocationSize) == 0) {
        allocation = HLib::AllocateTaskData(allocationSize, RESOURCE_TLPF);
        if (allocation && !ArchiveData_Read(path, 0, allocation, allocationSize)) {
            HLib::FreeTaskData(allocation);
            allocation = nullptr;
        }
    }
    EV_NPC_NewLoadSw(npcLoadState);
    std::array<std::int32_t, 8> handles;
    TEXNReader(allocation, resourceSize, handles.data());
    HLib::FreeTaskData(allocation);
    std::strcpy(g_extraTelopText.data(), text);
    g_extraTelopDisplayedText = g_extraTelopText.data();
    for (std::int32_t i = 0; i < g_extraTelopGlyphCount; ++i)
        g_extraTelopSprites[i].icon = static_cast<std::uint16_t>(handles[i]);
    PublishBigKanjiText(spriteName, g_extraTelopSprites.data(), g_extraTelopGlyphCount);
    ShowElementByIndex(UIElement::BigKanjiText);
    return 1;
}

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2 && !SHENMUE_TARGET_S2_DC_JP_GAMEJAM

void DrawMainIconOverlay(std::uint32_t colour, float depth);
void ReleaseNamedTexture_Wrapper(std::int32_t index);
void ExecuteAicaCommand(std::uint32_t command, std::uint32_t bank, std::int32_t value);

namespace {

void ExtraTelopControl_Callback(void *);
void PositionExtraTelopGlyphs();
void PublishExtraTelopGlyph(std::int32_t index, std::uint32_t colour);

} // namespace

HLib::Task *g_extraTelopTask = 0;

const char *g_extraTelopDisplayedText = 0;

float extraTelopFiveGlyphPositions[5][2] = {{320.0f, 240.0f}, {532.0f, 140.0f}, {532.0f, 340.0f}, {108.0f, 140.0f}, {108.0f, 340.0f}};

std::int32_t g_extraTelopMode = 0, g_extraTelopPhase = 0, g_extraTelopRemainingFrames = 0, g_extraTelopGlyphCount = 0, g_extraTelopActiveGlyph = 0;

LegacyIconSprite g_extraTelopSprites[8] = {};

std::uint32_t g_extraTelopColours[8] = {};

float g_extraTelopOffsets[8] = {};

char g_extraTelopText[20] = {};

void QueueExtraTelop(const char *text, std::int32_t mode) {
    if (g_extraTelopTask)
        return;
    if (!g_extraTelopDisplayedText)
        for (std::int32_t index = 0; index < 8; ++index)
            g_extraTelopSprites[index].icon = -1;
    if (mode == 99) {
        g_extraTelopDisplayedText = 0;
        ShowBigKanjiText(text);
    } else {
        SetNewEwzoTypeForMoveLearned(1, 0, 0);
        g_extraTelopTask = HLib::EnqueueTaskWithoutParameter(ExtraTelopControl_Callback, 15, 0, SHEN_NAME(XTLP));
        g_extraTelopMode = mode;
        g_extraTelopPhase = 0;
        g_extraTelopRemainingFrames = 0;
        g_extraTelopActiveGlyph = 0;
        if (mode >= 0)
            RequestFightTelopPause();
        ShowBigKanjiText(text);
        PositionExtraTelopGlyphs();
    }
}

namespace {

std::int32_t UpdateProgressiveExtraTelop() {
    switch (g_extraTelopPhase) {
    case 0:
        g_extraTelopRemainingFrames = 90;
        g_extraTelopPhase = 1;
        break;
    case 1:
        for (std::int32_t index = 0; index < g_extraTelopGlyphCount; ++index) {
            if (g_extraTelopSprites[index].icon == -1)
                continue;
            const std::int32_t revealFrame = index * (60 / g_extraTelopGlyphCount);
            const std::int32_t elapsed = 90 - g_extraTelopRemainingFrames;
            if (elapsed < revealFrame)
                continue;
            if (elapsed == revealFrame)
                ExecuteAicaCommand(0x208ab, 0, 0);
            PublishExtraTelopGlyph(index, 0xffffffffU);
        }
        if (--g_extraTelopRemainingFrames == 0)
            return 1;
        break;
    }
    return 0;
}

std::int32_t UpdateFadingExtraTelop() {
    switch (g_extraTelopPhase) {
    case 0:
        g_extraTelopRemainingFrames = 60;
        g_extraTelopPhase = 1;
        break;
    case 1: {
        float fraction = static_cast<float>(60 - g_extraTelopRemainingFrames) / 60.0f;
        if (fraction > 1.0f)
            fraction = 1.0f;
        PublishExtraTelopGlyph(0, (static_cast<std::uint32_t>(static_cast<std::int32_t>(fraction * 255.0f)) << 24) | 0xffffffU);
        if (--g_extraTelopRemainingFrames != 0) {
            if (g_extraTelopRemainingFrames == 50)
                shenPlayAudioWithFlags("JINGURU01", 2);
        } else {
            g_extraTelopRemainingFrames = 20;
            g_extraTelopPhase = 2;
        }
        break;
    }
    case 2: {
        float fraction = static_cast<float>(g_extraTelopRemainingFrames) / 20.0f;
        if (fraction > 1.0f)
            fraction = 1.0f;
        PublishExtraTelopGlyph(0, (static_cast<std::uint32_t>(static_cast<std::int32_t>(fraction * 255.0f)) << 24) | 0xffffffU);
        if (--g_extraTelopRemainingFrames == 0) {
            g_extraTelopRemainingFrames = 10;
            g_extraTelopPhase = 3;
        }
        break;
    }
    case 3:
        if (--g_extraTelopRemainingFrames == 0)
            return 1;
        break;
    }
    return 0;
}

std::int32_t UpdateSixGlyphExtraTelop() {
    std::uint8_t overlay = 0;
    const float distances[6] = {127.0f, 301.0f, 735.0f, 735.0f, 735.0f, 735.0f};
    const std::int32_t frames[10] = {0, 7, 5, 7, 5, 5, 8, 8, 20, 50};
    std::int32_t index;
    switch (g_extraTelopPhase) {
    case 0:
        for (index = 0; index < 6; ++index)
            g_extraTelopColours[index] = 0xffffffU;
        g_extraTelopRemainingFrames = 1;
        break;
    case 1:
    case 3: {
        const std::int32_t frame = g_extraTelopRemainingFrames - 1;
        g_extraTelopOffsets[g_extraTelopActiveGlyph] *= 0.5f;
        g_extraTelopSprites[g_extraTelopActiveGlyph].y = (g_extraTelopSprites[g_extraTelopActiveGlyph].y + 340.0f) * 0.5f;
        g_extraTelopSprites[g_extraTelopActiveGlyph].rotation = static_cast<std::uint32_t>(frame * 0x3000);
        g_extraTelopSprites[g_extraTelopActiveGlyph].scaleX = g_extraTelopSprites[g_extraTelopActiveGlyph].scaleY = static_cast<float>(frame) * 0.5f + 1.0f;
        g_extraTelopColours[g_extraTelopActiveGlyph] = (static_cast<std::uint32_t>(0xff - frame * 16) << 24) | 0xffffffU;
        break;
    }
    case 5:
    case 6:
    case 7: {
        for (index = 0; index < 6; ++index)
            g_extraTelopOffsets[index] = distances[index] / static_cast<float>(frames[g_extraTelopPhase]) * static_cast<float>(g_extraTelopRemainingFrames);
        if (g_extraTelopPhase != 7)
            overlay = static_cast<std::uint8_t>(static_cast<std::int32_t>(95.0f - static_cast<float>(g_extraTelopRemainingFrames) * 11.875f));
        else
            overlay = static_cast<std::uint8_t>(static_cast<std::int32_t>(255.0f - static_cast<float>(g_extraTelopRemainingFrames) * 31.875f));
        break;
    }
    case 2:
    case 4:
    case 8: {
        float offset = static_cast<float>(g_extraTelopRemainingFrames * 3);
        if (g_extraTelopRemainingFrames & 1)
            offset = -offset;
        for (index = 0; index < 6; ++index)
            g_extraTelopOffsets[index] = offset;
        if (g_extraTelopPhase == 8)
            overlay = static_cast<std::uint8_t>(g_extraTelopRemainingFrames * 12);
        break;
    }
    case 9:
        break;
    }
    for (index = 0; index < 6; ++index) {
        const float x = g_extraTelopSprites[index].x;
        g_extraTelopSprites[index].x += g_extraTelopOffsets[index];
        PublishExtraTelopGlyph(index, g_extraTelopColours[index]);
        g_extraTelopSprites[index].x = x;
    }
    DrawMainIconOverlay(0x01010101U * overlay, 1.0f);
    if (--g_extraTelopRemainingFrames != 0)
        return 0;
    switch (g_extraTelopPhase) {
    case 0:
        g_extraTelopSprites[0].x = 180.0f;
        g_extraTelopSprites[0].y = -240.0f;
        g_extraTelopOffsets[0] = 540.0f;
        break;
    case 1:
    case 3:
        g_extraTelopSprites[g_extraTelopActiveGlyph].y = 340.0f;
        ExecuteAicaCommand(0x208ab, 0, 0);
        break;
    case 2:
        g_extraTelopSprites[1].x = 460.0f;
        g_extraTelopSprites[1].y = -240.0f;
        g_extraTelopOffsets[1] = -540.0f;
        ++g_extraTelopActiveGlyph;
        break;
    case 4:
        PositionExtraTelopGlyphs();
        for (index = 2; index < 6; ++index)
            g_extraTelopColours[index] = 0xffffffffU;
        break;
    case 7:
        ExecuteAicaCommand(0x208ab, 0, 0);
    case 5:
    case 6:
        ExecuteAicaCommand(0x1100ab, 0, 0);
        break;
    case 8:
        break;
    case 9:
        return 1;
    }
    ++g_extraTelopPhase;
    g_extraTelopRemainingFrames = frames[g_extraTelopPhase];
    return 0;
}

std::int32_t UpdateFiveGlyphExtraTelop() {
    std::int32_t index;
    std::int32_t alpha;
    --g_extraTelopRemainingFrames;
    switch (g_extraTelopPhase) {
    case 0:
        for (index = 0; index < 5; ++index) {
            g_extraTelopOffsets[index] = 0.0f;
            g_extraTelopSprites[index].x = extraTelopFiveGlyphPositions[index][0];
            g_extraTelopSprites[index].y = extraTelopFiveGlyphPositions[index][1];
            g_extraTelopColours[index] = 0;
        }
        g_extraTelopRemainingFrames = 60;
        ++g_extraTelopPhase;
        break;
    case 1:
        if (g_extraTelopRemainingFrames == 0) {
            g_extraTelopRemainingFrames = 16;
            ++g_extraTelopPhase;
        }
        break;
    case 2: {
        g_extraTelopSprites[0].scaleX = g_extraTelopSprites[0].scaleY = static_cast<float>(g_extraTelopRemainingFrames) * 0.8f + 1.5f;
        alpha = 255 - g_extraTelopRemainingFrames * 16;
        if (alpha < 0)
            alpha = 0;
        g_extraTelopColours[0] = (static_cast<std::uint32_t>(alpha) << 24) | 0xffffffU;
        if (g_extraTelopRemainingFrames == 0) {
            ExecuteAicaCommand(0x208ab, 0, 0);
            g_extraTelopRemainingFrames = 10;
            ++g_extraTelopPhase;
        }
        break;
    }
    case 3: {
        float offset = static_cast<float>(g_extraTelopRemainingFrames) * 0.5f;
        if (g_extraTelopRemainingFrames & 1)
            offset = -offset;
        g_extraTelopOffsets[0] = offset;
        if (g_extraTelopRemainingFrames == 0) {
            g_extraTelopRemainingFrames = 230;
            ++g_extraTelopPhase;
        }
        break;
    }
    case 4:
        if (g_extraTelopRemainingFrames < 230) {
            alpha = static_cast<std::int32_t>(g_extraTelopColours[0] >> 24) - 16;
            if (alpha < 0)
                alpha = 0;
            g_extraTelopColours[0] = (static_cast<std::uint32_t>(alpha) << 24) | 0xffffffU;
        }
        if (g_extraTelopRemainingFrames == 0) {
            g_extraTelopRemainingFrames = 15;
            g_extraTelopActiveGlyph = 1;
            ++g_extraTelopPhase;
        }
        break;
    case 5:
        if (g_extraTelopRemainingFrames == 0) {
            ExecuteAicaCommand(0x208ab, 0, 0);
            g_extraTelopColours[g_extraTelopActiveGlyph] = 0xffffffffU;
            if (++g_extraTelopActiveGlyph == 5) {
                g_extraTelopRemainingFrames = 45;
                ++g_extraTelopPhase;
            } else {
                g_extraTelopRemainingFrames = 15;
            }
        }
        break;
    case 6:
        if (g_extraTelopRemainingFrames == 0)
            return 1;
        break;
    }
    for (index = 0; index < 5; ++index) {
        const float y = g_extraTelopSprites[index].y;
        g_extraTelopSprites[index].y += g_extraTelopOffsets[index];
        PublishExtraTelopGlyph(index, g_extraTelopColours[index]);
        g_extraTelopSprites[index].y = y;
    }
    return 0;
}

void ExtraTelopControl_Callback(void *) {
    if (!(g_extraTelopMode & 0x40000000))
        DrawMainIconOverlay(0xa0000000U, 0.0f);
    std::int32_t completed;
    switch (g_extraTelopMode & 0xff) {
    case 0:
        completed = UpdateProgressiveExtraTelop();
        break;
    case 1:
        completed = UpdateFadingExtraTelop();
        break;
    case 2:
        completed = UpdateSixGlyphExtraTelop();
        break;
    case 3:
        completed = UpdateFiveGlyphExtraTelop();
        break;
    default:
        completed = 1;
        break;
    }
    if (completed) {
        for (std::int32_t index = 0; index < 8; ++index) {
            if (g_extraTelopSprites[index].icon != -1)
                ReleaseNamedTexture_Wrapper(g_extraTelopSprites[index].icon);
            g_extraTelopSprites[index].icon = -1;
        }
        g_extraTelopDisplayedText = 0;
        if (g_extraTelopMode >= 0)
            RequestFightTelopResume();
        HLib::DestroyTaskInternal(g_extraTelopTask);
        g_extraTelopTask = 0;
    }
}

void PositionExtraTelopGlyphs() {
    const float rows[9] = {0.0f, 240.0f, 340.0f, 340.0f, 340.0f, 340.0f, 340.0f, 340.0f, 340.0f};
    const float spacing = static_cast<float>(640 / g_extraTelopGlyphCount);
    float x = spacing * 0.5f;
    for (std::int32_t index = 0; index < g_extraTelopGlyphCount; ++index) {
        LegacyIconSprite &sprite = g_extraTelopSprites[index];
        sprite.x = x;
        sprite.y = rows[g_extraTelopGlyphCount];
        sprite.scaleY = 1.0f;
        sprite.scaleX = 1.0f;
        x += spacing;
    }
}

void PublishExtraTelopGlyph(std::int32_t index, std::uint32_t colour) {
    const LegacyIconSprite &sprite = g_extraTelopSprites[index];
    if (sprite.icon == -1)
        return;
    LegacySpritePacket packet;
    INIT_LEGACY_SPRITE_PACKET(packet);
    TransformScreenSpace(packet.quad, static_cast<ScreenAlignment>(sprite.alignment), static_cast<std::int32_t>(sprite.x), static_cast<std::int32_t>(sprite.y),
        sprite.width, sprite.height, sprite.scaleX, sprite.scaleY, static_cast<std::int32_t>(sprite.rotation));
    packet.quad.flags |= 0x400U;
    packet.colour = colour;
    DrawLegacySpritePacket(packet, static_cast<std::uint32_t>(sprite.icon), sprite.depth);
}

} // namespace

std::int32_t ShowBigKanjiText(const char *text) {
    const char *spriteName = 0;
    std::int32_t size = 32;
    std::int32_t index;
    g_extraTelopGlyphCount = static_cast<std::int32_t>(std::strlen(text) >> 1);
    if (g_extraTelopDisplayedText)
        return 0;
    for (index = 0; extraTelopDefinitions[index].text; ++index) {
        if (!std::strcmp(text, extraTelopDefinitions[index].text)) {
            spriteName = extraTelopDefinitions[index].spriteName;
            size = extraTelopDefinitions[index].glyphSize;
            break;
        }
    }
    for (index = 0; index < g_extraTelopGlyphCount; ++index) {
        LegacyIconSprite &sprite = g_extraTelopSprites[index];
        sprite.alignment = 5;
        sprite.depth = 0.5f;
        sprite.rotation = 0;
        sprite.width = sprite.height = size;
    }
    if (spriteName) {
        std::int32_t handles[8];
        const std::uint32_t bytes = shenOpenFile("sprite", spriteName);
        void *const source = SafeTryLoadFile("sprite", spriteName, SHEN_NAME(TLPF), 0x20000);
        ReadTitleSpriteTextures(source, bytes, handles);
        do {
            HLib::FreeTaskData(source);
            std::strcpy(g_extraTelopText, text);
            g_extraTelopDisplayedText = g_extraTelopText;
        } while (0);
        for (index = 0; index < g_extraTelopGlyphCount; ++index)
            g_extraTelopSprites[index].icon = static_cast<std::int16_t>(handles[index]);
        return 1;
    }
    return 0;
}

void ExtraTelopObjectNullsub() {
}

#endif

} // namespace s2
} // namespace shenmue
