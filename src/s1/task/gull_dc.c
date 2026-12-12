#include "common/types_dc.h"
#include "shenmue_dc.h"

#include "s1/task/gull_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/scen/scen_dc.h"
#include "s1/task/scen/arguments_dc.h"
#include "s1/task/came_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/dynamic_map_dc.h"
#include "s1/render_callbacks_dc.h"
#include "platform/dc/sdk_dc.h"
#include "platform/dc/matrix_dc.h"

GullWork *g_gullWork = nullptr;
uint32_t g_gullEnabled = 1;

int32_t GULL_FindRoute(const Vector3 *points) {
    int32_t index;
    int32_t count = g_gullWork->routeCount;
    for (index = 0; index < count; ++index) {
        if (points == g_gullWork->routes[index].points)
            return index;
    }
    if (index >= 10)
        return -2;
    return -1;
}

uint32_t GULL_Create(const Vector3 *position, const Vector3 *points, float speed) {
    int32_t actorIndex;
    int32_t count = 0;
    int32_t routeIndex;
    if (g_gullWork->actorCount >= 64)
        return 0;
    actorIndex = g_gullWork->actorCount++;
    routeIndex = GULL_FindRoute(points);
    if (routeIndex == -2)
        return 0;
    if (routeIndex == -1) {
        routeIndex = g_gullWork->routeCount++;
        while (((uint32_t)floatAsU32(points[count].x)) != 0xffffffffU)
            ++count;
        g_gullWork->routes[routeIndex].count = count;
        g_gullWork->routes[routeIndex].points = points;
        InitializeCyclicSplineReader(&g_gullWork->readers[routeIndex], &g_gullWork->routes[routeIndex], 2);
        g_gullWork->trailCursors[routeIndex].index = 0;
        g_gullWork->trailCursors[routeIndex].retained04 = 0;
        g_gullWork->routeStep[routeIndex] = (speed * 1000.0f) / 108000.0f;
    }
    g_gullWork->actors[actorIndex].routeIndex = routeIndex;
    g_gullWork->actors[actorIndex].basePosition.x = position->x;
    g_gullWork->actors[actorIndex].basePosition.y = position->y;
    g_gullWork->actors[actorIndex].basePosition.z = position->z;
    g_gullWork->actors[actorIndex].wingFrame = 0;
    g_gullWork->actors[actorIndex].flapCooldown = ((int32_t)(RandomFloat() * 2.0f)) + 3;
    g_gullWork->actors[actorIndex].trailIndex = ((int32_t)(RandomFloat() * 192.0f));
    g_gullWork->actors[actorIndex].renderPending = 0;
    if (actorIndex == 0)
        g_gullWork->task = HLib_EnqueueTaskWithoutParameter(GULL_TaskCallback, 12, 0);
    return 0xffffffffU;
}

