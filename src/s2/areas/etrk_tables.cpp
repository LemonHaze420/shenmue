#include "s2/areas/area_etrk.hpp"
#if !defined(SHENMUE_EVENT_OVERLAY)
namespace shenmue::s2::areas {
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_AREA_ETRK_TABLE == 4
#if defined(SHENMUE_EVENT_OVERLAY)
static EtrkKey etrkKeys[6] =
#else
const EtrkKey etrkKeys[6] =
#endif
{
    {.area = (shen_name)0, .flag = 0, .item = 34, .character = SHEN_NAME4('_', 'k', 'y', '6')},
    {.area = (shen_name)0, .flag = 0, .item = 29, .character = SHEN_NAME4('_', 'k', 'y', '1')},
    {.area = (shen_name)0, .flag = 0, .item = 33, .character = SHEN_NAME4('_', 'k', 'y', '5')},
    {.area = SHEN_NAME4('Q', 'F', '0', '0'), .flag = 1909, .item = 32, .character = SHEN_NAME4('_', 'k', 'y', '4')},
    {.area = SHEN_NAME4('Q', 'U', 'G', '0'), .flag = 1910, .item = 30, .character = SHEN_NAME4('_', 'k', 'y', '2')},
    {.area = (shen_name)0, .flag = 0, .item = 31, .character = SHEN_NAME4('_', 'k', 'y', '3')},
};
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_AREA_ETRK_TABLE == 3
#if defined(SHENMUE_EVENT_OVERLAY)
static EtrkSwitch etrkSwitches[4] =
#else
const EtrkSwitch etrkSwitches[4] =
#endif
{
    {.position = {-0.294000000f, 0.0900000036f, 0.596000016f},
        .rotation = {0, 0, 0},
        .offPart = 154,
        .onPart = 155,
        .flag = 627,
        .pressedPosition = {-0.136999995f, -0.00499999989f, 0.0443000011f},
        .elevator = SHEN_NAME4('R', '5', '9', '9')},
    {.position = {-0.200000003f, 0.0900000036f, 0.596000016f},
        .rotation = {0, 0, 0},
        .offPart = 156,
        .onPart = 157,
        .flag = 629,
        .pressedPosition = {-0.0450000018f, -0.00499999989f, 0.0443000011f},
        .elevator = SHEN_NAME4('R', '5', '9', '8')},
    {.position = {-0.100000001f, 0.0900000036f, 0.596000016f},
        .rotation = {0, 0, 0},
        .offPart = 158,
        .onPart = 159,
        .flag = 630,
        .pressedPosition = {0.0480000004f, -0.00499999989f, 0.0443000011f},
        .elevator = SHEN_NAME4('R', '5', '9', '7')},
    {.position = {-0.00899999961f, 0.0900000036f, 0.596000016f},
        .rotation = {0, 0, 0},
        .offPart = 160,
        .onPart = 161,
        .flag = 0,
        .pressedPosition = {0.140000001f, -0.00499999989f, 0.0443000011f},
        .elevator = (shen_name)0},
};
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_AREA_ETRK_TABLE == 2
#if defined(SHENMUE_EVENT_OVERLAY)
static int etrkRelaxedHand[19][3] = {
{0,726,63534},
{0,0,65354},
{0,62624,3822},
{0,0,63534},
{0,0,61532},
{0,0,63534},
{0,546,1820},
{0,0,58802},
{0,0,54252},
{0,0,59894},
{0,546,1456},
{0,0,56436},
{0,0,56072},
{0,0,59166},
{0,546,909},
{0,0,52978},
{0,0,56800},
{0,0,59348},
{0,546,1092}
};
#else
std::int32_t etrkRelaxedHand[19][3]{
    {0, 725, 63535},
    {0, 0, 65354},
    {0, 62624, 3821},
    {0, 0, 63535},
    {0, 0, 61532},
    {0, 0, 63535},
    {0, 546, 1820},
    {0, 0, 58802},
    {0, 0, 54253},
    {0, 0, 59894},
    {0, 546, 1456},
    {0, 0, 56436},
    {0, 0, 56072},
    {0, 0, 59167},
    {0, 546, 908},
    {0, 0, 52979},
    {0, 0, 56801},
    {0, 0, 59349},
    {0, 546, 1091},
};
#endif
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_AREA_ETRK_TABLE == 2
#if defined(SHENMUE_EVENT_OVERLAY)
static int etrkOpenHand[19][3] = {
{1999,65354,62444},
{1638,180,63900},
{546,64719,3366},
{0,64810,60985},
{0,64627,61894},
{0,0,64261},
{0,0,64628},
{0,0,60075},
{0,0,59711},
{0,65172,63353},
{0,0,65354},
{0,729,61166},
{0,65173,58073},
{0,65172,64445},
{0,0,0},
{0,547,57162},
{0,1639,61166},
{0,64810,64081},
{64080,182,0}
};
#else
std::int32_t etrkOpenHand[19][3]{
    {1999, 65354, 62444},
    {1638, 180, 63900},
    {546, 64719, 3365},
    {0, 64810, 60984},
    {0, 64628, 61893},
    {0, 0, 64261},
    {0, 0, 64628},
    {0, 0, 60074},
    {0, 0, 59710},
    {0, 65172, 63353},
    {0, 0, 65354},
    {0, 729, 61165},
    {0, 65173, 58073},
    {0, 65172, 64444},
    {0, 0, 0},
    {0, 547, 57161},
    {0, 1639, 61165},
    {0, 64810, 64080},
    {64080, 182, 0},
};
#endif
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_AREA_ETRK_TABLE == 2
#if defined(SHENMUE_EVENT_OVERLAY)
static int etrkKeyHand[19][3] = {
{0,64624,58984},
{0,181,546},
{0,63716,5642},
{0,0,56800},
{0,0,56982},
{0,0,52614},
{0,546,1820},
{0,0,58802},
{0,0,54252},
{0,0,53888},
{0,546,1456},
{0,0,56436},
{0,0,56072},
{0,0,55162},
{0,546,909},
{0,0,52978},
{0,0,52250},
{0,0,55890},
{0,546,1092}
};
#else
std::int32_t etrkKeyHand[19][3]{
    {0, 725, 58075},
    {0, 0, 64080},
    {0, 62624, 3821},
    {0, 0, 60258},
    {0, 0, 53706},
    {0, 0, 58438},
    {0, 546, 1820},
    {0, 0, 58802},
    {0, 0, 49157},
    {0, 0, 59894},
    {0, 546, 1456},
    {0, 0, 56436},
    {0, 0, 50067},
    {0, 0, 59167},
    {0, 546, 908},
    {0, 0, 52979},
    {0, 0, 51341},
    {0, 0, 59349},
    {0, 546, 1091},
};
#endif
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_AREA_ETRK_TABLE == 2
#if defined(SHENMUE_EVENT_OVERLAY)
static int etrkPressHand[19][3] = {
{0,726,58074},
{0,0,64080},
{0,62624,3822},
{0,0,60258},
{0,0,53706},
{0,0,58438},
{0,546,1820},
{0,0,58802},
{0,0,49156},
{0,0,59894},
{0,546,1456},
{0,0,56436},
{0,0,50066},
{0,0,59166},
{0,546,909},
{0,0,52978},
{0,0,51340},
{0,0,59348},
{0,546,1092}
};
#else
std::int32_t etrkPressHand[19][3]{
    {0, 725, 63535},
    {0, 0, 65354},
    {0, 62624, 3821},
    {0, 0, 1091},
    {0, 0, 61532},
    {0, 0, 63535},
    {0, 546, 1820},
    {0, 0, 58802},
    {0, 0, 54253},
    {0, 0, 59894},
    {0, 546, 1456},
    {0, 0, 56436},
    {0, 0, 56072},
    {0, 0, 59167},
    {0, 546, 908},
    {0, 0, 52979},
    {0, 0, 56801},
    {0, 0, 59349},
    {0, 546, 1091},
};
#endif
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_AREA_ETRK_TABLE == 2
#if defined(SHENMUE_EVENT_OVERLAY)
static int etrkReturnHand[19][3] = {
{0,726,63534},
{0,0,65354},
{0,62624,3822},
{0,0,1092},
{0,0,61532},
{0,0,63534},
{0,546,1820},
{0,0,58802},
{0,0,54252},
{0,0,59894},
{0,546,1456},
{0,0,56436},
{0,0,56072},
{0,0,59166},
{0,546,909},
{0,0,52978},
{0,0,56800},
{0,0,59348},
{0,546,1092}
};
#else
std::int32_t etrkReturnHand[19][3]{
    {0, 64624, 58984},
    {0, 181, 546},
    {0, 63716, 5642},
    {0, 0, 56801},
    {0, 0, 56983},
    {0, 0, 52615},
    {0, 546, 1820},
    {0, 0, 58802},
    {0, 0, 54253},
    {0, 0, 53888},
    {0, 546, 1456},
    {0, 0, 56436},
    {0, 0, 56072},
    {0, 0, 55162},
    {0, 546, 908},
    {0, 0, 52979},
    {0, 0, 52250},
    {0, 0, 55890},
    {0, 546, 1091},
};
#endif
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_AREA_ETRK_TABLE == 1
#if defined(SHENMUE_EVENT_OVERLAY)
static Vector3i etrkSelectorHandRotation = {55708,64809,5096};
#else
const Vector3i etrkSelectorHandRotation{55709, 64809, 5095};
#endif
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_AREA_ETRK_TABLE == 1
#if defined(SHENMUE_EVENT_OVERLAY)
static Vector3i etrkPlayerHandRotation = {0,0,0};
#else
Vector3i etrkPlayerHandRotation{};
#endif
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_AREA_ETRK_TABLE == 5
#if defined(SHENMUE_EVENT_OVERLAY)
static Vector3i etrkOpenRotations[30] =
#else
const Vector3i etrkOpenRotations[30] =
#endif
{
    {0, 0, 0},
    {0, 1456, 0},
    {0, 2184, 0},
    {0, 2730, 0},
    {0, 3458, 0},
    {0, 4004, 0},
    {0, 4733, 0},
    {0, 5461, 0},
    {0, 6007, 0},
    {0, 6735, 0},
    {0, 7463, 0},
    {0, 8192, 0},
    {0, 8556, 0},
    {0, 9102, 0},
    {0, 9830, 0},
    {0, 10558, 0},
    {0, 11286, 0},
    {0, 12196, 0},
    {0, 12925, 0},
    {0, 13835, 0},
    {0, 14563, 0},
    {0, 15291, 0},
    {0, 16019, 0},
    {0, 16748, 0},
    {0, 17476, 0},
    {0, 18204, 0},
    {0, 18932, 0},
    {0, 19660, 0},
    {0, 20388, 0},
    {0, 21117, 0},
};
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace shenmue::s2::areas
#endif
