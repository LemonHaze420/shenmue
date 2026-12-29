#include "shenmue_dc.h"
#define SHENMUE_CHRD_OWNER
#include "s1/chrd_dc.h"
#undef SHENMUE_CHRD_OWNER

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/ctrl_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/task/mdlm_dc.h"
#include "s1/dynamic_map_dc.h"
#include "s1/collision_dc.h"
#include "s1/scene_memory_dc.h"
#include "s1/motion_tmnm_dc.h"
#include "s1/task/char_image_dc.h"
#include "s1/task/char_map_events_dc.h"
#include "s1/walk3d_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/model_loader_dc.h"

#include <stdio.h>
#include <string.h>
#include <strings.h>

#if SHENMUE_IS_DEMO
typedef CharacterNodePrefix SceneTransform;
#else
typedef CharacterIdTransform SceneTransform;
#endif

void SPLW_Allocate(Character *character);
void MOTM_Allocate(Character *character, int32_t commonMotion);
void hmdlNormalizeNodeCommandHeaders(Mt5Object *model);
void CHAR_SetMirrored(Character *character, int32_t enabled);
void navBindPlayerCharacter(Character *character);
void FIGP_Allocate(Character *character);
void FIGP_ConfigureBlur(Character *character, SHEN_CONST SceneTokenArgument *arguments, int32_t count);
void TEJO_Initialize();
void CLMD_Allocate(Character *character, uint8_t mode);
void OSAG_Allocate(Character *character);
void STEP_Allocate(Character *character, const char *surface, int32_t mode);
void VEHI_Allocate(Character *character);
void MHND_Initialize(Character *character);
void REFB_Allocate(Character *character, int32_t mode);
void CPCT_Allocate(Character *character);
void FLMW_Allocate(Character *character);
#if SHENMUE_IS_S1
void AllocFLMW(Character *character);
void LoadAndSetupFBGG(Character *character);
#endif
void VEND_Initialize(Character *character, int32_t variant);
void LAMP_Initialize(Character *character);
void GAME_Allocate(Character *character);
void CALE_Allocate(Character *character);
void TELM_Allocate(Character *character, int32_t variant);
void FACE_Allocate(Character *character, const char *name);
void HND_Allocate(Character *character, const char *left, const char *right, int32_t flags);
void KEYR_Allocate(Character *character);
void KNIF_Initialize(Character *character);
void VEHI_AllocateBicycle(Character *character);

int32_t CHRD_ParseEntry(CharacterEntryDefinition *definition, const SceneTokenArgument *arguments, int32_t unused2, uint32_t entry) {
    const uint32_t *end;
    const uint32_t *cursor;
    if (arguments[0].value.number != ((float)(entry)))
        return 0;
    cursor = arguments[1].source + 1;
    end = cursor + arguments[1].value.integer;
    while (cursor < end) {
        const uint32_t *const previous = cursor;
        cursor = CHRD_ParseAttribute(&definition->transform, &definition->flags, previous);
        if (cursor == previous) {
            SceneToken token;
            cursor = CHRD_DecodeToken(&token, kCharacterEntryTokens, previous);
            switch (token.index) {
            case 0:
                definition->characterFlags = token;
                break;
            case 1:
                definition->group = token;
                break;
            case 2:
                definition->commonMotion = token;
                break;
            }
        }
    }
    return 1;
}

