#include "s1/enhancements/local_battle.hpp"
#if SHENMUE_LOCAL_BATTLE_ENABLED
#include "s1/task/vf_internal.hpp"
#include "s1/ui_internal.hpp"
#include "s1/task/cdtt.hpp"
#include "s1/task/mdlm.hpp"
#include <cstring>

namespace shenmue::s1::local_battle {
using namespace vf_detail;
namespace {
enum class Mode { Retail, CoOp, Versus };
Mode mode;
void (*beginBattle)();
bool bypass{}, phoneRequested{}, phoneClosed{}, travelRequested{}, entered{}, injected{};
constexpr shen_name allyName{SHEN_NAME(KIS2)};
void ContinueBattle() {
    if (beginBattle) {
        const auto begin = beginBattle;
        beginBattle = nullptr;
        bypass = true;
        begin();
        bypass = false;
    } else {
        travelRequested = true;
    }
}
void ChooseMode(UIRetry70ManBattlePromptResult answer) {
    if (answer != UIRetry70ManBattlePromptResult::Yes && answer != UIRetry70ManBattlePromptResult::No) {
        beginBattle = nullptr;
        return;
    }
    mode = answer == UIRetry70ManBattlePromptResult::Yes ? Mode::CoOp : Mode::Versus;
    entered = injected = false;
    ContinueBattle();
}
void ChooseLocal(UIRetry70ManBattlePromptResult answer) {
    if (answer == UIRetry70ManBattlePromptResult::Yes) {
        d3t::ui_runtime_detail::MessageBox("Co-op or versus? Yes = co-op, No = versus.", true, 1, ChooseMode, 0);
    } else if (answer == UIRetry70ManBattlePromptResult::No) {
        beginBattle = nullptr;
    } else {
        beginBattle = nullptr;
    }
}
void ChoosePlayers(UIRetry70ManBattlePromptResult answer) {
    if (answer == UIRetry70ManBattlePromptResult::No) {
        mode = Mode::Retail;
        ContinueBattle();
    } else if (answer == UIRetry70ManBattlePromptResult::Yes) {
        ChooseLocal(UIRetry70ManBattlePromptResult::Yes);
    } else {
        beginBattle = nullptr;
    }
}
bool CanTravel() {
    const auto *control = g_mapControlTask ? reinterpret_cast<const MapControlData *>(g_mapControlTask->task_data_ptr) : nullptr;
    const auto *ryo = control ? static_cast<const Character *>(control->ryo) : nullptr;
    return control && !(control->flags & 1U) && ryo && ryo->model && control->scenarioTask && g_mdlmTask && !g_bIsFighting && !g_pFightStage &&
        g_pControlPadController && g_pControlPadController->blockedCanControl == 1 && !SCEN_HasActiveScript() && !CDTT_GetState().task;
}
}
bool Active() {
    return mods::Enabled(mods::Id::LocalBattle) && mode != Mode::Retail && g_sceneId == 3 && g_areaId == SHEN_NAME(MFBT);
}
bool Offer(void (*begin)()) {
    if (bypass || !mods::Enabled(mods::Id::LocalBattle))
        return false;
    beginBattle = begin;
    return d3t::ui_runtime_detail::MessageBox("Play with another player?", true, 1, ChoosePlayers, 0);
}
bool OnDial(const char *digits) {
    if (!mods::Enabled(mods::Id::LocalBattle) || !digits ||
        (std::strcmp(digits, "420") && std::strcmp(digits, "214870") && std::strcmp(digits, "21-4870")))
        return false;
    phoneRequested = true;
    phoneClosed = false;
    return true;
}
void OnPhoneClosed() { phoneClosed = true; }
void Update() {
    if (Active())
        entered = true;
    else if (entered) {
        mode = Mode::Retail;
        entered = injected = false;
    }
    if (phoneRequested && phoneClosed && CanTravel()) {
        phoneRequested = phoneClosed = false;
        beginBattle = nullptr;
        ChoosePlayers(UIRetry70ManBattlePromptResult::Yes);
    }
    if (travelRequested && CanTravel()) {
        travelRequested = false;
        LoadGameModule(SystemModule::Map, 3, SHEN_NAME(MFBT), 99);
    }
}
bool Drives(const VFActor &actor) {
    const VFMAData *game = actor.game;
    if (!Active() || !game || actor.slotIndex >= 6 || actor.slotIndex == game->playerSlot || game->slotHpPoolMode[actor.slotIndex] != 1)
        return false;
    if (mode == Mode::Versus)
        return true;
    return actor.fightStyleIndex == 29 && game->playerSlot >= 0 && game->slotTeamId[actor.slotIndex] == game->slotTeamId[game->playerSlot];
}
bool RejectEnemy(const VFMAData &game, const VFEnemySlot &group) {
    if (!Active() || mode != Mode::Versus || game.battleType != 5 || !group.wave || !group.wave->hpPoolMode)
        return false;
    for (unsigned index = 0; index < 6; ++index)
        if (game.characters[index] && game.slotHpPoolMode[index] != 0)
            return true;
    return false;
}
void PrepareFormation(std::uintptr_t character, std::int8_t hpMode, std::uint8_t team, std::uint8_t style) {
    if (!Active() || mode != Mode::CoOp)
        return;
    if (g_pFightStage && !g_pFightStage->formationCount[0] && !g_pFightStage->formationCount[1])
        injected = false;
    if (injected || hpMode != 1 || team != 1 || style != 50 || !g_mapControlTask)
        return;
    auto *control = reinterpret_cast<MapControlData *>(g_mapControlTask->task_data_ptr);
    Character *ally = control && control->scenarioTask ? CHID_Find(control->scenarioTask, allyName.name) : nullptr;
    if (ally && reinterpret_cast<std::uintptr_t>(ally) != character && vfStageSetupUtil(reinterpret_cast<std::uintptr_t>(ally), nullptr, 1, 0, 200,
            29, 0, 0, 0, 0, 0)) {
        vfConfigureFormationGroup(ally, 0, 0x20000, 70);
        vfConfigureFormationGroup(ally, 0, 0x400, 0x11);
        vfConfigureFormationGroup(ally, 0, 0x400, 0x15);
        injected = true;
    }
}
bool PreserveAlly(std::uint32_t name) { return Active() && mode == Mode::CoOp && name == allyName.name; }
std::int32_t StartSlot(std::int32_t slot, std::int32_t enemies) {
    return Active() && mode == Mode::CoOp && injected && slot == 2 && enemies == 2 ? 4 : slot;
}
}
#endif
