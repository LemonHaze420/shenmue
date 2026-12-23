#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2
#include "s2/npc_data_dc.h"

/* @verified - d */
void SetNpcRouteMovementCount(long count) {
    long remaining;
    long index;
    NpcRouteLiveEntry *entry;
    if (count > 10)
        count = 10;
    else if (count < 1)
        count = 1;
    remaining = count;
    npcRouteMovementMask = npcRouteMovementCursor = 0;
    for (index = 0; index < 10 && remaining; ++index) {
        if (RandomFloat() * 10.0f < (float)count || 10 - index == remaining) {
            npcRouteMovementMask |= (unsigned short)(1U << index);
            --remaining;
        }
    }
    entry = GetNpcRouteEntryByIndex(0);
    for (index = 0; index < npcAuthoredEntryCount; ++index, ++entry)
        entry->flags &= 0xfcffffffU;
}

void SetNpcRouteTransitionMotion(NpcRouteLiveEntry *entry, const Vector3 *position, long yaw) {
    NpcRouteStateContextPrefix *context;
    unsigned short motion;
    if (!entry->node)
        return;
    mtwkCopyTransition(entry->motionWork, position, yaw, 6, 3);
    context = &entry->stateContext;
    if (context->flags & 0x10U)
        motion = SelectNpcRunningMotion(entry->node);
    else
        motion = SelectNpcWalkingMotion(entry->node);
    mtwkSetTimeRelated(entry->motionWork, 1, 5, motion);
}

/* @verified - d */
unsigned long SelectNpcRouteMovementSlot(void) {
    const long mask = npcRouteMovementMask;
    const long selected = (mask >> npcRouteMovementCursor) & 1;
    npcRouteMovementCursor = (signed char)(npcRouteMovementCursor + 1);
    if (npcRouteMovementCursor > 10)
        npcRouteMovementCursor = 1;
    else if (npcRouteMovementCursor < 1)
        npcRouteMovementCursor = 10;
    return selected;
}

/* @verified - d */
long GetNpcSavedDateTimeFlag(void) {
    return npcSavedDateTimeFlag;
}

/* @verified - d */
void SetNpcSavedDateTimeFlag(void) {
    npcSavedDateTimeFlag = 1;
}

/* @verified - d */
long ClearNpcSavedDateTimeFlag(void) {
    npcSavedDateTimeFlag = 0;
    return 0;
}

#endif
