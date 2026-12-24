#include "shenmue.h"
#include "s2/aica_driver_dc.h"
#include "s2/aica_stream_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

AicaDmaWork g_aicaDmaWork[16];
long g_aicaDmaTransferMode;
static AicaDmaWork *g_aicaDmaQueue[16] = {0};
static AicaDmaWork **g_aicaDmaQueueWrite = 0;
static AicaDmaWork **g_aicaDmaQueueRead = 0;
static void *g_aicaDmaHandle = 0;
static long g_aicaDmaState = 0;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
long g_aicaStreamCommandResult = 0;
#endif
static const AicaStreamConfiguration g_aicaStreamDefaultConfiguration = {
    0x44535053, 0x04000100, 1, 0, 0, 0x00ffffff, {0x1ff7, 0x1ff7, 0x1ff7}, 0x37, 0x7f, 0x1ff7, {0}, 4, 1, 0, 0x7800, {0xdf, 7, 0x1f, 0x3c, 0, 0}, 22050, {0},
    {{15, 127, 0, 0}, {15, 127, 0, 0}, {15, 127, 0, 0}, {15, 127, 0, 0}}};

#define AICA_STREAM_PARAMETER(value, code) ({ (value) << 16 | (code); })

static void AicaDmaCompletion(void *user);

const unsigned char *nlsndStreamGetHeader(const unsigned char *data, unsigned long *bytes) {
    const unsigned char *header;
    header = data;
    *bytes = header[7] << 4;
    return header;
}

void nlsndStreamConfigure(short stream, const unsigned char *configuration) {
    short format;
    const unsigned char *source;
    volatile unsigned long *destination;
    if (g_aicaStreams[stream].state != 1)
        return;
    if (g_aicaStreams[stream].flags)
        return;
    source = configuration;
    destination = (volatile unsigned long *)(0xa0800120 + stream * 0x60);
    syG2Write(source, (void *)destination, 4, 16, 1, 1);
    g_aicaStreams[stream].sampleRate = *(const unsigned short *)(configuration + 42);
    format = configuration[8];
    switch (format) {
    case 0:
        g_aicaStreams[stream].bitsPerSample = 16;
        break;
    case 1:
        g_aicaStreams[stream].bitsPerSample = 8;
        break;
    case 2:
    case 3:
        g_aicaStreams[stream].bitsPerSample = 4;
        break;
    }
    return;
}

unsigned long nlsndStreamGetBuffer(short stream, short channel, unsigned long *bytes) {
    if (g_aicaStreams[stream].state != 1)
        return 0;
    *bytes = g_aicaStreamBufferBytes;
    return g_aicaStreams[stream].buffers[channel];
}

unsigned long nlsndStreamGetSampleRate(short stream) {
    if (g_aicaStreams[stream].state != 1)
        return 0;
    return g_aicaStreams[stream].sampleRate;
}

long nlsndStreamGetBitsPerSample(short stream) {
    if (g_aicaStreams[stream].state != 1)
        return 0;
    return g_aicaStreams[stream].bitsPerSample;
}

unsigned long nlsndStreamGetPlayPosition(short stream) {
    unsigned long position;
    AicaStream *slot;
    slot = &g_aicaStreams[stream];
    if (slot->state != 1)
        return 0;
    if (!slot->flags)
        return 0;
    position = ReadAicaWord((volatile unsigned long *)slot->bufferState);
    return position;
}

long nlsndStreamOpen(short channels) {
    short index;
    short found;
    found = 0;
    if (channels == 1) {
        for (index = 0; index < 8; index++) {
            if (g_aicaStreams[index].state == 0 && g_aicaStreams[index].buffers[1] == 0) {
                found = 1;
                break;
            }
        }
        if (!found)
            return -1;
    } else if (channels == 2) {
        for (index = 0; index < 8; index++) {
            if (g_aicaStreams[index].state == 0 && g_aicaStreams[index].buffers[1] != 0) {
                found = 1;
                break;
            }
        }
        if (!found)
            return -1;
    } else {
        return -1;
    }
    g_aicaStreams[index].state = 1;
    return index;
}

void nlsndStreamClose(short stream) {
    if (g_aicaStreams[stream].state != 1)
        return;
    if (g_aicaStreams[stream].flags)
        return;
    g_aicaStreams[stream].state = 0;
    return;
}

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void nlsndStreamPlay(short stream) {
    unsigned long command;
    if (g_aicaStreams[stream].state != 1)
        return;
    if (g_aicaStreams[stream].flags)
        return;
    command = (stream << 12) + 0x1a1;
    SOND_ExecuteRawAicaCommand(command);
    g_aicaStreams[stream].flags = 1;
    return;
}

