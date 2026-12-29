#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/char_hand_dc.h"
#include "s1/task/char_dc.h"
#include "s1/model_loader_dc.h"
#include "platform/dc/sdk_dc.h"
#include <string.h>

void mhndApplyRightHandPose(Mt5Object *hand, const HandPoseRecord *pose) {
    Mt5Object *node;
    if (!pose || !hand)
        return;
    hand->rotation.x = pose->values[0];
    hand->rotation.y = pose->values[1];
    hand->rotation.z = pose->values[2];
    node = shenGetNodeByChildIdx(hand, 25);
    if (node) {
        Mt5Object *child;
        node->rotation.z = pose->values[3];
        child = shenGetNodeByChildIdx(node, 26);
        if (child)
            child->rotation.z = node->rotation.z;
    }
    node = shenGetNodeByChildIdx(hand, 28);
    if (node) {
        node->rotation.y = pose->values[4];
        node->rotation.z = pose->values[5];
        node = shenGetNodeByChildIdx(node, 29);
        if (node)
            node->rotation.y = pose->values[6];
    }
    node = shenGetNodeByChildIdx(hand, 31);
    if (node) {
        node->rotation.y = pose->values[7];
        node->rotation.z = pose->values[8];
        node = shenGetNodeByChildIdx(node, 32);
        if (node)
            node->rotation.y = pose->values[9];
    }
}

void mhndCaptureRightHandPose(Mt5Object *hand, HandPoseRecord *pose) {
    Mt5Object *node;
    if (!pose || !hand)
        return;
    pose->values[0] = hand->rotation.x;
    pose->values[1] = hand->rotation.y;
    pose->values[2] = hand->rotation.z;
    node = shenGetNodeByChildIdx(hand, 25);
    if (node)
        pose->values[3] = node->rotation.z;
    node = shenGetNodeByChildIdx(hand, 28);
    if (node) {
        pose->values[4] = node->rotation.y;
        pose->values[5] = node->rotation.z;
        node = shenGetNodeByChildIdx(node, 29);
        if (node)
            pose->values[6] = node->rotation.y;
    }
    node = shenGetNodeByChildIdx(hand, 31);
    if (node) {
        pose->values[7] = node->rotation.y;
        pose->values[8] = node->rotation.z;
        node = shenGetNodeByChildIdx(node, 32);
        if (node)
            pose->values[9] = node->rotation.y;
    }
}

void mhndApplyLeftHandPose(Mt5Object *hand, const HandPoseRecord *pose) {
    Mt5Object *node;
    if (!pose || !hand)
        return;
    hand->rotation.x = pose->values[0];
    hand->rotation.y = pose->values[1];
    hand->rotation.z = pose->values[2];
    node = shenGetNodeByChildIdx(hand, 40);
    if (node) {
        Mt5Object *child;
        node->rotation.z = pose->values[3];
        child = shenGetNodeByChildIdx(node, 26);
        if (child)
            child->rotation.z = node->rotation.z;
    }
    node = shenGetNodeByChildIdx(hand, 43);
    if (node) {
        node->rotation.y = pose->values[4];
        node->rotation.z = pose->values[5];
        node = shenGetNodeByChildIdx(node, 44);
        if (node)
            node->rotation.y = pose->values[6];
    }
    node = shenGetNodeByChildIdx(hand, 46);
    if (node) {
        node->rotation.y = pose->values[7];
        node->rotation.z = pose->values[8];
        node = shenGetNodeByChildIdx(node, 47);
        if (node)
            node->rotation.y = pose->values[9];
    }
}

void mhndCaptureLeftHandPose(Mt5Object *hand, HandPoseRecord *pose) {
    Mt5Object *node;
    if (!pose || !hand)
        return;
    pose->values[0] = hand->rotation.x;
    pose->values[1] = hand->rotation.y;
    pose->values[2] = hand->rotation.z;
    node = shenGetNodeByChildIdx(hand, 40);
    if (node)
        pose->values[3] = node->rotation.z;
    node = shenGetNodeByChildIdx(hand, 43);
    if (node) {
        pose->values[4] = node->rotation.y;
        pose->values[5] = node->rotation.z;
        node = shenGetNodeByChildIdx(node, 44);
        if (node)
            pose->values[6] = node->rotation.y;
    }
    node = shenGetNodeByChildIdx(hand, 46);
    if (node) {
        pose->values[7] = node->rotation.y;
        pose->values[8] = node->rotation.z;
        node = shenGetNodeByChildIdx(node, 47);
        if (node)
            pose->values[9] = node->rotation.y;
    }
}

