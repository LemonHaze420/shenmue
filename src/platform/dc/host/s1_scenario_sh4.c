#include "shenmue_dc.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "s1/task/scen/vm_dc.h"
#include "platform/dc/runtime_arithmetic_dc.h"

typedef struct ScenarioSh4Cpu {
    uint32_t r[16];
    uint32_t fr[16];
    uint32_t fpul;
    uint32_t mach;
    uint32_t macl;
    uint32_t pr;
    uint32_t pc;
    uint32_t t;
    ScenarioWindow *window;
} ScenarioSh4Cpu;

static const uint32_t g_scenarioSh4Return = 0;

static uint32_t sh4Read8(uint32_t address) {
    return (uint32_t)(int32_t)(*((const int8_t *)(uintptr_t)(address)));
}

static uint32_t sh4Read16(uint32_t address) {
    int16_t value;
    memcpy(&value, (const void *)(uintptr_t)(address), sizeof(value));
    return (uint32_t)(int32_t)(value);
}

static uint32_t sh4Read32(uint32_t address) {
    uint32_t value;
    memcpy(&value, (const void *)(uintptr_t)(address), sizeof(value));
    return value;
}

static void sh4Write8(uint32_t address, uint32_t value) {
    *((uint8_t *)(uintptr_t)(address)) = (uint8_t)(value);
}

static void sh4Write16(uint32_t address, uint32_t value) {
    const uint16_t data = (uint16_t)(value);
    memcpy((void *)(uintptr_t)(address), &data, sizeof(data));
}

static void sh4Write32(uint32_t address, uint32_t value) {
    memcpy((void *)(uintptr_t)(address), &value, sizeof(value));
}

static float sh4Float(uint32_t bits) {
    float value;
    memcpy(&value, &bits, sizeof(value));
    return value;
}

static uint32_t sh4Bits(float value) {
    uint32_t bits;
    memcpy(&bits, &value, sizeof(bits));
    return bits;
}

static uint32_t sh4Truncate(uint32_t bits) {
    const float value = sh4Float(bits);
    if (value != value || value <= -2147483648.0f)
        return 0x80000000U;
    if (value >= 2147483648.0f)
        return 0x7fffffffU;
    return (uint32_t)(int32_t)(value);
}

static uint32_t sh4Shift(uint32_t value, uint32_t amount, int arithmetic) {
    if (!(amount & 0x80000000U))
        return value << (amount & 31U);
    if (!(amount & 31U))
        return arithmetic && (value & 0x80000000U) ? 0xffffffffU : 0U;
    if (arithmetic)
        return (uint32_t)(((int32_t)(value)) >> ((~amount & 31U) + 1U));
    return value >> ((~amount & 31U) + 1U);
}

static void sh4Unsupported(const ScenarioSh4Cpu *cpu, uint32_t pc, uint16_t opcode) {
    fprintf(stderr, "dc host: SH-4 scenario opcode %04x at %08x is not supported\n", opcode, pc);
    abort();
}

static void sh4Execute(ScenarioSh4Cpu *cpu, uint32_t pc, int delaySlot);

#if SHENMUE_DC_HOST_WHATS
#include "whats.h"
static void wsRun(ScenarioSh4Cpu *cpu, uint32_t offset);
#include "whats.inc"

static void wsRun(ScenarioSh4Cpu *cpu, uint32_t offset) {
    cpu->pr = (uint32_t)&g_scenarioSh4Return;
    cpu->pc = (uint32_t)wsCode + offset;
    while (cpu->pc != (uint32_t)&g_scenarioSh4Return)
        sh4Execute(cpu, cpu->pc, 0);
}
#endif

