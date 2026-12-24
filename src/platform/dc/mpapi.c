#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include <stdarg.h>
#include <stdio.h>

#include "mpdrv.h"

char mpdrvMessage[256];
int (*mpdrvDebugOutput)(const char *message) = 0;
const char mpapiBusyMessage[] = "***FATAL ERROR:Cannot get semaphore!\n";

extern const Uint32 _mp_MajorVersion;
extern const Uint32 _mp_MinorVersion;

// @verified - d
void mpdrv_dpf(const char *format, ...) {
    va_list arguments;

    if (mpdrvState->debugMode) {
        va_start(arguments, format);
        vsprintf(mpdrvMessage, format, arguments);
        va_end(arguments);
        if (mpdrvDebugOutput)
            mpdrvDebugOutput(mpdrvMessage);
    }
}

// @verified - d
MpDevice *mpdrv_get_device(Uint32 port) {
    return &mpdrvState->devices[port];
}

// @verified - d
PDS_PERIPHERALINFO *mpdrv_get_deviceinfo(Uint32 port) {
    return &mpdrvState->info[port];
}

// @verified - d
MpRoot *mpdrv_get_portstatus(Uint32 root) {
    return &mpdrvState->roots[root];
}

// @verified - d
Sint32 mpdrv_stat(Uint32 port, Uint32 request) {
    if (mpdrv_get_device(port)->completedRequest == request)
        return 1;
    return 0;
}

// @verified - d
Sint32 mpdrv_ischanged(Uint32 port) {
    return mpdrv_get_device(port)->changed;
}

// @verified - d
void mpdrv_recognize(Uint32 port) {
    mpdrv_get_device(port)->recognized = 1;
}

// @verified - d
void mpdrv_timeout(Uint32 timeout) {
    mpdrvState->timeout = timeout << 16;
}

// @verified - d
Uint32 mpdrv_get_timeout(void) {
    return mpdrvState->timeout >> 16;
}

// @verified - d
void mpdrv_swapmode(Uint32 mode) {
    mpdrvState->swapMode = mode & 1;
}

// @verified - d
Uint32 mpdrv_get_swapmode(void) {
    return mpdrvState->swapMode;
}

// @verified - d
void mpdrv_nopcount(Sint32 count) {
    mpdrvState->nopCount = count;
}

// @verified - d
Sint32 mpdrv_get_nopcount(void) {
    return mpdrvState->nopCount;
}

// @verified - d
void mpdrv_speed(Uint32 speed) {
    mpdrvState->speed = speed;
}

// @verified - d
Uint32 mpdrv_get_speed(void) {
    return mpdrvState->speed;
}

// @verified - d
void mpdrv_get_version(Uint32 *major, Uint32 *minor) {
    if (major)
        *major = _mp_MajorVersion;
    if (minor)
        *minor = _mp_MinorVersion;
}

// @verified - d
void mpdrv_debugmode(Uint32 mode) {
    mpdrvState->debugMode = mode;
}

// @verified - d
Uint32 mpdrv_get_debugmode(void) {
    return mpdrvState->debugMode;
}

// @verified - d
void mpdrv_dreqcount(Uint32 count) {
    mpdrvState->deviceRequestCount = count;
}

// @verified - d
Uint32 mpdrv_get_dreqcount(void) {
    return mpdrvState->deviceRequestCount;
}

// @verified - d
void mpdrv_optimize(Sint32 count) {
    mpdrvState->optimize = count;
    mpdrvState->activeOptimize = count;
}

// @verified - d
Sint32 mpdrv_get_optimize(void) {
    return mpdrvState->activeOptimize;
}

// @verified - d
Uint32 *mpdrv_get_activesend(void) {
    return mpdrvState->activeSend;
}

// @verified - d
void mpdrv_rootplay(Uint32 count) {
    mpdrvState->rootPlay = count;
}

// @verified - d
Uint32 mpdrv_get_rootplay(void) {
    return mpdrvState->rootPlay;
}

// @verified - d
void mpdrv_gunmode(Uint32 mode) {
    mpdrvState->gunMode = mode;
}

// @verified - d
Uint32 mpdrv_get_gunmode(void) {
    return mpdrvState->activeGunMode;
}

// @verified - d
void mpdrv_autoflash(Uint32 mode) {
    mpdrvState->autoFlash = mode;
}

// @verified - d
Uint32 mpdrv_get_autoflash(void) {
    return mpdrvState->autoFlash;
}

#endif
