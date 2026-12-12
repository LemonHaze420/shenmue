#ifndef SHENMUE_S2_STREET_WATCH_H
#define SHENMUE_S2_STREET_WATCH_H

#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/common/et_street.h"
#define STREET_WATCH_QSFA 1
#define STREET_WATCH_QTB1 2
#define STREET_WATCH_QSFB 3
#define STREET_WATCH_QSFC 4
#define STREET_WATCH_QSFD 5
#define STREET_WATCH_QGBT 6
#define STREET_WATCH_QKBT 7
#define STREET_WATCH_QJBT 8
#define STREET_WATCH_QLBT 9
#define STREET_WATCH_QSFF 10
#define STREET_WATCH_Q100 11
#define STREET_WATCH_AB00 12

#if SHENMUE_STREET_WATCH_AREA == STREET_WATCH_QSFA
#define WATCH_FIGHTER SHEN_NAME4('K', 'Z', 'N', '_')
#define WATCH_PARTNER SHEN_NAME4('S', 'F', 'A', '_')
#define WATCH_ANNOUNCER SHEN_NAME4('C', 'H', 'N', '_')
#define WATCH_PACKAGE "QSFA"
#define WATCH_RADIUS_SQUARED 42.25f
#define WATCH_CENTRE_X 174.4f
#define WATCH_CENTRE_Y 100.0f
#define WATCH_CENTRE_Z 233.5724f
#define WATCH_FIGHTER_STYLE 27
#define WATCH_PARTNER_STYLE 17
#define WATCH_FORMATION_ASSIGNMENTS 2

#define WATCH_CENTRE                                                                                                                                           \
    { 174.4f, 100.0f, 233.5724f }
#define WATCH_APPROACH_CENTRE                                                                                                                                  \
    { 240.5f, 100.0f, 92.5f }
#define WATCH_ROOFTOP_CENTRE                                                                                                                                   \
    { 229.55f, 83.91f, 129.0f }
#define WATCH_AREA "QSFA"
#define WATCH_FIRE_COUNT 4
#define WATCH_FIRE_WIDTH 0.9f
#define WATCH_FIRE_HEIGHT 0.9f
#define WATCH_NIGHT_NPCS 0
#define WATCH_DAY_NPCS 0
#elif SHENMUE_STREET_WATCH_AREA == STREET_WATCH_QTB1
#define WATCH_FIGHTER SHEN_NAME4('K', 'F', 'T', '_')
#define WATCH_PARTNER SHEN_NAME4('S', 'F', 'B', '_')
#define WATCH_ANNOUNCER SHEN_NAME4('C', 'H', 'N', '_')
#define WATCH_PACKAGE "QSFE"
#define WATCH_RADIUS_SQUARED 36.0f
#define WATCH_CENTRE_X 203.16969299316406f
#define WATCH_CENTRE_Y 100.0f
#define WATCH_CENTRE_Z 246.56700134277344f
#define WATCH_FIGHTER_STYLE 30
#define WATCH_PARTNER_STYLE 17
#define WATCH_FORMATION_ASSIGNMENTS 2

#define WATCH_CENTRE                                                                                                                                           \
    { 203.16969299316406f, 100.0f, 246.56700134277344f }
#define WATCH_APPROACH_CENTRE                                                                                                                                  \
    { 240.5f, 100.0f, 92.5f }
#define WATCH_ROOFTOP_CENTRE                                                                                                                                   \
    { 229.55f, 83.91f, 129.0f }
#define WATCH_AREA "QTB1"
#define WATCH_FIRE_COUNT 2
#define WATCH_FIRE_WIDTH 0.9f
#define WATCH_FIRE_HEIGHT 0.9f
#define WATCH_NIGHT_NPCS 10
#define WATCH_DAY_NPCS 15
#elif SHENMUE_STREET_WATCH_AREA == STREET_WATCH_QSFB
#define WATCH_FIGHTER SHEN_NAME4('V', 'N', 'E', '_')
#define WATCH_PARTNER SHEN_NAME4('S', 'F', 'A', '_')
#define WATCH_ANNOUNCER SHEN_NAME4('C', 'H', 'N', '_')
#define WATCH_PACKAGE "QSFB"
#define WATCH_RADIUS_SQUARED 30.25f
#define WATCH_CENTRE_X 334.5f
#define WATCH_CENTRE_Y 83.75f
#define WATCH_CENTRE_Z 80.72000122070312f
#define WATCH_FIGHTER_STYLE 18
#define WATCH_PARTNER_STYLE 17
#define WATCH_FORMATION_ASSIGNMENTS 2

#define WATCH_CENTRE                                                                                                                                           \
    { 334.5f, 83.75f, 80.72000122070312f }
