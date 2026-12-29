#include "shenmue_dc.h"
#include "s1/task/effe_owner_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#if SHENMUE_IS_DEMO
#include "s1/task/trial_weather_data_dc.h"
#endif

#if SHENMUE_IS_S1 && !defined(SHENMUE_S1_SHC)
WeatherDateSchedule *g_weatherDateSchedule = nullptr;
#endif

#if SHENMUE_IS_S1
WeatherDateSchedule *Weather_CreateDateSchedule(int32_t baseYear) {
    WeatherScheduleCursor *cursor;
    WeatherDateSchedule *const schedule = ((WeatherDateSchedule *)(HLib_AllocHeapMemBlock(sizeof(WeatherDateSchedule), SHEN_NAME_VALUE(WEATHER_WDAT))));
    schedule->baseYear = baseYear;
    schedule->year = 0;
    schedule->day = 1;
    schedule->month = 1;
    cursor = ((WeatherScheduleCursor *)(HLib_AllocHeapMemBlock(sizeof(WeatherScheduleCursor), SHEN_NAME_VALUE(WEATHER_WIT1))));
    cursor->records = cursor->current = ((const uint32_t *)(g_cloudNode));
    cursor->count = ((uint32_t)(g_cloudCount));
    cursor->intensity = 0.0f;
    cursor->fraction = 0.0f;
    schedule->cloud = cursor;
    cursor = ((WeatherScheduleCursor *)(HLib_AllocHeapMemBlock(sizeof(WeatherScheduleCursor), SHEN_NAME_VALUE(WEATHER_WIT2))));
    cursor->records = cursor->current = ((const uint32_t *)(g_rainNode));
    cursor->count = ((uint32_t)(g_rainCount));
    cursor->intensity = 0.0f;
    cursor->fraction = 0.0f;
    schedule->rain = cursor;
    cursor = ((WeatherScheduleCursor *)(HLib_AllocHeapMemBlock(sizeof(WeatherScheduleCursor), SHEN_NAME_VALUE(WEATHER_WIT3))));
    cursor->records = cursor->current = ((const uint32_t *)(g_snowNode));
    cursor->count = ((uint32_t)(g_snowCount));
    cursor->intensity = 0.0f;
    cursor->fraction = 0.0f;
    schedule->snow = cursor;
    cursor = ((WeatherScheduleCursor *)(HLib_AllocHeapMemBlock(sizeof(WeatherScheduleCursor), SHEN_NAME_VALUE(WEATHER_WIT4))));
    cursor->records = cursor->current = kWeatherFcasInterpolation;
    cursor->count = 2;
    cursor->intensity = 0.0f;
    cursor->fraction = 0.0f;
    schedule->forecast = cursor;
    schedule->wind = kWeatherWindYears;
    schedule->windYears = 3;
    schedule->retained28 = 0;
    schedule->retained2c = 0.0f;
    schedule->forecastRecords = ((const uint32_t *)(g_forecastNode));
    schedule->forecastRecordCount = ((uint32_t)(g_forecastCount));
    return schedule;
}
#else
WeatherDateSchedule *Weather_CreateDateSchedule(int32_t baseYear) {
    uint32_t index;
    WeatherDateSchedule *const schedule = ((WeatherDateSchedule *)(HLib_AllocHeapMemBlock(sizeof(WeatherDateSchedule), SHEN_NAME_VALUE(WEATHER_WDAT))));
    WeatherScheduleCursor **cursors[4];
    const uint32_t *records[4];
    uint32_t counts[4];
    shen_name tokens[4];
    schedule->baseYear = baseYear;
    schedule->year = 0;
    schedule->day = 1;
    schedule->month = 1;
    cursors[0] = &schedule->cloud;
    cursors[1] = &schedule->rain;
    cursors[2] = &schedule->snow;
    cursors[3] = &schedule->forecast;
    records[0] = kTrialWeatherCloud;
    records[1] = kTrialWeatherRain;
    records[2] = kTrialWeatherSnow;
    records[3] = kTrialWeatherForecast;
    counts[0] = 279;
    counts[1] = 158;
    counts[2] = 60;
    counts[3] = 2;
    tokens[0] = WEATHER_WIT1;
    tokens[1] = WEATHER_WIT2;
    tokens[2] = WEATHER_WIT3;
    tokens[3] = WEATHER_WIT4;

    for (index = 0; index < 4; ++index) {
        WeatherScheduleCursor *const cursor =
            ((WeatherScheduleCursor *)(HLib_AllocHeapMemBlock(sizeof(WeatherScheduleCursor), SHEN_NAME_VALUE(tokens[index]))));
        cursor->current = records[index];
        cursor->records = records[index];
        cursor->count = counts[index];
        cursor->intensity = 0.0f;
        cursor->fraction = 0.0f;
        *cursors[index] = cursor;
    }
    schedule->wind = kWeatherWindYears;
    schedule->windYears = 3;
    schedule->retained28 = 0;
    schedule->retained2c = 0.0f;
    return schedule;
}
#endif

