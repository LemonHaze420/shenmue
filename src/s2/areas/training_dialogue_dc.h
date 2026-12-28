#ifndef SHENMUE_TRAINING_DIALOGUE_DC_H
#define SHENMUE_TRAINING_DIALOGUE_DC_H

#include "s2/training_seqp.hpp"

#define TRAINING_PLAY_CHOICE(first, second)                                                                                                                        \
    {                                                                                                                                                          \
        int selected = (int)TrainingRandom(2.0f);                                                                                                              \
        register const char *voice __asm__("r4");                                                                                                              \
        if (!selected)                                                                                                                                         \
            voice = first;                                                                                                                                     \
        else                                                                                                                                                   \
            voice = second;                                                                                                                                    \
        FTBL.EV_PlayDialogue(voice);                                                                                                                           \
    }

#endif