void CHRD_ApplyCharacterFlags(Character *character, const SceneTokenArgument *arguments, int32_t count) {
    int32_t index;
    for (index = 0; index < count; ++index) {
        if (!strcasecmp(arguments[index].value.string, "DISP"))
            CHAR_SetMotionFlags(character, 3, 1);
        else if (!strcasecmp(arguments[index].value.string, "KILL"))
            CHAR_RequestRetirement(character, 1);
        else if (!strcasecmp(arguments[index].value.string, "MAPEV"))
            MEVW_SetMapEventsEnabled(character, 1);
        else if (!strcasecmp(arguments[index].value.string, "NOMAPEV"))
#if SHENMUE_IS_DEMO
            CHAR_SetComponentActive(character, COMPONENT_MEVW, 0);
#else
            CHAR_SetComponentActive(character, SHEN_NAME_VALUE(COMPONENT_MEVW), 0);
#endif
        else if (!strcasecmp(arguments[index].value.string, "NOCLIPPER"))
#if SHENMUE_IS_DEMO
            CHAR_SetComponentActive(character, COMPONENT_CLIP, 0);
#else
            CHAR_SetComponentActive(character, SHEN_NAME_VALUE(COMPONENT_CLIP), 0);
#endif
        else if (!strcasecmp(arguments[index].value.string, "NOIMGMODULE"))
#if SHENMUE_IS_DEMO
            CHAR_SetComponentActive(character, COMPONENT_IMGM, 0);
#else
            CHAR_SetComponentActive(character, SHEN_NAME_VALUE(COMPONENT_IMGM), 0);
#endif
        else if (!strcasecmp(arguments[index].value.string, "SLEEP")) {
#if SHENMUE_IS_DEMO
            SetCharacterVisibility(character, 0);
#else
            CHAR_SetVisibilityEnabled(character, 0);
#endif
            HLib_DelayTask(CHAR_GetOwnerTask(character), 0);
        } else if (!strcasecmp(arguments[index].value.string, "NOTMIRRORED"))
            CHAR_SetMirrored(character, 0);
    }
}

#pragma inline(CHRD_SetPosition)
static void CHRD_SetPosition(SceneTransform *t, Vector3 p) {
#if SHENMUE_IS_DEMO
    t->localPosition = p;
#else
    t->node.position = p;
#endif
}

#if SHENMUE_IS_S1
void CHRD_EnableMapEventsFromFlags(Character *character, const SceneTokenArgument *arguments, int32_t count) {
    int32_t index;
    for (index = 0; index < count; ++index) {
        if (!strcasecmp(arguments[index].value.string, "MAPEV")) {
            MEVW_Allocate(character);
            MEVW_SetMapEventsEnabled(character, 1);
        }
    }
}

#endif
#pragma inline(CHRD_SetRotation)
static void CHRD_SetRotation(SceneTransform *t, const Vector3i *r) {
#if SHENMUE_IS_DEMO
    t->localRotation.x = r->x;
    t->localRotation.y = r->y;
    t->localRotation.z = r->z;
#else
    t->node.rotation.x = r->x;
    t->node.rotation.y = r->y;
    t->node.rotation.z = r->z;
#endif
}

