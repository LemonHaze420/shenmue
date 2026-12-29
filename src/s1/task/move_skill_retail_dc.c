#include "shenmue_dc.h"
#include "s1/task/move_skill_retail_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/task/moves_state_retail_dc.h"
#include "s1/task/vf_internal_dc.h"

#include <string.h>

#if !MATCHING
void PAUS_SetFreeState();
#endif

#if !defined(SHENMUE_S1_SHC)
void ApplyMoveUsageSkillProgression(uint8_t flags) {
    int32_t index;
    for (index = 0; index < 20; ++index) {
        int32_t bank;
        uint16_t progress[3];
        for (bank = 0; bank < 3; ++bank) {
            progress[bank] = ((uint16_t)(CalculateMoveSkillProgression(
                flags, ((int16_t)(g_wzogUsageCounts[bank][index])), ((int16_t)(g_playerStats.moveSets[bank].learnValue[index])))));
        }
        if (flags & CommitProgress) {
            int16_t previous[3];
            previous[0] = ((int16_t)(g_playerStats.moveSets[0].learnValue[index]));
            previous[1] = ((int16_t)(g_playerStats.moveSets[1].learnValue[index]));
            previous[2] = ((int16_t)(g_playerStats.moveSets[2].learnValue[index]));
            for (bank = 0; bank < 3; ++bank)
                g_playerStats.moveSets[bank].learnValue[index] = progress[bank];
            for (bank = 0; bank < 3; ++bank) {
                MoveSetRuntimeState *moves = &(g_playerStats.moveSets[bank]);
                if (((int16_t)(moves->moveValue[index])) != -1 && previous[bank] < 12 && ((int16_t)(moves->learnValue[index])) >= 12)
                    UpdateMoveSkill(0, ((uint8_t)(bank + 1)), ((int16_t)(moves->moveValue[index])), ((int16_t)(moves->learnValue[index])));
            }
            progress[0] = 0;
            progress[1] = 0;
            progress[2] = 0;
        }
        for (bank = 0; bank < 3; ++bank)
            g_wzogUsageCounts[bank][index] = progress[bank];
    }
}

#endif

MoveSetRuntimeState *const kMoveSetStates[4] = {nullptr, &g_playerStats.moveSets[0], &g_playerStats.moveSets[1], &g_playerStats.moveSets[2]};

int16_t AccessMoveUsage(uint8_t animationSet, int16_t move, int16_t amount);

int8_t FindMoveSetEntry(uint8_t animationSet, int8_t move) {
    int8_t index;
    const MoveSetRuntimeState *set;
    if (animationSet >= 1 && animationSet <= 3) {
        set = kMoveSetStates[animationSet];
        for (index = 0; index < 20; ++index) {
            if (((int16_t)(set->moveValue[index])) == move)
                return index;
        }
    }
    return -1;
}

int32_t GetMoveSetEntryMove(uint8_t animationSet, int8_t index) {
    const MoveSetRuntimeState *set;
    if (animationSet < 1 || animationSet > 3)
        return -1;
    set = kMoveSetStates[animationSet];
    if (index >= ((int8_t)(set->count)))
        return -1;
    return ((int16_t)(set->moveValue[index]));
}

void DecodeMoveShortcut(uint8_t shortcut, int8_t *decoded) {
    uint8_t set;
    const int8_t *bases = kMoveSkillTables.shortcutBases;
    decoded[0] = 0;
    decoded[1] = -1;
    for (set = 1; set < 4; ++set) {
        if (shortcut < ((const uint8_t *)(bases))[set + 1]) {
            decoded[0] = set;
            decoded[1] = shortcut - bases[set];
            return;
        }
    }
}

int32_t GetMoveShortcutIndex(uint8_t animationSet, uint32_t move) {
    const int8_t *bases;
    if (animationSet < 1 || animationSet > 3 || ((uint8_t)(move)) >= 20)
        return -1;
    bases = kMoveSkillTables.shortcutBases;
    return ((int32_t)(bases[animationSet] + move));
}