void mhndAllocate(HandPoseWork *work) {
    memset(work, 0, sizeof(*work));
    work->right.hand = 0;
    work->right.poseIndex = -3;
    work->left.hand = 1;
    work->left.poseIndex = -3;
}

void mhndInitHandPoseBlendState(
    HandPoseBlendState *state, Mt5Object *node, const HandPoseRecord *current, const HandPoseRecord *target, int32_t hand, int32_t poseIndex, int32_t frames) {
    HandPoseRecord *const from = &state->current;
    HandPoseRecord *const to = &state->target;
    uint32_t index;
    state->node = node;
    state->hand = hand;
    state->poseIndex = poseIndex;
    state->framesRemaining = frames;
    memcpy(from, current, sizeof(*current));
    memcpy(to, target, sizeof(*target));
    for (index = 0; index < 10; ++index)
        state->step[index] = (((int16_t)(to->values[index])) - ((int16_t)(from->values[index]))) / frames;
}

void mhndBeginHandPoseBlend(HandPoseWork *work, Mt5Object *model, int32_t hand, int32_t poseIndex, int32_t frames) {
    HandPoseRecord current;
    int8_t handOffset;
    HandPoseBlendState *state;
    int16_t offset;
    Mt5Object *node;
    if (poseIndex >= 15)
        return;
    offset = ((int16_t)(poseIndex * sizeof(kMhndHandPoses[0])));
    handOffset = ((int8_t)(hand * sizeof(HandPoseRecord)));
    switch (hand) {
    case 0:
        state = &work->right;
        node = shenGetNodeByChildIdx(model, -65);
        if (!node)
            return;
        mhndCaptureRightHandPose(node, &current);
        mhndInitHandPoseBlendState(state, node, &current, (const HandPoseRecord *)(offset + (const SHEN_BYTE *)kMhndHandPoses + handOffset), hand, poseIndex, frames);
        break;
    case 1:
        state = &work->left;
        node = shenGetNodeByChildIdx(model, -66);
        if (!node)
            return;
        mhndCaptureLeftHandPose(node, &current);
        mhndInitHandPoseBlendState(state, node, &current, (const HandPoseRecord *)(offset + (const SHEN_BYTE *)kMhndHandPoses + handOffset), hand, poseIndex, frames);
        break;
    case 2:
        node = shenGetNodeByChildIdx(model, -65);
        if (node) {
            mhndCaptureRightHandPose(node, &current);
            mhndInitHandPoseBlendState(&work->right, node, &current, &((const HandPoseRecord *)(((const SHEN_BYTE *)(kMhndHandPoses)) + offset))[0], 0, poseIndex, frames);
        }
        node = shenGetNodeByChildIdx(model, -66);
        if (node) {
            mhndCaptureLeftHandPose(node, &current);
            mhndInitHandPoseBlendState(&work->left, node, &current, &((const HandPoseRecord *)(((const SHEN_BYTE *)(kMhndHandPoses)) + offset))[1], 1, poseIndex, frames);
        }
        break;
    }
}

void mhndBeginHandTargetBlend(HandPoseWork *work, Mt5Object *model, int32_t hand, const HandPoseRecord *target, int32_t frames) {
    HandPoseRecord current;
    HandPoseBlendState *state;
    Mt5Object *node;
    int32_t poseIndex = -1;
    switch (hand) {
    case 0:
        state = &work->right;
        node = shenGetNodeByChildIdx(model, -65);
        if (!node)
            return;
        mhndCaptureRightHandPose(node, &current);
        mhndInitHandPoseBlendState(state, node, &current, target, hand, poseIndex, frames);
        break;
    case 1:
        state = &work->left;
        node = shenGetNodeByChildIdx(model, -66);
        if (!node)
            return;
        mhndCaptureLeftHandPose(node, &current);
        mhndInitHandPoseBlendState(state, node, &current, target, hand, poseIndex, frames);
        break;
    case 2:
        node = shenGetNodeByChildIdx(model, -65);
        if (node) {
            mhndCaptureRightHandPose(node, &current);
            mhndInitHandPoseBlendState(&work->right, node, &current, target, 0, poseIndex, frames);
        }
        node = shenGetNodeByChildIdx(model, -66);
        if (node) {
            mhndCaptureLeftHandPose(node, &current);
            mhndInitHandPoseBlendState(&work->left, node, &current, target, 1, poseIndex, frames);
        }
        break;
    }
}

