#include "s2/areas/area_gach.hpp"
#include "s2/areas/gach_tables.hpp"
#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/area_event.hpp"
#include "s2/author.hpp"
#include "s2/camera.hpp"
#include "s2/character.hpp"
#include "s2/event_characters.hpp"
#include "s2/event_gameplay_queued.hpp"
#include "s2/event_queued.hpp"
#include "s2/event_runtime.hpp"
#include "s2/game_runtime.hpp"
#include "s2/sound_program.hpp"
#include "s2/face.hpp"
#include "s2/hand.hpp"
#include "s2/help.hpp"
#include "s2/input.hpp"
#include "s2/inventory.hpp"
#include "s2/map_control.hpp"
#include "s2/motion_work.hpp"
#include "s2/npc.hpp"
#include "s2/npc_package.hpp"
#include "s2/pak.hpp"
#include "s2/player.hpp"
#include "s2/save.hpp"
#include "s2/scene_data.hpp"
#include "s2/ui.hpp"
#include "s2/step_event.hpp"
#include <cmath>
#include <cstring>
#include <cstdio>
namespace shenmue::s2 {
namespace {
shen_name machineCharacter;
std::int32_t capsuleColour, coinTurnFrames, secondTurnFrames, capsuleFallFrames, shellFallFrames, colourFallFrames, rightHandFrames, leftHandFrames;
std::uint16_t motionStartFrame;
float shellFallStep, colourFallStep, fadeInFrames, fadeOutFrames, prizeRandom;
float prizeRarityCounts[6];
Vector3 originalPartPosition[2];
Vector3i originalPartRotation[2];
GachHandRecord handRecord;
const GachHandRecord *handRecords;
inline constexpr shen_name controllerNames[]{GACH_RYO, SHEN_NAME(CAPR), SHEN_NAME(CAPB), SHEN_NAME(CAPG), SHEN_NAME(CAPY), SHEN_NAME(CUWH), GACH_SHELL,
    SHEN_NAME(CDBL), SHEN_NAME(CDRD), SHEN_NAME(CDGR), SHEN_NAME(CDYE)};
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
const GachCatalogEntry &Prize(const GachTaskWork *work) {
    return gachCatalog[gachSets[work->set].tiers[work->rarity][work->selection]];
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
std::int64_t Package(std::int32_t operation, const char *first = nullptr, const char *second = nullptr) {
    return EV_pakUtils(PakCategory::Package, operation, reinterpret_cast<std::uintptr_t>(first), reinterpret_cast<std::uintptr_t>(second));
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
void Place(shen_name character, shen_name parent, const Vector3 &position) {
    EventSetPosition request{0, character, parent, position, 0};
    EVT_AT_SetPosRot(&request);
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
void Turn(shen_name character, shen_name parent, float degrees) {
    EventSetAngle request{0, character, parent, degrees, 0};
    EVT_AT_SetAngY_Callback(&request);
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
void Cling(shen_name target, shen_name character, std::int32_t bone, const Vector3 &position, const Vector3i &rotation, std::int32_t delay) {
    if (!delay) {
        EventCling request{0, target, character, bone, position, rotation, 0, 0};
        EVT_AT_Cling(&request);
    } else {
        HLib::Task *const task = HLib::EnqueueTaskWithParameter(EVT_AT_Cling, 6, 0x0b, sizeof(EventCling), GACH_TASK);
        RegisterEventTask(task);
        *static_cast<EventCling *>(HLib::GetTaskParameter(task)) = {1, target, character, bone, position, rotation, 0, static_cast<float>(delay)};
    }
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
void Uncling(shen_name target, std::int32_t delay) {
    if (!delay) {
        EventCling request;
        request.cleanup = 0;
        request.target = target;
        request.character = {};
        request.mode = 1;
        request.delay = 0;
        EVT_AT_Cling(&request);
    } else {
        HLib::Task *const task = HLib::EnqueueTaskWithParameter(EVT_AT_Cling, 6, 0x0b, sizeof(EventCling), GACH_TASK);
        RegisterEventTask(task);
        EventCling *const request = static_cast<EventCling *>(HLib::GetTaskParameter(task));
        request->cleanup = 1;
        request->target = target;
        request->character = {};
        request->mode = 1;
        request->delay = static_cast<float>(delay);
    }
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
void Display(shen_name character, std::int32_t delay, std::int32_t mode) {
    EVT_AT_ObjectDisp_1(character, delay, mode);
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
void Pose(shen_name character, std::int32_t *command, std::int16_t ticks) {
    ApplyCharacterHandPoseCommand(ctrlGetCharaByName(character), 0, reinterpret_cast<std::byte *>(command), ticks);
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
void QueuePose(std::int32_t *command, std::uint32_t ticks, std::int32_t delay) {
    Queue_EVT_AT_CtrlHandUp_1(GACH_RYO, 0, reinterpret_cast<std::byte *>(command), ticks, delay);
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
void Queue(HLib::TaskCallback callback) {
    HLib::EnqueueTaskWithoutParameter(callback, 4, 0x0b, GACH_TASK.name);
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_GACH_PART == GACH_PART_SUPPORT
#if defined(SHENMUE_EVENT_OVERLAY)
void Speak(GachTaskWork *work, unsigned char mode) {
    switch (mode) {
    case 0: {
        unsigned char choice = FTBL.GetRandomNumberInRange(2.0f);
        if (choice == 0)
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            GachQueueMessage("●青１回５ドルか…");
#else
            work->voice = FTBL.EV_PlayDialogue("0108A031");
#endif
        else
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            GachQueueMessage("●青ガチャガチャ…＆１回５ドルか…");
        return;
#else
            work->voice = FTBL.EV_PlayDialogue("0108A036");
        break;
#endif
    }
    case 1: {
        unsigned char choice = FTBL.GetRandomNumberInRange(2.0f);
        if (choice == 0)
            work->voice = FTBL.EV_PlayDialogue("0108A026");
        else
            work->voice = FTBL.EV_PlayDialogue("0108A027");
        break;
    }
    case 2: {
        unsigned char choice = FTBL.GetRandomNumberInRange(3.0f);
        switch (choice) {
        case 0:
            work->voice = FTBL.EV_PlayDialogue("0108A006");
            break;
        case 1:
            work->voice = FTBL.EV_PlayDialogue("0108A007");
            break;
        default:
            work->voice = FTBL.EV_PlayDialogue("0108A008");
            break;
        }
        break;
    }
    case 3: {
        unsigned char choice = FTBL.GetRandomNumberInRange(3.0f);
        switch (choice) {
        case 0:
            work->voice = FTBL.EV_PlayDialogue("0108A003");
            break;
        case 1:
            work->voice = FTBL.EV_PlayDialogue("0108A004");
            break;
        default:
            work->voice = FTBL.EV_PlayDialogue("0108A005");
            break;
        }
        break;
    }
    case 4: {
        unsigned char choice = FTBL.GetRandomNumberInRange(3.0f);
        switch (choice) {
        case 0:
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            work->voice = FTBL.EV_PlayDialogue("0108A009");
#else
            EVT_AT_SetVoice("0108A009", 4);
#endif
            break;
        case 1:
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            work->voice = FTBL.EV_PlayDialogue("0108A010");
#else
            EVT_AT_SetVoice("0108A010", 4);
#endif
            break;
        default:
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            work->voice = FTBL.EV_PlayDialogue("0108A011");
#else
            EVT_AT_SetVoice("0108A011", 4);
#endif
            break;
        }
        break;
    }
    default:
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.EventAssertNullsub("./src/et_GACH.c", 0x52a);
        return;
#else
        FTBL.EventAssertNullsub("./src/et_GACH.c", 0x646);
        break;
#endif
    }
}
#else
// @verified - p
void Speak(GachTaskWork *work, std::uint8_t mode) {
    const char *voice = nullptr;
    switch (mode) {
    case 0:
        voice = static_cast<std::uint8_t>(GetRandomNumberInRange(2)) == 0 ? "0108A031" : "0108A036";
        break;
    case 1:
        voice = static_cast<std::uint8_t>(GetRandomNumberInRange(2)) == 0 ? "0108A026" : "0108A027";
        break;
    case 2: {
        const std::int32_t choice = static_cast<std::int32_t>(GetRandomNumberInRange(3));
        voice = choice == 0 ? "0108A006" : choice == 1 ? "0108A007" : "0108A008";
        break;
    }
    case 3: {
        const std::int32_t choice = static_cast<std::int32_t>(GetRandomNumberInRange(3));
        voice = choice == 0 ? "0108A003" : choice == 1 ? "0108A004" : "0108A005";
        break;
    }
    case 4: {
        const std::int32_t choice = static_cast<std::int32_t>(GetRandomNumberInRange(3));
        EVT_AT_SetVoice(choice == 0 ? "0108A009" :
                choice == 1         ? "0108A010" :
                                      "0108A011",
            1,
            4); // @text 0108A009 EN: "No, I guess not." | JA: "いや、やめとこう。" ; 0108A010 EN: "I guess not." | JA: "やっぱり、やめよう。" ; 0108A011 EN: "I won't this time." | JA: "やめとくか。"
        return;
    }
    default:
        return;
    }
    work->voice = EV_PlayDialogue(voice);
}
#endif
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_GACH_PART == GACH_PART_RESPONSES
#if defined(SHENMUE_EVENT_OVERLAY)
void SpeakPrize(GachTaskWork *work) {
    if (work->rarity < 2) {
        switch ((unsigned char)FTBL.GetRandomNumberInRange(4.0f)) {
        case 0:
            work->voice = FTBL.EV_PlayDialogue("0108A022");
            break;
        case 1:
            work->voice = FTBL.EV_PlayDialogue("0108A023");
            break;
        case 2:
            work->voice = FTBL.EV_PlayDialogue("0108A024");
            break;
        default:
            work->voice = FTBL.EV_PlayDialogue("0108A025");
            break;
        }
    } else if (work->previousItem == gachCatalog[GachPrizeIndex(work)].item) {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        switch ((unsigned char)FTBL.GetRandomNumberInRange(3.0f)) {
        case 0:
            work->voice = FTBL.EV_PlayDialogue("0108A019");
            break;
        case 1:
            work->voice = FTBL.EV_PlayDialogue("0108A020");
            break;
        default:
            work->voice = FTBL.EV_PlayDialogue("0108A021");
            break;
#else
        if (work->set != 11) {
            switch ((unsigned char)FTBL.GetRandomNumberInRange(3.0f)) {
            case 0:
                work->voice = FTBL.EV_PlayDialogue("0108A019");
                break;
            case 1:
                work->voice = FTBL.EV_PlayDialogue("0108A020");
                break;
            default:
                work->voice = FTBL.EV_PlayDialogue("0108A021");
                break;
            }
        } else {
            switch ((unsigned char)FTBL.GetRandomNumberInRange(5.0f)) {
            case 0:
                work->voice = FTBL.EV_PlayDialogue("0108A014");
                break;
            case 1:
                work->voice = FTBL.EV_PlayDialogue("0108A015");
                break;
            case 2:
                work->voice = FTBL.EV_PlayDialogue("0108A016");
                break;
            case 3:
                work->voice = FTBL.EV_PlayDialogue("0108A017");
                break;
            default:
                work->voice = FTBL.EV_PlayDialogue("0108A018");
                break;
            }
#endif
        }
    } else {
        switch ((unsigned char)FTBL.GetRandomNumberInRange(5.0f)) {
        case 0:
            work->voice = FTBL.EV_PlayDialogue("0108A014");
            break;
        case 1:
            work->voice = FTBL.EV_PlayDialogue("0108A015");
            break;
        case 2:
            work->voice = FTBL.EV_PlayDialogue("0108A016");
            break;
        case 3:
            work->voice = FTBL.EV_PlayDialogue("0108A017");
            break;
        default:
            work->voice = FTBL.EV_PlayDialogue("0108A018");
            break;
        }
    }
    FTBL.DebugLogToFileRemoved(">>> wk->prize_back = %d\n", work->previousItem);
    FTBL.DebugLogToFileRemoved(">>> item_list[][][].icon = %d\n", gachCatalog[GachPrizeIndex(work)].item);
    work->previousItem = gachCatalog[GachPrizeIndex(work)].item;
}
#else
// @verified - p
void SpeakPrize(GachTaskWork *work) {
    const char *voice;
    if (work->rarity < 2) {
        const std::int32_t choice = static_cast<std::int32_t>(GetRandomNumberInRange(4));
        voice = choice == 0 ? "0108A022" : choice == 1 ? "0108A023" : choice == 2 ? "0108A024" : "0108A025";
    } else if (work->previousItem != Prize(work).item || work->set == 11) {
        const std::int32_t choice = static_cast<std::int32_t>(GetRandomNumberInRange(5));
        voice = choice == 0 ? "0108A014" : choice == 1 ? "0108A015" : choice == 2 ? "0108A016" : choice == 3 ? "0108A017" : "0108A018";
    } else {
        const std::int32_t choice = static_cast<std::int32_t>(GetRandomNumberInRange(3));
        voice = choice == 0 ? "0108A019" : choice == 1 ? "0108A020" : "0108A021";
    }
    work->voice = EV_PlayDialogue(voice);
    work->previousItem = Prize(work).item;
}
#endif
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_GACH_PART == GACH_PART_RESPONSES
#if defined(SHENMUE_EVENT_OVERLAY)
void BeginExit(GachTaskWork *work) {
    FTBL.camCtrlSetState(0);
    FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(GACH_RYO), 0, 0);
    work->state = 12;
}
#else
// @verified - p
void BeginExit(GachTaskWork *work) {
    using enum CameraState;
    camCtrlSetState(Init);
    mtwkUpdateWithPosition(scenFindMotionwork(GACH_RYO), nullptr, 0);
    work->state = 12;
}
#endif
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_GACH_PART == GACH_PART_SUPPORT
#if defined(SHENMUE_EVENT_OVERLAY)
const char *MachineArchive(GachTaskWork *work) {
    FTBL.DebugLogToFileRemoved(">>> GACH ID = ");
    FTBL.DebugLogToFileRemoved("%c%c%c%c", work->machine & 255, (work->machine >> 8) & 255, (work->machine >> 16) & 255, work->machine >> 24);
    FTBL.DebugLogToFileRemoved("\n");
    switch (work->machine) {
    case SHEN_NAME4('G', 'A', '0', '1'):
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        return gachMachineArchives[3];
#else
        return gachMachineArchives[5];
#endif
    case SHEN_NAME4('G', 'A', '0', '2'):
        return gachMachineArchives[0];
    case SHEN_NAME4('G', 'A', '0', '3'):
        return gachMachineArchives[2];
    case SHEN_NAME4('G', 'A', '0', '5'):
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        return gachMachineArchives[4];
#else
        return gachMachineArchives[9];
#endif
    case SHEN_NAME4('G', 'A', '0', '6'):
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        return gachMachineArchives[4];
#else
        return gachMachineArchives[0];
#endif
    case SHEN_NAME4('G', 'A', '0', '7'):
        return gachMachineArchives[1];
    case SHEN_NAME4('G', 'A', '0', '8'):
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        return gachMachineArchives[4];
#else
        return gachMachineArchives[3];
#endif
    case SHEN_NAME4('G', 'A', '0', '9'):
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        return gachMachineArchives[4];
#else
        return gachMachineArchives[9];
#endif
    case SHEN_NAME4('G', 'A', '1', '0'):
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        return gachMachineArchives[4];
#else
        return gachMachineArchives[6];
#endif
    case SHEN_NAME4('G', 'A', '1', '1'):
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        return gachMachineArchives[4];
#else
        return gachMachineArchives[8];
#endif
    case SHEN_NAME4('G', 'A', '1', '2'):
        return gachMachineArchives[4];
    case SHEN_NAME4('G', 'A', '1', '3'):
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        return gachMachineArchives[4];
#else
        return gachMachineArchives[7];
#endif
    case SHEN_NAME4('G', 'A', '1', '4'):
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        return gachMachineArchives[4];
#else
        return gachMachineArchives[0];
#endif
    case SHEN_NAME4('G', 'A', '1', '5'):
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        return gachMachineArchives[4];
#else
        return gachMachineArchives[1];
#endif
    case SHEN_NAME4('G', 'A', '1', '6'):
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        return gachMachineArchives[4];
#else
        return gachMachineArchives[6];
#endif
    case SHEN_NAME4('G', 'A', '5', '0'):
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        return gachMachineArchives[4];
#else
        return gachMachineArchives[3];
#endif
    case SHEN_NAME4('G', 'A', '5', '1'):
        return gachMachineArchives[1];
    case SHEN_NAME4('G', 'A', '5', '2'):
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        return gachMachineArchives[4];
#else
        return gachMachineArchives[9];
#endif
    case SHEN_NAME4('G', 'A', '5', '3'):
        return gachMachineArchives[0];
    case SHEN_NAME4('G', 'A', '5', '4'):
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        return gachMachineArchives[4];
#else
        return gachMachineArchives[7];
#endif
    case SHEN_NAME4('G', 'A', '5', '5'):
        return gachMachineArchives[2];
    case SHEN_NAME4('G', 'A', '5', '6'):
        return gachMachineArchives[1];
    case SHEN_NAME4('G', 'A', '5', '7'):
        return gachMachineArchives[4];
    case SHEN_NAME4('G', 'A', '5', '8'):
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        return gachMachineArchives[4];
#else
        return gachMachineArchives[7];
#endif
    case SHEN_NAME4('G', 'A', '5', '9'):
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        return gachMachineArchives[4];
#else
        return gachMachineArchives[9];
#endif
    case SHEN_NAME4('G', 'A', '6', '0'):
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        return gachMachineArchives[4];
#else
        return gachMachineArchives[6];
#endif
    case SHEN_NAME4('G', 'A', '6', '1'):
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        return gachMachineArchives[4];
#else
        return gachMachineArchives[8];
#endif
    case SHEN_NAME4('G', 'A', '6', '2'):
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        return gachMachineArchives[0];
#else
        return gachMachineArchives[5];
#endif
    case SHEN_NAME4('G', 'A', '6', '3'):
        return gachMachineArchives[4];
    case SHEN_NAME4('G', 'A', '6', '4'):
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        return gachMachineArchives[0];
#else
        return gachMachineArchives[1];
#endif
    default:
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.EventAssertNullsub("./src/et_GACH.c", 0x559);
#else
        FTBL.EventAssertNullsub("./src/et_GACH.c", 0x675);
#endif
        return 0;
    }
}
#else
// @verified - p
const char *MachineArchive(shen_name machine) {
    GachLocalDebugNullsub();
    switch (machine.name) {
    case SHEN_NAME(GA10):
    case SHEN_NAME(GA60):
    case SHEN_NAME(GA16):
        return "GACH2H6G";
    case SHEN_NAME(GA50):
    case SHEN_NAME(GA08):
        return "GACH2H3G";
    case SHEN_NAME(GA01):
    case SHEN_NAME(GA62):
        return "GACH2H5G";
    case SHEN_NAME(GA11):
    case SHEN_NAME(GA61):
        return "GACH2H8G";
    case SHEN_NAME(GA51):
    case SHEN_NAME(GA64):
    case SHEN_NAME(GA15):
    case SHEN_NAME(GA56):
    case SHEN_NAME(GA07):
        return "GACH2H1G";
    case SHEN_NAME(GA14):
    case SHEN_NAME(GA06):
    case SHEN_NAME(GA53):
    case SHEN_NAME(GA02):
        return "GACH2H0G";
    case SHEN_NAME(GA57):
    case SHEN_NAME(GA12):
    case SHEN_NAME(GA63):
        return "GACH2H4G";
    case SHEN_NAME(GA09):
    case SHEN_NAME(GA59):
    case SHEN_NAME(GA05):
    case SHEN_NAME(GA52):
        return "GACH2H9G";
    case SHEN_NAME(GA03):
    case SHEN_NAME(GA55):
        return "GACH2H2G";
    case SHEN_NAME(GA58):
    case SHEN_NAME(GA54):
    case SHEN_NAME(GA13):
        return "GACH2H7G";
    default:
        return nullptr;
    }
}
#endif
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_GACH_PART == GACH_PART_ANIMATION
#if defined(SHENMUE_EVENT_OVERLAY)
void GachFirstTurnCallback(void *data) {
    Vector3 position;
    Vector3i rotation;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (coinTurnFrames > 132 - motionStartFrame) {
#else
    if (coinTurnFrames > 136 - motionStartFrame) {
#endif
        rotation.x = 0;
        rotation.y = 0;
        rotation.z = -4096;
        FTBL.scenApplyPosOrRotToChildId(machineCharacter, 152, 0, &rotation, 1);
        position.x = 0;
        position.y = .0008f;
        position.z = 0;
        FTBL.scenApplyPosOrRotToChildId(machineCharacter, 153, &position, 0, 1);
    }
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (coinTurnFrames > 139 - motionStartFrame) {
#else
    if (coinTurnFrames > 143 - motionStartFrame) {
#endif
        position.x = 0;
        position.y = -.0064f;
        position.z = 0;
        FTBL.scenApplyPosOrRotToChildId(machineCharacter, 153, &position, 0, 1);
        coinTurnFrames = 0;
        FTBL.HLib_DestroyCurrentTask();
    }
    ++coinTurnFrames;
}
#else
// @verified - p
void GachFirstTurnCallback(void *) {
    if (coinTurnFrames > 136 - motionStartFrame) {
        Vector3i rotation{0, 0, -4096};
        Vector3 position{0, 0.00079999998f, 0};
        EV_scenApplyPosOrRotToPartOf(machineCharacter, 152, nullptr, &rotation, EventCharacterPartTransformMode::Relative);
        EV_scenApplyPosOrRotToPartOf(machineCharacter, 153, &position, nullptr, EventCharacterPartTransformMode::Relative);
    }
    if (coinTurnFrames > 143 - motionStartFrame) {
        Vector3 position{0, -0.0063999998f, 0};
        EV_scenApplyPosOrRotToPartOf(machineCharacter, 153, &position, nullptr, EventCharacterPartTransformMode::Relative);
        coinTurnFrames = 0;
        HLib::DestroyCurrentTask();
    }
    ++coinTurnFrames;
}
#endif
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_GACH_PART == GACH_PART_ANIMATION
#if defined(SHENMUE_EVENT_OVERLAY)
void GachSecondTurnCallback(void *data) {
    Vector3 position;
    Vector3i rotation;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (secondTurnFrames > 153 - motionStartFrame) {
#else
    if (secondTurnFrames > 155 - motionStartFrame) {
#endif
        rotation.x = 0;
        rotation.y = 0;
        rotation.z = -4096;
        FTBL.scenApplyPosOrRotToChildId(machineCharacter, 152, 0, &rotation, 1);
        position.x = 0;
        position.y = .0008f;
        position.z = 0;
        FTBL.scenApplyPosOrRotToChildId(machineCharacter, 153, &position, 0, 1);
    }
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (secondTurnFrames > 160 - motionStartFrame) {
#else
    if (secondTurnFrames > 162 - motionStartFrame) {
#endif
        position.x = 0;
        position.y = -.0064f;
        position.z = 0;
        FTBL.scenApplyPosOrRotToChildId(machineCharacter, 153, &position, 0, 1);
        secondTurnFrames = 0;
        FTBL.HLib_DestroyCurrentTask();
    }
    ++secondTurnFrames;
}
#else
// @verified - p
void GachSecondTurnCallback(void *) {
    if (secondTurnFrames > 155 - motionStartFrame) {
        Vector3i rotation{0, 0, -4096};
        Vector3 position{0, 0.00079999998f, 0};
        EV_scenApplyPosOrRotToPartOf(machineCharacter, 152, nullptr, &rotation, EventCharacterPartTransformMode::Relative);
        EV_scenApplyPosOrRotToPartOf(machineCharacter, 153, &position, nullptr, EventCharacterPartTransformMode::Relative);
    }
    if (secondTurnFrames > 162 - motionStartFrame) {
        Vector3 position{0, -0.0063999998f, 0};
        EV_scenApplyPosOrRotToPartOf(machineCharacter, 153, &position, nullptr, EventCharacterPartTransformMode::Relative);
        secondTurnFrames = 0;
        HLib::DestroyCurrentTask();
    }
    ++secondTurnFrames;
}
#endif
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_GACH_PART == GACH_PART_ANIMATION
#if defined(SHENMUE_EVENT_OVERLAY)
void GachCapsuleFallCallback(void *data) {
    Vector3 position;
    Vector3i rotation;
    float samples[20] = {0.00100000005f, 0.00200000009f, 0.00400000019f, 0.00700000022f, 0.0109999999f, 0.0149999997f, 0.0199999996f, 0.0260000005f,
        -0.00100000005f, -0.00600000005f, -0.00300000003f, -0.00100000005f, 0.00100000005f, 0.00300000003f, 0.00600000005f, 0.00999999978f, -0.00200000009f,
        -0.00100000005f, 0.00100000005f, 0.000199999995f};
    if (capsuleFallFrames == 160 - motionStartFrame) {
        EVT_AT_SetPos(gachCapsules[capsuleColour], SHEN_NAME4('G', 'D', 'U', 'M'), .1f, .5f, .2f, 0);
        FTBL.EV_EnableCharacterDisplay(gachCapsules[capsuleColour]);
    }
    if (capsuleFallFrames > 160 - motionStartFrame) {
        FTBL.GetCharaPosition(gachCapsules[capsuleColour], -1, &position, 0x40000000);
        {
            float *height = &position.y;
            float *table = samples;
            int index = capsuleFallFrames - 161;
            index += motionStartFrame;
            *height -= table[index];
        }
        FTBL.EV_AT_SetPos(gachCapsules[capsuleColour], 0x78000000, &position);
        FTBL.GetScenarioCharacterEulerAngles(gachCapsules[capsuleColour], &rotation, 0x40000000);
        rotation.x += 910;
        rotation.y -= 1820;
        rotation.z -= 3640;
        FTBL.EV_AT_SetAngY_0(gachCapsules[capsuleColour], 0x78000000, &rotation, 0);
    }
    if (capsuleFallFrames > 180 - motionStartFrame) {
        capsuleFallFrames = 0;
        FTBL.HLib_DestroyCurrentTask();
    }
    ++capsuleFallFrames;
}
#else
// @verified - p
void GachCapsuleFallCallback(void *) {
    const shen_name capsule = gachCapsules[capsuleColour];
    if (capsuleFallFrames == 160 - motionStartFrame) {
        Place(capsule, GACH_BASE, {0.1f, 0.5f, 0.2f});
        EV_EnableCharacterDisplay(capsule);
    }
    if (capsuleFallFrames > 160 - motionStartFrame) {
        Vector3 position;
        Vector3i rotation;
        EV_GetCharaPosition(capsule, CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::World);
        position.y -= gachFallSamples[motionStartFrame - 161 + capsuleFallFrames];
        EV_AT_SetPos(capsule, EventTransformFlags::World | EventTransformFlags::AllAxes, position);
        GetScenarioCharacterEulerAngles(capsule, &rotation, EventTransformFlags::World);
        rotation.x += 910;
        rotation.y -= 1820;
        rotation.z -= 3640;
        EV_AT_SetAngY(capsule, EventTransformFlags::World | EventTransformFlags::AllAxes, rotation);
    }
    if (capsuleFallFrames > 180 - motionStartFrame) {
        capsuleFallFrames = 0;
        HLib::DestroyCurrentTask();
    }
    ++capsuleFallFrames;
}
#endif
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_GACH_PART == GACH_PART_ANIMATION
#if defined(SHENMUE_EVENT_OVERLAY)
void GachShellFallCallback(void *data) {
    Vector3 position;
    Vector3i rotation;
    if (shellFallFrames > 255 - motionStartFrame) {
        FTBL.GetCharaPosition(GACH_SHELL, -1, &position, 0x40000000);
        shellFallStep += .004f;
        position.y -= shellFallStep;
        FTBL.EV_AT_SetPos(GACH_SHELL, 0x78000000, &position);
        FTBL.GetScenarioCharacterEulerAngles(GACH_SHELL, &rotation, 0x40000000);
        rotation.x += 2730;
        rotation.y -= 1820;
        rotation.z -= 910;
        FTBL.EV_AT_SetAngY_0(GACH_SHELL, 0x78000000, &rotation, 0);
    }
    if (shellFallFrames > 305 - motionStartFrame) {
        shellFallFrames = 0;
        shellFallStep = .003f;
        FTBL.HLib_DestroyCurrentTask();
    }
    ++shellFallFrames;
}
#else
// @verified - p
void GachShellFallCallback(void *) {
    if (shellFallFrames > 255 - motionStartFrame) {
        Vector3 position;
        Vector3i rotation;
        EV_GetCharaPosition(GACH_SHELL, CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::World);
        shellFallStep += 0.0040000002f;
        position.y -= shellFallStep;
        EV_AT_SetPos(GACH_SHELL, EventTransformFlags::World | EventTransformFlags::AllAxes, position);
        GetScenarioCharacterEulerAngles(GACH_SHELL, &rotation, EventTransformFlags::World);
        rotation.x += 2730;
        rotation.y -= 1820;
        rotation.z -= 910;
        EV_AT_SetAngY(GACH_SHELL, EventTransformFlags::World | EventTransformFlags::AllAxes, rotation);
    }
    if (shellFallFrames > 305 - motionStartFrame) {
        shellFallStep = 0.003f;
        shellFallFrames = 0;
        HLib::DestroyCurrentTask();
    }
    ++shellFallFrames;
}
#endif
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_GACH_PART == GACH_PART_ANIMATION
#if defined(SHENMUE_EVENT_OVERLAY)
void GachColourFallCallback(void *data) {
    Vector3 position;
    Vector3i rotation;
    if (colourFallFrames > 303 - motionStartFrame) {
        FTBL.GetCharaPosition(gachColours[capsuleColour], -1, &position, 0x40000000);
        colourFallStep += .004f;
        position.y -= colourFallStep;
        FTBL.EV_AT_SetPos(gachColours[capsuleColour], 0x78000000, &position);
        FTBL.GetScenarioCharacterEulerAngles(gachColours[capsuleColour], &rotation, 0x40000000);
        rotation.x += 910;
        rotation.y += 1820;
        rotation.z += 3640;
        FTBL.EV_AT_SetAngY_0(gachColours[capsuleColour], 0x78000000, &rotation, 0);
    }
    if (colourFallFrames > 353 - motionStartFrame) {
        colourFallFrames = 0;
        colourFallStep = .003f;
        FTBL.HLib_DestroyCurrentTask();
    }
    ++colourFallFrames;
}
#else
// @verified - p
void GachColourFallCallback(void *) {
    const shen_name colour = gachColours[capsuleColour];
    if (colourFallFrames > 303 - motionStartFrame) {
        Vector3 position;
        Vector3i rotation;
        EV_GetCharaPosition(colour, CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::World);
        colourFallStep += 0.0040000002f;
        position.y -= colourFallStep;
        EV_AT_SetPos(colour, EventTransformFlags::World | EventTransformFlags::AllAxes, position);
        GetScenarioCharacterEulerAngles(colour, &rotation, EventTransformFlags::World);
        rotation.x += 910;
        rotation.y += 1820;
        rotation.z += 3640;
        EV_AT_SetAngY(colour, EventTransformFlags::World | EventTransformFlags::AllAxes, rotation);
    }
    if (colourFallFrames > 353 - motionStartFrame) {
        colourFallStep = 0.003f;
        colourFallFrames = 0;
        HLib::DestroyCurrentTask();
    }
    ++colourFallFrames;
}
#endif
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_GACH_PART == GACH_PART_ANIMATION
#if defined(SHENMUE_EVENT_OVERLAY)
void GachRightHandCallback(void *data) {
    Vector3i rotation;
    if (rightHandFrames > 125 - motionStartFrame) {
        rotation.x = 0;
        rotation.y = 0;
        rotation.z = 0;
        FTBL.imgmSetHandPos(FTBL.ctrlGetCharaByName(GACH_RYO), 0, 21, &rotation);
        FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(GACH_RYO), 0, gachTurnHandPose, 6);
        rightHandFrames = 0;
        FTBL.HLib_DestroyCurrentTask();
    }
    ++rightHandFrames;
}
#else
// @verified - p
void GachRightHandCallback(void *) {
    if (rightHandFrames > 125 - motionStartFrame) {
        const Vector3i rotation{};
        ApplyCharacterHandRotation(ctrlGetCharaByName(GACH_RYO), 0, 21, &rotation);
        Pose(GACH_RYO, gachTurnHandPose, 6);
        rightHandFrames = 0;
        HLib::DestroyCurrentTask();
    }
    ++rightHandFrames;
}
#endif
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_GACH_PART == GACH_PART_ANIMATION
#if defined(SHENMUE_EVENT_OVERLAY)
void GachBothHandsCallback(void *data) {
    Vector3i right, left;
    if (leftHandFrames > 193 - motionStartFrame) {
        right.x = 0;
        right.y = 3276;
        right.z = 63716;
        left.x = 0;
        left.y = 0;
        left.z = 2730;
        FTBL.imgmSetHandPos(FTBL.ctrlGetCharaByName(GACH_RYO), 0, 21, &right);
        FTBL.imgmSetHandPos(FTBL.ctrlGetCharaByName(GACH_RYO), 1, 21, &left);
        leftHandFrames = 0;
        FTBL.HLib_DestroyCurrentTask();
    }
    ++leftHandFrames;
}
#else
// @verified - p
void GachBothHandsCallback(void *) {
    if (leftHandFrames > 193 - motionStartFrame) {
        const Vector3i right{0, 3276, 63716}, left{0, 0, 2730};
        ApplyCharacterHandRotation(ctrlGetCharaByName(GACH_RYO), 0, 21, &right);
        ApplyCharacterHandRotation(ctrlGetCharaByName(GACH_RYO), 1, 21, &left);
        leftHandFrames = 0;
        HLib::DestroyCurrentTask();
    }
    ++leftHandFrames;
}
#endif
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_GACH_PART == GACH_PART_ANIMATION
#if defined(SHENMUE_EVENT_OVERLAY)
void GachFadeInCallback(void *data) {
    float frames = fadeInFrames;
    FTBL.SetScenarioCharacterTransparency(GACH_RYO, frames / 30);
    if (fadeInFrames > 30) {
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.SetScenarioCharacterTransparency(GACH_RYO, 1);
#endif
        fadeInFrames = 0;
        FTBL.HLib_DestroyCurrentTask();
    }
    fadeInFrames += 1;
}
#else
// @verified - p
void GachFadeInCallback(void *) {
    SetScenarioCharacterTransparency(GACH_RYO, fadeInFrames / 30);
    if (fadeInFrames > 30) {
        SetScenarioCharacterTransparency(GACH_RYO, 1);
        fadeInFrames = 0;
        HLib::DestroyCurrentTask();
    }
    fadeInFrames += 1;
}
#endif
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_GACH_PART == GACH_PART_ANIMATION
#if defined(SHENMUE_EVENT_OVERLAY)
void GachFadeOutCallback(void *data) {
    float remaining = 40 - fadeOutFrames;
    FTBL.SetScenarioCharacterTransparency(GACH_RYO, remaining / 40);
    if (fadeOutFrames > 40) {
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.SetScenarioCharacterTransparency(GACH_RYO, 0);
#endif
        FTBL.HLib_DestroyCurrentTask();
        fadeOutFrames = 0;
    }
    fadeOutFrames += 1;
}
#else
// @verified - p
void GachFadeOutCallback(void *) {
    SetScenarioCharacterTransparency(GACH_RYO, (40 - fadeOutFrames) / 40);
    if (fadeOutFrames > 40) {
        SetScenarioCharacterTransparency(GACH_RYO, 0);
        fadeOutFrames = 0;
        HLib::DestroyCurrentTask();
    }
    fadeOutFrames += 1;
}
#endif
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
void QueueGachPurchase(GachTaskWork *work) {
    SetScenarioCharacterTransparency(GACH_RYO, 1);
    mtwkSetRequestedRootMode(scenFindMotionwork(GACH_RYO), 0);
    if (work->status) {
        SetScenarioCharacterTransparency(GACH_RYO, 1);
        EVS_LoopCamera(3020, GACH_BASE, GACH_BASE);
        Place(GACH_RYO, GACH_BASE, {-0.13694000244140625f, 0, 0.8783109784126282f});
        Turn(GACH_RYO, GACH_BASE, 0);
        EVT_AT_SetMot(GACH_RYO, 0x1883, 99, 1, 0x80000000, 0);
        motionStartFrame = 99;
    } else {
        Speak(work, 3);
        EVS_LoopCamera(3010, GACH_BASE, GACH_BASE);
        Place(GACH_RYO, GACH_BASE, {-0.05f, 0, 0.71f});
        Turn(GACH_RYO, GACH_BASE, 0);
        EVT_AT_SetMot(GACH_RYO, 0x1883, 0, 1, 0x80000000, 0);
        motionStartFrame = 0;
        work->status = 1;
    }
    camCtrlDisableFilmBars();
    SetHighModelAndFaceFlagsForChara(ctrlGetCharaByName(GACH_RYO), Scheme, 10, 1);
    PATI_StartMoneyCount(0xfffffffb, 10);
    mtwkUpdateWithPosition(scenFindMotionwork(GACH_RYO), nullptr, 0);
    const std::uint32_t sounds[]{327, 621, 621, 624, 623, 622, 906, 906};
    const std::int32_t times[]{115, 134, 157, 174, 189, 228, 267, 319};
    for (std::int32_t i = 0; i < 8; ++i)
        EVT_AT_SetSound(sounds[i], times[i] - motionStartFrame);
    EVT_AT_SetCam(3030, GACH_BASE, GACH_BASE, 0, 0, 195 - motionStartFrame);
    capsuleColour = static_cast<std::int32_t>(GetRandomNumberInRange(4));
    work->capsule = static_cast<std::uint8_t>(capsuleColour);
    for (shen_name name : gachCapsules) {
        EV_AT_SetPos(name, EventTransformFlags::AllAxes, {0.1f, 0.5f, 0.2f});
        EV_DisableCharacterDisplay(name);
    }
    const Vector3i wrist{0, 0xa0f4, 0};
    ApplyCharacterHandRotation(ctrlGetCharaByName(GACH_RYO), 0, 21, &wrist);
    EV_DisableCharacterDisplay(gachColours[work->capsule]);
    EV_DisableCharacterDisplay(Prize(work).object);
    EV_DisableCharacterDisplay(GACH_SHELL);
    Cling(GACH_COIN, GACH_RYO, 14, {0.139f, 0.033f, -0.031f}, {16384, 12743, 0}, 0);
    QueuePose(gachCoinHandPose, 10, 112 - motionStartFrame);
    Uncling(GACH_COIN, 112 - motionStartFrame);
    Display(GACH_COIN, 112 - motionStartFrame, 1);
    Queue(GachRightHandCallback);
    Queue(GachBothHandsCallback);
    QueuePose(gachCoinHandPose, 6, 138 - motionStartFrame);
    QueuePose(gachTurnHandPose, 6, 148 - motionStartFrame);
    QueuePose(gachOpenShellPose, 20, 164 - motionStartFrame);
    Queue(GachFirstTurnCallback);
    Queue(GachSecondTurnCallback);
    Queue(GachCapsuleFallCallback);
    Queue(GachShellFallCallback);
    Queue(GachColourFallCallback);
    Cling(GACH_SHELL, GACH_RYO, 14, {0.094f, 0.008f, -0.056f}, {16384, 0, 0}, 195 - motionStartFrame);
    Cling(gachColours[work->capsule], GACH_RYO, 14, {0.094f, 0.008f, -0.056f}, {16384, 0, 0}, 195 - motionStartFrame);
    Display(gachCapsules[capsuleColour], 195 - motionStartFrame, 1);
    Display(GACH_SHELL, 195 - motionStartFrame, 0);
    Display(gachColours[work->capsule], 195 - motionStartFrame, 0);
    Cling(GACH_SHELL, GACH_RYO, 14, {0.094f, 0.008f, -0.056f}, {16384, 0, 0}, 225 - motionStartFrame);
    Cling(gachColours[work->capsule], GACH_RYO, 21, {0.089f, 0.042f, 0.026f}, {16384, 0, 0}, 225 - motionStartFrame);
    Uncling(GACH_SHELL, 257 - motionStartFrame);
    QueuePose(gachPrizeHandPose, 100, 257 - motionStartFrame);
    const Vector3 scale{handRecord.scale, handRecord.scale, handRecord.scale};
    mtwkSetMotionworkScale3(Prize(work).object, &scale);
    Cling(Prize(work).object, GACH_RYO, 14, {handRecord.position.x + 0.117f, handRecord.position.y + 0.017000001f, handRecord.position.z - 0.064999998f},
        {handRecord.rotation.x, handRecord.rotation.y + 32768, handRecord.rotation.z + 49152}, 277 - motionStartFrame);
    Display(Prize(work).object, 282 - motionStartFrame, 0);
    work->state = 10;
    if (motionStartFrame != 330)
        HLib::SetupTaskDelay(static_cast<std::uint16_t>(330 - motionStartFrame));
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY)
void BeginPrizeView(GachTaskWork *work) {
    using enum CameraState;
    Uncling(gachColours[work->capsule], 0);
    Uncling(Prize(work).object, 0);
    SpeakPrize(work);
    EV_DisableCharacterDisplay(GACH_RYO);
    SetLowQualityHands(ctrlGetCharaByName(GACH_HAND));
    SetHighModelXYZ(ctrlGetCharaByName(GACH_HAND), 1, 0, 0);
    EV_EnableCharacterDisplay(GACH_HAND);
    Place(GACH_HAND, GACH_BASE, {0.09f, 1.06f, 0.85f});
    EVT_AT_SetAng_Enqueue(GACH_HAND, GACH_BASE, 0, 0, 0, 0);
    EV_EnsureCharacterDraw(GACH_HAND);
    AT_SetLocalBaseChara(GACH_HAND_BASE, GACH_HAND);
    EV_AT_SetPos(GACH_HAND_BASE, EventTransformFlags::AllAxes, {0.1816f, -0.1991f, -0.35859999f});
    EV_AT_SetAngY(GACH_HAND_BASE, EventTransformFlags::AllAxes, {65327, 14902, 3045});
    AT_SetLocalBaseChara(Prize(work).object, GACH_HAND_BASE);
    SetScenarioCharacterTransparency(Prize(work).object, 1);
    EV_AT_SetPos(
        Prize(work).object, EventTransformFlags::AllAxes, {handRecord.position.x + 0.112f, handRecord.position.y + 0.046f, handRecord.position.z + 0.015f});
    EV_AT_SetAngY(
        Prize(work).object, EventTransformFlags::AllAxes, {handRecord.rotation.x + 4551, handRecord.rotation.y + 45511, handRecord.rotation.z + 50972});
    const Vector3i wrist{12743, 0, 0};
    ApplyCharacterHandRotation(ctrlGetCharaByName(GACH_HAND), 0, 21, &wrist);
    Pose(GACH_HAND, gachPrizeHandPose, 0);
    AT_SetLocalBaseChara(GACH_TARGET, Prize(work).object);
    work->viewOffset = {};
    EV_AT_SetPos(GACH_TARGET, EventTransformFlags::AllAxes, work->viewOffset);
    EV_AT_SetAngY(GACH_TARGET, EventTransformFlags::AllAxes, {});
    Vector3 position;
    EV_GetCharaPosition(GACH_TARGET, CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::World);
    camCtrlSetTargetPosition(position);
    AT_SetLocalBaseChara(GACH_CAMERA, GACH_BASE);
    EV_AT_SetPos(GACH_CAMERA, EventTransformFlags::AllAxes, {0.1785f, 1.1422f, 0.55379999f});
    EV_GetCharaPosition(GACH_CAMERA, CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::World);
    camCtrlSetNextPosition(position);
    camCtrlSetState(Event);
    work->savedFov = camCtrlGetPerspective();
    work->currentFov = 9102;
    work->state = 11;
    work->viewFrames = 0;
    work->handTurn = 0;
    work->secret = 0;
    AddInventoryItem(Prize(work).item, 1, 1);
    HLib::SetCurrentTaskTo(GachItemViewCallback);
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_GACH_PART == GACH_PART_RETURN
#if defined(SHENMUE_EVENT_OVERLAY)
void UpdateGachHandSway(GachTaskWork *work) {
    Vector3 position, target;
    FTBL.GetCharaPosition(SHEN_NAME4('T', 'E', '_', 'R'), 0xffffffff, &position, 0x40000000);
    work->sway[0] += 364;
    work->sway[1] += 546;
    work->sway[2] += 728;
    target.x = position.x + FTBL.CalculateFixedSine(work->sway[0] & 0xffff) * 0.000049999999f;
    target.y = position.y + FTBL.CalculateFixedSine(work->sway[1] & 0xffff) * 0.000049999999f;
    target.z = position.z + FTBL.CalculateFixedSine(work->sway[2] & 0xffff) * 0.000049999999f;
    FTBL.EV_AT_SetPos(SHEN_NAME4('T', 'E', '_', 'R'), 0x78000000, &target);
}
#else
// @verified - p
void UpdateGachHandSway(GachTaskWork *work) {
    Vector3 position;
    EV_GetCharaPosition(GACH_HAND, CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::World);
    work->sway[0] += 364;
    work->sway[1] += 546;
    work->sway[2] += 728;
    position.x += sin_fixed16(static_cast<std::int16_t>(work->sway[0])) * 0.000049999999f;
    position.y += sin_fixed16(static_cast<std::int16_t>(work->sway[1])) * 0.000049999999f;
    position.z += sin_fixed16(static_cast<std::int16_t>(work->sway[2])) * 0.000049999999f;
    EV_AT_SetPos(GACH_HAND, EventTransformFlags::World | EventTransformFlags::AllAxes, position);
}
#endif
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)

} // namespace
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
// @verified - p
void GachLocalDebugNullsub() {
}
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_GACH_PART == GACH_PART_SUPPORT
#if defined(SHENMUE_EVENT_OVERLAY)
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
void InitGach(void) {
    memset(&handRecord, 0, 160);
    handRecord.scale = .3f;
}
#endif
#else
// @verified - p
void InitGach() {
    std::memset(originalPartPosition, 0, sizeof(originalPartPosition));
    std::memset(originalPartRotation, 0, sizeof(originalPartRotation));
    machineCharacter = {};
    capsuleColour = 0;
    motionStartFrame = 0;
    handRecord = {};
    handRecords = nullptr;
    std::memset(prizeRarityCounts, 0, sizeof(prizeRarityCounts));
    coinTurnFrames = 0;
    secondTurnFrames = 0;
    capsuleFallFrames = 0;
    shellFallFrames = 0;
    colourFallFrames = 0;
    shellFallStep = 0.003f;
    colourFallStep = 0.003f;
    rightHandFrames = 0;
    leftHandFrames = 0;
    fadeInFrames = 0;
    fadeOutFrames = 0;
    prizeRandom = 0;
}
#endif
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_GACH_PART == GACH_PART_MAIN
#if defined(SHENMUE_EVENT_OVERLAY)
void __attribute__((section(".text.entry"))) QueueGach(const GachEnqueueParams *request) {
    HLibTask *task;
    GachTaskWork *work;
    Vector3 position;
    Vector3i rotation;
    task = FTBL.HLib_EnqueueTaskWithParameter(GachMainCallback, 5, 11, 88, SHEN_NAME4('E', 'V', 'N', 'T'));
    work = FTBL.HLib_GetTaskParameter(task);
    work->task = task;
    work->machine = request->machine;
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    work->state = 0;
#else
    work->state = 1;
#endif
    work->set = request->set;
    work->debugView = 0;
    work->previousItem = 0;
    FTBL.DebugLogToFileRemoved("Category = %d\n", work->set);
    FTBL.SetPlayerControlEnabled(0);
    FTBL.CreateEventCharacter(3, 0, SHEN_NAME4('G', 'D', 'U', 'M'));
    FTBL.CreateEventCharacter(3, 0, SHEN_NAME4('G', 'D', 'M', '1'));
    FTBL.CreateEventCharacter(3, 0, SHEN_NAME4('G', 'D', 'M', '2'));
    FTBL.CreateEventCharacter(3, 0, SHEN_NAME4('G', 'D', 'M', '3'));
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('G', 'D', 'M', '2'));
    FTBL.EV_EnsureCharacterDraw(SHEN_NAME4('G', 'D', 'M', '2'));
    FTBL.SetScenarioCharacterTransparency(SHEN_NAME4('G', 'D', 'M', '2'), 1.0f);
#endif
    FTBL.GetCharaPosition(work->machine, 0xffffffff, &position, 0x40000000);
    FTBL.GetScenarioCharacterEulerAngles(work->machine, &rotation, 0);
    FTBL.EV_AT_SetAngY_0(SHEN_NAME4('G', 'D', 'U', 'M'), 0x38000000, &rotation, 0);
    FTBL.EV_AT_SetPos(SHEN_NAME4('G', 'D', 'U', 'M'), 0x38000000, &position);
    FTBL.scenApplyPosOrRotToChildId(work->machine, 152, &originalPartPosition[0], &originalPartRotation[0], 2);
    FTBL.scenApplyPosOrRotToChildId(work->machine, 153, &originalPartPosition[1], &originalPartRotation[1], 2);
    do {
        FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('R', 'Y', 'O', '_'), 2, 0);
        FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('R', 'Y', 'O', '_'), 3, 0);
    } while (0);
    do {
        FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('C', 'A', 'P', 'R'), 2, 0);
        FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('C', 'A', 'P', 'R'), 3, 0);
    } while (0);
    do {
        FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('C', 'A', 'P', 'B'), 2, 0);
        FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('C', 'A', 'P', 'B'), 3, 0);
    } while (0);
    do {
        FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('C', 'A', 'P', 'G'), 2, 0);
        FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('C', 'A', 'P', 'G'), 3, 0);
    } while (0);
    do {
        FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('C', 'A', 'P', 'Y'), 2, 0);
        FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('C', 'A', 'P', 'Y'), 3, 0);
    } while (0);
    do {
        FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('C', 'U', 'W', 'H'), 2, 0);
        FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('C', 'U', 'W', 'H'), 3, 0);
    } while (0);
    do {
        FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('C', 'U', 'C', 'L'), 2, 0);
        FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('C', 'U', 'C', 'L'), 3, 0);
    } while (0);
    do {
        FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('C', 'D', 'B', 'L'), 2, 0);
        FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('C', 'D', 'B', 'L'), 3, 0);
    } while (0);
    do {
        FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('C', 'D', 'R', 'D'), 2, 0);
        FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('C', 'D', 'R', 'D'), 3, 0);
    } while (0);
    do {
        FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('C', 'D', 'G', 'R'), 2, 0);
        FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('C', 'D', 'G', 'R'), 3, 0);
    } while (0);
    do {
        FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('C', 'D', 'Y', 'E'), 2, 0);
        FTBL.EV_SetCharaControllerFlags(SHEN_NAME4('C', 'D', 'Y', 'E'), 3, 0);
    } while (0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    EVT_AT_MenCtrl(8, 0, 0, 0, 0, 255, 0, 0, 0, 0);
#endif
    FTBL.EV_SetNewSceneIndex();
    FTBL.EV_pakUtils(PAK_TASK, PAK_SET_CURRENT_NAMED, "GACH", 0, 0);
    FTBL.EV_FreeAuthorPak(1, "0108");
    FTBL.EV_LoadCutsceneFromCurrentScene("01080000.smp");
    EventDebugRegister(3, GachAbort, work, 2000000000);
}
#else
void QueueGach(std::uintptr_t parameters) {
    const GachEnqueueParams *const request = reinterpret_cast<const GachEnqueueParams *>(parameters);
    HLib::Task *const task = HLib::EnqueueTaskWithParameter(GachMainCallback, 5, 0x0b, sizeof(GachTaskWork), GACH_TASK);
    GachTaskWork *const work = static_cast<GachTaskWork *>(HLib::GetTaskParameter(task));
    work->task = task;
    work->machine = request->machine;
    work->state = 1;
    work->set = request->set;
    work->debugView = 0;
    work->previousItem = 0;
    SetPlayerControlEnabled(0);
    for (shen_name name : {GACH_BASE, GACH_TARGET, GACH_HAND_BASE, GACH_CAMERA})
        CreateEventCharacter(CharacterCreationHighModel, nullptr, name);
    EV_EnableCharacterDisplay(GACH_HAND_BASE);
    EV_EnsureCharacterDraw(GACH_HAND_BASE);
    SetScenarioCharacterTransparency(GACH_HAND_BASE, 1);
    Vector3 position;
    Vector3i rotation;
    EV_GetCharaPosition(work->machine, CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::World);
    GetScenarioCharacterEulerAngles(work->machine, &rotation, EventTransformFlags::Local);
    EV_AT_SetAngY(GACH_BASE, EventTransformFlags::AllAxes, rotation);
    EV_AT_SetPos(GACH_BASE, EventTransformFlags::AllAxes, position);
    EV_scenApplyPosOrRotToPartOf(work->machine, 152, &originalPartPosition[0], &originalPartRotation[0], EventCharacterPartTransformMode::Get);
    EV_scenApplyPosOrRotToPartOf(work->machine, 153, &originalPartPosition[1], &originalPartRotation[1], EventCharacterPartTransformMode::Get);
    for (shen_name name : controllerNames) {
        EV_SetCharaControllerFlags(name, ApplyGravity, NpcCharacterControllerState::Disabled);
        EV_SetCharaControllerFlags(name, UpdateHeight | ApplyGravity, NpcCharacterControllerState::Disabled);
    }
    EV_SetNewSceneIndex();
    EV_pakUtils(PakCategory::Task, PakTaskOp::SetCurrentNamed, reinterpret_cast<std::uintptr_t>("GACH"), 0);
    EV_FreeAuthorPak(1, "0108");
    EV_LoadCutsceneFromCurrentScene("01080000.smp");
}
#endif
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_GACH_PART == GACH_PART_PRIZES
#if defined(SHENMUE_EVENT_OVERLAY)
void SelectGachPrize(GachTaskWork *work) {
    unsigned char count = 0;
    float random = FTBL.GetRandomNumberInRange(1.0f);
    prizeRandom = random;
    work->rarity = 3;
    prizeRarityCounts[5] += 1.0f;
    if (random < 0.02f) {
        work->rarity = 1;
        prizeRarityCounts[1] += 1.0f;
        if (random < 0.0020000001f) {
            work->rarity = 0;
            prizeRarityCounts[1] -= 1.0f;
            prizeRarityCounts[0] += 1.0f;
        }
    } else {
        prizeRandom -= 0.02f;
        if (prizeRandom < 0.77999997f) {
            work->rarity = 2;
            prizeRarityCounts[2] += 1.0f;
        } else {
            prizeRandom -= 0.77999997f;
            work->rarity = 3;
            prizeRarityCounts[3] += 1.0f;
            if (prizeRandom < 0.066f) {
                work->rarity = 4;
                prizeRarityCounts[3] -= 1.0f;
                prizeRarityCounts[4] += 1.0f;
            }
        }
    }
    count = 0;
    for (;;) {
        if (gachSets[work->set][work->rarity][count] == 0) {
            do {
                if (count == 0) {
                    if (work->rarity == 0)
                        work->rarity = 1;
                    else if (work->rarity == 4)
                        work->rarity = 3;
                    else
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
                        FTBL.EventAssertNullsub("./src/et_GACH.c", 0x3ff);
#else
                        FTBL.EventAssertNullsub("./src/et_GACH.c", 0x42a);
#endif
                }
            } while (0);
            break;
        }
        if (count == 255)
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            FTBL.EventAssertNullsub("./src/et_GACH.c", 0x403);
#else
            FTBL.EventAssertNullsub("./src/et_GACH.c", 0x42e);
#endif
        ++count;
    }
    work->selection = FTBL.shenGetRandomInt32(count);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.DebugLogToFileRemoved(">>> rank = %d\n", work->rarity);
#else
    work->selection = FTBL.shenGetRandomInt32(count);
#endif
    FTBL.DebugLogToFileRemoved(">>> num  = %d\n", count);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.DebugLogToFileRemoved(">>> wk->prize_num = %d\n", work->selection);
#else
    FTBL.DebugLogToFileRemoved(">>> gacha_val = %d\n", work->set);
    FTBL.DebugLogToFileRemoved(">>> prize_rank = %d\n", work->rarity);
    FTBL.DebugLogToFileRemoved(">>> prize_num = %d\n", work->selection);
#endif
    FTBL.DebugLogToFileRemoved(">>> file = %s\n", gachCatalog[gachSets[work->set][work->rarity][work->selection]].archive);
}
#else
// @verified - p
void SelectGachPrize(GachTaskWork *work) {
    const float random = GetRandomNumberInRange(1);
    work->rarity = 3;
    prizeRandom = random;
    prizeRarityCounts[5] += 1;
    if (random >= 0.02f) {
        const float reduced = random - 0.02f;
        prizeRandom = reduced;
        if (reduced >= 0.77999997f) {
            work->rarity = 3;
            prizeRandom = reduced - 0.77999997f;
            prizeRarityCounts[3] += 1;
            if (prizeRandom < 0.066f) {
                work->rarity = 4;
                prizeRarityCounts[3] -= 1;
                prizeRarityCounts[4] += 1;
            }
        } else {
            work->rarity = 2;
            prizeRarityCounts[2] += 1;
        }
    } else {
        work->rarity = 1;
        prizeRarityCounts[1] += 1;
        if (random < 0.0020000001f) {
            work->rarity = 0;
            prizeRarityCounts[1] -= 1;
            prizeRarityCounts[0] += 1;
        }
    }
    const std::uint16_t *const choices = gachSets[work->set].tiers[work->rarity];
    std::uint8_t count = 0;
    if (choices[0]) {
        do {
            if (count == 255) {
                work->selection = static_cast<std::uint16_t>(shenGetRandomInt32(0));
                work->selection = static_cast<std::uint16_t>(shenGetRandomInt32(0));
                return;
            }
            ++count;
        } while (choices[count]);
    }
    if (!count) {
        if (!work->rarity)
            work->rarity = 1;
        else if (work->rarity == 4)
            work->rarity = 3;
    }
    work->selection = static_cast<std::uint16_t>(shenGetRandomInt32(count));
    work->selection = static_cast<std::uint16_t>(shenGetRandomInt32(count));
}
#endif
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_GACH_PART == GACH_PART_PRIZES
#if defined(SHENMUE_EVENT_OVERLAY)
void LoadGachPrizeHand(GachTaskWork *work) {
    if (!FTBL.EV_pakUtils(PAK_PACKAGE, PAK_IS_LOADED, gachCatalog[gachSets[work->set][work->rarity][work->selection]].archive, 0, 0)) {
        char directory[30] = "scene/0\0";
        char number[2] = "0";
        number[0] = (char)g_actNumber + '0';
        strcat(directory, number);
        strcat(directory, "/pack/gacha");
        FTBL.DebugLogToFileRemoved("Load Item %s\n", gachCatalog[gachSets[work->set][work->rarity][work->selection]].archive);
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_LOAD, directory, (int)gachCatalog[gachSets[work->set][work->rarity][work->selection]].archive, 0);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        InitGach();
        handRecord = handRecords[gachSets[work->set][work->rarity][work->selection]];
        memcpy(gachPrizeHandPose, handRecord.pose, sizeof(handRecord.pose));
#endif
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FINISH_LOADING, 0, 0, 0);
    } else {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.EventAssertNullsub("./src/et_GACH.c", 0x4d2);
#else
        FTBL.EventAssertNullsub("./src/et_GACH.c", 0x5e4);
#endif
    }
}
#else
// @verified - p
void LoadGachPrizeHand(GachTaskWork *work) {
    if (Package(5, Prize(work).archive))
        return;
    char directory[32]{};
    std::snprintf(directory, sizeof(directory), "scene/0%c/pack/gacha", static_cast<char>('0' + g_actNumber));
    Package(0, directory, Prize(work).archive);
    handRecord = {};
    handRecord.scale = 0.30000001f;
    handRecord = handRecords[gachSets[work->set].tiers[work->rarity][work->selection]];
    std::memcpy(gachPrizeHandPose, handRecord.pose, sizeof(handRecord.pose));
    Package(7);
}
#endif
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_GACH_PART == GACH_PART_MAIN
#if defined(SHENMUE_EVENT_OVERLAY)
void GachMainCallback(void *data) {
    GachTaskWork *work = data;
    Vector3 position;
    Vector3i rotation;
    short choices[4];
    unsigned int delay = 0;
    float reflector[4] = {1.0f, .3f, .3f, .3f};
    Vector3i purchaseWrist, viewWrist, returnWrist;
    float easeNoCash, easeDeclined;
    unsigned char capsule;
    switch (work->state) {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    case 0:
        delay = 8;
        work->state = 1;
        break;
#endif
    case 1: {
        void *loaded;
        const char *directory;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.EV_EventSetUpHelpIcon_0(6, 0);
#endif
        loaded = FTBL.EV_pakUtils(PAK_PACKAGE, PAK_IS_LOADED, MachineArchive(work), 0, 0);
        if (!loaded) {
            directory = FTBL.Filepath_Gen(FILEPATH_PACK_DIRECTORY);
            FTBL.EV_pakUtils(PAK_PACKAGE, PAK_LOAD, directory, (int)MachineArchive(work), 0);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            FTBL.DebugLogToFileRemoved("Load [gachahand0.bin] ...");
            handRecords = FTBL.LoadCurrentPakBinary("gachahand0.bin");
            FTBL.DebugLogToFileRemoved("Success\n");
            InitGach();
#endif
        }
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FINISH_LOADING, 0, 0, 0);
        FTBL.EV_DisableCharacterDisplay(work->machine);
        FTBL.GetCharaPosition(work->machine, -1, &position, 0x40000000);
        FTBL.GetScenarioCharacterEulerAngles(work->machine, &rotation, 0x40000000);
        FTBL.EV_AT_SetPos(SHEN_NAME4('G', 'A', 'C', 'H'), 0x78000000, &position);
        FTBL.EV_AT_SetAngY_0(SHEN_NAME4('G', 'A', 'C', 'H'), 0x78000000, &rotation, 0);
        FTBL.EV_EnableCharacterDisplay(SHEN_NAME4('G', 'A', 'C', 'H'));
        work->character = SHEN_NAME4('G', 'A', 'C', 'H');
        machineCharacter = SHEN_NAME4('G', 'A', 'C', 'H');
        work->state = 2;
        break;
    }
    case 2:
        work->status = 0;
        FTBL.SetScenarioReflectorBoardValues(GACH_RYO, reflector);
        FTBL.SetRefBoardParamsForCharaById(GACH_RYO, 1);
        FTBL.SetRefBoardParamsForCharaById(GACH_RYO, 1);
        FTBL.SetLowQualityHands(FTBL.ctrlGetCharaByName(GACH_RYO));
        FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(GACH_RYO), 1, 0, 0);
        FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(GACH_RYO), 1, 1, 0);
        FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(GACH_RYO), 0, gachInitialHandPose, 50);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.SetupHandPoseScript(FTBL.ctrlGetCharaByName(GACH_RYO));
