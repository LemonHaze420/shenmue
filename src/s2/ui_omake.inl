namespace ui_detail {
struct OmakeCollectionRuntime {
    CollectionAuthoredLayout layout;
    std::array<UIGrid, 3> grids;
    std::array<std::array<OmakeCollectionRow, 12>, 3> rows;
    std::array<std::int32_t, 3> tabPanels{-1, -1, -1};
    std::int32_t defaultThumbnail{-1};
    UIGridTabSelector tabs{};
    std::int32_t shown{-1}, pointerTab{-1};
    bool bound{}, returnReset{};
    std::array<d3t::UIWindow *, 8> windows{};
    std::array<d3t::UILayoutItem *, 3> layoutItems{};
    std::array<d3t::UILabelWidget *, 3> labels{};
    std::array<UIColourImageWidget *, 12> images{};
    std::array<UIButtonWidget *, 4> buttons{};
    UIGridTemplate rowTemplate{};
};
constexpr std::array<const char *, 8> OMAKE_COLLECTION_WINDOWS{"SMCollection::Tab1Button", "SMCollection::Tab2Button", "SMCollection::Tab3Button",
    "SMCollection::GridHolder", "SMCollection::GridElementParent_#", "SMCollection::GridElement_#", "SMCollection::GridElement_Texture_#",
    "SMCollection::GridElement_Shadow_#"};
constexpr std::array<const char *, 3> OMAKE_COLLECTION_LAYOUT_ITEMS{"SMCollection::GridElementParent_Background_Spacepush",
    "SMCollection::GridElementBackground_Front_Shading", "SMCollection::GridElementBackground_Selected_Spacepush"};
constexpr std::array<const char *, 12> OMAKE_COLLECTION_IMAGES{"SMCollection::Image_Tab_1", "SMCollection::Image_Tab_2", "SMCollection::Image_Tab_3",
    "SMCollection::Button_TextureFront_1", "SMCollection::Button_TextureFront_2", "SMCollection::Button_TextureFront_3", "SMCollection::Image_Thumbnail",
    "SMCollection::TextureFront", "SMCollection::GridElementTexture_Front2", "SMCollection::GridElementTexture_Front",
    "SMCollection::GridElementBackground_Front", "SMCollection::GridElementBackground_Selected"};
OmakeCollectionRuntime omakeCollectionUI;
std::array<std::uint8_t, 3> mainMenuBackgroundAlpha{};
std::uint32_t mainMenuPage{};
std::array<std::int32_t, 35> mainMenuImages{};
d3t::UIWindow *mainMenuContentWindow{};
std::array<d3t::UIWindow *, 6> mainMenuPageWindows{};
d3t::UIImageWidget *mainMenuTitleImage{};
d3t::UIImageWidget *mainMenuTitleBackground{};
d3t::UIWindow *mainMenuSwitchAccountIconWindow{};
d3t::UIWindow *mainMenuSwitchAccountLabelWindow{};
std::array<UIColourImageWidget *, 3> mainMenuBackgroundImages{};
std::int32_t mainMenuContentAnimation{};

// @verified - p
void HideUIWindow(d3t::UIWindow *window) {
    if (window)
        window->alpha = 0.0f;
}

d3t::UILabelWidget *mainMenuUserIdLabel{};
char mainMenuUserIdText{};
// @verified - p
void ShowUIWindow(d3t::UIWindow *window) {
    if (window)
        window->alpha = 1.0f;
}
std::int64_t BindMainMenuDefinition() {
    const std::uint32_t slot = g_uiElements[static_cast<std::size_t>(UIElement::MainMenu)].config.uiHandleIndex;
    mainMenuContentAnimation = UIAnimAllocSlot();
    mainMenuContentWindow = UI_FindWindowById("MainMenu::ContentPanel");
    for (std::size_t index = 0; index < mainMenuPageWindows.size(); ++index)
        mainMenuPageWindows[index] = UI_FindWindowById(OMAKE_MAIN_MENU_ROOTS[index]);
    const std::int32_t title = UI_FindViewImageWidget(slot, "Image_Main_Menu_Title");
    mainMenuTitleImage = title == -1 ? nullptr : &g_uiImageWidgets[static_cast<std::size_t>(title)];
    const std::int32_t background = UI_FindViewImageWidget(slot, "Image_Main_Menu_Title_Head_Back");
    mainMenuTitleBackground = background == -1 ? nullptr : &g_uiImageWidgets[static_cast<std::size_t>(background)];
    mainMenuSwitchAccountIconWindow = UI_GetWindow(UI_FindViewWindow(slot, "SwitchAccountButtonIcon"));
    mainMenuSwitchAccountLabelWindow = UI_GetWindow(UI_FindViewWindow(slot, "SwitchAccountButtonLabel"));
    HideUIWindow(mainMenuSwitchAccountIconWindow);
    HideUIWindow(mainMenuSwitchAccountLabelWindow);
    for (std::size_t index = 0; index < mainMenuImages.size(); ++index)
        mainMenuImages[index] = UI_FindViewImage(slot, OMAKE_MAIN_MENU_IMAGES[index]);
    for (std::size_t index = 0; index < mainMenuBackgroundImages.size(); ++index) {
        const std::int32_t image = UI_FindViewColourImage(slot, OMAKE_MAIN_MENU_BACKGROUNDS[index]);
        UIColourImageWidget *const widget = image == -1 ? nullptr : &g_uiColourImageWidgets[static_cast<std::size_t>(image)];
        mainMenuBackgroundImages[index] = widget;
        mainMenuBackgroundAlpha[index] = static_cast<std::uint8_t>(widget->colour >> 24);
    }
    const std::int32_t label = UI_FindViewLabel(slot, "USER_ID");
    mainMenuUserIdLabel = label == -1 ? nullptr : &g_uiLabelWidgets[static_cast<std::size_t>(label)];
    mainMenuUserIdText = 0;
    mainMenuUserIdLabel->text = &mainMenuUserIdText;
    d3t::UIDefinition &definition = uiDefinitions[static_cast<std::size_t>(UIElement::MainMenu)];

    for (d3t::UITextureObjectDefinition &object : definition.textureObjects)
        if (object.id == "SwitchAccountButtonIcon")
            object.hidden = true;

    for (d3t::UILabelDefinition &item : definition.labels) {
        if (item.id != "SwitchAccountButtonLabel" && item.id != "USER_ID")
            continue;
        item.text.clear();
        item.token.clear();
    }
    return 1;
}
const std::int32_t *OmakeCollectionSelectionData(UIGrid *grid, std::int32_t ordinal) {
    return grid->dictionary ? reinterpret_cast<const std::int32_t *>(reinterpret_cast<const OmakeCollectionRow *>(grid->dictionary) + ordinal) : nullptr;
}
void SelectOmakeCollectionRow(float *bounds, void *data) {
    if (!data)
        return;
    const OmakeCollectionRow *row = reinterpret_cast<const OmakeCollectionRow *>(data);
    UIMessageBox message{};
    message.imageIndex = -1;
    message.widgetIndex = -1;
    if (bounds)
        std::memcpy(&message.bounds, bounds, sizeof(message.bounds));
    message.hideTarget = 1;
    message.primaryText = row->description.data();
    message.primaryLocalized = 1;
    CopyUIMessageBox(&message);
    OmakeCollectionRuntime &runtime = omakeCollectionUI;
    if (!runtime.images[6])
        return;
    const std::uint32_t slot = g_uiElements[static_cast<std::size_t>(UIElement::ShenmueCollection)].config.uiHandleIndex;
    std::int32_t image = runtime.defaultThumbnail;
    if (row->unlocked) {
        char name[64];
        std::snprintf(name, sizeof(name), "PreviewImage%02u", OMAKE_COLLECTION_PREVIEWS[row->category][row->index]);
        image = UI_FindViewImage(slot, name);
    }
    runtime.images[6]->image = image;
}
void ActivateOmakeCollectionRow(float *, void *data) {
    if (!data)
        return;
    const OmakeCollectionRow *row = reinterpret_cast<const OmakeCollectionRow *>(data);
    if (row->category == 2 && row->index == 0) {
        ShowElementByIndex(UIElement::SubMenuMoves);
        EnableRenderableByIndex(UIElement::ShenmueCollection);
        AicaExecuteWrapper(2);
    } else {
        if (row->category == 0 && row->index == 0)
            SetHangOnCompletionEnabled(0);
        areas::SelectOmakeEntry(row->category, static_cast<std::uint32_t>(row->index));
    }
}
void DrawOmakeCollectionRow(
    UIGrid *grid, void *panel, const Vector4 *outer, const Vector4 *bounds, std::int32_t, std::uint32_t, const std::int32_t *dictionary,
    std::int32_t ordinal) {
    OmakeCollectionRuntime &runtime = omakeCollectionUI;
    const UILayoutRect holder{outer->x, outer->y, outer->z, outer->w};
    const UILayoutRect cell{bounds->x, bounds->y, bounds->z, bounds->w};
    PlaceUIGridCellWidgets(runtime.rowTemplate, ordinal, holder, cell);
    if (!IsCameraIconHidden()) {
        const bool selected = ordinal == GetUIGridSelection(*grid);
        if (runtime.images[10])
            runtime.images[10]->alpha = selected ? 0.0f : 1.0f;
        if (runtime.images[11])
            runtime.images[11]->alpha = selected ? 1.0f : 0.0f;
    }
    AfterDrawUIGridCell(runtime.rowTemplate, *grid, ordinal, 4, -1, holder, static_cast<nk_panel *>(panel));
    if (!dictionary)
        return;
    const OmakeCollectionRow *row = reinterpret_cast<const OmakeCollectionRow *>(OmakeCollectionSelectionData(grid, ordinal));
    nk_context &context = *GetNativeUiContext();
    for (std::int32_t face = 1; face >= 0; --face) {
        g_uiFontFace = face;
        UI_SelectFont();
        context.style.text.color = face ? nk_rgba(0, 0, 0, 255) : nk_rgba(255, 255, 255, 255);
        if (g_waitingForNextTick == 1) {
            if (context.current && context.current->layout)
                context.current->layout->row.item = nk_rect(cell.x + 50.0f, cell.y, cell.width - 50.0f, cell.height);
            nk_label(&context, row->name.data(), NK_TEXT_LEFT);
        }
    }
}
void UpdateOmakeCollectionTabs() {
    OmakeCollectionRuntime &runtime = omakeCollectionUI;
    if (runtime.shown != runtime.tabs.selected) {
        runtime.shown = runtime.tabs.selected;
        ResetUIGrid(runtime.grids[runtime.shown]);
        for (std::int32_t tab = 0; tab < 3; ++tab) {
            const bool selected = tab == runtime.tabs.selected;
            if (runtime.images[tab])
                runtime.images[tab]->colour = (runtime.images[tab]->colour & 0xffffffU) | ((selected ? 255U : 153U) << 24);
            if (runtime.buttons[tab + 1])
                runtime.buttons[tab + 1]->colour = selected ? 0xc1163f4cU : 0x7f34595eU;
            if (runtime.images[tab + 3])
                runtime.images[tab + 3]->colour = selected ? 0x1ea5e6ffU : 0x00ffffffU;
        }
    }
    if (!runtime.tabs.coloursInitialized || runtime.tabs.previousActive != runtime.tabs.active ||
        (runtime.tabs.previousHover != runtime.tabs.hovered && runtime.tabs.hovered != -1) || runtime.tabs.previousSelected != runtime.tabs.selected) {
        for (std::int32_t tab = 0; tab < 3; ++tab) {
            const std::uint32_t tint = tab == runtime.tabs.hovered ? (IsCameraIconHidden() == 1 ? 0xffffffffU : 0xff258fe6U) :
                tab == runtime.tabs.selected                       ? 0xffffffffU :
                                                                     0x40ffffffU;
            if (runtime.labels[tab])
                runtime.labels[tab]->colour = tint;
        }
        runtime.tabs.coloursInitialized = true;
    }
    runtime.tabs.previousActive = runtime.tabs.active;
    runtime.tabs.previousSelected = runtime.tabs.selected;
    if (runtime.tabs.hovered >= 0)
        runtime.tabs.previousHover = runtime.tabs.hovered;
}
}
std::int64_t OmakeCollectionHints() {
    return CopyHudHintIds(OMAKE_COLLECTION_HINTS);
}
std::int32_t omakeCollectionSuppressed;
void SetOmakeCollectionSuppressed(std::int32_t suppressed) {
    omakeCollectionSuppressed = suppressed;
}
std::int64_t BindOmakeCollectionUI() {
    OmakeCollectionRuntime &runtime = omakeCollectionUI;
    d3t::UIDefinition &definition = uiDefinitions[static_cast<std::size_t>(UIElement::ShenmueCollection)];
    const std::uint32_t slot = g_uiElements[static_cast<std::size_t>(UIElement::ShenmueCollection)].config.uiHandleIndex;
    for (std::size_t index = 0; index < runtime.windows.size(); ++index)
        runtime.windows[index] = UI_GetWindow(UI_FindViewWindow(slot, OMAKE_COLLECTION_WINDOWS[index]));
    for (std::size_t index = 0; index < runtime.layoutItems.size(); ++index)
        runtime.layoutItems[index] = UI_FindViewLayoutItem(slot, OMAKE_COLLECTION_LAYOUT_ITEMS[index]);
    for (std::size_t index = 0; index < runtime.images.size(); ++index)
        runtime.images[index] = UI_GetColourImageWidget(UI_FindViewColourImage(slot, OMAKE_COLLECTION_IMAGES[index]));
    runtime.rowTemplate = {.viewSlot = static_cast<std::int32_t>(slot),
        .first = 4,
        .end = 8,
        .clipWindows = {6, -1},
        .windows = runtime.windows.data(),
        .ids = OMAKE_COLLECTION_WINDOWS.data(),
        .layoutFirst = 0,
        .layoutEnd = 3,
        .layoutItems = runtime.layoutItems.data()};
    runtime.buttons[0] = UI_FindViewButton(slot, "SMCollection::MainPanelButton");
    if (runtime.buttons[0])
        runtime.buttons[0]->colour = 0xff3f6a70U;
    if (runtime.images[7])
        runtime.images[7]->colour = 0xa5ffffffU;
    BindCollectionLayout(definition, runtime.layout);
    for (std::int32_t tab = 0; tab < 3; ++tab) {
        char id[64];
        std::snprintf(id, sizeof(id), "SMCollection::Tab%dButton", tab + 1);
        runtime.tabPanels[tab] = MenuPanelIndex(definition, id);
        std::snprintf(id, sizeof(id), "SMCollection::Label_Tab_%d", tab + 1);
        runtime.labels[tab] = UI_GetLabel(UI_FindViewLabel(slot, id));
        InitializeUIGrid(runtime.grids[tab],
            {.columns = 1,
                .visibleRows = 8,
                .rows = 12,
                .panel = runtime.windows[3],
                .drawRow = DrawOmakeCollectionRow,
                .actions = {SelectOmakeCollectionRow, nullptr, nullptr, ActivateOmakeCollectionRow},
                .selectionData = OmakeCollectionSelectionData,
                .sound = 3});
        std::snprintf(id, sizeof(id), "SMCollection::Button_Tab_%d", tab + 1);
        runtime.buttons[tab + 1] = UI_FindViewButton(slot, id);
    }
    runtime.tabs.first = 0;
    runtime.tabs.last = 2;
    runtime.defaultThumbnail = UI_FindViewImage(slot, "PreviewImageLocked");
    runtime.bound = true;
    if (g_uiElements[static_cast<std::size_t>(UIElement::ShenmueCollection)].isVisible)
        TickOmakeCollectionUI();
    return 1;
}
std::int64_t TickOmakeCollectionUI() {
    OmakeCollectionRuntime &runtime = omakeCollectionUI;
    if (!runtime.bound)
        return 0;
    const std::uint32_t flags = static_cast<std::uint32_t>(GetCurrentGameFlags());
    for (std::int32_t category = 0; category < 3; ++category) {
        std::int32_t count = 0;
        for (; count < 12 && areas::OMAKE_COLLECTION_TABLES[category][count].callback; ++count) {
            const areas::OmakeEntry &entry = areas::OMAKE_COLLECTION_TABLES[category][count];
            OmakeCollectionRow &row = runtime.rows[category][count];
            row.category = category;
            row.index = count;
            row.unlocked = (flags & entry.requiredFlags) == entry.requiredFlags || areas::omakeUnlockOverride;
            const std::string_view name=GetLocalizedSceneText(row.unlocked?entry.name:"UIMCOLLOCK"); // @text EN: "???" | JA: "？？？"
            std::snprintf(row.name.data(), row.name.size(), "%.*s", static_cast<int>(name.size()), name.data());
            const std::string_view first=GetLocalizedSceneText(row.unlocked?entry.description:"UIMCOLLOCK"); // @text EN: "???" | JA: "？？？"
            const std::string_view last = row.unlocked && entry.descriptionEnd ? GetLocalizedSceneText(entry.descriptionEnd) : std::string_view{};
            const char *separator = row.unlocked && entry.description && entry.descriptionEnd ? "\xa1\xf5" : "";
            std::snprintf(row.description.data(), row.description.size(), "%.*s%s%.*s", static_cast<int>(first.size()), first.data(), separator,
                static_cast<int>(last.size()), last.data());
        }
        SetUIGridDictionary(runtime.grids[category], count, reinterpret_cast<const std::int32_t *>(runtime.rows[category].data()));
    }
    ShowElementByIndex(UIElement::GameInfoBar);
    ResetUIGridTabSelector();
    runtime.tabs.hovered = runtime.tabs.previousHover = runtime.tabs.selected = runtime.tabs.previousSelected = 0;
    runtime.tabs.active = runtime.tabs.previousActive = runtime.tabs.coloursInitialized = 0;
    SetUIGridTabSelector(&runtime.tabs, 1);
    runtime.shown = -1;
    UpdateOmakeCollectionTabs();
    runtime.returnReset = true;
    return 0;
}
std::int64_t InputOmakeCollectionUI() {
    OmakeCollectionRuntime &runtime = omakeCollectionUI;
    if (g_inputBuffer[0].pressedPriority & 0x200) {
        areas::RequestOmakeBack();
        SelectMainMenuPage(0);
    }
    if (runtime.tabs.active) {
        if (g_inputBuffer[0].repeatedPresses & 0x1000) {
            g_inputBuffer[0].repeatedPresses &= ~0x1000U;
            if (--runtime.tabs.hovered < 0)
                runtime.tabs.hovered = 2;
            AicaExecuteWrapper(3);
        }
        if (g_inputBuffer[0].repeatedPresses & 0x2000) {
            g_inputBuffer[0].repeatedPresses &= ~0x2000U;
            if (++runtime.tabs.hovered > 2)
                runtime.tabs.hovered = 0;
            AicaExecuteWrapper(3);
        }
        if (g_inputBuffer[0].pressedPriority & 0x400) {
            g_inputBuffer[0].pressedPriority &= ~0x400U;
            runtime.tabs.selected = runtime.tabs.hovered;
            runtime.tabs.hovered = -1;
            runtime.tabs.active = 0;
            SetUIGridTabSelector(&runtime.tabs, 1);
            AicaExecuteWrapper(2);
        }
        if (g_inputBuffer[0].pressedPriority & 0x8000) {
            g_inputBuffer[0].pressedPriority &= ~0x8000U;
            runtime.tabs.active = 0;
            runtime.tabs.hovered = -1;
            SetUIGridTabSelector(&runtime.tabs, 1);
            AicaExecuteWrapper(3);
        }
    }
    if (!runtime.tabs.coloursInitialized)
        runtime.tabs.hovered = -1;
    const float x = uiPointer.position.x * 1920.0f / GetUIViewportWidth();
    std::int32_t pointerTab = -1;
    for (std::int32_t tab = 0; tab < 3; ++tab) {
        if (runtime.tabPanels[tab] < 0)
            continue;
        const d3t::UIRect &bounds = runtime.layout.panels[runtime.tabPanels[tab]];
        if (x < bounds.x || x >= bounds.x + bounds.width || uiPointer.position.y < bounds.y || uiPointer.position.y >= bounds.y + bounds.height)
            continue;
        pointerTab = tab;
        if (uiPointer.leftClicks) {
            runtime.tabs.selected = tab;
            AicaExecuteWrapper(2);
        }
        if (runtime.pointerTab != tab) {
            runtime.tabs.previousHover = -1;
            runtime.tabs.hovered = tab;
            AicaExecuteWrapper(3);
        }
    }
    if (runtime.pointerTab >= 0 && pointerTab != runtime.pointerTab && runtime.tabs.hovered == runtime.pointerTab) {
        runtime.tabs.hovered = -1;
        runtime.tabs.coloursInitialized = 0;
    }
    runtime.pointerTab = pointerTab;
    UpdateOmakeCollectionTabs();
    UIGrid &grid = runtime.grids[runtime.tabs.selected];
    ProcessUIGridInput(grid, uiPointer, GetFrameTime());
    return 0;
}
std::int64_t RenderOmakeCollectionUI() {
    OmakeCollectionRuntime &runtime = omakeCollectionUI;
    if (!runtime.bound)
        return 0;
    d3t::UIDefinition &definition = uiDefinitions[static_cast<std::size_t>(UIElement::ShenmueCollection)];
    ResolveCollectionNativeLayout(definition, runtime.layout);
    const UIElementState &element = g_uiElements[static_cast<std::size_t>(UIElement::ShenmueCollection)];
    DrawUIEntity(*GetNativeUiContext(), element.config.uiHandleIndex, element.index);
    RenderNativeUIGrid(runtime.grids[runtime.tabs.selected], element.index, uiPointer);
    return 0;
}
std::int64_t DestroyOmakeCollectionUI() {
    if (!areas::IsOmakeSelectionPending()) {
        omakeCollectionUI.returnReset = false;
        SetHangOnCompletionEnabled(1);
    }
    return 1;
}
std::int64_t ResetOmakeCollectionUI() {
    omakeCollectionUI.bound = false;
    return 0;
}
std::int64_t ResetOmakeCollectionRender() {
    if (!g_uiElements[static_cast<std::size_t>(UIElement::ShenmueCollection)].isRenderable)
        SelectMainMenuPage(4);
    return 0;
}
void RefreshMainMenuTitle() {
    const std::int32_t language = GetLoadingScreenTextType(ResetSceneTextLanguage());
    const std::uint32_t page = mainMenuPage;
    d3t::UIDefinition &definition = uiDefinitions[static_cast<std::size_t>(UIElement::MainMenu)];
    const std::int32_t titlePage = page >= 1 && page <= 4 ? static_cast<std::int32_t>(page) : 0;
    if (mainMenuTitleImage)
        mainMenuTitleImage->image = titlePage + 5 * language + 7;
    if (mainMenuTitleBackground)
        mainMenuTitleBackground->image = (titlePage == 4 ? 1 : 0) + 1;
    for (std::size_t index = 0; index < mainMenuBackgroundImages.size(); ++index) {
        UIColourImageWidget *const image = mainMenuBackgroundImages[index];
        if (image)
            image->colour = (image->colour & 0x00ffffffU) | (titlePage ? static_cast<std::uint32_t>(mainMenuBackgroundAlpha[index]) << 24 : 0);
    }
    for (d3t::UITextureObjectDefinition &object : definition.textureObjects) {
        if (object.id == "Image_Main_Menu_Title")
            object.frameIndex = titlePage + 5 * language + 7;
        if (object.id == "Image_Main_Menu_Title_Head_Back")
            object.frameIndex = (titlePage == 4 ? 1 : 0) + 1;
        for (std::size_t index = 0; index < mainMenuBackgroundAlpha.size(); ++index) {
            if (object.id != OMAKE_MAIN_MENU_BACKGROUNDS[index])
                continue;
            object.colour = (object.colour & 0xffffffU) | (titlePage ? static_cast<std::uint32_t>(mainMenuBackgroundAlpha[index]) << 24 : 0);
        }
    }
}
bool SelectMainMenuPage(std::uint32_t page) {
    if (page >= 6)
        return false;
    if (mainMenuPage < 6) {
        const UIElement previous = static_cast<UIElement>(OMAKE_MAIN_MENU_PAGES[mainMenuPage]);
        if (previous == UIElement::Options && AskKeepOrRevertChanges())
            return false;
        if (!DestroyElementByIndex(previous))
            return false;
    }
    ShowElementByIndex(static_cast<UIElement>(OMAKE_MAIN_MENU_PAGES[page]));
    d3t::UIWindow *const window = mainMenuPageWindows[page];
    if (window)
        std::snprintf(window->layout.parentId.data(), window->layout.parentId.size(), "%s", mainMenuContentWindow->id.data());
    mainMenuPage = page;
    d3t::UIDefinition &child = uiDefinitions[OMAKE_MAIN_MENU_PAGES[page]];
    if (OMAKE_MAIN_MENU_ROOTS[page])
        for (d3t::UIPanelDefinition &panel : child.panels)
            if (panel.id == OMAKE_MAIN_MENU_ROOTS[page])
                panel.parentId = "MainMenu::ContentPanel";
    RefreshMainMenuTitle();
    return true;
}
std::int64_t ResetMainMenu() {
    mainMenuPageWindows.fill(nullptr);
    mainMenuTitleImage = nullptr;
    return SelectMainMenuPage(mainMenuPage);
}
std::int64_t DestroyMainMenuPage() {
    if (mainMenuPage < 6)
        DestroyElementByIndex(static_cast<UIElement>(OMAKE_MAIN_MENU_PAGES[mainMenuPage]));
    DestroyElementByIndex(UIElement::GameHud);
    return 1;
}
