#pragma once

#if defined(__cplusplus) && !defined(SHENMUE_EVENT_OVERLAY)
#include "common/types.hpp"

namespace shenmue {
namespace s2 {

#if SHENMUE_S2_GCC295
using ::shenmue::shen_name;
#endif

#if SHENMUE_S2_GCC295
#define AREA_AB00 shen_name(SHEN_NAME4('A', 'B', '0', '0'))
#define AREA_AB20 shen_name(SHEN_NAME4('A', 'B', '2', '0'))
#define AREA_AK00 shen_name(SHEN_NAME4('A', 'K', '0', '0'))
#define AREA_AR01 shen_name(SHEN_NAME4('A', 'R', '0', '1'))
#define AREA_AR02 shen_name(SHEN_NAME4('A', 'R', '0', '2'))
#define AREA_AR03 shen_name(SHEN_NAME4('A', 'R', '0', '3'))
#define AREA_ARK0 shen_name(SHEN_NAME4('A', 'R', 'K', '0'))
#define AREA_Q100 shen_name(SHEN_NAME4('Q', '1', '0', '0'))
#define AREA_QR00 shen_name(SHEN_NAME4('Q', 'R', '0', '0'))
#define AREA_WB00 shen_name(SHEN_NAME4('W', 'B', '0', '0'))
#define AREA_WK00 shen_name(SHEN_NAME4('W', 'K', '0', '0'))
#define AREA_WN00 shen_name(SHEN_NAME4('W', 'N', '0', '0'))
#define AREA_WS00 shen_name(SHEN_NAME4('W', 'S', '0', '0'))
#define AREA_0001 shen_name(SHEN_NAME4('0', '0', '0', '1'))
#define AREA_0266 shen_name(SHEN_NAME4('0', '2', '6', '6'))
#define AREA_0271 shen_name(SHEN_NAME4('0', '2', '7', '1'))
#define AREA_0273 shen_name(SHEN_NAME4('0', '2', '7', '3'))
#define AREA_0274 shen_name(SHEN_NAME4('0', '2', '7', '4'))
#define AREA_0275 shen_name(SHEN_NAME4('0', '2', '7', '5'))
#define AREA_0276 shen_name(SHEN_NAME4('0', '2', '7', '6'))
#define AREA_0277 shen_name(SHEN_NAME4('0', '2', '7', '7'))
#define AREA_0278 shen_name(SHEN_NAME4('0', '2', '7', '8'))
#define AREA_0282 shen_name(SHEN_NAME4('0', '2', '8', '2'))
#define AREA_0289 shen_name(SHEN_NAME4('0', '2', '8', '9'))
#define AREA_028E shen_name(SHEN_NAME4('0', '2', '8', 'E'))
#define AREA_0290 shen_name(SHEN_NAME4('0', '2', '9', '0'))
#define AREA_0291 shen_name(SHEN_NAME4('0', '2', '9', '1'))
#define AREA_0297 shen_name(SHEN_NAME4('0', '2', '9', '7'))
#define AREA_0307 shen_name(SHEN_NAME4('0', '3', '0', '7'))
#define AREA_0308 shen_name(SHEN_NAME4('0', '3', '0', '8'))
#define AREA_0309 shen_name(SHEN_NAME4('0', '3', '0', '9'))
#define AREA_031E shen_name(SHEN_NAME4('0', '3', '1', 'E'))
#define AREA_0324 shen_name(SHEN_NAME4('0', '3', '2', '4'))
#define AREA_0337 shen_name(SHEN_NAME4('0', '3', '3', '7'))
#define AREA_0339 shen_name(SHEN_NAME4('0', '3', '3', '9'))
#define AREA_0340 shen_name(SHEN_NAME4('0', '3', '4', '0'))
#define AREA_0361 shen_name(SHEN_NAME4('0', '3', '6', '1'))
#define AREA_0362 shen_name(SHEN_NAME4('0', '3', '6', '2'))
#define AREA_0364 shen_name(SHEN_NAME4('0', '3', '6', '4'))
#define AREA_039E shen_name(SHEN_NAME4('0', '3', '9', 'E'))
#define AREA_0404 shen_name(SHEN_NAME4('0', '4', '0', '4'))
#define AREA_048E shen_name(SHEN_NAME4('0', '4', '8', 'E'))
#define AREA_0500 shen_name(SHEN_NAME4('0', '5', '0', '0'))
#define AREA_0502 shen_name(SHEN_NAME4('0', '5', '0', '2'))
#define AREA_0504 shen_name(SHEN_NAME4('0', '5', '0', '4'))
#define AREA_0505 shen_name(SHEN_NAME4('0', '5', '0', '5'))
#define AREA_0507 shen_name(SHEN_NAME4('0', '5', '0', '7'))
#define AREA_0509 shen_name(SHEN_NAME4('0', '5', '0', '9'))
#define AREA_0510 shen_name(SHEN_NAME4('0', '5', '1', '0'))
#define AREA_0512 shen_name(SHEN_NAME4('0', '5', '1', '2'))
#define AREA_0514 shen_name(SHEN_NAME4('0', '5', '1', '4'))
#define AREA_0516 shen_name(SHEN_NAME4('0', '5', '1', '6'))
#define AREA_0517 shen_name(SHEN_NAME4('0', '5', '1', '7'))
#define AREA_0518 shen_name(SHEN_NAME4('0', '5', '1', '8'))
#define AREA_0519 shen_name(SHEN_NAME4('0', '5', '1', '9'))
#define AREA_0521 shen_name(SHEN_NAME4('0', '5', '2', '1'))
#define AREA_0523 shen_name(SHEN_NAME4('0', '5', '2', '3'))
#define AREA_0524 shen_name(SHEN_NAME4('0', '5', '2', '4'))
#define AREA_0525 shen_name(SHEN_NAME4('0', '5', '2', '5'))
#define AREA_0527 shen_name(SHEN_NAME4('0', '5', '2', '7'))
#define AREA_0528 shen_name(SHEN_NAME4('0', '5', '2', '8'))
#define AREA_0529 shen_name(SHEN_NAME4('0', '5', '2', '9'))
#define AREA_0530 shen_name(SHEN_NAME4('0', '5', '3', '0'))
#define AREA_0531 shen_name(SHEN_NAME4('0', '5', '3', '1'))
#define AREA_0537 shen_name(SHEN_NAME4('0', '5', '3', '7'))
#define AREA_0538 shen_name(SHEN_NAME4('0', '5', '3', '8'))
#define AREA_053E shen_name(SHEN_NAME4('0', '5', '3', 'E'))
#define AREA_0540 shen_name(SHEN_NAME4('0', '5', '4', '0'))
#define AREA_0541 shen_name(SHEN_NAME4('0', '5', '4', '1'))
#define AREA_0543 shen_name(SHEN_NAME4('0', '5', '4', '3'))
#define AREA_0545 shen_name(SHEN_NAME4('0', '5', '4', '5'))
#define AREA_0547 shen_name(SHEN_NAME4('0', '5', '4', '7'))
#define AREA_0549 shen_name(SHEN_NAME4('0', '5', '4', '9'))
#define AREA_054E shen_name(SHEN_NAME4('0', '5', '4', 'E'))
#define AREA_063E shen_name(SHEN_NAME4('0', '6', '3', 'E'))
#define AREA_122E shen_name(SHEN_NAME4('1', '2', '2', 'E'))
#define AREA_188E shen_name(SHEN_NAME4('1', '8', '8', 'E'))
#define AREA_192E shen_name(SHEN_NAME4('1', '9', '2', 'E'))
#define AREA_194E shen_name(SHEN_NAME4('1', '9', '4', 'E'))
#define AREA_202E shen_name(SHEN_NAME4('2', '0', '2', 'E'))
#define AREA_234E shen_name(SHEN_NAME4('2', '3', '4', 'E'))
#define AREA_235E shen_name(SHEN_NAME4('2', '3', '5', 'E'))
#define AREA_246E shen_name(SHEN_NAME4('2', '4', '6', 'E'))
#define AREA_253E shen_name(SHEN_NAME4('2', '5', '3', 'E'))
#define AREA_275E shen_name(SHEN_NAME4('2', '7', '5', 'E'))
#define AREA_280E shen_name(SHEN_NAME4('2', '8', '0', 'E'))
#define AREA_282E shen_name(SHEN_NAME4('2', '8', '2', 'E'))
#define AREA_284E shen_name(SHEN_NAME4('2', '8', '4', 'E'))
#define AREA_290E shen_name(SHEN_NAME4('2', '9', '0', 'E'))
#define AREA_301E shen_name(SHEN_NAME4('3', '0', '1', 'E'))
#define AREA_302E shen_name(SHEN_NAME4('3', '0', '2', 'E'))
#define AREA_303E shen_name(SHEN_NAME4('3', '0', '3', 'E'))
#define AREA_329E shen_name(SHEN_NAME4('3', '2', '9', 'E'))
#define AREA_347E shen_name(SHEN_NAME4('3', '4', '7', 'E'))
#define AREA_527E shen_name(SHEN_NAME4('5', '2', '7', 'E'))
#define AREA_528E shen_name(SHEN_NAME4('5', '2', '8', 'E'))
#define AREA_529E shen_name(SHEN_NAME4('5', '2', '9', 'E'))
#define AREA_545E shen_name(SHEN_NAME4('5', '4', '5', 'E'))
#define AREA_552E shen_name(SHEN_NAME4('5', '5', '2', 'E'))
#define AREA_9KAN shen_name(SHEN_NAME4('9', 'K', 'A', 'N'))
#define AREA_AHQB shen_name(SHEN_NAME4('A', 'H', 'Q', 'B'))
#define AREA_AKA3 shen_name(SHEN_NAME4('A', 'K', 'A', '3'))
#define AREA_AKY0 shen_name(SHEN_NAME4('A', 'K', 'Y', '0'))
#define AREA_ANBD shen_name(SHEN_NAME4('A', 'N', 'B', 'D'))
#define AREA_ARC0 shen_name(SHEN_NAME4('A', 'R', 'C', '0'))
#define AREA_ARM0 shen_name(SHEN_NAME4('A', 'R', 'M', '0'))
#define AREA_ARSF shen_name(SHEN_NAME4('A', 'R', 'S', 'F'))
#define AREA_ARZ0 shen_name(SHEN_NAME4('A', 'R', 'Z', '0'))
#define AREA_CRET shen_name(SHEN_NAME4('C', 'R', 'E', 'T'))
#define AREA_CRTI shen_name(SHEN_NAME4('C', 'R', 'T', 'I'))
#define AREA_DAI2 shen_name(SHEN_NAME4('D', 'A', 'I', '2'))
#define AREA_DART shen_name(SHEN_NAME4('D', 'A', 'R', 'T'))
#define AREA_FIND shen_name(SHEN_NAME4('F', 'I', 'N', 'D'))
#define AREA_GAIS shen_name(SHEN_NAME4('G', 'A', 'I', 'S'))
#define AREA_HASI shen_name(SHEN_NAME4('H', 'A', 'S', 'I'))
#define AREA_JIAG shen_name(SHEN_NAME4('J', 'I', 'A', 'G'))
#define AREA_JUKB shen_name(SHEN_NAME4('J', 'U', 'K', 'B'))
#define AREA_KAMI shen_name(SHEN_NAME4('K', 'A', 'M', 'I'))
#define AREA_KBRG shen_name(SHEN_NAME4('K', 'B', 'R', 'G'))
#define AREA_KEBI shen_name(SHEN_NAME4('K', 'E', 'B', 'I'))
#define AREA_KES1 shen_name(SHEN_NAME4('K', 'E', 'S', '1'))
#define AREA_KESA shen_name(SHEN_NAME4('K', 'E', 'S', 'A'))
#define AREA_KEST shen_name(SHEN_NAME4('K', 'E', 'S', 'T'))
#define AREA_KEW0 shen_name(SHEN_NAME4('K', 'E', 'W', '0'))
#define AREA_KRCT shen_name(SHEN_NAME4('K', 'R', 'C', 'T'))
#define AREA_KRK2 shen_name(SHEN_NAME4('K', 'R', 'K', '2'))
#define AREA_KRK4 shen_name(SHEN_NAME4('K', 'R', 'K', '4'))
#define AREA_KWWQ shen_name(SHEN_NAME4('K', 'W', 'W', 'Q'))
#define AREA_KWWT shen_name(SHEN_NAME4('K', 'W', 'W', 'T'))
#define AREA_LOCK shen_name(SHEN_NAME4('L', 'O', 'C', 'K'))
#define AREA_OKJO shen_name(SHEN_NAME4('O', 'K', 'J', 'O'))
#define AREA_OP02 shen_name(SHEN_NAME4('O', 'P', '0', '2'))
#define AREA_PACH shen_name(SHEN_NAME4('P', 'A', 'C', 'H'))
#define AREA_Q200 shen_name(SHEN_NAME4('Q', '2', '0', '0'))
#define AREA_Q300 shen_name(SHEN_NAME4('Q', '3', '0', '0'))
#define AREA_QA11 shen_name(SHEN_NAME4('Q', 'A', '1', '1'))
#define AREA_QA22 shen_name(SHEN_NAME4('Q', 'A', '2', '2'))
#define AREA_QAE1 shen_name(SHEN_NAME4('Q', 'A', 'E', '1'))
#define AREA_QAE6 shen_name(SHEN_NAME4('Q', 'A', 'E', '6'))
#define AREA_QAW1 shen_name(SHEN_NAME4('Q', 'A', 'W', '1'))
#define AREA_QAW6 shen_name(SHEN_NAME4('Q', 'A', 'W', '6'))
#define AREA_QAXX shen_name(SHEN_NAME4('Q', 'A', 'X', 'X'))
#define AREA_QB00 shen_name(SHEN_NAME4('Q', 'B', '0', '0'))
#define AREA_QC06 shen_name(SHEN_NAME4('Q', 'C', '0', '6'))
#define AREA_QCAE shen_name(SHEN_NAME4('Q', 'C', 'A', 'E'))
#define AREA_QDFO shen_name(SHEN_NAME4('Q', 'D', 'F', 'O'))
#define AREA_QDH1 shen_name(SHEN_NAME4('Q', 'D', 'H', '1'))
#define AREA_QDH2 shen_name(SHEN_NAME4('Q', 'D', 'H', '2'))
#define AREA_QDKJ shen_name(SHEN_NAME4('Q', 'D', 'K', 'J'))
#define AREA_QDTB shen_name(SHEN_NAME4('Q', 'D', 'T', 'B'))
#define AREA_QDTG shen_name(SHEN_NAME4('Q', 'D', 'T', 'G'))
#define AREA_QE00 shen_name(SHEN_NAME4('Q', 'E', '0', '0'))
#define AREA_QE01 shen_name(SHEN_NAME4('Q', 'E', '0', '1'))
#define AREA_QE06 shen_name(SHEN_NAME4('Q', 'E', '0', '6'))
#define AREA_QEDJ shen_name(SHEN_NAME4('Q', 'E', 'D', 'J'))
#define AREA_QEHI shen_name(SHEN_NAME4('Q', 'E', 'H', 'I'))
#define AREA_QESC shen_name(SHEN_NAME4('Q', 'E', 'S', 'C'))
#define AREA_QF01 shen_name(SHEN_NAME4('Q', 'F', '0', '1'))
#define AREA_QF06 shen_name(SHEN_NAME4('Q', 'F', '0', '6'))
#define AREA_QF39 shen_name(SHEN_NAME4('Q', 'F', '3', '9'))
#define AREA_QF40 shen_name(SHEN_NAME4('Q', 'F', '4', '0'))
#define AREA_QFEB shen_name(SHEN_NAME4('Q', 'F', 'E', 'B'))
#define AREA_QFRR shen_name(SHEN_NAME4('Q', 'F', 'R', 'R'))
#define AREA_QGBT shen_name(SHEN_NAME4('Q', 'G', 'B', 'T'))
#define AREA_QJBT shen_name(SHEN_NAME4('Q', 'J', 'B', 'T'))
#define AREA_QPAM shen_name(SHEN_NAME4('Q', 'P', 'A', 'M'))
#define AREA_QRDK shen_name(SHEN_NAME4('Q', 'R', 'D', 'K'))
#define AREA_QRR0 shen_name(SHEN_NAME4('Q', 'R', 'R', '0'))
#define AREA_QSFA shen_name(SHEN_NAME4('Q', 'S', 'F', 'A'))
#define AREA_QSFB shen_name(SHEN_NAME4('Q', 'S', 'F', 'B'))
#define AREA_QSFC shen_name(SHEN_NAME4('Q', 'S', 'F', 'C'))
#define AREA_QSFD shen_name(SHEN_NAME4('Q', 'S', 'F', 'D'))
#define AREA_QTB1 shen_name(SHEN_NAME4('Q', 'T', 'B', '1'))
#define AREA_QTB4 shen_name(SHEN_NAME4('Q', 'T', 'B', '4'))
#define AREA_QUG0 shen_name(SHEN_NAME4('Q', 'U', 'G', '0'))
#define AREA_QYSS shen_name(SHEN_NAME4('Q', 'Y', 'S', 'S'))
#define AREA_QYUA shen_name(SHEN_NAME4('Q', 'Y', 'U', 'A'))
#define AREA_RATI shen_name(SHEN_NAME4('R', 'A', 'T', 'I'))
#define AREA_SCMN shen_name(SHEN_NAME4('S', 'C', 'M', 'N'))
#define AREA_SYSP shen_name(SHEN_NAME4('S', 'Y', 'S', 'P'))
#define AREA_SYW0 shen_name(SHEN_NAME4('S', 'Y', 'W', '0'))
#define AREA_TEJO shen_name(SHEN_NAME4('T', 'E', 'J', 'O'))
#define AREA_TES2 shen_name(SHEN_NAME4('T', 'E', 'S', '2'))
#define AREA_TOFB shen_name(SHEN_NAME4('T', 'O', 'F', 'B'))
#define AREA_TOPA shen_name(SHEN_NAME4('T', 'O', 'P', 'A'))
#define AREA_TTRP shen_name(SHEN_NAME4('T', 'T', 'R', 'P'))
#define AREA_WBBR shen_name(SHEN_NAME4('W', 'B', 'B', 'R'))
#define AREA_WBSR shen_name(SHEN_NAME4('W', 'B', 'S', 'R'))
#define AREA_WE00 shen_name(SHEN_NAME4('W', 'E', '0', '0'))
#define AREA_WECF shen_name(SHEN_NAME4('W', 'E', 'C', 'F'))
#define AREA_WES1 shen_name(SHEN_NAME4('W', 'E', 'S', '1'))
#define AREA_WET0 shen_name(SHEN_NAME4('W', 'E', 'T', '0'))
#define AREA_WKA0 shen_name(SHEN_NAME4('W', 'K', 'A', '0'))
#define AREA_WKTA shen_name(SHEN_NAME4('W', 'K', 'T', 'A'))
#define AREA_WONC shen_name(SHEN_NAME4('W', 'O', 'N', 'C'))
#define AREA_WRSQ shen_name(SHEN_NAME4('W', 'R', 'S', 'Q'))
#define AREA_WSG1 shen_name(SHEN_NAME4('W', 'S', 'G', '1'))
#define AREA_WSSF shen_name(SHEN_NAME4('W', 'S', 'S', 'F'))
#define AREA_WSY0 shen_name(SHEN_NAME4('W', 'S', 'Y', '0'))
#define AREA_WSYE shen_name(SHEN_NAME4('W', 'S', 'Y', 'E'))
#define AREA_WT00 shen_name(SHEN_NAME4('W', 'T', '0', '0'))
#define AREA_WTA0 shen_name(SHEN_NAME4('W', 'T', 'A', '0'))
#define AREA_WTKQ shen_name(SHEN_NAME4('W', 'T', 'K', 'Q'))
#define AREA_YMQB shen_name(SHEN_NAME4('Y', 'M', 'Q', 'B'))
#define AREA_YUKU shen_name(SHEN_NAME4('Y', 'U', 'K', 'U'))
#else
inline constexpr shen_name AREA_AB00{SHEN_NAME(AB00)}, AREA_AK00{SHEN_NAME(AK00)}, AREA_AR01{SHEN_NAME(AR01)};
inline constexpr shen_name AREA_AR02{SHEN_NAME(AR02)}, AREA_AR03{SHEN_NAME(AR03)}, AREA_Q100{SHEN_NAME(Q100)};
inline constexpr shen_name AREA_QR00{SHEN_NAME(QR00)}, AREA_WB00{SHEN_NAME(WB00)}, AREA_WK00{SHEN_NAME(WK00)};
inline constexpr shen_name AREA_WN00{SHEN_NAME(WN00)}, AREA_WS00{SHEN_NAME(WS00)};

inline constexpr shen_name AREA_0001{SHEN_NAME(0001)};
inline constexpr shen_name AREA_0266{SHEN_NAME(0266)};
inline constexpr shen_name AREA_0271{SHEN_NAME(0271)};
inline constexpr shen_name AREA_0273{SHEN_NAME(0273)};
inline constexpr shen_name AREA_0274{SHEN_NAME(0274)};
inline constexpr shen_name AREA_0275{SHEN_NAME(0275)};
inline constexpr shen_name AREA_0276{SHEN_NAME(0276)};
inline constexpr shen_name AREA_0277{SHEN_NAME(0277)};
inline constexpr shen_name AREA_0278{SHEN_NAME(0278)};
inline constexpr shen_name AREA_0282{SHEN_NAME(0282)};
inline constexpr shen_name AREA_0289{SHEN_NAME(0289)};
inline constexpr shen_name AREA_028E{SHEN_NAME(028E)};
inline constexpr shen_name AREA_0290{SHEN_NAME(0290)};
inline constexpr shen_name AREA_0291{SHEN_NAME(0291)};
inline constexpr shen_name AREA_0297{SHEN_NAME(0297)};
inline constexpr shen_name AREA_0307{SHEN_NAME(0307)};
inline constexpr shen_name AREA_0308{SHEN_NAME(0308)};
inline constexpr shen_name AREA_0309{SHEN_NAME(0309)};
inline constexpr shen_name AREA_031E{SHEN_NAME(031E)};
inline constexpr shen_name AREA_0324{SHEN_NAME(0324)};
inline constexpr shen_name AREA_0337{SHEN_NAME(0337)};
inline constexpr shen_name AREA_0339{SHEN_NAME(0339)};
inline constexpr shen_name AREA_0340{SHEN_NAME(0340)};
inline constexpr shen_name AREA_0361{SHEN_NAME(0361)};
inline constexpr shen_name AREA_0362{SHEN_NAME(0362)};
inline constexpr shen_name AREA_0364{SHEN_NAME(0364)};
inline constexpr shen_name AREA_039E{SHEN_NAME(039E)};
inline constexpr shen_name AREA_0404{SHEN_NAME(0404)};
inline constexpr shen_name AREA_048E{SHEN_NAME(048E)};
inline constexpr shen_name AREA_0500{SHEN_NAME(0500)};
inline constexpr shen_name AREA_0502{SHEN_NAME(0502)};
inline constexpr shen_name AREA_0504{SHEN_NAME(0504)};
inline constexpr shen_name AREA_0505{SHEN_NAME(0505)};
inline constexpr shen_name AREA_0507{SHEN_NAME(0507)};
inline constexpr shen_name AREA_0509{SHEN_NAME(0509)};
inline constexpr shen_name AREA_0510{SHEN_NAME(0510)};
inline constexpr shen_name AREA_0512{SHEN_NAME(0512)};
inline constexpr shen_name AREA_0514{SHEN_NAME(0514)};
inline constexpr shen_name AREA_0516{SHEN_NAME(0516)};
inline constexpr shen_name AREA_0517{SHEN_NAME(0517)};
inline constexpr shen_name AREA_0518{SHEN_NAME(0518)};
inline constexpr shen_name AREA_0519{SHEN_NAME(0519)};
inline constexpr shen_name AREA_0521{SHEN_NAME(0521)};
inline constexpr shen_name AREA_0523{SHEN_NAME(0523)};
inline constexpr shen_name AREA_0524{SHEN_NAME(0524)};
inline constexpr shen_name AREA_0525{SHEN_NAME(0525)};
inline constexpr shen_name AREA_0527{SHEN_NAME(0527)};
inline constexpr shen_name AREA_0528{SHEN_NAME(0528)};
inline constexpr shen_name AREA_0529{SHEN_NAME(0529)};
inline constexpr shen_name AREA_0530{SHEN_NAME(0530)};
inline constexpr shen_name AREA_0531{SHEN_NAME(0531)};
inline constexpr shen_name AREA_0537{SHEN_NAME(0537)};
inline constexpr shen_name AREA_0538{SHEN_NAME(0538)};
inline constexpr shen_name AREA_053E{SHEN_NAME(053E)};
inline constexpr shen_name AREA_0540{SHEN_NAME(0540)};
inline constexpr shen_name AREA_0541{SHEN_NAME(0541)};
inline constexpr shen_name AREA_0543{SHEN_NAME(0543)};
inline constexpr shen_name AREA_0545{SHEN_NAME(0545)};
inline constexpr shen_name AREA_0547{SHEN_NAME(0547)};
inline constexpr shen_name AREA_0549{SHEN_NAME(0549)};
inline constexpr shen_name AREA_054E{SHEN_NAME(054E)};
inline constexpr shen_name AREA_063E{SHEN_NAME(063E)};
inline constexpr shen_name AREA_122E{SHEN_NAME(122E)};
inline constexpr shen_name AREA_188E{SHEN_NAME(188E)};
inline constexpr shen_name AREA_192E{SHEN_NAME(192E)};
inline constexpr shen_name AREA_194E{SHEN_NAME(194E)};
inline constexpr shen_name AREA_202E{SHEN_NAME(202E)};
inline constexpr shen_name AREA_234E{SHEN_NAME(234E)};
inline constexpr shen_name AREA_235E{SHEN_NAME(235E)};
inline constexpr shen_name AREA_246E{SHEN_NAME(246E)};
inline constexpr shen_name AREA_253E{SHEN_NAME(253E)};
inline constexpr shen_name AREA_275E{SHEN_NAME(275E)};
inline constexpr shen_name AREA_280E{SHEN_NAME(280E)};
inline constexpr shen_name AREA_282E{SHEN_NAME(282E)};
inline constexpr shen_name AREA_284E{SHEN_NAME(284E)};
inline constexpr shen_name AREA_290E{SHEN_NAME(290E)};
inline constexpr shen_name AREA_301E{SHEN_NAME(301E)};
inline constexpr shen_name AREA_302E{SHEN_NAME(302E)};
inline constexpr shen_name AREA_303E{SHEN_NAME(303E)};
inline constexpr shen_name AREA_329E{SHEN_NAME(329E)};
inline constexpr shen_name AREA_347E{SHEN_NAME(347E)};
inline constexpr shen_name AREA_527E{SHEN_NAME(527E)};
inline constexpr shen_name AREA_528E{SHEN_NAME(528E)};
inline constexpr shen_name AREA_529E{SHEN_NAME(529E)};
inline constexpr shen_name AREA_545E{SHEN_NAME(545E)};
inline constexpr shen_name AREA_552E{SHEN_NAME(552E)};
inline constexpr shen_name AREA_9KAN{SHEN_NAME(9KAN)};
inline constexpr shen_name AREA_AHQB{SHEN_NAME(AHQB)};
inline constexpr shen_name AREA_AKA3{SHEN_NAME(AKA3)};
inline constexpr shen_name AREA_AKY0{SHEN_NAME(AKY0)};
inline constexpr shen_name AREA_ANBD{SHEN_NAME(ANBD)};
inline constexpr shen_name AREA_ARC0{SHEN_NAME(ARC0)};
inline constexpr shen_name AREA_ARM0{SHEN_NAME(ARM0)};
inline constexpr shen_name AREA_ARSF{SHEN_NAME(ARSF)};
inline constexpr shen_name AREA_ARZ0{SHEN_NAME(ARZ0)};
inline constexpr shen_name AREA_CRET{SHEN_NAME(CRET)};
inline constexpr shen_name AREA_CRTI{SHEN_NAME(CRTI)};
inline constexpr shen_name AREA_DAI2{SHEN_NAME(DAI2)};
inline constexpr shen_name AREA_DART{SHEN_NAME(DART)};
inline constexpr shen_name AREA_FIND{SHEN_NAME(FIND)};
inline constexpr shen_name AREA_GAIS{SHEN_NAME(GAIS)};
inline constexpr shen_name AREA_HASI{SHEN_NAME(HASI)};
inline constexpr shen_name AREA_JIAG{SHEN_NAME(JIAG)};
inline constexpr shen_name AREA_JUKB{SHEN_NAME(JUKB)};
inline constexpr shen_name AREA_KAMI{SHEN_NAME(KAMI)};
inline constexpr shen_name AREA_KBRG{SHEN_NAME(KBRG)};
inline constexpr shen_name AREA_KEBI{SHEN_NAME(KEBI)};
inline constexpr shen_name AREA_KES1{SHEN_NAME(KES1)};
inline constexpr shen_name AREA_KESA{SHEN_NAME(KESA)};
inline constexpr shen_name AREA_KEST{SHEN_NAME(KEST)};
inline constexpr shen_name AREA_KEW0{SHEN_NAME(KEW0)};
inline constexpr shen_name AREA_KMZ1{SHEN_NAME(KMZ1)};
inline constexpr shen_name AREA_KMZ2{SHEN_NAME(KMZ2)};
inline constexpr shen_name AREA_KMZ3{SHEN_NAME(KMZ3)};
inline constexpr shen_name AREA_KMZ4{SHEN_NAME(KMZ4)};
inline constexpr shen_name AREA_KMZA{SHEN_NAME(KMZA)};
inline constexpr shen_name AREA_KRCT{SHEN_NAME(KRCT)};
inline constexpr shen_name AREA_KRK2{SHEN_NAME(KRK2)};
inline constexpr shen_name AREA_KRK4{SHEN_NAME(KRK4)};
inline constexpr shen_name AREA_KWWQ{SHEN_NAME(KWWQ)};
inline constexpr shen_name AREA_KWWT{SHEN_NAME(KWWT)};
inline constexpr shen_name AREA_LOCK{SHEN_NAME(LOCK)};
inline constexpr shen_name AREA_OKJO{SHEN_NAME(OKJO)};
inline constexpr shen_name AREA_OP02{SHEN_NAME(OP02)};
inline constexpr shen_name AREA_PACH{SHEN_NAME(PACH)};
inline constexpr shen_name AREA_Q200{SHEN_NAME(Q200)};
inline constexpr shen_name AREA_Q300{SHEN_NAME(Q300)};
inline constexpr shen_name AREA_QA11{SHEN_NAME(QA11)};
inline constexpr shen_name AREA_QA22{SHEN_NAME(QA22)};
inline constexpr shen_name AREA_QAE1{SHEN_NAME(QAE1)};
inline constexpr shen_name AREA_QAE6{SHEN_NAME(QAE6)};
inline constexpr shen_name AREA_QAW1{SHEN_NAME(QAW1)};
inline constexpr shen_name AREA_QAW6{SHEN_NAME(QAW6)};
inline constexpr shen_name AREA_QAXX{SHEN_NAME(QAXX)};
inline constexpr shen_name AREA_QB00{SHEN_NAME(QB00)};
inline constexpr shen_name AREA_QC06{SHEN_NAME(QC06)};
inline constexpr shen_name AREA_QCAE{SHEN_NAME(QCAE)};
inline constexpr shen_name AREA_QDFO{SHEN_NAME(QDFO)};
inline constexpr shen_name AREA_QDH1{SHEN_NAME(QDH1)};
inline constexpr shen_name AREA_QDH2{SHEN_NAME(QDH2)};
inline constexpr shen_name AREA_QDKJ{SHEN_NAME(QDKJ)};
inline constexpr shen_name AREA_QDTB{SHEN_NAME(QDTB)};
inline constexpr shen_name AREA_QDTG{SHEN_NAME(QDTG)};
inline constexpr shen_name AREA_QE00{SHEN_NAME(QE00)};
inline constexpr shen_name AREA_QE01{SHEN_NAME(QE01)};
inline constexpr shen_name AREA_QE06{SHEN_NAME(QE06)};
inline constexpr shen_name AREA_QEDJ{SHEN_NAME(QEDJ)};
inline constexpr shen_name AREA_QEHI{SHEN_NAME(QEHI)};
inline constexpr shen_name AREA_QESC{SHEN_NAME(QESC)};
inline constexpr shen_name AREA_QF01{SHEN_NAME(QF01)};
inline constexpr shen_name AREA_QF06{SHEN_NAME(QF06)};
inline constexpr shen_name AREA_QF39{SHEN_NAME(QF39)};
inline constexpr shen_name AREA_QF40{SHEN_NAME(QF40)};
inline constexpr shen_name AREA_QFEB{SHEN_NAME(QFEB)};
inline constexpr shen_name AREA_QFRR{SHEN_NAME(QFRR)};
inline constexpr shen_name AREA_QGBT{SHEN_NAME(QGBT)};
inline constexpr shen_name AREA_QJBT{SHEN_NAME(QJBT)};
inline constexpr shen_name AREA_QPAM{SHEN_NAME(QPAM)};
inline constexpr shen_name AREA_QRDK{SHEN_NAME(QRDK)};
inline constexpr shen_name AREA_QRR0{SHEN_NAME(QRR0)};
inline constexpr shen_name AREA_QSFA{SHEN_NAME(QSFA)};
inline constexpr shen_name AREA_QSFB{SHEN_NAME(QSFB)};
inline constexpr shen_name AREA_QSFC{SHEN_NAME(QSFC)};
inline constexpr shen_name AREA_QSFD{SHEN_NAME(QSFD)};
inline constexpr shen_name AREA_QTB1{SHEN_NAME(QTB1)};
inline constexpr shen_name AREA_QTB4{SHEN_NAME(QTB4)};
inline constexpr shen_name AREA_QUG0{SHEN_NAME(QUG0)};
inline constexpr shen_name AREA_QYSS{SHEN_NAME(QYSS)};
inline constexpr shen_name AREA_QYUA{SHEN_NAME(QYUA)};
inline constexpr shen_name AREA_RATI{SHEN_NAME(RATI)};
inline constexpr shen_name AREA_SCMN{SHEN_NAME(SCMN)};
inline constexpr shen_name AREA_SYSP{SHEN_NAME(SYSP)};
inline constexpr shen_name AREA_TEJO{SHEN_NAME(TEJO)};
inline constexpr shen_name AREA_TES2{SHEN_NAME(TES2)};
inline constexpr shen_name AREA_TOPA{SHEN_NAME(TOPA)};
inline constexpr shen_name AREA_TTRP{SHEN_NAME(TTRP)};
inline constexpr shen_name AREA_WBBR{SHEN_NAME(WBBR)};
inline constexpr shen_name AREA_WBSR{SHEN_NAME(WBSR)};
inline constexpr shen_name AREA_WE00{SHEN_NAME(WE00)};
inline constexpr shen_name AREA_WECF{SHEN_NAME(WECF)};
inline constexpr shen_name AREA_WES1{SHEN_NAME(WES1)};
inline constexpr shen_name AREA_WET0{SHEN_NAME(WET0)};
inline constexpr shen_name AREA_WKA0{SHEN_NAME(WKA0)};
inline constexpr shen_name AREA_WKTA{SHEN_NAME(WKTA)};
inline constexpr shen_name AREA_WONC{SHEN_NAME(WONC)};
inline constexpr shen_name AREA_WRSQ{SHEN_NAME(WRSQ)};
inline constexpr shen_name AREA_WSG1{SHEN_NAME(WSG1)};
inline constexpr shen_name AREA_WSSF{SHEN_NAME(WSSF)};
inline constexpr shen_name AREA_WSY0{SHEN_NAME(WSY0)};
inline constexpr shen_name AREA_WSYE{SHEN_NAME(WSYE)};
inline constexpr shen_name AREA_WT00{SHEN_NAME(WT00)};
inline constexpr shen_name AREA_WTA0{SHEN_NAME(WTA0)};
inline constexpr shen_name AREA_WTKQ{SHEN_NAME(WTKQ)};
inline constexpr shen_name AREA_YMQB{SHEN_NAME(YMQB)};
inline constexpr shen_name AREA_YUKU{SHEN_NAME(YUKU)};

#endif
} // namespace s2
} // namespace shenmue
#endif

#if !defined(__cplusplus) || defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_S2_GCC295
#define AREA_KMZ1 SHEN_NAME4('K', 'M', 'Z', '1')
#define AREA_KMZ2 SHEN_NAME4('K', 'M', 'Z', '2')
#define AREA_KMZ3 SHEN_NAME4('K', 'M', 'Z', '3')
#define AREA_KMZ4 SHEN_NAME4('K', 'M', 'Z', '4')
#define AREA_KMZA SHEN_NAME4('K', 'M', 'Z', 'A')
#endif