#define WATCH_APPROACH_CENTRE                                                                                                                                  \
    { 240.5f, 83.75f, 92.5f }
#define WATCH_ROOFTOP_CENTRE                                                                                                                                   \
    { 229.5500030517578f, 83.91000366210938f, 129.0f }
#define WATCH_AREA "QSFB"
#define WATCH_FIRE_COUNT 5
#define WATCH_FIRE_WIDTH 0.5f
#define WATCH_FIRE_HEIGHT 0.6f
#define WATCH_NIGHT_NPCS 6
#define WATCH_DAY_NPCS 13
#elif SHENMUE_STREET_WATCH_AREA == STREET_WATCH_QSFC
#define WATCH_FIGHTER SHEN_NAME4('A', 'W', '1', '_')
#define WATCH_PARTNER SHEN_NAME4('S', 'F', 'A', '_')
#define WATCH_ANNOUNCER SHEN_NAME4('C', 'H', 'N', '_')
#define WATCH_PACKAGE "QSFC"
#define WATCH_RADIUS_SQUARED 56.25f
#define WATCH_CENTRE_X 268.20001220703125f
#define WATCH_CENTRE_Y 94.83000183105469f
#define WATCH_CENTRE_Z 42.06999969482422f
#define WATCH_FIGHTER_STYLE 31
#define WATCH_PARTNER_STYLE 17
#define WATCH_FORMATION_ASSIGNMENTS 1

#define WATCH_CENTRE                                                                                                                                           \
    { 268.20001220703125f, 94.83000183105469f, 42.06999969482422f }
#define WATCH_APPROACH_CENTRE                                                                                                                                  \
    { 240.5f, 94.83000183105469f, 92.5f }
#define WATCH_ROOFTOP_CENTRE                                                                                                                                   \
    { 229.5500030517578f, 83.91000366210938f, 129.0f }
#define WATCH_AREA "QSFC"
#define WATCH_FIRE_COUNT 3
#define WATCH_FIRE_WIDTH 0.3f
#define WATCH_FIRE_HEIGHT 0.6f
#define WATCH_NIGHT_NPCS 10
#define WATCH_DAY_NPCS 15
#elif SHENMUE_STREET_WATCH_AREA == STREET_WATCH_QSFD
#define WATCH_FIGHTER SHEN_NAME4('S', 'F', '5', '_')
#define WATCH_PARTNER SHEN_NAME4('S', 'F', 'A', '_')
#define WATCH_ANNOUNCER SHEN_NAME4('C', 'H', 'N', '_')
#define WATCH_PACKAGE "QSFD"
#define WATCH_RADIUS_SQUARED 30.25f
#define WATCH_CENTRE_X 137.5f
#define WATCH_CENTRE_Y 100.2249984741211f
#define WATCH_CENTRE_Z 111.56999969482422f
#define WATCH_FIGHTER_STYLE 29
#define WATCH_PARTNER_STYLE 17
#define WATCH_FORMATION_ASSIGNMENTS 2

#define WATCH_CENTRE                                                                                                                                           \
    { 137.5f, 100.2249984741211f, 111.56999969482422f }
#define WATCH_APPROACH_CENTRE                                                                                                                                  \
    { 240.5f, 100.2249984741211f, 92.5f }
#define WATCH_ROOFTOP_CENTRE                                                                                                                                   \
    { 229.5500030517578f, 83.91000366210938f, 129.0f }
#define WATCH_AREA "QSFD"
#define WATCH_FIRE_COUNT 4
#define WATCH_FIRE_WIDTH 0.9f
#define WATCH_FIRE_HEIGHT 0.9f
#define WATCH_NIGHT_NPCS 12
#define WATCH_DAY_NPCS 18
#elif SHENMUE_STREET_WATCH_AREA == STREET_WATCH_QGBT
#define WATCH_FIGHTER SHEN_NAME4('S', 'F', '6', '_')
#define WATCH_PARTNER SHEN_NAME4('S', 'F', 'A', '_')
#define WATCH_ANNOUNCER SHEN_NAME4('C', 'H', 'N', '_')
#define WATCH_PACKAGE "QGBT"
#define WATCH_RADIUS_SQUARED 45.5625f
#define WATCH_CENTRE_X 371.7799987792969f
#define WATCH_CENTRE_Y 76.05000305175781f
#define WATCH_CENTRE_Z 120.77999877929688f
#define WATCH_FIGHTER_STYLE 24
#define WATCH_PARTNER_STYLE 2
#define WATCH_FORMATION_ASSIGNMENTS 0

#define WATCH_CENTRE                                                                                                                                           \
    { 371.7799987792969f, 76.05000305175781f, 120.77999877929688f }
#define WATCH_APPROACH_CENTRE                                                                                                                                  \
    { 240.5f, 76.05000305175781f, 92.5f }