#endif
        FTBL.GetCharacterFaceCacheIndex(FTBL.ctrlGetCharaByName(GACH_RYO));
        EVT_AT_MenCtrl(30, 255, 0, 0, 0, 0, 0, 0, 0, 0);
        EventDebugCheck(3, 4);
        EVT_AT_SetPos(GACH_RYO, GACH_BASE, -.05f, 0, .71f, 0);
        EVT_AT_SetAngY(GACH_RYO, GACH_BASE, 0, 0);
        EVT_AT_SetMot(GACH_RYO, 0xf002, 0, 1, 0x40000000, 0);
        FTBL.HLib_EnqueueTaskWithoutParameter(GachFadeOutCallback, 4, 11, SHEN_NAME4('E', 'V', 'N', 'T'));
        FTBL.EVS_LoopCamera(3000, GACH_BASE, GACH_BASE);
        work->state = 4;
        delay = 20;
        break;
    case 3:
        break;
    case 4:
        FTBL.GetCharaPosition(GACH_BASE, -1, &position, 0x40000000);
        position.y += .8f;
        FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(GACH_RYO), &position, 1);
        Speak(work, 0);
        work->state = 5;
        delay = 50;
        break;
    case 5:
        if (!FTBL.shenGetMinutesUntilNextFrameMinute()) {
            Speak(work, 4);
            BeginExit(work);
            EVT_AT_SetPos(GACH_RYO, GACH_BASE, -.05f, 0, .71f, 0);
            EVT_AT_SetAngY(GACH_RYO, GACH_BASE, 0, 0);
            FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(GACH_RYO), 0x1884, 0);
            delay = 70;
        } else {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
            if (work->status)
                Speak(work, 1);
#endif
            choices[0] = -1;
            choices[3] = -1;
            choices[1] = GACH_BUY_CHOICE;
            choices[2] = GACH_EXIT_CHOICE;
            FTBL.SetupControlSpeakAndUI(choices, 200, 0, 2);
            work->state = 6;
            delay = 20;
        }
        break;
    case 6:
        if (!FTBL.GetShouldRenderIcons(2)) {
            if (FTBL.shenGetCtrlSpeakIconFlag() == GACH_BUY_CHOICE) {
                if (FTBL.GetPlayerStat(2) < 5) {
                    Speak(work, 2);
                    if (work->status) {
                        BeginExit(work);
                        FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(GACH_RYO), 0x1884, 0);
                        FTBL.EVS_LoopCamera(3060, GACH_BASE, GACH_BASE);
                        delay = 70;
                    } else {
                        BeginExit(work);
                        FTBL.HLib_EnqueueTaskWithoutParameter(GachFadeInCallback, 4, 11, SHEN_NAME4('E', 'V', 'N', 'T'));
                        FTBL.camCtrlSetFovTransitionTo(0);
                        FTBL.camCtrlSetState(0);
                        FTBL.camCtrlUtil(10, 0);
                        easeNoCash = .1f;
                        FTBL.camCtrlUtil(11, (int)&easeNoCash);
                        delay = 40;
                    }
                } else {
                    work->state = 7;
                    FTBL.EV_SetPlayerFlag(12, 551, 1);
                    if (work->secret == 9)
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
                        work->set = 7;
#else
                        work->set = 11;
#endif
                    SelectGachPrize(work);
                }
            } else {
                Speak(work, 4);
                if (work->status) {
                    BeginExit(work);
                    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(GACH_RYO), 0x1884, 0);
                    FTBL.EVS_LoopCamera(3060, GACH_BASE, GACH_BASE);
                    delay = 70;
                } else {
                    BeginExit(work);
                    FTBL.HLib_EnqueueTaskWithoutParameter(GachFadeInCallback, 4, 11, SHEN_NAME4('E', 'V', 'N', 'T'));
                    FTBL.camCtrlSetFovTransitionTo(0);
                    FTBL.camCtrlSetState(0);
                    FTBL.camCtrlUtil(10, 0);
                    easeDeclined = .1f;
                    FTBL.camCtrlUtil(11, (int)&easeDeclined);
                    delay = 40;
                }
            }
        }
        break;
    case 7:
    case 8:
        LoadGachPrizeHand(work);
        work->state = 9;
        break;
    case 9:
        FTBL.SetScenarioCharacterTransparency(GACH_RYO, 1);
        FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(GACH_RYO), 0);
        if (!work->status) {
            Speak(work, 3);
            FTBL.EVS_LoopCamera(3010, GACH_BASE, GACH_BASE);
            EVT_AT_SetPos(GACH_RYO, GACH_BASE, -.05f, 0, .71f, 0);
            EVT_AT_SetAngY(GACH_RYO, GACH_BASE, 0, 0);
            EVT_AT_SetMot(GACH_RYO, 0x1883, 0, 1, 0x80000000, 0);
            motionStartFrame = 0;
            work->status = 1;
        } else {
            FTBL.SetScenarioCharacterTransparency(GACH_RYO, 1);
            FTBL.EVS_LoopCamera(3020, GACH_BASE, GACH_BASE);
            EVT_AT_SetPos(GACH_RYO, GACH_BASE, -.136940002f, 0, .878310978f, 0);
            EVT_AT_SetAngY(GACH_RYO, GACH_BASE, 0, 0);
            EVT_AT_SetMot(GACH_RYO, 0x1883, 99, 1, 0x80000000, 0);
            motionStartFrame = 99;
        }
        EVT_AT_SetFaceLooks(GACH_RYO, 13, 10, 1, 0);
        EVT_AT_StartMoneyCount(-5, 10);
        FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(GACH_RYO), 0, 0);
        EVT_AT_SetSound(327, 115 - motionStartFrame);
        EVT_AT_SetSound(621, 134 - motionStartFrame);
        EVT_AT_SetSound(621, 157 - motionStartFrame);
        EVT_AT_SetSound(624, 174 - motionStartFrame);
        EVT_AT_SetSound(623, 189 - motionStartFrame);
        EVT_AT_SetSound(622, 228 - motionStartFrame);
        EVT_AT_SetSound(906, 267 - motionStartFrame);
        EVT_AT_SetSound(906, 319 - motionStartFrame);
        EVT_AT_SetCam(3030, GACH_BASE, GACH_BASE, 0, 0, 195 - motionStartFrame);
        position.x = .1f;
        position.y = .5f;
        position.z = .2f;
        capsuleColour = FTBL.GetRandomNumberInRange(4);
        work->capsule = capsuleColour;
        capsule = 0;
        do {
            FTBL.EV_AT_SetPos(gachCapsules[capsule], 0x38000000, &position);
            FTBL.EV_DisableCharacterDisplay(gachCapsules[capsule]);
            ++capsule;
        } while (capsule < 4);
        purchaseWrist.x = 0;
        purchaseWrist.y = 0xf4a0;
        purchaseWrist.z = 0;
        FTBL.imgmSetHandPos(FTBL.ctrlGetCharaByName(GACH_RYO), 0, 21, &purchaseWrist);
        FTBL.EV_DisableCharacterDisplay(gachColours[work->capsule]);
        FTBL.EV_DisableCharacterDisplay(gachCatalog[gachSets[work->set][work->rarity][work->selection]].object);
        FTBL.EV_DisableCharacterDisplay(GACH_SHELL);
        rotation.x = 16384;
        rotation.y = 12743;
        rotation.z = 0;
        position.x = .139f;
        position.y = .033f;
        position.z = -.031f;
        Queue_EVT_AT_Cling(GACH_COIN, GACH_RYO, 14, &position, &rotation, 0, 0);
        Queue_EVT_AT_CtrlHandUp_1(GACH_RYO, 0, gachCoinHandPose, 10, 112 - motionStartFrame);
        Queue_EVT_AT_Cling(GACH_COIN, 0, 0, 0, 0, 112 - motionStartFrame, 1);
        EVT_AT_CharaDisp(GACH_COIN, 112 - motionStartFrame, 1);
        FTBL.HLib_EnqueueTaskWithoutParameter(GachRightHandCallback, 4, 11, SHEN_NAME4('E', 'V', 'N', 'T'));
        FTBL.HLib_EnqueueTaskWithoutParameter(GachBothHandsCallback, 4, 11, SHEN_NAME4('E', 'V', 'N', 'T'));
        Queue_EVT_AT_CtrlHandUp_1(GACH_RYO, 0, gachCoinHandPose, 6, 138 - motionStartFrame);
        Queue_EVT_AT_CtrlHandUp_1(GACH_RYO, 0, gachTurnHandPose, 6, 148 - motionStartFrame);
        Queue_EVT_AT_CtrlHandUp_1(GACH_RYO, 0, gachOpenShellPose, 20, 164 - motionStartFrame);
        FTBL.HLib_EnqueueTaskWithoutParameter(GachFirstTurnCallback, 4, 11, SHEN_NAME4('E', 'V', 'N', 'T'));
        FTBL.HLib_EnqueueTaskWithoutParameter(GachSecondTurnCallback, 4, 11, SHEN_NAME4('E', 'V', 'N', 'T'));
        FTBL.HLib_EnqueueTaskWithoutParameter(GachCapsuleFallCallback, 4, 11, SHEN_NAME4('E', 'V', 'N', 'T'));
        FTBL.HLib_EnqueueTaskWithoutParameter(GachShellFallCallback, 4, 11, SHEN_NAME4('E', 'V', 'N', 'T'));
        FTBL.HLib_EnqueueTaskWithoutParameter(GachColourFallCallback, 4, 11, SHEN_NAME4('E', 'V', 'N', 'T'));
        rotation.x = 16384;
        rotation.y = 0;
        rotation.z = 0;
        position.x = .094f;
        position.y = .008f;
        position.z = -.056f;
        Queue_EVT_AT_Cling(GACH_SHELL, GACH_RYO, 14, &position, &rotation, 195 - motionStartFrame, 0);
        Queue_EVT_AT_Cling(gachColours[work->capsule], GACH_RYO, 14, &position, &rotation, 195 - motionStartFrame, 0);
        EVT_AT_CharaDisp(gachCapsules[capsuleColour], 195 - motionStartFrame, 1);
        EVT_AT_CharaDisp(GACH_SHELL, 195 - motionStartFrame, 0);
        EVT_AT_CharaDisp(gachColours[work->capsule], 195 - motionStartFrame, 0);
        rotation.x = 16384;
        position.x = .094f;
        position.y = .008f;
        position.z = -.056f;
        Queue_EVT_AT_Cling(GACH_SHELL, GACH_RYO, 14, &position, &rotation, 225 - motionStartFrame, 0);
        position.x = .089f;
        position.y = .042f;
        position.z = .026f;
        Queue_EVT_AT_Cling(gachColours[work->capsule], GACH_RYO, 21, &position, &rotation, 225 - motionStartFrame, 0);
        Queue_EVT_AT_Cling(GACH_SHELL, 0, 0, 0, 0, 257 - motionStartFrame, 1);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        position.x = .3f;
        position.y = .3f;
        position.z = .3f;
        if (work->displayCategory == 7 || work->set == 7) {
            position.x = .5f;
            position.y = .5f;
            position.z = .5f;
        }
