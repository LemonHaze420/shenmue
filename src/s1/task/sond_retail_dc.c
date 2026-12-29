#include "shenmue_dc.h"
#include "s1/task/sond_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
void *g_voiceFile = nullptr;
char g_soundTable[kAicaBankCount][16];
EnvironmentAicaBank g_environmentAicaBanks[16];
int16_t g_environmentAicaBankSounds[16];
AmbientSoundEntry *g_activeAmbientSounds;
uint32_t g_ambientSoundPhase;
uintptr_t g_cewpSoundState;
int32_t g_aicaFrameTimer;
int32_t g_soundBankVolumesMuted;
SHEN_ARRAY(uint8_t, 8, g_cassetteSavedBankLevels) = SHEN_ZERO;
int32_t g_pendingAmbientBank3Volume;
int32_t g_soundTaskState;
void *g_pAMB1;

int32_t g_cewpSoundCount;
#endif