#endif

#if (SHENMUE_IS_DEMO)
const uint32_t kTrialWeatherCloud[279] = {0x00010800U, 0x000b101eU, 0xff0b1040U, 0xff0b15c0U, 0x000b15deU, 0x000b5ac0U, 0x3f0b5b00U,
    0xbf0b5b40U, 0xff0b5b80U, 0x3f0b5c5eU, 0x1f0b5c9eU, 0x000b5cc0U, 0x000b62c0U, 0xff0b6300U, 0x000b639eU, 0x000b7000U, 0x1f0b721eU, 0x3f0b7380U, 0xff0b7400U,
    0xff0b7800U, 0x2f0b7a00U, 0x2f0b7b80U, 0x000b7bc0U, 0x5f0be800U, 0xbf0be880U, 0xff0be9c0U, 0xff0beadeU, 0xdf0beb40U, 0xff0bec1eU, 0xff0bed80U, 0x7f0beddeU,
    0x5f0bf05eU, 0x000bf09eU, 0x000bf240U, 0x5f0bf280U, 0x3f0bf35eU, 0x000bf39eU, 0x000bf41eU, 0x5f0bf45eU, 0x3f0bf580U, 0x000bf59eU, 0x000c105eU, 0x5f0c109eU,
    0xbf0c11deU, 0xff0c151eU, 0x9f0c1980U, 0x9f0c1b00U, 0x5f0c1b5eU, 0x3f0c1bdeU, 0x000c1c40U, 0x000c24deU, 0x5f0c255eU, 0x000c281eU, 0x000c291eU, 0x5f0c2980U,
    0x7f0c2a1eU, 0x9f0c2ac0U, 0x9f0c3100U, 0x5f0c321eU, 0x5f0c32deU, 0x3f0c3300U, 0x000c3340U, 0x000c3a00U, 0x3f0c3a1eU, 0x5f0c3a80U, 0x5f0c3b00U, 0x3f0c3b40U,
    0x000c3b80U, 0x000c3d5eU, 0x5f0c3d9eU, 0x5f0c4080U, 0x5f0c4180U, 0x300c41deU, 0x000c4200U, 0x000c52deU, 0x3f0c5300U, 0x5f0c5340U, 0x000c5380U, 0x000c5b00U,
    0x3f0c5b40U, 0x5f0c5b80U, 0x5f0c5c5eU, 0x9f0c5c9eU, 0x9f0c5d40U, 0xff0c6080U, 0xff0c6200U, 0x9f0c629eU, 0x5f0c6300U, 0x000c635eU, 0x5f0c639eU, 0x9f0c641eU,
    0x5f0c655eU, 0x5f0c6980U, 0x000c69c0U, 0x000c7d1eU, 0x5f0c7d5eU, 0x3f0c7dc0U, 0x5f0c7800U, 0x000c7840U, 0x000c82deU, 0x3f0c831eU, 0x5f0c8380U, 0x9f0c849eU,
    0x5f0c851eU, 0x000c8580U, 0x000c9a00U, 0x3f0c9a1eU, 0x5f0c9a80U, 0x9f0c9b40U, 0x7f0c9cc0U, 0x5f0c9d00U, 0x000c9d40U, 0x000ca380U, 0x3f0ca3c0U, 0x3f0ca3deU,
    0x000ca440U, 0x000cab00U, 0x5f0cab40U, 0x000cab9eU, 0x000cb540U, 0x3f0cb55eU, 0x5f0cb5c0U, 0x9f0cb800U, 0xbf0cc000U, 0xbf0cc15eU, 0x9f0cca80U, 0x000ccbdeU,
    0x000cfa40U, 0x5f0cfa80U, 0x5f0cfc00U, 0x000cfc80U, 0x00111300U, 0x5f111340U, 0x3f111380U, 0x0011139eU, 0x001114deU, 0x3f111500U, 0x5f111580U, 0x9f11181eU,
    0x9f1118deU, 0x7f111980U, 0x7f111adeU, 0xbf111c1eU, 0xff111cc0U, 0xbf111ddeU, 0x7f11201eU, 0x7f112100U, 0xff112180U, 0x7f112200U, 0x5f11225eU, 0x3f11229eU,
    0x001122c0U, 0x001124c0U, 0x3f112500U, 0x0011251eU, 0x0011309eU, 0x3f1130deU, 0x3f113100U, 0x0011311eU, 0x001134deU, 0x3f11351eU, 0x5f11355eU, 0x3f113240U,
    0x001135c0U, 0x00113ddeU, 0x3f114000U, 0x7f11405eU, 0x7f11409eU, 0x3f1140deU, 0x0011411eU, 0x0011549eU, 0x3f1154c0U, 0x3f11551eU, 0x00115540U, 0x00116040U,
    0x5f116080U, 0x3f1160c0U, 0x001160deU, 0x00116280U, 0x3f11629eU, 0x5f1162c0U, 0x3f116300U, 0x00116340U, 0x00116b9eU, 0x3f116bdeU, 0x5f116d00U, 0x5f117100U,
    0x7f117140U, 0xff117280U, 0xff117b9eU, 0x3f117d40U, 0x00117d9eU, 0x0011855eU, 0x3f118580U, 0x5f1185deU, 0x3f118840U, 0x0011885eU, 0x0011901eU, 0x3f119040U,
    0x9f119140U, 0x5f1191c0U, 0x3f11921eU, 0x5f11925eU, 0xff11931eU, 0xff119adeU, 0x5f119b80U, 0x3f119bc0U, 0x00119bdeU, 0x00119d1eU, 0x5f119dc0U, 0x0011a000U,
    0x0011a49eU, 0x3f11a4c0U, 0x5f11a500U, 0x5f11a95eU, 0x7f11aa00U, 0x5f11aa9eU, 0x0011ab00U, 0x0011b980U, 0x5f11b9c0U, 0x0011ba00U, 0x0011bb00U, 0x3f11bb1eU,
    0x5f11bb5eU, 0x0011bbc0U, 0x0011bcdeU, 0x5f11bd40U, 0x0011bd80U, 0x0011c980U, 0x7f11c9c0U, 0x0011ca1eU, 0x0011ca80U, 0x5f11cac0U, 0x7f11cb1eU, 0x5f11cc40U,
    0x0011cc9eU, 0x0011d41eU, 0x7f11d49eU, 0x0011d500U, 0x0011d540U, 0x3f11d55eU, 0x3f11d580U, 0x0011d59eU, 0x0011d5c0U, 0x3f11d5deU, 0x5f11d81eU, 0x3f11d880U,
    0x0011d89eU, 0x0011d900U, 0x5f11d940U, 0x9f11d980U, 0x9f11da1eU, 0x3f11da80U, 0x0011da9eU, 0x0011db40U, 0x3f11db80U, 0x5f11db9eU, 0x9f11dc00U, 0x9f11dd40U,
    0x7f11e000U, 0xff11e0deU, 0xff11e1c0U, 0xbf11e25eU, 0xff11e380U, 0xdf11e41eU, 0x5f11e480U, 0x3f11e4deU, 0x0011e51eU, 0x0011f85eU, 0x5f11f89eU, 0x0011f900U,
    0x0011fa80U, 0x3f11fa9eU, 0x0011fac0U, 0x0011fb80U, 0x3f11fb9eU, 0x5f11fbc0U, 0x0011fbdeU, 0x00fcfdfbU};
