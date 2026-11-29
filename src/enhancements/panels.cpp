#include "enhancements/panels.hpp"
#if SHENMUE_MODS_ENABLED && (SHENMUE_ENHANCEMENT_MISC_MODS_CAMERA || SHENMUE_ENHANCEMENT_MISC_MODS_VMU)
#include "d3t/ui_runtime.hpp"
#if SHENMUE_IS_S1 && SHENMUE_ENHANCEMENT_MISC_MODS_VMU
#include "s1/task/lcdm.hpp"
#endif
#include <cmath>

namespace shenmue::mods {
namespace {
#if SHENMUE_ENHANCEMENT_MISC_MODS_CAMERA
nk_panel photoPanel{};
void Property(nk_context &context, Id id, const char *label, float step) {
    const Option &spec = Spec(id);
    float value = Configured(id);
    nk_property_float(&context, label, spec.minimum, &value, spec.maximum, step, step * 0.1f);
    if (value != Configured(id))
        Set(id, value);
}
void DrawPhotoMode(nk_context &context) {
    if (!FreeCameraActive())
        return;
    PhotoView &view = PhotoCamera();
    if (nk_begin_titled(&context, &photoPanel, "PhotoMode", "Photo mode", nk_rect(24, 24, 440, 660),
            NK_WINDOW_BORDER | NK_WINDOW_MOVABLE | NK_WINDOW_TITLE)) {
        nk_layout_row_dynamic(&context, 32, 1);
        nk_label(&context, "F6/F7: return to Ryo", NK_TEXT_LEFT);
        Property(context, Id::CameraMoveSpeed, "Movement", 25);
        Property(context, Id::CameraRotationSpeed, "Rotation", 10);
        Property(context, Id::PhotoFov, "Field of view", 1);
        nk_property_float(&context, "X", -100000, &view.position.x, 100000, 0.1f, 0.01f);
        nk_property_float(&context, "Y", -100000, &view.position.y, 100000, 0.1f, 0.01f);
        nk_property_float(&context, "Z", -100000, &view.position.z, 100000, 0.1f, 0.01f);
        int locked = view.locked;
        if (nk_checkbox_label(&context, "Lock camera position and rotation", &locked))
            view.locked = locked != 0;
#if SHENMUE_IS_S1
        nk_layout_row_dynamic(&context, 32, 2);
        if (nk_button_label(&context, "Previous target")) PhotoTarget(PhotoAction::Previous);
        if (nk_button_label(&context, "Next target")) PhotoTarget(PhotoAction::Next);
        if (view.target) {
            nk_layout_row_dynamic(&context, 32, 1);
            nk_label(&context, view.targetName, NK_TEXT_LEFT);
            int follow = view.follow;
            if (nk_checkbox_label(&context, "Follow selected target", &follow)) view.follow = follow != 0;
            int visible = view.visible;
            if (nk_checkbox_label(&context, "Show selected target", &visible)) PhotoTarget(PhotoAction::Visibility);
            if (nk_button_label(&context, "Look at selected target")) FocusPhotoTarget();
            int local = view.localStep;
            if (nk_checkbox_label(&context, "Step in target's local axes", &local)) view.localStep = local != 0;
        }
#endif
        nk_layout_row_dynamic(&context, 30, 3);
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
        nk_layout_row_dynamic(&context, 32, 1);
        if (nk_button_label(&context, "Return to game")) ClosePhotoMode();
        view.editing = nk_item_is_any_active(&context) != 0;
    }
    nk_end(&context);
}
#endif
#if SHENMUE_IS_S1 && SHENMUE_ENHANCEMENT_MISC_MODS_VMU
nk_panel vmuPanel{};
void DrawVmu(nk_context &context) {
    if (!Enabled(Id::VmuDisplay))
        return;
    if (nk_begin_titled(&context, &vmuPanel, "VmuDisplay", "VMU", nk_rect(24, 720, 320, 250),
            NK_WINDOW_BORDER | NK_WINDOW_MOVABLE | NK_WINDOW_TITLE | NK_WINDOW_NO_SCROLLBAR)) {
        nk_layout_row_dynamic(&context, 192, 1);
        struct nk_rect bounds;
        nk_widget(&bounds, &context);
        nk_command_buffer *canvas = nk_window_get_canvas(&context);
        const float scale = std::fmin(bounds.w / 48.0f, bounds.h / 32.0f);
        nk_fill_rect(canvas, bounds, 0, nk_rgb(176, 190, 153));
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
void DrawPanels(nk_context &context) {
    const nk_style previous = context.style;
#if SHENMUE_IS_S1
    s1::UI_ResetNuklearStyle(context);
#else
    s2::UI_ResetNuklearStyle(context);
#endif
#if SHENMUE_ENHANCEMENT_MISC_MODS_CAMERA
    DrawPhotoMode(context);
#endif
#if SHENMUE_IS_S1 && SHENMUE_ENHANCEMENT_MISC_MODS_VMU
    DrawVmu(context);
#endif
    context.style = previous;
}
}
#endif
