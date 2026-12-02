#define SHENMUE_UEDE_MAIN_DATA 1
#include "s2/areas/area_uede.hpp"
#define SHENMUE_UEDE_PART UEDE_PART_ENTRY
#include "area_uede.cpp"
#undef SHENMUE_UEDE_PART
#define SHENMUE_UEDE_PART UEDE_PART_RESOURCES
#include "area_uede.cpp"
#undef SHENMUE_UEDE_PART
#define SHENMUE_UEDE_PART UEDE_PART_CLEANUP
#include "area_uede.cpp"
#undef SHENMUE_UEDE_PART
#define SHENMUE_UEDE_PART UEDE_PART_STOP
#include "area_uede.cpp"
#undef SHENMUE_UEDE_PART
#define SHENMUE_UEDE_PART UEDE_PART_TALK
#include "uede_dialogue.cpp"
#undef SHENMUE_UEDE_PART
#define SHENMUE_UEDE_PART UEDE_PART_MONEY
#include "uede_dialogue.cpp"
#undef SHENMUE_UEDE_PART
#define SHENMUE_UEDE_PART UEDE_PART_NO_MONEY
#include "uede_dialogue.cpp"
#undef SHENMUE_UEDE_PART
#define SHENMUE_UEDE_PART UEDE_PART_SLEEP
#include "uede_dialogue.cpp"
#undef SHENMUE_UEDE_PART
#define SHENMUE_UEDE_PART UEDE_PART_CHOICE
#include "uede_dialogue.cpp"
#undef SHENMUE_UEDE_PART
#define SHENMUE_UEDE_PART UEDE_PART_OPPONENT
#include "uede_dice.cpp"
#undef SHENMUE_UEDE_PART
#define SHENMUE_UEDE_PART UEDE_PART_PLAYER
#include "uede_dice.cpp"
#undef SHENMUE_UEDE_PART
#define SHENMUE_UEDE_PART UEDE_PART_DICE
#include "uede_dice.cpp"
#undef SHENMUE_UEDE_PART
#define SHENMUE_UEDE_PART UEDE_PART_RESULTS
#include "uede_results.cpp"
#undef SHENMUE_UEDE_PART
#define SHENMUE_UEDE_PART UEDE_PART_SAY
#include "uede_dice.cpp"
#undef SHENMUE_UEDE_PART
#define SHENMUE_UEDE_PART UEDE_PART_HELPERS
#include "uede_dice.cpp"
#undef SHENMUE_UEDE_PART
#define SHENMUE_UEDE_PART UEDE_PART_MEDAL
#include "uede_results.cpp"
#undef SHENMUE_UEDE_PART
