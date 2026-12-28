#pragma once

#include "common/types.hpp"
#include <cstdint>

namespace shenmue { namespace s2 {

struct Shenmue1SaveAreaMapping {
    std::uint32_t mapId;
    std::int32_t saveAreaId;
};

static const Shenmue1SaveAreaMapping shenmue1SaveAreaMappings[] = {
    {SHEN_NAME4('D', '0', '0', '0'), 0x63},
        {SHEN_NAME4('J', 'D', '0', '0'), 0x13},
            {SHEN_NAME4('J', 'U', '0', '0'), 0x0f},
                {SHEN_NAME4('J', 'H', 'D', '0'), 0x10},
                    {SHEN_NAME4('M', 'N', '0', '1'), 0x55},
                        {SHEN_NAME4('M', 'O', '0', '1'), 0x5f},
                            {SHEN_NAME4('Y', 'D', 'B', '1'), 0x0e},
                                {SHEN_NAME4('M', 'S', '0', '8'), 0x4c},
                                    {SHEN_NAME4('D', 'S', 'B', 'A'), 0x31},
                                        {SHEN_NAME4('D', 'C', 'H', 'A'), 0x29},
                                            {SHEN_NAME4('D', 'P', 'I', 'A'), 0x38},
                                                {SHEN_NAME4('D', 'K', 'P', 'A'), 0x39},
                                                    {SHEN_NAME4('D', 'R', 'S', 'A'), 0x2e},
                                                        {SHEN_NAME4('D', 'A', 'Z', 'A'), 0x28},
                                                            {SHEN_NAME4('D', 'B', 'H', 'B'), 0x2a},
                                                                {SHEN_NAME4('J', 'A', 'B', 'E'), 0x17},
                                                                    {SHEN_NAME4('D', 'R', 'M', 'E'), 0x3a},
                                                                        {SHEN_NAME4('D', 'S', 'K', 'I'), 0x26},
                                                                            {SHEN_NAME4('D', 'S', 'L', 'I'), 0x37},
                                                                                {SHEN_NAME4('D', 'M', 'A', 'J'), 0x35},
                                                                                    {SHEN_NAME4('D', 'C', 'B', 'N'), 0x32},
                                                                                        {SHEN_NAME4('D', 'U', 'R', 'N'), 0x34},
                                                                                            {SHEN_NAME4('J', 'O', 'M', 'O'), 0x00},
                                                                                                {SHEN_NAME4('D', 'B', 'Y', 'O'), 0x2b},
                                                                                                    {SHEN_NAME4('T', 'A', 'T', 'Q'), 0x2d},
                                                                                                        {SHEN_NAME4('M', 'S', '8', 'S'), 0x53},
                                                                                                            {SHEN_NAME4('D', 'S', 'U', 'S'), 0x33},
                                                                                                                {SHEN_NAME4('D', 'G', 'C', 'T'), 0x25},
                                                                                                                    {SHEN_NAME4('D', 'R', 'H', 'T'), 0x2f},
                                                                                                                        {SHEN_NAME4('D', 'S', 'L', 'T'), 0x36},
                                                                                                                            {SHEN_NAME4('M', 'K', 'Y', 'U'), 0x61},
                                                                                                                                {SHEN_NAME4('D', 'T', 'K', 'Y'), 0x30},
                                                                                                                                    {SHEN_NAME4('M', 'K', 'S', 'G'), 0x46},
                                                                                                                                        {SHEN_NAME4('D', 'K', 'T', 'Y'), 0x27},
                                                                                                                                            {SHEN_NAME4('D', 'J', 'A', 'Z'),
                                                                                                                                                 0x2c},
                                                                                                                                                {SHEN_NAME4('D', 'Y', 'K', 'Z'),
                                                                                                                                                     0x3b},
                                                                                                                                                    {SHEN_NAME4('M', 'F', 'S', 'Y'),
                                                                                                                                                         0x64},
                                                                                                                                                        {0, -1},
};

typedef char SaveAreaMappingLayout[(sizeof(Shenmue1SaveAreaMapping) == 8) ? 1 : -1];

} } // namespace shenmue::s2
