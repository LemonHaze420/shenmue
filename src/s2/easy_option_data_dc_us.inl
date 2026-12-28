EasyOptionLabel easyOptionLabels[18] = {
    {"Dialog/Text", 4},
    {"Sound", 2},
    {"Analog", 2},
    {"Toggle", 2},
    {"Controls", 2},
    {"Shenmue Mode", 4},
    {"Cinema Mode", 4},
    {"Text Mode", 4},
    {"Game Mode", 4},
    {"Mono", 2},
    {"Stereo", 2},
    {"On ", 1},
    {"Off", 1},
    {" : Run ", 4},
    {" : Zoom", 4},
    {"Look", 1},
    {"Move", 1},
    {"Thumb Pad", 4},
};

#if defined(SHENMUE_TARGET_S2_DC_EU)
EasyOptionLabel easyOptionLabelsDE[18] = {
    {"Dialog/Text", 4},
    {"Sound", 2},
    {"Analog-Stick", 4},
    {"Tastenbelegung", 4},
    {"", 1},
    {"Shenmue-Modus", 4},
    {"Kino-Modus", 4},
    {"Text-Modus", 4},
    {"Spiel-Modus", 4},
    {"Mono", 2},
    {"Stereo", 2},
    {"On ", 1},
    {"Off", 1},
    {"  Laufen", 2},
    {"  Zoom", 2},
    {"Schauen", 4},
    {"Bewegen", 4},
    {"", 1},
};

EasyOptionLabel easyOptionLabelsFR[18] = {
    {"Voix/Texte", 4},
    {"Son", 2},
    {"Stick", 2},
    {"Changer", 2},
    {"boutons", 2},
    {"Mode Shenmue", 4},
    {"Mode Cin\245\341ma", 4},
    {"Mode Texte", 4},
    {"Mode Jeu", 4},
    {"Mono", 2},
    {"St\245\341r\245\341o", 2},
    {"On ", 1},
    {"Off", 1},
    {"  Courir", 4},
    {"  Zoom", 4},
    {"Regarder", 4},
    {"Bouger", 4},
    {"analogique", 4},
};

EasyOptionLabel easyOptionLabelsES[18] = {
    {"Di\245\336logo/Texto", 4},
    {"Sonido", 2},
    {"Bot\245\342n", 2},
    {"Conf. mandos.", 4},
    {"", 1},
    {"Modo Shenmu", 4},
    {"Modo Cine", 4},
    {"Modo Texto", 4},
    {"Modo Juego", 4},
    {"Mono", 2},
    {"Est\245\341reo", 2},
    {"On ", 1},
    {"Off", 1},
    {"  Correr", 4},
    {"  Zoom", 4},
    {"Mirar", 2},
    {"Moverse", 2},
    {"Anal\245\342gico", 4},
};
#endif

#if SHENMUE_S2_GCC295 && defined(SHENMUE_TARGET_S2_DC_EU)
#define EASY_OPTION_SECTION(name) __attribute__((section(name)))
#else
#define EASY_OPTION_SECTION(name)
#endif

const char *easyOptionDescriptions[4] EASY_OPTION_SECTION(".data.dialogue") = {
    "Play using dialog only.",
    "Play using both dialog and text.",
    "Text is displayed when skip is used.",
    "Play using text only.",
};
#if defined(SHENMUE_TARGET_S2_DC_EU)
const char *easyOptionDescriptionsDE[4] EASY_OPTION_SECTION(".data.dialogue") = {
    "Nur mit Dialog spielen.",
    "Mit Dialog und Text spielen.",
    "Text bei \245\304berspringen des Dialogs.",
    "Spiele nur mit Text.",
};
const char *easyOptionDescriptionsFR[4] EASY_OPTION_SECTION(".data.dialogue") = {
    "Lecture avec les voix seules.",
    "Lecture avec voix et sous-titres.",
    "Pour les sous-titres, utiliser |Saut|.",
    "Lecture avec les sous-titres seulement.",
};
const char *easyOptionDescriptionsES[4] EASY_OPTION_SECTION(".data.dialogue") = {
    "Juega s\245\342lo con di\245\336logos.",
    "Juega con di\245\336logos y texto.",
    "Texto sale cuando se salte el di\245\336logo.",
    "Juega usando s\245\342lo texto.",
};
#endif

const char *easyOptionDescriptionLines[6] EASY_OPTION_SECTION(".data.help") = {
    "Toggle the sound setting ", "between stereo or mono.",
    "Toggle the setting of", "the Analog Thumb Pad.",
    "Toggle the Run and Zoom ", "control buttons.",
};
#if defined(SHENMUE_TARGET_S2_DC_EU)
const char *easyOptionDescriptionLinesDE[6] EASY_OPTION_SECTION(".data.help") = {
    "Einstellung zwischen", "Stereo und Mono umschalten.",
    "Einstellung des", "Analog-Sticks umschalten.",
    "Laufen/Zoom", "Tasten f\245\305r Laufen und Zoom umbelegen.",
};
const char *easyOptionDescriptionLinesFR[6] EASY_OPTION_SECTION(".data.help") = {
    "Son mono ou st\245\341r\245\341o.", "",
    "Changer la configuration", "du stick analogique.",
    "\245\273changer  |Courir| et  |Zoom|.", "",
};
const char *easyOptionDescriptionLinesES[6] EASY_OPTION_SECTION(".data.help") = {
    "Selecciona est\245\341reo o mono.", "",
    "Configura el bot\245\342n anal\245\342gico.", "",
    "Configura los botones del mando", "para Correr y Zoom.",
};
#endif

#undef EASY_OPTION_SECTION
