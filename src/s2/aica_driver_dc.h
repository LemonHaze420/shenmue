#ifndef SHENMUE_S2_AICA_DRIVER_DC_H
#define SHENMUE_S2_AICA_DRIVER_DC_H

typedef struct AicaBankRegion {
    long bankId;
    unsigned long address;
    unsigned long size;
} AicaBankRegion;
typedef struct AicaStreamSlot {
    signed char state;
    unsigned char flags;
    short bitsPerSample;
    unsigned long leftBuffer;
    unsigned long rightBuffer;
    unsigned long sampleRate;
    unsigned long bufferState;
    unsigned long playState;
    unsigned long hardware;
} AicaStreamSlot;
typedef struct AicaBankUploadWork {
    unsigned long state;
    unsigned long wordsPerFrame;
    unsigned long allocationBytes;
    unsigned long remainingBytes;
    unsigned long shiftedBytes;
    const unsigned long *source;
    unsigned long destination;
    unsigned long beginAddress;
} AicaBankUploadWork;

extern AicaBankRegion g_aicaBankRegions[8] __asm__("__Q27shenmue2s2.g_aicaBankRegions");
extern AicaStreamSlot g_aicaStreamSlots[8] __asm__("__Q27shenmue2s2.g_aicaStreamSlots");
extern long g_aicaStreamBufferBytes __asm__("__Q27shenmue2s2.g_aicaStreamBufferBytes");
#if SHENMUE_IS_DC && SHENMUE_IS_S2 && !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
extern long g_aicaStreamCommandResult;
#endif

long syG2Read(const void *source, void *destination, long width, long count, long sourceIncrement, long destinationIncrement);
long syG2Write(const void *source, void *destination, long width, long count, long sourceIncrement, long destinationIncrement);
long nlsndDmaInitialize(void) __asm__("_nlsndDmaInitialize__Q27shenmue2s2v");
long nlsndDmaFinish(void) __asm__("_nlsndDmaFinish__Q27shenmue2s2v");

long WriteAicaWord(unsigned long value, volatile unsigned long *destination) __asm__("_WriteAicaWord__Q27shenmue2s2UlPUVl");
long ReadAicaWord(volatile unsigned long *source) __asm__("_ReadAicaWord__Q27shenmue2s2PCUVl");
long SOND_WaitBankUploadCommand(void) __asm__("_SOND_WaitBankUploadCommand__Q27shenmue2s2v");
long SOND_WaitBankUploadBusy(void) __asm__("_SOND_WaitBankUploadBusy__Q27shenmue2s2v");
long SOND_WaitMemoryMove(void) __asm__("_SOND_WaitMemoryMove__Q27shenmue2s2v");
long SOND_FinishBankUpload(void) __asm__("_SOND_FinishBankUpload__Q27shenmue2s2v");
long SOND_MoveAicaMemory(unsigned long source, unsigned long destination, unsigned long size) __asm__("_SOND_MoveAicaMemory__Q27shenmue2s2UiUiUl");
long SOND_IsMemoryMovePending(void) __asm__("_SOND_IsMemoryMovePending__Q27shenmue2s2v");
long SOND_CheckBankUpload(const unsigned long *data, long bank, unsigned long reservedBytes) __asm__("_SOND_CheckBankUpload__Q27shenmue2s2PCUllUl");
long SOND_CheckBankReplacement(const unsigned long *data, long bank) __asm__("_SOND_CheckBankReplacement__Q27shenmue2s2PCUll");
unsigned long SOND_ReserveBankRegion(long bank, long bankId, unsigned long size, unsigned long *movedBytes)
    __asm__("_SOND_ReserveBankRegion__Q27shenmue2s2llUlPUl");
long SOND_CheckBankRelease(long bank) __asm__("_SOND_CheckBankRelease__Q27shenmue2s2l");
unsigned long SOND_ReleaseBankRegion(long bank, unsigned long size, unsigned long *movedBytes) __asm__("_SOND_ReleaseBankRegion__Q27shenmue2s2lUlPUl");
long SOND_InitializeAicaDriver(const unsigned long *driver, unsigned long mode) __asm__("_SOND_InitializeAicaDriver__Q27shenmue2s2PCUlUl");
long SOND_FinishAicaDriver(void) __asm__("_SOND_FinishAicaDriver__Q27shenmue2s2v");
long SOND_UploadBank(const unsigned long *data, long bank) __asm__("_SOND_UploadBank__Q27shenmue2s2PCUll");
long SOND_UploadReservedBank(const unsigned long *data, long bank, unsigned long reservedBytes) __asm__("_SOND_UploadBank__Q27shenmue2s2PCUllUl");
long SOND_ReplaceBank(const unsigned long *data, long bank) __asm__("_SOND_ReplaceBank__Q27shenmue2s2PCUll");
long SOND_BeginBankUpload(const unsigned long *data, long bank, unsigned long wordsPerFrame) __asm__("_SOND_BeginBankUpload__Q27shenmue2s2PCUllUl");
long SOND_BeginReservedBankUpload(const unsigned long *data, long bank, unsigned long wordsPerFrame, unsigned long reservedBytes)
    __asm__("_SOND_BeginBankUpload__Q27shenmue2s2PCUllUlUl");
