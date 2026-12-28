#include "s2/system_modules_dc.hpp"
#include "s2/file_loader_dc.hpp"
#include "s2/input_dc.hpp"
#include "s2/legacy_sprite_dc.hpp"
#include "s2/scene_data.hpp"
#include "s2/texture_dc.hpp"

namespace shenmue {
namespace s2 {

std::int32_t GetVideoMode();
void SetVideoMode(std::int32_t mode);
void ReinitializeVideoMode();
std::int32_t GetGameLanguage();
std::int32_t ExecuteAicaCommand(std::uint32_t command, std::uint32_t bank, std::int32_t value);
void ReleaseNamedTexture_Wrapper(std::int32_t index);

namespace pal {

enum PalChoice { Pal50Hz, Pal60Hz, PalTest };
enum PalSprite {
    MenuBackground, TestBackground, Button50Hz, Button60Hz, SelectionRing, ButtonTest, TimerFace, SelectionShadow,
    DigitOne, DigitTwo, DigitThree, DigitFour, DigitFive, TimerPulse
};

struct PalDisplayWork {
    std::int32_t state;
    std::int32_t ticks;
    std::int32_t choice;
    std::int32_t reserved;
};

struct PalInputWork {
    HLib::Task *displayTask;
    PalDisplayWork *display;
};

struct PalSpriteBounds {
    std::uint8_t texture;
    float u0, v0, u1, v1;
};

struct LabelSize {
    std::int16_t width, height;
};

struct PalPoint {
    float x, y;
};

struct LabelBounds {
    float u0, v0, u1, v1;
};

static std::int32_t textures[3];
static std::int32_t textTexture;

static PalSpriteBounds spriteBounds[] = {
    {1, 0.0f, 0.0f, 1.0f, 1.0f},
    {2, 0.0f, 0.0f, 1.0f, 1.0f},
    {0, 0.0f, 0.703f, 0.302f, 1.0f},
    {0, 0.302f, 0.703f, 0.605f, 1.0f},
    {0, 0.0f, 0.4375f, 0.279f, 0.703f},
    {0, 0.279f, 0.464f, 0.521f, 0.703f},
    {0, 0.605f, 0.808f, 0.808f, 1.0f},
    {0, 0.0f, 0.166f, 0.251f, 0.4375f},
    {0, 0.808f, 0.875f, 0.902f, 1.0f},
    {0, 0.91f, 0.875f, 1.0f, 1.0f},
    {0, 0.808f, 0.75f, 0.902f, 0.875f},
    {0, 0.91f, 0.75f, 1.0f, 0.875f},
    {0, 0.808f, 0.625f, 0.902f, 0.75f},
    {0, 0.521f, 0.431f, 0.792f, 0.704f},
};
static const char textSpriteFile[] = "TVTXT.SPR";
static const char *spriteFiles[] = {"TVCHECK.SPR", textSpriteFile};
static PalPoint cursorPosition[] = {{166.0f, 158.0f}, {460.0f, 157.0f}, {313.0f, 236.0f}};
static LabelSize labelSize[][3] = {
    {{400, 49}, {397, 49}, {550, 127}},
    {{371, 49}, {422, 49}, {552, 127}},
    {{388, 49}, {421, 49}, {518, 127}},
    {{345, 49}, {386, 49}, {518, 127}},
};
static LabelBounds labelBounds[] = {
    {0.0f, 0.521f, 1.0f, 0.619f},
    {0.0f, 0.638f, 1.0f, 0.736f},
    {0.0f, 0.757f, 1.0f, 1.0f},
};
static std::int32_t digitOffset[] = {1, 2, 0, 0, 0};

std::int32_t BeginPalDisplay();
void PalIdle(void *);
void PalInput(void *parameter);
void Choose60Hz(void *);
void FinishPalDisplay(void *parameter);
void LoadPalSprites();
void DrawPalSprite(const LegacyIconSprite &sprite, std::uint32_t colour);
void PalDisplay(void *parameter);
void StartPalTest(void *);
void RunPalTest(void *parameter);
void DrawPalMenu(const PalDisplayWork *work);
void DrawPalLabel(std::int32_t choice);
void DrawPalTest(const PalDisplayWork *work);

} // namespace pal

void PalDisplayModule(void *) {
    pal::BeginPalDisplay();
}

namespace pal {

std::int32_t BeginPalDisplay() {
    std::int32_t selectable = 0;
    InitSceneEffects();
    const std::int32_t mode = GetVideoMode();
    switch (mode) {
    case 'P':
    case 'X':
        selectable = 1;
        break;
    case 'V':
    case 'N':
        break;
    }
    if (selectable) {
        for (std::int32_t i = 0; i < 3; ++i)
            textures[i] = -1;
        textTexture = -1;
        LoadPalSprites();
        HLib::Task *const task = HLib::EnqueueTaskWithParameter(PalInput, 8, 0, sizeof(PalInputWork), SHEN_NAME4('T', 'C', 'R', 'L'));
        PalInputWork *const input = static_cast<PalInputWork *>(HLib::GetTaskParameter(task));
        input->displayTask = 0;
        input->display = 0;
        HLib::SetCurrentTaskTo(PalIdle);
        input->displayTask = HLib::EnqueueTaskWithParameter(PalDisplay, 9, 0, sizeof(PalDisplayWork), SHEN_NAME4('D', 'I', 'S', 'P'));
        PalDisplayWork *const display = static_cast<PalDisplayWork *>(HLib::GetTaskParameter(input->displayTask));
        input->display = display;
        display->state = 0;
        display->ticks = 150;
        if (mode == 'P')
            display->choice = Pal50Hz;
        else
            display->choice = Pal60Hz;
    } else {
        ChangeSystemModule(SystemModule_Logo, 0);
    }
    return 1;
}

void PalIdle(void *) {
}

void PalInput(void *parameter) {
    PalInputWork *const input = static_cast<PalInputWork *>(parameter);
    if (g_inputBuffer[0].pressedPriority & 0x8000) {
        if (input->display->choice != Pal60Hz)
            ExecuteAicaCommand(0x800ab, 0, 0);
        input->display->choice = Pal60Hz;
    } else if (g_inputBuffer[0].pressedPriority & 0x4000) {
        if (input->display->choice != Pal50Hz)
            ExecuteAicaCommand(0x800ab, 0, 0);
        input->display->choice = Pal50Hz;
    } else if (g_inputBuffer[0].pressedPriority & 0x2000) {
        if (input->display->choice != PalTest)
            ExecuteAicaCommand(0x800ab, 0, 0);
        input->display->choice = PalTest;
    }
    if (g_inputBuffer[0].pressedPriority & 0x400) {
        if (input->display->choice == PalTest) {
            ExecuteAicaCommand(0x900ab, 0, 0);
            input->display->state = 1;
        } else if (input->display->choice == Pal50Hz) {
            ExecuteAicaCommand(0x900ab, 0, 0);
            HLib::SetCurrentTaskTo(FinishPalDisplay);
            HLib::SetupTaskDelay(10);
        } else if (input->display->choice == Pal60Hz) {
            ExecuteAicaCommand(0x900ab, 0, 0);
            HLib::SetCurrentTaskTo(Choose60Hz);
            HLib::SetupTaskDelay(10);
        }
    }
}

void Choose60Hz(void *) {
    SetVideoMode('X');
    HLib::SetCurrentTaskTo(FinishPalDisplay);
}

void FinishPalDisplay(void *parameter) {
    PalInputWork *const input = static_cast<PalInputWork *>(parameter);
    if (HLib::DestroyTaskInternal(input->displayTask)) {
        for (std::int32_t i = 0; i < 3; ++i)
            ReleaseNamedTexture_Wrapper(textures[i]);
        ReleaseNamedTexture_Wrapper(textTexture);
    }
    HLib::DestroyCurrentTask();
    ReinitializeVideoMode();
    ChangeSystemModule(SystemModule_Logo, 0);
}

void LoadPalSprites() {
    TextureChunk *image = static_cast<TextureChunk *>(shenLoadFile("sprite", spriteFiles[0], SHEN_NAME4('T', 'E', 'M', 'P')));
    if (image) {
        LoadTextureChunks(image, textures);
        HLib::FreeTaskData(image);
    }
    image = static_cast<TextureChunk *>(shenLoadFile(GetLocalizedSpriteDirectory(), spriteFiles[1], SHEN_NAME4('T', 'E', 'M', 'P')));
    if (image) {
        textTexture = LoadAndFindTEXN_Wrapper(image);
        HLib::FreeTaskData(image);
    }
}

void DrawPalSprite(const LegacyIconSprite &sprite, std::uint32_t colour) {
    const PalSpriteBounds &bounds = spriteBounds[sprite.icon];
    LegacySpritePacket packet;
    INIT_LEGACY_SPRITE_PACKET(packet);
    packet.uv[0] = bounds.u0;
    packet.uv[1] = bounds.v0;
    packet.uv[2] = bounds.u1;
    packet.uv[3] = bounds.v1;
    packet.quad.flags |= sprite.flags | 0x400;
    packet.colour = colour;
    AdjustScreenAspectRatio(packet.quad, static_cast<ScreenAlignment>(sprite.alignment), static_cast<std::int32_t>(sprite.x),
        static_cast<std::int32_t>(sprite.y), sprite.width, sprite.height);
    if (textures[bounds.texture] != -1)
        DrawLegacySpritePacket(packet, textures[bounds.texture], sprite.depth);
}

void PalDisplay(void *parameter) {
    const PalDisplayWork *const work = static_cast<PalDisplayWork *>(parameter);
    if (work->state == 0)
        DrawPalMenu(work);
    else if (work->state == 1)
        HLib::SetCurrentTaskTo(StartPalTest);
}

void StartPalTest(void *) {
    SetVideoMode('X');
    ReinitializeVideoMode();
    LoadPalSprites();
    HLib::SetCurrentTaskTo(RunPalTest);
}

void RunPalTest(void *parameter) {
    PalDisplayWork *const work = static_cast<PalDisplayWork *>(parameter);
    if (--work->ticks > 0) {
        DrawPalTest(work);
    } else {
        work->state = 0;
        work->ticks = 150;
        SetVideoMode('P');
        ReinitializeVideoMode();
        LoadPalSprites();
        HLib::SetCurrentTaskTo(PalDisplay);
    }
}

void DrawPalMenu(const PalDisplayWork *work) {
    LegacyIconSprite sprite;
    sprite.flags = 0;
    sprite.rotation = 0;
    sprite.depth = 1.0f;
    sprite.icon = MenuBackground;
    sprite.width = 1024;
    sprite.height = 512;
    sprite.scaleX = sprite.scaleY = 1.0f;
    sprite.x = 320.0f;
    sprite.y = 240.0f;
    sprite.alignment = HorizontalStretch;
    DrawPalSprite(sprite, 0xffffffffU);

    sprite.depth += 2.0f;
    sprite.x = 172.0f;
    sprite.y = 161.0f;
    sprite.icon = Button50Hz;
    sprite.width = 155;
    sprite.height = 152;
    DrawPalSprite(sprite, 0xffffffffU);
    sprite.icon = Button60Hz;
    sprite.x = 466.0f;
    sprite.y = 161.0f;
    DrawPalSprite(sprite, 0xffffffffU);
    sprite.icon = ButtonTest;
    sprite.x = 319.0f;
    sprite.y = 240.0f;
    sprite.width = 124;
    sprite.height = 122;
    DrawPalSprite(sprite, 0xffffffffU);

    sprite.icon = SelectionRing;
    sprite.width = 143;
    sprite.height = 136;
    std::int32_t cursor;
    if (work->choice == Pal50Hz) {
        cursor = Pal50Hz;
    } else if (work->choice == PalTest) {
        cursor = PalTest;
        sprite.width = static_cast<std::int16_t>(sprite.width * 0.8f);
        sprite.height = static_cast<std::int16_t>(sprite.height * 0.8f);
    } else {
        cursor = Pal60Hz;
    }
    sprite.x = cursorPosition[cursor].x;
    sprite.y = cursorPosition[cursor].y;
    DrawPalSprite(sprite, 0xffffffffU);
    sprite.icon = SelectionShadow;
    sprite.depth -= 1.0f;
    sprite.width = static_cast<std::int16_t>(sprite.width * 0.9f);
    sprite.height = static_cast<std::int16_t>(sprite.height * 0.9f);
    DrawPalSprite(sprite, 0xffffffffU);
    DrawPalLabel(work->choice);
}

void DrawPalLabel(std::int32_t choice) {
    if (textTexture == -1)
        return;
    const LabelSize &size = labelSize[GetGameLanguage()][choice];
    const LabelBounds &bounds = labelBounds[choice];
    LegacySpritePacket packet;
    INIT_LEGACY_SPRITE_PACKET(packet);
    packet.quad.flags |= 0x400;
    packet.uv[0] = bounds.u0;
    packet.uv[1] = bounds.v0;
    packet.uv[2] = bounds.u1;
    packet.uv[3] = bounds.v1;
    TransformScreenSpace(packet.quad, static_cast<ScreenAlignment>(0), 48, 310, 512, size.height, 1.078f, 1.0f, 0);
    DrawLegacySpritePacket(packet, textTexture, 2.0f);
}

void DrawPalTest(const PalDisplayWork *work) {
    LegacyIconSprite sprite;
    sprite.flags = 0;
    sprite.rotation = 0;
    sprite.depth = -3.0f;
    sprite.icon = TestBackground;
    sprite.width = 1024;
    sprite.height = 512;
    sprite.scaleX = sprite.scaleY = 1.0f;
    sprite.x = 320.0f;
    sprite.y = 240.0f;
    sprite.alignment = HorizontalStretch;
    DrawPalSprite(sprite, 0xffffffffU);

    sprite.x = 76.0f;
    sprite.y = 126.0f;
    sprite.width = 139;
    sprite.height = 139;
    sprite.depth += 1.0f;
    sprite.icon = TimerPulse;
    float pulse = static_cast<float>(work->ticks % 30) / 30.0f;
    if (pulse < 0.0f)
        pulse = 0.0f;
    DrawPalSprite(sprite, (static_cast<std::uint32_t>(static_cast<std::int32_t>(255.0f * pulse)) << 24) | 0xffffffU);
    sprite.width = 104;
    sprite.height = 98;
    sprite.icon = TimerFace;
    sprite.depth += 1.0f;
    DrawPalSprite(sprite, 0xffffffffU);

    sprite.icon = DigitOne + work->ticks / 30;
    if (sprite.icon > DigitFive)
        sprite.icon = DigitFive;
    sprite.width = 48;
    sprite.height = 64;
    sprite.depth += 1.0f;
    sprite.x += digitOffset[sprite.icon - DigitOne];
    DrawPalSprite(sprite, 0xffffffffU);
}

} // namespace pal
} // namespace s2
} // namespace shenmue