void CHRD_ApplyCharacterDefinition(Character *character, const uint32_t *data, uint32_t words, uint32_t entry, shen_name group) {
    const uint32_t *cursor;
    const uint32_t *end;
    SceneTransform *destination;
    const uint32_t *next;
    int32_t index;
    SceneToken token;
    CharacterEntryDefinition selected;
    CharacterEntryDefinition base;
    SceneToken *const definitions = ((SceneToken *)(AllocateSceneTransient(kCharacterDefinitionTokenCount * sizeof(SceneToken))));
    for (index = 0; index < kCharacterDefinitionTokenCount; ++index)
        definitions[index].record = nullptr;
    base.flags = 0;
    base.characterFlags.record = nullptr;
#if SHENMUE_IS_DEMO
    base.transform.transformLink = nullptr;
    base.transform.localPosition.x = base.transform.localPosition.y = base.transform.localPosition.z = 0.0f;
    base.transform.localRotation.x = base.transform.localRotation.y = base.transform.localRotation.z = 0;
    base.transform.layer = 0;
    base.transform.mapQuery = nullptr;
#else
    base.transform.node.child = nullptr;
    base.transform.node.position.x = base.transform.node.position.y = base.transform.node.position.z = 0.0f;
    {
        Vector3i *const angles = &base.transform.node.rotation;
        angles->x = angles->y = angles->z = 0;
    }
    base.transform.layer = 0;
    base.transform.collisionData = nullptr;
#endif
    selected.flags = 0;
    selected.characterFlags.record = nullptr;
    selected.group.record = nullptr;
    selected.commonMotion.record = nullptr;
#if SHENMUE_IS_DEMO
    selected.transform.transformLink = nullptr;
    selected.transform.localPosition.x = selected.transform.localPosition.y = selected.transform.localPosition.z = 0.0f;
    selected.transform.localRotation.x = selected.transform.localRotation.y = selected.transform.localRotation.z = 0;
    selected.transform.layer = 0;
    selected.transform.mapQuery = nullptr;
#else
    selected.transform.node.child = nullptr;
    selected.transform.node.position.x = selected.transform.node.position.y = selected.transform.node.position.z = 0.0f;
    selected.transform.node.rotation.x = selected.transform.node.rotation.y = selected.transform.node.rotation.z = 0;
    selected.transform.layer = 0;
    selected.transform.collisionData = nullptr;
#endif
    cursor = data;
    end = data + words;
    while (cursor < end) {
        next = CHRD_ParseAttribute(&base.transform, &base.flags, cursor);
        if (next == cursor) {
            next = CHRD_DecodeToken(&token, kCharacterDefinitionTokens, cursor);
            if (token.index == 2)
                CHRD_ParseEntry(&selected, token.arguments, token.count, entry);
            else if (token.index >= 0 && token.index < kCharacterDefinitionTokenCount)
                definitions[token.index] = token;
        }
        cursor = next;
    }
#if SHENMUE_IS_DEMO
    destination = CHAR_GetTransformNode(character);
#else
    destination = ((SceneTransform *)(CHAR_GetTransformNode(character)));
#endif
    *destination = base.transform;
    if (selected.characterFlags.record)
        definitions[3] = selected.characterFlags;
    if (selected.group.record)
        definitions[21] = selected.group;
    if (selected.commonMotion.record)
        definitions[31] = selected.commonMotion;
    if (selected.flags & 1U)
#if SHENMUE_IS_DEMO
        CHRD_SetPosition(destination, selected.transform.localPosition);
#else
        CHRD_SetPosition(destination, selected.transform.node.position);
#endif
    if (selected.flags & 2U) {
        Vector3i rotation;
#if SHENMUE_IS_DEMO
        rotation = selected.transform.localRotation;
#else
        rotation = selected.transform.node.rotation;
#endif
        CHRD_SetRotation(destination, &rotation);
    }
    if (selected.flags & 4U)
        destination->layer = selected.transform.layer;
    if (selected.flags & 8U)
#if SHENMUE_IS_DEMO
        destination->transformLink = selected.transform.transformLink;
#else
        destination->node.child = selected.transform.node.child;
#endif
    if (selected.flags & 0x10U)
#if SHENMUE_IS_DEMO
        destination->mapQuery = selected.transform.mapQuery;
#else
        destination->collisionData = selected.transform.collisionData;
#endif
    if (definitions[1].record) {
        IMGM_Allocate(character);
        IMGM_ApplyDefinition(character, ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->modelLoaderTask, definitions[1].arguments,
                             definitions[1].count);
    }
    if (definitions[22].record) {
        CHAR_SetDefaultShadow(character);
        MOTM_Allocate(character, definitions[31].record ? 1 : 0);
    } else {
        CHAR_SetDefaultShadow(character);
        CHAR_SetShadowEnabled(character, 1);
        if (definitions[17].record)
            CHAR_SetShadowEnabled(character, 0);
        if (definitions[16].record) {
            CHRD_ApplyShadow(character, definitions[16].arguments, definitions[16].count);
        }
#if SHENMUE_IS_DEMO
        if (!definitions[5].record && !definitions[9].record && character->attachmentControl)
            hmdlNormalizeNodeCommandHeaders(((Mt5Object *)(character->attachmentControl)));
#else
        if (!definitions[5].record && !definitions[9].record && !definitions[51].record && character->model)
            hmdlNormalizeNodeCommandHeaders(((Mt5Object *)(character->model)));
#endif
        if (definitions[5].record) {
            int32_t cloth;
            void CLIP_Allocate(Character *);
#if SHENMUE_IS_S1
            if (definitions[0].record)
                CPCT_Allocate(character);
#else
            SPLW_Allocate(character);
#endif
            MOTM_Allocate(character, definitions[31].record ? 1 : 0);
            CLIP_Allocate(character);
            if (definitions[7].record)
                PTMV_Allocate(character);
            if (definitions[36].record)
                PTTM_Allocate(character);
            if (definitions[20].record) {
                FIGP_Allocate(character);
                FIGP_ConfigureBlur(character, definitions[20].arguments, definitions[20].count);
            }
            if (definitions[25].record)
                TEJO_Initialize();
            cloth = 0;
            if (definitions[26].record && definitions[26].count > 0) {
                cloth = (uint8_t)(int32_t)definitions[26].arguments[0].value.number;
                if (!strcasecmp(definitions[26].arguments[0].value.string, "OFF"))
                    cloth = -1;
            }
            if (cloth >= 0)
                CLMD_Allocate(character, cloth);
            OSAG_Allocate(character);
            if (definitions[29].record) {
                int32_t mode = 0;
                if (definitions[29].count == 2)
                    mode = (int32_t)definitions[29].arguments[1].value.number;
                STEP_Allocate(character, definitions[29].arguments[0].value.string, mode);
            }
            if (definitions[39].record)
                BONE_Allocate(character, definitions[39].arguments[0].value.string);
            if (definitions[38].record)
                VEHI_Allocate(character);
            if (definitions[42].record)
                PATW_Allocate(character);
            MHND_Initialize(character);
            REFB_Allocate(character, definitions[33].record ? 1 : 2);
#if SHENMUE_IS_DEMO
            MEVW_Allocate(character);
            MEVW_SetMapEventsEnabled(character, 0);
#endif
            if (definitions[0].record) {
#if SHENMUE_IS_DEMO
                CPCT_Allocate(character);
#endif
                MOTM_SetActive(character, 1);
#if SHENMUE_IS_DEMO
                MEVW_SetMapEventsEnabled(character, 1);
#endif
                CHAR_SetDrawCallback(character, MOTM_DrawPlayerHuman);
            } else {
                CPAM_Allocate(character);
            }
#if SHENMUE_IS_S1
            {
                CharacterFlags *flags = &character->flags;
                flags->value |= 0x400U;
            }
#endif
        } else if (definitions[6].record) {
            FIXO_Allocate(character);
            if (definitions[37].record)
#if SHENMUE_IS_DEMO
                CHAR_SetDrawCallback(character, MT5_DrawTransparent);
#else
                CHAR_SetDrawCallback(character, CharacterHandler_AlphaDraw);
            if (definitions[47].record)
                CPAM_Allocate(character);
#endif
            if (definitions[43].record) {
                VEND_Initialize(character, ((int32_t)(definitions[43].arguments[0].value.number)));
            }
            if (definitions[48].record)
                LAMP_Initialize(character);
            if (definitions[49].record)
                GAME_Allocate(character);
            if (definitions[33].record)
                REFB_Allocate(character, 6);
            if (definitions[50].record)
                CALE_Allocate(character);
        } else if (definitions[14].record) {
#if SHENMUE_IS_S1
            AllocFLMW(character);
#else
            FLMW_Allocate(character);
#endif
        }
        if (definitions[23].record) {
            void CASD_Allocate(Character *);
            CASD_Allocate(character);
        }
        if (definitions[24].record) {
            void CAST_Allocate(Character *);
            CAST_Allocate(character);
        }
        if (definitions[28].record)
            TELM_Allocate(character, definitions[28].count >= 1 && definitions[28].arguments[0].type == SceneNumber
                                         ? ((int32_t)(definitions[28].arguments[0].value.number)) : 0);
        if (definitions[46].record)
            CLOK_Allocate(character, definitions[46].count >= 1 ? ((int32_t)(definitions[46].arguments[0].value.number)) : 0);
        if (!definitions[12].record) {
            CCOW_Allocate(character);
            if (definitions[4].record)
                CCOW_ApplyDefinition(character, definitions[4].arguments, definitions[4].count);
            else
                CCOW_ApplyDefaultDefinition(character);
        }
        if (definitions[8].record)
            FACE_Allocate(character, definitions[8].arguments[0].value.string);
        if (definitions[9].record) {
            int32_t handFlags;
            if (definitions[9].count == 3)
                handFlags = (int32_t)definitions[9].arguments[2].value.number;
            else
                handFlags = 0;
            HND_Allocate(character, definitions[9].arguments[0].value.string, definitions[9].arguments[1].value.string, handFlags);
        }
        if (definitions[10].record) {

        }
        if (definitions[11].record)
            CHAR_SetClipAngle(character, definitions[11].arguments[0].value.number);
        if (definitions[13].record)
            LNWK_Allocate(character);
        if (definitions[30].record)
            W3DW_Allocate(character);
        if (definitions[19].record)
            KEYR_Allocate(character);
        if (definitions[27].record)
            TMNM_Allocate(character);
#if SHENMUE_IS_S1
        if (definitions[0].record)
            navBindPlayerCharacter(character);
#endif
    }
    if (definitions[15].record) {
        if (!strcasecmp(definitions[15].arguments[0].value.string, "NONE"))
            MOTM_SetPoseEvaluationStage(character, 0);
        else if (!strcasecmp(definitions[15].arguments[0].value.string, "LOW"))
            MOTM_SetPoseEvaluationStage(character, 1);
        else if (!strcasecmp(definitions[15].arguments[0].value.string, "HIGH"))
            MOTM_SetPoseEvaluationStage(character, 2);
        else
            MOTM_SetPoseEvaluationStage(character, 3);
    }
    if (definitions[35].record)
        KNIF_Initialize(character);
    if (definitions[41].record)
#if SHENMUE_IS_S1
        LoadAndSetupFBGG(character);
#else
        VEHI_AllocateBicycle(character);
#endif
#if SHENMUE_IS_S1
    if (definitions[0].record) {
        MEVW_Allocate(character);
        MEVW_SetMapEventsEnabled(character, 1);
    } else if (definitions[3].record) {
        CHRD_EnableMapEventsFromFlags(character, definitions[3].arguments, definitions[3].count);
    }
#endif
    if (definitions[3].record)
        CHRD_ApplyCharacterFlags(character, definitions[3].arguments, definitions[3].count);
    if (definitions[21].record) {
        switch (definitions[21].arguments[0].type) {
        case SceneInteger:
            CHAR_SetGroup(character, definitions[21].arguments[0].value.integer);
            break;
        case SceneString: {
            char name[4];
            name[0] = definitions[21].arguments[0].value.string[0];
            name[1] = definitions[21].arguments[0].value.string[1];
            name[2] = definitions[21].arguments[0].value.string[2];
            name[3] = definitions[21].arguments[0].value.string[3];
            CHAR_SetGroup(character, *(uint32_t *)name);
            break;
        }
        }
    } else
        CHAR_SetGroup(character, SHEN_NAME_VALUE(group));
    ReleaseSceneTransient(definitions);
}