#endif

#if (SHENMUE_IS_DEMO)
const uint32_t kTrialWeatherRain[158] = {0x00010800U, 0x000b181eU, 0xff0b1840U, 0xff0b1dc0U, 0x000b1ddeU, 0x000beb1eU, 0x5f0beb40U, 0x7f0beb80U,
    0x7f0bebdeU, 0x000bec00U, 0x000bed00U, 0x000c12c0U, 0x3f0c12deU, 0x3f0c135eU, 0x5f0c141eU, 0x9f0c151eU, 0x9f0c18deU, 0x3f0c1940U, 0x000c1980U, 0x000c2ac0U,
    0x3f0c2b00U, 0x5f0c2b5eU, 0x3f0c2bdeU, 0x000c2c00U, 0x000c4080U, 0x3f0c409eU, 0x000c40c0U, 0x000c5d40U, 0x3f0c5d5eU, 0x3f0c5d80U, 0x000c5d9eU, 0x000c609eU,
    0x5f0c60c0U, 0x000c6100U, 0x000c681eU, 0x5f0c685eU, 0x000c6880U, 0x000c849eU, 0x5f0c84c0U, 0x000c8500U, 0x000cb940U, 0x5f0cb99eU, 0x7f0cba1eU, 0x7f0cbb80U,
    0x9f0cbc5eU, 0xdf0cbd5eU, 0x000cbdc0U, 0x000cc15eU, 0x5f0cc19eU, 0x7f0cc200U, 0x3f0cc29eU, 0x000cc2c0U, 0x000cc400U, 0x3f0cc41eU, 0x5f0cc45eU, 0x3f0cc500U,
    0x5f0cc580U, 0x000cc59eU, 0x000cc9c0U, 0x5f0cc9deU, 0x000cca1eU, 0x00111880U, 0x5f111900U, 0x7f111940U, 0x7f111a00U, 0x5f111a1eU, 0x3f111a5eU, 0x00111a80U,
    0x00111d80U, 0x3f111d9eU, 0x0011201eU, 0x001120deU, 0x3f11211eU, 0x7f112140U, 0x9f112180U, 0x7f112200U, 0x5f112280U, 0x001122c0U, 0x001154c0U, 0x5f115500U,
    0x00115540U, 0x00116cdeU, 0x5f116d1eU, 0x00116d40U, 0x00116d80U, 0x5f116d9eU, 0x00116dc0U, 0x0011701eU, 0x5f117040U, 0x00117080U, 0x001171deU, 0x3f117200U,
    0x5f11725eU, 0xbf117280U, 0x5f117300U, 0x3f11731eU, 0x7f117340U, 0x9f1173deU, 0x3f117440U, 0x7f1174c0U, 0xbf1178c0U, 0xff117900U, 0x7f1179deU, 0x5f117a1eU,
    0x5f117b5eU, 0x9f117b9eU, 0x7f117c5eU, 0x3f117d40U, 0x00117d5eU, 0x001192c0U, 0x5f1192deU, 0x9f119380U, 0x7f11941eU, 0x5f1194c0U, 0x3f1194deU, 0x5f119500U,
    0xdf119540U, 0xff11955eU, 0x5f11959eU, 0x5f11995eU, 0xdf11999eU, 0xff1199deU, 0xff119adeU, 0x5f119b5eU, 0x3f119bc0U, 0x00119bdeU, 0x00119d40U, 0x7f119d5eU,
    0x5f119d9eU, 0x00119ddeU, 0x0011a49eU, 0x3f11a4c0U, 0x5f11a51eU, 0x3f11a5c0U, 0x0011a5deU, 0x0011a91eU, 0x3f11a940U, 0x5f11a9c0U, 0x3f11aa80U, 0x0011aac0U,
    0x0011cb00U, 0x5f11cb1eU, 0x9f11cbc0U, 0x5f11cc1eU, 0x3f11cc5eU, 0x0011cc9eU, 0x0011dcc0U, 0x5f11dd00U, 0x0011dd40U, 0x0011e180U, 0x3f11e1c0U, 0x5f11e200U,
    0x3f11e240U, 0x0011e280U, 0x0011fb80U, 0x7f11fb9eU, 0x0011fbc0U, 0x00fcfdddU};
