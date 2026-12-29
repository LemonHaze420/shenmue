#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_EFFE_REGISTRY_DC_HPP)
#define SHENMUE_S1_TASK_EFFE_REGISTRY_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "common/math_dc.h"
#include "s1/hlib_dc.h"
#include "platform/dc/particle_effects_dc.h"

typedef void (*EffeRegistryCallback)(void *);
struct EffeRegistryEntry {
    uint32_t retained00;
    int32_t retained04;
    int32_t fftIndex;
    int32_t state;
    EffeRegistryCallback callback;
    void *argument;
    shen_name token;
    uint32_t retained1c;
};
struct EffeEmitterTransform {
    int32_t enabled;
    Vector3 position;
    Vector3 offset;
    Vector3i rotation;
};
struct EffeTerrainTextureRegistry {
    EffeRegistryEntry terrain[2];
    EffeRegistryEntry texture[4];
};




#define kEffeEmptyRegistryToken ((shen_name)(SHEN_NAME4(' ', ' ', ' ', ' ')))
#if SHENMUE_IS_S1
#define TASK_PUFY ((shen_name)(SHEN_NAME4('P', 'U', 'F', 'Y')))
#endif
extern Task *g_effeUpdateTask;
extern uint32_t g_effeUpdateRequests;
extern EffeRegistryEntry g_effeEmitterRegistry[16];
extern EffeRegistryEntry g_effeFftRegistry[2];
#if SHENMUE_IS_S1
extern FftEffect *g_effeFftData[2];
#endif
#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
extern EffeRegistryEntry g_effeTerrainRegistry[2];
extern EffeRegistryEntry g_effeTextureRegistry[4];
#else
extern EffeTerrainTextureRegistry g_effeTerrainTextureRegistry;
#endif
extern EffeEmitterTransform g_effeEmitterTransforms[16];
extern int32_t g_effeScriptPaused;

void InitEffectTablesNative();
int32_t EFFE_AllocateEffectRegistry(int32_t mode, int32_t fftIndex, EffeRegistryCallback callback, void *argument, shen_name token);
void EFFE_StartEffectRegistry(int32_t mode, int32_t index);
void EFFE_TrialReservedRequest(uint32_t first, uint32_t second, float third, float fourth, uint32_t fifth);
void EFFE_EnqueueUpdateTask();
#if SHENMUE_IS_S1 && defined(SHENMUE_S1_SHC)
void EFFE_ReleaseUpdateTask();
int32_t EFFE_HasUpdateTask();
#endif
void EFFE_UpdateRegisteredEffects(TaskData *);
void EFFE_DrawRegisteredEmitters(void *);
void EFFE_SetScriptPaused(int32_t paused);
int32_t EFFE_SetEmitterTransform(int32_t index, const Vector3 *position, const Vector3 *offset, int32_t yaw);
void EFFE_InitializeTextureTasks();

#endif

#endif
