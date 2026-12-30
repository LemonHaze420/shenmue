#pragma once

#include "s2/hlib.hpp"

#if !(SHENMUE_IS_DC && SHENMUE_IS_S2)
#include <cstdint>
#include <array>
#include <string_view>
#endif

namespace shenmue { namespace s2 {

#if SHENMUE_IS_DC && SHENMUE_IS_S2
typedef std::int32_t AdviceControlMode;
enum {
    AdviceControlMode_None = 0,
    AdviceControlMode_IronThrustMaster = 1,
    AdviceControlMode_AcrobatMaster = 2,
    AdviceControlMode_IronHeadMaster = 3,
    AdviceControlMode_MongolianWrestling = 4,
    AdviceControlMode_PassiveRaidMaster = 5,
    AdviceControlMode_RodStunt = 6,
    AdviceControlMode_GregMore = 7,
    AdviceControlMode_OneEyedMan = 8,
    AdviceControlMode_Chunyan = 9,
    AdviceControlMode_Baihu = 10,
    AdviceControlMode_TheBeast = 11,
    AdviceControlMode_JianminInstruction = 12,
    AdviceControlMode_DelinInstruction = 13,
    AdviceControlMode_GuixiangInstruction = 14,
    AdviceControlMode_ZhoushanInstruction = 15,
    AdviceControlMode_HanhuiInstruction = 16,
    AdviceControlMode_XiuyingInstruction1 = 17,
    AdviceControlMode_XiuyingInstruction2 = 18,
    AdviceControlMode_KaiInstruction = 19,
    AdviceControlMode_PassiveRaidMaster2 = 20,
};
#else
enum class AdviceControlMode : std::int32_t {
    None = 0,
    IronThrustMaster = 1,
    AcrobatMaster = 2,
    IronHeadMaster = 3,
    MongolianWrestling = 4,
    PassiveRaidMaster = 5,
    RodStunt = 6,
    GregMore = 7,
    OneEyedMan = 8,
    Chunyan = 9,
    Baihu = 10,
    TheBeast = 11,
    JianminInstruction = 12,
    DelinInstruction = 13,
    GuixiangInstruction = 14,
    ZhoushanInstruction = 15,
    HanhuiInstruction = 16,
    XiuyingInstruction1 = 17,
    XiuyingInstruction2 = 18,
    KaiInstruction = 19,
    PassiveRaidMaster2 = 20,
};
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S2
#define TASK_FIGHT_ADVICE SHEN_NAME(FBAV)
#else
inline constexpr shen_name TASK_FIGHT_ADVICE = SHEN_NAME(FBAV);
#endif
#if SHENMUE_IS_DC && SHENMUE_IS_S2
#define TASK_ADVICE_CONTROL SHEN_NAME(ADVC)
#else
inline constexpr shen_name TASK_ADVICE_CONTROL = SHEN_NAME(ADVC);
#endif
#if SHENMUE_IS_DC && SHENMUE_IS_S2
struct AdviceButton {
    std::int16_t icon;
    std::int8_t column, line;
};
typedef char AdviceLayoutCheck1[(sizeof(AdviceButton) == 4) ? 1 : -1];
typedef char AdviceLayoutCheck2[(offsetof(AdviceButton, column) == 2) ? 1 : -1];
typedef char AdviceLayoutCheck3[(offsetof(AdviceButton, line) == 3) ? 1 : -1];
#if (defined(SHENMUE_TARGET_S2_DC_US) || (SHENMUE_S2_GCC295 && defined(SHENMUE_TARGET_S2_DC_EU)))
struct AdviceIcon {
    std::int8_t line, icon;
    float x;
};
typedef char AdviceIconLayoutCheck1[(sizeof(AdviceIcon) == 8) ? 1 : -1];
typedef char AdviceIconLayoutCheck2[(offsetof(AdviceIcon, x) == 4) ? 1 : -1];
static const std::uint16_t adviceButtonIcons[10] = {768, 774, 776, 777, 778, 779, 772, 773, 2049, 0};
static const std::uint32_t adviceButtonColours[11] = {0xff0f0f0fU, 0xff0f0f0fU, 0xff3f0000U, 0xff00003fU, 0xff3f3f00U,
    0xff003f00U, 0xbf000000U, 0xbf000000U, 0xff0f0f0fU, 0xff000000U, 0xff000000U};
#else
static const std::uint16_t adviceButtonIcons[10] = {768, 774, 772, 773, 776, 777, 778, 779, 2049, 0};
static const std::uint32_t adviceButtonColours[10] = {0xff0f0f0fU, 0xff0f0f0fU, 0xbf000000U, 0xbf000000U, 0xff3f0000U,
    0xff00003fU, 0xff3f3f00U, 0xff003f00U, 0xff0f0f0fU, 0xff0f0f0fU};
#endif
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM || SHENMUE_TARGET_S2_DC_JP_1001 || SHENMUE_TARGET_S2_DC_US
extern "C" const char *adviceMessages[];
#elif !(SHENMUE_S2_GCC295 && defined(SHENMUE_TARGET_S2_DC_EU))
static const char *const adviceMessages[19] = {
    "【鉄砂掌の達人】\t3^S戻る00バ"
    "トル中に、ＱＴＥが発生します"
    "。0相手の必殺技を、うまくかわ"
    "してください。0コマンドＱＴ"
    "Ｅ中は、相手は攻撃しません。"
    "0おちついて、入力してください"
    "。0",
    "【軽功の達人】\t3^S戻る00逃げ"
    "回る相手を、つかまえたら勝ち"
    "です。0相手に接近して、^Bでつ"
    "かまえます。0接近して、なる"
    "べく多く^Bを押してください。"
    "0",
    "【鉄頭功の達人】\t3^S戻る00相"
    "手の攻撃にあわせてタイミング"
    "良く、0^Yを押すとよけられます"
    "。0リングぎわで、よけを成功"
    "させるのがコツです。0",
    "【モンゴル相撲】\t3^S戻る00相"
    "手につかまれると負けです。0^"
    "Yでよけるか、攻撃をくわえ、0"
    "相手を近づけないことが、コツ"
    "です。0近づくと、モンゴル相撲"
    "で投げてきます。0",
    "【化勁の達人】\t3^S戻る00バト"
    "ル中に、コマンドＱＴＥが発生"
    "します。0成功すると、必殺技が"
    "くりだされます。0コマンドＱ"
    "ＴＥ中は、相手は攻撃しません"
    "。0おちついて、入力してくださ"
    "い。0",
    "【ロッド・スタント】\t3^S戻る"
    "00３セットマッチのフリーバト"
    "ル形式です。0相手はパンクラチ"
    "オンの達人です。0今までの経"
    "験を生かして、がんばってくだ"
    "さい。0全技巻物で技の確認がで"
    "きます。0",
    "【グレッグ・モア】\t3^S戻る00"
    "３セットマッチのフリーバトル"
    "形式です。0相手はレスリングの"
    "達人です。0今までの経験を生"
    "かして、がんばってください。"
    "0全技巻物で技の確認ができます"
    "。0",
    "【片目の男】\t3^S戻る00^Cと^Y"
    "で目的の方向によけることがで"
    "きます。0相手の死角に入って攻"
    "撃をさけ、0その隙に攻撃して"
    "ください。0",
    "【春燕】\t3^S戻る00バトル中に"
    "、コマンドＱＴＥが発生します"
    "。0成功すると、必殺技がくりだ"
    "されます。0コマンドＱＴＥ中"
    "は、相手は攻撃しません。0おち"
    "ついて、入力してください。0",
    "【白虎】\t3^S戻る00バトル中に"
    "ＱＴＥや0コマンドＱＴＥが発生"
    "します。0成功すると、必殺技"
    "がくりだされます。0コマンドＱ"
    "ＴＥ中は、相手は攻撃しません"
    "。0おちついて、入力してくだ"
    "さい。0",
    "【熊男】\t3^S戻る00^Yで全技巻"
    "物を確認できます。0威力の高い"
    "技をチェックしてみてください"
    "。0",
    "【建民の技伝授】\t3^S戻る00「"
    "腕」と「足」に力を入れます。"
    "0全ての行動を同時に行うのがコ"
    "ツです。00　　　　　　　　　"
    "　　　^Y防御0　^C移動　　　"
    "　腕^X　　^B投げ0　　　　　　"
    "　　　　　足^A0",
    "【徳林の技伝授】\t3^S戻る00後"
    "に２歩下がると同時にパンチを"
    "打だします。0２歩下がったと同"
    "時にパンチを打つのが0コツで"
    "す。00　^C移動　　　　パンチ"
    "^X0",
    "【桂香の技伝授】\t3^S戻る00相"
    "手に近づいて「避け」と「投げ"
    "」のボタンを0押すと、斜行で倒"
    "す事が出来ます。0相手のスキ"
    "をついて技をかけてみましょう"
    "。00　^L走る　　　　　　　　"
    "^Y避け0　　　　　　　　パンチ"
    "^X　　^B投げ0　^C移動　　　"
    "　　キック^A0",
    "【周善の技伝授】\t3^S戻る00掴"
    "む動作は，^Bボタンで行えます"
    "。0相手を掴んだ後に十字キーで"
    "色々な方向に0投げて見ましょ"
    "う。相手に接近して，0積極的に"
    "チャレンジしてください。00　"
    "^C移動　　　　^B投げ0",
    "【漢輝の技伝授】\t3^S戻る00前"
    "に進むと同時に「腕」と「足」"
    "に力を入れます。0全ての行動を"
    "同時に行うのがコツです。00　"
    "　　　　　　　　　　　^Y防御"
    "0　^C移動　　　　腕^X　　^B"
    "投げ0　　　　　　　　　　　足"
    "^A0",
    "【秀瑛の技伝授】\t3^S戻る00教"
    "えを頼りに、0技コマンドを入力"
    "してください。0覚えた技は、"
    "フリーバトルで使えます。00　"
    "　　　　　　　　　　　　　^Y"
    "防御0　^C移動　　　　パンチ^"
    "X　　^B投げ0　　　　　　　　"
    "　　　キック^A0",
    "【秀瑛の技伝授】\t3^S戻る00漢"
    "輝の攻撃を外門頂肘で受けまし"
    "ょう。0攻撃してくるタイミング"
    "を見極め、0素早くコマンドを"
    "入力しましょう。00　　　　　"
    "　　　　　　　　　^Y防御0　^"
    "C移動　　　　パンチ^X　　^B投"
    "げ0　　　　　　　　　　　キ"
    "ック^A0",
    "【凱の技伝授】\t3^S戻る00^Cで"
    "方向を合わせ攻撃してください"
    "。0時間内に攻撃を当てられれば"
    "成功です。0相手の気配を素早"
    "く読み取ってください。00　^C"
    "方向　　パンチ^X0",
};
#endif
void Queue_ADV_CtrlAdvice();
void AssignAdviceControlMode(AdviceControlMode mode);
void QueueFightAdviceControl(std::uint8_t mode);
void FormatAdviceHelpText(const char *text);
#else
inline constexpr std::array<const char*, 20> ADVICE_TEXT_TOKENS{
    "UIADVIM001", "UIADVIM002", "UIADVIM003", "UIHELPM097", "UIHELPM099", // @text UIADVIM001 EN: "&[Iron Thrust Style Master Battle]&&Evade the opponent's blow.&QTE will occur during battle.&The opponent will not attack Ryo&during the QTE.&Carefully enter commands.&" | JA: "&【鉄砂掌の達人】&&相手の必殺技を、うまくかわしてください。&バトル中に、ＱＴＥが発生します。&コマンドＱＴＥ中は、&相手は攻撃しません。&おちついて、入力してください。&" ; UIADVIM002 EN: "&&[Acrobat Style Master Battle]&&Ryo wins if he catches the opponent.&Close in on the opponent and press^H&to catch. Go near the opponent and& press ^H as much as possible.&" | JA: "&&【軽功の達人】&&逃げ回る相手をつかまえたら勝ちです。&相手に接近して、^Hでつかまえます。&接近して、なるべく多く^Hを押してください。" ; UIADVIM003 EN: "&&[Iron Head Style Master Battle]&&Watch the opponent's attack and&press^Yat the right moment to evade.& The trick is to evade attacks near&the edge of the ring.&" | JA: "&&【鉄頭功の達人】&&相手の攻撃にあわせてタイミング良く、&^Yを押すとよけられます。&リングぎわで、よけを成功させるのがコツです。&&" ; UIHELPM097 EN: "&&[Mongolian Wrestling]&&Ryo loses when he is caught by the opponent.& Press^Yto evade or attack the opponent to prevent Ryo from&getting caught. &&If Ryo gets too close, the opponent will make a Mongolian throw move.&" | JA: "&&【モンゴル相撲】&&相手につかまれると負けです。&^Yでよけるか、攻撃をくわえ、相手を近づけないことが、コツです。&&近づくと、モンゴル相撲で投げてきます。&" ; UIHELPM099 EN: "&&&[Passive Raid Style Master Battle]&&Command QTE will occur during battle. If successful,& a critical move will be executed. The opponent will not attack&during the Command QTE, so enter the commands carefully.&" | JA: "&&&【化勁の達人】&&バトル中に、コマンドＱＴＥが発生します。&成功すると、必殺技がくりだされます。&コマンドＱＴＥ中は、相手は攻撃しません。&おちついて、入力してください。"
    "UIADVIM004", "UIADVIM005", "UIADVIM006", "UIHELPM105", "UIHELPM108", // @text UIADVIM004 EN: "&[Rod Stunt]&&A Free Battle three-set match.&The opponent is a Pancratium Master. &&Make use of Ryo's past&battle experience to fight against this&opponent. Check Ryo's moves in the&\"Moves Scroll.\"&" | JA: "&【ロッド・スタント】&&３セットマッチのフリーバトル形式です。&相手はパンクラチオンの達人です。&今までの経験を生かして、がんばってください。&全技巻物で技の確認ができます。&" ; UIADVIM005 EN: "&[Greg More]&&A Free Battle three-set match.&The opponent is the strongest of all& wrestlers. &&Make use of Ryo's past&battle experience to fight.&Check Ryo's moves in the \"Moves Scroll.\"&" | JA: "&【グレッグ・モア】&&３セットマッチのフリーバトル形式です。&相手は最強のレスラーです。&&今までの経験を生かして、&がんばってください。&全技巻物で技の確認ができます。&&" ; UIADVIM006 EN: "&[One-eyed Man]&&Find the opponent's weak spot&and fight. If Ryo can evade the opponent,&there will be a chance for attack.&& Press ^C and ^Y simultaneously to evade&in the desired position.&" | JA: "&【片目の男】&&相手の弱点を見抜き戦ってください。&よけをうまく使うと、チャンスが生まれます。&&^Cと^Yを同時に押すと、目的の方向によけます。&" ; UIHELPM105 EN: "&[Chunyan]&&Command QTE will occur during battle. If successful,& a critical move will be executed. The opponent will not&attack during the Command QTE.&&Carefully enter the commands.&&Check Ryo's moves in the \"Moves Scroll\".&" | JA: "&【春燕】&&バトル中に、コマンドＱＴＥが発生します。&成功すると、必殺技がくりだされます。&コマンドＱＴＥ中は、相手は攻撃しません。&&おちついて、入力してください。&&全技巻物で技の確認ができます。&" ; UIHELPM108 EN: "&&[Baihu]&&QTE and Command QTE will occur during battle.&If successful, a critical move will be executed.&The opponent will not attack during the Command QTE.&&Carefully enter the commands.&" | JA: "&&【白虎】&&バトル中にＱＴＥや&コマンドＱＴＥが発生します。&成功すると、必殺技がくりだされます。&コマンドＱＴＥ中は、相手は攻撃しません。&おちついて、入力してください。&"
    "UIADVIM007", "UIADVIM008", "UIADVIM009", "UIADVIM010", "UIADVIM011", // @text UIADVIM007 EN: "&&[The Beast]&&Press ^Y to check the Martial Arts Moves&Scroll. Look for moves that&do large amounts of damage.&" | JA: "&&【熊男】&&^Yで全技巻物を確認できます。&威力の高い技をチェックしてみてください。&" ; UIADVIM008 EN: "&[Jianmin's Move Instruction]&&Exert force with the arms and legs.&The trick is to make all the moves&simultaneously.&&\\t^G Guard&\\t^C Move \\t^P Punch&\\t^H Throw\\t^KKick &" | JA: "&【建民の技伝授】&&「腕」と「足」に力を入れます。&全ての行動を同時に&行うのがコツです。\n&&\\t^G防御&\\t^Cコマンド\\t^Pパンチ&\\t^H投げ\\t^Kキック&" ; UIADVIM009 EN: "&[Delin's Move Instruction]&&The trick is to step back twice and&\"Punch\" simultaneously.&&\\t^G Guard\\t ^C Command &\\t^PPunch\\t^H Throw&\\t^K Kick &" | JA: "&【徳林の技伝授】&&２歩下がったと同時に&「パンチ」を打つのがコツです。\n&&\\t^G防御\\t ^Cコマンド&\\t^Pパンチ\\t^H投げ&\\t^Kキック&" ; UIADVIM010 EN: "&[Guixiang's Move Instruction]&&\"Guard\" and \"Throw\" simultaneously&to execute Hind Blow.& Watch for the right timing to execute&the move.&\\t^L^R Run\\t^GGuard&\\t^PPunch\\t^H Throw&\\t^C Move\\t^KKick &" | JA: "&【桂香の技伝授】&&相手に近づいて「防御」と「投げ」を押すと、&斜行でたおす事が出来ます。&相手のスキをついて技をかけてみましょう。&&\\t^L^R走る\\t^G防御&\n\\t^Pパンチ\\t^H投げ&\\t^C移動\\t^Kキック&" ; UIADVIM011 EN: "&[Zhoushan's Move Instruction]&&Press^Bto grab hold of the opponent.&After grasping, press^Cto throw the& opponent in the desired direction.&Approach the opponent aggressively.&&\\t^CMove or\\t^BGrab&\\t throwing direction&" | JA: "&【周善の技伝授】&&つかむ動作は^Bで行えます。&相手をつかんだ後に^Cで色々な方向に投げてみましょう。&相手に接近して、積極的にチャレンジしてください。&&\\t^C移動\\t^Bつかむ&\\t投げる方向&"
    "UIADVIM012", "UIADVIM013", "UIADVIM014", "UIADVIM015", "UIADVIM016"}; // @text UIADVIM012 EN: "&[Hanhui's Move Instruction]&&Exert force with the arms and legs while&moving forward. The trick is to make& all the moves simultaneously.&&\\t^G Guard&\\t^C Move \\t^P Punch&\\t^H Throw\\t^KKick &" | JA: "&【漢輝の技伝授】&&前に進むと同時に、&「腕」と「足」に力を入れます。&全ての行動を同時に行うのがコツです。&&\\t^G防御&\\t^Cコマンド\\t^Pパンチ&\\t^H投げ\\t^Kキック&\n" ; UIADVIM013 EN: "&[Xiuying's Move Instruction]&&Follow the instructions, and input the&commands for the move. Moves that& Ryo masters can be used during&Free Battles.&&\\t^G Guard&\\t^C Move \\t^P Punch&\\t^H Throw\\t^KKick &" | JA: "&【秀瑛の技伝授】&&教えを頼りに、&技コマンドを入力してください。&覚えた技は、&フリーバトルで使えます。&&\n\\t^G防御&\\t^C移動\\t^Pパンチ&\\t^H投げ\\t^Kキック&" ; UIADVIM014 EN: "[Xiuying's Move Instruction]&&Guard Hanhui's attack with the&Counter Elbow Assault. Watch for the& timing of Hanhui's attack and enter&the commands as quickly as possible.&&\\t^G Guard&\\t^C Move \\t^P Punch&\\t^H Throw\\t^KKick &" | JA: "【秀瑛の技伝授】&&漢輝の攻撃を外門頂肘で受けましょう。&攻撃してくるタイミングを見極め、&素早くコマンドを入力しましょう。\n&&&\\t^G防御&\\t^Cコマンド\\t^Pパンチ&\\t^H投げ\\t^Kキック&" ; UIADVIM015 EN: "&[Kai's Move Instruction]&&Press^Cto adjust the direction and&attack. If the strike hits the opponent&within the allotted time, Ryo is&successful. Try to sense the opponent's&moves swiftly.&&\\t^CDirection\\t^PPunch&" | JA: "&【凱の技伝授】&&^Cで方向を合わせ&攻撃して下さい。&時間内に攻撃を当てられれば成功です。&相手の気配を素早く読み取って下さい。\n&&\\t^C移動\\t^Pパンチ&" ; UIADVIM016 EN: "&&[Passive Raid Style Master Battle]&&Thoughtless strikes will not be effective&in attacking the opponent. Stay calm&and watch for an opportunity to attack.&" | JA: "&&【化勁の達人】&&むやみに攻撃しても、当たりません。&おちつき、隙を見て攻撃してください。&"

HLib::Task* QueueAdviceControl();
void AssignAdviceControlMode(AdviceControlMode mode) noexcept;
AdviceControlMode GetAdviceControlMode() noexcept;
void FormatAdviceHelpText(std::string_view text);
void QueueFightAdviceControl(std::uint8_t mode);
std::int64_t FightAdviceControlCallback();
void ReleaseAdviceControlOwners() noexcept;

#endif

} } // namespace shenmue::s2