void nlsndStreamStop(short stream) {
    register unsigned long primary;
    register unsigned long secondary;
    register long value;
    register long secondaryValue;
    unsigned long command;
    unsigned long attempt;
    volatile unsigned long *configuration;
    volatile unsigned long *playState;
    if (g_aicaStreams[stream].state != 1)
        return;
    if (!g_aicaStreams[stream].flags)
        return;
    configuration = (volatile unsigned long *)(0xa0800128 + stream * 0x60);
    command = (stream << 12) + 0x2a1;
    playState = (volatile unsigned long *)g_aicaStreams[stream].playState;
    for (attempt = 0; attempt < 0x40000; attempt++) {
        if (ReadAicaWord(playState))
            goto primaryReady;
    }
    goto finish;
primaryReady:
    primary = ReadAicaWord(playState);
    primary |= 0xa0000000;
    value = ReadAicaWord((volatile unsigned long *)primary);
    value &= 0x7ff;
    WriteAicaWord(value, (volatile unsigned long *)primary);
    if ((ReadAicaWord(configuration) & 0x300) == 0x100) {
        playState = (volatile unsigned long *)(g_aicaStreams[stream].playState + 4);
        for (attempt = 0; attempt < 0x40000; attempt++) {
            if (ReadAicaWord(playState))
                goto secondaryReady;
        }
        goto finish;
    secondaryReady:
        secondary = ReadAicaWord(playState);
        secondary |= 0xa0000000;
        secondaryValue = ReadAicaWord((volatile unsigned long *)secondary);
        secondaryValue &= 0x7ff;
        WriteAicaWord(secondaryValue, (volatile unsigned long *)secondary);
    }
    value |= 0x8000;
    WriteAicaWord(value, (volatile unsigned long *)primary);
finish:
    SOND_ExecuteRawAicaCommand(command);
    g_aicaStreams[stream].flags = 0;
    return;
}
#else
void nlsndStreamPlay(short stream) {
    unsigned long command;
    long result;
    if (g_aicaStreams[stream].state != 1)
        return;
    if (g_aicaStreams[stream].flags)
        return;
    command = (stream << 12) + 0x1a1;
    result = SOND_ExecuteRawAicaCommand(command);
    if (result)
        g_aicaStreamCommandResult = result;
    g_aicaStreams[stream].flags = 1;
    return;
}

long nlsndStreamGetCommandResult(void) {
    return g_aicaStreamCommandResult;
}

void nlsndStreamStop(short stream) {
    register unsigned long primary;
    register unsigned long secondary;
    register long value;
    register long secondaryValue;
    unsigned long command;
    unsigned long attempt;
    volatile unsigned long *configuration;
    volatile unsigned long *playState;
    char secondaryStopped = 0;
    if (g_aicaStreams[stream].state != 1)
        return;
    if (!g_aicaStreams[stream].flags)
        return;
    configuration = (volatile unsigned long *)(0xa0800128 + stream * 0x60);
    command = (stream << 12) + 0x2a1;
    playState = (volatile unsigned long *)g_aicaStreams[stream].playState;
    for (attempt = 0; attempt < 0x40000; attempt++) {
        if (ReadAicaWord(playState))
            goto primaryReady;
    }
    goto finish;
primaryReady:
    primary = ReadAicaWord(playState);
    primary |= 0xa0000000;
    value = ReadAicaWord((volatile unsigned long *)primary);
    value &= 0x7ff;
    WriteAicaWord(value, (volatile unsigned long *)primary);
    if ((ReadAicaWord(configuration) & 0x300) == 0x100) {
        playState = (volatile unsigned long *)(g_aicaStreams[stream].playState + 4);
        for (attempt = 0; attempt < 0x40000; attempt++) {
            if (ReadAicaWord(playState))
                goto secondaryReady;
        }
        goto finish;
    secondaryReady:
        secondary = ReadAicaWord(playState);
        secondary |= 0xa0000000;
        secondaryValue = ReadAicaWord((volatile unsigned long *)secondary);
        secondaryValue &= 0x7ff;
        WriteAicaWord(secondaryValue, (volatile unsigned long *)secondary);
        secondaryStopped = 1;
    }
    value |= 0x8000;
    WriteAicaWord(value, (volatile unsigned long *)primary);
    if (secondaryStopped) {
        for (attempt = 0; attempt < 20000; attempt++)
            ;
        secondaryValue |= 0x8000;
        WriteAicaWord(secondaryValue, (volatile unsigned long *)secondary);
    }
finish:
    SOND_ExecuteRawAicaCommand(command);
    g_aicaStreams[stream].flags = 0;
    return;
}
#endif