void mhndAdvanceHandPoseBlend(HandPoseBlendState *state, int32_t hand) {
    uint32_t index;
    int32_t *const current = state->current.values;
    if (state->framesRemaining > 0) {
        const int32_t *step = state->step;
        for (index = 0; index < 10; ++index)
            current[index] += (uint32_t)step[index];
    } else {
        const int32_t *target = state->target.values;
        for (index = 0; index < 10; ++index)
            current[index] = target[index];
    }
    switch (hand) {
    case 0:
        mhndApplyRightHandPose(state->node, (const HandPoseRecord *)current);
        break;
    case 1:
        mhndApplyLeftHandPose(state->node, (const HandPoseRecord *)current);
        break;
    }
}

void ProcessHandCommands(Character *character, HandCommandState *command, HandPoseBlendState *blend) {
    do {
        switch (command->mode) {
        case 0:
            return;
        case 14:
            command->mode = *command->cursor;
            command->cursor++;
            switch (command->mode) {
            case 1:
            case 2:
            case 3:
            case 4:
                command->command = command->mode;
                command->mode = 14;
                break;
            case 5:
                command->cursor = command->loopStart;
                command->mode = 14;
                break;
            case 6:
                command->framesRemaining = *command->cursor;
                command->cursor++;
                break;
            case 8:
                command->loopStart = command->cursor;
                command->mode = 14;
                break;
            case 9:
                command->loopEnd = command->cursor;
                command->mode = 14;
                break;
            case 10:
                if (--command->loopCount >= 0)
                    command->cursor = command->loopEnd;
                command->mode = 14;
                break;
            case 11: {
                const int32_t pose = command->cursor[0];
                const int32_t frames = command->cursor[1];
                command->cursor += 2;
                mhndApplyCharaHandPose(character, blend->hand, pose, frames);
                command->mode = 7;
                break;
            }
            case 12: {
                int32_t frames;
                const HandPoseRecord *const target = ((const HandPoseRecord *)(command->cursor));
                command->cursor += 10;
                frames = *command->cursor;
                command->cursor++;
                mhndApplyCharaHandTarget(character, blend->hand, target, frames);
                command->mode = 7;
                break;
            }
            case 13:
                command->callback = ((HandCommandStateCallback)(((uintptr_t)(*command->cursor))));
                command->cursor++;
                break;
            default:
                command->mode = 0;
                break;
            }
            break;
        case 7:
            if (!blend->node)
                command->mode = 14;
            break;
        case 6:
            if (--command->framesRemaining < 0)
                command->mode = 14;
            break;
        case 13:
            command->callback(character, command, blend);
            break;
        }
    } while (command->mode == 14);
}

void MHND_Callback(Character *character, void *payload) {
#if SHENMUE_IS_S1
    Mt5Object *left;
#endif
    HandPoseWork *const work = ((HandPoseWork *)(payload));
#if SHENMUE_IS_S1
    Mt5Object *const right = shenGetNodeByChildIdx(((Mt5Object *)(character->model)), -65);
    if (work->right.node)
        work->right.node = right;
#endif
    if (work->rightCommand.mode)
        ProcessHandCommands(character, &work->rightCommand, &work->right);
    if (work->right.node) {
        --work->right.framesRemaining;
        mhndAdvanceHandPoseBlend(&work->right, 0);
        if (work->right.framesRemaining < 0)
            work->right.node = nullptr;
    }
#if SHENMUE_IS_S1
    left = shenGetNodeByChildIdx(((Mt5Object *)(character->model)), -66);
    if (work->left.node)
        work->left.node = left;
#endif
    if (work->leftCommand.mode)
        ProcessHandCommands(character, &work->leftCommand, &work->left);
    if (work->left.node) {
        --work->left.framesRemaining;
        mhndAdvanceHandPoseBlend(&work->left, 1);
        if (work->left.framesRemaining < 0)
            work->left.node = nullptr;
    }
}