void CHRD_ParseCharacter(const SceneTokenArgument *arguments, int32_t count, uint32_t entry, shen_name token) {
    int32_t index;
    int32_t priority = 2;
    bool hasId = false;
    uint32_t id;
    Character *character = nullptr;
    for (index = 0; index < count; ++index) {
        const SceneTokenArgument *argument = &(arguments[index]);
        switch (argument->type) {
        case SceneInteger:
            id = argument->value.integer;
            hasId = true;
            break;
        case SceneNumber:
            priority = ((int32_t)(argument->value.number));
            break;
        case SceneString:
            if (!strcasecmp(argument->value.string, "HIGH"))
                priority = 1;
            else if (!strcasecmp(argument->value.string, "LOW"))
                priority = 3;
            break;
        case SceneBlock:
            if (hasId) {
                const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
                character = CHID_Find(control->scenarioTask, id);
            }
            if (!character) {
                character = CHAR_AddMapCharacter(priority);
                if (hasId) {
                    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
                    CHID_Init(control->scenarioTask, id, character);
                }
            }
            CHRD_ApplyCharacterDefinition(character, argument->source + 1, argument->value.integer, entry, token);
            break;
        }
    }
    if (!character) {
        character = CHAR_AddMapCharacter(priority);
        if (hasId) {
            const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
            CHID_Init(control->scenarioTask, id, character);
        }
    }
}

