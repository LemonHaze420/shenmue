#include "shenmue_dc.h"


#include <stdint.h>
#include <stddef.h>
#include <errno.h>
#if defined(SHENMUE_DC_ASM_STARTUP)
#include <string.h>
#endif

typedef char NativeRuntimeTypeSizes[(sizeof(void *) == 4 && sizeof(float) == 4 && sizeof(double) == 4) ? 1 : -1];

typedef void (*Initializer)();
extern Initializer _preinit_array_start[];
#define g_preinitBegin _preinit_array_start
extern Initializer _preinit_array_end[];
#define g_preinitEnd _preinit_array_end
extern Initializer _init_array_start[];
#define g_initBegin _init_array_start
extern Initializer _init_array_end[];
#define g_initEnd _init_array_end
extern Initializer _dc_ctors_begin[];
#define g_ctorsBegin _dc_ctors_begin
extern Initializer _dc_ctors_end[];
#define g_ctorsEnd _dc_ctors_end
extern unsigned char _dc_crt_heap_begin[];
#define g_crtHeapBegin _dc_crt_heap_begin
extern unsigned char _dc_crt_heap_end[];
#define g_crtHeapEnd _dc_crt_heap_end
void syMallocInit(void *memory, uint32_t bytes);
void *syMalloc(uint32_t bytes);
void *syCalloc(uint32_t count, uint32_t bytes);
void *syRealloc(void *pointer, uint32_t bytes);
void syFree(void *pointer);
void syHwInit();

#if defined(SHENMUE_DC_ASM_STARTUP)
extern unsigned char _dc_runtime_bss_begin[];
extern unsigned char _dc_runtime_bss_size[];
#pragma section CRT
#endif
static unsigned char g_shcCrtHeap[0x20000];
#if defined(SHENMUE_DC_ASM_STARTUP)
#pragma section
#endif

void shenmue_dc_runtime_initialize() {
    uintptr_t heapBegin;
    uintptr_t heapEnd;
#if defined(SHENMUE_DC_ASM_STARTUP)
    memset(_dc_runtime_bss_begin, 0, (uintptr_t)_dc_runtime_bss_size);
#endif
    syHwInit();
    heapBegin = ((uintptr_t)(g_shcCrtHeap) + 31U) & ~(uintptr_t)(31U);
    heapEnd = ((uintptr_t)(g_shcCrtHeap) + sizeof(g_shcCrtHeap)) & ~(uintptr_t)(31U);
    syMallocInit((void *)(heapBegin), (uint32_t)(heapEnd - heapBegin));
}