#endif

#if (SHENMUE_IS_DEMO)
const uint32_t kTrialWeatherSnow[60] = {0x00010800U, 0x000b201eU, 0xff0b2040U, 0xff0b25c0U, 0x000b25deU, 0x000b281eU, 0x6f0b2840U, 0x6f0b2dc0U,
    0x000b2ddeU, 0x000b5b80U, 0x3f0b5b9eU, 0x3f0b5c9eU, 0x000b5cdeU, 0x000b6800U, 0x3f0b6980U, 0x3f0b6b9eU, 0x000b6bc0U, 0x000be8c0U, 0x7f0be95eU, 0xbf0bea1eU,
    0x5f0beadeU, 0x000beb40U, 0x000c2bdeU, 0x3f0c2c00U, 0x5f0c2cc0U, 0x7f0c2d5eU, 0x9f0c2d9eU, 0xbf0c301eU, 0xbf0c3100U, 0x7f0c319eU, 0x5f0c3200U, 0x000c3240U,
    0x000c5d80U, 0x3f0c5d9eU, 0x5f0c601eU, 0x3f0c6080U, 0x000c609eU, 0x000c641eU, 0x5f0c6480U, 0xbf0c64c0U, 0x5f0c6500U, 0x000c6540U, 0x0011dd1eU, 0x3f11dd5eU,
    0x5f11dd9eU, 0x9f11dddeU, 0x7f11e05eU, 0x5f11e0c0U, 0x3f11e180U, 0x0011e19eU, 0x0011e280U, 0x3f11e29eU, 0x5f11e300U, 0x7f11e31eU, 0xdf11e35eU, 0xff11e380U,
    0x7f11e3deU, 0x5f11e41eU, 0x0011e480U, 0x00fcfde7U};
#endif

#if (SHENMUE_IS_DEMO)
const uint32_t kTrialWeatherForecast[2] = {0x00010800U, 0x00fcfdfbU};
#endif

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
#include "s1/task/weather_wind_dc.inc"
#endif
#if (SHENMUE_IS_PC || (SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)))
const WeatherWindYear kWeatherWindYears[3] = {{kWeatherWindMonths, 12}, {kWeatherWindMonths, 12}, {kWeatherWindMonths, 12}};
#endif

#if (SHENMUE_IS_PC || (SHENMUE_IS_DC && SHENMUE_IS_S1))
const uint32_t kWeatherFcasInterpolation[2] = {0x00010800U, 0x00fcfdfbU};
#endif
