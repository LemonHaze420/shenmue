#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_CYCLE_CHAIR_RETAIL_DC_HPP)
#define SHENMUE_S1_TASK_CYCLE_CHAIR_RETAIL_DC_HPP
#include "common/math_dc.h"
#include "common/types_dc.h"
#include "shenmue_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

struct McirPosition {
    Vector3 position;
    int32_t yaw;
    shen_name occupant;
    int32_t approachCount;
    Vector3 *approach;
    int32_t returnCount;
    Vector3 *returnPath;
};

struct McirChair {
    uint32_t identifier;
    SHEN_BYTE retained04[8];
    uint32_t flags;
    uint32_t retained10;
    float height;
    int32_t positionCount;
    McirPosition *positions;
};

struct McirChairGroup {
    uint32_t identifier;
    SHEN_BYTE retained04[0xc];
    int32_t returnCount;
    Vector3 *returnPath;
    int32_t chairCount;
    McirChair *chairs;
};

struct McirCharacterGroup {
    int32_t count;
    McirChairGroup *groups;
};

struct McirFile {
    shen_name name;
    shen_name version;
    int32_t characterGroupCount;
    int32_t chairGroupCount;
    int32_t chairCount;
    int32_t positionCount;
    int32_t rootPoseCount;
    McirCharacterGroup characterGroups[1];
};

struct MnrbLine {
    uint32_t kind;
    float radius;
    int32_t ownerTokenCount;
    shen_name *ownerTokens;
    int32_t areaPointCount;
    Vector3 *areaPoints;
    int32_t ownerPointCount;
    Vector3 *ownerPoints;
    int32_t activeTimeStart;
    int32_t activeTimeEnd;
};

struct MnrbIndex {
    shen_name name;
    MnrbLine *line;
};

struct MnrbFile {
    shen_name name;
    uint32_t version;
    uint32_t entryCount;
    MnrbIndex *entries;
};

struct MnrbUseCommand {
    uint32_t opcode;
    shen_name owner;
    int32_t waitPolicy;
    int32_t deadline;
    Vector3 position;
    uint32_t waitAnimations[2];
    uint32_t servedAnimation;
    uint32_t retained28[4];
};




struct MnrbScheduleCommand {
    uint32_t opcode;
    shen_name owner;
    int32_t deadline;
    uint32_t animations[3];
    uint32_t retained18[4];
};


struct MnrbRuntimeEntry {
    shen_name name;
    MnrbLine *line;
    int32_t reservationCount;
    MnrbReservation *reservations;
    float unknown10;
    float unknown14;
};

struct MnrbReservation {
    MnrbReservation *previous;
    MnrbReservation *next;
    void *owner;
    Vector3 seatPosition;
    int32_t seatOrderKey;
};















#define CYCLE_MCIR ((shen_name)(SHEN_NAME4('M', 'C', 'I', 'R')))
#define CYCLE_MNRB ((shen_name)(SHEN_NAME4('M', 'N', 'R', 'B')))
#define CHAIR_FILE ((shen_name)(SHEN_NAME4('I', 'S', 'U', '_')))
#define CHAIR_VERSION ((shen_name)(SHEN_NAME4('0', '.', '2', '5')))
#define TASK_MORS ((shen_name)(SHEN_NAME4('M', 'O', 'R', 'S')))
enum { kMnrbReservationCount = 144 };

extern McirFile *g_mcirFile;
extern McirCharacterGroup *g_mcirCharacterGroups;
extern MnrbFile *g_mnrbFile;
extern MnrbRuntimeEntry *g_mnrbEntries;
extern MnrbReservation *g_mnrbReservations;

int32_t RelocateMcir(McirFile *file);
int32_t LoadMCIR();
void LoadMNRB();
void InitializeMNRB();
void RemoveMnrbReservation(MnrbRuntimeEntry *entry, MnrbReservation *reservation);
MnrbRuntimeEntry *FindMnrbRuntimeEntry(shen_name name);
typedef struct {
    uint32_t value;
} McirPresetName;
McirChairGroup *FindMcirChairGroup(McirCharacterGroup *table, McirPresetName name);
McirPosition *FindMcirOccupiedPosition(uint32_t character, McirChairGroup *group);
uint32_t GetMcirRigOffset(int32_t rig, Vector2 *offset, McirPresetName name);
SHEN_INLINE constexpr float kMnrbProgressScale = 500.0f;

#endif

#endif
