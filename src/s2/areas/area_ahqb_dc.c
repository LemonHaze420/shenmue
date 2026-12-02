#include "s2/areas/area_ahqb.hpp"
const shen_name AHQB_CHARACTERS[] = {AHQB_PLAYER, AHQB_GOI, AHQB_HTK, AHQB_INVALID};
#define SHENMUE_AREA_AHQB_PART 1
#include "area_ahqb.cpp"
#include "area_ahqb_combat.cpp"
#undef SHENMUE_AREA_AHQB_PART
#define SHENMUE_AREA_AHQB_PART 2
#include "area_ahqb.cpp"
#include "area_ahqb_combat.cpp"
#undef SHENMUE_AREA_AHQB_PART
#define SHENMUE_AREA_AHQB_PART 3
#include "area_ahqb.cpp"
#undef SHENMUE_AREA_AHQB_PART
