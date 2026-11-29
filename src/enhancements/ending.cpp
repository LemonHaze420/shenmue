#include "enhancements/ending.hpp"
#if SHENMUE_MODS_ENABLED && SHENMUE_ENHANCEMENT_MISC_MODS_ENDING_HANDOFF
#if SHENMUE_IS_S1
#include "s1/ui_internal.hpp"
#include "s1/window.hpp"
#else
#include "s2/ui_internal.hpp"
#include "s2/d3t_renderer.hpp"
#endif
#include <filesystem>
#include <cstdlib>
#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <shellapi.h>
#else
#include <spawn.h>
extern char **environ;
#endif

namespace shenmue::mods {
namespace {
enum class PromptState { Ready, Waiting, Answered };
PromptState promptState;
bool LaunchNextGame() {
#if SHENMUE_IS_S1
    std::error_code error;
    std::filesystem::path root = std::filesystem::current_path(error).parent_path();
    if (const char *configured = std::getenv("SHEN_ROOT"); configured && *configured)
        root = configured;
    std::filesystem::path executable = root / "sm2" / "Shenmue2_e.exe";
    if (!std::filesystem::is_regular_file(executable, error))
        executable = root / "sm2" / "Shenmue2.exe";
    if (!std::filesystem::is_regular_file(executable, error))
        return false;
#if defined(_WIN32)
    return reinterpret_cast<std::intptr_t>(ShellExecuteW(nullptr, L"open", executable.c_str(), nullptr,
        executable.parent_path().c_str(), SW_SHOWNORMAL)) > 32;
#else
    const std::string path = executable.string();
    char *args[]{const_cast<char *>(path.c_str()), nullptr};
    pid_t child;
    return posix_spawn(&child, path.c_str(), nullptr, nullptr, args, environ) == 0;
#endif
#else
#if defined(_WIN32)
    return reinterpret_cast<std::intptr_t>(ShellExecuteW(nullptr, L"open", L"steam://run/878670", nullptr, nullptr, SW_SHOWNORMAL)) > 32;
#else
    char command[] = "xdg-open", url[] = "steam://run/878670";
    char *args[]{command, url, nullptr};
    pid_t child;
    return posix_spawnp(&child, command, nullptr, nullptr, args, environ) == 0;
#endif
#endif
}
void Answer(std::int32_t response) {
    promptState = PromptState::Answered;
    if (response != 2 || !Enabled(Id::NextGame) || !LaunchNextGame())
        return;
#if SHENMUE_IS_S1
    s1::g_shouldQuit = true;
#else
    s2::RequestGameQuit();
#endif
}
#if SHENMUE_IS_S1
void AnswerS1(s1::UIRetry70ManBattlePromptResult response) { Answer(static_cast<std::int32_t>(response)); }
#endif
}
void ResetEndingHandoff() { promptState = PromptState::Ready; }
bool AskNextGame() {
    if (!Enabled(Id::NextGame) || promptState == PromptState::Answered)
        return false;
    if (promptState == PromptState::Ready) {
#if SHENMUE_IS_S1
        if (!s1::d3t::ui_runtime_detail::MessageBox("Launch Shenmue II?", true, 1, AnswerS1, 0))
            return true;
#else
        if (s2::ui_detail::nativePrompt.active)
            return true;
        s2::ui_detail::NativeMessageBox("Launch Shenmue III in Steam?", true, 1, Answer, 0);
#endif
        promptState = PromptState::Waiting;
    }
    return true;
}
}
#endif