#else
        Queue_EVT_AT_CtrlHandUp_1(GACH_RYO, 0, gachPrizeHandPose, 100, 257 - motionStartFrame);
        position.z = handRecord.scale;
        position.y = handRecord.scale;
        position.x = handRecord.scale;
#endif
        FTBL.mtwkSetMotionworkScale3(gachCatalog[gachSets[work->set][work->rarity][work->selection]].object, &position);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        rotation.x = 0;
        rotation.y = 32768;
        rotation.z = 49152;
        position.x = .117f;
        position.y = .017000001f;
        position.z = -.064999998f;
#else
        rotation.x = handRecord.rotation.x;
        rotation.y = handRecord.rotation.y + 32768;
        rotation.z = handRecord.rotation.z + 49152;
        position.x = handRecord.position.x + .117f;
        position.y = handRecord.position.y + .017000001f;
        position.z = handRecord.position.z + (-.064999998f);
#endif
        Queue_EVT_AT_Cling(
            gachCatalog[gachSets[work->set][work->rarity][work->selection]].object, GACH_RYO, 14, &position, &rotation, 277 - motionStartFrame, 0);
        EVT_AT_CharaDisp(gachCatalog[gachSets[work->set][work->rarity][work->selection]].object, 282 - motionStartFrame, 0);
        work->state = 10;
        delay = (unsigned short)(330 - motionStartFrame);
        break;
    case 10:
        Queue_EVT_AT_Cling(gachColours[work->capsule], 0, 0, 0, 0, 0, 1);
        Queue_EVT_AT_Cling(gachCatalog[gachSets[work->set][work->rarity][work->selection]].object, 0, 0, 0, 0, 0, 1);
        SpeakPrize(work);
        FTBL.EV_DisableCharacterDisplay(GACH_RYO);
        FTBL.SetLowQualityHands(FTBL.ctrlGetCharaByName(GACH_HAND));
        FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(GACH_HAND), 1, 0, 0);
        FTBL.EV_EnableCharacterDisplay(GACH_HAND);
        EVT_AT_SetPos(GACH_HAND, GACH_BASE, .09f, 1.06f, .85f, 0);
        EVT_AT_SetAng(GACH_HAND, GACH_BASE, 0, 0, 0, 0);
        FTBL.EV_EnsureCharacterDraw(GACH_HAND);
        FTBL.AT_SetLocalBaseChara(GACH_HAND_BASE, GACH_HAND);
        rotation.x = 65327;
        rotation.y = 14902;
        rotation.z = 3045;
        position.x = .1816f;
        position.y = -.1991f;
        position.z = -.35859999f;
        FTBL.EV_AT_SetPos(GACH_HAND_BASE, 0x38000000, &position);
        FTBL.EV_AT_SetAngY_0(GACH_HAND_BASE, 0x38000000, &rotation, 0);
        FTBL.AT_SetLocalBaseChara(gachCatalog[gachSets[work->set][work->rarity][work->selection]].object, GACH_HAND_BASE);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        rotation.x = 4551;
        rotation.y = 45511;
        rotation.z = 50972;
        position.x = .112f;
        position.y = .046f;
        position.z = .015f;
        if (work->displayCategory == 7 || work->set == 7) {
            rotation.x = 60074;
            rotation.y = 12743;
            rotation.z = 50972;
        }