void CHRD_ParseLocalPosition(const SceneTokenArgument *arguments) {
    const uint32_t *cursor;
    const uint32_t *end;
    uint32_t flags;
#if SHENMUE_IS_DEMO
    SceneTransform *const node = CHRD_GetLocalPosition(((int16_t)(((int32_t)(arguments[0].value.number)))));
#else
    SceneTransform *const node = CHRD_GetLocalPosition((int32_t)arguments[0].value.number);
#endif
    cursor = arguments[1].source + 1;
    end = cursor + arguments[1].value.integer;
    while (cursor < end)
        cursor = CHRD_ParseAttribute(node, &flags, cursor);
}

void CHRT_Parse(void *data, uint32_t entry, shen_name token) {
    const uint32_t *cursor = ((const uint32_t *)(data)) + 2;
    const uint32_t *const end = ((const uint32_t *)(((const SHEN_BYTE *)(data)) + ((uint32_t *)(data))[1]));
#if SHENMUE_IS_S1
    if (!PACK_IsCharacterParseActive()) {
        const uint32_t *preload;
        MDLM_BeginModelPreload();
        preload = cursor;
        while (preload < end) {
            SceneToken command;
            preload = CHRD_DecodeToken(&command, kCharacterDocumentTokens, preload);
            if (command.index == 1) {
                const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
#if defined(SHENMUE_S1_SHC)
                MDLM_ParseDefinition(control->modelLoaderTask, command.arguments, command.count, entry);
#else
                MDLM_ParseDefinition(control->modelLoaderTask, command.arguments, entry);
#endif
            }
        }
        MDLM_FinishModelPreload();
    }
#endif
    while (cursor < end) {
        SceneToken command;
        cursor = CHRD_DecodeToken(&command, kCharacterDocumentTokens, cursor);
        if (command.index == 0) {
            CHRD_ParseCharacter(command.arguments, command.count, entry, token);
        } else if (command.index == 1) {
#if SHENMUE_IS_S1
            if (PACK_IsCharacterParseActive()) {
                const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
#if defined(SHENMUE_S1_SHC)
                MDLM_ParseDefinition(control->modelLoaderTask, command.arguments, command.count, entry);
#else
                MDLM_ParseDefinition(control->modelLoaderTask, command.arguments, entry);
#endif
            }
#else
            const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
            MDLM_ParseDefinition(control->modelLoaderTask, command.arguments, command.count, entry);
#endif
        } else if (command.index == 2) {
            CHRD_ParseLocalPosition(command.arguments);
        }
    }
}

