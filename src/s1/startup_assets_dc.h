#if !defined(__cplusplus) && !defined(SHENMUE_S1_STARTUP_ASSETS_DC_HPP)
#define SHENMUE_S1_STARTUP_ASSETS_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "common/types_dc.h"
#include "platform/dc/motion_file_dc.h"
#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

#define TASK_MAI ((shen_name)(SHEN_NAME4('M', 'A', 'I', ' ')))
#define TASK_MOTH ((shen_name)(SHEN_NAME4('M', 'O', 'T', 'H')))

struct FaceMotionStartupProgram {
    void *program;
    uint32_t keyRecordCount;
    void *eyeChannels;
    void *mouthChannels;
};

extern BaseMotionFile *g_baseMotionFile;
#if SHENMUE_IS_S1
extern SHEN_ARRAY(BaseMotionFile, 32, g_baseMotionFiles);
extern const uint32_t kBasePoseMotionIds[21];
extern int32_t g_basePoseMotionFrames;
extern int32_t g_basePoseRootEndMarker;
extern int32_t g_motionSoundCommandsEnabled;
#endif
extern uint32_t g_registeredMotionFileBytes;
#if SHENMUE_IS_S1
extern FaceMotionStartupProgram g_faceMotionPrograms[5];
extern void *g_FMOT;
extern void *g_YKBE;
extern void *g_hndb;
#else
extern FaceMotionStartupProgram g_faceMotionPrograms[4];
#endif
extern char g_faceDirectory[32];
void ReadMOTI();
void FACE_LoadStartupPrograms();
void InitializeAudioModule();
void PrepareBuiltInModels();
#if SHENMUE_IS_S1
void *LoadShadowMesh();
extern void *g_shadowMeshData;
void ReadDiscNumber();
extern void *g_pSCST;
void AllocateScenarioTalkData();
void AllocateLcdImageData();
void AllocateFMOTandYKBE();
void AllocateHandDatabase();
void InitBGDT();
extern void *g_BGDT;
extern int32_t g_actNumber;
#else
void LoadShadowMesh();
#endif
void SetupMoveShadow();
void InitializeCharacterControlFlags();

#endif

#endif