#if defined(SHENMUE_S1_SHC)
uint16_t GetMovePreviewAnimation(uint8_t animationSet, uint8_t move) {
    const MoveSkillMaskRecord *bank = kMoveSkillTables.banks[animationSet];
    const uint16_t *record;
    bank += move;
    record = (const uint16_t *)bank;
    if (AccessMoveUsage(animationSet, move, 0) >= 56) {
        uint16_t animation = record[3];
        if (animation)
            return animation;
    }
    return record[2];
}

uint8_t vfMoveAICommand(uint8_t move) {
    int8_t decoded[2];
    const MoveSkillMaskRecord *bank;
    DecodeMoveShortcut(move, decoded);
    if (decoded[1] == -1)
        return 0;
    bank = kMoveSkillTables.banks[decoded[0]];
    return ((const uint8_t *)&bank[decoded[1]])[8];
}
#endif

int32_t SetMoveShortcut(animationSet, move)
    int16_t animationSet;
    int16_t move;
{
    int32_t shortcut;
    if (((int8_t)(shortcut = GetMoveShortcutIndex(animationSet, move))) != -1) {
        g_playerStats.unknownSettings2f = ((uint8_t)(shortcut));
        return 1;
    }
    return 0;
}

void GetMoveShortcutSelection(int16_t *set, int16_t *move) {
    int8_t decoded[2];
    int8_t shortcut;
    *set = *move = 0;
    shortcut = ((int8_t)(g_playerStats.unknownSettings2f));
    if (shortcut == -1)
        return;
    DecodeMoveShortcut(shortcut, decoded);
    if (decoded[1] == -1)
        return;
    *set = decoded[0];
    *move = decoded[1];
}

void ApplyMoveSkillBits(uint8_t operation, uint8_t animationSet, uint32_t move) {
    uint32_t packed;
    uint32_t bits;
    uint8_t bank;
    int32_t *skill;
    int32_t shortcut;
    if (animationSet >= 1 && animationSet <= 3 && ((uint8_t)(move)) < 20) {
        packed = kMoveSkillTables.banks[animationSet][((uint8_t)(move))].skillBits;
        bank = (packed >> 30) & 3;
        bits = packed & 0x3fffffffU;
        skill = &g_playerStats.currentVfSkill[bank];
        switch (operation) {
        case 0:
            *skill |= bits;
            shortcut = GetMoveShortcutIndex(animationSet, move);
            if (((int8_t)(shortcut)) != -1)
                g_playerStats.unknownSettings2e = ((uint8_t)(shortcut));
            break;
        case 1:
            *skill &= ~bits;
            shortcut = GetMoveShortcutIndex(animationSet, move);
            if (((int8_t)(shortcut)) != -1) {
                if (((int8_t)(shortcut)) == ((int8_t)(g_playerStats.unknownSettings2e)))
                    g_playerStats.unknownSettings2e = 0;
                if (((int8_t)(shortcut)) == ((int8_t)(g_playerStats.unknownSettings2f)))
                    g_playerStats.unknownSettings2f = 0;
            }
            break;
        }
    }
}

#if defined(SHENMUE_S1_SHC)
bool vfHasSkillFlags(uint32_t flags) {
    const uint8_t bank = flags >> 30;
    flags &= 0x3fffffffU;
    if (flags & (uint32_t)g_playerStats.currentVfSkill[bank])
        return true;
    return false;
}
#endif

int32_t GetMoveAnimTypeForProgress(const VFMAData *game, int16_t progress) {
    int32_t type;
    if (progress < 12 && game->battleType != 4)
        type = 0;
    else if (progress < 56)
        type = 1;
    else if (progress < 100)
        type = 2;
    else
        type = 3;
    return type;
}

