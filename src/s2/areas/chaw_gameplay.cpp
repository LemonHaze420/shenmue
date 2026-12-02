#include "s2/areas/area_chaw.hpp"
#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/character.hpp"
#include "s2/conversation.hpp"
#include "s2/event_runtime.hpp"
#include "s2/flag.hpp"
#include "s2/motion_work.hpp"
#include "s2/ui.hpp"
#include <bit>
namespace shenmue::s2 {
Vector3 chawPreviousHand;
std::int32_t chawLectureErrors, chawSerifDelay;
namespace {
bool MatchesSign(const ChawEventWork *work, const std::int32_t *sign) {
    for (std::int32_t index = 0; index < 4; ++index)
        if (work->cupRows[index] != sign[index])
            return false;
    return true;
}
std::int32_t CurrentSecond() {
    DateTime date;
    shenGetCurrentDateTime(date);
    return date.second + 60 * (date.minute + 60 * date.hour);
}
} // namespace
Vector3 ChawGetHandTarget(std::int32_t cell) {
    const float x = cell < 12 ? CHAW_HAND_X[cell] : std::bit_cast<float>(static_cast<std::uint32_t>(CHAW_PLACEMENT_FLAGS[cell - 12]));
    const float z = cell < 12 ? CHAW_HAND_Z[cell] : CHAW_HAND_BLEND[cell - 12];
    return {x, 0.9f, z};
}
std::int32_t ChawGetHandYaw(std::int32_t cell) {
    return cell < 12 ? CHAW_HAND_YAW[cell] : CHAW_SUCCESS_SIGN[cell - 12];
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_AREA_CHAW_PART == 1
#if defined(SHENMUE_EVENT_OVERLAY)
const int CHAW_SUCCESS_SIGN[4] = {0, 1, 2, 1};
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
int ChawGetProgression(ChawEventWork *work) {
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    int recorded;
#endif
    int index;
    for (index = 0; index < 4; index++)
        if (work->cupRows[index] != CHAW_SUCCESS_SIGN[index]) {
            work->wrongSign = 1;
            return 1;
        }
    FTBL.EV_SetPlayerFlag(12, CHAW_PLACEMENT_FLAGS[work->entry], 1);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    switch (work->entry) {
    case 2:
        if (FTBL.EV_GetShenmueFlag(0x24b))
            return 2;
        return 1;
    case 9:
        if (FTBL.EV_GetShenmueFlag(0x2b3))
            return 5;
        return 1;
    case 0:
    case 11:
        if (FTBL.EV_GetShenmueFlag(230))
            return 5;
        return 1;
    case 3:
        if (FTBL.EV_GetShenmueFlag(0x302))
            return 5;
        return 1;
    case 1:
    case 7:
    case 12:
        if (FTBL.EV_GetShenmueFlag(238))
            return 6;
        return 1;
    case 10:
        if (FTBL.EV_GetShenmueFlag(79))
            return 7;
        return 1;
    case 16:
        if (FTBL.EV_GetShenmueFlag(0x2c1))
            return 8;
        return 1;
    default:
        return 1;
    }
#else
    switch (work->entry) {
    case 2: {
        DateTime date;
        register EventFunctionTable *api __asm__("r8") = &FTBL;
        SHENMUE_EVENT_OPAQUE(api);
        if (!FTBL.EV_GetShenmueFlag(0x24b))
            return 1;
        api->GetCurrentDateTime(&date);
        SHENMUE_EVENT_USE(api);
        if (date.hour * 100 + date.minute < 0x78a)
            return 2;
        return 3;
    }
    case 9:
        if (FTBL.EV_GetShenmueFlag(0x2b3))
            return 6;
        recorded = 0x8a2;
        break;
    case 0:
        if (FTBL.EV_GetShenmueFlag(230))
            return 6;
        recorded = 0x8a3;
        break;
    case 11:
        if (FTBL.EV_GetShenmueFlag(230))
            return 6;
        recorded = 0x8a6;
        break;
    case 3:
        if (FTBL.EV_GetShenmueFlag(0x302))
            return 6;
        recorded = 0x8a5;
        break;
    case 1:
        if (FTBL.EV_GetShenmueFlag(238))
            return 7;
        recorded = 0x8a4;
        break;
    case 7:
        if (FTBL.EV_GetShenmueFlag(238))
            return 7;
        recorded = 0x8a9;
        break;
    case 12:
        if (FTBL.EV_GetShenmueFlag(238))
            return 7;
        recorded = 0x8a7;
        break;
    case 10:
        if (FTBL.EV_GetShenmueFlag(79))
            return 8;
        recorded = 0x8a8;
        break;
    case 15:
        if (FTBL.EV_GetShenmueFlag(0x43d))
            return 9;
        recorded = 0x8aa;
        break;
    case 16:
        if (FTBL.EV_GetShenmueFlag(0x2c1))
            return 10;
        return 1;
    default:
        return 1;
    }
    if (recorded)
        FTBL.EV_SetPlayerFlag(12, recorded, 1);
    return 1;
#endif
}
#else
std::int32_t ChawGetProgression(ChawEventWork *work) {
    if (!MatchesSign(work, CHAW_SUCCESS_SIGN)) {
        work->wrongSign = 1;
        return 1;
    }
    EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, CHAW_PLACEMENT_FLAGS[work->entry], 1);
    std::int16_t recorded = 0;
    switch (work->entry) {
    case 0:
        if (EV_GetShenmueFlag(0xe6))
            return 6;
        recorded = 2211;
        break;
    case 1:
        if (EV_GetShenmueFlag(0xee))
            return 7;
        recorded = 2212;
        break;
    case 2: {
        if (!EV_GetShenmueFlag(0x24b))
            return 1;
        DateTime date;
        shenGetCurrentDateTime(date);
        return (date.minute + 100 * date.hour >= 1930) + 2;
    }
    case 3:
        if (EV_GetShenmueFlag(0x302))
            return 6;
        recorded = 2213;
        break;
    case 7:
        if (EV_GetShenmueFlag(0xee))
            return 7;
        recorded = 2217;
        break;
    case 9:
        if (EV_GetShenmueFlag(0x2b3))
            return 6;
        recorded = 2210;
        break;
    case 10:
        if (EV_GetShenmueFlag(0x4f))
            return 8;
        recorded = 2216;
        break;
    case 11:
        if (EV_GetShenmueFlag(0xe6))
            return 6;
        recorded = 2214;
        break;
    case 12:
        if (EV_GetShenmueFlag(0xee))
            return 7;
        recorded = 2215;
        break;
    case 15:
        if (EV_GetShenmueFlag(0x43d))
            return 9;
        recorded = 2218;
        break;
    case 16:
        return EV_GetShenmueFlag(0x2c1) ? 10 : 1;
    default:
        return 1;
    }
    EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, recorded, 1);
    return 1;
}
#endif

