#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/QES3/src/qes3.h"
static short qes3SparkPrimary[4], qes3SparkSecondary[4];
static Vector3 qes3SparkPrevious[4];
static float qes3SparkRates[4];
void InitializeQes3Sparks(void) {
    int i;
    for (i = 0; i < 4; i++) {
        qes3SparkPrimary[i] = -1;
        qes3SparkSecondary[i] = -1;
    }
}
void CreateQes3Sparks(short index, const Vector3 *position, float floorHeight, float rate) {
    Vector3 primaryVolume = {.1f, 0, .1f};
    Vector3 secondaryVolume = {.05f, 0, .05f};
    Vector3 primaryVelocity = {0, .1f, 0};
    Vector3 secondaryVelocity = {.05f, .03f, 0};
    Vector3 primaryVariance = {.5f, .5f, .5f};
    Vector3 secondaryVariance = {.02f, .02f, .02f};
    if (index > 4 || qes3SparkPrimary[index] != -1)
        return;
    {
        qes3SparkPrimary[index] = FTBL.CreateSplashEffect(position, &primaryVolume, 300, 0, 0, floorHeight, 0, 0);
        FTBL.SetParticleEffectColour(1, qes3SparkPrimary[index], 255, 255, 112, 16);
        FTBL.SetParticleEffectVelocity(1, qes3SparkPrimary[index], &primaryVelocity, &primaryVariance);
        FTBL.SetParticleEffectSize(1, qes3SparkPrimary[index], .03f, .03f);
        FTBL.ResumeParticleEffect(1, qes3SparkPrimary[index]);
        qes3SparkSecondary[index] = FTBL.CreateSplashEffect(position, &secondaryVolume, 1000, 0, 0, floorHeight, 0, 0);
        FTBL.SetParticleEffectColour(1, qes3SparkSecondary[index], 255, 255, 160, 32);
        FTBL.SetParticleEffectVelocity(1, qes3SparkSecondary[index], &secondaryVelocity, &secondaryVariance);
        FTBL.SetParticleEffectSize(1, qes3SparkSecondary[index], .03f, .03f);
        FTBL.ResumeParticleEffect(1, qes3SparkSecondary[index]);
        qes3SparkRates[index] = rate;
        qes3SparkPrevious[index].x = position->x;
        qes3SparkPrevious[index].y = position->y;
        qes3SparkPrevious[index].z = position->z;
    }
}
void UpdateQes3Sparks(short index, const Vector3 *position) {
    Vector3 camera;
    Vector3 primaryVolume = {.1f, 0, .1f};
    Vector3 secondaryVolume = {.05f, 0, .05f};
    Vector3 velocity = {.05f, .03f, 0};
    Vector3 variance = {.02f, .02f, .02f};
    if (index < 5 && qes3SparkPrimary[index] != -1) {
        float cameraDistance, distance;
        FTBL.camCtrlGetNextCamPos(&camera);
        cameraDistance = FTBL.GetEuclideanDistance(position, &camera);
        distance = FTBL.CalculatePlanarDistanceBetweenPoints(&qes3SparkPrevious[index], position);
        FTBL.SetParticleEffectPosition(1, qes3SparkPrimary[index], position, &primaryVolume);
        FTBL.SetParticleEffectBirthRate(1, qes3SparkPrimary[index], .1f);
        FTBL.SetParticleEffectBirthRate(1, qes3SparkPrimary[index], (distance * distance * .3f) * qes3SparkRates[index]);
        FTBL.SetParticleEffectSize(1, qes3SparkPrimary[index], cameraDistance * .002f, cameraDistance * .002f);
        velocity.x = (position->x - qes3SparkPrevious[index].x) * .5f;
        velocity.y = .03f;
        velocity.z = (position->z - qes3SparkPrevious[index].z) * .5f;
        FTBL.SetParticleEffectPosition(1, qes3SparkSecondary[index], position, &secondaryVolume);
        FTBL.SetParticleEffectVelocity(1, qes3SparkSecondary[index], &velocity, &variance);
        FTBL.SetParticleEffectBirthRate(1, qes3SparkSecondary[index], (distance * distance * .8f) * qes3SparkRates[index]);
        FTBL.SetParticleEffectBirthRate(1, qes3SparkSecondary[index], .1f);
        FTBL.SetParticleEffectSize(1, qes3SparkSecondary[index], cameraDistance * .004f, cameraDistance * .004f);
        qes3SparkPrevious[index].x = position->x;
        qes3SparkPrevious[index].y = position->y;
        qes3SparkPrevious[index].z = position->z;
    }
}
void StopQes3Sparks(short index) {
    if (index < 5) {
        unsigned int effect = qes3SparkPrimary[index];
        float rate = 0;
        if (effect != -1) {
            FTBL.SetParticleEffectBirthRate(1, effect, 0);
            FTBL.SetParticleEffectBirthRate(1, qes3SparkSecondary[index], rate);
        }
    }
}
void FreeQes3Sparks(short index) {
    if (index < 5 && qes3SparkPrimary[index] != -1) {
        FTBL.FreeParticleEffect(1, qes3SparkPrimary[index]);
        FTBL.FreeParticleEffect(1, qes3SparkSecondary[index]);
        qes3SparkPrimary[index] = -1;
        qes3SparkSecondary[index] = -1;
    }
}
void FreeAllQes3Sparks(void) {
    int i;
    for (i = 0; i < 4; i++)
        FreeQes3Sparks(i);
}
#endif
