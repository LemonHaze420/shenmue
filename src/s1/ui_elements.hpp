#pragma once

#include <cstdint>

namespace shenmue::s1 {

enum UIElement : std::int32_t {
    kUiNotebookPages = 1,
    kUiScreenFade = 2,
    kUiGameTraining = 3,
    kUiMainMenu = 4,
    kUiGameHudPractice = 5,
    kUiGameMenu = 6,
    kUiGameMenuBackground = 7,
    kUiSharedItems = 8,
    kUiSubMenuItems = 9,
    kUiSubMenuCollection = 10,
    kUiSubMenuGacha = 11,
    kUiSubMenuCassettes = 12,
    kUiSubMenuScrolls = 15,
    kUiSubMenuMoves = 16,
    kUiSubMenuOptions = 17,
    kUiSubMenuOptionsAudio = 18,
    kUiSubMenuOptionsControls = 19,
    kUiSubMenuOptionsGraphics = 20,
    kMainMenuWheelElement = 27,
    kUiGameHudWatch = 34,
    kUiGameHudGauge = 35,
    kUiGameMessage = 38,
    kUiActionSelector = 39,
    kUiMoveLearned = 43,
    kUiGameQte = 52,
    kUiLoadSave = 55,
    kUiYesNoPrompt = 56,
    kUiGameMenuInformationBar = 57,
    kUiSubtitles = 58,
    kUiSplash = 59,
    kUiPressStart = 60,
    kUiGameHudBattery = 62,
    kUiPlatformIcons = 63,
    kUi70ManBattle = 64,
    kUiGameHud = 65,
    kUiGameHudRace = 66,
    kQteMinigameUiElement = 68,
    kUiHelp = 69,
    kUiWristwatchOverlay = 70,
    kUiVfGameOver = 72,
    kUiCinemaBars = 73,
    kUiGameHudSkip = 74,
    kUiHelpNew = 76,
    kUiCredits = 77,
    kLoadScreenElement = 78
};

}
