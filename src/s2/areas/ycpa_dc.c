#define YCPA_MAIN_OWNER 1
#define YCPA_NATIVE_BOOTSTRAP 1
#include "area_ycpa.cpp"
#undef YCPA_NATIVE_BOOTSTRAP
#define YCPA_NATIVE_CHASE_CLEANUP 1
#include "ycpa_cleanup.cpp"
#undef YCPA_NATIVE_CHASE_CLEANUP
#define YCPA_NATIVE_LIFECYCLE 1
#include "area_ycpa.cpp"
#undef YCPA_NATIVE_LIFECYCLE
#define YCPA_NATIVE_DEPARTURE 1
#include "ycpa_choreography.cpp"
#undef YCPA_NATIVE_DEPARTURE
#define YCPA_NATIVE_RETURN 1
#include "ycpa_authored.cpp"
#undef YCPA_NATIVE_RETURN
#define YCPA_NATIVE_MARKET 1
#include "ycpa_choreography.cpp"
#undef YCPA_NATIVE_MARKET
#include "ycpa_lane.cpp"
#define YCPA_NATIVE_PURSUIT 1
#include "ycpa_authored.cpp"
#undef YCPA_NATIVE_PURSUIT
#define YCPA_NATIVE_ARRIVAL 1
#include "ycpa_choreography.cpp"
#undef YCPA_NATIVE_ARRIVAL
#include "ycpa_discovery.cpp"
#include "ycpa_geometry.cpp"
#include "ycpa_advice.cpp"
#define YCPA_NATIVE_ADVICE_CLEANUP 1
#include "ycpa_cleanup.cpp"
#undef YCPA_NATIVE_ADVICE_CLEANUP
