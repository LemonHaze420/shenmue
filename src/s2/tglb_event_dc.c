#define SHENMUE_EVENT_TGLB_STORAGE 1
#define SHENMUE_EVENT_TGLB_LIFECYCLE 1
#include "s2/tglb_event.cpp"
#undef SHENMUE_EVENT_TGLB_LIFECYCLE
#define SHENMUE_EVENT_TGLB_BATTLE 1
#include "s2/tglb_event.cpp"
#undef SHENMUE_EVENT_TGLB_BATTLE
#define SHENMUE_EVENT_TGLB_QTE 1
#include "s2/tglb_event.cpp"
#undef SHENMUE_EVENT_TGLB_QTE
#define SHENMUE_EVENT_TGLB_SMOKE 1
#include "s2/tglb_effects.cpp"
#undef SHENMUE_EVENT_TGLB_SMOKE
#define SHENMUE_EVENT_TGLB_VOICE 1
#include "s2/tglb_effects.cpp"