#define WATCH_ROOFTOP_CENTRE                                                                                                                                   \
    { 229.55f, 83.91f, 129.0f }
#define WATCH_AREA "QGBT"
#elif SHENMUE_STREET_WATCH_AREA == STREET_WATCH_QKBT
#define WATCH_FIGHTER SHEN_NAME4('S', 'F', '4', '_')
#define WATCH_PARTNER SHEN_NAME4('G', 'O', 'I', '_')
#define WATCH_ANNOUNCER SHEN_NAME4('C', 'H', 'N', '_')
#define WATCH_PACKAGE "QKBT"
#define WATCH_RADIUS_SQUARED 36.0f
#define WATCH_CENTRE_X 238.5f
#define WATCH_CENTRE_Y 81.5f
#define WATCH_CENTRE_Z 126.0f
#define WATCH_FIGHTER_STYLE 26
#define WATCH_PARTNER_STYLE 17
#define WATCH_FORMATION_ASSIGNMENTS 0

#define WATCH_CENTRE                                                                                                                                           \
    { 238.5f, 81.5f, 126.0f }
#define WATCH_APPROACH_CENTRE                                                                                                                                  \
    { 240.5f, 81.5f, 92.5f }
#define WATCH_ROOFTOP_CENTRE                                                                                                                                   \
    { 229.55f, 83.91f, 129.0f }
#define WATCH_AREA "QKBT"
#elif SHENMUE_STREET_WATCH_AREA == STREET_WATCH_QJBT
#define WATCH_FIGHTER SHEN_NAME4('A', 'W', '3', '_')
#define WATCH_PARTNER SHEN_NAME4('S', 'F', 'B', '_')
#define WATCH_ANNOUNCER SHEN_NAME4('C', 'H', 'N', '_')
#define WATCH_PACKAGE "QJBT"
#define WATCH_RADIUS_SQUARED 45.5625f
#define WATCH_CENTRE_X 267.29998779296875f
#define WATCH_CENTRE_Y 85.5999984741211f
#define WATCH_CENTRE_Z 233.10000610351562f
#define WATCH_FIGHTER_STYLE 23
#define WATCH_PARTNER_STYLE 17
#define WATCH_FORMATION_ASSIGNMENTS 0
#define WATCH_CENTRE                                                                                                                                           \
    { 267.29998779296875f, 85.5999984741211f, 233.10000610351562f }
#define WATCH_APPROACH_CENTRE                                                                                                                                  \
    { 240.5f, 85.5999984741211f, 92.5f }
#define WATCH_ROOFTOP_CENTRE                                                                                                                                   \
    { 229.55f, 83.91f, 129.0f }
#define WATCH_AREA "QJBT"
#elif SHENMUE_STREET_WATCH_AREA == STREET_WATCH_QLBT
#define WATCH_FIGHTER SHEN_NAME4('S', 'F', '3', '_')
#define WATCH_PARTNER SHEN_NAME4('S', 'F', 'A', '_')
#define WATCH_ANNOUNCER SHEN_NAME4('C', 'H', 'N', '_')
#define WATCH_PACKAGE "QLBT"
#define WATCH_RADIUS_SQUARED 4.0f
#define WATCH_CENTRE_X 230.89999389648438f
#define WATCH_CENTRE_Y 128.6999969482422f
#define WATCH_CENTRE_Z 93.80000305175781f
#define WATCH_FIGHTER_STYLE 25
#define WATCH_PARTNER_STYLE 17
#define WATCH_FORMATION_ASSIGNMENTS 0
#define WATCH_CENTRE                                                                                                                                           \
    { 230.89999389648438f, 128.6999969482422f, 93.80000305175781f }
#define WATCH_APPROACH_CENTRE                                                                                                                                  \
    { 240.5f, 128.6999969482422f, 92.5f }
#define WATCH_ROOFTOP_CENTRE                                                                                                                                   \
    { 229.55f, 83.91f, 129.0f }
#define WATCH_AREA "QLBT"
#elif SHENMUE_STREET_WATCH_AREA == STREET_WATCH_AB00
#define WATCH_FIGHTER SHEN_NAME4('S', 'F', 'X', '_')
#define WATCH_PARTNER SHEN_NAME4('S', 'F', 'B', '_')
#define WATCH_ANNOUNCER SHEN_NAME4('C', 'H', 'N', '_')
#define WATCH_PACKAGE "ABSF"
#define WATCH_RADIUS_SQUARED 56.25f
#define WATCH_CENTRE_X 266.22f
#define WATCH_CENTRE_Y 96.85f
#define WATCH_CENTRE_Z 526.8f
#define WATCH_FIGHTER_STYLE 14
#define WATCH_PARTNER_STYLE 17
#define WATCH_FORMATION_ASSIGNMENTS 2
#define WATCH_CENTRE {266.22f, 96.85f, 526.8f}
#define WATCH_APPROACH_CENTRE {240.5f, 96.85f, 92.5f}
#define WATCH_ROOFTOP_CENTRE {229.55f, 83.91f, 129.0f}
#define WATCH_AREA "ABSF"
void QueueInitialSleep(int flags);

