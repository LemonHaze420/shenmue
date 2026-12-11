#pragma once
#include "shenmue_dc.h"

struct ScenConversationCue {
    uint8_t size;
    uint8_t kind;
    uint8_t variant;
    uint8_t flags;
    float duration;
    Character *speaker;
    Character *listener;
};