void mhndApplyCharaHandPose(Character *character, int32_t hand, int32_t poseIndex, int32_t frames) {
    HandPoseWork *work;
#if SHENMUE_IS_S1
    Mt5Object *model;
#endif
#if SHENMUE_IS_S1
#else
    Mt5Object *model;
#endif
    if (!character || poseIndex >= 15 || hand >= 3)
        return;
#if SHENMUE_IS_S1
    model = ((Mt5Object *)(character->model));
#else
    model = ((Mt5Object *)(character->attachmentControl));
#endif
    work = ((HandPoseWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_MHND))));
    if (work) {
        if (hand == 0) {
            work->rightCommand.mode = 0;
            work->right.poseIndex = poseIndex;
        } else if (hand == 1) {
            work->leftCommand.mode = 0;
            work->left.poseIndex = poseIndex;
        } else if (hand == 2) {
            work->rightCommand.mode = 0;
            work->leftCommand.mode = 0;
            work->right.poseIndex = poseIndex;
            work->left.poseIndex = poseIndex;
        }
    }
    if (!model)
        return;
    if (frames <= 1) {
        const HandPoseRecord *poses;
        switch (hand) {
        case 0:
            if (work)
                work->right.node = nullptr;
            poses = ((const HandPoseRecord *)(((const SHEN_BYTE *)(kMhndHandPoses)) + ((int16_t)(poseIndex * sizeof(kMhndHandPoses[0])))));
            mhndApplyRightHandPose(shenGetNodeByChildIdx(model, -65), &poses[0]);
            return;
        case 1:
            if (work)
                work->left.node = nullptr;
            poses = ((const HandPoseRecord *)(((const SHEN_BYTE *)(kMhndHandPoses)) + ((int16_t)(poseIndex * sizeof(kMhndHandPoses[0])))));
            mhndApplyLeftHandPose(shenGetNodeByChildIdx(model, -66), &poses[1]);
            return;
        case 2:
            if (work) {
                work->right.node = nullptr;
                work->left.node = nullptr;
            }
            poses = ((const HandPoseRecord *)(((const SHEN_BYTE *)(kMhndHandPoses)) + ((int16_t)(poseIndex * sizeof(kMhndHandPoses[0])))));
            mhndApplyRightHandPose(shenGetNodeByChildIdx(model, -65), &poses[0]);
            mhndApplyLeftHandPose(shenGetNodeByChildIdx(model, -66), &poses[1]);
            return;
        }
        return;
    }
    if (work) {
#if SHENMUE_IS_S1
        CHAR_SetComponentActive(character, SHEN_NAME_VALUE(COMPONENT_MHND), 1);
#else
        CHAR_SetComponentActive(character, COMPONENT_MHND, 1);
#endif
    } else {
        work = ((HandPoseWork *)(AllocateHeapMemoryMODL(character, SHEN_NAME_VALUE(COMPONENT_MHND), sizeof(HandPoseWork), MHND_Callback)));
        mhndAllocate(work);
    }
    mhndBeginHandPoseBlend(work, model, hand, poseIndex, frames);
}

