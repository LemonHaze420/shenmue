#pragma once
#include <cstdint>

extern "C" {
void s2_host_events_set_directory(const wchar_t *directory);
int s2_host_preload_events();
int s2_host_install_event(unsigned slot, const char *sourceName, const void *payload, unsigned bytes);
void s2_host_run_event(unsigned slot, std::uintptr_t argument);
void s2_host_reset_event_dispatch();
int s2_host_event_module_count();
}