const uint32_t *CHRD_DecodeToken(SceneToken *token, const char *const *names, const uint32_t *cursor) {
    const char *name;
    uint32_t types;

#if SHENMUE_IS_DEMO
    int32_t count;
    token->record = cursor;
    name = ((const char *)(((const SHEN_BYTE *)(cursor)) + cursor[0]));
    types = cursor[1];
    token->index = 0;
    while (names[token->index] && strcasecmp(name, names[token->index]))
        ++token->index;
    cursor += 2;
    count = 0;
    for (; types; types >>= 3, ++count) {
        SceneTokenArgument *argument = &(token->arguments[count]);
        argument->source = cursor;
        switch (types & 7U) {
        case SceneNumber:
            argument->type = SceneNumber;
            argument->value.integer = *cursor++;
            break;
        case SceneInteger:
            argument->type = SceneInteger;
            argument->value.integer = *cursor++;
            break;
        case SceneString:
            argument->type = SceneString;
            argument->value.string = ((const char *)(((const SHEN_BYTE *)(cursor)) + *cursor));
            ++cursor;
            break;
        case SceneBlock:
            argument->type = SceneBlock;
            argument->value.integer = *cursor;
            cursor += argument->value.integer + 1U;
            break;
        }
    }
#else
    int32_t index;
    int32_t count;
    SceneTokenArgument *argument;
    name = ((const char *)(cursor));
    token->record = cursor;
    name += *cursor++;
    types = *cursor++;
    for (index = 0; *names; ++names, ++index)
        if (!strcasecmp(name, *names))
            break;
    token->index = index;
    argument = token->arguments;
    for (count = 0; types; types >>= 3, ++argument, ++count) {
        argument->source = cursor;
        switch (types & 7U) {
        case SceneNumber:
            argument->type = SceneNumber;
            argument->value.number = *((const float *)(cursor++));
            break;
        case SceneInteger:
            argument->type = SceneInteger;
            argument->value.integer = *cursor++;
            break;
        case SceneString:
            argument->type = SceneString;
            argument->value.string = ((const char *)(cursor));
            argument->value.string += *cursor++;
            break;
        case SceneBlock: {
            uint32_t words;
            argument->type = SceneBlock;
            words = *cursor++;
            cursor += words;
            argument->value.integer = words;
            break;
        }
        }
    }
#endif

    token->count = count;
    return cursor;
}

