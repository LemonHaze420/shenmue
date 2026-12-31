#include "enhancements/dreamcast_ui.hpp"

#if SHENMUE_MODS_ENABLED
#include "d3t/texture.hpp"
#include "d3t/ui_runtime.hpp"
#if SHENMUE_IS_S1
#include "s1/font.hpp"
#else
#include "s2/font.hpp"
#include "s2/pak.hpp"
#endif

#include <algorithm>
#include <cstring>
#include <string>
#include <vector>

namespace shenmue::mods {
namespace {
#if SHENMUE_IS_S1
namespace ui = s1;
constexpr int months[] = {19, 15, 20, 10, -1, -1, -1, -1, -1, -1, 22, 13};
constexpr int weekdays[] = {24, 21, 26, 27, 25, 16, 23};
constexpr int period = 14, comma = 12, colon = 11, am = 18, pm = 17, weekdayFrame = 28;
#else
namespace ui = s2;
constexpr int months[] = {23, 19, 26, 13, 27, 25, 24, 14, -1, -1, 29, 17};
constexpr int weekdays[] = {31, 28, 33, 34, 32, 20, 30};
constexpr int period = 18, comma = 16, colon = 15, am = 22, pm = 21, weekdayFrame = 35;
#endif

const std::uint8_t *NotebookFont() {
#if SHENMUE_IS_S1
    const std::uint8_t *font = nullptr;
    if (s1::g_pFont)
        std::memcpy(&font, static_cast<const std::byte *>(s1::g_pFont) + 0x10, sizeof(font));
    return font;
#else
    const auto *font = s2::GetFontRuntimeData();
    return font ? static_cast<const std::uint8_t *>(font->ryouData) : nullptr;
#endif
}

LoadingScreen loading{};

std::uint32_t TextureHandle(int surface) {
#if SHENMUE_IS_S1
    return d3t::GetPVRSurfaceTextureHandle(surface);
#else
    return s2::ResolveNamedTextureHandle(surface);
#endif
}
} // namespace

bool DrawNotebookPage(std::uint32_t target, const char *text, float margin, float top, float lineHeight) {
#if defined(_WIN32) || defined(SHENMUE_D3T_LINUX)
    const auto *font = NotebookFont();
    if (!target || !font || !text || !*text)
        return false;

    constexpr int size = 512;
    std::string glyphs;
    int columns = 0, longest = 0, lines = 0;
    for (int left = static_cast<int>(std::strlen(text)); left > 0;) {
        nk_rune c;
        const int bytes = nk_utf_decode(text, &c, left);
        if (!bytes)
            return false;
        text += bytes;
        left -= bytes;
        if (c == '\r')
            continue;
        if (c == 0x2019 || c == 0x2018)
            c = '\'';
        if (c == 0x201c || c == 0x201d)
            c = '"';
        if (c == 0x2013 || c == 0x2014)
            c = '-';
        if (c == '\n') {
            ++lines;
            columns = 0;
        } else {
            if (c < 32 || c > 126)
                return false;
            longest = std::max(longest, ++columns);
        }
        glyphs.push_back(static_cast<char>(c));
    }
    if (!longest)
        return false;
    lines += columns != 0;
    const float spacing = std::min(lineHeight, (size - top) / static_cast<float>(lines));
    const float scale = std::min({2.0f, (size - 2 * margin) / static_cast<float>(14 * longest), spacing / 16});
    std::vector<std::uint32_t> page(size * size);
    const auto scaled = [scale](int value) { return static_cast<float>(value) * scale; };
    int column = 0, line = 0;
    for (unsigned char c : glyphs) {
        if (c == '\n') {
            ++line;
            column = 0;
            continue;
        }
        const int x = static_cast<int>(margin + scaled(14 * column++));
        const int y = static_cast<int>(top + spacing * static_cast<float>(line) + (spacing - 16 * scale) * 0.5f);
        const auto *bitmap = font + 30 * c;
        for (int row = 0; row < 15; ++row) {
            for (int bit = 0; bit < 13; ++bit) {
                if (!(bitmap[2 * row + bit / 8] & (1 << (bit & 7))))
                    continue;
                for (int py = static_cast<int>(scaled(row)); static_cast<float>(py) < scaled(row + 1) && y + py < size; ++py)
                    for (int px = static_cast<int>(scaled(bit)); static_cast<float>(px) < scaled(bit + 1); ++px)
                        page[(size - 1 - y - py) * size + x + px] = 0xff081219U;
            }
        }
    }
    return d3t::UploadTexture2DSubresource(target, 0, 0, page.data(), size * size * 4, size * 4);
#else
    return false;
#endif
}

void ReleaseLoadingScreen() {
    if (!loading.title)
        return;
    for (const auto texture : loading.digits)
        d3t::InitTexture2DResource(texture);
    for (const auto texture : {loading.title, loading.label, loading.floorTitle})
        if (texture)
            d3t::InitTexture2DResource(texture);
    loading = {};
}

void PrepareLoadingScreen(std::span<const std::int32_t> digits, int title, int label, int year, int month, int day, int week, int hour, int minute,
    int floorTitle, int floor, std::uint32_t flags) {
    ReleaseLoadingScreen();
    if (!Enabled(Id::DreamcastLoading) || digits.size() < loading.digits.size())
        return;
    if (!(flags & 4U) && (month < 1 || month > 12 || months[month - 1] < 0 || week < 0 || week > 6 || day < 1 || day > 31 ||
            hour < 0 || hour > 23 || minute < 0 || minute > 59 || year < 0))
        return;
    LoadingScreen next{{}, TextureHandle(title), TextureHandle(label), TextureHandle(floorTitle), year, month, day, week, hour, minute, floor, flags};
    if (!next.title)
        return;
    for (std::size_t i = 0; i < next.digits.size(); ++i) {
        next.digits[i] = TextureHandle(digits[i]);
        if (!next.digits[i])
            return;
    }
    for (const auto texture : next.digits)
        d3t::IncrementTextureById(texture);
    for (const auto texture : {next.title, next.label, next.floorTitle})
        if (texture)
            d3t::IncrementTextureById(texture);
    loading = next;
}

bool DrawLoadingScreen(nk_context &context, float background, float opacity, float label) {
    const auto &s = loading;
    if (!s.title)
        return false;
    if (background <= 0 && opacity <= 0 && label <= 0) {
        ReleaseLoadingScreen();
        return true;
    }
    std::uint32_t width, height;
    if (!d3t::GetTexture2DDimensions(s.title, &width, &height))
        return false;
    const bool calendar = !(s.flags & 4U);
    const float screen = static_cast<float>(ui::UI_GetAspectWidth());
    constexpr float scale = 1080.0f / 480.0f;
    const auto bounds = nk_rect(0, 0, screen, 1080);
    const auto rect = [screen](float x, float y, float w, float h) {
        return nk_rect(screen * 0.5f + (x - 320 - w * 0.5f) * scale, (y - h * 0.5f) * scale, w * scale, h * scale);
    };
    static nk_panel panel;
    const auto saved = context.style.window.fixed_background;
    context.style.window.fixed_background = nk_style_item_color(nk_rgba(0, 0, 0, 0));
    const bool visible = nk_begin(&context, &panel, "DreamcastLoading", bounds, NK_WINDOW_NO_SCROLLBAR);
    context.style.window.fixed_background = saved;
    if (!visible) {
        nk_end(&context);
        return false;
    }
    auto *canvas = nk_window_get_canvas(&context);
    nk_push_scissor(canvas, bounds);
    nk_fill_rect(canvas, bounds, 0, nk_rgba(0, 0, 0, static_cast<int>(255 * background)));
    const auto colour = nk_rgba(255, 255, 255, static_cast<int>(255 * opacity));
    const auto draw = [&](std::uint32_t texture, float x, float y, float size) {
        auto image = nk_image_id(static_cast<int>(texture));
        image.rotate = NK_IMAGE_FLIP_Y;
        nk_draw_image(canvas, rect(x, y, size, size), &image, colour);
    };
    const auto digit = [&](int index, int x, int y, int size = 32) {
        draw(s.digits[index], static_cast<float>(x), static_cast<float>(y), static_cast<float>(size));
    };
    const auto floorTitle = s.floorTitle;
    const int centre = (calendar ? 160 : 240) + (floorTitle ? 20 : 0);
    draw(s.title, 320, static_cast<float>(centre), static_cast<float>(width));
    if (floorTitle && d3t::GetTexture2DDimensions(floorTitle, &width, &height))
        draw(floorTitle, 320, static_cast<float>(centre - 96), static_cast<float>(width) * 0.65f);
    if (s.flags & 8U) {
        const int y = centre + 78;
        if (s.flags & 16U) {
            digit(12, 320, y, 40);
        } else if (s.floor >= -98 && s.floor <= 99) {
            const int number = s.floor > 0 ? s.floor : 1 - s.floor;
            const int x = (s.floor > 0 ? 300 : 340) - (number >= 10 ? 20 : 0);
            if (number >= 10)
                digit(number / 10, x, y, 40);
            digit(number % 10, x + (number >= 10 ? 40 : 0), y, 40);
            digit(s.floor > 0 ? 11 : 10, x + (s.floor > 0 ? (number >= 10 ? 80 : 40) : -40), y, 40);
        }
    }
    if (calendar) {
        digit(months[s.month - 1], 144, 344, 128);
        if (s.month != 5)
            digit(period, SHENMUE_IS_S2 ? 187 : 202, 352, 16);
        if (s.day >= 10)
            digit(s.day / 10, 230, 344);
        digit(s.day % 10, 258, 344);
        digit(comma, 288, 352, 16);
        digit(1, 316, 344);
        digit(9, 344, 344);
        digit(s.year / 10 % 10, 372, 344);
        digit(s.year % 10, 400, 344);
        digit(weekdayFrame, 476, 344, 128);
        digit(weekdays[s.week], 476, 344, 128);
        const int hour = s.hour > 12 ? s.hour - 12 : s.hour;
        const int x = SHENMUE_IS_S1 && hour < 10 ? 220 : 232;
        if (hour >= 10)
            digit(1, x, 296);
        digit(hour % 10, x + 32, 296);
        digit(colon, x + 58, 296);
        digit(s.minute / 10, x + 84, 296);
        digit(s.minute % 10, x + 112, 296);
        digit(s.hour >= 12 ? pm : am, x + 160, 300, 64);
    }
    if (s.label && label > 0) {
        const auto tint = nk_rgba(255, 255, 255, static_cast<int>(label * 255));
        auto caption = nk_subimage_id(s.label, 128, 128, nk_rect(0, 112, 128, 16));
        caption.rotate = NK_IMAGE_FLIP_Y;
        nk_draw_image(canvas, rect(310, 424, 160, 21), &caption, tint);
#if SHENMUE_IS_S1
        auto dot = nk_subimage_id(s.label, 128, 128, nk_rect(0, 96, 16, 16));
        dot.rotate = NK_IMAGE_FLIP_Y;
        nk_draw_image(canvas, rect(400, 424, 20, 21), &dot, tint);
#endif
    }
    nk_end(&context);
    return true;
}
} // namespace shenmue::mods
#endif