static int sh4CallHost(ScenarioSh4Cpu *cpu, uint32_t target) {
    ScenarioWindow *const window = cpu->window;
    ScenarioContext *const context = (ScenarioContext *)(uintptr_t)(cpu->r[4]);
#if SHENMUE_DC_HOST_WHATS
    if (!window) {
        if (target == (uint32_t)SignedDivide)
            cpu->r[0] = SignedDivide(cpu->r[1], cpu->r[0]);
        else if (target == (uint32_t)SignedModulo)
            cpu->r[0] = SignedModulo(cpu->r[1], cpu->r[0]);
        else if (target == (uint32_t)shenmue_vf_signed_divmod)
            shenmue_vf_signed_divmod(cpu->r[1], cpu->r[0], &cpu->r[0], &cpu->r[1]);
        else
            return wsCallHost(cpu, target);
        return 1;
    }
#endif
    if (target == (uint32_t)(uintptr_t)(window->signedDivide))
        cpu->r[0] = (uint32_t)SignedDivide((int32_t)(cpu->r[1]), (int32_t)(cpu->r[0]));
    else if (target == (uint32_t)(uintptr_t)(window->signedModulo))
        cpu->r[0] = (uint32_t)SignedModulo((int32_t)(cpu->r[1]), (int32_t)(cpu->r[0]));
    else if (target == (uint32_t)(uintptr_t)(window->setStringArgument))
        window->setStringArgument(context, (const char *)(uintptr_t)(cpu->r[5]));
    else if (target == (uint32_t)(uintptr_t)(window->executeRemovedFunction))
        cpu->r[0] = window->executeRemovedFunction((int32_t)(cpu->r[4]), (void *)(uintptr_t)(cpu->r[5]));
    else if (target == (uint32_t)(uintptr_t)(window->executeMemoryFunction))
        cpu->r[0] = window->executeMemoryFunction((int32_t)(cpu->r[4]), (void *)(uintptr_t)(cpu->r[5]));
    else if (target == (uint32_t)(uintptr_t)(window->executeGameFunction))
        cpu->r[0] = window->executeGameFunction(context, (int32_t)(cpu->r[5]), (void *)(uintptr_t)(cpu->r[6]));
    else if (target == (uint32_t)(uintptr_t)(window->executeScenarioFunction))
        cpu->r[0] = (uint32_t)window->executeScenarioFunction(context, (int32_t)(cpu->r[5]), (void *)(uintptr_t)(cpu->r[6]), (int32_t)(cpu->r[7]));
    else if (target == (uint32_t)(uintptr_t)(window->executeDoorFunction))
        cpu->r[0] = window->executeDoorFunction(context, (int32_t)(cpu->r[5]), (void *)(uintptr_t)(cpu->r[6]));
    else
        return 0;
    return 1;
}

static void sh4Transfer(ScenarioSh4Cpu *cpu, uint32_t target, uint32_t from, uint16_t opcode) {
#if SHENMUE_DC_HOST_WHATS
    const uint32_t base = cpu->window ? (uint32_t)cpu->window->functionInfo : (uint32_t)wsCode;
    const uint32_t size = cpu->window ? cpu->window->functionInfo->wholeSize : sizeof(wsCode);
#else
    const uint32_t base = (uint32_t)(uintptr_t)(cpu->window->functionInfo);
    const uint32_t size = (uint32_t)cpu->window->functionInfo->wholeSize;
#endif
    if (target == (uint32_t)(uintptr_t)(&g_scenarioSh4Return) || (target >= base && target - base < size)) {
        cpu->pc = target;
        return;
    }
    if (!sh4CallHost(cpu, target)) {
        fprintf(stderr, "dc host: SH-4 scenario branch %04x at %08x targets %08x outside the chunk\n", opcode, from, target);
        abort();
    }
    cpu->pc = cpu->pr;
}

static void sh4Delayed(ScenarioSh4Cpu *cpu, uint32_t pc, uint16_t opcode, uint32_t target, int link) {
    if (link)
        cpu->pr = pc + 4;
    sh4Execute(cpu, pc + 2, 1);
    sh4Transfer(cpu, target, pc, opcode);
}

