#include "s2/areas/area_kesa.hpp"

#if SHENMUE_KESA_PART == 0
#define SHENMUE_KESA_SPARK_DATA 1
#include "s2/areas/kesa_fire.cpp"
#undef SHENMUE_KESA_SPARK_DATA

#define SHENMUE_KESA_ENTRY 1
#include "s2/areas/area_kesa.cpp"
#undef SHENMUE_KESA_ENTRY

#define SHENMUE_KESA_SPARK 1
#include "s2/areas/kesa_fire.cpp"
#undef SHENMUE_KESA_SPARK

#define SHENMUE_KESA_FREE_SPARKS 1
#include "s2/areas/kesa_fire.cpp"
#undef SHENMUE_KESA_FREE_SPARKS

#elif SHENMUE_KESA_PART == 1
#define SHENMUE_KESA_ENERGY_DATA 1
#include "s2/areas/kesa_energy.cpp"
#undef SHENMUE_KESA_ENERGY_DATA

#define SHENMUE_KESA_ENERGY 1
#include "s2/areas/kesa_energy.cpp"
#undef SHENMUE_KESA_ENERGY

#elif SHENMUE_KESA_PART == 2
#define SHENMUE_KESA_TORCH_DATA 1
#include "s2/areas/kesa_lighting.cpp"
#undef SHENMUE_KESA_TORCH_DATA

#define SHENMUE_KESA_TORCH_ATTACH 1
#include "s2/areas/kesa_lighting.cpp"
#undef SHENMUE_KESA_TORCH_ATTACH

#define SHENMUE_KESA_TORCH_EFFECT 1
#include "s2/areas/kesa_fire.cpp"
#undef SHENMUE_KESA_TORCH_EFFECT

#define SHENMUE_KESA_LIGHTING 1
#include "s2/areas/kesa_lighting.cpp"
#undef SHENMUE_KESA_LIGHTING

#elif SHENMUE_KESA_PART == 3
#define SHENMUE_KESA_FIRE_DATA 1
#include "s2/areas/kesa_fire.cpp"
#undef SHENMUE_KESA_FIRE_DATA

#define SHENMUE_KESA_PREPARATION_DATA 1
#include "s2/areas/kesa_authored.cpp"
#undef SHENMUE_KESA_PREPARATION_DATA

#define SHENMUE_KESA_ACTIVATION_DATA 1
#include "s2/areas/kesa_sword.cpp"
#undef SHENMUE_KESA_ACTIVATION_DATA

#define SHENMUE_KESA_ENDING_DATA 1
#include "s2/areas/kesa_authored.cpp"
#undef SHENMUE_KESA_ENDING_DATA

#define SHENMUE_KESA_BEAM_DATA 1
#include "s2/areas/kesa_sword.cpp"
#undef SHENMUE_KESA_BEAM_DATA

#define SHENMUE_KESA_DISCOVERY 1
#include "s2/areas/kesa_authored.cpp"
#undef SHENMUE_KESA_DISCOVERY

#define SHENMUE_KESA_PREPARATION 1
#include "s2/areas/kesa_authored.cpp"
#undef SHENMUE_KESA_PREPARATION

#define SHENMUE_KESA_ACTIVATION 1
#include "s2/areas/kesa_sword.cpp"
#undef SHENMUE_KESA_ACTIVATION

#define SHENMUE_KESA_PREPARE_ENDING 1
#include "s2/areas/kesa_authored.cpp"
#undef SHENMUE_KESA_PREPARE_ENDING

#define SHENMUE_KESA_ENDING 1
#include "s2/areas/kesa_authored.cpp"
#undef SHENMUE_KESA_ENDING

#define SHENMUE_KESA_FIRE 1
#include "s2/areas/kesa_fire.cpp"
#undef SHENMUE_KESA_FIRE

#define SHENMUE_KESA_SPARK_TASK 1
#include "s2/areas/kesa_fire.cpp"
#undef SHENMUE_KESA_SPARK_TASK

#define SHENMUE_KESA_BEAM 1
#include "s2/areas/kesa_sword.cpp"
#undef SHENMUE_KESA_BEAM

#elif SHENMUE_KESA_PART == 4
#define SHENMUE_KESA_CORE_DATA 1
#include "s2/areas/area_kesa.cpp"
#undef SHENMUE_KESA_CORE_DATA

#define SHENMUE_KESA_FIRE_PALETTE_DATA 1
#include "s2/areas/kesa_tables.hpp"
#undef SHENMUE_KESA_FIRE_PALETTE_DATA

#define SHENMUE_KESA_OPENING_DATA 1
#include "s2/areas/kesa_authored.cpp"
#undef SHENMUE_KESA_OPENING_DATA

#define SHENMUE_KESA_FLICKER_DATA 1
#include "s2/areas/kesa_lighting.cpp"
#undef SHENMUE_KESA_FLICKER_DATA

#define SHENMUE_KESA_INITIALIZE_AUTHOR 1
#include "s2/areas/area_kesa.cpp"
#undef SHENMUE_KESA_INITIALIZE_AUTHOR

#define SHENMUE_KESA_OPENING 1
#include "s2/areas/kesa_authored.cpp"
#undef SHENMUE_KESA_OPENING

#define SHENMUE_KESA_TORCH_LIGHTS 1
#include "s2/areas/kesa_lighting.cpp"
#undef SHENMUE_KESA_TORCH_LIGHTS

#define SHENMUE_KESA_OPENING_FIRE 1
#include "s2/areas/kesa_fire.cpp"
#undef SHENMUE_KESA_OPENING_FIRE

#define SHENMUE_KESA_AUTHOR_CORE 1
#include "s2/areas/area_kesa.cpp"
#undef SHENMUE_KESA_AUTHOR_CORE

#endif
