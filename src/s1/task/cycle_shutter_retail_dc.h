#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_CYCLE_SHUTTER_RETAIL_DC_HPP)
#define SHENMUE_S1_TASK_CYCLE_SHUTTER_RETAIL_DC_HPP
#include "common/math_dc.h"
#include "common/types_dc.h"
#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

#if defined(SHENMUE_S1_SHC)
struct ShutterCommand {
    uint32_t opcode;
    shen_name name;
    uint32_t mode;
};
#endif

struct ShutterDefinition {
    shen_name name;
    shen_name model;
    Vector3 position;
    Vector3 target;
    float angle1Degrees;
    float angle2Degrees;
    float heightOffset;
    SHEN_BYTE retained2c[8];
    uint32_t exitEnabled;
    Vector3 exitPosition;
    float angle3Degrees;
};

struct ShutterFile {
    shen_name name;
    shen_name area;
    int32_t count;
    ShutterDefinition definitions[1];
};

struct ShutterState {
    shen_name name;
    shen_name model;
    Vector3 position;
    Vector3 target;
    uint32_t angle1;
    uint32_t angle2;
    float height;
    float step;
    float startHeight;
    float targetHeight;
    SHEN_BYTE retained38;
    uint8_t state;
    SHEN_BYTE retained3a[2];
    uint32_t exitEnabled;
    Vector3 exitPosition;
    uint32_t angle3;
    uint32_t cycleIndex;
    int32_t lastDispatchTime;
};








#define CYCLE_SHUT ((shen_name)(SHEN_NAME4('S', 'H', 'U', 'T')))

extern ShutterFile *g_shutterFile;
extern ShutterState *g_shutterStates;
extern shen_name g_shutterArea;
extern int32_t g_shutterCount;

int32_t LoadSHUT();

extern Vector3 g_shopExitPosition;
extern int32_t g_shopExitYaw;
extern int32_t g_shopExitPublished;
int32_t ControlShopShutter(shen_name name, int32_t mode, int32_t priority);
uint32_t GetShutterNameByIndex(int32_t index);
int32_t GetShopExitTransform(Vector3 *position, int32_t *yaw);
void ClearShopExitTransform();
int32_t ResolveShopExitForArea(shen_name area, Vector3 *position, int32_t *yaw);

#endif

#endif
