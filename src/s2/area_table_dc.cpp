#include "s2/startup_assets_dc.hpp"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "s2/event_overlay.hpp"
#include "s2/file_loader_dc.hpp"
#include "s2/map_render_profile.hpp"

#if SHENMUE_DC_HOST
extern "C" unsigned s2_host_read_table_header(const void *table);
#endif

namespace shenmue {
namespace s2 {

namespace {

inline void InvalidateTableCode() {
    std::uint32_t status;
#if SHENMUE_DC_HOST
    status = s2_host_get_status();
#else
    asm volatile("stc sr,%0" : "=r"(status));
#endif
    status = (status & ~0xf0U) | 0xe0U;
#if SHENMUE_DC_HOST
    s2_host_set_status(status);
#else
    asm volatile("ldc %0,sr" : : "r"(status));
#endif
    FlushEventOperandCache();
    SetEventCacheControl(0x105);
    std::uint32_t restore;
#if SHENMUE_DC_HOST
    restore = s2_host_get_status();
#else
    asm volatile("stc sr,%0" : "=r"(restore));
#endif
    restore &= ~0xf0U;
#if SHENMUE_DC_HOST
    s2_host_set_status(restore);
#else
    asm volatile("ldc %0,sr" : : "r"(restore));
#endif
}

} // namespace

// @verified - d
void LoadAreaTable() {
    typedef std::uint32_t (*TableHeader)();
    char filename[] = "areatbl*.bin";
    filename[7] = static_cast<char>(g_loadedActNumber + '0');
    std::byte *table = static_cast<std::byte *>(shenLoadFile("misc", filename, AREA_TABLE_STORAGE));
    TableHeader tableHeader = reinterpret_cast<TableHeader>(reinterpret_cast<std::uintptr_t>(table));
    InvalidateTableCode();
#if SHENMUE_DC_HOST
    g_areaTableEntries = reinterpret_cast<AreaTableEntry *>(s2_host_read_table_header(table) + reinterpret_cast<std::uintptr_t>(table));
#else
    g_areaTableEntries = reinterpret_cast<AreaTableEntry *>(tableHeader() + reinterpret_cast<std::uintptr_t>(table));
#endif
    for (AreaTableEntry *entry = g_areaTableEntries; entry->area != UINT32_MAX; ++entry)
        entry->transitions = reinterpret_cast<const MapEventTransition *>(table + reinterpret_cast<std::uintptr_t>(entry->transitions));
    table = static_cast<std::byte *>(shenLoadFile("misc", "areatbl.bin", RENDER_PROFILE_STORAGE));
    tableHeader = reinterpret_cast<TableHeader>(reinterpret_cast<std::uintptr_t>(table));
    InvalidateTableCode();
#if SHENMUE_DC_HOST
    g_mapRenderProfiles = reinterpret_cast<const MapRenderProfile *>(s2_host_read_table_header(table) + reinterpret_cast<std::uintptr_t>(table));
#else
    g_mapRenderProfiles = reinterpret_cast<const MapRenderProfile *>(tableHeader() + reinterpret_cast<std::uintptr_t>(table));
#endif
}

} // namespace s2
} // namespace shenmue

#endif
