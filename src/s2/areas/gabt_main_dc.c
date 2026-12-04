#define SHENMUE_GABT_MAIN 1
#include "s2/areas/area_gabt.hpp"
const shen_name gabtEventCharacters[] = {GABT_RYO, GABT_GAI, (shen_name)-1};

#define SHENMUE_GABT_PART GABT_PART_ENTRY
#include "area_gabt.cpp"
#undef SHENMUE_GABT_PART
#define SHENMUE_GABT_PART GABT_PART_REFLECTORS
#include "gabt_outcomes.cpp"
#undef SHENMUE_GABT_PART
#define SHENMUE_GABT_PART GABT_PART_LIFECYCLE
#include "area_gabt.cpp"
#undef SHENMUE_GABT_PART
#include "gabt_battle.cpp"
#define SHENMUE_GABT_PART GABT_PART_CHOREOGRAPHY
#include "gabt_outcomes.cpp"
#undef SHENMUE_GABT_PART
Vector3 gabtPlayerPosition = {287.0f, 118.0f, 76.3f};
Vector3 gabtOpponentPosition = {289.1f, 118.0f, 74.9f};
Vector3 gabtSuccessPivotPosition = {287.78f, 118.0f, 76.87f};
Vector3 gabtFailurePivotPosition = {287.870025634765625f, 118.0f, 76.76f};
Vector3 gabtSuccessPlayerPosition = {0, 0, 0};
Vector3 gabtSuccessOpponentPosition = {0.2128f, 0, 1.5584f};
Vector3 gabtFailurePlayerPosition = {0, 0, 0};
Vector3 gabtFailureOpponentPosition = {0.54751f, 0, 1.87779f};
Vector3 gabtSceneryPosition = {287.55f, 118.0f, 73.865f};
Vector3i gabtSceneryAngle = {0, 0, 0};
float gabtPlayerReflector[4] = {1, 0, 0, 0};
float gabtOpponentReflector[4] = {1, -0.4f, -0.3f, -0.4f};
