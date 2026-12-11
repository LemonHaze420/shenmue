#pragma once
#include "dc_host_cpu.h"
#define trapa(number) dc_host_trapa(number)
#define _builtin_trapa(number) dc_host_trapa(number)
#define prefetch(address) dc_host_prefetch((const void *)(address))
#define _builtin_prefetch(address) dc_host_prefetch((const void *)(address))
#define set_fpscr(value) dc_host_set_fpscr(value)
#define get_fpscr() dc_host_get_fpscr()
#define fipr(first, second) dc_host_fipr(first, second)
#define ftrv(input, output) dc_host_ftrv(input, output)
#define ld_ext(matrix) dc_host_ld_ext(matrix)
#define st_ext(matrix) dc_host_st_ext(matrix)
