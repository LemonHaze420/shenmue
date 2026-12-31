#include "enhancements/misc_mods_dc.h"

#if SHENMUE_DC_MODS
#include <string.h>

#define MODS_COLUMNS 34
#define MODS_NONE (-1)

enum { ModKind_Toggle, ModKind_List, ModKind_Slider };
enum {
#define SHEN_MOD_CATEGORY(id, label) ModCategory_##id,
#include "enhancements/misc_mods_categories.def"
#undef SHEN_MOD_CATEGORY
    ModCategory_Count
};

static const char *const modCategoryLabels[] = {
#define SHEN_MOD_CATEGORY(id, label) label,
#include "enhancements/misc_mods_categories.def"
#undef SHEN_MOD_CATEGORY
};

typedef struct ModSpec {
    int kind;
    int category;
    const char *label;
    const char *description;
    int minimum;
    int maximum;
} ModSpec;

typedef struct ModRow {
    int item;
    int value;
    int label;
    int number;
    int numberWidth;
} ModRow;

static const ModSpec modSpecs[] = {
#define SHEN_MOD(id, kind, category, key, label, description, initial, minimum, maximum) \
    {ModKind_##kind, ModCategory_##category, label, description, minimum, maximum},
#include "enhancements/misc_mods.def"
#undef SHEN_MOD
};

int g_modValues[Mod_Count] = {
#define SHEN_MOD(id, kind, category, key, label, description, initial, minimum, maximum) \
    SHENMUE_DC_HOST && ModKind_##kind == ModKind_Toggle ? 0 : initial,
#include "enhancements/misc_mods.def"
#undef SHEN_MOD
};

static int modOrder[Mod_Count];
static int modCount;
static int modsEntrySelected;
static int modsPulse = 32;
static int modsPulseStep = 2;
static int modsSelected = 0;
static int modsTop = 0;
static int modsOpen = 0;
static int modsHeader = MODS_NONE;
static int modsLines[MODS_LINES];
static ModRow modsRows[MODS_ROWS];

static void FreeModText(int *texture) {
    if (*texture != MODS_NONE)
        ModsMenu_FreeText(*texture);
    *texture = MODS_NONE;
}

static int ModTextWidth(const char *text) {
    const int needed = (int)strlen(text) * 14;
    int width = 64;
    while (width < needed && width < 512)
        width *= 2;
    return width;
}

static char *AppendModNumber(char *output, int value) {
    char digits[12];
    int count = 0;
    if (value < 0) {
        *output++ = '-';
        value = -value;
    }
    do {
        digits[count++] = (char)('0' + value % 10);
        value /= 10;
    } while (value);
    while (count)
        *output++ = digits[--count];
    *output = 0;
    return output;
}

static void FormatModValue(int id, char *output) {
    if (modSpecs[id].kind == ModKind_Toggle)
        strcpy(output, g_modValues[id] ? "On" : "Off");
    else
        strcpy(AppendModNumber(output, g_modValues[id]), "%");
}

static void SetModValue(int id, int value) {
    if (value < modSpecs[id].minimum)
        value = modSpecs[id].minimum;
    if (value > modSpecs[id].maximum)
        value = modSpecs[id].maximum;
    g_modValues[id] = value;
    if (id == Mod_MinimalUi) {
        MOD_VALUE(HideClockUi) = value;
        MOD_VALUE(HideActionSelectorUi) = value;
    } else {
        MOD_VALUE(MinimalUi) = MOD_VALUE(HideClockUi) && MOD_VALUE(HideActionSelectorUi);
    }
}

static void RefreshModHeader(void) {
    char text[40];
    char *output;
    FreeModText(&modsHeader);
    strcpy(text, "Mods - ");
    strcat(text, modCategoryLabels[modSpecs[modOrder[modsSelected]].category]);
    strcat(text, "  ");
    output = AppendModNumber(text + strlen(text), modsSelected + 1);
    *output++ = '/';
    AppendModNumber(output, modCount);
    modsHeader = ModsMenu_CreateText(text, 512);
}

static void RefreshModDescription(void) {
    const char *text = modSpecs[modOrder[modsSelected]].description;
    char line[MODS_COLUMNS + 1];
    int index;
    for (index = 0; index < MODS_LINES; ++index)
        FreeModText(&modsLines[index]);
    for (index = 0; index < MODS_LINES && *text; ++index) {
        int length = (int)strlen(text);
        if (length > MODS_COLUMNS) {
            length = MODS_COLUMNS;
            while (length && text[length] != ' ')
                --length;
            if (!length)
                length = MODS_COLUMNS;
        }
        memcpy(line, text, (unsigned int)length);
        line[length] = 0;
        modsLines[index] = ModsMenu_CreateText(line, 512);
        text += length;
        while (*text == ' ')
            ++text;
    }
}

static void RefreshModRows(void) {
    int index;
    for (index = 0; index < MODS_ROWS; ++index) {
        ModRow *const row = &modsRows[index];
        const int position = modsTop + index;
        const int item = position < modCount ? modOrder[position] : MODS_NONE;
        if (row->item != item) {
            FreeModText(&row->label);
            FreeModText(&row->number);
            row->item = item;
            if (item != MODS_NONE)
                row->label = ModsMenu_CreateText(modSpecs[item].label, 512);
        }
        if (item != MODS_NONE && (row->number == MODS_NONE || row->value != g_modValues[item])) {
            char text[16];
            FreeModText(&row->number);
            FormatModValue(item, text);
            row->numberWidth = ModTextWidth(text);
            row->number = ModsMenu_CreateText(text, row->numberWidth);
            row->value = g_modValues[item];
        }
    }
}

int ModsMenu_IsOpen(void) {
    return modsOpen;
}

static void BuildModOrder(void) {
    int category;
    int index;
    modCount = 0;
    for (category = 0; category < ModCategory_Count; ++category) {
        for (index = 0; index < Mod_Count; ++index) {
#if SHENMUE_IS_S2
            if (index == Mod_HideQtePrompts && !MOD_ENABLED(QteSuccess))
                continue;
#endif
            if (modSpecs[index].category == category)
                modOrder[modCount++] = index;
        }
    }
}

void ModsMenu_Open(void) {
    int index;
    if (modsOpen)
        return;
    BuildModOrder();
    ModsMenu_PlaySound(ModSound_Close);
    for (index = 0; index < MODS_LINES; ++index)
        modsLines[index] = MODS_NONE;
    for (index = 0; index < MODS_ROWS; ++index) {
        modsRows[index].item = MODS_NONE;
        modsRows[index].label = MODS_NONE;
        modsRows[index].number = MODS_NONE;
    }
    modsHeader = MODS_NONE;
    modsOpen = 1;
    RefreshModHeader();
    RefreshModRows();
    RefreshModDescription();
}

void ModsMenu_Close(void) {
    int index;
    if (!modsOpen)
        return;
    FreeModText(&modsHeader);
    for (index = 0; index < MODS_LINES; ++index)
        FreeModText(&modsLines[index]);
    for (index = 0; index < MODS_ROWS; ++index) {
        FreeModText(&modsRows[index].label);
        FreeModText(&modsRows[index].number);
        modsRows[index].item = MODS_NONE;
    }
    modsOpen = 0;
}

int ModsMenu_Update(unsigned int pressed, unsigned int repeated) {
    int id;
    const ModSpec *spec;
    if (!modsOpen)
        return 0;
    id = modOrder[modsSelected];
    spec = &modSpecs[id];
    if (pressed & ModButton_Back) {
        ModsMenu_PlaySound(ModSound_Close);
        ModsMenu_Close();
        return 1;
    }
    if (repeated & (ModButton_Up | ModButton_Down)) {
        if (repeated & ModButton_Up)
            modsSelected = modsSelected ? modsSelected - 1 : modCount - 1;
        else
            modsSelected = modsSelected + 1 < modCount ? modsSelected + 1 : 0;
        if (modsSelected < modsTop)
            modsTop = modsSelected;
        else if (modsSelected >= modsTop + MODS_ROWS)
            modsTop = modsSelected - MODS_ROWS + 1;
        ModsMenu_PlaySound(ModSound_Move);
        RefreshModHeader();
        RefreshModRows();
        RefreshModDescription();
        return 0;
    }
    if ((repeated & (ModButton_Left | ModButton_Right)) || ((pressed & ModButton_Accept) && spec->kind == ModKind_Toggle)) {
        const int previous = g_modValues[id];
        int value;
        if (spec->kind == ModKind_Toggle)
            value = (repeated & (ModButton_Left | ModButton_Right)) ? (repeated & ModButton_Right) != 0 : !previous;
        else {
            const int step = spec->maximum - spec->minimum > 1000 ? 50 : 10;
            value = previous + ((repeated & ModButton_Right) ? step : -step);
        }
        SetModValue(id, value);
        if (g_modValues[id] != previous) {
            ModsMenu_PlaySound(ModSound_Change);
#if SHENMUE_IS_S2
            if (id == Mod_QteSuccess) {
                BuildModOrder();
                RefreshModHeader();
            }
#endif
            RefreshModRows();
        }
    }
    return 0;
}

float ModsMenu_TimeStep(float step) {
    if (MOD_ENABLED(FreezeTime))
        return 0.0f;
    if (MOD_VALUE(TimeSpeed) == 100)
        return step;
    return step * (float)MOD_VALUE(TimeSpeed) / 100.0f;
}

int ModsMenu_EntrySelected(void) {
    return modsEntrySelected;
}

void ModsMenu_ResetEntry(void) {
    modsEntrySelected = 0;
}

int ModsMenu_HandleOption(int lastRow, unsigned int pressed, unsigned int repeated) {
    if (pressed & ModButton_Back)
        return 0;
    if (modsEntrySelected) {
        if (pressed & ModButton_Accept) {
            ModsMenu_Open();
        } else if (repeated & ModButton_Up) {
            modsEntrySelected = 0;
            ModsMenu_PlaySound(ModSound_Move);
        }
        return 1;
    }
    if (lastRow && !(pressed & ModButton_Accept) && (repeated & ModButton_Down)) {
        modsEntrySelected = 1;
        ModsMenu_PlaySound(ModSound_Move);
        return 1;
    }
    return 0;
}

void ModsMenu_DrawBox(float x, float y, int width, int height, int selected) {
    const unsigned int fill = selected ? ((unsigned int)modsPulse << 16) | 0xbf000000U : 0xbf000020U;
    ModsMenu_FillBox(x, y, width, height, fill, selected ? 0xff650000U : 0xff000065U);
}

void ModsMenu_Draw(void) {
    int index;
    float y = 96.0f;
    if (!modsOpen)
        return;
    if (modsHeader != MODS_NONE)
        ModsMenu_DrawText(modsHeader, 512, 320.0f, 52.0f, 1.0f);
    for (index = 0; index < MODS_ROWS; ++index) {
        const ModRow *const row = &modsRows[index];
        if (row->item != MODS_NONE) {
            ModsMenu_DrawBox(240.0f, y, 392, 38, modsTop + index == modsSelected);
            ModsMenu_DrawBox(520.0f, y, 144, 38, modsTop + index == modsSelected);
            if (row->label != MODS_NONE)
                ModsMenu_DrawText(row->label, 512, 240.0f, y, 1.0f);
            if (row->number != MODS_NONE)
                ModsMenu_DrawText(row->number, row->numberWidth, 520.0f, y, 1.0f);
        }
        y += 42.0f;
    }
    ModsMenu_DrawBox(318.0f, 391.0f, 548, 102, 0);
    y = 361.0f;
    for (index = 0; index < MODS_LINES; ++index) {
        if (modsLines[index] != MODS_NONE)
            ModsMenu_DrawText(modsLines[index], 512, 318.0f, y, 1.0f);
        y += 30.0f;
    }
    modsPulse += modsPulseStep;
    if (modsPulse <= 32 || modsPulse >= 80)
        modsPulseStep = -modsPulseStep;
    ModsMenu_DrawBackground();
}
#endif