void GULL_TaskCallback(TaskData *taskData) {
    int32_t route;
    Vector3 eye;
    int32_t index;
    if (!g_gullEnabled)
        return;
    for (route = 0; route < g_gullWork->routeCount; ++route) {
        Vector3 tangent;
        GullTrailPoint *sample = &(g_gullWork->trails[route][g_gullWork->trailCursors[route].index]);
        CyclicSplineReader *const reader = &g_gullWork->readers[route];
        AdvanceCyclicSplineReader(reader, g_gullWork->routeStep[route]);
        GetCyclicSplinePosition(reader, &sample->position);

        GetCyclicSplineTangent(reader, &tangent);
        sample->yaw = ArcTan2Fixed(tangent.x - sample->position.x, tangent.z - sample->position.z);
        g_gullWork->trailCursors[route].index = (g_gullWork->trailCursors[route].index + 1U) & 0xffU;
    }

    CAME_GetEyePosition(&eye);
    for (index = 0; index < g_gullWork->actorCount; ++index) {
        float y;
        float sine;
        float bobScale;
        float distance;
        int32_t wingFrame;
        int32_t cooldown;
        GullActor *actor = &(g_gullWork->actors[index]);
        int32_t routeIndex = actor->routeIndex;
        int32_t trailIndex = actor->trailIndex;
        actor->position.x = actor->basePosition.x + g_gullWork->trails[routeIndex][trailIndex].position.x;
        y = actor->basePosition.y + g_gullWork->trails[routeIndex][trailIndex].position.y;
        sine = SinFixed(actor->bobAngle);
        bobScale = 0.1f;
        y = __builtin_fmaf(bobScale, sine, y);
        actor->position.y = y;
        actor->position.z = actor->basePosition.z + g_gullWork->trails[routeIndex][trailIndex].position.z;
        distance = CalculateDistanceBetweenPoints(&eye, &actor->position);
        if (distance > 8.0f)
            actor->modelType = 0;
        else if (distance > 4.0f)
            actor->modelType = 1;
        else
            actor->modelType = 2;
        trailIndex = ((uint8_t)(((uint32_t)(trailIndex)) + 1U));
        actor->trailIndex = trailIndex;
        actor->yaw = g_gullWork->trails[routeIndex][trailIndex].yaw;
        actor->bobAngle = ((int32_t)(((uint32_t)(actor->bobAngle)) + 0x800U));
        wingFrame = actor->wingFrame;
        cooldown = actor->flapCooldown;
        if (cooldown > 0) {
            ++wingFrame;
            if (wingFrame > 15) {
                wingFrame = 0;
                --cooldown;
            }
        } else if (wingFrame == 6 || wingFrame == 16) {
            --cooldown;
            wingFrame = 16;
            if (cooldown < -150) {
                cooldown = ((int32_t)(RandomFloat() * 2.0f)) + 3;
                wingFrame = 7;
            }
        } else {
            ++wingFrame;
            if (wingFrame == 6)
                cooldown = ((int32_t)(RandomFloat() * 15.0f)) - 105;
            if (wingFrame > 15)
                wingFrame = 0;
        }
        actor->flapCooldown = cooldown;
        actor->wingFrame = wingFrame;
        actor->renderPending = 1;
    }
    SubmitRenderCallback(GULL_Draw, nullptr);
}

void GULL_Draw(void *param) {
    int32_t index;
    int32_t count = g_gullWork->actorCount;
    for (index = 0; index < count; ++index) {
        GullActor *actor = &(g_gullWork->actors[index]);
        if (actor->renderPending) {
            if (MT5_TestPrimaryClipSphere(&actor->position, 0.52f)) {
                SaveWorkMatrix();
                Matrix4x4_preTranslate(actor->position.x, actor->position.y, actor->position.z);
                Matrix4x4_Scale(1.0f, 1.0f, 1.0f);
                Matrix4x4_RotateAroundY_Wrapper(actor->yaw);
                MT5_DrawOrdinaryOpaque(g_gullWork->frameNodes[actor->modelType][actor->wingFrame]);
                RestoreWorkMatrix();
            }
        }
        actor->renderPending = 0;
    }
}

void GULL_Destroy() {
    if (g_gullWork) {
        if (g_gullWork->task)
            HLib_DestroyTask(g_gullWork->task);
        g_gullWork->task = nullptr;
        g_gullWork->actorCount = 0;
        g_gullWork->routeCount = 0;
        g_gullEnabled = 1;
    }
}

uint32_t GULL_Enqueue() {
    PakChunkHeader *chunks[3];
    int32_t model;
    if (g_gullWork)
        return 0;
    g_gullWork = ((GullWork *)(HLib_AllocHeapMemBlock(sizeof(GullWork), GULL_RUNTIME)));

    chunks[0] = ((PakChunkHeader *)(ReadFile(kGullModelDirectory, "E160201P.MT3", GULL_EASY_MODEL)));
    chunks[1] = ((PakChunkHeader *)(ReadFile(kGullModelDirectory, "M160201P.MT3", GULL_MEDIUM_MODEL)));
    chunks[2] = ((PakChunkHeader *)(ReadFile(kGullModelDirectory, "H160201P.MT3", GULL_HIGH_MODEL)));
    g_gullWork->models[0] = PAKF_CreateModelFromChunk(chunks[0], nullptr);
    g_gullWork->models[1] = PAKF_CreateModelFromChunk(chunks[1], nullptr);
    g_gullWork->models[2] = PAKF_CreateModelFromChunk(chunks[2], nullptr);
    for (model = 0; model < 3; ++model) {
        int32_t frame;
        g_gullWork->frameNodes[model][0] = g_gullWork->models[model]->child;
        for (frame = 1; frame < 17; ++frame)
            g_gullWork->frameNodes[model][frame] = g_gullWork->frameNodes[model][frame - 1]->sibling;
    }
    g_gullWork->actorCount = 0;
    g_gullWork->routeCount = 0;
    g_gullEnabled = 1;
    return 0xffffffffU;
}