#else
        FTBL.SetScenarioCharacterTransparency(gachCatalog[gachSets[work->set][work->rarity][work->selection]].object, 1);
        rotation.x = handRecord.rotation.x + 4551;
        rotation.y = handRecord.rotation.y + 45511;
        rotation.z = handRecord.rotation.z + 50972;
        position.x = handRecord.position.x + .112f;
        position.y = handRecord.position.y + .046f;
        position.z = handRecord.position.z + .015f;
#endif
        FTBL.EV_AT_SetPos(gachCatalog[gachSets[work->set][work->rarity][work->selection]].object, 0x38000000, &position);
        FTBL.EV_AT_SetAngY_0(gachCatalog[gachSets[work->set][work->rarity][work->selection]].object, 0x38000000, &rotation, 0);
        viewWrist.x = 12743;
        viewWrist.y = 0;
        viewWrist.z = 0;
        FTBL.imgmSetHandPos(FTBL.ctrlGetCharaByName(GACH_HAND), 0, 21, &viewWrist);
        FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(GACH_HAND), 0, gachPrizeHandPose, 0);
        FTBL.AT_SetLocalBaseChara(GACH_TARGET, gachCatalog[gachSets[work->set][work->rarity][work->selection]].object);
        rotation.x = 0;
        rotation.y = 0;
        rotation.z = 0;
        work->viewOffset.x = 0;
        work->viewOffset.y = 0;
        work->viewOffset.z = 0;
        FTBL.EV_AT_SetPos(GACH_TARGET, 0x38000000, &work->viewOffset);
        FTBL.EV_AT_SetAngY_0(GACH_TARGET, 0x38000000, &rotation, 0);
        FTBL.GetCharaPosition(GACH_TARGET, -1, &position, 0x40000000);
        FTBL.camCtrlSetTargetPosition(&position);
        FTBL.AT_SetLocalBaseChara(GACH_CAMERA, GACH_BASE);
        position.x = .1785f;
        position.y = 1.1422f;
        position.z = .55379999f;
        FTBL.EV_AT_SetPos(GACH_CAMERA, 0x38000000, &position);
        FTBL.GetCharaPosition(GACH_CAMERA, -1, &position, 0x40000000);
        FTBL.camCtrlSetNextPosition(&position);
        FTBL.camCtrlSetState(9);
        work->savedFov = FTBL.camCtrlGetPerspective();
        work->currentFov = 9102;
        work->viewFrames = 0;
        work->handTurn = 0;
        work->state = 11;
        work->secret = 0;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.AddInventoryItem(gachCatalog[gachSets[work->set][work->rarity][work->selection]].item, 1, 1);