void *CHRD_FindCollisionBinding(shen_name name) {
    const MapCollisionBinding *binding = ((const MapCollisionBinding *)(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->mapQueryRuntimeTable));
    if (binding) {
        while (SHEN_NAME_VALUE(binding->name)) {
            if (binding->name == name)
                return binding->query;
            ++binding;
        }
    }
    return nullptr;
}

const uint32_t *CHRD_ParseAttribute(SceneTransform *node, uint32_t *flags, const uint32_t *cursor) {
    SceneToken token;
    const uint32_t *const next = CHRD_DecodeToken(&token, kCharacterAttributeTokens, cursor);
    const SceneTokenArgument *const arguments = token.arguments;
    switch (token.index) {
    case 0:
#if SHENMUE_IS_DEMO
        {
    struct Vector3 initialValue0 = {0};
    initialValue0.x = arguments[0].value.number;
    initialValue0.y = arguments[1].value.number;
    initialValue0.z = arguments[2].value.number;
    node->localPosition = initialValue0;
}
#else
        node->node.position.x = arguments[0].value.number;
        node->node.position.y = arguments[1].value.number;
        node->node.position.z = arguments[2].value.number;
#endif
        *flags |= 1U;
        break;
    case 1: {
#if SHENMUE_IS_DEMO
        Vector3i *rotation = &(node->localRotation);
#else
        Vector3i *rotation = &(node->node.rotation);
#endif
        if (token.count == 1) {
            rotation->y = ((uint32_t)(((int32_t)((arguments[0].value.number * 8192.0f) / 45.0f)))) & 0xffffU;
        } else {
#if SHENMUE_IS_S1
            rotation->x = ((uint32_t)(((int32_t)((arguments[0].value.number * 8192.0f) / 45.0f)))) & 0xffffU;
            rotation->y = ((uint32_t)(((int32_t)((arguments[1].value.number * 8192.0f) / 45.0f)))) & 0xffffU;
            rotation->z = ((uint32_t)(((int32_t)((arguments[2].value.number * 8192.0f) / 45.0f)))) & 0xffffU;
#else
            int32_t axis;
            for (axis = 0; axis < 3; ++axis)
                (&rotation->x)[axis] = ((uint32_t)(((int32_t)((arguments[axis].value.number * 8192.0f) / 45.0f)))) & 0xffffU;
#endif
        }
        *flags |= 2U;
        break;
    }
    case 2:
        node->layer = ((int32_t)(arguments[0].value.number));
        *flags |= 4U;
        break;
    case 3:
        if (arguments[0].type == SceneNumber) {
#if SHENMUE_IS_DEMO
            node->transformLink = CHRD_GetLocalPosition(((int16_t)(((int32_t)(arguments[0].value.number)))));
#else
            node->node.child = &CHRD_GetLocalPosition(((int16_t)(((int32_t)(arguments[0].value.number)))))->node;
#endif
        } else {
            const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
#if SHENMUE_IS_DEMO
            node->transformLink = CHAR_GetTransformNode(CHID_Find(control->scenarioTask, arguments[0].value.integer));
#else
            node->node.child = CHAR_GetTransformNode(CHID_Find(control->scenarioTask, arguments[0].value.integer));
#endif
        }
        *flags |= 8U;
        break;
    case 4: {
#if SHENMUE_IS_S1
        char name[4];
        if (arguments[0].type == SceneString) {
            name[0] = arguments[0].value.string[0];
            name[1] = arguments[0].value.string[1];
            name[2] = arguments[0].value.string[2];
            name[3] = arguments[0].value.string[3];
        } else {
            *((uint32_t *)(name)) = arguments[0].value.integer;
        }
        node->collisionData = CHRD_FindCollisionBinding(*((const shen_name *)(name)));
#else
        shen_name name;
        if (arguments[0].type == SceneString) {
            SHEN_NAME_VALUE(name) = *((const uint32_t *)(arguments[0].value.string));
        } else {
            SHEN_NAME_VALUE(name) = arguments[0].value.integer;
        }
#endif
#if !SHENMUE_IS_S1
        node->mapQuery = CHRD_FindCollisionBinding(name);
#endif
        *flags |= 0x10U;
        break;
    }
    default:
        return cursor;
    }
    return next;
}

#endif