void GULL_ClearMapState() {
    g_gullWork = nullptr;
    g_gullEnabled = 1;
}

void GULL_ToggleEnabled() {
    g_gullEnabled = g_gullEnabled ? 0U : 1U;
}

#elif !SHENMUE_IS_DC || SHENMUE_IS_S1
#include "s1/boot_dc.h"
#include "s1/file_loader_dc.h"
#include "common/matrix_stack_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "s1/fcv_dc.h"
#include "s1/model_loader_dc.h"
#include "s1/dynamic_map_dc.h"
#include "s1/game_display_dc.h"
#include "s1/startup_assets_dc.h"
#include "s1/task/scen/arguments_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/pack_base_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/task/drwp_dc.h"
#include "common/types_dc.h"

#include "platform/dc/matrix_dc.h"
#include <mathf.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

float Vector3_Distance(const Vector3 *first, const Vector3 *second);
Mt5Object *PAKF_CloneModel(PackModel *model);

Task *g_pGULLTaskPtr = nullptr;
GullSequencePayload *ActiveGULLData = nullptr;
GullSplinePayload *g_gullSplines = nullptr;
SHEN_ARRAY(PackModel *, kGullModelCount, g_birdTypes) = SHEN_ZERO;
SHEN_ARRAY(void *, kGullModelCount, g_birdTypeHmdls) = SHEN_ZERO;
SHEN_ARRAY(Mt5Object *, kGullModelCount *kGullFrameNodeCount, g_gullFrameNodes) = SHEN_ZERO;
int8_t CurrentGULL = 0;
uint8_t CurrentMaxGULLs = 0;
int8_t curr_GULL_index = 0;
uint8_t GULL_max = 0;

enum { kGullPayloadToken = SHEN_NAME4('G', 'U', 'L', 'P') };
static constexpr int32_t kGullTaskToken = ((int32_t)(SHEN_NAME4('G', 'U', 'L', 'L')));
enum { kMaximumSplineKeys = 512 };
static constexpr float kGullTimeStep = 0.1f;

static bool IsFinite(SHEN_CREF(Vector3) value) {
}

int32_t HermiteSpline_GetInterpolated3D(const GullSplinePayload *spline, float time, Vector3 *output) {
    int32_t result;
    const int32_t count = spline->keyCount[0];
    float *const times = spline->keyTimes;
    float *const *values = spline->keyValues;
    result = HermiteSpline_InterpolateFCVKey(&output->x, time, count, times, *values++, spline->keySlopes[0]);
    if (result > 0) {
        HermiteSpline_InterpolateFCVKey(&output->y, time, count, times, *values++, spline->keySlopes[1]);
        HermiteSpline_InterpolateFCVKey(&output->z, time, count, times, *values, spline->keySlopes[2]);
    }
    return result;
}

