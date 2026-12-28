#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2 && (!SHENMUE_S2_GCC295 || defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM))

#include "s2/hand_dc.hpp"

namespace shenmue {
namespace s2 {

// @verified - d
void InitializeHandPoseNullsub() {
}

std::int32_t HandStateUnusedNullsubA() {
    return 0;
}

std::int32_t HandStateUnusedNullsubB() {
    return 0;
}

// @verified - d
std::int32_t PlayerBusyCheckNullsub() {
    return -1;
}

std::int32_t HandModelUnusedNullsubA() {
    return -1;
}

std::int32_t HandModelUnusedNullsubB() {
    return -1;
}

std::int32_t HandModelUnusedNullsubC() {
    return -1;
}

std::int32_t HandModelUnusedNullsubD() {
    return -1;
}

std::int32_t HandModelUnusedNullsubE() {
    return -1;
}

std::int32_t HandModelUnusedNullsubF() {
    return -1;
}

std::int32_t HandModelUnusedNullsubG() {
    return -1;
}

std::int32_t HandModelUnusedNullsubH() {
    return -1;
}

std::int32_t HandModelUnusedNullsubI() {
    return -1;
}

std::int32_t HandModelUnusedNullsubJ() {
    return -1;
}

std::int32_t HandModelUnusedNullsubK() {
    return -1;
}

std::int32_t HandModelUnusedNullsubL() {
    return -1;
}

std::int32_t HandModelUnusedNullsubM() {
    return -1;
}

void HandModelUnusedNullsubN() {
}

// @verified - d
void mhndSetPrimaryRotation(CharacterHandComponent *hand, std::int32_t x, std::int32_t y, std::int32_t z) {
    if (hand->primaryNode) {
        Vector3i rotation;
        rotation.x = x;
        rotation.y = y;
        rotation.z = z;
        SetHandPrimaryRotation(hand, rotation.x, rotation.y, rotation.z);
    }
}

// @verified - d
void mhndGetPrimaryRotation(const CharacterHandComponent *hand, Vector3i *rotation) {
    if (!hand->primaryNode) {
        rotation->z = 0;
        rotation->y = 0;
        rotation->x = 0;
    } else
        GetHandPrimaryNodeRotation(*hand, *rotation);
}

} // namespace s2
} // namespace shenmue

#endif