#endif
        FTBL.HLib_SetCurrentTaskTo(GachItemViewCallback);
        break;
    case 11:
        returnWrist.x = 0;
        returnWrist.y = 0;
        returnWrist.z = 0;
        FTBL.imgmSetHandPos(FTBL.ctrlGetCharaByName(GACH_RYO), 0, 21, &returnWrist);
        FTBL.GetCharaPosition(GACH_BASE, -1, &position, 0x40000000);
        position.y += .7f;
        FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(GACH_RYO), &position, 1);
        FTBL.EVS_LoopCamera(3050, GACH_BASE, GACH_BASE);
        FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(GACH_RYO), 0x1885, 0);
        FTBL.EV_EnableCharacterDisplay(GACH_RYO);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        if (work->displayCategory == 7) {
            FTBL.DebugLogToFileRemoved("Free Item1 %s\n", gachCatalog[gachSets[work->set][work->rarity][work->selection]].archive);
            Queue_EVT_AT_Cling(gachCatalog[gachSets[work->set][work->rarity][work->selection]].object, 0, 0, 0, 0, 0, 1);
            FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, gachCatalog[gachSets[work->set][work->rarity][work->selection]].archive, 0, 0);
        } else {
            FTBL.DebugLogToFileRemoved("Free Item2 %s\n", gachCatalog[gachSets[work->set][work->rarity][work->selection]].archive);
            FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, gachCatalog[gachSets[work->set][work->rarity][work->selection]].archive, 0, 0);
            work->state = 5;
        }
