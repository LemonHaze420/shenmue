#define SHENMUE_GABT_AUTHOR 1
#include "s2/areas/area_gabt.hpp"
#define SHENMUE_GABT_PART GABT_PART_AUTHOR_QUEUE
#include "area_gabt.cpp"
#undef SHENMUE_GABT_PART
#include "gabt_authored.cpp"
float gabtAuthorReflector[4] = {1, 0, 0, 0};
shen_name gabtAdmittedCharacters[] = {GABT_GAI, (shen_name)-1};
