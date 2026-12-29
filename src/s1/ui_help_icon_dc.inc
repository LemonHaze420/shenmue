if (helpIconCount <= 9) {
#if defined(SHENMUE_S1_SHC)
#define HELP_ICON (helpIcons[helpIconCount])
#else
    HelpTextIcon *entry = &helpIcons[helpIconCount];
#define HELP_ICON (*entry)
#endif
    HELP_ICON.line = ((int8_t)(helpLine / 2));
    HELP_ICON.column = ((int8_t)(helpLength + helpColumnOffset));
    switch (icon) {
    case 'S':
        HELP_ICON.id = 8;
#if defined(HELP_MULTIBYTE)
        *cursor++ = ' ';
        *cursor++ = ' ';
        helpLength += 2;
#else
        helpText[helpLength++] = ' ';
        helpText[helpLength++] = ' ';
#endif
        break;
    case 'A':
        HELP_ICON.id = 2;
        break;
    case 'B':
        HELP_ICON.id = 3;
        break;
    case 'X':
        HELP_ICON.id = 4;
        break;
    case 'Y':
        HELP_ICON.id = 5;
        break;
    case 'L':
        HELP_ICON.id = 6;
        break;
    case 'R':
        HELP_ICON.id = 7;
        break;
    case 'N':
        HELP_ICON.id = 1;
        break;
    case 'C':
        HELP_ICON.id = 0;
        break;
    case 'V':
        HELP_ICON.id = 9;
        break;
    case 'T':
        HELP_ICON.id = 10;
#if defined(HELP_MULTIBYTE)
        *cursor++ = ' ';
        *cursor++ = ' ';
        *cursor++ = ' ';
        helpLength += 3;
#else
        helpText[helpLength++] = ' ';
        helpText[helpLength++] = ' ';
        helpText[helpLength++] = ' ';
#endif
        break;
    case 'W':
#if defined(SHENMUE_S1_SHC)
        HELP_ICON.id = GetDefaultTriggerLayout() ? 7 : 6;
#else
        HELP_ICON.id = g_playerStats.settingsFlags & 0x40U ? 7 : 6;
#endif
        break;
    case 'Z':
#if defined(SHENMUE_S1_SHC)
        HELP_ICON.id = GetDefaultTriggerLayout() ? 6 : 7;
#else
        HELP_ICON.id = g_playerStats.settingsFlags & 0x40U ? 6 : 7;
#endif
        break;
    default:
        HELP_ICON.id = -1;
        break;
    }
    if (HELP_ICON.id >= 0)
        ++helpIconCount;
#undef HELP_ICON
}
