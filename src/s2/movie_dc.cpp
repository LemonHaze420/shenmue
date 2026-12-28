#include "s2/system_modules_dc.hpp"

#if SHENMUE_IS_DC && SHENMUE_IS_S2 && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)

#include "platform/dc/ninja.hpp"
#include "platform/dc/sdk.hpp"
#include "s2/file_loader_dc.hpp"
#include "s2/player_stats_dc.hpp"
#include "s2/scene_data.hpp"
#include "s2/sound_dc.hpp"
#include <cstring>

namespace shenmue {
namespace s2 {

std::int32_t GetVideoMode();
void ChangeToMovieTask(std::int32_t movie);
static void BootMovieMonitor(const char *directory, const char *filename, std::uintptr_t address, std::uint32_t movie);
static void ResetMovieInterrupts();

extern "C" void ConfigureCpuCache(std::uint32_t control) asm("_shenmue_dc_configure_cpu_cache");
#if !SHENMUE_S2_GCC295
extern "C" void njSetBorderColor(std::uint32_t colour);
#endif

std::uint32_t g_movieBootStatus __attribute__((section(".data.dc_movie_boot_status"))) = 0;

#if SHENMUE_DC_HOST
extern "C" __attribute__((noreturn)) void s2_host_reject_sh4_module(const char *);

void EV_ChangeToMovieTask(std::int32_t movie) {
    ChangeToMovieTask(movie);
}

void ChangeToMovieTask(std::int32_t) {
    s2_host_reject_sh4_module("Movie monitor");
}
#else
static const char movieDirectory[] = "/scene/04/movie";
static const char movieProgram[] = "movie.bin";
static const char movieMonitor[] = "MON.BIN";

void EV_ChangeToMovieTask(std::int32_t movie) {
    ChangeToMovieTask(movie);
}

void ChangeToMovieTask(std::int32_t movie) {
    *reinterpret_cast<std::uint32_t **>(0x8c0201f8) = &g_nativePlayerStats.gameConfigurationFlags;
    HLib::FreeUnusedHeapMem();
    ClearSTCH();
    BootMovieMonitor(&movieDirectory[0], &movieProgram[0], 0x8ca00000U, movie);
}

static void BootMovieMonitor(const char *directory, const char *filename, std::uintptr_t address, std::uint32_t movie) {
#if SHENMUE_DC_HOST
    s2_host_reject_sh4_module("Movie monitor");
#else
#if defined(SHENMUE_TARGET_S2_DC_EU)
    const std::uint32_t soundMode = GetSystemAudioOutputMode() != 0;
    std::uint32_t videoMode;
    switch (GetVideoMode()) {
    case 'V':
        videoMode = 1;
        break;
    case 'P':
        videoMode = 2;
        break;
    case 'X':
        videoMode = 3;
        break;
    default:
        videoMode = 0;
        break;
    }
#else
    const std::uint32_t soundMode = GetSystemAudioOutputMode();
#endif
    std::uintptr_t monitor;
    std::uint32_t size = shenOpenFile(directory, filename);
    HLib::AllocateHeapSpace(reinterpret_cast<void *>(address), size, SHEN_NAME4('M', 'O', 'V', 'I'));
    shenLoadFile(&directory[0], &filename[0], reinterpret_cast<void *>(address | 0x80000000U), size);
    size = shenOpenFile(&movieDirectory[0], &movieMonitor[0]);
    monitor = reinterpret_cast<std::uintptr_t>(HLib::AllocateTaskData(size, SHEN_NAME4('M', 'O', 'V', 'I')));
    shenLoadFile(&movieDirectory[0], &movieMonitor[0], reinterpret_cast<void *>(monitor | 0x80000000U), size);
    dc::sdk::njSetBackColor(0, 0, 0);
#if SHENMUE_S2_GCC295
    dc::sdk::SetBorderColour(0);
#else
    njSetBorderColor(0);
#endif
    *reinterpret_cast<volatile std::uint32_t *>(0xa05f80e8) |= 8;
#if SHENMUE_S2_GCC295
    SetArcadeInterruptMask(0xf0);
#else
    std::uint32_t status;
    asm volatile("stc sr,%0" : "=r"(status));
    status |= 0xf0U;
    asm volatile("ldc %0,sr" : : "r"(status) : "memory");
#endif
    ResetMovieInterrupts();
    std::memcpy(reinterpret_cast<void *>(0x8c010000), reinterpret_cast<void *>(monitor | 0x80000000U), size);
    std::uint32_t *entry = reinterpret_cast<std::uint32_t *>(0xac020000);
    std::uint32_t words[5];
    words[0] = 0x400bd002U;
    words[1] = 0x00090009U;
    words[2] = 0x00090009U;
    words[4] = 0;
    words[3] = address;
    for (std::int32_t index = 0; index < 5; ++index)
        *entry++ = words[index];
    typedef void (*CacheConfigurator)(std::uint32_t);
#if SHENMUE_DC_HOST
    ConfigureCpuCache(0);
#else
    reinterpret_cast<CacheConfigurator>(reinterpret_cast<std::uintptr_t>(&ConfigureCpuCache) | 0xa0000000U)(0);
#endif
#if defined(SHENMUE_TARGET_S2_DC_EU)
    *reinterpret_cast<volatile std::uint32_t *>(reinterpret_cast<std::uintptr_t>(&g_movieBootStatus) | 0xa0000000U) =
        (movie & 15) | videoMode << 6 | soundMode << 4 | 0x12345600U;
#else
    *reinterpret_cast<volatile std::uint32_t *>(reinterpret_cast<std::uintptr_t>(&g_movieBootStatus) | 0xa0000000U) = (soundMode << 4) | movie | 0x12345600U;
#endif
    reinterpret_cast<void (*)()>(0x8c010000)();
}

static void ResetMovieInterrupts() {
    std::uint32_t status;
    asm volatile("stc sr,%0" : "=r"(status));
    status |= 0xf0;
    asm volatile("ldc %0,sr" : : "r"(status) : "memory");
    typedef void (*CacheConfigurator)(std::uint32_t);
#if SHENMUE_DC_HOST
    const CacheConfigurator configure = &ConfigureCpuCache;
#else
    const CacheConfigurator configure = reinterpret_cast<CacheConfigurator>(reinterpret_cast<std::uintptr_t>(&ConfigureCpuCache) | 0xa0000000U);
#endif
    configure(0);
    *reinterpret_cast<volatile std::uint32_t *>(0xa05f6914) = 0;
    *reinterpret_cast<volatile std::uint32_t *>(0xa05f6910) = 0;
    *reinterpret_cast<volatile std::uint32_t *>(0xa05f6900) = 0x1fffffU;
    *reinterpret_cast<volatile std::uint32_t *>(0xa05f6908) = 0xffffffffU;
}

#endif
#endif

} // namespace s2
} // namespace shenmue

#endif
