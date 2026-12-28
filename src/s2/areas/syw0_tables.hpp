#ifndef SHENMUE_SYW0_TABLES_HPP
#define SHENMUE_SYW0_TABLES_HPP

#define SYW0_SMOKE_POSITIONS_VALUES                                                                                                                            \
    {                                                                                                                                                          \
        {.x = 330.6400146484375f, .y = 128.0500030517578f, .z = 268.0f}, {                                                                                     \
            .x = 341.2099914550781f, .y = 128.0500030517578f, .z = 268.0f                                                                                      \
        }                                                                                                                                                      \
    }
#define SYW0_DUMMY_WEIGHT_POSITION_VALUES                                                                                                                      \
    { .x = 333.92999267578125f, .y = 126.97000122070312f, .z = 233.74000549316406f }
#define SYW0_DUMMY_FORCE_POSITION_VALUES                                                                                                                       \
    { .x = 331.6000061035156f, .y = 126.97000122070312f, .z = 234.0f }
#define SYW0_TEACHER_WEIGHT_POSITION_VALUES                                                                                                                    \
    { .x = 333.1000061035156f, .y = 126.97000122070312f, .z = 232.02000427246094f }
#define SYW0_OPPONENT_FORCE_POSITION_VALUES                                                                                                                    \
    { .x = 331.6000061035156f, .y = 126.97000122070312f, .z = 233.6999969482422f }
#define SYW0_DEMONSTRATION_FORCE_POSITION_VALUES                                                                                                               \
    { .x = 331.3800048828125f, .y = 126.97000122070312f, .z = 235.69000244140625f }
#define SYW0_GATE_OPPONENT_POSITION_VALUES                                                                                                                     \
    { .x = 331.6000061035156f, .y = 126.97000122070312f, .z = 233.89999389648438f }
#define SYW0_GATE_PLAYER_POSITION_VALUES                                                                                                                       \
    { .x = 331.29998779296875f, .y = 126.97000122070312f, .z = 235.57000732421875f }
#define SYW0_PLAYER_FORCE_POSITION_VALUES                                                                                                                      \
    { .x = 331.29998779296875f, .y = 126.97000122070312f, .z = 235.77000427246094f }
#define SYW0_PLAYER_WEIGHT_POSITION_VALUES                                                                                                                     \
    { .x = 331.92999267578125f, .y = 126.97000122070312f, .z = 233.8000030517578f }
#define SYW0_DEMONSTRATION_WEIGHT_POSITION_VALUES                                                                                                              \
    { .x = 331.3800048828125f, .y = 126.97000122070312f, .z = 235.69000244140625f }
#define SYW0_TEACHER_FORCE_POSITION_VALUES                                                                                                                     \
    { .x = 330.04998779296875f, .y = 126.97000122070312f, .z = 234.42999267578125f }
#define SYW0_OPPONENT_WEIGHT_POSITION_VALUES                                                                                                                   \
    { .x = 333.92999267578125f, .y = 126.97000122070312f, .z = 233.74000549316406f }
#define SYW0_RAIN_CLIP_VALUES                                                                                                                                  \
    {                                                                                                                                                          \
        {.x = 342.9700927734375f, .y = 226.9893035888672f}, {.x = 353.7340087890625f, .y = 226.9866943359375f},                                                \
            {.x = 353.706787109375f, .y = 236.87100219726562f}, {.x = 342.87921142578125f, .y = 236.9113006591797f}, {                                         \
            .x = 126.0999984741211f, .y = 133.89840698242188f                                                                                                  \
        }                                                                                                                                                      \
    }
#define SYW0_PARTICLE_CLIP_VALUES                                                                                                                              \
    {                                                                                                                                                          \
        {.x = 329.4164123535156f, .y = 238.5950927734375f}, {.x = 343.948486328125f, .y = 238.57110595703125f},                                                \
            {.x = 343.9844055175781f, .y = 262.45001220703125f}, {.x = 329.45709228515625f, .y = 262.3843078613281f}, {                                        \
            .x = 126.19999694824219f, .y = 136.99859619140625f                                                                                                 \
        }                                                                                                                                                      \
    }
#define SYW0_FORCE_LCD_VALUES                                                                                                                                  \
    {                                                                                                                                                          \
        0x6, 0x20, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, \
            0x0, 0x0, 0x0, 0x83, 0x87, 0xf, 0x3, 0xf0, 0x1, 0x82, 0x49, 0x9, 0x2, 0x10, 0x2, 0x82, 0x49, 0x9, 0x4, 0x8, 0x4, 0x81, 0x32, 0x9, 0x4, 0xc8, 0x8,  \
            0xf1, 0x32, 0x79, 0xe9, 0x24, 0x10, 0x10, 0x84, 0x40, 0x29, 0x24, 0x20, 0x10, 0x84, 0x40, 0x29, 0xe4, 0x10, 0x10, 0x84, 0x40, 0x28, 0x4, 0x8,      \
            0xf1, 0x32, 0x79, 0xe8, 0x4, 0x4, 0x81, 0x32, 0x9, 0x9, 0xe4, 0x2, 0x82, 0x49, 0x9, 0x9, 0x24, 0x1, 0x82, 0x49, 0x9, 0x9, 0x24, 0x0, 0x83, 0x87,   \
            0xf, 0xf, 0x3c, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,  \
            0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,   \
            0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0    \
    }
