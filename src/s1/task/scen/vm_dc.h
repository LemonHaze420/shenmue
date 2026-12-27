#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_SCEN_VM_DC_HPP)
#define SHENMUE_S1_TASK_SCEN_VM_DC_HPP

#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/hlib_dc.h"
#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

#if SHENMUE_IS_S1
extern ScenarioHeader *g_startedScenarioInfo;
ScenarioHeader *SCEN_GetStartedScenarioInfo();
#endif
#define TASK_SCNW ((shen_name)(SHEN_NAME4('S', 'C', 'N', 'W')))
#define TASK_SCNT ((shen_name)(SHEN_NAME4('S', 'C', 'N', 'T')))
enum { kScenarioNativeCodeMask = 0x00ff0000U };
enum { kLegacyScenarioFunctionCount = 1 };
enum { kGeneralScenarioFunctionCount = 5 };
enum { kShenmueScenarioFunctionCount = SHENMUE_IS_DEMO ? 415 : 467 };
enum { kSCNFScenarioFunctionCount = SHENMUE_IS_DEMO ? 40 : 50 };
enum { kDoorScenarioFunctionCount = 8 };

struct ScenarioHeader {
    int32_t token;
    int32_t wholeSize;
    int32_t flags;
    int32_t functionOffset;
    int32_t dataSegmentOffset;
    int32_t dataEndOffset;
    int32_t workspaceSize;
    int32_t unknownOffset;
    int32_t entrypoint;
    int32_t relocationTableOffset;
    int32_t unknown1;
    int32_t unknown2;
};

struct ScenarioStack {
    SHEN_BYTE *instruction;
    uint32_t *stackPointer;
    uint32_t *framePointer;
    uint32_t accumulator;
    ScenarioStack *next;
    uint16_t functionIndex;
    uint16_t status;
    SHEN_BYTE frame[0x228];
};

struct ScenarioContext {
    ScenarioWindow *task;
    ScenarioStack *stack;
};

typedef uint32_t (*LegacyScenarioFunction)(void *);
typedef uint32_t (*GeneralScenarioFunction)(uint32_t, uint32_t, uint32_t, uint32_t);
typedef void (*ShenmueScenarioFunction)(ScenarioContext *, void *);
typedef int32_t (*SCNFScenarioFunction)(ScenarioContext *, void *);
typedef void (*DoorScenarioFunction)(ScenarioContext *, void *);

struct ScenarioWindow {
    Task *task;
    ScenarioHeader *info;
    ScenarioStack *stacks;
    uint32_t *entryOffsets;
    int32_t entryCount;
    ScenarioHeader *activeInfo;
    SHEN_BYTE *stackLimit;
    SHEN_BYTE *stackBase;
    SHEN_BYTE *stackEnd;
    uint32_t stackSize;
    ScenarioHeader *functionInfo;
    SHEN_BYTE *dataSegment;
    uint32_t reserved30;
    SHEN_BYTE *alternateStackLimit;
    SHEN_BYTE *alternateStackBase;
    void (*signedDivide)();
    void (*signedModulo)();
    void (*setStringArgument)(ScenarioContext *, const char *);
    uint32_t (*executeRemovedFunction)(int32_t, void *);
    uint32_t (*executeMemoryFunction)(int32_t, void *);
    uint32_t (*executeGameFunction)(ScenarioContext *, int32_t, void *);
    int32_t (*executeScenarioFunction)(ScenarioContext *, int32_t, void *, int32_t);
    uint32_t (*executeDoorFunction)(ScenarioContext *, int32_t, void *);
    uint32_t reserved5c[3];
    void *entrypoint;
    SHEN_BYTE workspace[9600];
};
















