#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/area_ycpa.hpp"
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/area_ycpa.hpp"
#include "s2/character.hpp"
#include "s2/debug.hpp"
#include "s2/event_runtime.hpp"
#include "s2/field_collision.hpp"
#include "s2/flag.hpp"
#include "s2/hand.hpp"
#include "s2/npc.hpp"
namespace shenmue::s2::areas {
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
int YcpaPlaceDiscoveryLeft(void) {
    EVT_AT_SetPos(YCPA_YUA, YCPA_BASE, 0, 0, 0, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EVT_AT_SetAngY(YCPA_YUA, YCPA_BASE, 0, 0);
#else
    EVT_AT_SetAng(YCPA_YUA, YCPA_BASE, 0, 0, 0, 0);
#endif
    EVT_AT_SetPos(YCPA_RYO, YCPA_BASE, 0.5f, 0, 2.9f, 0);
    EVT_AT_SetAngY(YCPA_RYO, YCPA_BASE, 22.5f, 0);
    EVT_AT_SetPos(YCPA_REN, YCPA_BASE, -0.8f, 0, 3.8f, 0);
    EVT_AT_SetAngY(YCPA_REN, YCPA_BASE, 337.5f, 0);
    return 0;
}
int YcpaPlaceDiscoveryRight(void) {
    EVT_AT_SetPos(YCPA_YUA, YCPA_BASE, 0, 0, 0, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EVT_AT_SetAngY(YCPA_YUA, YCPA_BASE, 0, 0);
#else
    EVT_AT_SetAng(YCPA_YUA, YCPA_BASE, 0, 0, 0, 0);
#endif
    EVT_AT_SetPos(YCPA_RYO, YCPA_BASE, -0.5f, 0, 2.9f, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EVT_AT_SetAngY(YCPA_RYO, YCPA_BASE, 22.5f, 0);
#else
    EVT_AT_SetAngY(YCPA_RYO, YCPA_BASE, -22.5f, 0);
#endif
    EVT_AT_SetPos(YCPA_REN, YCPA_BASE, 0.8f, 0, 3.8f, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EVT_AT_SetAngY(YCPA_REN, YCPA_BASE, 337.5f, 0);
#else
    EVT_AT_SetAngY(YCPA_REN, YCPA_BASE, 22.5f, 0);
#endif
    return 1;
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
void YcpaPlaceDiscoveryActors(bool reverse) {
    EVT_AT_SetPos(YCPA_YUA, YCPA_BASE, Vector3{.x = 0, .y = 0, .z = 0}, 0);
    EVT_AT_SetAng_Enqueue(YCPA_YUA, YCPA_BASE, 0, 0, 0, 0);
    EVT_AT_SetPos(YCPA_RYO, YCPA_BASE, Vector3{.x = reverse ? -0.5f : 0.5f, .y = 0, .z = 2.900000095367431641f}, 0);
    EVT_AT_SetAngY(YCPA_RYO, YCPA_BASE, reverse ? -22.5f : 22.5f, 0);
    EVT_AT_SetPos(YCPA_REN, YCPA_BASE, Vector3{.x = reverse ? 0.800000011920928955f : -0.800000011920928955f, .y = 0, .z = 3.799999952316284180f}, 0);
    EVT_AT_SetAngY(YCPA_REN, YCPA_BASE, reverse ? 22.5f : 337.5f, 0);
}
#endif


#if defined(SHENMUE_EVENT_OVERLAY)
int YcpaDiscoverySightLinesClear(void) {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    Vector3 points[3], intersection;
    int first, second;
#else
    Vector3 points[4];
    Vector3i rotations[3];
    Vector3 intersection;
    Vector3 offset = {0, 0, 0.5f};
    Vector3 translated;
    int second, index;
#endif
    FTBL.GetCharaPosition(YCPA_RYO, 0xffffffff, points + 0, 0x40000000);
    FTBL.GetCharaPosition(YCPA_REN, 0xffffffff, points + 1, 0x40000000);
    FTBL.GetCharaPosition(YCPA_YUA, 0xffffffff, points + 2, 0x40000000);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.GetScenarioCharacterEulerAngles(YCPA_RYO, rotations + 0, 0x40000000);
    FTBL.GetScenarioCharacterEulerAngles(YCPA_REN, rotations + 1, 0x40000000);
    FTBL.GetScenarioCharacterEulerAngles(YCPA_YUA, rotations + 2, 0x40000000);
#endif
    points[0].y += 1;
    points[1].y += 1;
    points[2].y += 1;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    for (first = 0; first < 3; first++) {
        for (second = first + 1; second < 3; second++)
            if (FTBL.FindNearestRayIntersection(&intersection, points + first, points + second))
#else
    for (index = 0; index < 3; index++) {
        translated = offset;
        FTBL.ApplyScenarioTranslationAndRotation(points + index, rotations + index, &translated);
        points[index] = translated;
    }
    translated.x = -0.75f;
    translated.y = 1.9f;
    translated.z = 5.5f;
    rotations[0].x = 0;
    rotations[0].y = 0;
    rotations[0].z = 0;
    FTBL.ApplyScenarioTranslationAndRotation(points + 3, rotations, &translated);
    for (index = 0; index < 4; index++) {
        for (second = index + 1; second < 4; second++) {
            if (FTBL.FindNearestRayIntersection(&intersection, points + index, points + second))
#endif
                return 0;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            if (FTBL.RaycastInWorldGrid(&intersection, points + index, 0.5f))
                return 0;
        }
#endif
    }
    return 1;
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
bool YcpaDiscoverySightLinesClear() {
    Vector3 points[4];
    Vector3i rotations[3];
    EV_GetCharaPosition(YCPA_RYO, CHARACTER_TRANSLATION_ROOT, &points[0], EventTransformFlags::World);
    EV_GetCharaPosition(YCPA_REN, CHARACTER_TRANSLATION_ROOT, &points[1], EventTransformFlags::World);
    EV_GetCharaPosition(YCPA_YUA, CHARACTER_TRANSLATION_ROOT, &points[2], EventTransformFlags::World);
    GetScenarioCharacterEulerAngles(YCPA_RYO, &rotations[0], EventTransformFlags::World);
    GetScenarioCharacterEulerAngles(YCPA_REN, &rotations[1], EventTransformFlags::World);
    GetScenarioCharacterEulerAngles(YCPA_YUA, &rotations[2], EventTransformFlags::World);
    points[0].y += 1;
    points[1].y += 1;
    points[2].y += 1;
    for (std::int32_t index = 0; index < 3; ++index) {
        Vector3 offset{.x = 0, .y = 0, .z = 0.5f};
        scenApplyTransRot(&points[index], &rotations[index], &offset);
        points[index] = offset;
    }
    Vector3 discardedOffset{.x = -0.75f, .y = 1.899999976158142090f, .z = 5.5f};
    rotations[0] = {.x = 0, .y = 0, .z = 0};
    scenApplyTransRot(&points[3], &rotations[0], &discardedOffset);
    Vector3 intersection;
    for (std::int32_t first = 0; first < 4; ++first) {
        for (std::int32_t second = first + 1; second < 4; ++second) {
            if (FindNearestRayIntersection(&intersection, &points[first], &points[second]) || RaycastInWorldGrid(intersection, points[first], 0.5f))
                return false;
        }
    }
    return true;
}
#endif


#if defined(SHENMUE_EVENT_OVERLAY)
void YcpaSetCharacterMidpoint(shen_name first, shen_name second) {
    Vector3 position, other;
    FTBL.GetCharaPosition(first, 0xffffffff, &position, 0x40000000);
    FTBL.GetCharaPosition(second, 0xffffffff, &other, 0x40000000);
    position.x = (position.x + other.x) * 0.5f;
    position.y = (position.y + other.y) * 0.5f;
    position.z = (position.z + other.z) * 0.5f;
    FTBL.EV_AT_SetPos(SHEN_NAME4('D', 'U', 'M', '_'), 0x78000000, &position);
}
#elif !defined(SHENMUE_EVENT_OVERLAY)
void YcpaSetCharacterMidpoint(shen_name first, shen_name second) {
    Vector3 position, other;
    EV_GetCharaPosition(first, CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::World);
    EV_GetCharaPosition(second, CHARACTER_TRANSLATION_ROOT, &other, EventTransformFlags::World);
    position.x = (other.x + position.x) * 0.5f;
    position.z = (other.z + position.z) * 0.5f;
    position.y = (other.y + position.y) * 0.5f;
    EV_AT_SetPos(YCPA_RYOD, EventTransformFlags::World | EventTransformFlags::AllAxes, position);
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
bool YcpaSelectDiscoveryPlacement(bool followUp) {
    for (shen_name character : {YCPA_RYO, YCPA_REN, YCPA_YUA}) {
        SetHighModelXYZ(ctrlGetScenarioChara(character), 1, 0, 0);
        SetHighModelXYZ(ctrlGetScenarioChara(character), 1, 1, 0);
    }
    Vector3 original;
    Vector3i originalAngle{};
    if (!followUp) {
        EV_GetCharaPosition(YCPA_YUA, CHARACTER_TRANSLATION_ROOT, &original, EventTransformFlags::World);
        GetScenarioCharacterEulerAngles(YCPA_YUA, &originalAngle, EventTransformFlags::World);
    }
    for (shen_name character : {YCPA_RYO, YCPA_REN, YCPA_YUA})
        EV_SetCharaControllerFlags(character, ApplyGravity, NpcCharacterControllerState::Enabled);
    for (shen_name character : {YCPA_RYO, YCPA_REN, YCPA_YUA})
        EV_SetCharaControllerFlags(character, UpdateHeight | ApplyGravity, NpcCharacterControllerState::Enabled);
    if (followUp) {
        EV_GetCharaPosition(YCPA_YUA, CHARACTER_TRANSLATION_ROOT, &original, EventTransformFlags::World);
        GetScenarioCharacterEulerAngles(YCPA_YUA, &originalAngle, EventTransformFlags::World);
    }
    const Vector3 corner{.x = 251.6999969482421875f, .y = 100, .z = 203};
    if (ComputeAngle(corner, 3, 0, 0x8000, original)) {
        EV_AT_SetPos(YCPA_YUA, EventTransformFlags::World | EventTransformFlags::AllAxes, corner);
        EV_AT_SetAngY(YCPA_YUA, EventTransformFlags::World | EventTransformFlags::AllAxes, Vector3i{.x = 0, .y = 12288, .z = 0});
    }
    EVT_AT_SetPos(YCPA_BASE, YCPA_YUA, Vector3{.x = 0, .y = 0, .z = 0}, 0);
    EVT_AT_SetAngY(YCPA_BASE, YCPA_YUA, followUp ? 180.0f : 0.0f, 0);
    Vector3i baseAngle;
    GetScenarioCharacterEulerAngles(YCPA_BASE, &baseAngle, EventTransformFlags::World);
    bool reverse = false, placed = false;
    for (std::int32_t orientation = 0; orientation < 2 && !placed; ++orientation) {
        for (std::int32_t attempt = 0; attempt < 48; ++attempt) {
            const float sign = static_cast<float>(attempt % 2) * -1.0f;
            const float degrees = (((sign + sign) + 1.0f) * (static_cast<float>(attempt + 1) * 0.5f)) * 7.5f;
            EVT_AT_SetAngY(YCPA_BASE, YCPA_BASE, degrees, 0);
            reverse = orientation != 0;
            YcpaPlaceDiscoveryActors(reverse);
            placed = YcpaDiscoverySightLinesClear();
            if (placed)
                break;
            EV_AT_SetAngY(YCPA_BASE, EventTransformFlags::World | EventTransformFlags::AllAxes, baseAngle);
        }
    }
    if (followUp)
        EV_debug_log("YCPA\\eYCPA_et_yuan_pa.c", 1404, "X : %3.2f Y : %3.2f Z : %3.2f AngY %3.2f\n", original.x, original.y, original.z,
            static_cast<float>(originalAngle.y) / 182.04445f);
    else
        EV_debug_log("YCPA\\eYCPA_et_yuan_pa.c", 1253, "X : %3.2f Y : %3.2f Z : %3.2f AngY %3.2f\n", original.x, original.y, original.z);
    return reverse;
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)

} // namespace shenmue::s2::areas
#endif