#define SYW0_WEIGHT_LCD_VALUES                                                                                                                                 \
    {                                                                                                                                                          \
        0x6, 0x20, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x80, 0x0, 0x0, 0x0, 0x0, 0x1,     \
            0x80, 0x0, 0x0, 0x0, 0x0, 0x2, 0x80, 0x0, 0x0, 0x0, 0x0, 0x4, 0x80, 0x0, 0x0, 0x0, 0x0, 0x8, 0x80, 0x0, 0x0, 0x0, 0x0, 0x10, 0x80, 0x0, 0x0, 0x0,  \
            0x0, 0x20, 0xfe, 0x0, 0x0, 0x0, 0x0, 0x40, 0x2, 0x0, 0x0, 0x0, 0x0, 0x80, 0x2, 0x0, 0x0, 0x0, 0x0, 0x40, 0x2, 0x0, 0x0, 0x0, 0x0, 0x20, 0xfe, 0x0, \
            0x0, 0x0, 0x0, 0x10, 0x80, 0x0, 0x0, 0x0, 0x0, 0x8, 0x80, 0x0, 0x0, 0x0, 0x0, 0x4, 0x80, 0x0, 0x0, 0x0, 0x0, 0x2, 0x80, 0x0, 0x0, 0x0, 0x0, 0x1,   \
            0x80, 0x0, 0x0, 0x0, 0x0, 0x0, 0x80, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, \
            0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0,   \
            0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0                                  \
    }

#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/area_syw0.hpp"
namespace shenmue::s2::areas {
inline constexpr Vector3 SYW0_SMOKE_POSITIONS[] = SYW0_SMOKE_POSITIONS_VALUES;
inline constexpr Vector3 SYW0_DUMMY_WEIGHT_POSITION = SYW0_DUMMY_WEIGHT_POSITION_VALUES;
inline constexpr Vector3 SYW0_DUMMY_FORCE_POSITION = SYW0_DUMMY_FORCE_POSITION_VALUES;
inline constexpr Vector3 SYW0_TEACHER_WEIGHT_POSITION = SYW0_TEACHER_WEIGHT_POSITION_VALUES;
inline constexpr Vector3 SYW0_OPPONENT_FORCE_POSITION = SYW0_OPPONENT_FORCE_POSITION_VALUES;
inline constexpr Vector3 SYW0_DEMONSTRATION_FORCE_POSITION = SYW0_DEMONSTRATION_FORCE_POSITION_VALUES;
inline constexpr Vector3 SYW0_GATE_OPPONENT_POSITION = SYW0_GATE_OPPONENT_POSITION_VALUES;
inline constexpr Vector3 SYW0_GATE_PLAYER_POSITION = SYW0_GATE_PLAYER_POSITION_VALUES;
inline constexpr Vector3 SYW0_PLAYER_FORCE_POSITION = SYW0_PLAYER_FORCE_POSITION_VALUES;
inline constexpr Vector3 SYW0_PLAYER_WEIGHT_POSITION = SYW0_PLAYER_WEIGHT_POSITION_VALUES;
inline constexpr Vector3 SYW0_DEMONSTRATION_WEIGHT_POSITION = SYW0_DEMONSTRATION_WEIGHT_POSITION_VALUES;
inline constexpr Vector3 SYW0_TEACHER_FORCE_POSITION = SYW0_TEACHER_FORCE_POSITION_VALUES;
inline constexpr Vector3 SYW0_OPPONENT_WEIGHT_POSITION = SYW0_OPPONENT_WEIGHT_POSITION_VALUES;
inline constexpr Vector2 SYW0_RAIN_CLIP[] = SYW0_RAIN_CLIP_VALUES;
inline constexpr Vector2 SYW0_PARTICLE_CLIP[] = SYW0_PARTICLE_CLIP_VALUES;
inline constexpr Vector3 SYW0_BASE_POSITION{.x = 332.3f, .y = 126.97f, .z = 234.3f};
inline constexpr std::uint8_t SYW0_FORCE_LCD[200] = SYW0_FORCE_LCD_VALUES;
inline constexpr std::uint8_t SYW0_WEIGHT_LCD[200] = SYW0_WEIGHT_LCD_VALUES;
} // namespace shenmue::s2::areas
#endif
#endif
