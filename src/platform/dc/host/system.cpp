#include "platform/dc/ninja.hpp"
#include "platform/dc/sdk.hpp"
#include "build_info.hpp"
#include <sg_pad.h>
#include <cstring>

extern "C" const wchar_t shenmue_dc_build_label[] = L"" SHENMUE_BUILD_LABEL;

extern "C" void s2_host_poll_pad(unsigned index, unsigned *buttons, unsigned char *triggers, short *axes);
extern "C" int s2_host_vibrate(unsigned port, const void *data, unsigned words);
extern "C" void s2_host_cache_flush(const void *data, unsigned bytes);
extern "C" void s2_host_present();
extern "C" void s2_host_clear(unsigned colour);
extern "C" void s2_host_heap_stats(unsigned *total, unsigned *largest);
extern "C" void s2_host_shutdown();
extern "C" void s2_host_initialize_memory();
extern "C" void s2_host_flush_store_queue(const volatile void *memory);
extern "C" int s2_host_draw_polygon(const void *vertices, int count, int transparent);
extern "C" int s2_host_flush_pvr(unsigned width, unsigned height);
extern "C" void s2_host_reset_vertex_lists();
extern "C" void s2_host_renderer_callbacks(unsigned phase);

namespace {
PDS_PERIPHERAL pads[24];
PDS_PERIPHERALINFO padInfo[4];
shenmue::dc::sdk::Callback vblankCallback;
unsigned palette[1024];
unsigned paletteMode;
unsigned paletteGeneration;
unsigned borderColour;
int fogEnabled;
unsigned fogColour;
unsigned fogDensity;
float fogTable[128];
unsigned interruptStatus;
unsigned cacheControl;
shenmue::dc::sdk::Callback interruptCallbacks[8];
unsigned interruptCallbackCount;
shenmue::dc::sdk::Callback vsyncFunction;
}

extern "C" const PDS_PERIPHERAL *pdGetPeripheral(unsigned port) {
    return &pads[port < 24 ? port : 23];
}

extern "C" void pdExecPeripheralServer() {
    for (unsigned index = 0; index < 4; ++index) {
        PDS_PERIPHERAL &pad = pads[index * 6];
        unsigned held = 0;
        unsigned char triggers[2] = {};
        short axes[4] = {};
        s2_host_poll_pad(index, &held, triggers, axes);
        pad.old = pad.on;
        pad.on = held;
        pad.off = ~held;
        pad.press = held & ~pad.old;
        pad.release = pad.old & ~held;
        pad.r = triggers[0];
        pad.l = triggers[1];
        pad.x1 = axes[0];
        pad.y1 = axes[1];
        pad.x2 = axes[2];
        pad.y2 = axes[3];
    }
}

extern "C" void pdInitPeripheralEx(int, int *, void **, void *, int) {
    std::memset(pads, 0, sizeof(pads));
    std::memset(padInfo, 0, sizeof(padInfo));
    for (unsigned index = 0; index < 4; ++index) {
        PDS_PERIPHERAL &pad = pads[index * 6];
        pad.support = 0x003f07feU;
        pad.x1 = pad.y1 = pad.x2 = pad.y2 = 0;
        padInfo[index].type = PDD_DEVTYPE_CONTROLLER;
        padInfo[index].is_root = 1;
        pad.info = &padInfo[index];
    }
    pdExecPeripheralServer();
}

extern "C" const unsigned char *kdGetDevice(unsigned port) {
    if (port >= 24 || port % 6 != 0)
        return 0;
    return reinterpret_cast<const unsigned char *>(&padInfo[port / 6]);
}

extern "C" int pdVibIsReady(unsigned port) {
    return 0;
}

extern "C" int kdSetSetCondition(unsigned port, unsigned, const void *data, unsigned words) {
    return s2_host_vibrate(port, data, words);
}

extern "C" void pdLcdInit() {
}

extern "C" void pdLcdExit() {
}

extern "C" int pdLcdGetDirection(unsigned) {
    return -1;
}

extern "C" int pdVmsLcdWrite(unsigned, const void *) {
    return -1;
}

extern "C" void syMallocStat(unsigned *total, unsigned *largest) {
    s2_host_heap_stats(total, largest);
}

extern "C" unsigned s2_host_get_status() {
    return interruptStatus;
}

extern "C" void s2_host_set_status(unsigned value) {
    interruptStatus = value;
}

extern "C" void s2_host_set_cache_control(unsigned value) {
    cacheControl = value;
}

extern "C" void s2_host_flush_code_cache() {
    s2_host_cache_flush(0, 0);
}

extern "C" void syCacheOCBP(void *memory, unsigned bytes) {
    s2_host_cache_flush(memory, bytes);
}