#elif SHENMUE_STREET_WATCH_AREA == STREET_WATCH_QSFF || SHENMUE_STREET_WATCH_AREA == STREET_WATCH_Q100
#if SHENMUE_STREET_WATCH_AREA == STREET_WATCH_Q100
#define WATCH_SECOND_FIGHTER SHEN_NAME4('K', 'Z', 'N', '_')
#define WATCH_SECOND_PARTNER SHEN_NAME4('S', 'F', 'B', '_')
#endif
#define WATCH_FIGHTER SHEN_NAME4('O', 'X', 'O', '_')
#define WATCH_PARTNER SHEN_NAME4('S', 'F', 'A', '_')
#define WATCH_ANNOUNCER SHEN_NAME4('C', 'H', 'N', '_')
#define WATCH_PACKAGE "QSFF"
#define WATCH_RADIUS_SQUARED 49.0f
#define WATCH_CENTRE_X 197.0f
#define WATCH_CENTRE_Y 100.0f
#define WATCH_CENTRE_Z 129.0f
#define WATCH_FIGHTER_STYLE 28
#define WATCH_PARTNER_STYLE 47
#define WATCH_FORMATION_ASSIGNMENTS 2

#define WATCH_CENTRE                                                                                                                                           \
    { 197.0f, 100.0f, 129.0f }
#define WATCH_APPROACH_CENTRE                                                                                                                                  \
    { 240.5f, 100.0f, 92.5f }
#define WATCH_ROOFTOP_CENTRE                                                                                                                                   \
    { 229.55f, 83.91f, 129.0f }
#define WATCH_AREA "QSFF"
#else
#error Unknown street-watch area
#endif

#if SHENMUE_STREET_WATCH_AREA == STREET_WATCH_QGBT || SHENMUE_STREET_WATCH_AREA == STREET_WATCH_QKBT || SHENMUE_STREET_WATCH_AREA == STREET_WATCH_QJBT ||      \
    SHENMUE_STREET_WATCH_AREA == STREET_WATCH_QLBT || SHENMUE_STREET_WATCH_AREA == STREET_WATCH_QSFF || SHENMUE_STREET_WATCH_AREA == STREET_WATCH_AB00
#define WATCH_FREE_ANNOUNCER 0
#else
#define WATCH_FREE_ANNOUNCER 1
#endif

typedef struct StreetWatchWork {
    HLibTask *task;
    unsigned char reserved04[0x30];
    int state;
    unsigned char reserved38[0x4c];
    EventReadCharactersWork *characters;
    unsigned int reserved88;
    HLibTask *audience;
    unsigned char reserved90[0xac];
} StreetWatchWork;
extern unsigned int areaFlags, areaHeldItemRestorePending;
extern int streetWatchInitialized, streetWatchParented;
extern StreetFightStartParameters streetWatchSelection;
extern int streetWatchRestart;
extern Vector3 streetWatchCentre, streetWatchApproachCentre, streetWatchRooftopCentre;
extern int streetWatchBusy;
HLibTask *QueueStreetWatch(unsigned int startParameters);
void KillStreetWatchFight(StreetWatchWork *work, unsigned int flags);
void RestoreStreetWatchActors(StreetWatchWork *work, unsigned int flags);
void StreetWatchMinigameCallback(void *data);
void QueueStreetWatchLostSyunen(void);
#if SHENMUE_STREET_WATCH_AREA == STREET_WATCH_QLBT
void LostSyunenCallback(void *data);
#endif
void RestartStreetWatch(void);
void StreetWatchMainCallback(void *data);
void ComputeStreetWatchCameraPoints(const Vector3 *player, float distance, const Vector3 *centre, Vector3 *middle, Vector3 *first, Vector3 *second);
void PrepareStreetWatchPlayerAngle(void);
int StreetWatchDirectionAngle(float x1, float z1, float x2, float z2);
int StreetWatchAngleDifference(int first, int second);
void SelectStreetWatchFight(shen_name area, StreetFightStartParameters *selection);
void StartStreetWatchFight(StreetFightStartParameters *selection, int *signal);
void AreaMain(unsigned int startParameters);
void AreaCleanup(int night);
void LoadAreaSceneSound(int night);
void StreetWatchBusyCallback(void *data);
void StreetWatchBusyNoop(void);
void CreateStreetWatchFire(void);

#endif

#endif
