#include "s2/easy_option_state_dc.hpp"

#if SHENMUE_IS_DC && SHENMUE_IS_S2
#include "s2/ui_state_dc.hpp"
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#include "s2/npc_data_dc.hpp"
#endif

namespace shenmue {
namespace s2 {

EasyOptionState g_easyOptionState;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
std::uint32_t g_easyOptionPreviousNpcState = 0;
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
// @verified - d
void SetNewEasyOptionState(std::int32_t mode) {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    g_easyOptionState.active = 1;
    g_easyOptionState.mode = static_cast<std::uint8_t>(mode);
#else
    g_easyOptionState.active = 6;
    g_easyOptionState.mode = static_cast<std::uint8_t>(mode);
    g_easyOptionPreviousNpcState = GetNpcNewLoadState();
    EV_NPC_NewLoadSw(0);
    EV_ResetFreeTalkFlags();
#endif
    icsToggleIconState(7, 1);
}
#endif

// @verified - d
std::int32_t IsEasyOptionActive() {
    if (g_easyOptionState.active)
        return 1;
    return 0;
}

} // namespace s2
} // namespace shenmue

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
#include "s2/easy_option_data_dc.hpp"
#if defined(SHENMUE_TARGET_S2_DC_EU)
#include "s2/frame_dc.hpp"
#endif
#include "platform/dc/mt7.hpp"
#include "s2/pad_control_dc.hpp"
#include "s2/legacy_sprite_dc.hpp"
#include "s2/window.hpp"
#include "s2/texture_dc.hpp"
#include "s2/player_config_dc.hpp"
#include "s2/sound_dc.hpp"
#include "s2/sound_program.hpp"
#include "s2/help_icon_dc.hpp"
#include "s2/npc_data_dc.hpp"
#include "s2/date_time.hpp"
#include "s2/pause.hpp"
#include "s2/story_state.hpp"
#include "s2/hand_dc.hpp"
#include "s2/math.hpp"
#include "s2/face_controller_dc.hpp"
#include "enhancements/misc_mods_dc.h"
#include <cstring>
extern "C" void njPolygonCullingMode(int mode);

