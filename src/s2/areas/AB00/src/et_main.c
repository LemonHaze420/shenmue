#if defined(SHENMUE_EVENT_OVERLAY)

#include "s2/areas/common/et_street_watch.h"
#include "s2/areas/area_0059.hpp"

HarborFloatingModel harborFloatingModelsAB00[] = {{5, {132.1f, 93.928f, 492.16f}}, {6, {132.1f, 93.928f, 524.16f}}, {7, {132.1f, 93.928f, 556.16f}},
    {8, {100.1f, 93.928f, 524.16f}}, {9, {100.1f, 93.928f, 556.16f}}, {-1, {0.0f, 0.0f, 0.0f}}};
static unsigned char distanceAB00[0x100];
static unsigned char kernelAB00First[0x100];
static unsigned char kernelAB00Second[0x100];

static int initializing;
static int fire = 0;
void MainCallback(void *taskData);
void WaveCallback(void);
void CreateAreaFire(void);
void InitializeSleep(void);
void TrySleep(void);

void AreaMain(unsigned int parameters) {
    HLibTask *task;
    const float *first;
    initializing = 1;
    task = FTBL.HLib_EnqueueTaskWithoutParameter(MainCallback, 4, 11, TASK_EVNT);
    FTBL.HLib_SetupTimedTask(task, 3);
    InitializeSleep();
    if (FTBL.EV_GetShenmueFlag(255))
        AreaCleanup(1);
    else
        AreaCleanup(0);
    if (FTBL.EV_GetShenmueFlag(199)) {
        FTBL.SetFightModeFlags((unsigned short)(FTBL.GetFightModeFlags() | 1U));
        FTBL.SetFightModeFlags((unsigned short)(FTBL.GetFightModeFlags() | 2U));
    }
    QueueStreetWatch(parameters);
    FTBL.EV_SetPlayerFlag(12, 2228, 0);
    FTBL.GenerateFFT(2.0f);
    FTBL.fft_fill_dist(FTBL.fft_fill_krn(10.0f, FTBL.generate_distance_falloff_row_major(1.717f, distanceAB00)));
    first = (const float *)(FTBL.fft_fill_krn(0.061f, FTBL.generate_distance_falloff_kernel_8x8(0.376f, kernelAB00First)));
    FTBL.fft_bins_load_pairwise_tables(first, (const float *)(FTBL.fft_fill_krn(0.073f, FTBL.generate_distance_falloff_kernel_8x8(0.647f, kernelAB00Second))));
    FTBL.FFTUtil(0.001f, 0.001f);

    {
        Vector3 direction = {-.1632f, .9818f, -.0969f};
        FTBL.set_lighting_flags(.1f, &direction);
    }
    FTBL.HLib_EnqueueTaskWithoutParameter((void (*)(void *))WaveCallback, 3, 2, SHEN_NAME4('w', 'a', 'v', 'e'));
    FTBL.SetMapModelVertexShaderType(2, 1);
    FTBL.SetMapModelVertexShaderType(3, 1);
    WaveCallback();
    initializing = 0;
}

void AreaCleanup(int night) {
    FTBL.SetMapModelDataDefaultVertexShader();
    if (night) {
        FTBL.EV_lightLoad(LIGHT_DEFAULT_DEFINITION);
        FTBL.PushGlobalLightingProgram();
        FTBL.CheckIsArgEquZero(1, 1);
        FTBL.SetObjectFlagByIndex(10, 0);
        FTBL.SetObjectFlagByIndex(11, 1);
        CreateAreaFire();
    } else {
        FTBL.ReinitializeLights(1);
        FTBL.SetLightFlagForIndex(0, 2);
        FTBL.SetLightEntryIndex(0, 1);
        FTBL.SetObjectFlagByIndex(11, 0);
        FTBL.SetObjectFlagByIndex(10, 1);
        FTBL.SuspendParticleEffect(4, fire);
    }
    if (!initializing)
        LoadAreaSceneSound(night);
}

