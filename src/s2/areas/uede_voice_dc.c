#define SHENMUE_UEDE_VOICE_LIBRARY 1
#include "s2/areas/area_uede.hpp"
#define SHENMUE_UEDE_PART UEDE_PART_VOICE_WAIT
#include "uede_dialogue.cpp"
#undef SHENMUE_UEDE_PART
#define SHENMUE_UEDE_PART UEDE_PART_VOICE_QUEUE
#include "uede_dialogue.cpp"
#undef SHENMUE_UEDE_PART
#define SHENMUE_UEDE_PART UEDE_PART_VOICE_PREFIX
#include "uede_dialogue.cpp"
#undef SHENMUE_UEDE_PART
#define SHENMUE_UEDE_PART UEDE_PART_VOICE_APPEND
#include "uede_dialogue.cpp"
#undef SHENMUE_UEDE_PART
#define SHENMUE_UEDE_PART UEDE_PART_VOICE_PLAY
#include "uede_dialogue.cpp"
#undef SHENMUE_UEDE_PART
