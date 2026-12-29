#include "shenmue_dc.h"

#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
#include "s1/task/scen/scen_dc.h"
#include <stdlib.h>
#include <string.h>

#if SHENMUE_IS_DEMO
SHEN_INLINE constexpr SHEN_ARRAY(uint32_t, 301, kValidScenCharacterNames) = {SHEN_ARRAY_BEGIN SHEN_NAME4('A', 'K', 'I', 'R'), SHEN_NAME4('S', 'O', 'R', 'Y'),
    SHEN_NAME4('I', 'W', 'A', 'O'), SHEN_NAME4('J', 'A', 'K', 'R'), SHEN_NAME4('F', 'U', 'K', 'U'), SHEN_NAME4('I', 'N', 'E', '_'),
    SHEN_NAME4('K', 'I', 'S', 'Y'), SHEN_NAME4('T', 'A', 'I', 'J'), SHEN_NAME4('C', 'H', 'A', 'I'), SHEN_NAME4('K', 'U', 'R', 'A'),
    SHEN_NAME4('K', 'U', 'R', 'B'), SHEN_NAME4('K', 'A', 'M', 'E'), SHEN_NAME4('J', 'I', 'M', 'Y'), SHEN_NAME4('T', 'O', 'N', 'Y'),
    SHEN_NAME4('S', 'M', 'T', 'H'), SHEN_NAME4('A', 'K', 'M', 'I'), SHEN_NAME4('Y', 'O', 'K', 'O'), SHEN_NAME4('Y', 'U', 'K', 'K'),
    SHEN_NAME4('S', 'Y', 'Z', 'U'), SHEN_NAME4('J', 'U', 'K', 'Y'), SHEN_NAME4('O', 'I', 'S', 'I'), SHEN_NAME4('N', 'A', 'M', 'S'),
    SHEN_NAME4('S', 'E', 'T', 'A'), SHEN_NAME4('M', 'T', 'U', 'K'), SHEN_NAME4('H', 'O', 'R', 'S'), SHEN_NAME4('S', 'N', 'K', 'C'),
    SHEN_NAME4('Y', 'O', 'S', 'E'), SHEN_NAME4('M', 'R', 'I', 'G'), SHEN_NAME4('N', 'I', 'T', 'O'), SHEN_NAME4('T', 'S', 'U', 'C'),
    SHEN_NAME4('H', 'A', 'T', 'O'), SHEN_NAME4('I', 'T', 'O', 'I'), SHEN_NAME4('T', 'U', 'R', 'U'), SHEN_NAME4('K', 'U', 'R', 'I'),
    SHEN_NAME4('A', 'O', 'K', 'I'), SHEN_NAME4('M', 'A', 'D', 'A'), SHEN_NAME4('E', 'T', 'K', 'O'), SHEN_NAME4('B', 'U', 'S', 'S'),
    SHEN_NAME4('T', 'O', 'M', '_'), SHEN_NAME4('H', 'I', 'R', 'A'), SHEN_NAME4('H', 'I', 'S', 'A'), SHEN_NAME4('Y', 'U', 'R', 'I'),
    SHEN_NAME4('N', 'A', 'N', 'S'), SHEN_NAME4('H', 'R', 'K', 'O'), SHEN_NAME4('A', 'K', 'S', 'K'), SHEN_NAME4('M', 'R', 'U', 'A'),
    SHEN_NAME4('H', 'O', 'N', 'D'), SHEN_NAME4('O', 'N', 'R', 'R'), SHEN_NAME4('T', 'A', 'T', 'M'), SHEN_NAME4('K', 'Y', 'U', 'R'),
    SHEN_NAME4('U', 'N', 'O', '_'), SHEN_NAME4('K', 'Y', 'O', 'H'), SHEN_NAME4('A', 'S', 'D', 'A'), SHEN_NAME4('Y', 'A', 'M', 'A'),
    SHEN_NAME4('M', 'I', 'S', 'M'), SHEN_NAME4('K', 'O', 'N', 'D'), SHEN_NAME4('R', 'N', 'K', 'T'), SHEN_NAME4('N', 'O', 'R', 'K'),
    SHEN_NAME4('Y', 'I', 'W', 'A'), SHEN_NAME4('B', 'R', 'E', 'N'), SHEN_NAME4('K', 'K', 'B', 'N'), SHEN_NAME4('Y', 'O', 'P', 'A'),
    SHEN_NAME4('C', 'A', 'T', 'M'), SHEN_NAME4('K', 'J', 'I', 'Y'), SHEN_NAME4('T', 'S', 'H', 'P'), 0x00000000u, SHEN_NAME4('P', 'E', 'D', 'R'),
    SHEN_NAME4('P', 'A', 'U', 'R'), 0x00000000u, SHEN_NAME4('K', 'E', 'B', 'A'), SHEN_NAME4('K', 'E', 'B', 'B'), SHEN_NAME4('K', 'E', 'B', 'C'),
    SHEN_NAME4('K', 'E', 'B', 'D'), 0x00000000u, SHEN_NAME4('S', 'A', 'G', 'A'), 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
    SHEN_NAME4('S', 'K', 'G', 'K'), 0x00000000u, SHEN_NAME4('K', 'I', 'M', '_'), SHEN_NAME4('K', 'O', 'K', 'A'), 0x00000000u, 0x00000000u, 0x00000000u,
    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
    0x00000000u, 0x00000000u, SHEN_NAME4('K', 'A', 'O', 'R'), 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
    0x00000000u, 0x00000000u, SHEN_NAME4('F', 'S', 'M', 'I'), SHEN_NAME4('F', 'S', 'M', 'F'), SHEN_NAME4('S', 'I', 'N', 'D'), SHEN_NAME4('M', 'A', 'S', 'R'),
    SHEN_NAME4('O', 'N', 'O', '_'), SHEN_NAME4('M', 'I', 'K', 'I'), SHEN_NAME4('H', 'A', 'T', 'R'), 0x00000000u, SHEN_NAME4('Y', 'A', 'M', 'O'),
    SHEN_NAME4('N', 'O', 'M', 'R'), SHEN_NAME4('M', 'E', 'G', 'M'), SHEN_NAME4('M', 'A', 'Y', 'M'), SHEN_NAME4('Y', 'K', 'D', 'M'),
    SHEN_NAME4('Y', 'O', 'S', '1'), SHEN_NAME4('Y', 'O', 'S', '2'), SHEN_NAME4('Y', 'O', 'B', '1'), SHEN_NAME4('Y', 'O', 'B', '2'),
    SHEN_NAME4('Y', 'J', 'J', 'I'), SHEN_NAME4('Y', 'B', 'B', 'A'), SHEN_NAME4('S', 'U', 'M', 'I'), SHEN_NAME4('K', 'O', 'M', 'N'),
    SHEN_NAME4('S', 'A', 'J', 'O'), SHEN_NAME4('K', 'O', 'T', 'O'), SHEN_NAME4('S', 'K', 'M', 'T'), SHEN_NAME4('K', 'O', 'T', 'A'),
    SHEN_NAME4('Y', 'A', 'S', 'U'), SHEN_NAME4('K', 'A', 'Y', 'O'), SHEN_NAME4('K', 'T', 'E', 'L'), SHEN_NAME4('J', 'T', 'E', 'L'),
    SHEN_NAME4('T', 'T', 'E', 'L'), SHEN_NAME4('B', 'T', 'E', 'L'), SHEN_NAME4('T', 'T', 'Y', 'A'), SHEN_NAME4('S', 'O', 'B', 'A'),
    SHEN_NAME4('A', 'S', 'O', 'U'), SHEN_NAME4('H', 'I', 'N', 'A'), 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, SHEN_NAME4('T', 'K', 'N', 'B'),
    SHEN_NAME4('T', 'O', 'S', 'K'), SHEN_NAME4('S', 'E', 'R', 'A'), SHEN_NAME4('H', 'M', 'R', 'O'), SHEN_NAME4('B', 'S', 'J', 'M'),
    SHEN_NAME4('B', 'O', 'B', '_'), SHEN_NAME4('F', 'K', 'S', 'M'), SHEN_NAME4('K', 'J', 'M', 'A'), SHEN_NAME4('N', 'R', 'S', 'K'),
    SHEN_NAME4('A', 'S', 'N', 'O'), SHEN_NAME4('N', 'A', 'K', 'A'), SHEN_NAME4('N', 'M', 'K', 'I'), SHEN_NAME4('Y', 'M', 'G', 'C'),
    SHEN_NAME4('K', 'O', 'G', 'A'), SHEN_NAME4('T', 'M', 'R', 'A'), SHEN_NAME4('M', 'I', 'T', 'A'), SHEN_NAME4('Y', 'A', 'Y', 'I'),
    SHEN_NAME4('H', 'T', 'S', 'I'), SHEN_NAME4('J', 'O', 'E', '_'), SHEN_NAME4('S', 'A', 'K', 'I'), SHEN_NAME4('M', 'I', 'H', 'O'),
    SHEN_NAME4('E', 'N', 'D', 'O'), SHEN_NAME4('Y', 'O', 'S', 'I'), SHEN_NAME4('T', 'K', 'S', 'A'), SHEN_NAME4('T', 'A', 'G', 'W'),
    SHEN_NAME4('R', 'Y', 'K', 'O'), SHEN_NAME4('I', 'R', 'I', 'E'), SHEN_NAME4('K', 'U', 'R', 'T'), SHEN_NAME4('H', 'A', 'N', 'A'),
    SHEN_NAME4('S', 'I', 'M', 'Z'), SHEN_NAME4('T', 'L', 'B', 'K'), 0x00000000u, SHEN_NAME4('D', 'I', 'C', 'K'), SHEN_NAME4('M', 'A', 'R', 'K'),
    SHEN_NAME4('R', 'B', 'R', 'T'), SHEN_NAME4('H', 'A', 'R', 'Y'), SHEN_NAME4('J', 'O', 'N', 'Z'), SHEN_NAME4('T', 'A', 'K', 'I'),
    SHEN_NAME4('H', 'I', 'R', 'I'), SHEN_NAME4('T', 'A', 'K', 'E'), SHEN_NAME4('A', 'K', 'T', 'G'), SHEN_NAME4('T', 'O', 'K', 'I'),
    SHEN_NAME4('K', 'N', 'J', 'I'), SHEN_NAME4('R', 'I', 'K', 'A'), SHEN_NAME4('S', 'T', 'S', 'I'), SHEN_NAME4('T', 'O', 'S', 'I'),
    SHEN_NAME4('M', 'K', 'M', 'R'), SHEN_NAME4('G', 'O', 'R', 'O'), SHEN_NAME4('H', 'R', 'N', 'O'), 0x00000000u, SHEN_NAME4('K', 'U', 'D', 'O'),
    SHEN_NAME4('M', 'U', 'R', 'I'), SHEN_NAME4('F', 'L', 'D', '1'), SHEN_NAME4('F', 'L', 'D', '2'), SHEN_NAME4('F', 'L', 'D', '3'),
    SHEN_NAME4('F', 'L', 'D', '4'), SHEN_NAME4('F', 'L', 'D', '5'), SHEN_NAME4('F', 'L', 'D', '6'), SHEN_NAME4('F', 'L', 'D', '7'),
    SHEN_NAME4('F', 'L', 'D', '8'), SHEN_NAME4('F', 'L', 'D', '9'), SHEN_NAME4('F', 'L', 'D', 'A'), SHEN_NAME4('F', 'L', 'D', 'B'),
    SHEN_NAME4('F', 'L', 'D', 'C'), SHEN_NAME4('F', 'L', 'D', 'D'), SHEN_NAME4('K', 'E', 'B', 'E'), SHEN_NAME4('K', 'E', 'B', 'F'),
    SHEN_NAME4('K', 'E', 'B', 'G'), SHEN_NAME4('K', 'E', 'B', 'H'), SHEN_NAME4('K', 'E', 'B', 'I'), SHEN_NAME4('K', 'E', 'B', 'J'),
    SHEN_NAME4('K', 'E', 'B', 'K'), SHEN_NAME4('K', 'E', 'B', 'L'), SHEN_NAME4('Y', 'O', 'H', 'I'), SHEN_NAME4('N', 'G', 'A', 'I'),
    SHEN_NAME4('I', 'T', 'O', 'H'), SHEN_NAME4('S', 'K', 'R', 'D'), SHEN_NAME4('Y', 'J', 'I', 'H'), SHEN_NAME4('T', 'J', 'M', 'A'),
    SHEN_NAME4('J', 'O', 'N', 'O'), SHEN_NAME4('U', 'D', 'G', 'W'), SHEN_NAME4('O', 'K', 'Y', 'S'), SHEN_NAME4('I', 'S', 'D', 'A'),
    SHEN_NAME4('M', 'U', 'R', 'A'), SHEN_NAME4('S', 'N', 'G', 'A'), SHEN_NAME4('M', 'I', 'T', 'I'), SHEN_NAME4('M', 'S', 'T', 'A'),
    SHEN_NAME4('M', 'R', 'S', 'K'), SHEN_NAME4('M', 'N', 'W', 'A'), SHEN_NAME4('H', 'T', 'N', 'K'), SHEN_NAME4('H', 'R', 'S', 'K'),
    SHEN_NAME4('N', 'M', 'N', 'O'), SHEN_NAME4('I', 'S', 'Y', 'M'), SHEN_NAME4('K', 'Y', 'M', 'A'), SHEN_NAME4('E', 'N', 'K', 'I'),
    SHEN_NAME4('N', 'G', 'S', 'M'), SHEN_NAME4('T', 'K', 'H', 'S'), SHEN_NAME4('H', 'I', 'D', 'E'), SHEN_NAME4('K', 'T', 'R', 'O'),
    SHEN_NAME4('K', 'E', 'N', 'I'), SHEN_NAME4('K', 'Y', 'H', 'N'), SHEN_NAME4('Y', 'M', 'S', 'T'), SHEN_NAME4('S', 'N', 'D', 'O'),
    SHEN_NAME4('N', 'M', 'T', 'O'), SHEN_NAME4('K', 'W', 'M', 'T'), SHEN_NAME4('T', 'A', 'E', 'N'), SHEN_NAME4('S', 'Z', 'E', 'N'),
    SHEN_NAME4('K', 'Y', 'S', 'N'), SHEN_NAME4('S', 'A', 'T', 'O'), SHEN_NAME4('Y', 'S', 'K', 'T'), SHEN_NAME4('S', 'T', 'A', 'K'),
    SHEN_NAME4('I', 'Z', 'W', 'A'), 0x00000000u, SHEN_NAME4('S', 'G', 'R', 'H'), SHEN_NAME4('M', 'T', 'R', 'I'), SHEN_NAME4('T', 'E', 'R', 'Y'),
    SHEN_NAME4('Y', 'K', 'H', 'I'), SHEN_NAME4('S', 'B', 'N', 'K'), SHEN_NAME4('D', 'T', 'R', 'Y'), SHEN_NAME4('X', '2', '5', 'L'),
    SHEN_NAME4('X', '2', '6', 'L'), SHEN_NAME4('R', 'I', 'N', 'S'), SHEN_NAME4('E', 'C', 'H', 'O'), SHEN_NAME4('K', 'B', 'S', 'O'),
    SHEN_NAME4('S', 'O', 'N', 'Z'), SHEN_NAME4('R', 'K', 'K', 'I'), SHEN_NAME4('R', 'E', 'K', 'A'), SHEN_NAME4('G', 'R', 'K', 'N'),
    SHEN_NAME4('M', 'A', 'G', 'O'), SHEN_NAME4('C', 'H', 'R', 'L'), SHEN_NAME4('A', 'D', 'D', 'R'), SHEN_NAME4('M', 'O', 'R', 'N'),
    SHEN_NAME4('H', 'D', 'E', 'I'), SHEN_NAME4('T', 'E', 'Y', 'I'), SHEN_NAME4('T', 'O', 'M', 'H'), SHEN_NAME4('F', 'L', 'D', 'E'),
    SHEN_NAME4('F', 'L', 'D', 'F'), SHEN_NAME4('F', 'L', 'D', 'G'), SHEN_NAME4('T', 'M', 'H', 'N'), SHEN_NAME4('D', 'J', 'U', 'N'),
    SHEN_NAME4('T', 'O', 'M', 'S'), SHEN_NAME4('H', 'S', 'O', 'A'), SHEN_NAME4('G', 'J', 'H', 'M'), SHEN_NAME4('G', 'J', 'B', 'M'),
    SHEN_NAME4('G', 'J', 'H', 'F'), SHEN_NAME4('G', 'J', 'B', 'F'), SHEN_NAME4('Y', 'U', 'M', 'M'), SHEN_NAME4('S', 'Y', 'K', 'U'),
    SHEN_NAME4('H', 'T', 'S', 'K'), SHEN_NAME4('S', 'M', 'I', 'K'), SHEN_NAME4('S', 'N', 'J', 'Y'), SHEN_NAME4('G', 'R', 'Y', 'U') SHEN_ARRAY_END};