void SetMoveAnimTypeFromProgress(game, animationSet, move)
    const VFMAData *game;
    int8_t animationSet;
    int8_t move;
{
    int8_t *entry;
    int16_t progress;
    progress = AccessMoveUsage(animationSet, move, 0);
    entry = ((int8_t *)(g_vfMoveAnimTypeLut)) + ((int8_t)((animationSet - 1) * 20)) + move;
    *entry = GetMoveAnimTypeForProgress(game, progress);
}

#if defined(SHENMUE_S1_SHC)
void vfInitAnimTypeLUTForGame(VFMAData *game) {
    int8_t bank;
    int8_t index;
    int32_t animationSet;
    int32_t move;
    for (bank = 0; bank < 3; ++bank) {
        animationSet = bank + 1;
        for (index = 0; index < 20; ++index)
            g_vfMoveAnimTypeLut[bank][index] = 0;
        for (index = 0; index < 20; ++index) {
            if ((int8_t)(move = GetMoveSetEntryMove(animationSet, index)) != -1)
                SetMoveAnimTypeFromProgress(game, animationSet, move);
        }
    }
}
#endif

void figpResolveAnimID(const VFMAData *game) {
    int8_t bank;
    int8_t index;
    int32_t animationSet;
    int32_t move;
    for (bank = 0; bank < 3; ++bank) {
        animationSet = bank + 1;
        for (index = 0; index < 20; ++index) {
            if ((int8_t)(move = GetMoveSetEntryMove(animationSet, index)) != -1)
                SetMoveAnimTypeFromProgress(game, animationSet, move);
        }
    }
}

int32_t AccessMoveAnimType(operation, shortcut, value)
    int8_t value;
    uint8_t operation;
    uint8_t shortcut;
{
    int8_t decoded[2];
    int8_t *row;
    int8_t move;
    int8_t set;
    DecodeMoveShortcut(shortcut, decoded);
    move = decoded[1];
    if (move == -1)
        return -1;
    set = decoded[0];
    row = ((int8_t *)(g_vfMoveAnimTypeLut)) + ((int8_t)((set - 1) * 20));
    switch (operation) {
    case 0:
        return row[move];
    case 1:
        row[move] = value;
        break;
    }
    return -1;
}

#if defined(SHENMUE_S1_SHC)
void vfRegisterAnimSetMoveUsage(uint8_t fighterId) {
    int8_t decoded[2];
    int8_t move;
    int8_t set;
    DecodeMoveShortcut(fighterId, decoded);
    if ((move = decoded[1]) == -1)
        return;
    set = decoded[0];
    AccessMoveUsage(set, move, 1);
}
#endif

void vfUnlockFreeBattleMove(game, fighterId)
    VFMAData *game;
    uint8_t fighterId;
{
    int8_t decoded[2];
    register VFMAData *work;
    register int8_t *out;
    int8_t move;
    int8_t set;
    int8_t index;
    const MoveSetRuntimeState *state;
    out = decoded;
    work = game;
    DecodeMoveShortcut(fighterId, out);
    move = out[1];
    if (move == -1)
        return;
    set = out[0];
    index = FindMoveSetEntry(set, move);
    state = kMoveSetStates[set];
    if (((int16_t)(state->learnValue[index])) >= 12)
        return;
    if (work->flags & 0x3bU)
        return;
    AccessMoveAnimType(1, fighterId, 1);
    UpdateMoveSkill(0, set, move, 12);
    EnqueueEWZO(0, set, move);
    SICN_SetUiStateBits(2, 1);
    work->flags |= 0x10U;
    PAUS_SetFreeState();
    CAME_SetLookAroundEnabled(0);
}

#if defined(SHENMUE_S1_SHC)
float VF_GetAnimSetImpactScale(uint8_t animSetIndex) {
    int8_t decoded[2];
    uint8_t progress;
    DecodeMoveShortcut(animSetIndex, decoded);
    if (!decoded[0])
        return 1.0f;
    progress = kMoveSetStates[decoded[0]]->learnValue[decoded[1]];
    return progress * 0.002f + 1.0f;
}
#endif

#endif
