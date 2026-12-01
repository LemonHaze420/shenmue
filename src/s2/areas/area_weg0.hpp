#pragma once
#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/common/et_darts.h"
#include "s2/areas/common/et_npc_load.h"
#include "s2/areas/area_jukebox.hpp"
#include "s2/qte_game_entry.hpp"
static ConditionalNpcLoadEntry dartNpcLoads[] = {{SHEN_NAME4('X', 'H', 'O', '_'), {10000, 0, 0}, 0, 0xf002, -1, AreConditionalNpcLoadsPending},
    {SHEN_NAME4('H', 'L', 'N', '_'), {10000, 0, 0}, 0, 0xf002, -1, AreConditionalNpcLoadsPending}, {0xffffffffU, {0, 0, 0}, 0, 0, 0, 0}};
static EventDartsPlacement dartPlacements[] = {
    {0, {0, 16384, 0}, {203.10000610351562f, 100.80000305175781f, 97.0f}, SHEN_NAME4('D', 'A', 'R', '1'), SHEN_NAME4('D', 'A', 'R', '2')},
    {1, {0, 16384, 0}, {203.10000610351562f, 100.80000305175781f, 95.0f}, SHEN_NAME4('D', 'A', 'R', '2'), SHEN_NAME4('D', 'A', 'R', '2')},
    {1, {0, 16384, 0}, {203.10000610351562f, 100.80000305175781f, 97.0f}, SHEN_NAME4('D', 'A', 'R', '1'), SHEN_NAME4('D', 'A', 'R', '1')},
    {0, {0, 49152, 0},
        {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            210.88f,
#else
            210.8769989013672f,
#endif
            100.80000305175781f, 94.0999984741211f},
        SHEN_NAME4('D', 'A', 'R', '3'), SHEN_NAME4('D', 'A', 'R', '3')}};
static EventDartsEnemy primaryEnemy = {SHEN_NAME4('X', 'H', 'O', '_'), 4, 0, 0};
static EventDartsEnemy alternateEnemy = {SHEN_NAME4('H', 'L', 'N', '_'), 2, 0, 0};
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
static shen_name dartVisibility[] = {SHEN_NAME4('D', 'R', 'T', '0'), SHEN_NAME4('D', 'R', 'T', '1'), SHEN_NAME4('D', 'R', 'T', '2'),
    SHEN_NAME4('T', 'I', 'T', 'L'), SHEN_NAME4('M', 'I', 'T', '1'), SHEN_NAME4('M', 'I', 'T', '2'), SHEN_NAME4('M', 'I', 'T', '3'),
    SHEN_NAME4('Q', 'T', 'L', '1'), SHEN_NAME4('Q', 'T', 'L', '2'), SHEN_NAME4('Q', 'T', 'L', '3'), SHEN_NAME4('Q', 'T', 'E', 'M'),
    SHEN_NAME4('V', 'M', '0', '0'), SHEN_NAME4('N', 'U', 'L', 'L')};
static shen_name jukeboxVisibility[] = {SHEN_NAME4('J', 'B', 'O', 'X'), SHEN_NAME4('S', 'T', '0', '1'), SHEN_NAME4('S', 'T', '0', '2'),
    SHEN_NAME4('S', 'T', '0', '3'), SHEN_NAME4('S', 'T', '0', '4'), SHEN_NAME4('S', 'T', '0', '5'), SHEN_NAME4('S', 'T', '0', '6'),
    SHEN_NAME4('S', 'T', '0', '7'), SHEN_NAME4('S', 'T', '0', '8'), SHEN_NAME4('S', 'T', '0', '9'), SHEN_NAME4('S', 'T', '1', '0'),
    SHEN_NAME4('S', 'T', '1', '1'), SHEN_NAME4('S', 'T', '1', '2'), SHEN_NAME4('S', 'T', '1', '3'), SHEN_NAME4('S', 'T', '1', '4'),
    SHEN_NAME4('S', 'T', '1', '5'), SHEN_NAME4('S', 'T', '1', '6'), SHEN_NAME4('S', 'T', '1', '7'), SHEN_NAME4('S', 'T', '1', '8'),
    SHEN_NAME4('S', 'T', '1', '9'), SHEN_NAME4('S', 'T', '2', '0'), SHEN_NAME4('N', 'U', 'L', 'L')};
#endif

void AreaMain(unsigned int parameter);
void AreaCleanup(int night);
void WEG0LoadAudio(int night);
void WEG0MainLoop(void *data);
void DispatchKhin(void);
void UpdateVisibility(void);
int GetPlayerRegion(Vector3 *position);
#else
#include "s2/area_event.hpp"
#include "s2/npc_package.hpp"
namespace shenmue::s2::areas {
inline constexpr ConditionalNpcLoadEntry areaWEG0DartsNpcLoads[]{
    {.character = SHEN_NAME(XHO_), .position = {10000, 0, 0}, .motion = 0xf002, .storyFlag = -1, .condition = AreConditionalNpcLoadsPending},
    {.character = SHEN_NAME(HLN_), .position = {10000, 0, 0}, .motion = 0xf002, .storyFlag = -1, .condition = AreConditionalNpcLoadsPending},
    {.character = shen_name{0xffffffffU}}};
void AreaWEG0Init();
void AreaWEG0Main(std::uint32_t startParameters);
void AreaWEG0Cleanup(std::int32_t night, std::uint32_t flags);
extern const GameplayAreaDefinition areaWEG0GameplayDefinition;
} // namespace shenmue::s2::areas

#endif
