#define SHENMUE_GABT_MOLE 1
#include "s2/areas/area_gabt.hpp"
const shen_name gabtMoleCharacters[] = {GABT_RYO, GABT_GAI, (shen_name)-1};

#include "gabt_mole.cpp"
float gabtMoleAngles[5] = {2, 47, 90, 133, 178};
unsigned int gabtMoleDirections[5] = {0x8000, 0x9000, 0x1000, 0x5000, 0x4000};
int gabtInputPenalty = 0, gabtOutcome = 0;