#else
        FTBL.DebugLogToFileRemoved("Free Item2 %s\n", gachCatalog[gachSets[work->set][work->rarity][work->selection]].archive);
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, gachCatalog[gachSets[work->set][work->rarity][work->selection]].archive, 0, 0);
        work->state = 5;
#endif
        break;
    case 12:
        EVT_AT_SetFaceLooks(GACH_RYO, 0, 0, 1, 0);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.CheckWarmStartNpcRoute(SHEN_NAME4('C', 'K', 'T', '_'));
#endif
        FTBL.HLib_SetCurrentTaskTo(GachExitCallback);
        break;
    default:
        break;
    }
    if (delay)
        FTBL.HLib_SetupTaskDelay(delay);
}
#else
// @verified - p
void GachMainCallback(void *data) {
    using enum CameraState;
    GachTaskWork *const work = static_cast<GachTaskWork *>(data);
    Vector3 position;
    Vector3i rotation;
    switch (work->state) {
    case 1: {
        EV_EventSetUpHelpIcon_0(6, 0);
        const char *const archive = MachineArchive(work->machine);
        if (!Package(5, archive)) {
            Package(0, Filepath_Gen(FilepathGenMode::PackDirectory), archive);
            GachLocalDebugNullsub();
            handRecords = static_cast<const GachHandRecord *>(LoadCurrentPakBinary("gachahand0.bin"));
            GachLocalDebugNullsub();
            handRecord = {};
            handRecord.scale = 0.30000001f;
        }
        Package(7);
        EV_DisableCharacterDisplay(work->machine);
        EV_GetCharaPosition(work->machine, CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::World);
        GetScenarioCharacterEulerAngles(work->machine, &rotation, EventTransformFlags::World);
        EV_AT_SetPos(GACH_MACHINE, EventTransformFlags::World | EventTransformFlags::AllAxes, position);
        EV_AT_SetAngY(GACH_MACHINE, EventTransformFlags::World | EventTransformFlags::AllAxes, rotation);
        EV_EnableCharacterDisplay(GACH_MACHINE);
        work->character = GACH_MACHINE;
        work->state = 2;
        machineCharacter = GACH_MACHINE;
        break;
    }
    case 2: {
        work->status = 0;
        const Vector4 reflector{1, 0.30000001f, 0.30000001f, 0.30000001f};
        SetScenarioReflectorBoardValues(GACH_RYO, &reflector);
        EV_SetRefBoardParamsFor(GACH_RYO, 1);
        EV_SetRefBoardParamsFor(GACH_RYO, 1);
        SetLowQualityHands(ctrlGetCharaByName(GACH_RYO));
        SetHighModelXYZ(ctrlGetCharaByName(GACH_RYO), 1, 0, 0);
        SetHighModelXYZ(ctrlGetCharaByName(GACH_RYO), 1, 1, 0);
        Pose(GACH_RYO, gachInitialHandPose, 50);
        (void)FindMotionWork(ctrlGetCharaByName(GACH_RYO));
        const EventFilmControl film{0, 30, 255, 0, 0, 0, 0, 0, 0, 0, 0};
        EVT_AT_MenCtrl(film);
        Place(GACH_RYO, GACH_BASE, {-0.05f, 0, 0.71f});
        Turn(GACH_RYO, GACH_BASE, 0);
        EVT_AT_SetMot(GACH_RYO, 0xf002, 0, 1, 0x40000000, 0);
        Queue(GachFadeOutCallback);
        EVS_LoopCamera(3000, GACH_BASE, GACH_BASE);
        camCtrlDisableFilmBars();
        work->state = 4;
        HLib::SetupTaskDelay(20);
        break;
    }
    case 4:
        EV_GetCharaPosition(GACH_BASE, CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::World);
        position.y += 0.80000001f;
        mtwkUpdateWithPosition(scenFindMotionwork(GACH_RYO), &position, 1);
        Speak(work, 0);
        work->state = 5;
        HLib::SetupTaskDelay(50);
        break;
    case 5:
        if (shenGetMinutesUntilNextFrameMinute()) {
            std::int16_t choices[]{-1, -1, 40, 41};
            SetupControlSpeakAndUI(choices, 200, 0, 2);
            work->state = 6;
            HLib::SetupTaskDelay(20);
        } else {
            Speak(work, 4);
            BeginExit(work);
            Place(GACH_RYO, GACH_BASE, {-0.05f, 0, 0.71f});
            Turn(GACH_RYO, GACH_BASE, 0);
            mtwkRequestMotion(scenFindMotionwork(GACH_RYO), 0x1884, MotionRegion::LowerBody);
            HLib::SetupTaskDelay(70);
        }
        break;
    case 6:
        if (GetShouldRenderIcons(RenderIconSlot::ActionSelector))
            break;
        if (shenGetCtrlSpeakIconFlag() != 40 || static_cast<std::int32_t>(GetPlayerStat(PlayerStatsId::Cash)) < 5) {
            Speak(work, shenGetCtrlSpeakIconFlag() != 40 ? 4 : 2);
            BeginExit(work);
            if (work->status) {
                mtwkRequestMotion(scenFindMotionwork(GACH_RYO), 0x1884, MotionRegion::LowerBody);
                EVS_LoopCamera(3060, GACH_BASE, GACH_BASE);
                camCtrlDisableFilmBars();
                HLib::SetupTaskDelay(70);
            } else {
                Queue(GachFadeInCallback);
                camCtrlSetFovTransitionTo(false);
                camCtrlSetState(Init);
                camCtrlResetTransition(CameraInterpolationMode::RestorePrevious);
                camCtrlSetInterpEaseFactor(0.1f);
                HLib::SetupTaskDelay(40);
            }
        } else {
            work->state = 7;
            EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, 551, 1);
            if (work->secret == 9)
                work->set = 11;
            SelectGachPrize(work);
        }
        break;
    case 7:
    case 8:
        LoadGachPrizeHand(work);
        work->state = 9;
        break;
    case 9:
        QueueGachPurchase(work);
        break;
    case 10:
        BeginPrizeView(work);
        break;
    case 11: {
        const Vector3i wrist{};
        ApplyCharacterHandRotation(ctrlGetCharaByName(GACH_RYO), 0, 21, &wrist);
        EV_GetCharaPosition(GACH_BASE, CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::World);
        position.y += 0.69999999f;
        mtwkUpdateWithPosition(scenFindMotionwork(GACH_RYO), &position, 1);
        EVS_LoopCamera(3050, GACH_BASE, GACH_BASE);
        mtwkRequestMotion(scenFindMotionwork(GACH_RYO), 0x1885, MotionRegion::LowerBody);
        camCtrlDisableFilmBars();
        EV_EnableCharacterDisplay(GACH_RYO);
        Package(6, Prize(work).archive);
        work->state = 5;
        break;
    }
    case 12:
        SetHighModelAndFaceFlagsForChara(ctrlGetCharaByName(GACH_RYO), Normal, 0, 1);
        EV_CheckWarmStartNpcRoute(GACH_EXIT_ROUTE);
        HLib::SetCurrentTaskTo(GachExitCallback);
        break;
    default:
        break;
    }
}
#endif
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_GACH_PART == GACH_PART_VIEW
#if defined(SHENMUE_EVENT_OVERLAY)
void GachItemViewCallback(void *data) {
    GachTaskWork *work = data;
    Vector3i rotation;
    Vector3 position;
    Vector3 desired;
    Vector3i handRotation;
    int rightY, rightX, x, y;
    unsigned int held, pressed;
    int verticalFov, horizontalFov;
    x = FTBL.GetCurrentControlInput(5);
    y = FTBL.GetCurrentControlInput(6);
    rightY = FTBL.GetCurrentControlInput(4);
    rightX = FTBL.GetCurrentControlInput(3);
    held = FTBL.GetCurrentControlInput(0);
    pressed = FTBL.GetCurrentControlInput(7);
    FTBL.EV_EnsureCharacterDraw(SHEN_NAME4('T', 'E', '_', 'R'));
    ++work->viewFrames;
    if (held & 0x9000) {
        FTBL.GetScenarioCharacterEulerAngles(SHEN_NAME4('T', 'E', '_', 'R'), &rotation, 0);
        if (work->handTurn < 10) {
            ++work->handTurn;
            rotation.y -= 36;
            FTBL.EV_AT_SetAngY_0(SHEN_NAME4('T', 'E', '_', 'R'), 0x38000000, &rotation, 0);
            FTBL.imgmGetPosXYZ(FTBL.ctrlGetCharaByName(SHEN_NAME4('T', 'E', '_', 'R')), 0, &handRotation);
            handRotation.x += 728;
            FTBL.imgmSetHandPos(FTBL.ctrlGetCharaByName(SHEN_NAME4('T', 'E', '_', 'R')), 0, 21, &handRotation);
            FTBL.GetScenarioCharacterEulerAngles(SHEN_NAME4('G', 'D', 'M', '2'), &handRotation, 0);
            handRotation.x += 728;
            FTBL.EV_AT_SetAngY_0(SHEN_NAME4('G', 'D', 'M', '2'), 0x38000000, &handRotation, 0);
        }
    }
    if (held & 0x6000) {
        FTBL.GetScenarioCharacterEulerAngles(SHEN_NAME4('T', 'E', '_', 'R'), &rotation, 0);
        if (work->handTurn > -18) {
            --work->handTurn;
            rotation.y += 36;
            FTBL.EV_AT_SetAngY_0(SHEN_NAME4('T', 'E', '_', 'R'), 0x38000000, &rotation, 0);
            FTBL.imgmGetPosXYZ(FTBL.ctrlGetCharaByName(SHEN_NAME4('T', 'E', '_', 'R')), 0, &handRotation);
            handRotation.x -= 728;
            FTBL.imgmSetHandPos(FTBL.ctrlGetCharaByName(SHEN_NAME4('T', 'E', '_', 'R')), 0, 21, &handRotation);
            FTBL.GetScenarioCharacterEulerAngles(SHEN_NAME4('G', 'D', 'M', '2'), &handRotation, 0);
            handRotation.x -= 728;
            FTBL.EV_AT_SetAngY_0(SHEN_NAME4('G', 'D', 'M', '2'), 0x38000000, &handRotation, 0);
        }
    }
    desired.x = -((float)y - 128.0f) / 5000.0f + ((float)x - 128.0f) / 5000.0f;
    desired.y = -((float)y - 128.0f) / 5000.0f + -((float)x - 128.0f) / 5000.0f;
    work->viewOffset.x += (desired.x - work->viewOffset.x) * 0.125f;
    work->viewOffset.y += (desired.y - work->viewOffset.y) * 0.125f;
    work->viewOffset.z = 0;
    FTBL.EV_AT_SetPos(SHEN_NAME4('G', 'D', 'M', '1'), 0x38000000, &work->viewOffset);
    FTBL.GetCharaPosition(SHEN_NAME4('G', 'D', 'M', '1'), 0xffffffff, &position, 0x40000000);
    FTBL.camCtrlSetTargetPosition(&position);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (work->set == 7) {
        short *target = &work->targetFov;
        horizontalFov = (int)((((float)rightX * 40.0f) / 255.0f) * 8192.0f / 45.0f);
        verticalFov = (int)((((float)rightY * 20.0f) / 255.0f) * 8192.0f / 45.0f);
        *target = verticalFov - horizontalFov + 9102;
    } else {
#else
    {
#endif
        short *target = &work->targetFov;
        horizontalFov = (int)((((float)rightX * 30.0f) / 255.0f) * 8192.0f / 45.0f);
        verticalFov = (int)((((float)rightY * 20.0f) / 255.0f) * 8192.0f / 45.0f);
        *target = verticalFov - horizontalFov + 9102;
    }
    work->currentFov = (short)((float)work->currentFov + (float)(work->targetFov - work->currentFov) * 0.0625f);
    FTBL.camCtrlSetPerspective(work->currentFov);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.GetBattleDataConfig(0, SHEN_NAME4('B', 'T', 'E', 'V'));
    if (FTBL.GetBattleDataConfig(1, SHEN_NAME4('B', 'T', 'E', 'V')) && FTBL.GetBattleDataConfig(2, SHEN_NAME4('B', 'T', 'E', 'V'))) {
        FTBL.camCtrlSetPerspective(work->savedFov);
        FTBL.HLib_SetCurrentTaskTo(GachHandReturnCallback);
        work->returnFrames = 0;
#else
    if (work->debugView != 1 && work->viewFrames > 9) {
        FTBL.GetBattleDataConfig(0, SHEN_NAME4('B', 'T', 'E', 'V'));
        if (FTBL.GetBattleDataConfig(1, SHEN_NAME4('B', 'T', 'E', 'V')) && FTBL.GetBattleDataConfig(2, SHEN_NAME4('B', 'T', 'E', 'V'))) {
            FTBL.camCtrlSetPerspective(work->savedFov);
            FTBL.HLib_SetCurrentTaskTo(GachHandReturnCallback);
            work->returnFrames = 0;
        }
#endif
    }
    if (!FTBL.shenGetMinutesUntilNextFrameMinute()) {
        FTBL.DebugLogToFileRemoved("*** SLEEP ***\n");
        FTBL.camCtrlSetPerspective(work->savedFov);
        FTBL.HLib_SetCurrentTaskTo(GachHandReturnCallback);
        work->returnFrames = 0;
    }
    {
        register unsigned int limit __asm__("r2") = 10000;
        if (work->viewFrames < limit) {
        } else {
            FTBL.camCtrlSetPerspective(work->savedFov);
            FTBL.HLib_SetCurrentTaskTo(GachHandReturnCallback);
            work->returnFrames = 0;
            work->viewFrames = 0;
        }
    }
    UpdateGachHandSway(work);
    if (work->machine == SHEN_NAME4('G', 'A', '5', '1')) {
        if ((pressed & 0x2000) && work->secret == 0)
            work->secret = 1;
        if ((pressed & 0x1000) && work->secret == 2)
            work->secret = 3;
        if ((pressed & 0x8000) && work->secret == 4)
            work->secret = 5;
        if (((pressed >> 10) & 1) && work->secret == 6)
            work->secret = 7;
        if ((pressed & 0x4000) && work->secret == 8)
            work->secret = 9;
        if (pressed == 0) {
            if (work->secret == 1)
                work->secret = 2;
            if (work->secret == 3)
                work->secret = 4;
            if (work->secret == 5)
                work->secret = 6;
            if (work->secret == 7)
                work->secret = 8;
        } else {
            if (!(pressed & 0x1000) && work->secret == 2)
                work->secret = 0;
            if (!(pressed & 0x8000) && work->secret == 4)
                work->secret = 0;
            {
                register unsigned int mask __asm__("r1") = 0x400;
                if (!(pressed & mask) && work->secret == 6)
                    work->secret = 0;
            }
            if (!(pressed & 0x4000) && work->secret == 8)
                work->secret = 0;
        }
    }
}
#else
// @verified - p
void GachItemViewCallback(void *data) {
    GachTaskWork *const work = static_cast<GachTaskWork *>(data);
    const std::int32_t x = static_cast<std::uint16_t>(GetCurrentControlInput(INPUT_LEFT_X)),
                       y = static_cast<std::uint16_t>(GetCurrentControlInput(INPUT_LEFT_Y));
    const std::int32_t rightY = static_cast<std::uint16_t>(GetCurrentControlInput(INPUT_LEFT_TRIGGER)),
                       rightX = static_cast<std::uint16_t>(GetCurrentControlInput(INPUT_RIGHT_TRIGGER));
    const std::int16_t held = static_cast<std::int16_t>(GetCurrentControlInput(INPUT_HELD)),
                       pressed = static_cast<std::int16_t>(GetCurrentControlInput(INPUT_NEW_PRESSES));
    EV_EnsureCharacterDraw(GACH_HAND);
    ++work->viewFrames;
    Vector3i rotation;
    if (held & 0x9000) {
        GetScenarioCharacterEulerAngles(GACH_HAND, &rotation, EventTransformFlags::Local);
        if (work->handTurn < 10) {
            rotation.y -= 36;
            ++work->handTurn;
            EV_AT_SetAngY(GACH_HAND, EventTransformFlags::AllAxes, rotation);
            GetCharacterHandRotation(ctrlGetCharaByName(GACH_HAND), 0, &rotation);
            rotation.x += 728;
            ApplyCharacterHandRotation(ctrlGetCharaByName(GACH_HAND), 0, 21, &rotation);
            GetScenarioCharacterEulerAngles(GACH_HAND_BASE, &rotation, EventTransformFlags::Local);
            rotation.x += 728;
            EV_AT_SetAngY(GACH_HAND_BASE, EventTransformFlags::AllAxes, rotation);
        }
    }
    if (held & 0x6000) {
        GetScenarioCharacterEulerAngles(GACH_HAND, &rotation, EventTransformFlags::Local);
        if (work->handTurn > -18) {
            rotation.y += 36;
            --work->handTurn;
            EV_AT_SetAngY(GACH_HAND, EventTransformFlags::AllAxes, rotation);
            GetCharacterHandRotation(ctrlGetCharaByName(GACH_HAND), 0, &rotation);
            rotation.x -= 728;
            ApplyCharacterHandRotation(ctrlGetCharaByName(GACH_HAND), 0, 21, &rotation);
            GetScenarioCharacterEulerAngles(GACH_HAND_BASE, &rotation, EventTransformFlags::Local);
            rotation.x -= 728;
            EV_AT_SetAngY(GACH_HAND_BASE, EventTransformFlags::AllAxes, rotation);
        }
    }
    work->viewOffset.z = 0;
    const float stickX = x - 128.0f, stickY = (y - 128.0f) / 5000;
    work->viewOffset.x = ((stickX / 5000 - stickY - work->viewOffset.x) * 0.125f) + work->viewOffset.x;
    work->viewOffset.y = ((stickX / -5000 - stickY - work->viewOffset.y) * 0.125f) + work->viewOffset.y;
    EV_AT_SetPos(GACH_TARGET, EventTransformFlags::AllAxes, work->viewOffset);
    Vector3 position;
    EV_GetCharaPosition(GACH_TARGET, CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::World);
    camCtrlSetTargetPosition(position);
    const std::int32_t verticalFov = static_cast<std::int32_t>((((static_cast<float>(rightY) * 20.0f) / 255.0f) * 8192.0f) / 45.0f);
    const std::int32_t horizontalFov = static_cast<std::int32_t>((((static_cast<float>(rightX) * 30.0f) / 255.0f) * 8192.0f) / 45.0f);
    work->targetFov = static_cast<std::uint16_t>(verticalFov - horizontalFov + 9102);
    const std::int32_t currentFov = static_cast<std::int16_t>(work->currentFov);
    const std::int32_t delta = static_cast<std::int16_t>(work->targetFov) - currentFov;
    work->currentFov = static_cast<std::uint16_t>(currentFov - static_cast<std::int32_t>(static_cast<float>(delta) * -0.0625f));
    camCtrlSetPerspective(work->currentFov);
    if (work->debugView != 1 && work->viewFrames >= 10) {
        GetBattleDataConfig(0, GACH_VIEW_BUTTON);
        if (GetBattleDataConfig(1, GACH_VIEW_BUTTON) && GetBattleDataConfig(2, GACH_VIEW_BUTTON)) {
            camCtrlSetPerspective(work->savedFov);
            HLib::SetCurrentTaskTo(GachHandReturnCallback);
            work->returnFrames = 0;
        }
    }
    if (!shenGetMinutesUntilNextFrameMinute()) {
        camCtrlSetPerspective(work->savedFov);
        HLib::SetCurrentTaskTo(GachHandReturnCallback);
        work->returnFrames = 0;
    }
    if (work->viewFrames >= 10000) {
        camCtrlSetPerspective(work->savedFov);
        HLib::SetCurrentTaskTo(GachHandReturnCallback);
        work->viewFrames = 0;
        work->returnFrames = 0;
    }
    UpdateGachHandSway(work);
    if (work->machine.name == SHEN_NAME(GA51)) {
        if ((pressed & 0x2000) && work->secret == 0)
            work->secret = 1;
        if ((pressed & 0x1000) && work->secret == 2)
            work->secret = 3;
        if (pressed < 0 && work->secret == 4)
            work->secret = 5;
        if ((pressed & 0x400) && work->secret == 6)
            work->secret = 7;
        if ((pressed & 0x4000) && work->secret == 8)
            work->secret = 9;
        if (pressed) {
            if (!(pressed & 0x1000) && work->secret == 2)
                work->secret = 0;
            if (pressed >= 0 && work->secret == 4)
                work->secret = 0;
            if (!(pressed & 0x400) && work->secret == 6)
                work->secret = 0;
            if (!(pressed & 0x4000) && work->secret == 8)
                work->secret = 0;
        } else {
            if (work->secret == 1)
                work->secret = 2;
            if (work->secret == 3)
                work->secret = 4;
            if (work->secret == 5)
                work->secret = 6;
            if (work->secret == 7)
                work->secret = 8;
        }
    }
}
#endif
#endif

#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_GACH_PART == GACH_PART_RETURN
#if defined(SHENMUE_EVENT_OVERLAY)
void GachHandReturnCallback(void *data) {
    GachTaskWork *work = data;
    Vector3 position;
    Vector3i rotation;
    if (!work->returnFrames) {
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.CheckHelpIcon(0, 0, 0);
        FTBL.AddInventoryItem(gachCatalog[gachSets[work->set][work->rarity][work->selection]].item, 1, 1);
#else
        Speak(work, 1);
#endif
        FTBL.AT_SetLocalBaseChara(SHEN_NAME4('T', 'E', '_', 'R'), SHEN_NAME4('G', 'D', 'U', 'M'));
    }
    FTBL.GetCharaPosition(SHEN_NAME4('T', 'E', '_', 'R'), 0xffffffff, &position, 0);
    position.y -= 0.0020000001f;
    position.z += 0.012f;
    FTBL.EV_AT_SetPos(SHEN_NAME4('T', 'E', '_', 'R'), 0x38000000, &position);
    FTBL.imgmGetPosXYZ(FTBL.ctrlGetCharaByName(SHEN_NAME4('T', 'E', '_', 'R')), 0, &rotation);
    rotation.x -= 910;
    FTBL.imgmSetHandPos(FTBL.ctrlGetCharaByName(SHEN_NAME4('T', 'E', '_', 'R')), 0, 21, &rotation);
    FTBL.GetScenarioCharacterEulerAngles(SHEN_NAME4('G', 'D', 'M', '2'), &rotation, 0);
    rotation.x -= 910;
    FTBL.EV_AT_SetAngY_0(SHEN_NAME4('G', 'D', 'M', '2'), 0x38000000, &rotation, 0);
#if defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (work->returnFrames > 120) {
#else
    if (work->returnFrames > 30) {
#endif
        FTBL.SetScenarioCharacterAnimationFrame(FTBL.ctrlGetCharaByName(SHEN_NAME4('T', 'E', '_', 'R')), 0, 0);
        FTBL.AT_SetLocalBaseChara(SHEN_NAME4('T', 'E', '_', 'R'), 0xffffffff);
        FTBL.AT_SetLocalBaseChara(SHEN_NAME4('G', 'D', 'M', '1'), 0xffffffff);
        FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('T', 'E', '_', 'R'));
        position.x = 0.0f;
        position.y = -100.0f;
        position.z = 0.0f;
        FTBL.EV_AT_SetPos(gachCatalog[gachSets[work->set][work->rarity][work->selection]].object, 0x38000000, &position);
        FTBL.HLib_SetCurrentTaskTo(GachMainCallback);
    }
    ++work->returnFrames;
}
#else
// @verified - p
void GachHandReturnCallback(void *data) {
    GachTaskWork *const work = static_cast<GachTaskWork *>(data);
    if (!work->returnFrames) {
        Speak(work, 1);
        AT_SetLocalBaseChara(GACH_HAND, GACH_BASE);
    }
    Vector3 position;
    Vector3i rotation;
    EV_GetCharaPosition(GACH_HAND, CHARACTER_TRANSLATION_ROOT, &position, EventTransformFlags::Local);
    position.y -= 0.0020000001f;
    position.z += 0.012f;
    EV_AT_SetPos(GACH_HAND, EventTransformFlags::AllAxes, position);
    GetCharacterHandRotation(ctrlGetCharaByName(GACH_HAND), 0, &rotation);
    rotation.x -= 910;
    ApplyCharacterHandRotation(ctrlGetCharaByName(GACH_HAND), 0, 21, &rotation);
    GetScenarioCharacterEulerAngles(GACH_HAND_BASE, &rotation, EventTransformFlags::Local);
    rotation.x -= 910;
    EV_AT_SetAngY(GACH_HAND_BASE, EventTransformFlags::AllAxes, rotation);
    if (work->returnFrames > 30) {
        SetCharacterHandSecondaryPoseWork(ctrlGetCharaByName(GACH_HAND), 0, nullptr);
        AT_SetLocalBaseChara(GACH_HAND, EVENT_CHARACTER_INVALID);
        AT_SetLocalBaseChara(GACH_TARGET, EVENT_CHARACTER_INVALID);
        EV_DisableCharacterDisplay(GACH_HAND);
        EV_AT_SetPos(Prize(work).object, EventTransformFlags::AllAxes, {0, -100, 0});
        HLib::SetCurrentTaskTo(GachMainCallback);
    }
    ++work->returnFrames;
}
#endif
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_GACH_PART == GACH_PART_SUPPORT
void GachAbort(void *data) {
    GachTaskWork *work = data;
    FTBL.scenApplyPosOrRotToChildId(work->character, 152, &originalPartPosition[0], &originalPartRotation[0], 0);
    FTBL.scenApplyPosOrRotToChildId(work->character, 153, &originalPartPosition[1], &originalPartRotation[1], 0);
    if (FTBL.EV_pakUtils(PAK_PACKAGE, PAK_IS_LOADED, gachCatalog[gachSets[work->set][work->rarity][work->selection]].archive, 0, 0))
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, gachCatalog[gachSets[work->set][work->rarity][work->selection]].archive, 0, 0);
    GachExitCallback(work);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    FTBL.CheckWarmStartNpcRoute(SHEN_NAME4('C', 'K', 'T', '_'));
#endif
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_GACH_PART == GACH_PART_SUPPORT
#if defined(SHENMUE_EVENT_OVERLAY)
void GachExitCallback(void *data) {
    GachTaskWork *work = data;
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    if (FTBL.ForceLoadNpc(SHEN_NAME4('C', 'K', 'T', '_'))) {
#endif
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, MachineArchive(work), 0, 0);
        FTBL.EV_EnableCharacterDisplay(work->machine);
        FTBL.EV_FreeAuthorPak(0, "0108");
        FTBL.EV_EnableCharacterDisplay(GACH_RYO);
        FTBL.EV_SetPlayerFlag(12, 551, 0);
        FTBL.LoadCutsceneAndSoundProgramForArea();
        FTBL.hndlSetFlags(FTBL.ctrlGetCharaByName(GACH_RYO));
        FTBL.hndlSetFlags(FTBL.ctrlGetCharaByName(SHEN_NAME4('T', 'E', '_', 'R')));
        FTBL.ReleaseCharacterFaceCache(FTBL.ctrlGetCharaByName(GACH_RYO));
        EventDebugUnregister(3);
        FTBL.HLib_ResolveDeferredCallback(FTBL.HLib_GetCurrentParentTask());
        FTBL.SetScenarioCharacterKillMode(SHEN_NAME4('G', 'D', 'U', 'M'), 1);
        FTBL.SetScenarioCharacterKillMode(SHEN_NAME4('G', 'D', 'M', '1'), 1);
        FTBL.SetScenarioCharacterKillMode(SHEN_NAME4('G', 'D', 'M', '2'), 1);
        FTBL.SetScenarioCharacterKillMode(SHEN_NAME4('G', 'D', 'M', '3'), 1);
        do {
            FTBL.EV_SetCharaControllerFlags(GACH_RYO, 2, 1);
            FTBL.EV_SetCharaControllerFlags(GACH_RYO, 3, 1);
        } while (0);
        FTBL.camCtrlSetState(0);
        FTBL.SetPlayerControlEnabled(1);
        FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(GACH_RYO), 0, 0);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.EV_EventSetUpHelpIcon_0(0, 0);
#endif
        FTBL.EV_HLKillOtherHierarchyTask(work->task);
        FTBL.EV_NPC_NewLoadSw_0(1);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
        FTBL.npcLockUnlock(SHEN_NAME4('C', 'K', 'T', '_'));
#endif
        FTBL.EV_pakUtils(PAK_PACKAGE, PAK_FREE, "GACH", 0, 0);
#if !defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM)
    }
