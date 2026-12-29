#if defined(HELP_MULTIBYTE)
typedef int32_t HelpRunIndex;
#define END_HELP_TEXT() (*cursor = 0)
#elif defined(SHENMUE_S1_SHC)
typedef int16_t HelpRunIndex;
#define END_HELP_TEXT() (helpText[helpLength] = 0)
#endif

#if defined(SHENMUE_S1_SHC)
#define AllocateHelpRun(index) do { \
    HelpRunIndex last; \
    END_HELP_TEXT(); \
    last = helpLengths[index] = (int16_t)(helpLength - 1); \
    if (last >= 0) { \
        helpSurfaces[index] = (int16_t)WIND_CreateLeftAlignedTextSurface( \
            ((const MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->windTask, \
            helpText, helpRunWidths[last], 0xffff, 0xf000, 0); \
    } \
} while (0)
#else
static void AllocateHelpRun(int32_t index) {
    int16_t last;
    helpText[helpLength] = '\0';
    last = ((int16_t)(helpLength - 1));
    helpLengths[index] = last;
    if (last >= 0) {
        const MapControlData *const map = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
        helpSurfaces[index] = ((int16_t)(WIND_CreateTextSurface(map->windTask, helpText, helpRunWidths[last], 0xffff, -4096, 0, 0)));
    }
}
#endif

#if !defined(HELP_MULTIBYTE)
void UI_HELPMeasureText(const char *text) {
    int32_t spaces = 0;
    char character = *text++;
    while (character) {
        if (character == '%' || character == '@') {
            if (character == '@')
                ++text;
            if (helpRunLength)
                helpTextWidth += helpRunWidths[helpRunLength - 1];
            helpRunLength = 0;
        } else if (character == '^') {
            ++text;
            spaces = 3;
        } else if (helpRunLength < 36) {
            ++helpRunLength;
        } else {
            helpTextWidth += helpRunWidths[helpRunLength - 1];
            helpRunLength = 0;
        }
        if (spaces > 0) {
            character = ' ';
            --spaces;
        } else {
            character = *text++;
        }
    }
}

#if defined(SHENMUE_S1_SHC)
#pragma inline(AppendHelpIcon)
#endif
static void AppendHelpIcon(char icon) {
#include "s1/ui_help_icon_dc.inc"
}
#endif

void UI_HELPFormatText(const char *text) {
    int32_t spaces = 0;
#if defined(HELP_MULTIBYTE)
    char *cursor = helpText;
#endif
    char character = *text++;
    while (character) {
#if defined(SHENMUE_S1_SHC)
        switch (character) {
        case '%':
            AllocateHelpRun(helpLine + helpColumn);
            helpLine = ((int8_t)(helpLine + 2));
            helpTabs[helpLine] = 0;
            helpLength = 0;
            helpColumn = 0;
            helpColumnOffset = helpColumnOffsets[0];
#if defined(HELP_MULTIBYTE)
            cursor = helpText;
#endif
            break;
        case '@':
#if defined(HELP_MULTIBYTE)
            if (helpColumn) {
                ++helpColumn;
            } else {
#else
            if (!helpColumn) {
#endif
                int16_t tab;
                if (helpLength) {
                    AllocateHelpRun(helpLine);
                    helpColumn = ((int8_t)(helpColumn + 1));
                    helpLength = 0;
#if defined(HELP_MULTIBYTE)
                    cursor = helpText;
#endif
                }
                tab = ((int16_t)(*text++ - '0'));
                helpTabs[helpLine + helpColumn] = tab;
                helpColumnOffset = helpColumnOffsets[tab];
#if !defined(HELP_MULTIBYTE)
            } else {
                helpColumn = ((int8_t)(helpColumn + 1));
#endif
            }
            break;
        case '^':
#if defined(HELP_MULTIBYTE)
            {
                const char icon = *text++;
#include "s1/ui_help_icon_dc.inc"
            }
#else
            AppendHelpIcon(*text++);
#endif
            spaces = 3;
            break;
        default:
#if defined(HELP_MULTIBYTE)
            if (helpLength >= 36) {
                if (helpColumn) {
                    ++helpColumn;
                    break;
                }
                AllocateHelpRun(helpLine);
                ++helpColumn;
                helpLength = 0;
                helpTabs[helpLine + helpColumn] = 2;
                helpColumnOffset = helpColumnOffsets[2];
                cursor = helpText;
            }
            *cursor++ = character;
            if (IsEucJpLeadByte(character))
                *cursor++ = *text++;
            ++helpLength;
#else
            if (helpLength < 36) {
                helpText[helpLength++] = character;
            } else if (helpColumn) {
                helpColumn = ((int8_t)(helpColumn + 1));
            } else {
                AllocateHelpRun(helpLine);
                helpColumn = ((int8_t)(helpColumn + 1));
                helpText[0] = character;
                helpLength = 1;
                helpTabs[helpLine + helpColumn] = 2;
                helpColumnOffset = helpColumnOffsets[2];
            }
#endif
            break;
        }
#else
        if (character == '%') {
            AllocateHelpRun(helpLine + helpColumn);
            helpLine = ((int8_t)(helpLine + 2));
            helpTabs[helpLine] = 0;
            helpLength = 0;
            helpColumn = 0;
            helpColumnOffset = 0;
        } else if (character == '@') {
            if (!helpColumn) {
                int16_t tab;
                if (helpLength) {
                    AllocateHelpRun(helpLine);
                    helpColumn = ((int8_t)(helpColumn + 1));
                    helpLength = 0;
                }
                tab = ((int16_t)(*text++ - '0'));
                helpTabs[helpLine + helpColumn] = tab;
                helpColumnOffset = helpColumnOffsets[tab];
            } else {
                helpColumn = ((int8_t)(helpColumn + 1));
            }
        } else if (character == '^') {
            AppendHelpIcon(*text++);
            spaces = 3;
        } else if (helpLength < 36) {
            helpText[helpLength++] = character;
        } else if (helpColumn) {
            helpColumn = ((int8_t)(helpColumn + 1));
        } else {
            AllocateHelpRun(helpLine);
            helpText[0] = character;
            helpColumn = ((int8_t)(helpColumn + 1));
            helpLength = 1;
            helpTabs[helpLine + helpColumn] = 2;
            helpColumnOffset = 36;
        }
#endif
        if (helpColumn > 1) {
            helpColumn = 1;
            while (*text != '%')
                ++text;
        }
        if (spaces > 0) {
            character = ' ';
            --spaces;
        } else {
            character = *text++;
        }
    }
}
#if defined(SHENMUE_S1_SHC)
#undef AllocateHelpRun
#undef END_HELP_TEXT
#endif

#if defined(HELP_MULTIBYTE)
void UI_HELPMeasureText(const char *text) {
    int32_t spaces = 0;
    char character = *text++;
    while (character) {
        switch (character) {
        case '%':
            if (helpRunLength)
                helpTextWidth += helpRunWidths[helpRunLength - 1];
            helpRunLength = 0;
            break;
        case '@':
            ++text;
            if (helpRunLength)
                helpTextWidth += helpRunWidths[helpRunLength - 1];
            helpRunLength = 0;
            break;
        case '^':
            ++text;
            spaces = 3;
            break;
        default:
            if (helpRunLength < 36) {
                ++helpRunLength;
            } else {
                helpTextWidth += helpRunWidths[helpRunLength - 1];
                helpRunLength = 0;
            }
            if (IsEucJpLeadByte(character))
                ++text;
            break;
        }
        if (spaces > 0) {
            character = ' ';
            --spaces;
        } else {
            character = *text++;
        }
    }
}
#endif