long nlsndStreamGetStatus(short stream) {
    unsigned long status;
    if (g_aicaStreams[stream].state != 1)
        return 0;
    if (g_aicaStreams[stream].flags)
        return 1;
    status = ReadAicaWord((volatile unsigned long *)g_aicaStreams[stream].hardware);
    if (status & 0x40)
        return 2;
    if (status & 0x80)
        return 1;
    return 0;
}

void nlsndStreamNullsub0(short stream) {
    return;
}

void nlsndStreamNullsub1(short stream) {
    return;
}

void nlsndStreamConfigurationInit(AicaStreamConfiguration *configuration) {
    unsigned char *destination;
    const unsigned char *source;
    long index;
    source = (const unsigned char *)&g_aicaStreamDefaultConfiguration;
    destination = (unsigned char *)configuration;
    for (index = 0; index < 64; index++)
        *destination++ = *source++;
    return;
}

void nlsndStreamConfigurationSetPitch(unsigned char *configuration, short octave, unsigned short pitch) {
    unsigned char *target;
    target = configuration;
    *(unsigned short *)(target + 34) = octave << 11 | pitch;
    return;
}

void nlsndStreamConfigurationSetChannels(AicaStreamConfiguration *configuration, short channels) {
    unsigned char *code;
    code = &configuration->channelCode;
    switch (channels) {
    case 1:
        *code = *code & 0x80;
        break;
    case 2:
        *code = *code & 0x80 | 1;
        break;
    case 4:
        *code = *code & 0x80 | 2;
        break;
    }
    return;
}

void nlsndStreamConfigurationSetVolume(unsigned char *configuration, short channel, short volume) {
    unsigned char *target;
    target = configuration;
    target[channel * 4 + 49] = volume;
    return;
}

void nlsndStreamConfigurationSetPan(unsigned char *configuration, short channel, short pan) {
    unsigned char *target;
    target = configuration;
    target[channel * 4 + 50] = pan;
    return;
}

void nlsndStreamConfigurationSetBitsPerSample(unsigned char *configuration, short bits) {
    unsigned char *target;
    target = configuration;
    switch (bits) {
    case 4:
        target[8] = 3;
        break;
    case 8:
        target[8] = 1;
        break;
    case 16:
        target[8] = 0;
        break;
    }
    return;
}

void nlsndStreamConfigurationSetEffects(unsigned char *configuration, short send, short level) {
    unsigned char *effects;
    long index;
    long value;
    effects = configuration + 51;
    value = level << 4 | send;
    for (index = 0; index < 4; index++) {
        *effects = value;
        effects += 4;
    }
    return;
}

void nlsndStreamConfigurationSetDirectLevel(unsigned char *configuration, short level) {
    unsigned char *directLevel;
    long index;
    directLevel = configuration + 48;
    for (index = 0; index < 4; index++) {
        *directLevel = level;
        directLevel += 4;
    }
    return;
}

long nlsndStreamConfigurationGet(const char *configuration, long property, short channel) {
    register long value;
    register long channels;
    register long bits;
    value = *(const long *)(configuration + 12);
    switch (configuration[9] & 3) {
    case 0:
        channels = 1;
        break;
    case 1:
        channels = 2;
        break;
    case 2:
        channels = 4;
        break;
    }
    switch (configuration[8]) {
    case 0:
        bits = 16;
        break;
    case 1:
        bits = 8;
        break;
    case 2:
    case 3:
        bits = 4;
        break;
    }
    switch (property) {
    case 0:
        return *(const unsigned short *)(configuration + 42);
    case 1:
        return bits;
    case 2:
        return value * 8 / bits / channels;
    case 3:
        return value;
    case 4:
        return channels;
    case 5:
        return ((const unsigned char *)configuration)[channel * 4 + 49];
    case 6:
        return ((const unsigned char *)configuration)[channel * 4 + 50];
    case 7:
        return ((const unsigned char *)configuration)[51] & 15;
    case 8:
        return (((const unsigned char *)configuration)[51] & 0xf0) >> 4;
    case 9:
        if (((const unsigned char *)configuration)[31]) {
            return 0;
        } else {
            if (!(value = (unsigned short)(*(const unsigned short *)(configuration + 22) >> 6)))
                return 1;
            else
                return value;
        }
    case 10:
        return ((const unsigned char *)configuration)[30];
    }
    return -1;
}

void nlsndStreamSetVolume(short stream, short channel, short volume) {
    register unsigned long command;
    if (g_aicaStreams[stream].state != 1)
        return;
    command = stream << 12;
    command |= AICA_STREAM_PARAMETER(volume, 0xa2);
    command += channel * 0x800;
    SOND_ExecuteRawAicaCommand(command);
    return;
}

