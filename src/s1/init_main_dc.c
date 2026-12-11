#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/file_loader_dc.h"
#include "s1/font_dc.h"
#include "s1/startup_assets_dc.h"
#include "s1/hlib_dc.h"
#include "s1/task/scrl_dc.h"
#include <string.h>


void shenInitDefaultSettings();
void shenInitDefaultStats();
void shenInitDefaultCassetteInventory();
void InitializeCachedTextureSurfaces();
void TIME_InitializeTrialClock();

void *g_pFont = nullptr;
BaseMotionFile *g_baseMotionFile = nullptr;
uint32_t g_registeredMotionFileBytes = 0;
FaceMotionStartupProgram g_faceMotionPrograms[4] = {0};
char g_faceDirectory[32] = {0};

// @verified - d
void ReadMOTI() {
    const uint32_t *header;
    g_baseMotionFile = ((BaseMotionFile *)(HLib_AllocMemBlock(sizeof(BaseMotionFile), TASK_MOTH)));
    HLib_KeepMemBlockOnReset(g_baseMotionFile);
    g_baseMotionFile->handle = 0;
    g_baseMotionFile->previous = nullptr;
    g_baseMotionFile->next = nullptr;
    g_baseMotionFile->firstAnimation = 0;
    g_baseMotionFile->data = ReadLooseFile("motion", "motion.bin", SHEN_NAME(MOTI));
    HLib_KeepMemBlockOnReset(g_baseMotionFile->data);
    header = ((const uint32_t *)(g_baseMotionFile->data));
    g_baseMotionFile->endAnimation = ((uint16_t)(header[3]));
    g_baseMotionFile->dataSize = header[4];
    g_registeredMotionFileBytes = g_baseMotionFile->dataSize;
}

// @verified - d
void FACE_LoadStartupPrograms() {
    const char *const names[4] = {"TALK_S.BIN", "TALK_M.BIN", "TALK_B.BIN", "TALK_SS.BIN"};
    size_t index;
    strcpy(g_faceDirectory, "scene/80/model/face");
    for (index = 0; index < 4; ++index) {
        const uint32_t *header;
        const uint32_t bytes = ((uint32_t)(shenOpenFile(g_faceDirectory, names[index])));
        uint8_t *const program = ((uint8_t *)(HLib_AllocMemBlock(bytes, SHEN_NAME(FMOT))));
        (((TaskData *)(program)) - 1)->alignment |= 1;
        shenLoadFile(g_faceDirectory, names[index], program, bytes);
        header = ((const uint32_t *)(program));
        g_faceMotionPrograms[index].program = program;
        g_faceMotionPrograms[index].keyRecordCount = header[2];
        g_faceMotionPrograms[index].eyeChannels = program + header[0];
        g_faceMotionPrograms[index].mouthChannels = program + header[1];
    }
}

// @verified - d
void LoadFont(const char *name) {
    TrialFontStorage *const font = ((TrialFontStorage *)(g_pFont));
    if (!font->kanjiName[0] || SIMM_CompareNames(name, font->kanjiName)) {
        shenLoadFile("/font", name, font->kanji, 0x55c46);
        strcpy(font->kanjiName, name);
    }
}

// @verified - d
void LoadKanaFont(const char *name) {
    TrialFontStorage *const font = ((TrialFontStorage *)(g_pFont));
    if (!font->kanaName[0] || SIMM_CompareNames(name, font->kanaName)) {
        shenLoadFile("/font", name, font->kana, 0x1e20);
        strcpy(font->kanaName, name);
    }
}

// @verified - d
void LoadRyoFont(const char *name) {
    TrialFontStorage *const font = ((TrialFontStorage *)(g_pFont));
    if (!font->ryoName[0] || SIMM_CompareNames(name, font->ryoName)) {
        shenLoadFile("/font", name, font->ryo, 0x55c46);
        strcpy(font->ryoName, name);
    }
}

// @verified - d
void AllocFONTs() {
    TrialFontStorage *const font = ((TrialFontStorage *)(HLib_AllocMemBlock(sizeof(TrialFontStorage), SHEN_NAME(FONT))));
    (((TaskData *)(font)) - 1)->alignment |= 1;
    memset(font->kanjiName, 0, sizeof(font->kanjiName));
    memset(font->kanaName, 0, sizeof(font->kanaName));
    memset(font->ryoName, 0, sizeof(font->ryoName));
    font->kana = HLib_AllocMemBlock(0x1e20, SHEN_NAME(FONT));
    (((TaskData *)(font->kana)) - 1)->alignment |= 1;
    font->kanji = HLib_AllocMemBlock(0x55c46, SHEN_NAME(FONT));
    (((TaskData *)(font->kanji)) - 1)->alignment |= 1;
    font->ryo = HLib_AllocMemBlock(0x55c46, SHEN_NAME(FONT));
    (((TaskData *)(font->ryo)) - 1)->alignment |= 1;
    g_pFont = font;
    LoadFont("DC_KANJI.FON");
    LoadKanaFont("DC_KANA.FON");
    LoadRyoFont("RYOU.FON");
}



#endif
