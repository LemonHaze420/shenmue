#pragma once
extern "C" int s2_host_flush_pvr(unsigned width, unsigned height);
extern "C" int s2_host_decode_pvr_list(unsigned list, const void *data, unsigned bytes, unsigned width, unsigned height);