extern "C" void syCachePREF(const void *memory) {
    if ((reinterpret_cast<std::uintptr_t>(memory) & 0xfc000000U) == 0xe0000000U) {
        s2_host_flush_store_queue(memory);
        return;
    }
    __builtin_prefetch(memory);
}

extern "C" void syCachePREF_s(void *memory, unsigned bytes) {
    for (unsigned offset = 0; offset < bytes; offset += 32)
        s2_host_flush_store_queue(static_cast<unsigned char *>(memory) + offset);
}

extern "C" void syCacheInit_P2_(unsigned control) {
    s2_host_set_cache_control(control);
}

extern "C" int syCblCheckCable() {
    return 0;
}

extern "C" void syHwInit2() {
    interruptStatus = 0;
}

extern "C" void syHwInit() {
    s2_host_initialize_memory();
}

extern "C" int syCblCheck() {
    return 0;
}

extern "C" void syIntEnableInt(unsigned mask) {
    interruptStatus = (interruptStatus & ~0xf0U) | ((mask & 15U) << 4U);
}

extern "C" int syChainAddHandler(short event, shenmue::dc::sdk::Callback callback, unsigned, void *) {
    if (event != 0x900 || !callback || interruptCallbackCount >= 8)
        return 0;
    const unsigned index = interruptCallbackCount++;
    interruptCallbacks[index] = callback;
    return static_cast<int>(index + 1);
}

extern "C" void s2_host_vblank() {
    if (!(interruptStatus & 0xf0U)) {
        for (unsigned index = 0; index < interruptCallbackCount; ++index)
            interruptCallbacks[index]();
        if (vsyncFunction)
            vsyncFunction();
    }
}

extern "C" void njSetVSyncFunction(shenmue::dc::sdk::Callback callback) {
    vsyncFunction = callback;
}

extern "C" void syBtExit() {
    s2_host_shutdown();
}

extern "C" void njSetBackColor(unsigned first, unsigned, unsigned) {
    s2_host_clear(first);
}

extern "C" void njDrawPolygon(NJS_POLYGON_VTX *vertices, int count, int transparent) {
    if (!s2_host_draw_polygon(vertices, count, transparent))
        __builtin_trap();
}

extern "C" void njSetBorderColor(unsigned colour) {
    borderColour = colour;
}

extern "C" void njSetWaitVSyncFunction(shenmue::dc::sdk::Callback callback, void *) {
    vblankCallback = callback;
}

extern "C" int s2_host_flush_gpu();

extern "C" int kmRender() {
    s2_host_renderer_callbacks(0);
    s2_host_flush_pvr(640, 480);
    if (!s2_host_flush_gpu())
        __builtin_trap();
    s2_host_renderer_callbacks(1);
    if (vblankCallback)
        vblankCallback();
    s2_host_reset_vertex_lists();
    return 0;
}

extern "C" int kmFlipFrameBuffer() {
    s2_host_present();
    return 0;
}

extern "C" void njSetFogColor(unsigned colour) {
    fogColour = colour;
}

extern "C" void njSetFogDensity(unsigned value) {
    fogDensity = value;
}

extern "C" void njSetFogTable(float *values) {
    std::memcpy(fogTable, values, sizeof(fogTable));
}

extern "C" const float *s2_host_get_fog(unsigned *colour, unsigned *density) {
    *colour = fogColour;
    *density = fogDensity;
    return fogTable;
}

extern "C" void njFogEnable() {
    fogEnabled = 1;
}

extern "C" void njFogDisable() {
    fogEnabled = 0;
}

extern "C" unsigned s2_host_fog_enabled() { return fogEnabled != 0; }

extern "C" void njSetPaletteMode(unsigned mode) {
    paletteMode = mode;
    ++paletteGeneration;
}

extern "C" void njSetPaletteData(int offset, int count, void *data) {
    if (offset < 0 || count < 0 || offset + count > 1024)
        __builtin_trap();
    std::memcpy(palette + offset, data, static_cast<unsigned>(count) * sizeof(unsigned));
    ++paletteGeneration;
}

extern "C" const unsigned *s2_host_get_palette(unsigned *mode, unsigned *generation) {
    *mode = paletteMode;
    *generation = paletteGeneration;
    return palette;
}

extern "C" void FlushPaletteData() {
    s2_host_cache_flush(palette, sizeof(palette));
}

extern "C" void memcpy4(void *destination, const void *source, std::size_t bytes) {
    std::memcpy(destination, source, bytes);
}

extern "C" void njTexMemCopy1(void *destination, const void *source, int bytes) {
    unsigned char *output = static_cast<unsigned char *>(destination);
    const unsigned char *input = static_cast<const unsigned char *>(source);
    unsigned remaining = static_cast<unsigned>(bytes);
    do {
        *output++ = *input++;
    } while (--remaining);
}
