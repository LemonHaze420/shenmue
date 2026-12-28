#include "s2/frame_dc.hpp"

#if SHENMUE_IS_DC && SHENMUE_IS_S2 && defined(SHENMUE_TARGET_S2_DC_EU)

#include "s2/hlib.hpp"

extern "C" {
std::int32_t syCfgInit(void *buffer);
std::int32_t syCfgExit();
std::int32_t syCfgGetLanguage(std::int32_t *language);
}

namespace shenmue {
namespace s2 {

std::int32_t g_systemLanguage;

void InitializeSystemLanguage() {
    void *const configuration = HLib::AllocateTaskData(0x4000, SHEN_NAME4('B', 'R', 'O', 'M'));
    syCfgInit(configuration);
    syCfgGetLanguage(&g_systemLanguage);
    syCfgExit();
    HLib::FreeTaskData(configuration);
}

std::int32_t GetGameLanguage() {
    std::int32_t language = 0;
    switch (g_systemLanguage) {
    case 2:
        language = 1;
        break;
    case 3:
        language = 2;
        break;
    case 4:
        language = 3;
        break;
    }
    return language;
}

std::int32_t GetRenderCallbackState() {
    return g_renderCallbackState;
}

} // namespace s2
} // namespace shenmue

#endif
