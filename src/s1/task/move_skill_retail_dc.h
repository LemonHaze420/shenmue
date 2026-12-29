#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_MOVE_SKILL_RETAIL_DC_HPP)
#define SHENMUE_S1_TASK_MOVE_SKILL_RETAIL_DC_HPP
#include "shenmue_dc.h"
#include "s1/player_stats_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1

extern const int8_t kMoveSkillBankCounts[4];

struct MoveSkillMaskRecord {
    uint32_t skillBits;
    uint32_t retained04;
    uint32_t retained08;
};

struct MoveSkillTables {
    MoveSkillMaskRecord hand[19];
    MoveSkillMaskRecord leg[18];
    MoveSkillMaskRecord throws[14];
    const MoveSkillMaskRecord *banks[4];
    int8_t shortcutBases[4];
    uint8_t retained278[44];
};





extern const MoveSkillTables kMoveSkillTables;

enum MoveSkillProgressFlags SHEN_ENUM_BASE(uint8_t) { CommitProgress = 1, EaseProgress = 2 };

int32_t UpdateMoveSkill(uint8_t operation, uint8_t animationSet, int16_t move, int16_t value);
void ApplyMoveSkillBits(uint8_t operation, uint8_t animationSet, uint32_t move);
int32_t GetMoveShortcutIndex(uint8_t animationSet, uint32_t move);
int32_t CalculateMoveSkillProgression(uint8_t flags, int32_t increment, int32_t current);
void ApplyMoveUsageSkillProgression(uint8_t flags);

#endif

#endif
