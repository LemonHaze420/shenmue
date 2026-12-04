#define SHENMUE_EVENT_NATIVE_TITL 1
#define SHENMUE_TITL_LIFECYCLE 1
#include "area_titl.cpp"
#undef SHENMUE_TITL_LIFECYCLE
#define SHENMUE_TITL_PATTERN 1
#include "titl_gameplay.cpp"
#undef SHENMUE_TITL_PATTERN
#define SHENMUE_TITL_DIFFICULTY 1
#include "titl_difficulty.cpp"
#undef SHENMUE_TITL_DIFFICULTY
#define SHENMUE_TITL_PLAY 1
#include "titl_gameplay.cpp"
#undef SHENMUE_TITL_PLAY
#define SHENMUE_TITL_FINISH 1
#include "area_titl.cpp"
#undef SHENMUE_TITL_FINISH
