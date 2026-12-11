#if !defined(__cplusplus) && !defined(SHENMUE_PLATFORM_DC_AICA_HPP)
#define SHENMUE_PLATFORM_DC_AICA_HPP
#include "shenmue_dc.h"
#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1 || SHENMUE_IS_S2)
#include "common/types_dc.h"
#include <stddef.h>

int32_t syG2Read(const void *source, void *destination, int32_t width, int32_t count, int32_t sourceIncrement, int32_t destinationIncrement);
int32_t syG2Write(const void *source, void *destination, int32_t width, int32_t count, int32_t sourceIncrement, int32_t destinationIncrement);
static const uintptr_t kAicaRamBegin = 0xa0800000;
static const uintptr_t kAicaRamModeRegister = 0xa0702800;
static const uintptr_t kAicaArmControlRegister = 0xa0702c00;
static const uintptr_t kAicaCommandRingBegin = 0xa0800000 + 0x400;
static const uintptr_t kAicaCommandRingEnd = 0xa0800000 + 0x500;
enum { kAicaPollLimit = 0x400000 };
enum { kAicaBankCount = 8 };

struct AicaBankRegion {
    int32_t bankId;
    uintptr_t address;
    uint32_t size;
};

struct AicaStreamSlot {
    int8_t state;
    int8_t flags;
    int16_t bitsPerSample;
    uintptr_t leftBuffer;
    uintptr_t rightBuffer;
    uint32_t sampleRate;
    volatile uint32_t *bufferState;
    volatile uint32_t *playState;
};

typedef char AicaLayoutCheck1[(sizeof(AicaBankRegion) == 0xc) ? 1 : -1];
typedef char AicaLayoutCheck4[(sizeof(AicaStreamSlot) == (SHENMUE_IS_S2 ? 0x1c : 0x18)) ? 1 : -1];

extern AicaBankRegion g_aicaBankRegions[kAicaBankCount];
extern AicaStreamSlot g_aicaStreamSlots[kAicaBankCount];
extern uint32_t g_aicaStreamBufferBytes;
uint32_t ReadAicaWord(const volatile uint32_t *source);
void WriteAicaWord(uint32_t value, volatile uint32_t *destination);
int32_t SOND_ExecuteRawAicaCommand(uint32_t command);
#if SHENMUE_IS_S1 || SHENMUE_IS_S2
int32_t ExecuteCdAicaCommand(uint32_t command, uint32_t volume);
int32_t SOND_ConsumeDriverEvent();
#endif
#if SHENMUE_IS_S1
int32_t SOND_BeginBankRelease(int32_t bank);
int32_t SOND_QueryBankPlaybackState(int32_t bank);
int32_t SOND_QueryBankLevel(uint32_t bank, uint32_t command);
int32_t SOND_WriteStreamChunk(const uint32_t *data);
int32_t SOND_BeginStreamUpload(const uint32_t *data, int32_t bank, uint32_t wordsPerFrame);
#endif
int32_t ExecuteAicaCommand(uint16_t bank, uint32_t command, int32_t volume);
int32_t ExecuteAicaCommand2Ch(uint32_t bank, uint32_t channel, uint32_t command, int32_t volume);
int32_t ExecuteEnvironmentAicaCommand(uint32_t bank, uint32_t command, int32_t volume);
int32_t SOND_InitializeAicaDriver(const uint32_t *driver, uint32_t mode);
int32_t SOND_ConfigureStreamSlots(int16_t mono, int16_t stereo, int16_t mode);
int32_t SOND_CheckBankRelease(int32_t bank);
uintptr_t SOND_ReserveBankRegion(int32_t bank, int32_t bankId, uint32_t size, uint32_t *movedBytes);
uintptr_t SOND_ReleaseBankRegion(int32_t bank, uint32_t size, uint32_t *movedBytes);
int32_t SOND_MoveAicaMemory(uintptr_t source, uintptr_t destination, uint32_t size);
int32_t SOND_IsMemoryMovePending();
int32_t SOND_ReleaseBank(int32_t bank);
int32_t SOND_CheckBankUpload(const uint32_t *data, int32_t bank);
int32_t SOND_UploadBank(const uint32_t *data, int32_t bank);
int32_t SOND_BeginBankUpload(const uint32_t *data, int32_t bank, uint32_t wordsPerFrame);
int32_t SOND_PollBankUpload();

#endif

#endif
