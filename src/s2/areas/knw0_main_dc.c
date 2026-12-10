#include "area_knw0.hpp"
shen_name knw0RetainedTeacherCharacters[2] = {KNW0_KNK, 0xffffffff};
const shen_name knw0Characters[3] = {KNW0_RYO, KNW0_KNK, 0xffffffff};
Vector3 knmnPlayerPracticePosition = {335.100006f, 127.0f, 268.399994f};
Vector3 knmnTeacherPracticePosition = {338.399994f, 127.0f, 268.5f};
int knmnPlayerPracticeYaw = 0xc000, knmnTeacherPracticeYaw = 0x4000;
#define KNW0_NATIVE_MAIN 1
#include "area_knw0.cpp"
#undef KNW0_NATIVE_MAIN
#define KNW0_NATIVE_ACTORS 1
#include "knw0_sequence.cpp"
#undef KNW0_NATIVE_ACTORS
#define KNW0_NATIVE_CAPTURE 1
#include "knw0_practice.cpp"
#undef KNW0_NATIVE_CAPTURE
#define KNW0_NATIVE_RESTORE 1
#include "knw0_sequence.cpp"
#undef KNW0_NATIVE_RESTORE