void mhndApplyCharaHandTarget(Character *character, int32_t hand, const HandPoseRecord *target, int32_t frames) {
    HandPoseWork *work;
    Mt5Object *model;
    if (!character || hand >= 3)
        return;
#if SHENMUE_IS_S1
    {
        void *const *modelSlot = &character->model;
        model = (Mt5Object *)*modelSlot;
    }
#else
    model = ((Mt5Object *)(character->attachmentControl));
#endif
    work = ((HandPoseWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_MHND))));
    if (work) {
        switch (hand) {
        case 0:
            work->rightCommand.mode = 0;
            work->right.poseIndex = -1;
            break;
        case 1:
            work->leftCommand.mode = 0;
            work->left.poseIndex = -1;
            break;
        case 2:
            work->rightCommand.mode = 0;
            work->leftCommand.mode = 0;
            work->right.poseIndex = -1;
            work->left.poseIndex = -1;
            break;
        }
    }
    if (!model)
        return;
    if (frames <= 1) {
        switch (hand) {
        case 0:
            if (work)
                work->right.node = nullptr;
            mhndApplyRightHandPose(shenGetNodeByChildIdx(model, -65), target);
            return;
        case 1:
            if (work)
                work->left.node = nullptr;
            mhndApplyLeftHandPose(shenGetNodeByChildIdx(model, -66), target);
            return;
        case 2:
            if (work) {
                work->right.node = nullptr;
                work->left.node = nullptr;
            }
            mhndApplyRightHandPose(shenGetNodeByChildIdx(model, -65), target);
            mhndApplyLeftHandPose(shenGetNodeByChildIdx(model, -66), target);
            return;
        }
        return;
    }
    if (work) {
#if SHENMUE_IS_S1
        CHAR_SetComponentActive(character, SHEN_NAME_VALUE(COMPONENT_MHND), 1);
#else
        CHAR_SetComponentActive(character, COMPONENT_MHND, 1);
#endif
        mhndBeginHandTargetBlend(work, model, hand, target, frames);
    } else {
        work = ((HandPoseWork *)(AllocateHeapMemoryMODL(character, SHEN_NAME_VALUE(COMPONENT_MHND), sizeof(HandPoseWork), MHND_Callback)));
        if (!work)
            return;
        mhndAllocate(work);
        mhndBeginHandTargetBlend(work, model, hand, target, frames);
    }
}

void MHND_SetHandProgram(Character *character, int32_t hand, const int32_t *program) {
    HandPoseWork *work;
#if SHENMUE_IS_S1
    if (!character || hand >= 3)
        return;
    {
        void *const *modelSlot = &character->model;
        if (!*modelSlot)
            return;
    }
#else
    if (!character || hand >= 3 || !character->attachmentControl)
        return;
#endif
    work = ((HandPoseWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_MHND))));
    if (!work) {
        work = ((HandPoseWork *)(AllocateHeapMemoryMODL(character, SHEN_NAME_VALUE(COMPONENT_MHND), sizeof(HandPoseWork), MHND_Callback)));
        if (!work)
            return;
        mhndAllocate(work);
    } else {
#if SHENMUE_IS_S1
        CHAR_SetComponentActive(character, SHEN_NAME_VALUE(COMPONENT_MHND), 1);
#else
        CHAR_SetComponentActive(character, COMPONENT_MHND, 1);
#endif
    }
    switch (hand) {
    case 0: {
        HandCommandState *const command = &work->rightCommand;
        command->mode = 14;
        command->cursor = program;
        command->loopStart = program;
        break;
    }
    case 1: {
        HandCommandState *const command = &work->leftCommand;
        command->mode = 14;
        command->cursor = program;
        command->loopStart = program;
        break;
    }
    case 2: {
        HandCommandState *const right = &work->rightCommand;
        right->mode = 14;
        right->cursor = program;
        right->loopStart = program;
        {
            HandCommandState *const left = &work->leftCommand;
            left->mode = 14;
            left->cursor = program;
            left->loopStart = program;
        }
        break;
    }
    }
}

void mhndStartIdleHandProgram(Character *character) {
    MHND_SetHandProgram(character, 2, kIdleHandProgram);
}

int32_t mhndGetPoseStatus(Character *character, int32_t hand) {
    if (character && hand < 3) {
        const HandPoseWork *const work = ((const HandPoseWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_MHND))));
        if (work) {
            const HandPoseBlendState *state;
            if (hand == 1)
                state = &work->left;
            else
                state = &work->right;
            return state->poseIndex;
        }
        return -3;
    }
    return -2;
}

#if SHENMUE_IS_S1
void mhndApplyCharaHandPoseDefault(Character *character) {
    mhndApplyCharaHandPose(character, 2, 8, 4);
}
#endif

void AutomaticHandCommand(Character *character, HandCommandState *command, HandPoseBlendState *blend) {
    if (blend->hand == 0) {
        int32_t pose;
        --command->framesRemaining;
        if (command->framesRemaining >= 0)
            return;
        command->framesRemaining = ((int32_t)((RandomInt() & 0x3fU) + 60U));
        pose = ((int32_t)(RandomInt() & 3U));
        command->lastPose = pose;
        mhndApplyCharaHandPose(character, blend->hand, pose, 16);
        command->mode = 13;
    } else if (blend->hand == 1) {
        HandPoseWork *const work = ((HandPoseWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_MHND))));
        if (work && command->lastPose != work->rightCommand.lastPose) {
            command->lastPose = work->rightCommand.lastPose;
            mhndApplyCharaHandPose(character, blend->hand, command->lastPose, 16);
            command->mode = 13;
        }
    }
}