#else
SHEN_INLINE constexpr SHEN_ARRAY(uint32_t, 301, kValidScenCharacterNames) = {SHEN_ARRAY_BEGIN SHEN_NAME4('A', 'K', 'I', 'R'), SHEN_NAME4('S', 'O', 'R', 'Y'),
    SHEN_NAME4('I', 'W', 'A', 'O'), SHEN_NAME4('J', 'A', 'K', 'R'), SHEN_NAME4('F', 'U', 'K', 'U'), SHEN_NAME4('I', 'N', 'E', '_'),
    SHEN_NAME4('K', 'I', 'S', 'Y'), SHEN_NAME4('T', 'A', 'I', 'J'), SHEN_NAME4('C', 'H', 'A', 'I'), SHEN_NAME4('K', 'U', 'R', 'A'),
    SHEN_NAME4('K', 'U', 'R', 'B'), SHEN_NAME4('K', 'A', 'M', 'E'), SHEN_NAME4('J', 'I', 'M', 'Y'), SHEN_NAME4('T', 'O', 'N', 'Y'),
    SHEN_NAME4('S', 'M', 'T', 'H'), SHEN_NAME4('A', 'K', 'M', 'I'), SHEN_NAME4('Y', 'O', 'K', 'O'), SHEN_NAME4('Y', 'U', 'K', 'K'),
    SHEN_NAME4('S', 'Y', 'Z', 'U'), SHEN_NAME4('J', 'U', 'K', 'Y'), SHEN_NAME4('O', 'I', 'S', 'I'), SHEN_NAME4('N', 'A', 'M', 'S'),
    SHEN_NAME4('S', 'E', 'T', 'A'), SHEN_NAME4('M', 'T', 'U', 'K'), SHEN_NAME4('H', 'O', 'R', 'S'), SHEN_NAME4('S', 'N', 'K', 'C'),
    SHEN_NAME4('Y', 'O', 'S', 'E'), SHEN_NAME4('M', 'R', 'I', 'G'), SHEN_NAME4('N', 'I', 'T', 'O'), SHEN_NAME4('T', 'S', 'U', 'C'),
    SHEN_NAME4('H', 'A', 'T', 'O'), SHEN_NAME4('I', 'T', 'O', 'I'), SHEN_NAME4('T', 'U', 'R', 'U'), SHEN_NAME4('K', 'U', 'R', 'I'),
    SHEN_NAME4('A', 'O', 'K', 'I'), SHEN_NAME4('M', 'A', 'D', 'A'), SHEN_NAME4('E', 'T', 'K', 'O'), SHEN_NAME4('B', 'U', 'S', 'S'),
    SHEN_NAME4('T', 'O', 'M', '_'), SHEN_NAME4('H', 'I', 'R', 'A'), SHEN_NAME4('H', 'I', 'S', 'A'), SHEN_NAME4('Y', 'U', 'R', 'I'),
    SHEN_NAME4('N', 'A', 'N', 'S'), SHEN_NAME4('H', 'R', 'K', 'O'), SHEN_NAME4('A', 'K', 'S', 'K'), SHEN_NAME4('M', 'R', 'U', 'A'),
    SHEN_NAME4('H', 'O', 'N', 'D'), SHEN_NAME4('O', 'N', 'R', 'R'), SHEN_NAME4('T', 'A', 'T', 'M'), SHEN_NAME4('K', 'Y', 'U', 'R'),
    SHEN_NAME4('U', 'N', 'O', '_'), SHEN_NAME4('K', 'Y', 'O', 'H'), SHEN_NAME4('A', 'S', 'D', 'A'), SHEN_NAME4('Y', 'A', 'M', 'A'),
    SHEN_NAME4('M', 'I', 'S', 'M'), SHEN_NAME4('K', 'O', 'N', 'D'), SHEN_NAME4('R', 'N', 'K', 'T'), SHEN_NAME4('N', 'O', 'R', 'K'), 0,
    SHEN_NAME4('Y', 'N', 'H', 'S'), SHEN_NAME4('K', 'K', 'B', 'N'), SHEN_NAME4('Y', 'O', 'P', 'A'), SHEN_NAME4('C', 'A', 'T', 'M'),
    SHEN_NAME4('K', 'J', 'I', 'Y'), 0, SHEN_NAME4('E', 'I', 'I', 'U'), SHEN_NAME4('P', 'E', 'D', 'R'), SHEN_NAME4('P', 'A', 'U', 'R'),
    SHEN_NAME4('T', 'O', 'M', '1'), SHEN_NAME4('K', 'E', 'B', 'A'), SHEN_NAME4('K', 'E', 'B', 'B'), SHEN_NAME4('K', 'E', 'B', 'C'),
    SHEN_NAME4('K', 'E', 'B', 'D'), SHEN_NAME4('S', 'T', 'P', '1'), SHEN_NAME4('S', 'A', 'G', 'A'), SHEN_NAME4('M', 'S', 'Y', 'U'),
    SHEN_NAME4('R', 'Y', 'B', 'I'), SHEN_NAME4('K', 'Y', 'A', 'S'), SHEN_NAME4('S', 'I', 'I', 'N'), SHEN_NAME4('S', 'K', 'G', 'K'), 0,
    SHEN_NAME4('K', 'I', 'M', '_'), 0, SHEN_NAME4('M', 'I', 'K', 'M'), SHEN_NAME4('N', 'S', 'M', 'R'), SHEN_NAME4('T', 'K', 'Y', 'M'),
    SHEN_NAME4('M', 'T', 'U', 'R'), SHEN_NAME4('E', 'D', 'S', 'T'), SHEN_NAME4('M', 'Y', 'K', 'N'), SHEN_NAME4('T', 'M', 'N', 'Y'),
    SHEN_NAME4('M', 'Y', 'T', 'Y'), SHEN_NAME4('H', 'R', 'O', 'T'), SHEN_NAME4('K', 'Y', 'K', 'W'), SHEN_NAME4('M', 'W', 'A', 'K'),
    SHEN_NAME4('M', 'K', 'I', 'I'), SHEN_NAME4('H', 'R', 'E', 'O'), SHEN_NAME4('S', 'C', 'K', 'O'), SHEN_NAME4('E', 'I', 'K', 'K'),
    SHEN_NAME4('K', 'U', 'K', 'T'), SHEN_NAME4('J', 'O', 'H', 'N'), 0, SHEN_NAME4('C', 'M', 'A', 'L'), SHEN_NAME4('S', 'A', 'T', 'M'),
    SHEN_NAME4('B', 'I', 'K', 'A'), SHEN_NAME4('B', 'I', 'K', 'B'), SHEN_NAME4('T', 'M', 'M', 'R'), SHEN_NAME4('M', 'E', 'Y', 'S'),
    SHEN_NAME4('T', 'Y', 'H', 'G'), SHEN_NAME4('K', 'J', 'H', 'S'), SHEN_NAME4('T', 'Y', 'M', 'K'), 0, 0, SHEN_NAME4('S', 'I', 'N', 'D'),
    SHEN_NAME4('M', 'A', 'S', 'R'), SHEN_NAME4('O', 'N', 'O', '_'), SHEN_NAME4('M', 'I', 'K', 'I'), SHEN_NAME4('H', 'A', 'T', 'R'), 0,
    SHEN_NAME4('Y', 'A', 'M', 'O'), SHEN_NAME4('N', 'O', 'M', 'R'), SHEN_NAME4('M', 'E', 'G', 'M'), SHEN_NAME4('M', 'A', 'Y', 'M'),
    SHEN_NAME4('Y', 'K', 'D', 'M'), SHEN_NAME4('Y', 'O', 'S', '1'), SHEN_NAME4('Y', 'O', 'S', '2'), SHEN_NAME4('Y', 'O', 'B', '1'),
    SHEN_NAME4('Y', 'O', 'B', '2'), SHEN_NAME4('Y', 'J', 'J', 'I'), SHEN_NAME4('Y', 'B', 'B', 'A'), SHEN_NAME4('S', 'U', 'M', 'I'),
    SHEN_NAME4('K', 'O', 'M', 'N'), SHEN_NAME4('S', 'A', 'J', 'O'), 0, SHEN_NAME4('S', 'K', 'M', 'T'), SHEN_NAME4('K', 'O', 'T', 'A'),
    SHEN_NAME4('Y', 'A', 'S', 'U'), SHEN_NAME4('K', 'A', 'Y', 'O'), 0, 0, 0, 0, SHEN_NAME4('T', 'T', 'Y', 'A'), SHEN_NAME4('S', 'O', 'B', 'A'),
    SHEN_NAME4('A', 'S', 'O', 'U'), SHEN_NAME4('H', 'I', 'N', 'A'), SHEN_NAME4('Y', 'S', 'H', 'Y'), SHEN_NAME4('M', 'J', 'N', 'T'), 0,
    SHEN_NAME4('K', 'K', 'E', 'N'), SHEN_NAME4('T', 'K', 'N', 'B'), SHEN_NAME4('T', 'O', 'S', 'K'), SHEN_NAME4('S', 'E', 'R', 'A'),
    SHEN_NAME4('H', 'M', 'R', 'O'), SHEN_NAME4('B', 'S', 'J', 'M'), SHEN_NAME4('B', 'O', 'B', '_'), SHEN_NAME4('F', 'K', 'S', 'M'),
    SHEN_NAME4('K', 'J', 'M', 'A'), SHEN_NAME4('N', 'R', 'S', 'K'), SHEN_NAME4('A', 'S', 'N', 'O'), SHEN_NAME4('N', 'A', 'K', 'A'),
    SHEN_NAME4('N', 'M', 'K', 'I'), SHEN_NAME4('Y', 'M', 'G', 'C'), SHEN_NAME4('K', 'O', 'G', 'A'), SHEN_NAME4('T', 'M', 'R', 'A'),
    SHEN_NAME4('M', 'I', 'T', 'A'), SHEN_NAME4('Y', 'A', 'Y', 'I'), SHEN_NAME4('H', 'T', 'S', 'I'), SHEN_NAME4('J', 'O', 'E', '_'),
    SHEN_NAME4('S', 'A', 'K', 'I'), SHEN_NAME4('M', 'I', 'H', 'O'), SHEN_NAME4('E', 'N', 'D', 'O'), SHEN_NAME4('Y', 'O', 'S', 'I'),
    SHEN_NAME4('T', 'K', 'S', 'A'), SHEN_NAME4('T', 'A', 'G', 'W'), SHEN_NAME4('R', 'Y', 'K', 'O'), SHEN_NAME4('I', 'R', 'I', 'E'),
    SHEN_NAME4('K', 'U', 'R', 'T'), SHEN_NAME4('H', 'A', 'N', 'A'), SHEN_NAME4('S', 'I', 'M', 'Z'), 0, SHEN_NAME4('T', 'T', 'A', 'Y'),
    SHEN_NAME4('D', 'I', 'C', 'K'), SHEN_NAME4('M', 'A', 'R', 'K'), SHEN_NAME4('R', 'B', 'R', 'T'), SHEN_NAME4('H', 'A', 'R', 'Y'),
    SHEN_NAME4('J', 'O', 'N', 'Z'), SHEN_NAME4('T', 'A', 'K', 'I'), SHEN_NAME4('H', 'I', 'R', 'I'), SHEN_NAME4('T', 'A', 'K', 'E'),
    SHEN_NAME4('A', 'K', 'T', 'G'), SHEN_NAME4('T', 'O', 'K', 'I'), SHEN_NAME4('K', 'N', 'J', 'I'), SHEN_NAME4('R', 'I', 'K', 'A'),
    SHEN_NAME4('S', 'T', 'S', 'I'), SHEN_NAME4('G', 'O', 'R', 'O'), SHEN_NAME4('M', 'K', 'M', 'R'), SHEN_NAME4('T', 'D', 'S', 'I'),
    SHEN_NAME4('H', 'R', 'N', 'O'), 0, SHEN_NAME4('K', 'U', 'D', 'O'), SHEN_NAME4('M', 'U', 'R', 'I'), SHEN_NAME4('F', 'L', 'D', '1'),
    SHEN_NAME4('F', 'L', 'D', '2'), SHEN_NAME4('F', 'L', 'D', '3'), SHEN_NAME4('F', 'L', 'D', '4'), SHEN_NAME4('F', 'L', 'D', '5'),
    SHEN_NAME4('F', 'L', 'D', '6'), SHEN_NAME4('F', 'L', 'D', '7'), SHEN_NAME4('F', 'L', 'D', '8'), SHEN_NAME4('F', 'L', 'D', '9'),
    SHEN_NAME4('F', 'L', 'D', 'A'), SHEN_NAME4('F', 'L', 'D', 'B'), SHEN_NAME4('F', 'L', 'D', 'C'), SHEN_NAME4('F', 'L', 'D', 'D'),
    SHEN_NAME4('K', 'E', 'B', 'E'), SHEN_NAME4('K', 'E', 'B', 'F'), SHEN_NAME4('K', 'E', 'B', 'G'), SHEN_NAME4('K', 'E', 'B', 'H'),
    SHEN_NAME4('K', 'E', 'B', 'I'), SHEN_NAME4('K', 'E', 'B', 'J'), SHEN_NAME4('K', 'E', 'B', 'K'), SHEN_NAME4('K', 'E', 'B', 'L'),
    SHEN_NAME4('Y', 'O', 'H', 'I'), SHEN_NAME4('N', 'G', 'A', 'I'), SHEN_NAME4('I', 'T', 'O', 'H'), SHEN_NAME4('S', 'K', 'R', 'D'),
    SHEN_NAME4('Y', 'J', 'I', 'H'), SHEN_NAME4('T', 'J', 'M', 'A'), SHEN_NAME4('J', 'O', 'N', 'O'), SHEN_NAME4('U', 'D', 'G', 'W'),
    SHEN_NAME4('O', 'K', 'Y', 'S'), SHEN_NAME4('I', 'S', 'D', 'A'), SHEN_NAME4('M', 'U', 'R', 'A'), SHEN_NAME4('S', 'N', 'G', 'A'),
    SHEN_NAME4('M', 'I', 'T', 'I'), SHEN_NAME4('M', 'S', 'T', 'A'), SHEN_NAME4('M', 'R', 'S', 'K'), SHEN_NAME4('M', 'N', 'W', 'A'),
    SHEN_NAME4('H', 'T', 'N', 'K'), SHEN_NAME4('H', 'R', 'S', 'K'), SHEN_NAME4('N', 'M', 'N', 'O'), SHEN_NAME4('I', 'S', 'Y', 'M'),
    SHEN_NAME4('K', 'Y', 'M', 'A'), SHEN_NAME4('E', 'N', 'K', 'I'), SHEN_NAME4('N', 'G', 'S', 'M'), SHEN_NAME4('T', 'K', 'H', 'S'),
    SHEN_NAME4('H', 'I', 'D', 'E'), SHEN_NAME4('K', 'T', 'R', 'O'), SHEN_NAME4('K', 'E', 'N', 'I'), SHEN_NAME4('K', 'Y', 'H', 'N'),
    SHEN_NAME4('Y', 'M', 'S', 'T'), SHEN_NAME4('S', 'N', 'D', 'O'), SHEN_NAME4('N', 'M', 'T', 'O'), SHEN_NAME4('K', 'W', 'M', 'T'),
    SHEN_NAME4('T', 'A', 'E', 'N'), SHEN_NAME4('S', 'Z', 'E', 'N'), SHEN_NAME4('K', 'Y', 'S', 'N'), SHEN_NAME4('S', 'A', 'T', 'O'),
    SHEN_NAME4('Y', 'S', 'K', 'T'), SHEN_NAME4('S', 'T', 'A', 'K'), SHEN_NAME4('I', 'Z', 'W', 'A'), 0, SHEN_NAME4('S', 'G', 'R', 'H'),
    SHEN_NAME4('M', 'T', 'R', 'I'), SHEN_NAME4('T', 'E', 'R', 'Y'), SHEN_NAME4('Y', 'K', 'H', 'I'), SHEN_NAME4('S', 'B', 'N', 'K'),
    SHEN_NAME4('D', 'T', 'R', 'Y'), 0, 0, SHEN_NAME4('R', 'I', 'N', 'S'), SHEN_NAME4('E', 'C', 'H', 'O'), 0, 0, SHEN_NAME4('R', 'K', 'K', 'I'), 0,
    SHEN_NAME4('G', 'R', 'K', 'N'), SHEN_NAME4('M', 'A', 'G', 'O'), SHEN_NAME4('C', 'H', 'R', 'L'), 0, SHEN_NAME4('M', 'O', 'R', 'N'),
    SHEN_NAME4('H', 'D', 'E', 'I'), SHEN_NAME4('T', 'E', 'Y', 'I'), SHEN_NAME4('T', 'O', 'M', 'H'), SHEN_NAME4('F', 'L', 'D', 'E'),
    SHEN_NAME4('F', 'L', 'D', 'F'), SHEN_NAME4('F', 'L', 'D', 'G'), SHEN_NAME4('T', 'M', 'H', 'N'), SHEN_NAME4('D', 'J', 'U', 'N'), 0,
    SHEN_NAME4('H', 'S', 'O', 'A'), SHEN_NAME4('G', 'J', 'H', 'M'), SHEN_NAME4('G', 'J', 'B', 'M'), SHEN_NAME4('G', 'J', 'H', 'F'),
    SHEN_NAME4('G', 'J', 'B', 'F'), SHEN_NAME4('Y', 'U', 'M', 'M'), SHEN_NAME4('S', 'Y', 'K', 'U'), SHEN_NAME4('H', 'T', 'S', 'K'),
    SHEN_NAME4('S', 'M', 'I', 'K'), SHEN_NAME4('S', 'N', 'J', 'Y'), SHEN_NAME4('S', 'I', 'N', 'F') SHEN_ARRAY_END};
#endif

uint32_t ResolveScenCharacterIndex(uint32_t value, int32_t reverse) {
    uint32_t index;
#if SHENMUE_IS_S1
    struct ScenCharacterNameTable {
        uint32_t names[301];
    } table;
    table = *((const struct ScenCharacterNameTable *)(&kValidScenCharacterNames[0]));
    if (reverse) {
        if (value >= 301)
            return 0;
        return table.names[value];
    }
    for (index = 0; index < 301; ++index) {
        if (table.names[index] == value)
            return index;
    }
    return 0;
#else
    uint32_t names[301];
    memcpy(names, (&kValidScenCharacterNames[0]), sizeof(names));
    if (!reverse)
        return names[value];
    for (index = 0; index < 301; ++index) {
        if (names[index] == value)
            return index;
    }
    return 0;
#endif
}

#endif