namespace shenmue {
namespace s2 {
#if defined(SHENMUE_TARGET_S2_DC_US) || defined(SHENMUE_TARGET_S2_DC_EU)
static const std::int32_t easyOptionFontMode = 0;
static const std::int32_t easyOptionDescriptionWidth = 1024;
#else
static const std::int32_t easyOptionFontMode = 1;
static const std::int32_t easyOptionDescriptionWidth = 512;
#endif
static std::int8_t easyOptionDraft[4] = {};
struct EasyOptionPadControls {
    PadControlEntry *previous;
    PadControlEntry *current;
};
static EasyOptionPadControls easyOptionPadControls = {};
static std::int16_t easyOptionLabelTextures[18] = {}, easyOptionDescriptionTextures[2] = {}, easyOptionPulse = 0, easyOptionPulseStep = 0;
static std::uint32_t easyOptionPreviousNpcState = 0;
static ItemEffectPosition easyOptionPosition = {};
static LegacyIconSprite easyOptionTextSprite = {}, easyOptionButtonSprite = {};
static EasyOptionCaption easyOptionValueCaption = {8, -1, 2, 300, 0, 0, 0};
static EasyOptionCaption easyOptionDescriptionCaption = {0, -1, 0, 184, 280, 1, 0};
void ReleaseNamedTexture_Wrapper(std::int32_t index);

// @verified - d
static void ReleaseEasyOptionDescriptions() {
    std::int16_t *textures = easyOptionDescriptionTextures;
    for (std::int32_t index = 0; index < 2; ++index) {
        if (textures[index] != -1)
            ReleaseNamedTexture_Wrapper(textures[index]);
        textures[index] = -1;
    }
}

// @verified - d
static void ReleaseEasyOptionLabels() {
    std::int16_t *textures = easyOptionLabelTextures;
    for (std::int32_t index = 0; index < 18; ++index) {
        if (textures[index] != -1)
            ReleaseNamedTexture_Wrapper(textures[index]);
        textures[index] = -1;
    }
}

// @verified - d
static void ReleaseEasyOptionTextures() {
#if SHENMUE_DC_MODS
    ModsMenu_ReleaseEntry();
#endif
    ReleaseEasyOptionDescriptions();
    ReleaseEasyOptionLabels();
}

// @verified - d
static void LoadEasyOptionLabels() {
    for (std::int32_t index = 0; index < 18; ++index) {
#if defined(SHENMUE_TARGET_S2_DC_EU)
        const std::int32_t width = easyOptionLabelLanguages[GetGameLanguage()][index].width * 64;
#else
        const std::int32_t width = easyOptionLabels[index].width * 64;
#endif
        TextureChunk *const ptx = SetupPtxTexture(width, SHEN_NAME4('E', 'Z', '0', '0'), (index + 0x30) << 24 | SHEN_NAME4('E', 'Z', '1', 0));
        if (ptx) {
#if defined(SHENMUE_TARGET_S2_DC_EU)
            const std::int32_t textWidth = easyOptionLabelLanguages[GetGameLanguage()][index].width * 64;
            RasterizeWindowTextLine4bpp(reinterpret_cast<std::byte *>(ptx + 1), textWidth,
                easyOptionLabelLanguages[GetGameLanguage()][index].text, easyOptionFontMode, 1);
#else
            RasterizeWindowTextLine4bpp(reinterpret_cast<std::byte *>(ptx + 1), easyOptionLabels[index].width * 64,
                easyOptionLabels[index].text, easyOptionFontMode, 1);
#endif
            easyOptionLabelTextures[index] = static_cast<std::int16_t>(LoadAndFindTEXN_Wrapper(ptx));
        }
    }
}

static void RefreshEasyOptionDescriptions();

static void ReloadEasyOptionTextures() {
    ReleaseEasyOptionTextures();
    LoadEasyOptionLabels();
    RefreshEasyOptionDescriptions();
#if SHENMUE_DC_MODS
    ModsMenu_LoadEntry();
#endif
}

static void RefreshEasyOptionDescriptions() {
    const std::int8_t row = g_easyOptionState.selectedRow;
    std::int16_t *textures = easyOptionDescriptionTextures;
    ReleaseEasyOptionDescriptions();
    if (row) {
#if defined(SHENMUE_TARGET_S2_DC_EU)
        const char *const *text = easyOptionHelpLanguages[GetGameLanguage()] + (row - 1) * 2;
#else
        const char *const *text = easyOptionDescriptionLines + (row - 1) * 2;
#endif
        for (std::int32_t index = 0; index <= 1; ++index) {
            TextureChunk *const ptx = SetupPtxTexture(easyOptionDescriptionWidth, SHEN_NAME4('E', 'Z', 'E', 'X'),
                (index + 0x30U) << 24U | SHEN_NAME4('E', 'Z', '1', 0));
            if (ptx) {
                RasterizeWindowTextLine4bpp(reinterpret_cast<std::byte *>(ptx + 1), easyOptionDescriptionWidth, text[index], easyOptionFontMode, 1);
                textures[index] = static_cast<std::int16_t>(LoadAndFindTEXN_Wrapper(ptx));
            }
        }
    } else {
        const std::int8_t *indices = easyOptionDialogueDescriptionIndices[easyOptionDraft[0]];
#if defined(SHENMUE_TARGET_S2_DC_EU)
        GetGameLanguage();
#endif
        for (std::int32_t index = 0; index <= 1; ++index) {
            const char *text = easyOptionSkipText;
            if (indices[index] != -1) {
#if defined(SHENMUE_TARGET_S2_DC_EU)
                const std::int32_t language = GetGameLanguage();
                text = easyOptionDialogueLanguages[language][indices[index]];
#else
                text = easyOptionDescriptions[indices[index]];
#endif
            }
            TextureChunk *const ptx = SetupPtxTexture(easyOptionDescriptionWidth, SHEN_NAME4('E', 'Z', 'E', 'X'),
                (index + 0x30U) << 24U | SHEN_NAME4('E', 'Z', '1', 0));
            if (ptx) {
                RasterizeWindowTextLine4bpp(reinterpret_cast<std::byte *>(ptx + 1), easyOptionDescriptionWidth, text, easyOptionFontMode, 1);
                textures[index] = static_cast<std::int16_t>(LoadAndFindTEXN_Wrapper(ptx));
            }
        }
    }
}

// @verified - d
static void RefreshEasyOptionDialogueCaption() {
    easyOptionValueCaption.first = static_cast<std::int8_t>(easyOptionDialogueLabels[easyOptionDraft[0]]);
    easyOptionDescriptionCaption.first = 1;
    easyOptionDescriptionCaption.second = 1;
    if (!g_easyOptionState.selectedRow && easyOptionDraft[0] != 1)
        easyOptionDescriptionCaption.second = -1;
}

// @verified - d
static void ReadEasyOptionConfiguration() {
    easyOptionDraft[0] = static_cast<std::uint8_t>(GetS2DialogueMode());
    easyOptionDraft[1] = static_cast<std::uint8_t>(GetSystemAudioOutputMode());
    easyOptionDraft[2] = static_cast<std::uint8_t>(GetS2ControlMode());
    easyOptionDraft[3] = GetNormalTriggerMapping() == 0;
}

// @verified - d
static void ApplyEasyOptionConfiguration() {
    ApplyS2DialogueMode(static_cast<std::uint8_t>(easyOptionDraft[0]));
    SetSystemAudioOutputMode(easyOptionDraft[1]);
    ApplyS2ControlMode(easyOptionDraft[2]);
    SetNormalTriggerMapping(easyOptionDraft[3] == 0);
}

// @verified - d
static std::int32_t IsEasyOptionCaptionSelected(std::int32_t condition, std::int32_t value) {
    if (condition == 0)
        return 1;
    else if (condition == 1)
        return 0;
    else if (condition == 2) {
#if SHENMUE_DC_MODS
        if (ModsMenu_EntrySelected())
            return 0;
#endif
        if (g_easyOptionState.selectedRow != value)
            return 0;
        return 1;
    } else {
        if (easyOptionDraft[condition - 3] != value)
            return 0;
        return 1;
    }
}

// @verified - d
static void DrawEasyOptionFrame(const Vector2 &position, const EasyOptionCaption &caption) {
    std::uint32_t colour, border;
    if (IsEasyOptionCaptionSelected(caption.condition, caption.value)) {
        const std::int32_t pulse = easyOptionPulse << 16;
        colour = pulse | 0xbf000000U;
        border = 0xff650000U;
    } else {
        colour = 0xbf000020U;
        border = 0xff000065U;
    }
    shenSubmitQuadsUI(position.x, position.y, colour, border, easyOptionBoxSizes[caption.size][0], easyOptionBoxSizes[caption.size][1], 3.0f);
}

static void DrawEasyOptionTextSprite(const LegacyIconSprite &sprite) {
    if (static_cast<std::int16_t>(sprite.icon) >= 0)
        PrepareDrawTextureWithMode(sprite);
}

// @verified - d
static void DrawEasyOptionCaption(const EasyOptionCaption &caption, const Vector2 &origin) {
    LegacyIconSprite *sprite = &easyOptionTextSprite;
    sprite->x = static_cast<float>(caption.x) + origin.x;
    sprite->y = static_cast<float>(caption.y) + origin.y;
    if (caption.first >= 0 && caption.second >= 0)
        sprite->y = static_cast<float>(caption.y - 20) + origin.y;
    for (std::int32_t index = 0; index < 2; ++index) {
        const std::int8_t label = (&caption.first)[index];
        if (label >= 0) {
#if defined(SHENMUE_TARGET_S2_DC_EU)
            sprite->width = easyOptionLabelLanguages[GetGameLanguage()][label].width * 64;
#else
            sprite->width = easyOptionLabels[label].width * 64;
#endif
            sprite->icon = static_cast<std::uint16_t>(easyOptionLabelTextures[label]);
            DrawEasyOptionTextSprite(*sprite);
            sprite->y += 40.0f;
        }
    }
}

// @verified - d
static void DrawEasyOptionBox(const EasyOptionCaption &caption, const Vector2 &origin) {
    Vector2 position;
    position.x = static_cast<float>(caption.x) + origin.x;
    position.y = static_cast<float>(caption.y) + origin.y;
    DrawEasyOptionFrame(position, caption);
    DrawEasyOptionCaption(caption, origin);
}

static void DrawEasyOptionDescriptionText(const EasyOptionCaption &caption, const Vector2 &origin);

// @verified - d
static void DrawEasyOptionDescriptions(const EasyOptionCaption &caption, const Vector2 &origin) {
    Vector2 position;
    position.x = static_cast<float>(caption.x) + origin.x;
    position.y = static_cast<float>(caption.y) + origin.y;
    DrawEasyOptionFrame(position, caption);
    DrawEasyOptionDescriptionText(caption, origin);
}

static void DrawEasyOptionDescriptionText(const EasyOptionCaption &caption, const Vector2 &origin) {
    LegacyIconSprite *sprite = &easyOptionTextSprite;
    sprite->x = static_cast<float>(caption.x) + origin.x;
    sprite->y = static_cast<float>(caption.y - 20) + origin.y;
    sprite->width = easyOptionDescriptionWidth;
    for (std::int32_t index = 0; index < 2; ++index) {
        sprite->icon = static_cast<std::uint16_t>(easyOptionDescriptionTextures[index]);
        if ((&caption.first)[index] >= 0) {
            DrawEasyOptionTextSprite(*sprite);
            sprite->y += 40.0f;
        }
    }
}

// @verified - d
static void DrawEasyOptionArrow(std::int16_t x, std::int16_t y, std::int32_t left) {
#if defined(SHENMUE_TARGET_S2_DC_EU)
    if (!g_renderCallbackState)
        return;
#endif
    NJS_POLYGON_VTX vertices[4];
    std::int32_t count;
    NJS_POLYGON_VTX *vertex = vertices;
    for (count = 4; count != 0; --count) {
        vertex->z = 0.009708738f;
        const std::int16_t intensity = *static_cast<volatile std::int16_t *>(&easyOptionPulse) + 51;
        vertex->col = (static_cast<std::uint32_t>(intensity) << 16) | 0xbf000000U;
        ++vertex;
    }
    NJS_POLYGON_VTX *centre;
    if (left) {
        centre = vertices;
        vertex = vertices + 1;
    } else {
        centre = vertices + 1;
        vertex = vertices;
    }
    vertices[0].x = vertices[2].x = static_cast<float>(x - 16);
    vertices[1].x = vertices[3].x = static_cast<float>(x + 16);
    centre[0].y = static_cast<float>(y);
    centre[2].y = static_cast<float>(y);
    vertex[0].y = static_cast<float>(y - 16);
    vertex[2].y = static_cast<float>(y + 16);
    dc::sdk::SetMT7PolygonFogMode(2);
    DrawTranslucentPolygon(4, vertices);
    dc::sdk::SetMT7PolygonFogMode(0);
}

// @verified - d
static void DrawEasyOptionMenu() {
#if SHENMUE_DC_MODS
    if (ModsMenu_IsOpen()) {
        ModsMenu_Draw();
        return;
    }
#endif
    LegacyIconSprite &button = easyOptionButtonSprite;
    easyOptionPulse += easyOptionPulseStep;
    if (easyOptionPulse <= 32)
        easyOptionPulseStep = 2;
    else if (easyOptionPulse > 79)
        easyOptionPulseStep = -2;
#if SHENMUE_DC_MODS
    ModsMenu_DrawBox(easyOptionPosition.x + 184.0f, easyOptionPosition.y + 342.0f, 200, 40, ModsMenu_EntrySelected());
    ModsMenu_DrawEntryLabel(easyOptionPosition.x + 184.0f, easyOptionPosition.y + 342.0f);
    if (ModsMenu_EntrySelected()) {
        Vector2 descriptionPosition;
        descriptionPosition.x = easyOptionPosition.x + 184.0f;
        descriptionPosition.y = easyOptionPosition.y + 280.0f;
        DrawEasyOptionFrame(descriptionPosition, easyOptionDescriptionCaption);
        ModsMenu_DrawEntryHelp(descriptionPosition.x, descriptionPosition.y);
    } else
#endif
    DrawEasyOptionDescriptions(easyOptionDescriptionCaption, reinterpret_cast<const Vector2 &>(easyOptionPosition));
    DrawEasyOptionBox(easyOptionValueCaption, reinterpret_cast<const Vector2 &>(easyOptionPosition));
    DrawEasyOptionArrow(static_cast<std::int16_t>(static_cast<std::int32_t>(static_cast<float>(easyOptionValueCaption.x) + easyOptionPosition.x - 148.0f)),
        static_cast<std::int16_t>(static_cast<std::int32_t>(static_cast<float>(easyOptionValueCaption.y) + easyOptionPosition.y)), 1);
    DrawEasyOptionArrow(static_cast<std::int16_t>(static_cast<std::int32_t>(static_cast<float>(easyOptionValueCaption.x) + easyOptionPosition.x + 148.0f)),
        static_cast<std::int16_t>(static_cast<std::int32_t>(static_cast<float>(easyOptionValueCaption.y) + easyOptionPosition.y)), 0);
    for (std::int32_t index = 0; index < 10; ++index)
        DrawEasyOptionBox(easyOptionCaptions[index], reinterpret_cast<const Vector2 &>(easyOptionPosition));
    DrawMainIconOverlay(0x76000000U, 0.0f);
    button.icon = 0x304;
    button.y = easyOptionPosition.y + 192.0f - 20.0f;
    button.x = easyOptionPosition.x + 200.0f - 48.0f;
    PrepareDrawWithMode(button);
    button.x += 200.0f;
    PrepareDrawWithMode(button);
    button.icon = 0x305;
    button.y += 40.0f;
    button.x = easyOptionPosition.x + 200.0f - 48.0f;
    PrepareDrawWithMode(button);
    button.x += 200.0f;
    PrepareDrawWithMode(button);
}

static void UpdateEasyOptionSelectionInput() {
    EasyOptionState *state = &g_easyOptionState;
    std::int32_t repeated = ctrlGetPadInputBuffer0(easyOptionPadControls.current)->repeatedPresses;
    const std::uint16_t pressed = ctrlGetPadInputBuffer0(easyOptionPadControls.current)->pressedPriority;
#if SHENMUE_DC_MODS
    if (ModsMenu_IsOpen()) {
        ModsMenu_Update(pressed, repeated);
        return;
    }
    if (ModsMenu_HandleOption(state->selectedRow == 3, pressed, repeated))
        return;
#endif
    const std::int8_t previousValue = state->previousValue;
    const std::int8_t previousRow = state->selectedRow;
    state->previousValue = easyOptionDraft[state->selectedRow];
    std::int32_t mask = 3;
    if (state->selectedRow) {
        mask = 1;
        if (state->previousValue)
            repeated &= 0x7fffU;
        else
            repeated &= 0xbfffU;
    }
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (pressed & 0x600U) {
#else
    if (pressed & 0x400U) {
#endif
        state->active = 4;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        ApplyEasyOptionConfiguration();
#endif
        ExecuteAicaCommand(0x900ab, 0, 0);
    } else {
        if (repeated & 0x3000U) {
            if (repeated & 0x1000U) {
                if (--state->selectedRow < 1)
                    state->selectedRow = 0;
            } else if ((repeated & 0x2000U) && ++state->selectedRow > 3)
                state->selectedRow = 3;
            state->previousValue = easyOptionDraft[state->selectedRow];
            if (!state->selectedRow)
                state->previousValue &= 3;
            else
                state->previousValue &= 1;
        } else if (repeated & 0xc000U) {
            if (repeated & 0x4000U)
                --state->previousValue;
            if (repeated & 0x8000U)
                ++state->previousValue;
            state->previousValue &= mask;
        }
        easyOptionDraft[state->selectedRow] = state->previousValue;
    }
    if (((previousRow ^ state->selectedRow) | (previousValue ^ state->previousValue)) != 0) {
        RefreshEasyOptionDialogueCaption();
        RefreshEasyOptionDescriptions();
        ExecuteAicaCommand(0x200ab, 0, 0);
    }
}

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
static void EasyOptionTaskCallback(void *) {
    EasyOptionState *state = &g_easyOptionState;
    if (g_loadingFlag & 2U) {
        if (state->showsOptions)
            DrawEasyOptionMenu();
        return;
    }
    switch (state->active) {
    case 0:
        break;
    case 1:
        if (easyOptionPadControls.current && !IsPadControlEntryBound(easyOptionPadControls.current))
            easyOptionPadControls.previous = BindPadControlEntry(easyOptionPadControls.current);
        state->active = 2;
        state->showsOptions = 1;
        easyOptionPosition.x = -640.0f;
        easyOptionPosition.y = 65.0f;
#if SHENMUE_DC_MODS
        ModsMenu_ResetEntry();
#endif
        ReadEasyOptionConfiguration();
        state->previousValue = easyOptionDraft[state->selectedRow];
        easyOptionPreviousNpcState = GetNpcNewLoadState();
        EV_NPC_NewLoadSw(0);
        EV_ResetFreeTalkFlags();
        RefreshEasyOptionDialogueCaption();
        ReloadEasyOptionTextures();
        if (!state->mode) {
            state->savedHelpVisible = static_cast<std::uint16_t>(GetUiFlag(0));
            state->savedHelpPresent = static_cast<std::uint8_t>(GetUiFlag(1));
            CheckHelpIcon(0x21, 0, CheckHelpIconOp_Set);
            shenSetClockAndCompassRenderTo(1);
        }
        break;
    case 2:
        if (AdvanceIconPosition(&easyOptionPosition, 125.0f))
            state->active = 3;
        break;
    case 3:
        UpdateEasyOptionSelectionInput();
        RequestHelpIconSelection(0x600);
        break;
    case 4:
        if (RetreatIconPosition(&easyOptionPosition, -640.0f)) {
            state->active = 0;
            if (easyOptionPadControls.previous && IsPadControlEntryBound(easyOptionPadControls.current))
                BindPadControlEntry(easyOptionPadControls.previous);
            state->showsOptions = 0;
            ReleaseEasyOptionTextures();
            if (state->mode)
                SetSleepActionIcon(0);
            else {
                CheckHelpIcon(state->savedHelpVisible, 0, CheckHelpIconOp_Set);
                shenSetClockAndCompassRenderTo(0);
            }
            icsToggleIconState(7, 0);
            EV_NPC_NewLoadSw(easyOptionPreviousNpcState);
        }
        break;
    }
    if (state->showsOptions)
        DrawEasyOptionMenu();
}
#else
std::int32_t IsMagicRoomLoadingModels();
std::int32_t IsAirTextureLoading();
struct ConversationBuffer;
void StopConversationBuffers(ConversationBuffer *buffer);
static std::int32_t IsEasyOptionLoadBusy();

static void EasyOptionTaskCallback(void *) {
    EasyOptionState *state = &g_easyOptionState;
    if (g_loadingFlag & 2U) {
        if (state->showsOptions)
            DrawEasyOptionMenu();
        return;
    }
    switch (state->active) {
    case 0:
        break;
    case 6:
        state->active = 7;
        break;
    case 7:
        state->active = 1;
        break;
    case 1:
        if (IsEasyOptionLoadBusy())
            break;
        if (easyOptionPadControls.current && !IsPadControlEntryBound(easyOptionPadControls.current))
            easyOptionPadControls.previous = BindPadControlEntry(easyOptionPadControls.current);
        state->active = 2;
        state->showsOptions = 1;
        easyOptionPosition.x = -640.0f;
        easyOptionPosition.y = 65.0f;
        StopConversationBuffers(0);
        ReadEasyOptionConfiguration();
        state->previousValue = easyOptionDraft[state->selectedRow];
        RefreshEasyOptionDialogueCaption();
        ReloadEasyOptionTextures();
        if (!state->mode) {
            state->savedHelpVisible = static_cast<std::uint16_t>(GetUiFlag(0));
            state->savedHelpPresent = static_cast<std::uint8_t>(GetUiFlag(1));
            CheckHelpIcon(0x21, 0, CheckHelpIconOp_Set);
            shenSetClockAndCompassRenderTo(1);
        }
        break;
    case 2:
        if (AdvanceIconPosition(&easyOptionPosition, 125.0f))
            state->active = 3;
        break;
    case 3:
        UpdateEasyOptionSelectionInput();
        RequestHelpIconSelection(0x400);
        break;
    case 4:
        if (!IsEasyOptionLoadBusy()) {
            ApplyEasyOptionConfiguration();
            state->active = 5;
        }
        break;
    case 5:
        if (RetreatIconPosition(&easyOptionPosition, -640.0f)) {
            state->active = 0;
            if (easyOptionPadControls.previous && IsPadControlEntryBound(easyOptionPadControls.current))
                BindPadControlEntry(easyOptionPadControls.previous);
            state->showsOptions = 0;
            ReleaseEasyOptionTextures();
            if (state->mode)
                SetSleepActionIcon(0);
            else {
                CheckHelpIcon(state->savedHelpVisible, 0, CheckHelpIconOp_Set);
                shenSetClockAndCompassRenderTo(0);
            }
            icsToggleIconState(7, 0);
            EV_NPC_NewLoadSw(g_easyOptionPreviousNpcState);
        }
        break;
    }
    if (state->showsOptions)
        DrawEasyOptionMenu();
}

std::int32_t AbortEasyOptionState(std::int32_t requested) {
    EasyOptionState *state = &g_easyOptionState;
    if (requested && (GetCurrentItemSelectState() & 0x80U)) {
        state->active = 0;
        state->showsOptions = 0;
        ReleaseEasyOptionTextures();
        icsToggleIconState(7, 0);
        EV_NPC_NewLoadSw(g_easyOptionPreviousNpcState);
        if (easyOptionPadControls.previous && IsPadControlEntryBound(easyOptionPadControls.current))
            BindPadControlEntry(easyOptionPadControls.previous);
        shenSetClockAndCompassRenderTo(0);
        return 1;
    }
    return 0;
}

static std::int32_t IsEasyOptionLoadBusy() {
    if (IsMagicRoomLoadingModels())
        return 1;
    if (IsAirTextureLoading())
        return 1;
    return 0;
}
#endif

// @verified - d
static void InitEasyOptionTaskCallback(void *) {
    EasyOptionState *state = &g_easyOptionState;
    easyOptionPadControls.previous = 0;
    easyOptionPadControls.current = 0;
    easyOptionPadControls.current = AllocatePadControlEntry();
    easyOptionPulse = 32;
    easyOptionPulseStep = 2;
    state->selectedRow = 0;
    state->mode = 0;
    state->active = 0;
    state->showsOptions = 0;
    std::int16_t *textures = easyOptionLabelTextures;
    for (std::int32_t index = 0; index < 18; ++index)
        textures[index] = -1;
    textures = easyOptionDescriptionTextures;
    *textures++ = -1;
    *textures = -1;
    easyOptionPosition.x = -50.0f;
    easyOptionPosition.y = 100.0f;
    easyOptionPosition.velocity = 1.0f;
    easyOptionPosition.reservedScale = 0.0f;
    easyOptionPosition.selectedDirection = 4;
    easyOptionPosition.depth = 3.0f;
    easyOptionTextSprite.width = 256;
    easyOptionTextSprite.height = 32;
    easyOptionTextSprite.x = easyOptionPosition.x;
    easyOptionTextSprite.scaleX = 1.0f;
    easyOptionTextSprite.scaleY = 1.0f;
    easyOptionTextSprite.rotation = 0;
    easyOptionTextSprite.depth = 5.0f;
    easyOptionTextSprite.flags = 0;
    easyOptionTextSprite.alignment = 5;
    InitializeLegacyIconSprite(easyOptionButtonSprite);
    easyOptionButtonSprite.depth = 5.0f;
    HLib::SetCurrentTaskTo(EasyOptionTaskCallback);
}

#if SHENMUE_IS_DC && SHENMUE_IS_S2
void SetCachedFacialModelRoot(std::int8_t index, MT7Node *root) {
    facialModelCache[index].model->root = root;
    facialModelCache[index].root = root;
}
#endif

// @verified - d
static void StepDebugTaskCallback(void *) {
    UpdateStepDebugCounters();
}

// @verified - d
void EnqueueESOP() {
    for (std::int32_t index = 0; index < facialModelCacheCount; ++index) {
        std::memcpy(facialModelCache[index].name, facialModelCacheEmptyName, sizeof(facialModelCacheEmptyName));
        facialModelCache[index].references = 0;
        facialModelCache[index].root = 0;
        facialModelCache[index].model = 0;
    }
    InitializeHandWork();
    HLib::EnqueueTaskWithoutParameter(InitEasyOptionTaskCallback, 14, 0, SHEN_NAME(ESOP));
    HLib::EnqueueTaskWithoutParameter(StepDebugTaskCallback, 12, 0, SHEN_NAME(UPDB));
    reinterpret_cast<void (*)()>(StepDebugTaskCallback)();
}

void ClaimCachedFacialModelSlot(const char *name, std::uint8_t index) {
    std::strcpy(facialModelCache[index].name, name);
    facialModelCache[index].references = 1;
}

} // namespace s2
} // namespace shenmue

#endif
