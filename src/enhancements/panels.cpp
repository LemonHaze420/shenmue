#include "enhancements/panels.hpp"
#if SHENMUE_MODS_ENABLED && (SHENMUE_ENHANCEMENT_MISC_MODS_CAMERA || SHENMUE_ENHANCEMENT_MISC_MODS_VMU)
#include "d3t/ui_runtime.hpp"
#if SHENMUE_IS_S1 && SHENMUE_ENHANCEMENT_MISC_MODS_VMU
#include "s1/task/lcdm.hpp"
#endif
#include <algorithm>
#include <cmath>
#include <cstdio>

namespace shenmue::mods {
namespace {
#if SHENMUE_IS_S1
namespace ui = s1;
#else
namespace ui = s2;
#endif
struct Panel {
    nk_panel layout{};
    struct nk_rect bounds;
    struct nk_vec2 dragOffset{};
    bool dragging{};
};
nk_input panelInput{};
nk_user_font panelFont{};
#if SHENMUE_ENHANCEMENT_MISC_MODS_CAMERA
Panel photoPanel{{}, nk_rect(24, 24, 452, 540)};
#endif
#if SHENMUE_IS_S1 && SHENMUE_ENHANCEMENT_MISC_MODS_VMU
Panel vmuPanel{{}, nk_rect(24, 800, 256, 174)};
#endif
bool Contains(const struct nk_rect &rect, const struct nk_vec2 &point) {
    return point.x >= rect.x && point.y >= rect.y && point.x < rect.x + rect.w && point.y < rect.y + rect.h;
}
bool PanelPressed(const Panel &panel) {
    const nk_input &input = ui::GNuklearWindow.input;
    return input.mouse.buttons[NK_BUTTON_LEFT].down && Contains(panel.bounds, input.mouse.pos);
}
void MovePanel(nk_context &context, Panel &panel, const char *name, float dragHeight = 36.0f) {
    const nk_mouse &mouse = context.input.mouse;
    const nk_mouse_button &left = mouse.buttons[NK_BUTTON_LEFT];
    const struct nk_rect dragArea = nk_rect(panel.bounds.x, panel.bounds.y, panel.bounds.w, dragHeight);
    if (left.down && left.clicked && Contains(dragArea, left.clicked_pos)) {
        panel.dragging = true;
        panel.dragOffset = nk_vec2(mouse.pos.x - panel.bounds.x, mouse.pos.y - panel.bounds.y);
    }
    if (!left.down)
        panel.dragging = false;
    if (panel.dragging) {
        panel.bounds.x = std::clamp(mouse.pos.x - panel.dragOffset.x, 0.0f,
            std::fmax(0.0f, static_cast<float>(ui::UI_GetAspectWidth()) - panel.bounds.w));
        panel.bounds.y = std::clamp(mouse.pos.y - panel.dragOffset.y, 0.0f, 1080.0f - panel.bounds.h);
    }
    if (nk_window *window = nk_window_find(&context, name))
        window->bounds = panel.bounds;
    if (Contains(panel.bounds, mouse.pos))
        nk_window_set_focus(&context, name);
}
#if SHENMUE_ENHANCEMENT_MISC_MODS_CAMERA
enum class Control { Move, Turn, Fov, Transition, X, Y, Z, Lock, Previous, Next, Follow, Visibility, Focus, LocalStep, Close };
Control selectedControl = Control::Move;
const char *ControlLabel(Control control, const char *label) {
    static char text[96];
    std::snprintf(text, sizeof(text), "%s%s", selectedControl == control ? "> " : "", label);
    return text;
}
void Property(nk_context &context, Control control, Id id, const char *label, float step) {
    const Option &spec = Spec(id);
    float value = Configured(id);
    nk_property_float(&context, ControlLabel(control, label), spec.minimum, &value, spec.maximum, step, step * 0.1f);
    if (value != Configured(id))
        Set(id, value);
}
void ControllerControls() {
    const PhotoController &pad = GetPhotoController();
    if (!(pad.buttons & 0x100U))
        return;
    PhotoView &view = PhotoCamera();
    Control controls[18]{Control::Move, Control::Turn, Control::Fov};
    int count = 3;
#if SHENMUE_IS_S2
    controls[count++] = Control::Transition;
#endif
    for (Control control : {Control::X, Control::Y, Control::Z, Control::Lock})
        controls[count++] = control;
#if SHENMUE_IS_S1
    controls[count++] = Control::Previous;
    controls[count++] = Control::Next;
    if (view.target)
        for (Control control : {Control::Follow, Control::Visibility, Control::Focus, Control::LocalStep})
            controls[count++] = control;
#endif
    controls[count++] = Control::Close;
    int selected = 0;
    for (int index = 0; index < count; ++index)
        if (controls[index] == selectedControl)
            selected = index;
    selected = (selected + ((pad.pressed & 2U) ? 1 : 0) - ((pad.pressed & 1U) ? 1 : 0) + count) % count;
    selectedControl = controls[selected];
    const int direction = ((pad.pressed & 8U) ? 1 : 0) - ((pad.pressed & 4U) ? 1 : 0);
    const bool activate = (pad.pressed & 0x1000U) != 0;
    const auto adjust = [direction](Id id, float step) { Set(id, Configured(id) + direction * step); };
    switch (selectedControl) {
    case Control::Move: adjust(Id::CameraMoveSpeed, 25); break;
    case Control::Turn: adjust(Id::CameraRotationSpeed, 10); break;
    case Control::Fov: adjust(Id::PhotoFov, 1); break;
    case Control::Transition: adjust(Id::CameraTransitionDistance, 0.1f); break;
    case Control::X: if (!view.locked) view.position.x += direction * 0.1f; break;
    case Control::Y: if (!view.locked) view.position.y += direction * 0.1f; break;
    case Control::Z: if (!view.locked) view.position.z += direction * 0.1f; break;
    case Control::Lock: if (activate) view.locked = !view.locked; break;
    case Control::Previous: if (activate) PhotoTarget(PhotoAction::Previous); break;
    case Control::Next: if (activate) PhotoTarget(PhotoAction::Next); break;
    case Control::Follow: if (activate) view.follow = !view.follow; break;
    case Control::Visibility: if (activate) PhotoTarget(PhotoAction::Visibility); break;
    case Control::Focus: if (activate && !view.locked) FocusPhotoTarget(); break;
    case Control::LocalStep: if (activate) view.localStep = !view.localStep; break;
    case Control::Close: if (activate) ClosePhotoMode(); break;
    }
}
void DrawPhotoMode(nk_context &context) {
    if (!FreeCameraActive())
        return;
    ControllerControls();
    if (!FreeCameraActive())
        return;
    PhotoView &view = PhotoCamera();
    const Vector3 lockedPosition = view.position;
    photoPanel.bounds.h = view.target ? 700.0f : 540.0f;
    MovePanel(context, photoPanel, "PhotoMode");
    if (nk_begin_titled(&context, &photoPanel.layout, "PhotoMode", "Photo mode", photoPanel.bounds,
            NK_WINDOW_BORDER | NK_WINDOW_TITLE)) {
        nk_layout_row_dynamic(&context, 26, 1);
        nk_label(&context, "F6 / L3+R3: return to game", NK_TEXT_LEFT);
        nk_label(&context, "LB + D-pad: panel; A: select", NK_TEXT_LEFT);
        Property(context, Control::Move, Id::CameraMoveSpeed, "Movement", 25);
        Property(context, Control::Turn, Id::CameraRotationSpeed, "Rotation", 10);
        Property(context, Control::Fov, Id::PhotoFov, "Field of view", 1);
#if SHENMUE_IS_S2
        Property(context, Control::Transition, Id::CameraTransitionDistance, "Follow transition", 0.1f);
#endif
        nk_property_float(&context, ControlLabel(Control::X, "X"), -100000, &view.position.x, 100000, 0.1f, 0.01f);
        nk_property_float(&context, ControlLabel(Control::Y, "Y"), -100000, &view.position.y, 100000, 0.1f, 0.01f);
        nk_property_float(&context, ControlLabel(Control::Z, "Z"), -100000, &view.position.z, 100000, 0.1f, 0.01f);
        int locked = view.locked;
        if (nk_checkbox_label(&context, ControlLabel(Control::Lock, "Lock position and rotation"), &locked))
            view.locked = locked != 0;
#if SHENMUE_IS_S1
        nk_layout_row_dynamic(&context, 28, 2);
        if (nk_button_label(&context, ControlLabel(Control::Previous, "Previous target")))
            PhotoTarget(PhotoAction::Previous);
        if (nk_button_label(&context, ControlLabel(Control::Next, "Next target")))
            PhotoTarget(PhotoAction::Next);
        if (view.target) {
            nk_layout_row_dynamic(&context, 26, 1);
            nk_label(&context, view.targetName, NK_TEXT_LEFT);
            int follow = view.follow;
            if (nk_checkbox_label(&context, ControlLabel(Control::Follow, "Follow selected target"), &follow))
                view.follow = follow != 0;
            int visible = view.visible;
            if (nk_checkbox_label(&context, ControlLabel(Control::Visibility, "Show selected target"), &visible))
                PhotoTarget(PhotoAction::Visibility);
            if (nk_button_label(&context, ControlLabel(Control::Focus, "Look at selected target")) && !view.locked)
                FocusPhotoTarget();
            int local = view.localStep;
            if (nk_checkbox_label(&context, ControlLabel(Control::LocalStep, "Step in target's local axes"), &local))
                view.localStep = local != 0;
        }
#endif
        nk_layout_row_dynamic(&context, 26, 3);
        Vector3 step{};
        if (nk_button_label(&context, "-X")) step.x -= 0.1f;
        if (nk_button_label(&context, "+Y")) step.y += 0.1f;
        if (nk_button_label(&context, "+X")) step.x += 0.1f;
        if (nk_button_label(&context, "-Z")) step.z -= 0.1f;
        if (nk_button_label(&context, "-Y")) step.y -= 0.1f;
        if (nk_button_label(&context, "+Z")) step.z += 0.1f;
        const float yaw = view.localStep && view.target ? view.targetYaw : 0;
        view.position.x += std::cos(yaw) * step.x + std::sin(yaw) * step.z;
        view.position.y += step.y;
        view.position.z += std::cos(yaw) * step.z - std::sin(yaw) * step.x;
        nk_layout_row_dynamic(&context, 26, 1);
        if (nk_button_label(&context, ControlLabel(Control::Close, "Return to game")))
            ClosePhotoMode();
        if (view.locked)
            view.position = lockedPosition;
        view.editing = nk_item_is_any_active(&context) != 0;
    }
    nk_end(&context);
}
#endif
#if SHENMUE_IS_S1 && SHENMUE_ENHANCEMENT_MISC_MODS_VMU
void DrawVmu(nk_context &context) {
    if (!Enabled(Id::VmuDisplay))
        return;
    MovePanel(context, vmuPanel, "VmuDisplay", vmuPanel.bounds.h);
    if (nk_begin(&context, &vmuPanel.layout, "VmuDisplay", vmuPanel.bounds, NK_WINDOW_BORDER | NK_WINDOW_NO_SCROLLBAR)) {
        nk_layout_row_dynamic(&context, 144, 1);
        struct nk_rect bounds;
        nk_widget(&bounds, &context);
        nk_command_buffer *canvas = nk_window_get_canvas(&context);
        const float scale = std::floor(std::fmin(bounds.w / 48.0f, bounds.h / 32.0f));
        nk_fill_rect(canvas, bounds, 0, nk_rgb(176, 190, 153));
        bounds.x += (bounds.w - scale * 48) * 0.5f;
        bounds.y += (bounds.h - scale * 32) * 0.5f;
        const auto *lcd = s1::g_lcdmTaskData;
        if (lcd)
            for (unsigned y = 0; y < 32; ++y)
                for (unsigned x = 0; x < 48; ++x)
                    if (lcd->pixels[y * 48 + x])
                        nk_fill_rect(canvas, nk_rect(bounds.x + x * scale, bounds.y + y * scale, scale, scale), 0, nk_rgb(29, 44, 34));
    }
    nk_end(&context);
}
#endif
}
bool PanelsUseMouse() {
    bool visible = false;
#if SHENMUE_ENHANCEMENT_MISC_MODS_CAMERA
    visible = FreeCameraActive();
#endif
#if SHENMUE_IS_S1 && SHENMUE_ENHANCEMENT_MISC_MODS_VMU
    visible |= Enabled(Id::VmuDisplay);
#endif
    return visible;
}
bool PanelsCaptureMouse() {
    bool capture = false;
#if SHENMUE_ENHANCEMENT_MISC_MODS_CAMERA
    capture = FreeCameraActive() && (photoPanel.dragging || PanelPressed(photoPanel));
#endif
#if SHENMUE_IS_S1 && SHENMUE_ENHANCEMENT_MISC_MODS_VMU
    capture |= Enabled(Id::VmuDisplay) && (vmuPanel.dragging || PanelPressed(vmuPanel));
#endif
    return capture;
}
void DrawPanels(nk_context &context) {
    if (!PanelsUseMouse() || !context.style.font)
        return;
    const nk_style previous = context.style;
    const nk_input nativeInput = context.input;
    nk_window *nativeWindow = context.current;
    nk_window *nativeActive = context.active;
    context.current = nullptr;
    context.input = panelInput;
    nk_input_begin(&context);
    nk_input_motion(&context, static_cast<int>(nativeInput.mouse.pos.x), static_cast<int>(nativeInput.mouse.pos.y));
    for (int button = 0; button < NK_BUTTON_MAX; ++button)
        nk_input_button(&context, static_cast<nk_buttons>(button), static_cast<int>(nativeInput.mouse.pos.x),
            static_cast<int>(nativeInput.mouse.pos.y), nativeInput.mouse.buttons[button].down);
    context.input.keyboard = nativeInput.keyboard;
    context.input.mouse.scroll_delta = nativeInput.mouse.scroll_delta;
    nk_input_end(&context);
    ui::UI_ResetNuklearStyle(context);
    panelFont = *previous.font;
    panelFont.height = 24;
    context.style.font = &panelFont;
    context.style.window.fixed_background = nk_style_item_color(nk_rgba(50, 43, 28, 235));
    context.style.window.background = nk_rgb(50, 43, 28);
    context.style.window.header.normal = nk_style_item_color(nk_rgb(63, 74, 79));
    context.style.window.header.active = context.style.window.header.normal;
    context.style.window.header.hover = context.style.window.header.normal;
    context.style.window.header.padding = nk_vec2(6, 6);
    context.style.window.header.label_padding = nk_vec2(0, 0);
    context.style.window.padding = nk_vec2(10, 8);
    context.style.window.spacing = nk_vec2(6, 4);
    context.style.text.color = nk_rgb(255, 255, 255);
    context.style.button.normal = nk_style_item_color(nk_rgb(65, 80, 85));
    context.style.button.hover = nk_style_item_color(nk_rgb(87, 115, 123));
    context.style.button.active = nk_style_item_color(nk_rgb(115, 154, 165));
    context.style.button.text_normal = context.style.text.color;
    context.style.button.text_hover = context.style.text.color;
    context.style.button.text_active = context.style.text.color;
#if SHENMUE_ENHANCEMENT_MISC_MODS_CAMERA
    DrawPhotoMode(context);
#endif
#if SHENMUE_IS_S1 && SHENMUE_ENHANCEMENT_MISC_MODS_VMU
    DrawVmu(context);
#endif
    panelInput = context.input;
    context.input = nativeInput;
    context.style = previous;
    context.current = nativeWindow;
    context.active = nativeActive;
}
}
#endif
