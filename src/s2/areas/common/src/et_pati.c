#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/common/et_pati.h"

#define PATI_NAIL_MAGIC SHEN_NAME4('N', 'A', 'I', 'L')

double atof(const char *text);
unsigned int strlen(const char *text);

const PatiGameType patiGameTypes[] = {
    {"IPPA", 1, 0, 1, 1, 0, "PCKTM01G"},
    {"MAR1", 2, 0, 3, 1, 2, "PCKTM02G"},
    {"PAR3", 3, 0, 3, 3, 0, "PCKTM03G"},
    {"PAR4", 4, 0, 4, 4, 0, "PCKTM04G"},
    {"TAK2", 5, 0, 3, 2, 1, "PCKTM01G"},
    {"COUN", 6, 0, 3, 3, 2, "PCKTM02G"},
    {"VERS", 7, 0, 3, 3, 3, "PCKTM01G"},
    {"VSJB", 8, 0, 3, 3, 3, "PCKTM01G"},
    {"", 1, 0, 1, 1, 0, "PCKTM01G"},
};
const PatiGameOption patiGameOptions[] = {
    {"NORM", 0, 0, 1.0f},
    {"DBUP", 1, 0, 1.0f},
    {"DBSP", 2, 0, 1.0f},
    {"DETH", 3, 0, 1.0f},
    {"KEIH", 7, 0, 1.0f},
    {"CAR3", 4, 0, 1.0f},
    {"CENT", 8, 0, 1.0f},
    {"BIG0", 6, 0, 8.0f},
    {"", 0, 0, 1.0f},
};
const PatiPrize patiPrizes[] = {
    {32, {0}, 0, "PCKAM00G", 0},
    {42, {0}, 1, "PCKAM01G", 0},
    {38, {0}, 2, "PCKAM02G", 0},
    {65, {0}, 4000, "PCKCMVAG", 1},
    {66, {0}, 4002, "PCKCMVBG", 1},
    {67, {0}, 4004, "PCKCMVCG", 1},
    {68, {0}, 4006, "PCKCMVDG", 1},
    {69, {0}, 4008, "PCKCMVEG", 1},
    {70, {0}, 4010, "PCKCMVFG", 1},
    {71, {0}, 4012, "PCKCMVGG", 1},
    {72, {0}, 4014, "PCKCMVHG", 1},
    {73, {0}, 4016, "PCKCMVIG", 2},
    {74, {0}, 4017, "PCKCMVJG", 2},
    {75, {0}, 4024, "PCKCMKAG", 1},
    {76, {0}, 4026, "PCKCMKBG", 1},
    {77, {0}, 4028, "PCKCMKCG", 1},
    {78, {0}, 4030, "PCKCMKDG", 1},
    {79, {0}, 4032, "PCKCMKEG", 1},
    {80, {0}, 4034, "PCKCMKFG", 1},
    {81, {0}, 4036, "PCKCMKGG", 1},
    {82, {0}, 4038, "PCKCMKHG", 1},
    {83, {0}, 4040, "PCKCMKIG", 1},
    {84, {0}, 4042, "PCKCMKJG", 1},
    {85, {0}, 4044, "PCKCMKKG", 2},
    {86, {0}, 4045, "PCKCMKLG", 2},
    {87, {0}, 4065, "PCKCMGAG", 2},
    {88, {0}, 4066, "PCKCMGBG", 2},
    {89, {0}, 4068, "PCKCMGCG", 3},
    {90, {0}, 4069, "PCKCMGDG", 3},
    {48, {0}, 4070, "PCKCMGEG", 3},
    {49, {0}, 4071, "PCKCMGFG", 1},
    {50, {0}, 4150, "PCKCMGGG", 1},
    {51, {0}, 4165, "PCKCMOAG", 3},
    {52, {0}, 4166, "PCKCMOBG", 3},
    {53, {0}, 4167, "PCKCMOCG", 3},
    {54, {0}, 3021, "PCKCMMKG", 2},
    {55, {0}, 3022, "PCKCMMKG", 2},
    {56, {0}, 4017, "PCKCMVJG", 2},
    {0, {0}, 0, "PCKAM00G", 0},
};
const float patiPrizeX[][10] = {
    {-0.225f, -0.075f, 0.075f, 0.225f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
    {-0.24f, -0.12f, 0.0f, 0.12f, 0.24f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
    {-0.25f, -0.15f, -0.05f, 0.05f, 0.15f, 0.25f, 0.0f, 0.0f, 0.0f, 0.0f},
    {-0.257f, -0.172f, -0.086f, 0.0f, 0.086f, 0.172f, 0.257f, 0.0f, 0.0f, 0.0f},
    {-0.2625f, -0.1875f, -0.1125f, -0.0375f, 0.0375f, 0.1125f, 0.1875f, 0.2625f, 0.0f, 0.0f},
    {-0.264f, -0.198f, -0.132f, -0.066f, 0.0f, 0.066f, 0.132f, 0.198f, 0.264f, 0.0f},
    {-0.27f, -0.21f, -0.1515f, -0.09f, -0.03f, 0.03f, 0.09f, 0.15f, 0.21f, 0.27f},
};
const float patiPrizeSeparatorX[][10] = {
    {-0.1525f, -0.0025f, 0.14750001f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
    {-0.1825f, -0.0625f, 0.057499997f, 0.17750001f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
    {-0.2025f, -0.1025f, -0.0025f, 0.097500004f, 0.1975f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
    {-0.2165f, -0.13149999f, -0.045500003f, 0.0405f, 0.1265f, 0.2115f, 0.0f, 0.0f, 0.0f, 0.0f},
    {-0.22749999f, -0.1525f, -0.0775f, -0.0025f, 0.072500005f, 0.14750001f, 0.2225f, 0.0f, 0.0f, 0.0f},
    {-0.2335f, -0.1675f, -0.1015f, -0.0355f, 0.0305f, 0.0965f, 0.16250001f, 0.22850001f, 0.0f, 0.0f},
    {-0.24249999f, -0.1825f, -0.122499995f, -0.0625f, -0.0025f, 0.057499997f, 0.1175f, 0.17750001f, 0.2375f, 0.0f},
};
const float patiPocketPositions[][2] = {
    {-0.15f, 1.0f},
    {0.0f, 1.0f},
    {0.15f, 1.0f},
    {-0.15f, 0.5f},
    {0.0f, 0.5f},
    {0.15f, 0.5f},
};

void InitializePatiNails(PatiNailData *data)
{
    int i;
    for (i = 0; i < PATI_NAIL_CAPACITY; i++) {
        data->nails[i].position.x = 0.0f;
        data->nails[i].position.y = -1.0f;
        data->nails[i].position.z = 0.0f;
        data->nails[i].rotation.x = 0;
        data->nails[i].rotation.y = 0;
        data->nails[i].rotation.z = 0;
        data->nails[i].scale.x = 1.0f;
        data->nails[i].scale.y = 1.0f;
        data->nails[i].scale.z = 1.0f;
    }
}

int ParsePatiNailFile(PatiNailData *data, const char *resource)
{
    int *destination;
    int *source;
    int words, i;
    short x, y;
#if defined(SHENMUE_EVENT_SIZE_OPTIMIZED)
    {
#else
    do {
#endif
        FTBL.EV_NPC_NewLoadSw_0(0);
        FTBL.EV_pakUtils(PAK_TASK, PAK_LOAD_NAMED, "PATI", 0, 0);
        if (strlen(resource) < 8) {
            source = (int *)FTBL.FindChunkInCurrentMapInfo(resource);
            words = *source++ / 4;
        } else {
            source = (int *)FTBL.LoadCurrentPakBinary(resource);
            words = FTBL.GetCurrentPakBinarySize(resource) / 4;
        }
        destination = (int *)data;
#if defined(SHENMUE_EVENT_SIZE_OPTIMIZED)
    }
#else
    } while (0);
#endif
    if (!source) {
        FTBL.DebugLogToFileRemoved("Can't get PATI pak\n");
        FTBL.EventAssertNullsub(__FILE__, 302);
    }
    if (*source != PATI_NAIL_MAGIC) {
        FTBL.DebugLogToFileRemoved("OLD FORMAT [%8x]\n", *source);
        for (i = 0; i < words; i++)
            *destination++ = *source++;
        return words;
    }
    FTBL.DebugLogToFileRemoved("NEW FORMAT [%8x]\n", *source++);
    for (i = 0; i < words - 1; i++) {
        x = ((short *)source)[0];
        y = ((short *)source)[1];
        source++;
        data->nails[i].position.x = x * 0.0005f;
        data->nails[i].position.y = y * 0.0005f;
    }
    return (words - 1) * sizeof(PatiNailNode) + 52;
}

void InitializePatiPlacementNode(PatiPlacementNode *node)
{
    node->type = 152;
    node->flags = 0;
    node->position.x = node->position.y = node->position.z = 0.0f;
    node->rotation.x = node->rotation.y = node->rotation.z = 0;
    node->scale.x = node->scale.y = node->scale.z = 1.0f;
    node->mesh = 0;
    node->parent = 0;
    node->sibling = 0;
    node->child = 0;
    node->transform = 0;
    node->reserved3c = 0;
}

float PatiAtof(const char *text)
{
    return atof(text);
}

#define PATI_COPY(field, count) \
    for (i = 0; i < (count); i++) \
        (field)[i] = *cursor++; \
    (field)[i] = 0
#define PATI_EXPECT(separator, line) \
    if (*cursor++ != (separator)) \
        FTBL.EventAssertNullsub(__FILE__, line)
#define PATI_TEXT(field, maximum, separator) \
    i = 0; \
    if (*cursor != (separator)) \
        do { \
            (field)[i++] = *cursor++; \
            if (i > (maximum)) \
                break; \
        } while (*cursor != (separator)); \
    (field)[i] = 0
#define PATI_NUMBER(line) \
    PATI_TEXT(text, 254, ','); \
    PATI_EXPECT(',', line)

void PATI_TBL_Parser(PatiTableData *destination, const char *name)
{
    char area[5], tableName[5], boardName[5], text[256];
    const char *cursor, *end;
    unsigned int i, tableCount, boardCount;
    tableCount = 0;
    boardCount = 0;
    cursor = (const char *)FTBL.LoadCurrentPakBinary(name);
    end = cursor + FTBL.GetCurrentPakBinarySize(name);
    while (cursor < end) {
        switch (*cursor++) {
        case '[':
            PATI_COPY(area, 4);
            PATI_EXPECT(']', 389);
            break;
        case '(':
            PATI_COPY(tableName, 4);
            for (i = 0; i < 5; i++)
                destination->tables[tableCount].area[i] = area[i];
            for (i = 0; i < 5; i++)
                destination->tables[tableCount].tableName[i] = tableName[i];
            PATI_EXPECT(',', 404);
            PATI_NUMBER(415);
            destination->tables[tableCount].position.x = PatiAtof(text);
            PATI_NUMBER(427);
            destination->tables[tableCount].position.y = PatiAtof(text);
            PATI_NUMBER(439);
            destination->tables[tableCount].position.z = PatiAtof(text);
            PATI_NUMBER(451);
            destination->tables[tableCount].rotation.x = (unsigned short)(PatiAtof(text) * 8192.0f / 45.0f);
            PATI_NUMBER(463);
            destination->tables[tableCount].rotation.y = (unsigned short)(PatiAtof(text) * 8192.0f / 45.0f);
            PATI_NUMBER(475);
            destination->tables[tableCount].rotation.z = (unsigned short)(PatiAtof(text) * 8192.0f / 45.0f);
            PATI_COPY(destination->tables[tableCount].character, 4);
            PATI_EXPECT(',', 489);
            PATI_COPY(destination->tables[tableCount].npc, 4);
            PATI_EXPECT(',', 502);
            PATI_COPY(destination->tables[tableCount].surface, 4);
            PATI_EXPECT(',', 515);
            PATI_NUMBER(526);
            destination->tables[tableCount].scaleX = PatiAtof(text);
            PATI_NUMBER(538);
            destination->tables[tableCount].scaleY = PatiAtof(text);
            PATI_COPY(destination->tables[tableCount].gameOptions, 4);
            PATI_EXPECT(',', 552);
            PATI_COPY(destination->tables[tableCount].gameType, 4);
            PATI_EXPECT(',', 565);
            PATI_TEXT(destination->tables[tableCount].stake, 8, ',');
            PATI_EXPECT(',', 578);
            PATI_TEXT(destination->tables[tableCount].payout, 8, ',');
            PATI_EXPECT(',', 591);
            PATI_TEXT(destination->tables[tableCount].selectedBoard, 4, ')');
            PATI_EXPECT(')', 604);
            destination->tables[tableCount].firstBoard = boardCount;
            destination->tables[tableCount].boardCount = 0;
            if (++tableCount > 149)
                FTBL.EventAssertNullsub(__FILE__, 616);
            break;
        case '{':
            if (!tableCount)
                FTBL.EventAssertNullsub(__FILE__, 623);
            PATI_COPY(boardName, 4);
            for (i = 0; i < 5; i++)
                destination->boards[boardCount].character[i] = boardName[i];
            PATI_EXPECT(',', 637);
            PATI_NUMBER(648);
            destination->boards[boardCount].positionX = PatiAtof(text);
            PATI_COPY(destination->boards[boardCount].size, 1);
            PATI_EXPECT(',', 664);
            PATI_COPY(destination->boards[boardCount].model, 8);
            PATI_EXPECT(',', 679);
            PATI_TEXT(destination->boards[boardCount].labelModel, 7, ',');
            PATI_EXPECT(',', 694);
            PATI_TEXT(destination->boards[boardCount].prizes, 9, ',');
            PATI_EXPECT(',', 709);
            PATI_TEXT(destination->boards[boardCount].prizeModes, 5, ',');
            PATI_EXPECT(',', 724);
            PATI_TEXT(destination->boards[boardCount].prizeItems, 5, '}');
            PATI_EXPECT('}', 739);
            if (++boardCount > 299)
                FTBL.EventAssertNullsub(__FILE__, 752);
            destination->tables[tableCount - 1].boardCount++;
            break;
        }
    }
    destination->tables[tableCount].area[0] = 0;
    destination->boards[boardCount].model[0] = 0;
}
#if defined(SHENMUE_ET_PATI_PROPS)
extern int strcmp(const char *a, const char *b);
extern int sprintf(char *destination, const char *format, ...);
extern void *memset(void *destination, int value, unsigned int size);
typedef struct PatiModelCacheEntry {
    char name[12];
    PatiPlacementNode *root;
    int expandedRadius;
} PatiModelCacheEntry;
typedef struct PatiModelCache {
    int count;
    PatiModelCacheEntry entries[150];
} PatiModelCache;
typedef struct PatiCharacterRoot {
    char reserved00[0x40];
    PatiPlacementNode *root;
} PatiCharacterRoot;
typedef struct PatiSourceModel {
    int reserved00;
    PatiPlacementNode *root;
} PatiSourceModel;
static PatiModelCache *patiModelCache;
static char patiHeaderModels[4][9] = {"PCKHMITG", "PCKHMISG", "PCKHMIMG", "PCKHMILG"};
static char patiDigitModels[10][9] = {"PCKHMS0G", "PCKHMS1G", "PCKHMS2G", "PCKHMS3G", "PCKHMS4G", "PCKHMS5G", "PCKHMS6G", "PCKHMS7G", "PCKHMS8G", "PCKHMS9G"};
static char patiBoardModels[4][9] = {"PCKDMCAG", "PCKDMAAG", "PCKDMBAG", "PCKDMDAG"};
void ResetPatiModelCache(PatiModelCache *cache);
PatiPlacementNode *LoadPatiModel(const char *name, int expandedRadius);
#if defined(SHENMUE_EVENT_SIZE_OPTIMIZED)
#define PATI_NAME(p) (((shen_name)(unsigned char)(p)[3] << 24) | ((unsigned char)(p)[2] << 16) | ((unsigned char)(p)[1] << 8) | (unsigned char)(p)[0])
#else
#define PATI_NAME(p) (((p)[3] << 24) | ((unsigned char)(p)[2] << 16) | ((unsigned char)(p)[1] << 8) | (unsigned char)(p)[0])
#endif
static __inline__ PatiPlacementNode *AllocatePatiNodes(unsigned int count, shen_name character) {
    unsigned int bytes = count * sizeof(PatiPlacementNode);
    return (PatiPlacementNode *)FTBL.HLib_AllocateTaskData(bytes, character);
}
static __inline__ unsigned int PatiPrizeNodes(unsigned int prizes) {
    return prizes * 2 + 13;
}
void InitPati(void) {
    PatiTableData data;
    PatiModelCache cache;
    Vector3 tablePosition, tableOffset, boardPosition, labelPosition, tableScale, boardScale;
    Vector3i zeroRotation, boardRotation, tableRotation, alternateRotation;
    PatiTableEntry *table;
    PatiBoardEntry *board;
#if defined(SHENMUE_EVENT_SIZE_OPTIMIZED)
    int tableIndex, boardIndex, divisor, leadingZero;
    shen_name areaCharacter, tableCharacter, boardCharacter, surfaceCharacter;
    int gameType, option, stakeValue, ratioValue, expandedRadius = 0;
    PatiPlacementNode *root, *nodes, *model, *separator, *markerA, *markerB, *markerC;
    unsigned int nodeCount, prizeCount, index, marker;
    int digitIndex, digit, prize, payoutValue;
#define PATI_HEADER_MODEL digitIndex
#else
    int tableIndex, boardIndex, leadingZero;
    shen_name areaCharacter, tableCharacter, boardCharacter, surfaceCharacter;
    int option, ratioValue, expandedRadius = 0;
    int gameType;
    PatiPlacementNode *root, *nodes, *model, *markerA, *markerB, *markerC, *separator;
    unsigned int nodeCount, prizeCount, index, marker;
    int headerModel, divisor, digitIndex, digit, prize, stakeValue, payoutValue;
#define PATI_HEADER_MODEL headerModel
#endif
    const char *boardModel;
    float stake, payout, ratio;
    FTBL.DebugLogToFileRemoved("PATI INIT START\n");
    ResetPatiModelCache(&cache);
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_LOAD, FTBL.Filepath_Gen(FILEPATH_PACK_DIRECTORY), (int)"PATI", 0);
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FINISH_LOADING, 0, 0, 0);
    PATI_TBL_Parser(&data, "PATI_TBL");
    FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "PATI", 0, 0);
    tablePosition.x = 0.0f;
    tablePosition.y = 0.0f;
    tablePosition.z = 0.0f;
    tableOffset.x = 0.0f;
    tableOffset.y = 0.005f;
    tableOffset.z = 0.0f;
    boardPosition.x = 0.0f;
    boardPosition.y = 0.0f;
    boardPosition.z = 0.0f;
    labelPosition.x = 0.0f;
    labelPosition.y = 0.0f;
    labelPosition.z = 0.0f;
    zeroRotation.x = 0;
    zeroRotation.y = 0;
    zeroRotation.z = 0;
    boardRotation.x = 0xeaaa;
    boardRotation.y = 0x8000;
    boardRotation.z = 0;
    tableRotation.x = 0;
    tableRotation.y = 0;
    tableRotation.z = 0;
    alternateRotation.x = 0xc38e;
    alternateRotation.y = 0x8000;
    alternateRotation.z = 0;
    if (!FTBL.GetItemState(3021))
        FTBL.EV_SetPlayerFlag(12, 1721, 1);
    else
        FTBL.EV_SetPlayerFlag(12, 1721, 0);
    if (!FTBL.GetItemState(3022))
        FTBL.EV_SetPlayerFlag(12, 1722, 1);
    else
        FTBL.EV_SetPlayerFlag(12, 1722, 0);
    for (tableIndex = 0; data.tables[tableIndex].area[0]; tableIndex++) {
        table = &data.tables[tableIndex];
        areaCharacter = PATI_NAME(table->area);
        if (g_currentMap == areaCharacter) {
            tableCharacter = PATI_NAME(table->character);
#if defined(SHENMUE_EVENT_SIZE_OPTIMIZED)
            surfaceCharacter = (shen_name)(unsigned char)table->surface[3] << 24;
#else
            surfaceCharacter = table->surface[3] << 24;
#endif
            surfaceCharacter |= (unsigned char)table->surface[2] << 16;
            surfaceCharacter |= (unsigned char)table->surface[1] << 8;
            surfaceCharacter |= (unsigned char)table->surface[0];
            tableScale.x = table->scaleX;
            tableScale.y = table->scaleY;
            tableScale.z = 1.0f;
            if (FTBL.CreateEventCharacter(3, 0, tableCharacter) != tableCharacter)
                FTBL.EventAssertNullsub(__FILE__, 903);
            FTBL.EV_AT_SetPos(tableCharacter, 0x38000000, &table->position);
            FTBL.EV_AT_SetAngY_0(tableCharacter, 0x38000000, &table->rotation, 0);
            if (surfaceCharacter == 0x20202020)
                goto surface_zero;
            if ((surfaceCharacter & 0xff) == 'T') {
                if ((surfaceCharacter & 0xffff0000) != 0x4d440000) {
                    if (FTBL.CreateEventCharacter(2, "TABLMOTG", surfaceCharacter) != surfaceCharacter)
                        FTBL.EventAssertNullsub(__FILE__, 913);
                    FTBL.mtwkSetMotionworkScale3(surfaceCharacter, &tableScale);
                    FTBL.AT_SetLocalBaseChara(surfaceCharacter, tableCharacter);
                    FTBL.EV_AT_SetPos(surfaceCharacter, 0x38000000, &tablePosition);
                    FTBL.EV_AT_SetAngY_0(surfaceCharacter, 0x38000000, &zeroRotation, 0);
                    FTBL.EV_EnableCharacterDisplay(surfaceCharacter);
                }
                boardPosition.y = tableScale.y * 0.75f;
            } else if ((surfaceCharacter & 0xff) == 'G') {
                if ((surfaceCharacter & 0xffff0000) != 0x4d440000) {
                    if (FTBL.CreateEventCharacter(2, "PCKOMGZG", surfaceCharacter) != surfaceCharacter)
                        FTBL.EventAssertNullsub(__FILE__, 927);
                    FTBL.mtwkSetMotionworkScale3(surfaceCharacter, &tableScale);
                    FTBL.AT_SetLocalBaseChara(surfaceCharacter, tableCharacter);
                    FTBL.EV_AT_SetPos(surfaceCharacter, 0x38000000, &tableOffset);
                    FTBL.EV_AT_SetAngY_0(surfaceCharacter, 0x38000000, &zeroRotation, 0);
                    FTBL.EV_EnableCharacterDisplay(surfaceCharacter);
                }
                boardPosition.y = tableOffset.y * tableScale.y;
            } else
                FTBL.EventAssertNullsub(__FILE__, 938);
            goto surface_done;
        surface_zero:
            boardPosition.y = 0.0f;
        surface_done:;
            for (boardIndex = 0; boardIndex < table->boardCount; boardIndex++) {
                board = &data.boards[table->firstBoard + boardIndex];
                boardCharacter = PATI_NAME(board->character);
                for (digitIndex = 0; patiGameOptions[digitIndex].name[0] && strcmp(patiGameOptions[digitIndex].name, table->gameOptions); digitIndex++)
                    ;
                if (!patiGameOptions[digitIndex].name[0])
                    break;
                option = patiGameOptions[digitIndex].mode;
                boardScale.x = boardScale.y = boardScale.z = patiGameOptions[digitIndex].scale;
                for (digitIndex = 0; patiGameTypes[digitIndex].name[0] && strcmp(patiGameTypes[digitIndex].name, table->gameType); digitIndex++)
                    ;
                if (!patiGameTypes[digitIndex].name[0])
                    break;
                gameType = (signed char)patiGameTypes[digitIndex].mode;
                switch (board->size[0]) {
                case 'S':
                    boardModel = patiBoardModels[0];
                    boardPosition.z = -0.074f;
                    labelPosition.y = 0.2f;
                    break;
                case 'M':
                    boardModel = patiBoardModels[1];
                    boardPosition.z = -0.169f;
                    labelPosition.y = 0.3f;
                    break;
                case 'L':
                default:
                    boardModel = patiBoardModels[2];
                    boardPosition.z = -0.384f;
                    labelPosition.y = 0.65f;
                    break;
                case 'X':
                    boardModel = patiBoardModels[3];
                    boardPosition.z = -0.384f;
                    labelPosition.y = 0.65f;
                    break;
                }
                boardPosition.x = board->positionX;
                if (FTBL.CreateEventCharacter(2, boardModel, boardCharacter) != boardCharacter) {
                    FTBL.EventAssertNullsub(__FILE__, 1008);
                    expandedRadius = 0;
                }
                FTBL.AT_SetLocalBaseChara(boardCharacter, tableCharacter);
                FTBL.EV_AT_SetPos(boardCharacter, 0x38000000, &boardPosition);
                if (option != 6)
                    FTBL.EV_AT_SetAngY_0(boardCharacter, 0x38000000, &boardRotation, 0);
                else {
                    FTBL.EV_AT_SetAngY_0(boardCharacter, 0x38000000, &alternateRotation, 0);
                    FTBL.SetScenarioCharacterRadius(boardCharacter, 200.0f);
                    FTBL.camCtrlSetFarDistance(200.0f);
                    expandedRadius = 1;
                }
                FTBL.mtwkSetMotionworkScale3(boardCharacter, &boardScale);
                FTBL.EV_EnableCharacterDisplay(boardCharacter);
                prizeCount = strlen(board->prizes);
#if defined(SHENMUE_EVENT_SIZE_OPTIMIZED)
                nodeCount = prizeCount * 2 + 13;
#else
                nodeCount = PatiPrizeNodes(prizeCount);
#endif
                if (option == 8)
                    nodeCount += 12;
#if defined(SHENMUE_EVENT_SIZE_OPTIMIZED)
                nodes = root = (PatiPlacementNode *)FTBL.HLib_AllocateTaskData(nodeCount * sizeof(PatiPlacementNode), boardCharacter);
#else
                root = AllocatePatiNodes(nodeCount, boardCharacter);
                nodes = root;
#endif
                for (index = 0; index < nodeCount; index++)
                    InitializePatiPlacementNode(&nodes[index]);
                nodes[0].parent = ((PatiCharacterRoot *)FTBL.ctrlGetCharaByName(boardCharacter))->root;
                if (nodes[0].parent->child)
                    FTBL.EventAssertNullsub(__FILE__, 1049);
                nodes[0].parent->child = nodes;
                for (index = 1; index < nodeCount; index++) {
                    nodes[index].parent = (&nodes[index] - 1);
                    nodes[index].parent->sibling = &nodes[index];
                }
                nodes++;
                nodes[12].parent = &nodes[0];
                nodes[0].sibling = &nodes[12];
                nodes[1].parent = &nodes[0];
                nodes[0].child = &nodes[1];
                nodes[11].child = 0;
                nodes[11].sibling = 0;
#if defined(SHENMUE_EVENT_SIZE_OPTIMIZED)
                root[1].position.x = 0.46f;
#else
                nodes[0].position.x = 0.46f;
#endif
                stake = PatiAtof(table->stake);
                payout = PatiAtof(table->payout);
                if (payout > 0.0f && stake > 0.0f)
                    ratio = payout / stake;
                else
                    ratio = 0.0f;
                PATI_HEADER_MODEL = 0;
                switch (gameType) {
                case 1:
                    model = LoadPatiModel("PCKHMA1G", expandedRadius);
                    break;
                case 2:
                    model = LoadPatiModel("PCKHMA2G", expandedRadius);
                    break;
                case 3:
                    model = LoadPatiModel("PCKHMA4G", expandedRadius);
                    break;
                case 4:
                    model = LoadPatiModel("PCKHMA5G", expandedRadius);
                    break;
                case 5:
                    model = LoadPatiModel("PCKHMA3G", expandedRadius);
                    break;
                case 6:
                    model = LoadPatiModel("PCKHMA6G", expandedRadius);
                    payout = 0.0f;
                    ratio = -1.0f;
                    break;
                case 7:
                case 8:
                    model = LoadPatiModel("PCKHMA7G", expandedRadius);
                    break;
                default:
                    model = 0;
                    FTBL.EventAssertNullsub(__FILE__, 1132);
                    break;
                }
                if (model)
                    nodes[1].mesh = model->mesh;
                switch (option) {
                case 1:
                case 2:
                    if (!strcmp(board->character, table->selectedBoard)) {
                        PATI_HEADER_MODEL = 1;
                        stake = 0.0f;
                        payout = 0.0f;
                        ratio = 0.0f;
                        nodes[1].mesh = 0;
                        model = LoadPatiModel("PCKHMF8G", expandedRadius);
                    } else
                        model = LoadPatiModel("PCKHMF1G", expandedRadius);
                    break;
                case 3:
                    model = LoadPatiModel("PCKHMF5G", expandedRadius);
                    break;
                case 7:
                    model = LoadPatiModel("PCKHMF7G", expandedRadius);
#if defined(SHENMUE_EVENT_SIZE_OPTIMIZED)
                    goto no_stake;
#else
                    PATI_HEADER_MODEL = 2;
                    payout = 0.0f;
                    ratio = 0.0f;
                    break;
#endif
                case 4:
                    switch ((int)payout) {
                    case 2:
                        model = LoadPatiModel("PCKHMF2G", expandedRadius);
                        break;
                    case 5:
                        model = LoadPatiModel("PCKHMF3G", expandedRadius);
                        nodes[1].mesh = 0;
                        break;
                    case 10:
                    default:
                        model = LoadPatiModel("PCKHMF4G", expandedRadius);
                        nodes[1].mesh = 0;
                        break;
                    }
                    if (strcmp(board->character, table->selectedBoard)) {
                        PATI_HEADER_MODEL = 1;
                        stake = 0.0f;
#if defined(SHENMUE_EVENT_SIZE_OPTIMIZED)
                        payout = 0.0f;
                        ratio = 0.0f;
                        break;
                    }
                no_stake:
                    PATI_HEADER_MODEL = 2;
#else
                    } else
                        PATI_HEADER_MODEL = 2;
#endif
                    payout = 0.0f;
                    ratio = 0.0f;
                    break;

                case 8:
                    model = LoadPatiModel("PCKHMF6G", expandedRadius);
                    break;
                case 0:
                case 6:
                    model = 0;
                    break;
                default:
                    FTBL.EventAssertNullsub(__FILE__, 1218);
                    model = 0;
                    break;
                }
                if (model)
                    nodes[2].mesh = model->mesh;
                if (nodes[1].mesh && !nodes[2].mesh)
                    PATI_HEADER_MODEL = 3;
                switch (PATI_HEADER_MODEL) {
                case 0:
                    for (prize = 1; prize < 7; prize++)
                        nodes[prize].position.y = 0.115f;
                    break;
                case 3:
                    nodes[1].position.y = 0.035f;
                    nodes[2].position.y = 0.0f;
                    for (prize = 3; prize < 7; prize++)
                        nodes[prize].position.y = 0.115f;
                    break;
                }
                model = LoadPatiModel(patiHeaderModels[PATI_HEADER_MODEL], expandedRadius);
                nodes[0].mesh = model->mesh;
                stakeValue = (int)stake;
                payoutValue = (int)payout;
                ratioValue = (int)ratio;
                if (stakeValue != stake || payoutValue != payout || ratioValue != ratio)
                    FTBL.EventAssertNullsub(__FILE__, 1261);
                if (stakeValue >= 100) {
                    nodes[3].position.x = 0.0f;
                    nodes[4].position.x = 0.035f;
                    nodes[5].position.x = 0.07f;
                    nodes[6].position.x = 0.105f;
                } else if (stakeValue >= 10) {
                    nodes[3].position.x = 0.0175f;
                    nodes[4].position.x = 0.0525f;
                    nodes[5].position.x = 0.0525f;
                    nodes[6].position.x = 0.0875f;
                } else {
                    nodes[3].position.x = 0.035f;
                    nodes[4].position.x = 0.07f;
                    nodes[5].position.x = 0.07f;
                    nodes[6].position.x = 0.07f;
                }
                if (stakeValue) {
                    model = LoadPatiModel("PCKHMSBG", expandedRadius);
                    nodes[3].mesh = model->mesh;
                }
                for (digitIndex = 1, divisor = 100, leadingZero = digitIndex; digitIndex < 4; digitIndex++, divisor /= 10) {
                    digit = stakeValue / divisor % 10;
                    if (digit)
                        leadingZero = 0;
                    if (!leadingZero) {
                        model = LoadPatiModel(patiDigitModels[digit], expandedRadius);
                        nodes[digitIndex + 3].mesh = model->mesh;
                    } else
                        nodes[digitIndex + 3].mesh = 0;
                }
                if (ratioValue >= 100) {
                    nodes[7].position.x = 0.0f;
                    nodes[8].position.x = 0.035f;
                    nodes[9].position.x = 0.07f;
                    nodes[10].position.x = 0.105f;
                } else if (ratioValue >= 10) {
                    nodes[7].position.x = 0.0175f;
                    nodes[8].position.x = 0.0525f;
                    nodes[9].position.x = 0.0525f;
                    nodes[10].position.x = 0.0875f;
                } else {
                    nodes[7].position.x = 0.035f;
                    nodes[8].position.x = 0.07f;
                    nodes[9].position.x = 0.07f;
                    nodes[10].position.x = 0.07f;
                }
                if (ratioValue) {
                    model = LoadPatiModel("PCKHMSCG", expandedRadius);
                    nodes[7].mesh = model->mesh;
                }
                if (ratioValue != -1) {
                    for (digitIndex = 1, divisor = 100, leadingZero = digitIndex; digitIndex < 4; digitIndex++, divisor /= 10) {
                        digit = ratioValue / divisor % 10;
                        if (digit)
                            leadingZero = 0;
                        if (!leadingZero) {
                            model = LoadPatiModel(patiDigitModels[digit], expandedRadius);
                            nodes[digitIndex + 7].mesh = model->mesh;
                        } else
                            nodes[digitIndex + 7].mesh = 0;
                    }
                } else {
                    model = LoadPatiModel("PCKHMSAG", expandedRadius);
                    nodes[7].position.x = 0.0f;
                    nodes[10].position.x = 0.0f;
                    nodes[10].mesh = model->mesh;
                }
                nodes += 12;
                if (board->labelModel[0]) {
                    model = LoadPatiModel(board->labelModel, expandedRadius);
                    nodes->mesh = model->mesh;
                    nodes->position.y = labelPosition.y;
                }
                nodes++;
                separator = LoadPatiModel("PCKAMITG", expandedRadius);
                for (index = 0; index < prizeCount; index++) {
                    if ((unsigned char)(board->prizes[index] - '6') <= 2) {
                        if (FTBL.EV_GetPlayerFlag(11, 1721) == 1)
                            board->prizes[index] = '6';
                        else if (FTBL.EV_GetPlayerFlag(11, 1722) == 1)
                            board->prizes[index] = '7';
                        else
                            board->prizes[index] = '8';
                    }
                    for (prize = 0; patiPrizes[prize].code && patiPrizes[prize].code != board->prizes[index]; prize++)
                        ;
                    model = LoadPatiModel(patiPrizes[prize].model, expandedRadius);
                    nodes->mesh = model->mesh;
                    nodes->position.x = patiPrizeX[prizeCount - 4][index];
                    nodes++;
                    if (index + 1 < prizeCount) {
                        nodes->mesh = separator->mesh;
                        nodes->position.x = patiPrizeSeparatorX[prizeCount - 4][index] + 0.0025f;
                        nodes++;
                    }
                }
                if (option == 8) {
                    markerA = LoadPatiModel("PCKAMP1G", expandedRadius);
                    markerB = LoadPatiModel("PCKAMP2G", expandedRadius);
                    markerC = LoadPatiModel("PCKAMP3G", expandedRadius);
                    for (index = 0; index < 6; index++)
                        if (board->prizeModes[index] != ' ') {
                            for (prize = 0; patiPrizes[prize].code && patiPrizes[prize].code != board->prizeItems[index]; prize++)
                                ;
                            model = LoadPatiModel(patiPrizes[prize].model, expandedRadius);
                            nodes->mesh = model->mesh;
                            nodes->position.x = patiPocketPositions[index][0];
                            nodes->position.y = patiPocketPositions[index][1];
                            nodes->position.z = 0.005f;
                            nodes++;
                            switch (board->prizeModes[index]) {
                            case 'A':
                                nodes->mesh = markerA->mesh;
                                break;
                            case 'B':
                                nodes->mesh = markerB->mesh;
                                break;
                            case 'C':
                            default:
                                nodes->mesh = markerC->mesh;
                                break;
                            }
                            nodes->position.x = patiPocketPositions[index][0];
                            nodes->position.y = patiPocketPositions[index][1];
                            nodes->position.z = 0.005f;
                            nodes++;
                        }
                }
                nodeCount = 2;
#if defined(SHENMUE_EVENT_SIZE_OPTIMIZED)
                nodes = (PatiPlacementNode *)FTBL.HLib_AllocateTaskData(nodeCount * sizeof(PatiPlacementNode), boardCharacter);
#else
                nodes = AllocatePatiNodes(nodeCount, boardCharacter);
#endif
                for (index = 0; index < nodeCount; index++)
                    InitializePatiPlacementNode(&nodes[index]);
                nodes[0].parent = root;
                root->child = nodes;
                for (index = 1; index < nodeCount; index++) {
                    nodes[index].parent = &nodes[index] - 1;
                    nodes[index].parent->sibling = &nodes[index];
                }
                model = LoadPatiModel(board->model, expandedRadius);
                nodes[0].mesh = model->child->mesh;
                nodes[1].mesh = model->child->sibling->mesh;
            }
        }
    }
    FTBL.DebugLogToFileRemoved("PATI INIT END\n");
}
#undef PATI_HEADER_MODEL

void ResetPatiModelCache(PatiModelCache *cache) {
    patiModelCache = cache;
    cache->count = 0;
}
PatiPlacementNode *LoadPocketModel(const char *name) {
    return LoadPatiModel(name, 0);
}
PatiPlacementNode *LoadPatiModel(const char *name, int expandedRadius) {
    char directory[32] = "model/pati";
    char filename[32];
    PatiSourceModel *model;
    void *data;
    int i;
    sprintf(filename, "%s.MT7", name);
    for (i = 0; i < patiModelCache->count; i++)
        if (!strcmp(patiModelCache->entries[i].name, name) && patiModelCache->entries[i].expandedRadius == expandedRadius)
            return patiModelCache->entries[i].root;
    if (patiModelCache->count + 1 >= 150) {
        FTBL.DebugLogToFileRemoved("Error : Too many Pati Models\n");
        FTBL.EventAssertNullsub(__FILE__, 1550);
    }
    data = FTBL.LoadLegacySceneFileWithoutSize(directory, filename, SHEN_NAME4('P', 'A', 'T', 'I'));
    model = (PatiSourceModel *)FTBL.InitializeMT7Model(data);
    for (i = 0; i < 8; i++)
        patiModelCache->entries[patiModelCache->count].name[i] = name[i];
    patiModelCache->entries[patiModelCache->count].name[8] = 0;
    patiModelCache->entries[patiModelCache->count].root = model->root;
    if (expandedRadius) {
        if (patiModelCache->entries[patiModelCache->count].root->mesh) {
            FTBL.DebugLogToFileRemoved("Scale   Pati Model: %f -> ", patiModelCache->entries[patiModelCache->count].root->mesh->radius);
            patiModelCache->entries[patiModelCache->count].root->mesh->radius = patiModelCache->entries[patiModelCache->count].root->mesh->radius * 8.0f;
            FTBL.DebugLogToFileRemoved("%f\n", patiModelCache->entries[patiModelCache->count].root->mesh->radius);
        } else
            FTBL.DebugLogToFileRemoved("Scale   Pati Model: No set Scale\n");
    }
    patiModelCache->entries[patiModelCache->count].expandedRadius = expandedRadius;
    patiModelCache->count++;
    return model->root;
}
#endif

#endif
