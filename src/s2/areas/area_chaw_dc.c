#include "s2/areas/area_chaw.hpp"

static unsigned chawSmoke;
static Vector3 chawPreviousHand;
static int chawSerifDelay;
static DateTime chawTargetDate;
static shen_name chawAuthor, chawMapProp;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
static int chawPrize;
#endif

#define SHENMUE_AREA_CHAW_PART 1
#include "area_chaw.cpp"
#undef SHENMUE_AREA_CHAW_PART

#define SHENMUE_AREA_CHAW_PART 1
#include "chaw_callbacks.cpp"
#undef SHENMUE_AREA_CHAW_PART

#define SHENMUE_AREA_CHAW_PART 1
#include "chaw_authors.cpp"
#undef SHENMUE_AREA_CHAW_PART

#define SHENMUE_AREA_CHAW_PART 2
#include "chaw_callbacks.cpp"
#undef SHENMUE_AREA_CHAW_PART

#define SHENMUE_AREA_CHAW_PART 2
#include "chaw_authors.cpp"
#undef SHENMUE_AREA_CHAW_PART

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#define SHENMUE_AREA_CHAW_PART 2
#include "area_chaw.cpp"
#undef SHENMUE_AREA_CHAW_PART
#endif

#define SHENMUE_AREA_CHAW_PART 3
#include "chaw_authors.cpp"
#undef SHENMUE_AREA_CHAW_PART

#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
#define SHENMUE_AREA_CHAW_PART 2
#include "area_chaw.cpp"
#undef SHENMUE_AREA_CHAW_PART
#endif

#define SHENMUE_AREA_CHAW_PART 3
#include "chaw_callbacks.cpp"
#undef SHENMUE_AREA_CHAW_PART

#define SHENMUE_AREA_CHAW_PART 3
#include "area_chaw.cpp"
#undef SHENMUE_AREA_CHAW_PART

#define SHENMUE_AREA_CHAW_PART 1
#include "chaw_gameplay.cpp"
#undef SHENMUE_AREA_CHAW_PART

#define SHENMUE_AREA_CHAW_PART 1
#include "chaw_lecture.cpp"
#undef SHENMUE_AREA_CHAW_PART

#define SHENMUE_AREA_CHAW_PART 2
#include "chaw_gameplay.cpp"
#undef SHENMUE_AREA_CHAW_PART

#define SHENMUE_AREA_CHAW_PART 2
#include "chaw_lecture.cpp"
#undef SHENMUE_AREA_CHAW_PART

#define SHENMUE_AREA_CHAW_PART 3
#include "chaw_gameplay.cpp"
#undef SHENMUE_AREA_CHAW_PART

#define SHENMUE_AREA_CHAW_PART 4
#include "area_chaw.cpp"
#undef SHENMUE_AREA_CHAW_PART

#define SHENMUE_AREA_CHAW_PART 1
#include "chaw_cleanup.cpp"
#undef SHENMUE_AREA_CHAW_PART

#define SHENMUE_AREA_CHAW_PART 5
#include "area_chaw.cpp"
#undef SHENMUE_AREA_CHAW_PART
