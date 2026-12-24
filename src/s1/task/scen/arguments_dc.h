#if !defined(__cplusplus) && !defined(SHENMUE_S1_TASK_SCEN_ARGUMENTS_HPP)
#define SHENMUE_S1_TASK_SCEN_ARGUMENTS_HPP
#include "shenmue_dc.h"
#include "s1/task/scen/scen_dc.h"
#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>


#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
struct ScriptVariableArguments {
    void *nextInteger;
    void *integerEnd;
    void *nextFloat;
    void *floatEnd;
    void *stack;
};
#endif

#pragma pack(push, 1)

struct DebugStringParameters {
    int32_t x;
    int32_t y;
    uint32_t formatOffset;
    uint32_t arguments[1];
};

struct EventPackAfsParameters {
    int32_t mode;
    int32_t operation;
    uint32_t offset2;
    uint32_t offset;
    int32_t value;
};

struct TargetAngleRangeParameters {
    uint32_t originOffset;
    float maximumDistance;
    uint32_t direction;
    int32_t maximumAngle;
    uint32_t targetOffset;
};
#pragma pack(pop)



extern const uint16_t kControlPointDecimalWeights[4];


typedef struct ScriptArguments ScriptArguments;
struct ScriptArguments {



    ScenarioContext *context_;
    const uint32_t *words_;
};

#define SCRIPT_ARGS_DECLARE(a, ctx, raw) ScriptArguments a
#define SCRIPT_ARGS_INIT(a, ctx, raw) ((a).context_ = (ctx), (a).words_ = (const uint32_t *)(raw))
#define SCRIPT_ARGS_WORD(a, i) ((a).words_ ? (a).words_[i] : 0U)
#define SCRIPT_ARGS_SIGNED(a, i) ((int32_t)SCRIPT_ARGS_WORD(a, i))
#define SCRIPT_ARGS_SCALAR(a, i) ((a).words_ ? *(const float *)&(a).words_[i] : 0.0f)
#define SCRIPT_ARGS_POINTER(T, a, i) ((T *)SCRIPT_ARGS_WORD(a, i))
#define SCRIPT_ARGS_RESULT(a, v)                                                                                                                          \
    do {                                                                                                                                                  \
        uint32_t scriptArgsValue_ = (uint32_t)(v);                                                                                                        \
        if ((a).context_ && (a).context_->stack)                                                                                                          \
            (a).context_->stack->accumulator = scriptArgsValue_;                                                                                          \
    } while (0)
#define SCRIPT_ARGS_RESULT_FLOAT(a, v)                                                                                                                    \
    do {                                                                                                                                                  \
        float scriptArgsValue_ = (float)(v);                                                                                                              \
        if ((a).context_ && (a).context_->stack)                                                                                                          \
            (a).context_->stack->accumulator = *(uint32_t *)&scriptArgsValue_;                                                                            \
    } while (0)


#endif
