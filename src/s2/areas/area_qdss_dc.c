#include "s2/areas/area_qdss.hpp"

#define SHENMUE_EVENT_QDSS_AREA 0
#include "area_qdss.cpp"
#undef SHENMUE_EVENT_QDSS_AREA

#define SHENMUE_EVENT_QDSS_AREA 1
#include "area_qdss.cpp"
#undef SHENMUE_EVENT_QDSS_AREA

#define SHENMUE_EVENT_QDSS_AREA 2
#include "area_qdss.cpp"
#undef SHENMUE_EVENT_QDSS_AREA

#define SHENMUE_EVENT_QDSS_AREA 3
#include "area_qdss.cpp"
#undef SHENMUE_EVENT_QDSS_AREA

#define SHENMUE_EVENT_QDSS_SELECTION 1
#include "qdss_selection.cpp"
#undef SHENMUE_EVENT_QDSS_SELECTION

#define SHENMUE_EVENT_QDSS_CALLBACKS 1
#include "qdss_callbacks.cpp"
#undef SHENMUE_EVENT_QDSS_CALLBACKS

#define SHENMUE_EVENT_QDSS_SELECTION 2
#include "qdss_selection.cpp"
#undef SHENMUE_EVENT_QDSS_SELECTION

#define SHENMUE_EVENT_QDSS_INSERTION 1
#include "qdss_insertion.cpp"
#undef SHENMUE_EVENT_QDSS_INSERTION

#define SHENMUE_EVENT_QDSS_DISCOVERY 1
#include "qdss_discovery.cpp"
#undef SHENMUE_EVENT_QDSS_DISCOVERY

#define SHENMUE_EVENT_QDSS_CALLBACKS 2
#include "qdss_callbacks.cpp"
#undef SHENMUE_EVENT_QDSS_CALLBACKS

#define SHENMUE_EVENT_QDSS_CALLBACKS 3
#include "qdss_callbacks.cpp"
#undef SHENMUE_EVENT_QDSS_CALLBACKS

#define SHENMUE_EVENT_QDSS_CALLBACKS 4
#include "qdss_callbacks.cpp"
#undef SHENMUE_EVENT_QDSS_CALLBACKS

#define SHENMUE_EVENT_QDSS_CALLBACKS 5
#include "qdss_callbacks.cpp"
#undef SHENMUE_EVENT_QDSS_CALLBACKS

#define SHENMUE_EVENT_QDSS_DISCOVERY 2
#include "qdss_discovery.cpp"
#undef SHENMUE_EVENT_QDSS_DISCOVERY

#define SHENMUE_EVENT_QDSS_DISCOVERY 3
#include "qdss_discovery.cpp"
#undef SHENMUE_EVENT_QDSS_DISCOVERY

#define SHENMUE_EVENT_QDSS_DISCOVERY 4
#include "qdss_discovery.cpp"
#undef SHENMUE_EVENT_QDSS_DISCOVERY

#define SHENMUE_EVENT_QDSS_DISCOVERY 5
#include "qdss_discovery.cpp"
#undef SHENMUE_EVENT_QDSS_DISCOVERY

QdssKey qdssKeys[8] =
#include "qdss_keys.inc"
    ;
Vector3i qdssHandRotation = {8736, 4004, 0};
Vector3i qdssOtherHandRotation = {0, 0, 0};
#define SHENMUE_EVENT_QDSS_CALLBACKS 6
#include "qdss_callbacks.cpp"
#undef SHENMUE_EVENT_QDSS_CALLBACKS
shen_name shrineActors[] = {QDSS_REN, QDSS_INVALID};
Vector3i qdssLeftTigerHandRotation = {0, 4915, 0};
Vector3i qdssRightTigerHandRotation = {0, 61896, 0};
#define SHENMUE_EVENT_QDSS_DISCOVERY 6
#include "qdss_discovery.cpp"
#undef SHENMUE_EVENT_QDSS_DISCOVERY