void SPLI_Alloc(GullSplinePayload *spline) {
    float x0, y0, z0;
    float x1, y1, z1;
    int32_t iteration;
    int32_t key;
    int32_t count;
    float *time;
    const float *length0;
    int32_t step;
    int32_t axis;
    float length;
    float segment;
    float span;
    float dx, dy, dz;
    int32_t converged;
    float lengths[200];
    const int32_t keyCount = spline->keyCount[0];
    float *times = spline->keyTimes;
    const float *xValues = spline->keyValues[0];
    const float *yValues = spline->keyValues[1];
    const float *zValues = spline->keyValues[2];
    float *lengthCursor;

    x0 = *xValues++;
    y0 = *yValues++;
    z0 = *zValues++;
    *times = 0.0f;
    for (count = keyCount - 1; count != 0; --count) {
        x1 = *xValues++;
        y1 = *yValues++;
        z1 = *zValues++;
        dx = x1 - x0;
        dy = y1 - y0;
        dz = z1 - z0;
        x0 = x1;
        y0 = y1;
        z0 = z1;
        times[1] = times[0] + SHEN_SQRT(dx * dx + dy * dy + dz * dz);
        ++times;
    }
    for (axis = 0; axis < 3; ++axis)
        AllocSPLI(spline->keySlopes[axis], keyCount, spline->keyTimes, spline->keyValues[axis], spline->endpointSlopes[axis]);

    xValues = spline->keyValues[0];
    yValues = spline->keyValues[1];
    zValues = spline->keyValues[2];
    times = spline->keyTimes;
    for (iteration = 0; iteration < 0; ++iteration) {
        if (iteration % 100 == 0) {
        }
        for (axis = 0; axis < 3; ++axis)
            AllocSPLI(spline->keySlopes[axis], keyCount, spline->keyTimes, spline->keyValues[axis], spline->endpointSlopes[axis]);
        lengthCursor = lengths;
        *lengthCursor = 0.0f;
        length = 0.0f;
        for (key = 0; key < keyCount - 1; ++key) {
            segment = 0.0f;
            span = spline->keyTimes[key + 1] - spline->keyTimes[key];
            for (step = 0; step < 40; ++step) {
                const float t0 = (float)step * span / 40.0f + length;
                const float t1 = (float)(step + 1) * span / 40.0f + length;
                HermiteSpline_InterpolateFCVKey(&x0, t0, keyCount, times, xValues, spline->keySlopes[0]);
                HermiteSpline_InterpolateFCVKey(&y0, t0, keyCount, times, yValues, spline->keySlopes[1]);
                HermiteSpline_InterpolateFCVKey(&z0, t0, keyCount, times, zValues, spline->keySlopes[2]);
                HermiteSpline_InterpolateFCVKey(&x1, t1, keyCount, times, xValues, spline->keySlopes[0]);
                HermiteSpline_InterpolateFCVKey(&y1, t1, keyCount, times, yValues, spline->keySlopes[1]);
                HermiteSpline_InterpolateFCVKey(&z1, t1, keyCount, times, zValues, spline->keySlopes[2]);
                dx = x1 - x0;
                dy = y1 - y0;
                dz = z1 - z0;
                segment += SHEN_SQRT(dx * dx + dy * dy + dz * dz);
            }
            lengthCursor[1] = lengthCursor[0] + segment;
            ++lengthCursor;
            length += segment;
        }
        converged = 1;
        time = spline->keyTimes;
        length0 = lengths;
        for (count = keyCount; count != 0; --count) {
            const float delta = *time - *length0;
            *time = *length0++;
            if (SHEN_FABS(delta) > 0.001f)
                converged = 0;
            ++time;
        }
        if (converged)
            break;
    }
}

void GULL_UpdateInternal(GullSequencePayload *sequence) {
    Matrix4x4 billboard;
    Vector3 origin = {0.0f, 0.0f, 0.0f};
    Vector3 *next;
    float length;
    float dx;
    float dz;
    float scale;
    float zero;
    float *cursor;
    PushUnitMatrix();
    TranslateVector(&sequence->basePosition);
    next = &sequence->nextPosition;
    Matrix4x4_TransformPoint(next, next);
    Matrix4x4_Pop(1);
    length = Vector3_Distance(&sequence->nextPosition, &sequence->previousPosition);
    scale = 1.0f;
    zero = 0.0f;
    if (SHEN_FABS(length) < 1.1920929e-07f) {
        dx = scale;
        dz = zero;
    } else {
        dx = (sequence->nextPosition.x - sequence->previousPosition.x) / length;
        dz = (sequence->nextPosition.z - sequence->previousPosition.z) / length;
    }
    cursor = &billboard.rows[0].x;
    *cursor++ = dz * scale;
    *cursor++ = zero;
    *cursor++ = (zero - dx) * scale;
    *cursor++ = zero;
    *cursor++ = zero;
    *cursor++ = scale;
    *cursor++ = zero;
    *cursor++ = zero;
    *cursor++ = dx * scale;
    *cursor++ = zero;
    *cursor++ = dz * scale;
    *cursor++ = zero;
    *cursor++ = zero;
    *cursor++ = zero;
    *cursor++ = zero;
    *cursor = scale;
    Matrix4x4_Push(nullptr);
    Matrix4x4_preTranslate(sequence->nextPosition.x, sequence->nextPosition.y, sequence->nextPosition.z);
    Matrix4x4_Multiply(&billboard);
    if (((int8_t)(sequence->frameDelay--)) == 0) {
        sequence->frameDelay = 1;
        if (((int8_t)(sequence->wingFrame++)) >= 14)
            sequence->wingFrame = 0;
        if (((int8_t)(sequence->wingFrame)) == 8) {
            if (((int8_t)(sequence->flapCooldown--)) == 0) {
                sequence->flapCooldown = ((uint8_t)((RandomInt() & 0x0f) + 1));
                sequence->flapVariant ^= 1;
            }
        }
    }
    if (MT5_TestSecondaryClipSphere(&origin, 5.0f)) {
        Mt5Object **nodes = g_gullFrameNodes;
        MT5_DrawOrdinaryOpaque(sequence->flapVariant ? (nodes + ((int8_t)(sequence->wingFrame)))[2 * kGullFrameNodeCount] : nodes[2 * kGullFrameNodeCount + 16]);
    }
    Matrix4x4_Pop(1);
    sequence->previousPosition = sequence->nextPosition;
}

