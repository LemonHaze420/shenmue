#if !defined(__cplusplus) && !defined(SHENMUE_S1_UI_QUICK_CHOICE_DC_HPP)
#define SHENMUE_S1_UI_QUICK_CHOICE_DC_HPP
#include "shenmue_dc.h"
#include "s1/ui_inventory_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO

extern const float kQuickChoiceRowX[4];
extern const float kQuickChoiceRowY[4];
extern const float kQuickChoiceBackgroundDepths[4];
extern const float kQuickChoiceLabelDepths[4];
SHEN_INLINE SHEN_CONSTEXPR const char *kQuickChoiceTexts[42][2] = {{"だみい", "ダミイ"},
    {"藍帝", "ランテイ"}, {"趙孫明", "チョウソンメイ"},
    {"鏡", "カガミ"}, {"中国人", "チュウゴクジン"},
    {"母なる地", "ハハナルチ"},
    {"九つの龍", "ココノツノリュウ"},
    {"父なる天", "チチナルテン"}, {"我が友", "ワガトモ"},
    {"刺青の男", "イレズミノオトコ"},
    {"イレズミ", "イレズミ"}, {"作業員", "サギョウイン"},
    {"荷物", "ニモツ"}, {"フォーク", "フォークリフト"},
    {"自販機", "ジハンキ"}, {"ジュース", "ジュース"},
    {"コーヒー", "コーヒー"},
    {"喋らない", "シャベラナイ"},
    {"もしもし", "モシモシ"},
    {"電話番号", "デンワバンゴウ"},
    {"手紙の事", "テガミノコト"}, {"ニボシ", "ニボシ"},
    {"油揚げ", "アブラアゲ"}, {"ミミ", "ミミ"},
    {"トラ", "トラ"}, {"チビ", "チビ"}, {"タマ", "タマ"},
    {"第８倉庫", "ダイハチソウコ"}, {"地域", "チイキ"},
    {"住所", "ジュウショ"}, {"陳", "チン"},
    {"なでる", "ナデル"}, {"ながめる", "ナガメル"},
    {"呼ぶ", "ヨブ"}, {"やめる", "ヤメル"},
    {"サスケ", "サスケ"}, {"遊ぶ", "アソブ"},
    {"続ける", "ツヅケル"}, {"する", "スル"},
    {"しない", "シナイ"}, {"買う", "カウ"},
    {"買わない", "カワナイ"}};

extern ScreenSpaceParams g_quickChoiceBackgrounds[4];
extern ScreenSpaceParams g_quickChoiceLabels[4];
extern IconMenuPosition g_quickChoicePosition;

void UI_ICQuMainCallback(TaskData *data);
void UI_ICQuInitializeSprites();
void UI_ICQuBuildLabels();
void UI_ICQuLoadLabel(int8_t index);
void UI_ICQuFreeLabels();
void UI_ICQuUpdateLabelTransition();
void UI_ICQuReadInput();
void UI_ICQuDraw(void *);

#endif

#endif