void nlsndStreamSetParameter0C(short stream, short value) {
    register unsigned long command;
    if (g_aicaStreams[stream].state != 1)
        return;
    command = stream << 12;
    command |= AICA_STREAM_PARAMETER(value + 64, 0xca1);
    SOND_ExecuteRawAicaCommand(command);
    return;
}

void nlsndStreamSetPan(short stream, short channel, short pan) {
    register unsigned long command;
    if (g_aicaStreams[stream].state != 1)
        return;
    command = stream << 12;
    command |= AICA_STREAM_PARAMETER(pan, 0x1a2);
    command += channel * 0x800;
    SOND_ExecuteRawAicaCommand(command);
    return;
}

void nlsndStreamSetParameter08(short stream, short value) {
    register unsigned long command;
    if (g_aicaStreams[stream].state != 1)
        return;
    command = stream << 12;
    command |= AICA_STREAM_PARAMETER(value + 64, 0x8a1);
    SOND_ExecuteRawAicaCommand(command);
    return;
}

void nlsndStreamSetParameter09(short stream, short value) {
    register unsigned long command;
    if (g_aicaStreams[stream].state != 1)
        return;
    command = stream << 12;
    command |= AICA_STREAM_PARAMETER(value + 64, 0x9a1);
    SOND_ExecuteRawAicaCommand(command);
    return;
}

void nlsndStreamSetEffectsControl(short stream, short octave, short pitch) {
    register unsigned long pitchCommand;
    register unsigned long octaveCommand;
    if (g_aicaStreams[stream].state != 1)
        return;
    pitchCommand = stream << 12;
    pitchCommand |= AICA_STREAM_PARAMETER(pitch, 0x2a2);
    SOND_ExecuteRawAicaCommand(pitchCommand);
    octaveCommand = stream << 12;
    octaveCommand |= AICA_STREAM_PARAMETER(octave, 0x3a2);
    SOND_ExecuteRawAicaCommand(octaveCommand);
    if (g_aicaStreams[stream].buffers[1]) {
        pitchCommand += 0x800;
        SOND_ExecuteRawAicaCommand(pitchCommand);
        octaveCommand += 0x800;
        SOND_ExecuteRawAicaCommand(octaveCommand);
    }
    return;
}

void nlsndStreamSetDirectControl(short stream, short first, short second) {
    register unsigned long command;
    if (g_aicaStreams[stream].state != 1)
        return;
    command = stream << 12;
    command |= AICA_STREAM_PARAMETER(first, 0xaa1);
    SOND_ExecuteRawAicaCommand(command);
    command = stream << 12;
    command |= AICA_STREAM_PARAMETER(second, 0xba1);
    SOND_ExecuteRawAicaCommand(command);
    return;
}

long nlsndDmaInitialize(void) {
    long index;
    AicaDmaWork *work;
    AicaDmaWork **queue;
    g_aicaDmaState = 0;
    work = g_aicaDmaWork;
    queue = g_aicaDmaQueue;
    for (index = 0; index < 16; index++) {
        work->state = 0;
        work++;
        *queue = 0;
        queue++;
    }
    nlsndDmaSetTransferMode(1);
    g_aicaDmaQueueWrite = g_aicaDmaQueueRead = g_aicaDmaQueue;
    if (syG2DmaOpen(&g_aicaDmaHandle, 0))
        return -1;
    return 0;
}

long nlsndDmaFinish(void) {
    long index;
    AicaDmaWork *work;
    work = g_aicaDmaWork;
    for (index = 0; index < 16; index++) {
        if (work->state & 1) {
            while (nlsndDmaClose(work))
                ;
        }
    }
    if (syG2DmaClose(g_aicaDmaHandle))
        return -1;
    return 0;
}

long nlsndDmaSetTransferMode(long mode) {
    switch (mode) {
    case 0:
    case 1:
        g_aicaDmaTransferMode = mode;
        return 0;
    }
    return -1;
}

long nlsndDmaGetTransferMode(void) {
    return g_aicaDmaTransferMode;
}

AicaDmaWork *nlsndDmaOpen(void) {
    long index;
    AicaDmaWork *work;
    work = g_aicaDmaWork;
    for (index = 0; index < 16; index++) {
        if (!work->state) {
            work->state |= 1;
            return work;
        }
        work++;
    }
    return 0;
}