void GULL_SequenceCallback(GullSequencePayload *sequence) {
    GullSplinePayload *spline = &(*sequence->spline);
#if SHENMUE_IS_S1
    sequence->time += 0.1f;
    if (sequence->time > spline->duration) {
        sequence->time = sequence->time - spline->duration;
        sequence->time = sequence->time + spline->keyTimes[2];
    }
#else
    sequence->time += kGullTimeStep;
    if (sequence->time > spline->duration)
        sequence->time = sequence->time - spline->duration + spline->keyTimes[2];
#endif
    HermiteSpline_GetInterpolated3D(&(*spline), sequence->time, &sequence->nextPosition);
    GULL_UpdateInternal(sequence);
}

void GULL_TaskCallback(TaskData *taskData) {
    int32_t count;
    GullSequencePayload *sequence;
    if (!g_bShouldDraw)
        return;
    if (!(MAPCTRL_GetRuntimeFlags() & 1U))
        return;
    count = CurrentGULL;
    sequence = ActiveGULLData;
    for (; count != 0; --count) {
        sequence->callback(sequence);
        ++sequence;
    }
}

GullSplinePayload *GULL_Create(
    const Vector3 *position, int32_t keyCount, GullSplinePayload *existingSpline, const float *xValues, const float *yValues, const float *zValues) {
    GullSplinePayload *spline;
    GullSequencePayload *sequence;
    int32_t axis;
    uint8_t *state;
    float *destination;
    const float *source;
    if (!ActiveGULLData) {
    }
    if ((int8_t)CurrentGULL >= (int8_t)CurrentMaxGULLs)
        return nullptr;
    if (!existingSpline) {
        if ((int8_t)curr_GULL_index >= (int8_t)GULL_max)
            return nullptr;
        existingSpline = &g_gullSplines[(int8_t)curr_GULL_index];
        ++curr_GULL_index;
        spline = existingSpline;
        spline->keyValues[0] = ((float *)(xValues));
        spline->keyValues[1] = ((float *)(yValues));
        spline->keyValues[2] = ((float *)(zValues));
        spline->keyCount[0] = keyCount;
        if (!(spline->keyTimes = ((float *)(HLib_AllocHeapMemBlock(keyCount * sizeof(float), kGullPayloadToken))))) {
        }
        for (axis = 0; axis < 3; ++axis) {
            spline->endpointSlopes[axis] = nullptr;
            if (!(spline->keySlopes[axis] = ((float *)(HLib_AllocHeapMemBlock(keyCount * 2 * sizeof(float), kGullPayloadToken))))) {
            }
        }
        SPLI_Alloc(spline);
        existingSpline->duration = spline->keyTimes[keyCount - 3];
    } else {
        spline = existingSpline;
    }
    sequence = &(ActiveGULLData[(int8_t)CurrentGULL]);
    state = &sequence->wingFrame;
    sequence->spline = existingSpline;
    ++CurrentGULL;
    sequence->callback = GULL_SequenceCallback;
    *state++ = 0;
    *state++ = 3;
    *state++ = 8;
    *state = 1;
    destination = &sequence->basePosition.x;
    source = &position->x;
    *destination++ = *source++;
    *destination++ = *source++;
    *destination = *source;
    sequence->time = RandomFloat() * (existingSpline->duration + -kGullTimeStep);
    HermiteSpline_GetInterpolated3D(spline, sequence->time, &sequence->previousPosition);
    sequence->time += kGullTimeStep;
    HermiteSpline_GetInterpolated3D(spline, sequence->time, &sequence->nextPosition);
    return existingSpline;
}