static void sh4Execute(ScenarioSh4Cpu *cpu, uint32_t pc, int delaySlot) {
    const uint16_t opcode = (uint16_t)(sh4Read16(pc));
    const uint32_t n = (opcode >> 8) & 15U;
    const uint32_t m = (opcode >> 4) & 15U;
    const uint32_t imm = opcode & 0xffU;
    const int32_t simm = (int32_t)(int8_t)(imm);
    uint32_t *const r = cpu->r;
    uint32_t next = pc + 2;
    if (delaySlot) {
        const uint32_t top = opcode >> 12;
        if (top == 0xa || top == 0xb || (opcode & 0xff00U) == 0x8900U || (opcode & 0xff00U) == 0x8b00U || (opcode & 0xff00U) == 0x8d00U ||
            (opcode & 0xff00U) == 0x8f00U || opcode == 0x000b || (opcode & 0xf0dfU) == 0x0003U || (opcode & 0xf0dfU) == 0x400bU)
            sh4Unsupported(cpu, pc, opcode);
    }
    switch (opcode >> 12) {
    case 0x0:
        switch (opcode & 0xfU) {
        case 0x3:
            if (m == 0) {
                sh4Delayed(cpu, pc, opcode, pc + 4 + r[n], 1);
                return;
            }
            if (m == 2) {
                sh4Delayed(cpu, pc, opcode, pc + 4 + r[n], 0);
                return;
            }
            sh4Unsupported(cpu, pc, opcode);
            break;
        case 0x4:
            sh4Write8(r[n] + r[0], r[m]);
            break;
        case 0x5:
            sh4Write16(r[n] + r[0], r[m]);
            break;
        case 0x6:
            sh4Write32(r[n] + r[0], r[m]);
            break;
        case 0x7:
            cpu->macl = r[n] * r[m];
            break;
        case 0x8:
            if (opcode == 0x0008)
                cpu->t = 0;
            else if (opcode == 0x0018)
                cpu->t = 1;
            else
                sh4Unsupported(cpu, pc, opcode);
            break;
        case 0x9:
            if (opcode == 0x0009)
                break;
            if (m == 2) {
                r[n] = cpu->t;
                break;
            }
            sh4Unsupported(cpu, pc, opcode);
            break;
        case 0xa:
            if (m == 0)
                r[n] = cpu->mach;
            else if (m == 1)
                r[n] = cpu->macl;
            else if (m == 2)
                r[n] = cpu->pr;
            else if (m == 5)
                r[n] = cpu->fpul;
            else
                sh4Unsupported(cpu, pc, opcode);
            break;
        case 0xb:
            if (opcode == 0x000b) {
                sh4Delayed(cpu, pc, opcode, cpu->pr, 0);
                return;
            }
            sh4Unsupported(cpu, pc, opcode);
            break;
        case 0xc:
            r[n] = sh4Read8(r[m] + r[0]);
            break;
        case 0xd:
            r[n] = sh4Read16(r[m] + r[0]);
            break;
        case 0xe:
            r[n] = sh4Read32(r[m] + r[0]);
            break;
        default:
            sh4Unsupported(cpu, pc, opcode);
        }
        break;
    case 0x1:
        sh4Write32(r[n] + (opcode & 15U) * 4, r[m]);
        break;
    case 0x2:
        switch (opcode & 0xfU) {
        case 0x0:
            sh4Write8(r[n], r[m]);
            break;
        case 0x1:
            sh4Write16(r[n], r[m]);
            break;
        case 0x2:
            sh4Write32(r[n], r[m]);
            break;
        case 0x4:
            sh4Write8(r[n] - 1, r[m]);
            r[n] -= 1;
            break;
        case 0x5:
            sh4Write16(r[n] - 2, r[m]);
            r[n] -= 2;
            break;
        case 0x6:
            sh4Write32(r[n] - 4, r[m]);
            r[n] -= 4;
            break;
        case 0x8:
            cpu->t = !(r[n] & r[m]);
            break;
        case 0x9:
            r[n] &= r[m];
            break;
        case 0xa:
            r[n] ^= r[m];
            break;
        case 0xb:
            r[n] |= r[m];
            break;
#if SHENMUE_DC_HOST_WHATS
        case 0xe:
            cpu->macl = (uint32_t)(uint16_t)r[n] * (uint16_t)r[m];
            break;
        case 0xf:
            cpu->macl = (int16_t)r[n] * (int16_t)r[m];
            break;
#endif
        default:
            sh4Unsupported(cpu, pc, opcode);
        }
        break;
    case 0x3:
        switch (opcode & 0xfU) {
        case 0x0:
            cpu->t = r[n] == r[m];
            break;
        case 0x2:
            cpu->t = r[n] >= r[m];
            break;
        case 0x3:
            cpu->t = (int32_t)(r[n]) >= (int32_t)(r[m]);
            break;
        case 0x6:
            cpu->t = r[n] > r[m];
            break;
        case 0x7:
            cpu->t = (int32_t)(r[n]) > (int32_t)(r[m]);
            break;
        case 0x8:
            r[n] -= r[m];
            break;
        case 0xa: {
            const uint32_t original = r[n];
            const uint32_t difference = original - r[m];
            r[n] = difference - cpu->t;
            cpu->t = (original < difference) || (difference < r[n]);
            break;
        }
        case 0xc:
            r[n] += r[m];
            break;
        case 0xe: {
            const uint32_t original = r[n];
            const uint32_t sum = original + r[m];
            r[n] = sum + cpu->t;
            cpu->t = (original > sum) || (sum > r[n]);
            break;
        }
        default:
            sh4Unsupported(cpu, pc, opcode);
        }
        break;
    case 0x4:
        switch (opcode & 0xffU) {
        case 0x00:
        case 0x20:
            cpu->t = r[n] >> 31;
            r[n] <<= 1;
            break;
        case 0x01:
            cpu->t = r[n] & 1U;
            r[n] >>= 1;
            break;
        case 0x21:
            cpu->t = r[n] & 1U;
            r[n] = (uint32_t)(((int32_t)(r[n])) >> 1);
            break;
        case 0x08:
            r[n] <<= 2;
            break;
        case 0x09:
            r[n] >>= 2;
            break;
        case 0x18:
            r[n] <<= 8;
            break;
        case 0x19:
            r[n] >>= 8;
            break;
        case 0x28:
            r[n] <<= 16;
            break;
        case 0x29:
            r[n] >>= 16;
            break;
        case 0x10:
            r[n] -= 1;
            cpu->t = !r[n];
            break;
        case 0x11:
            cpu->t = (int32_t)(r[n]) >= 0;
            break;
        case 0x15:
            cpu->t = (int32_t)(r[n]) > 0;
            break;
        case 0x22:
            sh4Write32(r[n] - 4, cpu->pr);
            r[n] -= 4;
            break;
        case 0x26:
            cpu->pr = sh4Read32(r[n]);
            r[n] += 4;
            break;
        case 0x2a:
            cpu->pr = r[n];
            break;
        case 0x1a:
            cpu->macl = r[n];
            break;
        case 0x5a:
            cpu->fpul = r[n];
            break;
        case 0x0b:
            sh4Delayed(cpu, pc, opcode, r[n], 1);
            return;
        case 0x2b:
            sh4Delayed(cpu, pc, opcode, r[n], 0);
            return;
        default:
            if ((opcode & 0xfU) == 0xc)
                r[n] = sh4Shift(r[n], r[m], 1);
            else if ((opcode & 0xfU) == 0xd)
                r[n] = sh4Shift(r[n], r[m], 0);
            else
                sh4Unsupported(cpu, pc, opcode);
        }
        break;
    case 0x5:
        r[n] = sh4Read32(r[m] + (opcode & 15U) * 4);
        break;
    case 0x6:
        switch (opcode & 0xfU) {
        case 0x0:
            r[n] = sh4Read8(r[m]);
            break;
        case 0x1:
            r[n] = sh4Read16(r[m]);
            break;
        case 0x2:
            r[n] = sh4Read32(r[m]);
            break;
        case 0x3:
            r[n] = r[m];
            break;
        case 0x4:
            r[n] = sh4Read8(r[m]);
            if (n != m)
                r[m] += 1;
            break;
        case 0x5:
            r[n] = sh4Read16(r[m]);
            if (n != m)
                r[m] += 2;
            break;
        case 0x6:
            r[n] = sh4Read32(r[m]);
            if (n != m)
                r[m] += 4;
            break;
        case 0x7:
            r[n] = ~r[m];
            break;
        case 0x8:
            r[n] = (r[m] & 0xffff0000U) | ((r[m] & 0xffU) << 8) | ((r[m] >> 8) & 0xffU);
            break;
        case 0x9:
            r[n] = (r[m] << 16) | (r[m] >> 16);
            break;
        case 0xb:
            r[n] = 0U - r[m];
            break;
        case 0xc:
            r[n] = r[m] & 0xffU;
            break;
        case 0xd:
            r[n] = r[m] & 0xffffU;
            break;
        case 0xe:
            r[n] = (uint32_t)(int32_t)(int8_t)(r[m]);
            break;
        case 0xf:
            r[n] = (uint32_t)(int32_t)(int16_t)(r[m]);
            break;
        default:
            sh4Unsupported(cpu, pc, opcode);
        }
        break;
    case 0x7:
        r[n] += (uint32_t)(simm);
        break;
    case 0x8:
        switch (n) {
        case 0x0:
            sh4Write8(r[m] + (opcode & 15U), r[0]);
            break;
        case 0x1:
            sh4Write16(r[m] + (opcode & 15U) * 2, r[0]);
            break;
        case 0x4:
            r[0] = sh4Read8(r[m] + (opcode & 15U));
            break;
        case 0x5:
            r[0] = sh4Read16(r[m] + (opcode & 15U) * 2);
            break;
        case 0x8:
            cpu->t = r[0] == (uint32_t)(simm);
            break;
        case 0x9:
        case 0xb:
            if (cpu->t == (n == 0x9)) {
                cpu->pc = pc + 4 + (uint32_t)(simm * 2);
                return;
            }
            break;
        case 0xd:
        case 0xf:
            if (cpu->t == (n == 0xd)) {
                sh4Delayed(cpu, pc, opcode, pc + 4 + (uint32_t)(simm * 2), 0);
                return;
            }
            sh4Execute(cpu, pc + 2, 1);
            next = pc + 4;
            break;
        default:
            sh4Unsupported(cpu, pc, opcode);
        }
        break;
    case 0x9:
        r[n] = sh4Read16(pc + 4 + imm * 2);
        break;
    case 0xa:
    case 0xb: {
        const int32_t displacement = ((int32_t)((uint32_t)(opcode & 0xfffU) << 20)) >> 20;
        sh4Delayed(cpu, pc, opcode, pc + 4 + (uint32_t)(displacement * 2), (opcode >> 12) == 0xb);
        return;
    }
    case 0xc:
        switch (n) {
        case 0x7:
            r[0] = (pc & ~3U) + 4 + imm * 4;
            break;
        case 0x8:
            cpu->t = !(r[0] & imm);
            break;
        case 0x9:
            r[0] &= imm;
            break;
        case 0xa:
            r[0] ^= imm;
            break;
        case 0xb:
            r[0] |= imm;
            break;
        default:
            sh4Unsupported(cpu, pc, opcode);
        }
        break;
    case 0xd:
        r[n] = sh4Read32((pc & ~3U) + 4 + imm * 4);
        break;
    case 0xe:
        r[n] = (uint32_t)(simm);
        break;
    case 0xf: {
        uint32_t *const fr = cpu->fr;
        float result;
        switch (opcode & 0xfU) {
        case 0x0:
            result = sh4Float(fr[n]) + sh4Float(fr[m]);
            fr[n] = sh4Bits(result);
            break;
        case 0x1:
            result = sh4Float(fr[n]) - sh4Float(fr[m]);
            fr[n] = sh4Bits(result);
            break;
        case 0x2:
            result = sh4Float(fr[n]) * sh4Float(fr[m]);
            fr[n] = sh4Bits(result);
            break;
        case 0x3:
            result = sh4Float(fr[n]) / sh4Float(fr[m]);
            fr[n] = sh4Bits(result);
            break;
        case 0x4:
            cpu->t = sh4Float(fr[n]) == sh4Float(fr[m]);
            break;
        case 0x5:
            cpu->t = sh4Float(fr[n]) > sh4Float(fr[m]);
            break;
#if SHENMUE_DC_HOST_WHATS
        case 0x6:
            fr[n] = sh4Read32(r[0] + r[m]);
            break;
        case 0x7:
            sh4Write32(r[0] + r[n], fr[m]);
            break;
        case 0x8:
            fr[n] = sh4Read32(r[m]);
            break;
        case 0x9:
            fr[n] = sh4Read32(r[m]);
            r[m] += 4;
            break;
        case 0xa:
            sh4Write32(r[n], fr[m]);
            break;
        case 0xb:
            r[n] -= 4;
            sh4Write32(r[n], fr[m]);
            break;
        case 0xe:
            fr[n] = sh4Bits(fmaf(sh4Float(fr[0]), sh4Float(fr[m]), sh4Float(fr[n])));
            break;
#endif
        case 0xc:
            fr[n] = fr[m];
            break;
        case 0xd:
            switch (m) {
            case 0x0:
                fr[n] = cpu->fpul;
                break;
            case 0x1:
                cpu->fpul = fr[n];
                break;
            case 0x2:
                result = (float)((int32_t)(cpu->fpul));
                fr[n] = sh4Bits(result);
                break;
            case 0x3:
                cpu->fpul = sh4Truncate(fr[n]);
                break;
            case 0x4:
                fr[n] ^= 0x80000000U;
                break;
            case 0x5:
                fr[n] &= 0x7fffffffU;
                break;
#if SHENMUE_DC_HOST_WHATS
            case 0x6:
                fr[n] = sh4Bits(sqrtf(sh4Float(fr[n])));
                break;
#endif
            case 0x8:
                fr[n] = 0;
                break;
            case 0x9:
                fr[n] = 0x3f800000U;
                break;
            default:
                sh4Unsupported(cpu, pc, opcode);
            }
            break;
        default:
            sh4Unsupported(cpu, pc, opcode);
        }
        break;
    }
    }
    if (!delaySlot)
        cpu->pc = next;
}

int32_t shenmue_dc_execute_scn3(void *entrypoint, void *context, void *functionInfo, void *stack, void *window) {
    uint32_t hardwareStack[64];
    ScenarioSh4Cpu cpu;
    memset(&cpu, 0, sizeof(cpu));
    cpu.window = (ScenarioWindow *)(window);
    cpu.r[4] = (uint32_t)(uintptr_t)(context);
    cpu.r[5] = (uint32_t)(uintptr_t)(functionInfo);
    cpu.r[6] = (uint32_t)(uintptr_t)(stack);
    cpu.r[7] = (uint32_t)(uintptr_t)(window);
    cpu.r[8] = (uint32_t)(uintptr_t)(window);
    cpu.r[15] = (uint32_t)(uintptr_t)(hardwareStack + 64);
    cpu.pr = (uint32_t)(uintptr_t)(&g_scenarioSh4Return);
    cpu.pc = (uint32_t)(uintptr_t)(entrypoint);
    while (cpu.pc != (uint32_t)(uintptr_t)(&g_scenarioSh4Return))
        sh4Execute(&cpu, cpu.pc, 0);
    return (int32_t)(cpu.r[0]);
}
