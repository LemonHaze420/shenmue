#pragma once
#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/event_queued_dc.h"
#include "s2/event_utility_dc.h"
#define BIL_RYO SHEN_NAME4('R', 'Y', 'O', '_')
#define BIL_REN SHEN_NAME4('R', 'E', 'N', '_')
#define BIL_BASE SHEN_NAME4('B', 'A', 'S', 'E')
typedef struct FourBilRoute {
    Vector3 *points;
    unsigned count;
    float *lengths;
    short connections[8];
    float connectionLengths[8];
    float *laneBounds;
    int *auxiliary;
    shen_name name;
    unsigned flags;
} FourBilRoute;
typedef struct FourBilControl {
    int (*nextStage)(void);
    int state;
    int triggerDelay;
} FourBilControl;
static FourBilControl bilControl;
static int routeSelection;
static const char bilPackage[] = "4BIL";
static Vector3 routePoints[14] = {{282.6889953613281f, 0.0f, 477.4867248535156f}, {283.3759765625f, 0.0f, 481.99114990234375f},
    {284.0629577636719f, 0.0f, 486.4955749511719f}, {289.6352844238281f, 0.0f, 487.0299987792969f}, {302.0776062011719f, 0.0f, 487.1063537597656f},
    {310.4742736816406f, 0.0f, 484.8923034667969f}, {313.0696105957031f, 0.0f, 476.7232360839844f}, {316.42828369140625f, 0.0f, 467.8670959472656f},
    {323.06927490234375f, 0.0f, 463.66802978515625f}, {327.6492614746094f, 0.0f, 459.39263916015625f}, {327.8782653808594f, 0.0f, 451.7580261230469f},
    {327.7256164550781f, 0.0f, 446.642822265625f}, {322.9929504394531f, 0.0f, 446.2611083984375f}, {318.2602844238281f, 0.0f, 445.87939453125f}};
static float routeLengths[12] = {75.61819458007812f, 4.162051200866699f, 5.954732894897461f, 10.468947410583496f, 8.616436958312988f, 8.110468864440918f,
    8.723881721496582f, 7.530961990356445f, 6.376817226409912f, 6.653209209442139f, 4.859306812286377f, 4.161384105682373f};
static float laneBounds[22] = {2.700000047683716f, 3.0f, 1.7999999523162842f, 2.4000000953674316f, 2.200000047683716f, 2.5f, 0.800000011920929f,
    1.600000023841858f, 1.399999976158142f, 3.0f, 3.0f, 1.5f, 3.0f, 1.2999999523162842f, 0.800000011920929f, 1.7000000476837158f, 0.20000000298023224f,
    0.4000000059604645f, 0.30000001192092896f, 0.4000000059604645f, 0.800000011920929f, 1.100000023841858f};
static int auxiliary[3] = {0};
static FourBilRoute renRoute = {routePoints, 14, routeLengths, {0}, {0}, laneBounds, auxiliary, SHEN_NAME4('R', 'E', 'N', '3'), 0};
static shen_name characters[2] = {BIL_REN, 0xffffffffU};
static Vector3 basePosition = {318.0f, 100.0f, 444.79998779296875f};
static Vector3i baseRotation = {0, 0, 0};
static Vector3 renStart = {282.0f, 100.0f, 475.0f};
static Vector3 renRouteOrigin = {320.5f, 100.0f, 446.5f};
static Vector3i renRotation = {0, 32768, 0};
static int renRouteYaw = 0x4000;
static Vector3 trigger = {327.0f, 100.0f, 459.0f};
static Vector3 renRouteTarget = {325.79998779296875f, 101.5999984741211f, 458.1000061035156f};
void Start4Bil(void);
void Update4Bil(void *data);
void Setup4Bil(void);
void Cleanup4Bil(void);
void LockPlayer(void);
void HideRen(void);
void StartRenRoute(void);
int CheckRunTrigger(void);
int CheckWaitTrigger(void);
int StartGreeting(void);
int ContinueGreeting(void);
int FinishConversation(void);
int StartAmbush(void);
int StartLateGreeting(void);
int StartFenceRun(void);
int FinishFenceJump(void);
#else
#include "s2/area_event.hpp"
namespace shenmue::s2::areas {
void Initialize4Bil();
void Start4Bil(std::uintptr_t argument);
extern const ScriptAreaDefinition area4BilScriptDefinition;
} // namespace shenmue::s2::areas
#endif