uint32_t GULL_Enqueue(int32_t maxGulls, int32_t maxSplines) {
    const char *sceneRoot;
    int32_t model;
    int32_t frame;
    Mt5Object **frames;
    PackModel **types;
    void **instances;
    if (ActiveGULLData || g_gullSplines)
        return 0;

    CurrentGULL = 0;
    curr_GULL_index = 0;
    CurrentMaxGULLs = ((uint8_t)(maxGulls));
    GULL_max = ((uint8_t)(maxSplines));
    if (!(ActiveGULLData = ((GullSequencePayload *)(HLib_AllocHeapMemBlock(maxGulls * sizeof(GullSequencePayload), ((int32_t)(SHEN_NAME4('G', 'U', 'L', 'P')))))))) {
    }
    if (!(g_gullSplines = ((GullSplinePayload *)(HLib_AllocHeapMemBlock(maxSplines * sizeof(GullSplinePayload), ((int32_t)(SHEN_NAME4('G', 'U', 'L', 'S')))))))) {
    }

    sceneRoot = "scene/03/MFSY";
    if (g_actNumber == 2)
        sceneRoot = "scene/02/MFSY";
    types = g_birdTypes;
    instances = g_birdTypeHmdls;
    *types = PAKF_ReadStandalone(((PakChunkHeader *)(ReadFile(sceneRoot, "Z5E201P.MT5", ((int32_t)(SHEN_NAME4('G', 'U', 'L', 'E')))))));
    instances[0] = PAKF_CloneModel(*types);
    types[1] = PAKF_ReadStandalone(((PakChunkHeader *)(ReadFile(sceneRoot, "Z6E201P.MT5", ((int32_t)(SHEN_NAME4('G', 'U', 'L', 'M')))))));
    instances[1] = PAKF_CloneModel(types[1]);
    types[2] = PAKF_ReadStandalone(((PakChunkHeader *)(ReadFile(sceneRoot, "Z7E201P.MT5", ((int32_t)(SHEN_NAME4('G', 'U', 'L', 'H')))))));
    instances[2] = PAKF_CloneModel(types[2]);
    for (model = 0; model < kGullModelCount; ++model) {
        frames = &g_gullFrameNodes[(uint8_t)(model * kGullFrameNodeCount)];
        frames[0] = ((Mt5Object *)(instances[model]))->child;
        for (frame = 1; frame < kGullFrameNodeCount; ++frame)
            frames[frame] = frames[frame - 1]->sibling;
    }

    g_pGULLTaskPtr = HLib_EnqueueTaskWithoutParameter(GULL_TaskCallback, 12, 0);
    return 0xffffffffU;
}

void GULL_Destroy() {
    int32_t index;
    GullSplinePayload *spline;
    if (!g_pGULLTaskPtr)
        return;
    HLib_DestroyTask(g_pGULLTaskPtr);
    g_pGULLTaskPtr = nullptr;
    spline = g_gullSplines;
    for (index = 0; index < curr_GULL_index; ++index) {
        int32_t axis;
        GullSplinePayload *current;
        current = spline;
        spline = current + 1;
        HLib_FreeTaskDataDefault(((TaskData *)(current->keyTimes)));
        for (axis = 0; axis < 3; ++axis)
            HLib_FreeTaskDataDefault(((TaskData *)(current->keySlopes[axis])));
    }
    HLib_FreeTaskDataDefault(((TaskData *)(ActiveGULLData)));
    HLib_FreeTaskDataDefault(((TaskData *)(g_gullSplines)));
    ActiveGULLData = nullptr;
    g_gullSplines = nullptr;
    CurrentGULL = 0;
    curr_GULL_index = 0;
    CurrentMaxGULLs = 0;
    GULL_max = 0;
    {
        PackModel **model = g_birdTypes;
        void **instance = g_birdTypeHmdls;
        PAKF_ReleaseCharacterModel(*model++);
        PAKF_ReleaseCharacterModel(*model++);
        PAKF_ReleaseCharacterModel(*model);
        PAKF_ReleaseModelInstance(*instance++);
        PAKF_ReleaseModelInstance(*instance++);
        PAKF_ReleaseModelInstance(*instance);
    }
}

void GULL_ClearMapState() {
    g_pGULLTaskPtr = nullptr;
    g_gullSplines = nullptr;
    ActiveGULLData = nullptr;
    curr_GULL_index = 0;
    CurrentGULL = 0;
    GULL_max = 0;
    CurrentMaxGULLs = 0;
}
#endif