extern SHEN_ARRAY(LegacyScenarioFunction, kLegacyScenarioFunctionCount, LegacyFunctions);
extern SHEN_ARRAY(GeneralScenarioFunction, kGeneralScenarioFunctionCount, GeneralPurposeFuncs);
extern SHEN_ARRAY(ShenmueScenarioFunction, kShenmueScenarioFunctionCount, ShenmueScriptFuncs);
extern SHEN_ARRAY(SCNFScenarioFunction, kSCNFScenarioFunctionCount, SCNF_Functions);
extern SHEN_ARRAY(DoorScenarioFunction, kDoorScenarioFunctionCount, DSWKFunctions);
extern uint32_t g_tmpScnfReturnValue;
uint32_t LegacyReturnZero(void *);
uint32_t GeneralMemset(uint32_t destination, uint32_t value, uint32_t size, uint32_t);
uint32_t GeneralMemcpy(uint32_t destination, uint32_t source, uint32_t size, uint32_t);
uint32_t GeneralStrcpy(uint32_t destination, uint32_t source, uint32_t, uint32_t);
uint32_t GeneralGetDebugLogFlag(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t GeneralNoOp(uint32_t, uint32_t, uint32_t, uint32_t);
int32_t SCNF_NoOp(ScenarioContext *, void *);

#if SHENMUE_IS_DEMO
enum { kGeneralNoOpMemoryResult = 0x0c268de4 };
enum { kGeneralNoOpDirectResult = 0x0c1432b8 };
enum { kScnfNoOpResult = 0x0c12c6c4 };
#elif defined(SHENMUE_TARGET_S1_DC) || defined(SHENMUE_TARGET_S1_DC_US_SHENMUE)
enum { kGeneralNoOpMemoryResult = 0x0c29fd64 };
enum { kGeneralNoOpDirectResult = 0x0c1730d8 };
enum { kScnfNoOpResult = 0x0c155634 };
#elif defined(SHENMUE_TARGET_S1_DC_JP)
enum { kGeneralNoOpMemoryResult = 0x0c29edd4 };
enum { kGeneralNoOpDirectResult = 0x0c1733e4 };
enum { kScnfNoOpResult = 0x0c155a1c };
#elif defined(SHENMUE_TARGET_S1_DC_US)
enum { kGeneralNoOpMemoryResult = 0x0c29a9cc };
enum { kGeneralNoOpDirectResult = 0x0c17318c };
enum { kScnfNoOpResult = 0x0c155708 };
#elif defined(SHENMUE_TARGET_S1_DC_PASSPORT)
enum { kGeneralNoOpMemoryResult = 0x0c460484 };
enum { kGeneralNoOpDirectResult = 0x0c158dd8 };
enum { kScnfNoOpResult = 0x0c1dace0 };
#endif

ScenarioWindow *ASEQ_SCNW_Init(Task *scenarioTask);
ScenarioStack *scenAllocateScntForScript(ScenarioWindow *window, ScenarioStack *parent, const void *entry, const uint32_t *args, int32_t count);
void scenParseByPtr2Frames(ScenarioWindow *window, ScenarioStack *stack);
ScenarioStack *scenParseMapEvent(ScenarioWindow *window, int32_t event, uint32_t actor);
void SCEN_InvokeMapEvent(Task *scenarioTask, int32_t event, uint32_t actor);
uint32_t shenGetNextCharaFromTable(Task *scenarioTask, Character *character);
uint32_t scenParseByPtr(ScenarioContext *context);
void scenParseStackRecursively(ScenarioWindow *window);
ScenarioStack *Startup_EventBase_uint32_t(ScenarioWindow *window, ScenarioHeader *info, uint32_t argument);
void SCN_Parse(ScenarioContext *context, ScenarioStack *stack, ScenarioHeader **activeInfo);
void SetStrForScnArg_char(ScenarioContext *context, const char *string);
uint32_t ExecuteRemovedScriptFn_void(int32_t index, void *params);
uint32_t ExecuteMemScriptFn_int32_t_void(int32_t index, void *params);
uint32_t ExecuteShenmueScriptFn_ScenarioContext_int32_t_void(ScenarioContext *context, int32_t index, void *params);
int32_t ExecuteSCNFScriptFn(ScenarioContext *context, int32_t index, void *params, int32_t count);
int32_t ExecuteSCNFScriptFn_int32_t_void(ScenarioContext *context, int32_t index, int32_t count, void *params);
int32_t SCNF_BeginScriptFunction(ScenarioContext *context, int32_t index, void *params);
int32_t SCNF_UpdateScriptFunction(ScenarioContext *context, int32_t index, void *params);
uint32_t ExecuteDoorSupportFunc_int32_t(ScenarioContext *context, int32_t index, void *params);

#endif

#endif
