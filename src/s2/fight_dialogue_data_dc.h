#pragma once

#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2 && !defined(__cplusplus)
typedef struct FightDialogueRecord {
    unsigned short delay, camera;
    unsigned char played;
    unsigned char reserved05[3];
    const char *voice;
    short next;
    unsigned char reserved0e[2];
} FightDialogueRecord;

extern FightDialogueRecord dialogueRecords[253];
#endif
