#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_FILM_HPP)
#define SHENMUE_S1_TASK_FILM_HPP
#include "shenmue_dc.h"
#include "s1/hlib_dc.h"

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

struct Colour4b {
    uint8_t red;
    uint8_t green;
    uint8_t blue;
    uint8_t alpha;
};

struct ColourBlendPair {
    Colour4b colourA;
    Colour4b colourB;
    uint32_t interpolationFrames;
};

struct FilmColourInterpolation {
    int32_t current[4];
    int32_t target[4];
    int32_t delta[4];
    int32_t remainingFrames;
    uint32_t packedColour;
};




#if SHENMUE_IS_DEMO
#define TASK_SCFT ((shen_name)(SHEN_NAME4('S', 'C', 'F', 'T')))
struct TrialFilmExtent {
    int32_t extentIncreasing;
    float extent;
    float extentStep;
};

struct TrialFilmTaskData {
    shen_name token;
    FilmColourInterpolation interpolation;
    struct TrialFilmExtent transition;
};


#endif

enum SHEN_ENUM_CLASS ConstructColourMode SHEN_ENUM_BASE(uint32_t) { ApplyImmediately = 0, UseTemporaryClearColour = 1, CopyTemporaryClearColour = 2 };

#if SHENMUE_IS_DC && SHENMUE_IS_S1
extern int32_t g_shouldUseTemporaryClearColour;
#else
extern bool g_shouldUseTemporaryClearColour;
#endif
extern Colour4b g_temporaryClearColour;
extern uint32_t g_currentFilmColour;

Task *FILM_Init(uint16_t nextFunctionIndex);
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
int32_t FILM_IsColourFadeActive(Task *task);
void FILM_SetExtent(Task *task, uint32_t flags, int32_t frames);
#endif
#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
void RegisterFadeForTask(Task *task, const ColourBlendPair *parameters);
float FILM_GetExtent(Task *task);
#endif
#if SHENMUE_IS_DC && SHENMUE_IS_S1
struct FilmTaskData {
    shen_name token;
    FilmColourInterpolation interpolation;
};


#define TASK_SCFT ((shen_name)(SHEN_NAME4('S', 'C', 'F', 'T')))
void SetFilmFade(Task *task, int32_t mode, uint32_t frames);
int32_t FILM_IsUncovered(Task *task);
float FILM_GetExtent(Task *task);
#endif
void FILM_Callback(TaskData *taskData);
bool FILM_Callback_0(void *interpolationData);

uint32_t ConstructColour(int32_t red, int32_t green, int32_t blue, int32_t alpha);
void ConstructColours(Task *task, const ColourBlendPair *parameters, ConstructColourMode mode);
int32_t ctrlSetCurrentFilmFade();
void ApplyFadeToPacket(void *strip, float maxExtent);

bool FILM_HasTemporaryClearColour();
Colour4b FILM_GetTemporaryClearColour();

#endif
