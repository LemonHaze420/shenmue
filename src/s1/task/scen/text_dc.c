#include "shenmue_dc.h"
#include "s1/task/scen/text_dc.h"
#include "s1/task/scen/arguments_dc.h"
#include "s1/task/scnt_dialogue_dc.h"
#include <stdio.h>
#include <string.h>
#include "common/float_bits_dc.h"

#define SCENARIO_MESSAGE_SIZE 256U

uint16_t DecodeShiftJisGlyph(uint16_t token);

void ConvertScenarioMessageFromShiftJis(char *message) {
    while (*message) {
        uint32_t glyph = ((uint8_t)(*message++));
        if (IsShiftJisLeadByte(glyph)) {
            glyph = (glyph << 8) | ((uint8_t)(*message++));
            glyph = DecodeShiftJisGlyph(glyph) | 0x8080U;
            message[-2] = ((char)(((uint16_t)(glyph)) >> 8));
            message[-1] = ((char)(glyph));
        }
    }
}

#undef SCENARIO_MESSAGE_SIZE

