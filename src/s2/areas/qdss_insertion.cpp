#include "s2/areas/area_qdss.hpp"
#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/character.hpp"
#include "s2/event_characters.hpp"
#include "s2/event_queued.hpp"
#include "s2/event_runtime.hpp"
#include "s2/flag.hpp"
#include "s2/motion_work.hpp"
#include "s2/npc.hpp"
#include "s2/search.hpp"
#include "s2/sound_program.hpp"
namespace shenmue::s2::areas {
#endif

#if defined(SHENMUE_EVENT_OVERLAY) && SHENMUE_EVENT_QDSS_INSERTION == 1
void PrepareQdssInsertion(QdssWork *work) {
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY) || SHENMUE_EVENT_QDSS_INSERTION == 1
#if defined(SHENMUE_EVENT_OVERLAY)
void RunQdssInsertion(QdssWork *work)
#else
std::int32_t RunQdssInsertion(QdssWork &work)
#endif
{
#if defined(SHENMUE_EVENT_OVERLAY)
    Vector3 handPosition = {.213f, .038f, -.025f};
    Vector3i handRotation = {48605, 5825, 50244};
    int frames = 0, i;
    if (FTBL.EV_GetShenmueFlag(969))
        FTBL.EV_stepSetFlags(969, 0);
    FTBL.srchSetLookMode();
    FTBL.SetLowQualityHands(FTBL.ctrlGetCharaByName(QDSS_RYO));
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(QDSS_RYO), 1, 0, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(QDSS_RYO), 1, 1, 0);
    FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(QDSS_RYO), 0, keyGrip, 0);
    FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(QDSS_RYO), 1, keyGrip, 0);
    FTBL.imgmSetHandPos(FTBL.ctrlGetCharaByName(QDSS_RYO), 0, 21, &qdssHandRotation);
    FTBL.imgmSetHandPos(FTBL.ctrlGetCharaByName(QDSS_RYO), 1, 21, &qdssOtherHandRotation);
    FTBL.SetRefBoardParamsForCharaById(QDSS_RYO, 1);
    FTBL.SetRefBoardParamsForCharaById(QDSS_REN, 1);
    {
        int inserted;
        i = 0;
        inserted = i;
        for (; i < 4; i++)
            if (work->inserted & (1 << i))
                inserted = inserted + 1;
        {
            EventFunctionTable *api = &FTBL;
            FTBL.EV_EnableCharacterDisplay(QDSS_RYO);
            FTBL.EV_EnableCharacterDisplay(QDSS_REN);
            FTBL.EV_SetCharacterAlphaEnabled(QDSS_REN, 0);
            FTBL.EV_DisableCharacterDisplay(QDSS_HAND);
            FTBL.EV_EnableCharacterDisplay(work->keys[work->selected].character);
            EVT_AT_SetSound(0xa7b, frames);
            if (work->hole == work->selected) {
                EVT_AT_SetCam(1100, QDSS_BASE, QDSS_BASE, 0, 0, frames);
                EVT_AT_SetPos(QDSS_RYO, QDSS_BASE, .002f, 0, -.51f, frames);
                EVT_AT_SetAngY(QDSS_RYO, QDSS_BASE, 0, frames);
                EVT_AT_SetMot(QDSS_RYO, 10572, 0, 1, 0x40000000, frames);
                Queue_EVT_AT_Cling(work->keys[work->selected].character, QDSS_RYO, 14, &handPosition, &handRotation, frames, 0);
                EVT_AT_SetPos(QDSS_REN, QDSS_BASE, 6.89f, 0, -.38f, frames);
                EVT_AT_SetAngY(QDSS_REN, QDSS_BASE, 0, frames);
                EVT_AT_SetMot(QDSS_REN, 10563, 0, 1, 0x40000000, frames);
                frames = 70;
                EVT_AT_SetSound(0xa7d, frames);
                frames += 60;
                EVT_AT_SetCam(1110, QDSS_BASE, QDSS_BASE, 0, 0, frames);
                {
                    Vector3 position = work->keys[work->selected].position;
                    Vector3i *rotation = &work->keys[work->selected].rotation;
                    Queue_EVT_AT_Cling(work->keys[work->selected].character, 0, 0, 0, 0, frames - 1, 1);
                    position.z -= .14999999f;
                    EVT_AT_SetPos(work->keys[work->selected].character, QDSS_BASE, position.x, position.y, position.z, frames);
                    EVT_AT_SetAng(work->keys[work->selected].character, QDSS_BASE, 0, (float)rotation->y / 182.04445f, -45, frames);
                }
                api->AT_SetLocalBaseChara(work->keys[work->selected].character, 0xffffffff);
                SHENMUE_EVENT_BOUNDARY();
                if (!api->shenGetRandomInt32(2))
                    EVT_AT_SetVoice("0247A148", frames);
                else
                    EVT_AT_SetVoice("0247A149", frames);
                frames = 210;
                if (inserted) {
                    if (!FTBL.shenGetRandomInt32(2))
                        EVT_AT_SetVoice("0247A150", frames);
                    else
                        EVT_AT_SetVoice("0247A151", frames);
                    frames = 300;
                    EVT_AT_SetCam(1120, QDSS_BASE, QDSS_BASE, 0, 0, frames);
                    frames += 70;
                    EVT_AT_SetCam(1130, QDSS_BASE, QDSS_BASE, 0, 0, frames);
                    switch (inserted) {
                    case 1:
                        EVT_AT_SetVoice("0247A152", frames);
                        break;
                    case 2:
                        EVT_AT_SetVoice("0247A153", frames);
                        break;
                    case 3:
                        EVT_AT_SetVoice("0247A154", frames);
                        break;
                    }
                    frames = 470;
                } else {
                    EVT_AT_MenCtrl(30, 0, 0, 0, 0, 255, 0, 0, 0, frames);
                    frames += 30;
                }
                FTBL.HLib_SetupTaskDelay(frames);
                return;
            }
            {
                EVT_AT_SetCam(1100, QDSS_BASE, QDSS_BASE, 0, 0, frames);
                EVT_AT_SetPos(QDSS_RYO, QDSS_BASE, .002f, 0, -.51f, frames);
                EVT_AT_SetAngY(QDSS_RYO, QDSS_BASE, 0, frames);
                EVT_AT_SetMot(QDSS_RYO, 10573, 0, 1, 0x40000000, frames);
                Queue_EVT_AT_Cling(work->keys[work->selected].character, QDSS_RYO, 14, &handPosition, &handRotation, frames, 0);
                EVT_AT_SetPos(QDSS_REN, QDSS_BASE, 6.89f, 0, -.38f, frames);
                EVT_AT_SetAngY(QDSS_REN, QDSS_BASE, 0, frames);
                EVT_AT_SetMot(QDSS_REN, 10564, 0, 1, 0x40000000, frames);
                frames = 218;
                EVT_AT_SetSound(0xa7c, frames);
                frames += 22;
                switch (work->selected) {
                case 0:
                case 1:
                case 2:
                case 3:
                    if (FTBL.shenGetRandomInt32(2) == 0)
                        EVT_AT_SetVoice("0247A194", frames);
                    else
                        EVT_AT_SetVoice("0247A195", frames);
                    break;
                default:
                    if (FTBL.shenGetRandomInt32(2) == 0)
                        EVT_AT_SetVoice("0247A156", frames);
                    else
                        EVT_AT_SetVoice("0247A157", frames);
                }
                frames += 60;
                EVT_AT_SetCam(1140, QDSS_BASE, QDSS_BASE, 0, 0, frames);
                EVT_AT_SetCam(1150, QDSS_BASE, QDSS_BASE, 0, 0, frames + 120);
                switch (FTBL.shenGetRandomInt32(3)) {
                case 0:
                    EVT_AT_SetVoice("0247B053", frames);
                    EVT_AT_SetVoice("0247A158", frames + 120);
                    break;
                case 1:
                    EVT_AT_SetVoice("0247B054", frames);
                    EVT_AT_SetVoice("0247A159", frames + 120);
                    break;
                default:
                    EVT_AT_SetVoice("0247B055", frames);
                    EVT_AT_SetVoice("0247A160", frames + 120);
                    break;
                }
                frames = 560;
                Queue_EVT_AT_Cling(work->keys[work->selected].character, 0, 0, 0, 0, frames - 1, 1);
            }
            FTBL.HLib_SetupTaskDelay(frames);
        }
    }
