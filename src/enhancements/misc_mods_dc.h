#pragma once
#if defined(SHENMUE_S1_SHC) || defined(SHENMUE_DC_HOST_S1)
#include "shenmue_dc.h"
#else
#include "shenmue.h"
#endif

#ifndef SHENMUE_DC_MODS
#define SHENMUE_DC_MODS 0
#endif

#if SHENMUE_DC_MODS
#define SHENMUE_ENHANCEMENT_MISC_MODS_TIME 1
#define SHENMUE_ENHANCEMENT_MISC_MODS_BEDTIME 1
#define SHENMUE_ENHANCEMENT_MISC_MODS_QTE 1
#define SHENMUE_ENHANCEMENT_MISC_MODS_HUD 1
#define SHENMUE_ENHANCEMENT_HIDE_CLOCK_UI 1
#define SHENMUE_ENHANCEMENT_HIDE_ACTION_SELECTOR_UI 1
#define SHENMUE_ENHANCEMENT_MINIMAL_UI 1
#if SHENMUE_IS_S1
#define SHENMUE_ENHANCEMENT_ALWAYS_ALLOWED_70MB 1
#define SHENMUE_ENHANCEMENT_MISC_MODS_WEATHER 1
#define SHENMUE_ENHANCEMENT_MISC_MODS_SKIP_CUTSCENES 1
#define SHENMUE_ENHANCEMENT_MISC_MODS_FIGHT_STAMINA 1
#define SHENMUE_ENHANCEMENT_MISC_MODS_SHADOWS 1
#else
#define SHENMUE_ENHANCEMENT_MISC_MODS_SUN 1
#endif

#if defined(SHENMUE_S1_SHC)
#include "misc_mods_defaults.h"
#endif

#ifdef __cplusplus
extern "C" {
#endif

typedef enum ModId {
#define SHEN_MOD(id, kind, category, key, label, description, initial, minimum, maximum) Mod_##id,
#include "enhancements/misc_mods.def"
#undef SHEN_MOD
    Mod_Count
} ModId;

extern int g_modValues[Mod_Count];

#define MOD_VALUE(id) (g_modValues[Mod_##id])
#define MOD_ENABLED(id) (g_modValues[Mod_##id] != 0)
#define MOD_CLOCK_HIDDEN() (MOD_ENABLED(HideClockUi) || MOD_ENABLED(MinimalUi))
#define MOD_ACTION_SELECTOR_HIDDEN() (MOD_ENABLED(HideActionSelectorUi) || MOD_ENABLED(MinimalUi))

#define MOD_BEDTIME_ENABLED() (!MOD_ENABLED(NoBedtime))
#if SHENMUE_IS_S1
#define MOD_SHADOW_MODE(mode) GetModShadowMode(mode)
int GetModShadowMode(int mode);
#endif

#define MODS_ENTRY_LABEL "Mods"
#define MODS_ENTRY_HELP "Turn optional changes on or off."
#define MODS_ROWS 6
#define MODS_LINES 3

enum {
    ModButton_Back = 0x200,
    ModButton_Accept = 0x400,
    ModButton_Up = 0x1000,
    ModButton_Down = 0x2000,
    ModButton_Left = 0x4000,
    ModButton_Right = 0x8000
};

enum { ModSound_Move = 0x200ab, ModSound_Change = 0x500ab, ModSound_Close = 0x900ab };

void ModsMenu_Open(void);
int ModsMenu_Update(unsigned int pressed, unsigned int repeated);
void ModsMenu_Draw(void);
void ModsMenu_Close(void);
int ModsMenu_IsOpen(void);

int ModsMenu_CreateText(const char *text, int width);
void ModsMenu_FreeText(int texture);
void ModsMenu_DrawText(int texture, int width, float x, float y, float scale);
void ModsMenu_DrawBox(float x, float y, int width, int height, int selected);
void ModsMenu_FillBox(float x, float y, int width, int height, unsigned int fill, unsigned int border);
void ModsMenu_DrawBackground(void);
void ModsMenu_PlaySound(int command);
float ModsMenu_TimeStep(float step);
int ModsMenu_HandleOption(int lastRow, unsigned int pressed, unsigned int repeated);
int ModsMenu_EntrySelected(void);
void ModsMenu_ResetEntry(void);

#if SHENMUE_IS_S2
void ModsMenu_LoadEntry(void);
void ModsMenu_ReleaseEntry(void);
void ModsMenu_DrawEntryLabel(float x, float y);
void ModsMenu_DrawEntryHelp(float x, float y);
#endif

#ifdef __cplusplus
}
#endif
#else
#define MOD_BEDTIME_ENABLED() 1
#define MOD_SHADOW_MODE(mode) mode
#endif