void LoadAreaSceneSound(int night) {
    if (night) {
        if (!FTBL.EV_GetShenmueFlag(199) && !FTBL.EV_GetPlayerFlag(11, 1015))
            FTBL.EV_LoadAudio("AB00_000", 1);
    } else if (!FTBL.EV_GetShenmueFlag(199) && !FTBL.EV_GetPlayerFlag(11, 1015))
        FTBL.EV_LoadAudio("AB00_000", 0);
}

void MainCallback(void *taskData) {
    if (FTBL.ryoNotBusy())
        TrySleep();
}

void WaveCallback(void) {
    Vector3 position;
    EventDateTime date;
    int update;
    if (FTBL.EV_GetPlayerFlag(11, 2228))
        return;
    update = initializing;
    FTBL.GetCurrentDateTime((DateTime *)&date);
    if (!(date.minute & 7) && !date.second)
        update = 1;
    if (FTBL.EV_authSceneCtrl(-18) == SHEN_NAME4('Y', 'O', 'R', 'U'))
        update = 1;
    if (!update) {
        FTBL.GetCharaPosition(STREET_FIGHT_RYO, STREET_FIGHT_INVALID, &position, 0x40000000);
        if (position.x > 193.0f)
            return;
    }
    {
        HarborWeatherColours *colours = &((HarborWeatherValues *)FTBL.GetInterpolatedWeatherValues())->colours;
        float diffuseRed = (unsigned char)(colours->diffuse >> 16) / 255.0f;
        float diffuseGreen = (unsigned char)(colours->diffuse >> 8) / 255.0f;
        float diffuseBlue = (unsigned char)colours->diffuse / 255.0f;
        float specularRed = (unsigned char)(colours->specular >> 16) / 255.0f;
        float specularGreen = (unsigned char)(colours->specular >> 8) / 255.0f;
        float specularBlue = (unsigned char)colours->specular / 255.0f;
        float power;
        void *model;
        diffuseRed *= 0.3607f;
        diffuseGreen *= 0.3725f;
        diffuseBlue *= 0.4352f;
        specularRed *= 0.2549f;
        specularGreen *= 0.38f;
        specularBlue *= 0.2862f;
        power = 42.54f;
        FTBL.BuildLightingTableFrom(1, 1.0f, 1.0f, diffuseRed, diffuseGreen, diffuseBlue, specularRed, specularGreen, specularBlue, power, 1.0f);

        model = FTBL.GetMapModelRoot(2);
        FTBL.CalculateFieldCollision(((HarborMapModelRoot *)model)->model->collision);
        model = FTBL.GetMapModelRoot(3);
        FTBL.TransformFieldCollisionForModel(model);
    }
    FTBL.nlSetTexanimUV(-.0003f, .0003f);
    FTBL.RecursiveApplyTexAnimUVs(FTBL.GetMapModelRoot(3));
    FTBL.ApplyMapModelTransforms(2, harborFloatingModelsAB00);
}

void CreateAreaFire(void) {
    Vector3 firePositions[6];
    int index;
    firePositions[0].x = 289.8f;
    firePositions[0].z = 594.83f;
    firePositions[1].x = 292.09f;
    firePositions[1].z = 580.81f;
    firePositions[2].x = 305.61f;
    firePositions[2].z = 589.22f;
    firePositions[3].x = 286.85f;
    firePositions[3].z = 572.95f;
    firePositions[4].x = 293.42f;
    firePositions[4].z = 589.27f;
    firePositions[5].x = 305.61f;
    firePositions[5].z = 593.27f;
    firePositions[0].y = firePositions[1].y = firePositions[2].y = firePositions[3].y = firePositions[4].y = firePositions[5].y = 96.24f;
    fire = FTBL.CreateFireEffect(&firePositions[0], .9f, .9f, 0, 4);
    FTBL.SetFireFalloffScalar(fire, -.15f);
    for (index = 1; index < 6; ++index)
        FTBL.SetFirePosition(fire, index, &firePositions[index]);
    FTBL.ResumeParticleEffect(4, fire);
}

#endif
