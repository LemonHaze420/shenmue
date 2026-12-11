#include "s2/areas/area_maki.hpp"

#if SHENMUE_MAKI_PART == 0
#define SHENMUE_MAKI_ENTRY 1
#include "s2/areas/area_maki.cpp"
#undef SHENMUE_MAKI_ENTRY

#elif SHENMUE_MAKI_PART == 1
#define SHENMUE_MAKI_TABLE_DATA 1
#include "s2/areas/maki_tables.hpp"
#undef SHENMUE_MAKI_TABLE_DATA

#define SHENMUE_MAKI_CORE_DATA 1
#include "s2/areas/area_maki.cpp"
#undef SHENMUE_MAKI_CORE_DATA

#define SHENMUE_MAKI_RUN 1
#include "s2/areas/area_maki.cpp"
#undef SHENMUE_MAKI_RUN

#define SHENMUE_MAKI_MAIN_CALLBACK 1
#include "s2/areas/area_maki.cpp"
#undef SHENMUE_MAKI_MAIN_CALLBACK

#define SHENMUE_MAKI_BEGIN_WALK 1
#include "s2/areas/area_maki.cpp"
#undef SHENMUE_MAKI_BEGIN_WALK

#define SHENMUE_MAKI_FIND_FIREWOOD 1
#include "s2/areas/area_maki.cpp"
#undef SHENMUE_MAKI_FIND_FIREWOOD

#define SHENMUE_MAKI_COLLECT_FIREWOOD 1
#include "s2/areas/maki_state.cpp"
#undef SHENMUE_MAKI_COLLECT_FIREWOOD

#define SHENMUE_MAKI_PICK_SINGLE_LOG 1
#include "s2/areas/maki_pickup.cpp"
#undef SHENMUE_MAKI_PICK_SINGLE_LOG

#define SHENMUE_MAKI_PICK_ONE_LOG 1
#include "s2/areas/maki_pickup.cpp"
#undef SHENMUE_MAKI_PICK_ONE_LOG

#define SHENMUE_MAKI_PICK_TWO_LOGS 1
#include "s2/areas/maki_pickup.cpp"
#undef SHENMUE_MAKI_PICK_TWO_LOGS

#define SHENMUE_MAKI_PICK_THREE_LOGS 1
#include "s2/areas/maki_pickup.cpp"
#undef SHENMUE_MAKI_PICK_THREE_LOGS

#define SHENMUE_MAKI_ATTACH_LIGHTER 1
#include "s2/areas/maki_pickup.cpp"
#undef SHENMUE_MAKI_ATTACH_LIGHTER

#define SHENMUE_MAKI_REFRESH_HELD_LOGS 1
#include "s2/areas/maki_pickup.cpp"
#undef SHENMUE_MAKI_REFRESH_HELD_LOGS

#define SHENMUE_MAKI_SELECT_FIREWOOD 1
#include "s2/areas/maki_state.cpp"
#undef SHENMUE_MAKI_SELECT_FIREWOOD

#define SHENMUE_MAKI_RETURN_TO_CAMPFIRE 1
#include "s2/areas/maki_state.cpp"
#undef SHENMUE_MAKI_RETURN_TO_CAMPFIRE

#define SHENMUE_MAKI_DEPOSIT_LOGS 1
#include "s2/areas/maki_dialogue.cpp"
#undef SHENMUE_MAKI_DEPOSIT_LOGS

#define SHENMUE_MAKI_DISCUSS_EMPTY_HANDS 1
#include "s2/areas/maki_dialogue.cpp"
#undef SHENMUE_MAKI_DISCUSS_EMPTY_HANDS

#define SHENMUE_MAKI_FINISH_COLLECTING 1
#include "s2/areas/maki_state.cpp"
#undef SHENMUE_MAKI_FINISH_COLLECTING

#define SHENMUE_MAKI_NIGHTFALL 1
#include "s2/areas/maki_state.cpp"
#undef SHENMUE_MAKI_NIGHTFALL

#define SHENMUE_MAKI_EXIT 1
#include "s2/areas/area_maki.cpp"
#undef SHENMUE_MAKI_EXIT

#define SHENMUE_MAKI_SET_LOCAL_BASE_CALLBACK 1
#include "s2/areas/maki_lighter.cpp"
#undef SHENMUE_MAKI_SET_LOCAL_BASE_CALLBACK

#define SHENMUE_MAKI_QUEUE_LOCAL_BASE 1
#include "s2/areas/maki_pickup.cpp"
#undef SHENMUE_MAKI_QUEUE_LOCAL_BASE

#define SHENMUE_MAKI_LOCK_PLAYER_FOR_SEQUENCE 1
#include "s2/areas/area_maki.cpp"
#undef SHENMUE_MAKI_LOCK_PLAYER_FOR_SEQUENCE

#define SHENMUE_MAKI_RESTORE_PLAYER_AFTER_SEQUENCE 1
#include "s2/areas/area_maki.cpp"
#undef SHENMUE_MAKI_RESTORE_PLAYER_AFTER_SEQUENCE

#elif SHENMUE_MAKI_PART == 2
#define SHENMUE_MAKI_LIGHTER_DATA 1
#include "s2/areas/maki_lighter.cpp"
#undef SHENMUE_MAKI_LIGHTER_DATA

#define SHENMUE_MAKI_QUEUE_LIGHTER 1
#include "s2/areas/maki_lighter.cpp"
#undef SHENMUE_MAKI_QUEUE_LIGHTER

#define SHENMUE_MAKI_LIGHTER_LIGHT_CALLBACK 1
#include "s2/areas/maki_lighter.cpp"
#undef SHENMUE_MAKI_LIGHTER_LIGHT_CALLBACK

#define SHENMUE_MAKI_CLEANUP_LIGHTER 1
#include "s2/areas/maki_lighter.cpp"
#undef SHENMUE_MAKI_CLEANUP_LIGHTER

#endif
