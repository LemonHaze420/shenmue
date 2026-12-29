#include "shenmue_dc.h"
#include "s1/fight_pose_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/chrd_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/ctrl_dc.h"
#if SHENMUE_IS_S1
#include "s1/task/pack_retail_dc.h"
#endif
#include <stdio.h>
#include <string.h>

void FIGP_Allocate(Character *character) {
    FightPoseWork *const work = ((FightPoseWork *)(AllocateHeapMemoryMODL(character, SHEN_NAME_VALUE(COMPONENT_FIGP), sizeof(FightPoseWork), nullptr)));
    work->filename[0] = 0;
    work->figurePoseCallback = CHAR_SetFigurePoseCallback(character, FIGP_DrawMotionBlur);
}

#if SHENMUE_IS_DEMO

void FIGP_SetMode(Character *character, uint8_t mode) {
    FightPoseWork *const work = ((FightPoseWork *)(GetHeapMemoryForMODL(character, COMPONENT_FIGP)));
    if (work)
        work->mode = mode;
}

#endif

void FIGP_ConfigureBlur(Character *character, SHEN_CONST SceneTokenArgument *arguments, int32_t count) {
    const uint32_t *cursor;
    const uint32_t *end;
#if SHENMUE_IS_DEMO
    PackSlot *const reader = PACK_IsCharacterParseActive() ? PACK_GetActiveReader() : nullptr;
#endif
    FightPoseWork *const work = ((FightPoseWork *)(GetHeapMemoryForMODL(character, SHEN_NAME_VALUE(COMPONENT_FIGP))));
    cursor = arguments[0].source + 1;
    end = cursor + arguments[0].value.integer;
    while (cursor < end) {
        SceneToken token;
        cursor = CHRD_DecodeToken(&token, kFightBlurTokens, cursor);
        if (token.index == 0) {
            const char *const name = token.arguments[0].value.string;
#if SHENMUE_IS_S1
            LoadFightPoseBlurModel(work, name);
#else
            char directory[32];
            if (*name == '@') {
                strcpy(work->filename, name + 1);
                sprintf(directory, "scene/%02d/model", g_sceneId);
            } else if (*name == '$') {
                strcpy(work->filename, name + 1);
                sprintf(directory, "scene/%02d/%c%c%c%c", g_sceneId, ((int8_t)(g_areaId)), ((int8_t)(g_areaId >> 8U)), ((int8_t)(g_areaId >> 16U)),
                    ((int8_t)(g_areaId >> 24U)));
            } else {
                strcpy(work->filename, name);
                sprintf(directory, "model/chara");
            }
            work->pack = reader ? PACK_FindModel(reader, work->filename) : PAKF_LoadCharacterModel(directory, work->filename);
            work->model = MT5_CloneInstance(((Mt5Object *)(work->pack->model)));
#endif
            FIGP_SetDefaultTrail(character);
        }
    }
}

#if SHENMUE_IS_S1

void LoadFightPoseBlurModel(FightPoseWork *work, const char *filename) {
    PackSlot *reader;
    char directory[32];
    if (!strcmp(work->filename, filename))
        return;
    if (work->filename[0]) {
        HLib_FreeTaskDataDefault(((TaskData *)(work->pack)));
        work->pack = nullptr;
        work->model = nullptr;
    }
    if (PACK_IsCharacterParseActive())
        reader = PACK_GetActiveReader();
    else
        reader = nullptr;
    if (*filename == '@' || *filename == '$')
        strcpy(work->filename, filename + 1);
    else
        strcpy(work->filename, filename);

    sprintf(directory, "scene/%02d/model/chara", ((int)(g_sceneId)));
    if (reader) {
        if (LoadFileIntoHeapMem(reader, work->filename, SHEN_NAME4('C', 'H', 'R', 'M')))
            work->pack = PACK_FindCharacterModel(reader, work->filename);
        else
            work->pack = nullptr;
    }
    if (!work->pack)
        work->pack = PAKF_LoadCharacterModel(directory, work->filename);
    work->model = MT5_CloneInstance(((const Mt5Object *)(work->pack->model)));
}

#endif

#endif