#endif
}
#else
void GachExitCallback(void *data) {
    using enum CameraState;
    GachTaskWork *const work = static_cast<GachTaskWork *>(data);
    if (!EV_ForceLoadNpc(GACH_EXIT_ROUTE))
        return;
    Package(6, MachineArchive(work->machine));
    EV_EnableCharacterDisplay(work->machine);
    EV_FreeAuthorPak(0, "0108");
    EV_EnableCharacterDisplay(GACH_RYO);
    EV_SetPlayerFlag(PlayerFlagWriteMode::Internal, 551, 0);
    sbtLoadProgram();
    hndlSetFlags(ctrlGetCharaByName(GACH_RYO));
    hndlSetFlags(ctrlGetCharaByName(GACH_HAND));
    (void)FindMotionWork(ctrlGetCharaByName(GACH_RYO));
    HLib::ResolveDeferredCallback(HLib::GetCurrentParentTask());
    for (shen_name name : {GACH_BASE, GACH_TARGET, GACH_HAND_BASE, GACH_CAMERA})
        SetScenarioCharacterKillMode(name, 1);
    EV_SetCharaControllerFlags(GACH_RYO, ApplyGravity, NpcCharacterControllerState::Enabled);
    EV_SetCharaControllerFlags(GACH_RYO, UpdateHeight | ApplyGravity, NpcCharacterControllerState::Enabled);
    camCtrlSetState(Init);
    SetPlayerControlEnabled(1);
    mtwkUpdateWithPosition(scenFindMotionwork(GACH_RYO), nullptr, 0);
    EV_EventSetUpHelpIcon_0(0, 0);
    EV_CleanupMapControlTask();
    HLib::EV_HLKillOtherHierarchyTask(work->task);
    EV_NPC_NewLoadSw(1);
    EV_npcLockUnlock(GACH_EXIT_ROUTE);
    Package(6, "GACH");
}
#endif
#endif
#if defined(SHENMUE_EVENT_OVERLAY) && defined(SHENMUE_TARGET_S2_DC_JP_GAMEJAM) && SHENMUE_GACH_PART == GACH_PART_SUPPORT
void GachQueueMessage(const char *text) {
    HLibTask *task = FTBL.HLib_EnqueueTaskWithoutParameter(GachMessageWaitCallback, 4, 11, TASK_EVNT);
    FTBL.dbgPrintEventMessage(text);
    FTBL.HLib_SetupTimedTask(task, 40);
}
void GachMessageWaitCallback(void *data) {
    FTBL.ctrlStopSubtitles();
    FTBL.HLib_DestroyCurrentTask();
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)

    const ScriptAreaDefinition gachScriptDefinition{.areaId = GACH_MACHINE, .field04 = 0, .init = InitGach, .main = QueueGach };
} // namespace shenmue::s2

#endif