long SOND_BeginBankReplacement(const unsigned long *data, long bank, unsigned long wordsPerFrame) __asm__("_SOND_BeginBankReplacement__Q27shenmue2s2PCUllUl");
long SOND_BeginStreamUpload(const unsigned long *data, long bank, unsigned long wordsPerFrame) __asm__("_SOND_BeginStreamUpload__Q27shenmue2s2PCUllUl");
long SOND_BeginReservedStreamUpload(const unsigned long *data, long bank, unsigned long wordsPerFrame, unsigned long reservedBytes)
    __asm__("_SOND_BeginStreamUpload__Q27shenmue2s2PCUllUlUl");
long SOND_BeginStreamReplacement(const unsigned long *data, long bank, unsigned long wordsPerFrame)
    __asm__("_SOND_BeginStreamReplacement__Q27shenmue2s2PCUllUl");
long SOND_WriteStreamChunk(const unsigned long *data) __asm__("_SOND_WriteStreamChunk__Q27shenmue2s2PCUl");
unsigned long SOND_GetStreamDestination(void) __asm__("_SOND_GetStreamDestination__Q27shenmue2s2v");
long SOND_GetStreamRemainingBytes(void) __asm__("_SOND_GetStreamRemainingBytes__Q27shenmue2s2v");
long SOND_FinishStreamUpload(void) __asm__("_SOND_FinishStreamUpload__Q27shenmue2s2v");
long SOND_SetUploadWords(unsigned long wordsPerFrame) __asm__("_SOND_SetUploadWords__Q27shenmue2s2Ul");
long SOND_PollBankUpload(void) __asm__("_SOND_PollBankUpload__Q27shenmue2s2v");
long SOND_ClearStreamBank(void) __asm__("_SOND_ClearStreamBank__Q27shenmue2s2v");
long SOND_ReleaseBank(long bank) __asm__("_SOND_ReleaseBank__Q27shenmue2s2l");
long SOND_BeginBankRelease(long bank) __asm__("_SOND_BeginBankRelease__Q27shenmue2s2l");
const unsigned long *SOND_GetEmptyBank(void) __asm__("_SOND_GetEmptyBank__Q27shenmue2s2v");
long nlsndExecuteAicaCommand(unsigned short bank, unsigned long command, long volume) __asm__("_nlsndExecuteAicaCommand__Q27shenmue2s2UlUll");
long nlsndExecuteAicaCommand2Ch(unsigned long bank, unsigned long channel, unsigned long command, long volume)
    __asm__("_nlsndExecuteAicaCommand2Ch__Q27shenmue2s2UlUlUll");
long nlsndExecuteEnvironmentAicaCommand(unsigned long bank, long command, long volume)
    __asm__("_nlsndExecuteEnvironmentAicaCommand__Q27shenmue2s2UlUll");
long nlsndExecuteMasterAicaCommand(unsigned long bank, long command, long volume) __asm__("_nlsndExecuteMasterAicaCommand__Q27shenmue2s2UlUll");
long ExecuteCdAicaCommand(unsigned long command, unsigned long volume) __asm__("_ExecuteCdAicaCommand__Q27shenmue2s2UlUl");
long SOND_ExecuteRawAicaCommand(unsigned long command) __asm__("_SOND_ExecuteRawAicaCommand__Q27shenmue2s2Ul");
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
long SOND_IssueRawAicaCommand(unsigned long command) __asm__("_SOND_IssueRawAicaCommand__Q27shenmue2s2Ul");
void set_imask(register int mask);
unsigned int get_imask(void);
#endif
long SOND_QueryBankLevel(unsigned long bank, long command) __asm__("_SOND_QueryBankLevel__Q27shenmue2s2UlUl");
long SOND_QueryChannelLevel(unsigned long bank, long channel, long command) __asm__("_SOND_QueryChannelLevel__Q27shenmue2s2Ulll");
long SOND_ConsumeDriverEvent(void) __asm__("_SOND_ConsumeDriverEvent__Q27shenmue2s2v");
long SOND_QueryBankPlaybackState(long bank) __asm__("_SOND_QueryBankPlaybackState__Q27shenmue2s2l");
long SOND_ReadDriverWordEC(void) __asm__("_SOND_ReadDriverWordEC__Q27shenmue2s2v");
long SOND_ReadDriverWordE8(void) __asm__("_SOND_ReadDriverWordE8__Q27shenmue2s2v");
long SOND_GetFreeBankBytes(void) __asm__("_SOND_GetFreeBankBytes__Q27shenmue2s2v");
const char *nlsndGetVersionString(void) __asm__("_nlsndGetVersionString__Q27shenmue2s2v");
long SOND_ConfigureStreamSlots(short mono, short stereo, short mode) __asm__("_SOND_ConfigureStreamSlots__Q27shenmue2s2sss");

#endif
