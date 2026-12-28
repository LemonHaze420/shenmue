#include "s2/areas/bkw0_event_dc.h"
#include "s2/areas/bkw0_tables.hpp"
#include "area_bkw0.cpp"

#define BKW0_START
#include "bkw0_practice.cpp"
#undef BKW0_START
#define BKW0_CROWD
#include "bkw0_crowd.cpp"
#undef BKW0_CROWD
#define BKW0_CAPTURE
#include "bkw0_practice.cpp"
#undef BKW0_CAPTURE
#define BKW0_EFFECTS
#include "bkw0_crowd.cpp"
#undef BKW0_EFFECTS
