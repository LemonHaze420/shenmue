#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_EFFE_AIR_DC_HPP)
#define SHENMUE_S1_TASK_EFFE_AIR_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/effe_tables_dc.h"
#include "s1/task/wexe_dc.h"

struct WeatherDirectionInterpolation {
    Vector3 current;
    Vector3 target;
    Vector3 step;
    int32_t currentStep;
    int32_t maxStepCount;
};

struct WeatherColourInterpolation {
    Vector4 current;
    Vector4 target;
    Vector4 step;
    int32_t currentStep;
    int32_t maxStepCount;
};

enum WeatherSkyMode SHEN_ENUM_BASE(int32_t) { ClearMorning, ClearDay, ClearSunset, ClearNight, RainOrSnow, Overcast };

struct WeatherAirData {
    uint32_t lightIndex;
    const WeatherTableDescriptor *tables;
    int32_t tableCount;
    uint32_t instructionFlags;
    int32_t month;
    int32_t day;
    int32_t hour;
    int32_t minute;
    int32_t second;
    int32_t seconds;
    float cloud;
    float rain;
    float snow;
    float forecast;
    int32_t overcast;
    int32_t rainOrSnow;
    WeatherSkyMode skyMode;
#if SHENMUE_IS_DEMO
    WeatherDirectionInterpolation *direction;
    WeatherColourInterpolation *colour;
    WeatherDataEntry *ambient;
    WeatherDataEntry *intensity;
#endif
    WeatherColourInterpolation *particleColours[3];
    WeatherDataEntry *fogNear;
    WeatherDataEntry *fogFar;
    WeatherColourInterpolation *fogColour;
    WeatherColourInterpolation *cloudColours[2];
};






#if SHENMUE_IS_DEMO

#endif


#define WEATHER_WAIR ((shen_name)(SHEN_NAME4('W', 'A', 'I', 'R')))
#define WEATHER_LINV ((shen_name)(SHEN_NAME4('L', 'I', 'N', 'V')))
#define WEATHER_LRGB ((shen_name)(SHEN_NAME4('L', 'R', 'G', 'B')))
extern const int32_t kWeatherAccumulatedMonthDays[12];
extern const char kWeatherSkyNames[6][9];

#if SHENMUE_IS_S1
WeatherColourInterpolation *Weather_AllocateColourInterpolation();
#endif
WeatherAirData *Weather_AllocateAir(uint32_t lightIndex, const WeatherTableDescriptor *tables, int32_t count);
void Weather_FreeAir(WeatherAirData *air);
#if SHENMUE_IS_S1
void Weather_SetAirDateTime(WeatherAirData *air, int32_t month, int32_t day, int32_t hour, int32_t minute, int32_t second);
#endif
#if SHENMUE_IS_DEMO
void Weather_PublishAir(WeatherAirData *air);
#endif
void Weather_ApplyLightingAndFog(WeatherAirData *air);
void Weather_LoadSky(WeatherAirData *air);
void Weather_UpdateSky(WeatherAirData *air, int32_t frames);
void EFFE_InitializeAir();
void EFFE_UpdateWeatherAir();

#endif

#endif