#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_AREA_CHAW_PART == 2
#if defined(SHENMUE_EVENT_OVERLAY)
void ChawAdvanceLecture(ChawEventWork *work, int phase) {
    switch (work->lecturePhase) {
    case 1:
        FTBL.EV_PlayDialogue("0038B021");
        break;
    case 2:
        FTBL.EV_PlayDialogue("0038B027");
        break;
    case 4:
        FTBL.EV_PlayDialogue("0038B036");
        break;
    case 6:
        FTBL.EV_PlayDialogue("0038B039");
        break;
    case 8:
        FTBL.EV_PlayDialogue("0038B044");
    }
    ChawSaveReminderTime(work);
    work->lecturePhase = phase;
    work->reminders = 0;
}
#else
void ChawAdvanceLecture(ChawEventWork *work, std::int32_t phase) {
    const char *line = nullptr;
    switch (work->lecturePhase) {
    case 1:
        line = "0038B021";
        break;
    case 2:
        line = "0038B027";
        break;
    case 4:
        line = "0038B036";
        break;
    case 6:
        line = "0038B039";
        break;
    case 8:
        line = "0038B044";
        break;
    default:
        break;
    }
    if (line)
        EV_PlayDialogue(line);
    work->lecturePhase = phase;
    work->reminders = 0;
    work->lastReminderSecond = CurrentSecond();
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void ChawPlaySerif(const char *const *choices) {
    int count;
    if (choices[2])
        count = 3;
    else if (choices[1])
        count = 2;
    else if (choices[0])
        count = 1;
    else
        return;
    FTBL.EV_PlayDialogue(choices[FTBL.shenGetRandomInt32(count)]);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void ChawQueueSerif(const char *first, const char *second, const char *third, const char *nextFirst, const char *nextSecond, const char *nextThird) {
    HLibTask *task;
    ChawSerifWork *work;
    if (!nextFirst && !nextSecond && nextThird) {
        nextFirst = nextThird;
        nextSecond = nextThird;
        nextThird = 0;
    }
    task = FTBL.HLib_EnqueueTaskWithParameter(ChawSerifCallback, 3, 11, 40, 0x63696f76);
    work = FTBL.HLib_GetTaskParameter(task);
    work->choices[0] = first;
    work->choices[1] = second;
    work->choices[2] = third;
    work->choices[3] = nextFirst;
    work->choices[4] = nextSecond;
    work->choices[5] = 0;
    work->choices[6] = nextThird;
    work->choices[7] = 0;
    work->choices[8] = 0;
    work->phase = 0;
    chawSerifDelay = 7;
}
#else
void ChawQueueSerif(const char *first, const char *second, const char *third, const char *nextFirst, const char *nextSecond, const char *nextThird) {
    if (!nextFirst && !nextSecond && nextThird) {
        nextFirst = nextThird;
        nextSecond = nextThird;
        nextThird = nullptr;
    }
    HLib::Task *const task = HLib::EnqueueTaskWithParameter(ChawSerifCallback, 3, 11, sizeof(ChawSerifWork), CHAW_VOICE_TASK);
    ChawSerifWork *const work = static_cast<ChawSerifWork *>(HLib::GetTaskParameter(task));
    chawSerifDelay = 7;
    work->choices[0] = first;
    work->choices[1] = second;
    work->choices[2] = third;
    work->choices[3] = nextFirst;
    work->choices[4] = nextSecond;
    work->choices[5] = nullptr;
    work->choices[6] = nextThird;
    work->choices[7] = nullptr;
    work->choices[8] = nullptr;
    work->phase = 0;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void ChawSerifCallback(void *data) {
    ChawSerifWork *work = (ChawSerifWork *)data;
    if ((unsigned)chawSerifDelay > 1) {
        --chawSerifDelay;
        return;
    }
    chawSerifDelay = 0;
    if (!FTBL.cvsHasValidConverseData(0)) {
        ChawPlaySerif(work->choices + 3 * work->phase);
        if (++work->phase > 2)
            FTBL.HLib_DestroyCurrentTask();
    }
}
#else
void ChawSerifCallback(void *data) {
    ChawSerifWork *const work = static_cast<ChawSerifWork *>(data);
    if (chawSerifDelay > 1) {
        --chawSerifDelay;
        return;
    }
    chawSerifDelay = 0;
    if (!cvsHasValidConverseData(nullptr)) {
        const char *const *const choices = work->choices + 3 * work->phase;
        const std::int32_t count = choices[2] ? 3 : choices[1] ? 2 : choices[0] ? 1 : 0;
        if (count)
            EV_PlayDialogue(choices[shenGetRandomInt32(count)]);
        if (++work->phase > 2)
            HLib::DestroyCurrentTask();
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
int ChawCheckLectureSelection(ChawEventWork *work, int phase) {
    int mode, selected, play;
    const char *nextSecond;
    const char *first, *second, *third, *nextFirst, *nextThird;
    if (work->lecturePhase == 2) {
        mode = 0;
        selected = 0;
    } else {
        mode = 1;
        selected = 2;
    }
    first = 0;
    second = 0;
    third = 0;
    if (!mode) {
        nextFirst = "0038B025";
        nextSecond = "0038B026";
    } else {
        nextFirst = "0038B037";
        nextSecond = "0038B038";
    }
    nextThird = "0038B035";
    play = 0;
    if (work->cupMoved) {
        ChawSaveReminderTime(work);
        work->error = !MatchesSign(work, CHAW_LECTURE_SIGNS[mode]);
        if (work->error) {
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            if (mode == 1) {
                switch (chawLectureErrors) {
                case 0:
                    play = 1;
                    chawLectureErrors = 1;
                    break;
                case 1:
                    play = 1;
                    chawLectureErrors = 2;
                    break;
                case 2:
                    chawLectureErrors = 1;
                    break;
                }
            } else {
                play = 1;
            }
        } else {
            chawLectureErrors = 0;
        }
        if (play) {
#endif
            first = "0038B030";
            second = "0038B031";
            third = "0038B032";
            if (++work->reminders == 3)
                work->reminders = 0;
            else {
                nextFirst = nextSecond = 0;
            }
            work->cupMoved = 0;
            work->error = 1;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            play = 1;
#endif
        }
    } else {
        if (work->selectedCup == selected && MatchesSign(work, CHAW_LECTURE_SIGNS[mode])) {
            ChawAdvanceLecture(work, phase);
            work->enabled = 1;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            chawLectureErrors = 0;
#endif
            return 0;
        }
        if (ChawReminderDue(work) && !work->error) {
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            play = 1;
#endif
            first = "0038B022";
            second = "0038B023";
            third = "0038B024";
            nextThird = 0;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            play = 1;
#endif
        }
    }
    if (play) {
        ChawQueueSerif(first, second, third, nextFirst, nextSecond, nextThird);
        return 0;
    }
    return 1;
}
#else
bool ChawCheckLectureSelection(ChawEventWork *work, std::int32_t phase) {
    const bool first = work->lecturePhase == 2;
    const std::int32_t selected = first ? 0 : 2;
    const char *last = first ? "0038B026" : "0038B038";
    const char *middle = first ? "0038B025" : "0038B037";
    const char *extra = "0038B035";
    bool wrong = false;
    if (work->cupMoved) {
        work->lastReminderSecond = CurrentSecond();
        work->error = !MatchesSign(work, CHAW_LECTURE_SIGNS[first ? 0 : 1]);
        if (work->error) {
            if (first)
                wrong = true;
            else if (!chawLectureErrors) {
                wrong = true;
                chawLectureErrors = 1;
            } else if (chawLectureErrors == 1) {
                chawLectureErrors = 2;
                wrong = true;
            } else if (chawLectureErrors == 2)
                chawLectureErrors = 1;
        } else
            chawLectureErrors = 0;
        if (wrong) {
            if (++work->reminders == 3) {
                work->reminders = 0;
                work->cupMoved = 0;
            } else {
                last = nullptr;
                middle = nullptr;
                work->cupMoved = 0;
            }
            work->error = 1;
            ChawQueueSerif("0038B030", "0038B031", "0038B032", middle, last, extra);
            return false;
        }
    } else {
        if (work->selectedCup == selected && MatchesSign(work, CHAW_LECTURE_SIGNS[first ? 0 : 1])) {
            ChawAdvanceLecture(work, phase);
            work->enabled = 1;
            chawLectureErrors = 0;
            return false;
        }
        if (ChawReminderDue(work) && !work->error) {
            ChawQueueSerif("0038B022", "0038B023", "0038B024", middle, last, nullptr);
            return false;
        }
    }
    return true;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
int ChawCheckLectureMovement(ChawEventWork *work, int phase) {
    int mode, selected, play;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    const char *first, *second, *third, *nextFirst, *nextSecond, *nextThird;
#else
    const char *first, *second, *third, *nextFirst, *nextSecond;
#endif
    if (work->lecturePhase == 4) {
        mode = 1;
        selected = 0;
    } else {
        mode = 2;
        selected = 2;
    }
    first = "0038B030";
    second = "0038B031";
    third = "0038B032";
    nextFirst = 0;
    nextSecond = 0;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    nextThird = "0038B035";
#endif
    play = 0;
    if (work->selectedCup == selected)
        work->enabled = 0;
    else
        work->enabled = 1;
    if (work->cupMoved) {
        ChawSaveReminderTime(work);
        if (MatchesSign(work, CHAW_LECTURE_SIGNS[mode])) {
            ChawAdvanceLecture(work, phase);
            work->enabled = 1;
            return 0;
        }
        if (!work->error) {
            int matched = MatchesSign(work, CHAW_LECTURE_SIGNS[mode]);
            work->error = !matched;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            if (!matched) {
#else
            if (!matched && work->row != 1)
                play = 1;
            if (play) {
#endif
                if (work->selectedCup == selected) {
                    if (mode == 1) {
                        nextFirst = "0038B033";
                        nextSecond = "0038B034";
                    } else {
                        nextFirst = "0038B042";
                        nextSecond = "0038B043";
                    }
                }
                if (++work->reminders == 3)
                    work->reminders = 0;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
                play = 1;
#endif
                work->error = 1;
            }
        } else {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            if (work->cupRows[work->selectedCup] != CHAW_LECTURE_SIGNS[mode][work->selectedCup]) {
                nextThird = 0;
                play = 1;
            }
#endif
            work->error = 0;
        }
    } else if (ChawReminderDue(work)) {
        first = "0038B022";
        second = "0038B023";
        third = "0038B024";
        if (mode == 1) {
            nextFirst = "0038B028";
            nextSecond = "0038B029";
        } else {
            nextFirst = "0038B040";
            nextSecond = "0038B041";
        }
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        nextThird = 0;
#endif
        play = 1;
    }
    if (play)
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        ChawQueueSerif(first, second, third, nextFirst, nextSecond, nextThird);
#else
        ChawQueueSerif(first, second, third, nextFirst, nextSecond, 0);
#endif
    return 1;
}
#else
bool ChawCheckLectureMovement(ChawEventWork *work, std::int32_t phase) {
    const bool first = work->lecturePhase == 4;
    const std::int32_t selected = first ? 0 : 2;
    work->enabled = work->selectedCup != selected;
    const char *firstLine = "0038B030";
    const char *middle = nullptr;
    const char *last = nullptr;
    if (work->cupMoved) {
        work->lastReminderSecond = CurrentSecond();
        if (MatchesSign(work, CHAW_LECTURE_SIGNS[first ? 1 : 2])) {
            ChawAdvanceLecture(work, phase);
            work->enabled = 1;
            return false;
        }
        if (!work->error) {
            work->error = !MatchesSign(work, CHAW_LECTURE_SIGNS[first ? 1 : 2]);
            if (!work->error || work->row == 1)
                return true;
            if (work->selectedCup == selected) {
                middle = first ? "0038B033" : "0038B042";
                last = first ? "0038B034" : "0038B043";
            }
            if (++work->reminders == 3)
                work->reminders = 0;
            work->error = 1;
            ChawQueueSerif(firstLine, "0038B031", "0038B032", middle, last, nullptr);
        } else
            work->error = 0;
    } else if (ChawReminderDue(work)) {
        middle = first ? "0038B028" : "0038B040";
        last = first ? "0038B029" : "0038B041";
        ChawQueueSerif("0038B022", "0038B023", "0038B024", middle, last, nullptr);
    }
    return true;
}
#endif

#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_AREA_CHAW_PART == 3
#if defined(SHENMUE_EVENT_OVERLAY)
void ChawSaveReminderTime(ChawEventWork *work) {
    DateTime date;
    FTBL.GetCurrentDateTime(&date);
    work->lastReminderSecond = date.hour * 0xe10 + date.minute * 60 + (int)date.second;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
int ChawReminderDue(ChawEventWork *work) {
    DateTime date;
    unsigned second;
    FTBL.GetCurrentDateTime(&date);
    second = 0xe10 * date.hour + 60 * date.minute + date.second;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if ((unsigned)(work->lastReminderSecond + 100) > second)
#else
    work = (ChawEventWork *)((char *)work + 124);
    if ((unsigned)(((int *)work)[2] + 100) <= second) {
        ((int *)work)[2] = second;
        return 1;
    }
#endif
        return 0;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    work->lastReminderSecond = second;
    return 1;
#endif
}
#else
bool ChawReminderDue(ChawEventWork *work) {
    const std::uint32_t second = static_cast<std::uint32_t>(CurrentSecond());
    if (static_cast<std::uint32_t>(work->lastReminderSecond + 100) > second)
        return false;
    work->lastReminderSecond = static_cast<std::int32_t>(second);
    return true;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void ChawUpdateHand(ChawEventWork *work) {
    Vector3 position;
    Vector3i rotation;
    int difference;
    FTBL.GetCharaPosition(0x31646e68, -1, &position, 0);
    FTBL.GetScenarioCharacterEulerAngles(0x31646e68, &rotation, 0);
    if (work->handMovement) {
        position.x = (work->handTarget.x - chawPreviousHand.x) * CHAW_HAND_BLEND[work->ticks] + chawPreviousHand.x;
        position.z = (work->handTarget.z - chawPreviousHand.z) * CHAW_HAND_BLEND[work->ticks] + chawPreviousHand.z;
        if (work->ticks >= 12)
            work->handMovement = 0;
    } else {
        position.x = work->handTarget.x;
        position.z = work->handTarget.z;
    }
    position.y = 0.9f;
    FTBL.EV_AT_SetPos(0x31646e68, 0x38000000, &position);
    rotation.y &= 0xffff;
    difference = work->handYaw - rotation.y;
    if (((unsigned)difference & 0xffff) - 18u > 0xffdbu)
        rotation.y = work->handYaw;
    else if (difference > 0)
        rotation.y += (int)(difference * 0.25f);
    else
        rotation.y -= (int)((rotation.y - work->handYaw) * 0.25f);
    rotation.x = (unsigned short)(int)((FTBL.CalculateFixedSine(work->ticks << 9) + 270.0f) * 8192.0f / 45.0f);
    FTBL.EV_AT_SetAngY_0(0x31646e68, 0x38000000, &rotation, 0);
}
#else
void ChawUpdateHand(ChawEventWork *work) {
    Vector3 position;
    Vector3i rotation;
    EV_GetCharaPosition(CHAW_HAND, CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::Local);
    GetScenarioCharacterEulerAngles(CHAW_HAND, &rotation, EventTransformFlags::Local);
    if (work->handMovement) {
        position.x = (work->handTarget.x - chawPreviousHand.x) * CHAW_HAND_BLEND[work->ticks] + chawPreviousHand.x;
        position.z = (work->handTarget.z - chawPreviousHand.z) * CHAW_HAND_BLEND[work->ticks] + chawPreviousHand.z;
        if (work->ticks >= 12)
            work->handMovement = 0;
    } else {
        position.x = work->handTarget.x;
        position.z = work->handTarget.z;
    }
    position.y = 0.9f;
    EV_AT_SetPos(CHAW_HAND, EventTransformFlags::AllAxes, position);
    rotation.y = static_cast<std::uint16_t>(rotation.y);
    const std::int32_t difference = work->handYaw - rotation.y;
    if (static_cast<std::uint32_t>(static_cast<std::uint16_t>(difference)) - 18U > 0xffdbU)
        rotation.y = work->handYaw;
    else
        rotation.y +=
            static_cast<std::int32_t>(difference > 0 ? static_cast<double>(difference) * 0.25 : static_cast<double>(rotation.y - work->handYaw) * -0.25);
    rotation.x = static_cast<std::uint16_t>(
        static_cast<std::int32_t>((static_cast<double>(sin_fixed16(static_cast<std::int16_t>(work->ticks << 9))) + 270) * 8192 / 45));
    EV_AT_SetAngY(CHAW_HAND, EventTransformFlags::AllAxes, rotation);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void ChawSetHandTarget(ChawEventWork *work) {
    (work->handTarget).x = CHAW_HAND_X[work->row][work->selectedCup];
    (work->handTarget).y = 0.9f;
    (work->handTarget).z = CHAW_HAND_Z[work->row][work->selectedCup];
    work->handYaw = CHAW_HAND_YAW[work->row][work->selectedCup];
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void ChawSelectCup(ChawEventWork *work, int step) {
    register unsigned cup __asm__("r2");
    cup = work->selectedCup;
    cup += step;
    if (cup < 4) {
        work->handMovement = 1;
        work->selectedCup = cup;
        work->carriedCup = cup;
        work->row = work->cupRows[cup];
        ChawSetHandTarget(work);
        work->ticks = 0;
        FTBL.GetCharaPosition(0x31646e68, 0xffffffff, &chawPreviousHand, 0);
    }
}
#else
void ChawSelectCup(ChawEventWork *work, std::int32_t step) {
    const std::int32_t cup = work->selectedCup + step;
    if (static_cast<std::uint32_t>(cup) <= 3) {
        work->selectedCup = cup;
        work->carriedCup = cup;
        work->handMovement = 1;
        work->row = work->cupRows[cup];
        work->handTarget = ChawGetHandTarget(work->row * 4 + cup);
        work->ticks = 0;
        work->handYaw = ChawGetHandYaw(work->row * 4 + cup);
        EV_GetCharaPosition(CHAW_HAND, CHARACTER_TRANSLATION_ROOT, &chawPreviousHand, EventTransformFlags::Local);
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void ChawMoveCup(ChawEventWork *work, int step) {
    register unsigned row __asm__("r3");
    row = work->row;
    row += step;
    if (row < 3) {
        work->handMovement = 2;
        work->cupMoved = 1;
        work->row = row;
        ChawSetHandTarget(work);
        work->ticks = 0;
        FTBL.GetCharaPosition(0x31646e68, 0xffffffff, &chawPreviousHand, 0);
    }
}
#else
void ChawMoveCup(ChawEventWork *work, std::int32_t step) {
    const std::uint32_t row = static_cast<std::uint32_t>(work->row + step);
    if (row <= 2) {
        work->row = static_cast<std::int32_t>(row);
        work->handMovement = 2;
        work->cupMoved = 1;
        const std::int32_t cell = work->selectedCup + 4 * work->row;
        work->handTarget = ChawGetHandTarget(cell);
        work->ticks = 0;
        work->handYaw = ChawGetHandYaw(cell);
        EV_GetCharaPosition(CHAW_HAND, CHARACTER_TRANSLATION_ROOT, &chawPreviousHand, EventTransformFlags::Local);
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void ChawAttachCup(ChawEventWork *work, int cup) {
    Vector3 position;
    const Vector3 *origin;
    FTBL.GetCharaPosition(0x31646e68, -1, &position, 0);
    origin = chawCupPositions;
    position.x += (cup * 0.1f + origin->x) - CHAW_HAND_X[0][work->selectedCup];
    position.y += origin->y - 0.9f;
    position.z += origin->z - CHAW_HAND_Z[0][work->selectedCup];
    FTBL.EV_AT_SetPos(work->cups[cup], 0x38000000, &position);
}
#else
void ChawAttachCup(ChawEventWork *work, std::int32_t cup) {
    Vector3 position;
    EV_GetCharaPosition(CHAW_HAND, CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::Local);
    position.x += (static_cast<float>(cup) * 0.1f - 0.15000001f) - CHAW_HAND_X[work->selectedCup];
    position.y += -0.14999998f;
    position.z += 0.30000001f - CHAW_HAND_Z[work->selectedCup];
    EV_AT_SetPos(work->cups[cup], EventTransformFlags::AllAxes, position);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void ChawPlaceCup(ChawEventWork *work, int cup) {
    Vector3 position;
    Vector3i rotation;
    position.x = chawCupPositions[work->cupRows[cup]].x + (float)cup * 0.1f;
    position.y = 0.75f;
    position.z = chawCupPositions[work->cupRows[cup]].z;
    FTBL.EV_AT_SetPos(work->cups[cup], 0x38000000, &position);
    rotation.x = 0;
    rotation.y = 0xa000;
    rotation.z = 0;
    FTBL.EV_AT_SetAngY_0(work->cups[cup], 0x38000000, &rotation, 0);
}
#else
void ChawPlaceCup(ChawEventWork *work, std::int32_t cup) {
    const std::int32_t row = work->cupRows[cup];
    const float x = row == 3 ? std::bit_cast<float>(AREA_ENTITY_POSITION_IMAGE.terminator.name) : AREA_ENTITY_POSITION_IMAGE.positions[row].x;
    const float z = row == 3 ? std::bit_cast<float>(AREA_ENTITY_POSITION_IMAGE.adjacentFlagIds[1]) : AREA_ENTITY_POSITION_IMAGE.positions[row].z;
    const Vector3 position{static_cast<float>(cup) * 0.1f + x, 0.75f, z};
    EV_AT_SetPos(work->cups[cup], EventTransformFlags::AllAxes, position);
    EV_AT_SetAngY(work->cups[cup], EventTransformFlags::AllAxes, Vector3i{0, 40960, 0});
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void ChawAdjustCupRow(ChawEventWork *work, int cup, int step) {
    int row;
    row = work->cupRows[cup];
    row += step;
    if (row < 0) {
    rowBelowZero:
        row = 0;
    }
    if (2 < row) {
        row = 2;
    }
    work->cupRows[cup] = row;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
int MatchesSign(ChawEventWork *work, int *sign) {
    int i;
    for (i = 0; i < 4; i++)
        if (work->cupRows[i] != sign[i])
            return 0;
    return 1;
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void ChawSetupChoice(int seconds) {
    short choices[4];
    choices[0] = -1;
    choices[1] = 149;
    choices[2] = 152;
    choices[3] = CHAW_EXIT_CHOICE;
    FTBL.SetupControlSpeakAndUI(choices, seconds * 30, 152, 2);
}
#else
void ChawSetupChoice(std::int16_t seconds) {
    std::int16_t choices[4]{-1, 149, 152, 34};
    SetupControlSpeakAndUI(choices, 30 * seconds, 152, 2);
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void ChawStoreSign(ChawEventWork *work) {
    if (work->entry == 21) {
        int flag;
        for (flag = 16; flag < 32; flag++)
            FTBL.EV_SetPlayerFlag(16, flag, 85);
    } else {
        unsigned char sign = (work->cupRows[3] << 6) | (work->cupRows[2] << 4) | (work->cupRows[1] << 2) | work->cupRows[0];
        if (work->entry > 15)
            work->entry -= 16;
        FTBL.EV_SetPlayerFlag(16, work->entry + 16, sign);
    }
}
#else
void ChawStoreSign(ChawEventWork *work) {
    if (work->entry == 21) {
        for (std::int16_t index = 16; index <= 31; ++index)
            EV_SetPlayerFlag(PlayerFlagWriteMode::Stat, index, 85);
    } else {
        const std::uint8_t sign = static_cast<std::uint8_t>(work->cupRows[0] | (4 * (work->cupRows[1] | (4 * (work->cupRows[2] | (4 * work->cupRows[3]))))));
        if (work->entry >= 16)
            work->entry -= 16;
        EV_SetPlayerFlag(PlayerFlagWriteMode::Stat, static_cast<std::int16_t>(work->entry + 16), sign);
    }
}
#endif

#if defined(SHENMUE_EVENT_OVERLAY)
void ChawReadCupRow(ChawEventWork *work, int cup) {
    if (work->entry == 21)
        work->cupRows[cup] = 1;
    else {
        register int flag __asm__("r5");
        flag = work->entry;
        if (flag > 15) {
            SHENMUE_EVENT_OPAQUE(work);
            {
                register int entry __asm__("r1") = work->entry;
                flag = entry - 16;
            }
        }
        work->cupRows[cup] = (FTBL.EV_GetPlayerFlag(15, flag + 16) >> (2 * cup)) & 3;
    }
}
#endif

#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace shenmue::s2
#endif