long nlsndDmaClose(AicaDmaWork *work) {
    AicaDmaWork **previous;
    AicaDmaWork **next;
    if (!(work->state & 1))
        return -1;
    if (nlsndDmaGetStatus(work) != 0x100) {
        if (work->state & 0x100) {
            nlsndDmaCancel(work);
        } else if (work->state & 0x200) {
            previous = g_aicaDmaQueueRead;
            for (;;) {
                if (*previous == work)
                    break;
                if (++previous == g_aicaDmaQueue + 16)
                    previous = g_aicaDmaQueue;
            }
            next = previous;
            if (++next == g_aicaDmaQueue + 16)
                next = g_aicaDmaQueue;
            for (;;) {
                if (next == g_aicaDmaQueueWrite)
                    break;
                *previous = *next;
                if (++next == g_aicaDmaQueue + 16)
                    next = g_aicaDmaQueue;
                if (++previous == g_aicaDmaQueue + 16)
                    previous = g_aicaDmaQueue;
            }
            g_aicaDmaQueueWrite = previous;
        } else {
            return -0x80;
        }
    }
    work->state = 0;
    return 0;
}

long nlsndDmaTransfer(AicaDmaWork *work, const void *source, void *destination, unsigned long bytes) {
    if (!(work->state & 1))
        return -1;
    if ((unsigned long)source & 31)
        return -2;
    if ((unsigned long)destination & 31)
        return -3;
    if (bytes & 31)
        return -4;
    if (!g_aicaDmaTransferMode) {
        syG2Write(source, destination, 4, bytes >> 2, 1, 1);
        work->state &= ~0x300;
    } else if (g_aicaDmaTransferMode == 1) {
        if (nlsndDmaGetStatus(work) != 0x100)
            return -5;
        work->source = source;
        work->destination = destination;
        work->bytes = bytes;
        work->state |= 0x200;
        *g_aicaDmaQueueWrite = work;
        if (g_aicaDmaQueueWrite == g_aicaDmaQueueRead)
            nlsndDmaBegin(work);
        if (++g_aicaDmaQueueWrite == g_aicaDmaQueue + 16)
            g_aicaDmaQueueWrite = g_aicaDmaQueue;
    } else {
        return -0x80;
    }
    return 0;
}

long nlsndDmaCancel(AicaDmaWork *work) {
    if (!(work->state & 1))
        return -1;
    if (!(work->state & 0x100))
        return -2;
    if (nlsndDmaGetStatus(work) != 0x101)
        return -3;
    syG2DmaStop(g_aicaDmaHandle);
    nlsndDmaAdvance();
    return 0;
}

long nlsndDmaGetStatus(const AicaDmaWork *work) {
    unsigned long status;
    long result;
    unsigned long interruptMask;
    if (!g_aicaDmaTransferMode) {
        return 0x100;
    } else if (g_aicaDmaTransferMode == 1) {
        interruptMask = get_imask();
        syG2DmaIsBusy(g_aicaDmaHandle, &status);
        if (!(work->state & 1))
            result = -1;
        else if (work->state & 0x100) {
            if (status == 1)
                result = 0x101;
            else
                result = 0x100;
        } else if (work->state & 0x200)
            result = 0x101;
        else
            result = 0x100;
        if (!status && g_aicaDmaQueueWrite != g_aicaDmaQueueRead) {
            if (!interruptMask)
                nlsndDmaAdvance();
            else
                syG2DmaEndIntrruptHandler(g_aicaDmaHandle);
        }
        return result;
    } else {
        return -0x80;
    }
}

long nlsndDmaBegin(AicaDmaWork *work) {
    syG2DmaSetPrm(g_aicaDmaHandle, work->destination, work->source, work->bytes, 0, 0, 1, AicaDmaCompletion, 0);
    work->state |= 0x100;
    syG2DmaTrigger(g_aicaDmaHandle, 0);
    return 0;
}

void nlsndDmaAdvance(void) {
    (*g_aicaDmaQueueRead)->state &= ~0x300;
    if (++g_aicaDmaQueueRead == g_aicaDmaQueue + 16)
        g_aicaDmaQueueRead = g_aicaDmaQueue;
    if (g_aicaDmaQueueWrite != g_aicaDmaQueueRead)
        nlsndDmaBegin(*g_aicaDmaQueueRead);
    return;
}

static void AicaDmaCompletion(void *user) {
    if (g_aicaDmaQueueWrite == g_aicaDmaQueueRead)
        return;
    nlsndDmaAdvance();
    return;
}

#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
unsigned int get_imask(void) {
    unsigned int status;
#if SHENMUE_DC_HOST
    status = s2_host_get_status();
#else
    __asm__ volatile("stc sr,%0" : "=r"(status));
#endif
    return (status & 0xf0) >> 4;
}
#endif

#endif