void MHND_Disable(Character *character) {
    HandPoseWork *const work = ((HandPoseWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_MHND))));
    if (work) {
        work->right.node = nullptr;
        work->left.node = nullptr;
#if SHENMUE_IS_S1
        CHAR_SetComponentActive(character, SHEN_NAME_VALUE(COMPONENT_MHND), 0);
#else
        CHAR_SetComponentActive(character, COMPONENT_MHND, 0);
#endif
    }
}

void MHND_Initialize(Character *character) {
    HandPoseWork *work = ((HandPoseWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_MHND))));
    if (!work) {
        work = ((HandPoseWork *)(AllocateHeapMemoryMODL(character, SHEN_NAME_VALUE(COMPONENT_MHND), sizeof(HandPoseWork), MHND_Callback)));
        if (!work)
            return;
        mhndAllocate(work);
    }
    work->rightCommand.mode = 13;
    work->rightCommand.callback = AutomaticHandCommand;
    work->leftCommand.mode = 13;
    work->leftCommand.callback = AutomaticHandCommand;
}

#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const int32_t kIdleHandProgram[9] = {11, 0, 15, 6, 120, 11, 3, 15, 5};
#endif

#if (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1))
const HandPoseRecord kMhndHandPoses[15][2] = {
    {{{0, 0, 0, 0, 12743, 0, 12743, 12743, 0, 12743}}, {{0, 0, 0, 0, 52793, 0, 52793, 52793, 0, 52793}}},
    {{{0, 0, 0, 3640, 0, 910, 0, 0, 64626, 0}}, {{0, 0, 0, 3640, 0, 910, 0, 0, 64626, 0}}},
    {{{0, 0, 0, 2421, 4241, 600, 4241, 4241, 64936, 4241}}, {{0, 0, 0, 2421, 61295, 600, 61295, 61295, 64936, 61295}}},
    {{{0, 0, 0, 1219, 8501, 309, 8501, 8501, 65227, 8501}}, {{0, 0, 0, 1219, 57035, 309, 57035, 57035, 65227, 57035}}},
    {{{0, 0, 0, 3640, 0, 910, 0, 12743, 0, 12743}}, {{0, 0, 0, 3640, 0, 910, 0, 52793, 0, 52793}}},
    {{{0, 49152, 0, 3640, 0, 910, 0, 0, 64626, 0}}, {{0, 16384, 0, 3640, 0, 910, 0, 0, 64626, 0}}},
    {{{0, 0, 0, 2421, 2730, 600, 4241, 4241, 64936, 6371}}, {{0, 0, 0, 2421, 62806, 600, 61295, 61295, 64936, 59165}}},
    {{{0, 0, 0, 0, 8192, 910, 8192, 0, 0, 3640}}, {{0, 0, 0, 0, 57344, 910, 57344, 0, 0, 61896}}},
    {{{0, 0, 0, 1219, 2730, 600, 4241, 4241, 64936, 10012}}, {{0, 0, 0, 1219, 62806, 600, 61295, 61295, 64936, 55524}}},
    {{{0, 0, 0, 1638, 3640, 364, 3640, 3640, 65172, 7281}}, {{0, 0, 0, 1638, 61896, 364, 61896, 61896, 65172, 58255}}},
    {{{0, 0, 0, 1820, 4551, 364, 4551, 4551, 65172, 10922}}, {{0, 0, 0, 1820, 60985, 364, 60985, 60985, 65172, 54614}}},
    {{{0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}, {{0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}}, {{{0, 16384, 0, 0, 0, 0, 0, 0, 0, 0}}, {{0, 49152, 0, 0, 0, 0, 0, 0, 0, 0}}},
    {{{0, 0, 0, 3640, 6371, 1820, 4369, 6371, 0, 5461}}, {{0, 0, 0, 3640, 59165, 1820, 61167, 59165, 0, 60075}}},
    {{{0, 61896, 0, 0, 12743, 910, 12743, 12743, 64626, 12743}}, {{0, 3640, 0, 0, 52793, 910, 52793, 52793, 64626, 52793}}}};
#endif
