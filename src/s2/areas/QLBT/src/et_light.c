#if defined(SHENMUE_EVENT_OVERLAY)

#include "s2/areas/common/et_street_watch.h"
void ComputeLightAngles(const Vector3 *direction, Vector3i *rotation);
void ResetLights(void);
Vector3 qlbtTrackedLightPositions[2];
int qlbtLightsPositioned;

void SetupLights(void) {
    float firstColour[4], secondColour[4], firstFalloff[2], secondFalloff[2];
    int i;
    FTBL.AssignLightProgram(0);
    FTBL.SetDefaultVSByIndex(1);
    FTBL.SetLightEntryIndex(21, 0);
    FTBL.SetLightEntryIndex(22, 0);
    firstColour[0] = 1.0f;
    firstColour[1] = 1.0f;
    firstColour[2] = .9300000071525574f;
    firstColour[3] = .6399999856948853f;
    firstFalloff[0] = 1.5f;
    firstFalloff[1] = 8.0f;
    secondColour[0] = 1.0f;
    secondColour[1] = .9800000190734863f;
    secondColour[2] = .800000011920929f;
    secondColour[3] = .4000000059604645f;
    secondFalloff[0] = 1.0f;
    secondFalloff[1] = 8.0f;
    FTBL.ResetLightEntry(13);
    FTBL.ResetLightEntry(14);
    FTBL.SetLightFlagForIndex(13, 4);
    FTBL.SetLightFlagForIndex(14, 4);
    FTBL.SetLightRuntimeColour(13, firstColour);
    FTBL.SetLightRuntimeColour(14, secondColour);
    FTBL.SetLightSceneIntensity(13, 1.0f);
    FTBL.SetLightSceneIntensity(14, 1.0f);
    FTBL.SetLightRange(13, 12.0f);
    FTBL.SetLightRange(14, 12.0f);
    FTBL.SetLightFalloff(13, firstFalloff);
    FTBL.SetLightFalloff(14, secondFalloff);
    FTBL.SetLightEntryIndex(13, 1);
    FTBL.SetLightEntryIndex(14, 1);
    for (i = 0; i < 2; i++) {
        qlbtTrackedLightPositions[i].x = 230.89999389648438f;
        qlbtTrackedLightPositions[i].y = 130.1999969482422f;
        qlbtTrackedLightPositions[i].z = 93.80000305175781f;
    }
    ResetLights();
}
void TrackLights(void) {
    shen_name lamps[2], actors[2];
    Vector3 positions[2];
    Vector3 position, direction;
    Vector3i rotation;
    int i;
    if (!FTBL.DoesScenarioCharacterExist(SHEN_NAME4('L', 'G', 'T', '1')))
        return;
    if (FTBL.DoesScenarioCharacterExist(SHEN_NAME4('L', 'G', 'T', '2')))
        SetStreetFightCharacterVisible(SHEN_NAME4('L', 'G', 'T', '2'), 0);
    lamps[0] = SHEN_NAME4('L', 'G', 'T', '1');
    lamps[1] = SHEN_NAME4('L', 'G', 'T', '3');
    if (FTBL.DoesScenarioCharacterExist(SHEN_NAME4('A', 'W', '5', '_')))
        actors[0] = SHEN_NAME4('A', 'W', '5', '_');
    else
        actors[0] = SHEN_NAME4('S', 'F', 'A', '_');
    actors[1] = WATCH_FIGHTER;
    if (FTBL.DoesScenarioCharacterExist(actors[1]) && FTBL.DoesScenarioCharacterExist(actors[0])) {
        for (i = 0; i < 2; i++)
            FTBL.GetCharaPosition(actors[i], 0, &positions[i], 0x40000000);
    } else {
        for (i = 0; i < 2; i++) {
            positions[i].x = 230.89999389648438f;
            positions[i].y = 130.1999969482422f;
            positions[i].z = 93.80000305175781f;
        }
    }
    for (i = 0; i < 2; i++) {
        direction.x = positions[i].x - qlbtTrackedLightPositions[i].x;
        direction.z = positions[i].z - qlbtTrackedLightPositions[i].z;
        direction.x *= .5f;
        direction.z *= .5f;
        qlbtTrackedLightPositions[i].x += direction.x;
        qlbtTrackedLightPositions[i].z += direction.z;
        FTBL.GetCharaPosition(lamps[i], STREET_FIGHT_INVALID, &position, 0x40000000);
        direction.x = qlbtTrackedLightPositions[i].x - position.x;
        direction.y = qlbtTrackedLightPositions[i].y - position.y;
        direction.z = qlbtTrackedLightPositions[i].z - position.z;
        ComputeLightAngles(&direction, &rotation);
        FTBL.EV_AT_SetAngY_0(lamps[i], 0x78000000, &rotation, 0);
        {
            float scale = (134.6300048828125f - position.y) / direction.y;
            position.x += scale * direction.x;
            position.y += scale * direction.y;
            position.z += scale * direction.z;
        }
        FTBL.SetLightRuntimePosition(i + 13, &position);
        direction.x = -direction.x;
        direction.y = -direction.y;
        direction.z = -direction.z;
        FTBL.SetLightSunDirection(i + 13, &direction);
    }
    if (!qlbtLightsPositioned) {
        FTBL.SetScenarioCharacterRadius(SHEN_NAME4('L', 'G', 'T', '1'), 100.0f);
        FTBL.SetScenarioCharacterRadius(SHEN_NAME4('L', 'G', 'T', '2'), 100.0f);
        FTBL.SetScenarioCharacterRadius(SHEN_NAME4('L', 'G', 'T', '3'), 100.0f);
        qlbtLightsPositioned = 1;
    }
}
void ComputeLightAngles(const Vector3 *direction, Vector3i *rotation) {
    float radius = __builtin_sqrtf(direction->x * direction->x + direction->z * direction->z);
    rotation->x = FTBL.InverseFixedAtan2(direction->y, radius) - 0x4000;
    rotation->y = FTBL.InverseFixedAtan2(direction->x, direction->z);
    rotation->z = 0;
}
void ResetLights(void) {
    qlbtLightsPositioned = 0;
}
#endif
