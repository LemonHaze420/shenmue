#pragma once
#include "s2/areas/area_etrk.hpp"
#if defined(SHENMUE_EVENT_OVERLAY)
void *memset(void *,int,unsigned int);
void RunEtrk(unsigned int entry) __attribute__((section(".text.entry")));
void EtrkSetUp(EtrkWork *work);
void EtrkPrepareExit(EtrkWork *work);
void EtrkExit(EtrkWork *work);
void EtrkMain(void *data);
void EtrkIntroduction(EtrkWork *work);
void PlaceEtrkKey(shen_name character,float fraction,int delay);
int EtrkPrepareKeys(EtrkWork *work);
int EtrkPollKeys(EtrkWork *work);
int EtrkTryKey(EtrkWork *work);
void OpenEtrkBoardFrame(void *data);
void QueueOpenEtrkBoard(shen_name character,int delay);
void EtrkOpenBoard(EtrkWork *work);
int EtrkPrepareSwitches(EtrkWork *work);
int EtrkPollSwitches(EtrkWork *work);
void EtrkPressSwitch(EtrkWork *work);
void EtrkSetPower(EtrkWork *work);
void EtrkSetParts(EtrkWork *work,int delay);
void EtrkPartCallback(void *data);
void SetEtrkPart(shen_name character,int part,Vector3 *position,Vector3i *rotation,int delay);
void EtrkLightCallback(void *data);
void QueueEtrkLight(int operation,int enabled,int delay);
int ConfigureAreaElevatorLamp(int enabled);
#else
namespace shenmue::s2::areas {
inline constexpr std::uint32_t ETRK_IDLE_MOTION = 0xf003, ETRK_TURN_MOTION = 0x2c41, ETRK_OPEN_MOTION = 0x2c42;
inline constexpr std::uint32_t ETRK_KEY_MOTION = 0x2c43, ETRK_WRONG_KEY_MOTION = 0x2c44, ETRK_MOTION_FLAGS = 0x40000000U;
void EtrkSetUp(EtrkWork &work);
void EtrkIntroduction(EtrkWork &work);
std::int32_t EtrkPrepareKeys(EtrkWork &work);
std::int32_t EtrkPollKeys(EtrkWork &work);
std::int32_t EtrkTryKey(EtrkWork &work);
void EtrkOpenBoard(EtrkWork &work);
void EtrkPrepareSwitches(EtrkWork &work);
std::int32_t EtrkPollSwitches(EtrkWork &work);
void EtrkPrepareExit(EtrkWork &work);
void EtrkExit();
} // namespace shenmue::s2::areas

#endif
