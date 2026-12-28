#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2
typedef struct InstructionVoice {
    unsigned short delay;
    const char *voice;
} InstructionVoice;
typedef struct InstructionProgram {
    const char *name;
    unsigned char mode;
    const void *commands;
    unsigned char partnerMode;
} InstructionProgram;

InstructionVoice instructionVoices[5] = {{0, "0"}, {10, "0068C023"}, {5, "0064E005"}, {5, "0064E006"}, {5, "0064E007"}};

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
long instructionCommands0[] = {8, 8, 7, 128, 3, 362, 6};

long instructionCommands1[] = {8, 8, 7, 64, 3, 582, 6};

long instructionCommands2[] = {8, 8, 7, 67, 3, 329, 6};

long instructionCommands3[] = {8, 8, 7, 3, 3, 1, 6};

long instructionCommands9[] = {8, 8, 7, 128, 7, 128, 3, 583, 6};

long instructionCommands10[] = {8, 8, 7, 128, 7, 129, 3, 56, 6};

long instructionCommands4[] = {8, 53, 7, 8, 5, 134218140, 10, 1, 9, 10, 7, 496, 3, -1, 6};

long instructionCommands8[] = {8, 53, 7, 8, 5, 134218140, 10, 1, 9, 10, 7, 496, 3, -1, 11, 20, 6};

long instructionCommands5[] = {8, 6, 7, 128, 3, 652, 6};

long instructionCommands6[] = {8, 6, 7, 128, 7, 3, 3, 281, 11, 10, 6};

long instructionCommands7[] = {8, 6, 7, 128, 7, 3, 3, 134217799, 11, 10, 6};

InstructionProgram instructionPrograms[11] = {{"00:DUMMY", 0, instructionCommands0, 0}, {"01:SYOUSUI", 0, instructionCommands1, 0},
    {"02:SYOUSUI", 0, instructionCommands2, 0}, {"03:SYOUKINDA", 0, instructionCommands3, 0}, {"04:NAGE", 0, instructionCommands4, 1},
    {"05:GAIMON", 0, instructionCommands5, 0}, {"06:GAIMON", 0, instructionCommands6, 0}, {"07:GAIMON", 3, instructionCommands7, 2},
    {"08:NAGE", 0, instructionCommands8, 1}, {"09:KENKA UPPER", 0, instructionCommands9, 0}, {"10:KENKA UPPER", 0, instructionCommands10, 0}};
#else
long instructionCommands0[] = {8, 8, 7, 128, 3, 362, 6};

long instructionCommands1[] = {8, 8, 7, 64, 3, 582, 6};

long instructionCommands2[] = {8, 8, 7, 67, 3, 329, 6};

long instructionCommands3[] = {8, 8, 7, 3, 3, 1, 6};

long instructionCommands9[] = {8, 8, 7, 128, 7, 128, 3, 583, 6};

long instructionCommands10[] = {8, 8, 7, 128, 7, 129, 3, 56, 6};

long instructionCommands4[] = {8, 53, 7, 8, 5, 134218140, 10, 1, 7, 496, 3, -1, 6};

long instructionCommands8[] = {8, 53, 7, 8, 5, 134218140, 10, 1, 7, 496, 3, -1, 11, 20, 6};

long instructionCommands5[] = {8, 6, 7, 128, 3, 652, 6};

long instructionCommands6[] = {8, 6, 7, 128, 7, 3, 3, 281, 11, 10, 6};

long instructionCommands7[] = {8, 6, 7, 128, 7, 3, 3, 134217799, 11, 10, 6};

InstructionProgram instructionPrograms[11] = {{"00:DUMMY", 0, instructionCommands0, 0},
    {"01:SYOUSUI", 0, instructionCommands1, 0},
    {"02:SYOUSUI", 0, instructionCommands2, 0},
    {"03:SYOUKINDA", 0, instructionCommands3, 0},
    {"04:NAGE", 0, instructionCommands4, 1},
    {"05:GAIMON", 0, instructionCommands5, 0},
    {"06:GAIMON", 0, instructionCommands6, 0},
    {"07:GAIMON", 3, instructionCommands7, 2},
    {"08:NAGE", 0, instructionCommands8, 1},
    {"09:KENKA UPPER", 0, instructionCommands9, 0},
    {"10:KENKA UPPER", 0, instructionCommands10, 0}};
#endif
#endif