#else
    if (EV_GetShenmueFlag(0x3c9))
        EV_stepSetFlags(0, 0x3c9);
    srchSetLookMode();
    PrepareQdssHands(Vector3i{8736, 4004, 0}, Vector3i{0, 0, 0});
    EV_SetRefBoardParamsFor(QDSS_RYO, 1);
    EV_SetRefBoardParamsFor(QDSS_REN, 1);
    std::int32_t inserted = 0;
    for (std::uint32_t bit = 1; bit <= 8; bit <<= 1)
        if (work.inserted & bit)
            ++inserted;
    EV_EnableCharacterDisplay(QDSS_RYO);
    EV_EnableCharacterDisplay(QDSS_REN);
    EV_SetCharacterAlphaEnabled(QDSS_REN, false);
    EV_DisableCharacterDisplay(QDSS_HAND);
    const QdssKey &key = work.keys[work.selected];
    EV_EnableCharacterDisplay(key.character);
    Loop3DSoundEffect(0xa7b, -.025f);
    const bool correct = work.hole == work.selected;
    EVT_AT_SetCam(1100, QDSS_BASE, QDSS_BASE, 0, 0, 0);
    EVT_AT_SetPos(QDSS_RYO, QDSS_BASE, Vector3{.0020000001f, 0, -.50999999f}, 0);
    EVT_AT_SetAngY(QDSS_RYO, QDSS_BASE, 0, 0);
    EVT_AT_SetMot(QDSS_RYO, correct ? 10572 : 10573, 0, 1, 0x40000000U, 0);
    const Vector3 handPosition{.213f, .037999999f, -.025f};
    const Vector3i handRotation{48605, 5825, 50244};
    QueueQdssCling(key.character, QDSS_RYO, 14, &handPosition, &handRotation, 0, 0);
    EVT_AT_SetPos(QDSS_REN, QDSS_BASE, Vector3{6.8899999f, 0, -.38f}, 0);
    EVT_AT_SetAngY(QDSS_REN, QDSS_BASE, 0, 0);
    EVT_AT_SetMot(QDSS_REN, correct ? 10563 : 10564, 0, 1, 0x40000000U, 0);
    if (correct) {
        EVT_AT_SetSound(0xa7d, 70);
        EVT_AT_SetCam(1110, QDSS_BASE, QDSS_BASE, 0, 0, 130);
        QueueQdssCling(key.character, shen_name{0}, 0, nullptr, nullptr, 1, 129);
        Vector3 position = key.position;
        position.z += -.14999999f;
        EVT_AT_SetPos(key.character, QDSS_BASE, position, 130);
        EVT_AT_SetAng_Enqueue(key.character, QDSS_BASE, 0, static_cast<float>(key.rotation.y) / 182.04445f, -45, 130);
        AT_SetLocalBaseChara(key.character, QDSS_INVALID);
        EVT_AT_SetVoice(shenGetRandomInt32(2) ? "0247A149" : "0247A148",
            130); // @text 0247A149 EN: "Good. It fits." | JA: "よし、入った。" ; 0247A148 EN: "Good." | JA: "よし…"
        if (!inserted) {
            QdssFade(30, true, 210);
            return 240;
        }
        EVT_AT_SetVoice(shenGetRandomInt32(2) ? "0247A151" : "0247A150",
            210); // @text 0247A151 EN: "This was the right one." | JA: "この棒で合っていたみたいだ。" ; 0247A150 EN: "Heard the key click." | JA: "カギがはずれたような音がしたな。"
        EVT_AT_SetCam(1120, QDSS_BASE, QDSS_BASE, 0, 0, 300);
        EVT_AT_SetCam(1130, QDSS_BASE, QDSS_BASE, 0, 0, 370);
        if (inserted == 1)
            EVT_AT_SetVoice("0247A152", 370); // @text EN: "Three more to go." | JA: "あと３本入れるんだな。"
        else if (inserted == 2)
            EVT_AT_SetVoice("0247A153", 370); // @text EN: "Two more." | JA: "あと２本か…"
        else if (inserted == 3)
            EVT_AT_SetVoice("0247A154", 370); // @text EN: "One more." | JA: "あと１本だ。"
        return 470;
    }
    EVT_AT_SetSound(0xa7c, 218);
    if (work.selected > 3)
        EVT_AT_SetVoice(shenGetRandomInt32(2) ? "0247A157" : "0247A156",
            240); // @text 0247A157 EN: "Wrong insert?" | JA: "この棒じゃないか。" ; 0247A156 EN: "Wrong hole?" | JA: "この棒は違うみたいだ。"
    else
        EVT_AT_SetVoice(shenGetRandomInt32(2) ? "0247A195" : "0247A194",
            240); // @text 0247A195 EN: "Wrong insert?" | JA: "この穴じゃないのか。" ; 0247A194 EN: "Wrong hole?" | JA: "入れる穴をまちがえたか。"
    EVT_AT_SetCam(1140, QDSS_BASE, QDSS_BASE, 0, 0, 300);
    EVT_AT_SetCam(1150, QDSS_BASE, QDSS_BASE, 0, 0, 420);
    const std::int32_t choice = shenGetRandomInt32(3);
    EVT_AT_SetVoice(choice == 0 ? "0247B053" :
            choice == 1         ? "0247B054" :
                                  "0247B055",
        300); // @text 0247B053 EN: "What are you doing, blockhead!?" | JA: "なにやってんだ。マヌケ！" ; 0247B054 EN: "Is it gonna take all day?" | JA: "…ったく。日が暮れちまうぜ。" ; 0247B055 EN: "Can't wait forever." | JA: "あーあ…つき合ってらんね。"
    EVT_AT_SetVoice(choice == 0 ? "0247A158" :
            choice == 1         ? "0247A159" :
                                  "0247A160",
        420); // @text 0247A158 EN: "Shut up." | JA: "うるさい。" ; 0247A159 EN: "Why don't you keep quiet." | JA: "少し黙ってろ。" ; 0247A160 EN: "Don't have to." | JA: "そうかよ。"
    QueueQdssCling(key.character, shen_name{0}, 0, nullptr, nullptr, 1, 559);
    return 560;
#endif
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
void QdssFinishInsertion(QdssWork &work) {
    const QdssKey &key = work.keys[work.selected];
    QueueQdssCling(key.character, shen_name{0}, 0, nullptr, nullptr, 1, 0);
    if (work.hole == work.selected && (work.inserted & 15U) != 15U) {
        Vector3 position = key.position;
        position.z += -.14999999f;
        EVT_AT_SetPos(key.character, QDSS_BASE, position, 0);
        const std::int32_t yaw = TruncateToInt32(((static_cast<float>(key.rotation.y) / 182.04445f) * 8192.0f) / 45.0f);
        const Vector3i rotation{0, yaw, 57344};
        const shen_name previous = EV_SCEN_FindChar_Wrapper(key.character);
        AT_SetLocalBaseChara(key.character, QDSS_BASE);
        EV_AT_SetAngY(key.character, EventTransformFlags::AllAxes, rotation);
        AT_SetLocalBaseChara(key.character, previous);
        AT_SetLocalBaseChara(key.character, QDSS_INVALID);
    }
}
} // namespace shenmue::s2::areas
#endif
