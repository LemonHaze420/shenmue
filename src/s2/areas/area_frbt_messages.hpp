#pragma once
#include "s2/event_queued.hpp"
namespace shenmue::s2::areas {
inline constexpr EventMessageRecord FRBT_EMPTY_MESSAGES[]{
    {.message = "", .frames = 0, .delay = 0}
};
inline constexpr EventMessageRecord FRBT_BEGIN_4[]{
    {.message = "おい…おまえ。", .frames = 60, .delay = 0},
    {.message = "●青俺のことか？", .frames = 60, .delay = 170},
    {.message = "ああ…見ねえ顔だな。＆おまえ何モンだ？", .frames = 60, .delay = 240},
    {.message = "●青俺はレンを探してる。", .frames = 90, .delay = 310},
    {.message = "なんだと…？＆レンさんに何の用だ！？", .frames = 60, .delay = 410},
    {.message = "レンを知ってるのか？＆教えてくれ。どこにいる？", .frames = 60, .delay = 480},
    {.message = "てめえ…レンさんを＆気安く呼ぶんじゃねえ", .frames = 60, .delay = 550},
    {.message = "", .frames = 0, .delay = 0}
};
inline constexpr EventMessageRecord FRBT_BEGIN_5[]{
    {.message = "●青おい…", .frames = 60, .delay = 0},
    {.message = "なんだ、おめぇ…", .frames = 60, .delay = 70},
    {.message = "●青クールＪはどこにいる？", .frames = 60, .delay = 140},
    {.message = "よそ者がいったい何の用だ！？", .frames = 60, .delay = 210},
    {.message = "●青お前には関係ない。＆クールＪの居場所を教えろ。", .frames = 90, .delay = 280},
    {.message = "てめえ…", .frames = 60, .delay = 380},
    {.message = "生意気な口たたくんじゃねえぞ！", .frames = 60, .delay = 450},
    {.message = "", .frames = 0, .delay = 0}
};
inline constexpr EventMessageRecord FRBT_WIN_0[]{
    {.message = "くっそぉ…", .frames = 60, .delay = 0},
    {.message = "うわっ…！す…すんません！", .frames = 90, .delay = 70},
    {.message = "●青レンはどこだ？", .frames = 60, .delay = 170},
    {.message = "し…知らないっス…", .frames = 60, .delay = 240},
    {.message = "ぐぐううっ！…ほ、本当っス！＆俺ら下っ端は知らないっス！", .frames = 90, .delay = 310},
    {.message = "くく…クールＪなら…たぶん。", .frames = 60, .delay = 480},
    {.message = "●青クールＪ？", .frames = 60, .delay = 550},
    {.message = "サングラスをしているでかい男だ", .frames = 90, .delay = 620},
    {.message = "はあっ…はあっ…", .frames = 60, .delay = 720},
    {.message = "", .frames = 0, .delay = 0}
};
inline constexpr EventMessageRecord FRBT_WIN_1[]{
    {.message = "くっそぉ…", .frames = 60, .delay = 0},
    {.message = "ぐわっ…！", .frames = 60, .delay = 70},
    {.message = "●青クールＪはどこにいる。", .frames = 60, .delay = 140},
    {.message = "た…たぶん、スクラップ置き場っス…", .frames = 60, .delay = 210},
    {.message = "●青どこにある！？", .frames = 60, .delay = 280},
    {.message = "ぐううっ！…", .frames = 60, .delay = 350},
    {.message = "ビバリーヒルズワーフの東の端っス…＆壊れたバスが捨ててあるっス…", .frames = 90, .delay = 420},
    {.message = "●青そこにいるんだな！？", .frames = 60, .delay = 520},
    {.message = "は…はいっ！", .frames = 60, .delay = 590},
    {.message = "●青案内しろ。", .frames = 60, .delay = 660},
    {.message = "", .frames = 0, .delay = 0}
};
inline constexpr EventMessageRecord FRBT_WIN_2[]{
    {.message = "ううっ…くっそ…", .frames = 60, .delay = 0},
    {.message = "ぐわっ…", .frames = 90, .delay = 70},
    {.message = "●青クールＪはどこにいる。", .frames = 60, .delay = 170},
    {.message = "た…たぶん、スクラップ置き場だ…", .frames = 60, .delay = 240},
    {.message = "●青どこにある！？", .frames = 60, .delay = 310},
    {.message = "ぐううっ！…", .frames = 60, .delay = 370},
    {.message = "ビバリーヒルズワーフの東の端だ…＆壊れたバスが捨ててある…", .frames = 90, .delay = 450},
    {.message = "●青そこにいるんだな！？", .frames = 60, .delay = 550},
    {.message = "あ…ああ…", .frames = 60, .delay = 620},
    {.message = "はあっ…はあっ…", .frames = 60, .delay = 690},
    {.message = "スクラップ置き場か…", .frames = 60, .delay = 760},
    {.message = "", .frames = 0, .delay = 0}
};
inline constexpr EventMessageRecord FRBT_WIN_4[]{
    {.message = "敵が逃げるＰＡ", .frames = 60, .delay = 0},
    {.message = "", .frames = 0, .delay = 0}
};
inline constexpr EventMessageRecord FRBT_WIN_5[]{
    {.message = "敵が逃げるＰＡ", .frames = 60, .delay = 0},
    {.message = "", .frames = 0, .delay = 0}
};
inline constexpr EventMessageRecord FRBT_WIN_6[]{
    {.message = "勝利ＳＡ", .frames = 60, .delay = 0},
    {.message = "レンは公園にいる", .frames = 60, .delay = 70},
    {.message = "", .frames = 0, .delay = 0}
};
inline constexpr EventMessageRecord FRBT_WIN_7[]{
    {.message = "勝利ＳＡ", .frames = 60, .delay = 0},
    {.message = "レンは公園にいる", .frames = 60, .delay = 70},
    {.message = "", .frames = 0, .delay = 0}
};
inline constexpr const EventMessageRecord *FRBT_BEGIN_MESSAGES[]{
    FRBT_EMPTY_MESSAGES, FRBT_EMPTY_MESSAGES, FRBT_EMPTY_MESSAGES, FRBT_EMPTY_MESSAGES, FRBT_BEGIN_4, FRBT_BEGIN_5, FRBT_EMPTY_MESSAGES, FRBT_EMPTY_MESSAGES};
inline constexpr const EventMessageRecord *FRBT_WIN_MESSAGES[]{FRBT_WIN_0, FRBT_WIN_1, FRBT_WIN_2, FRBT_WIN_2, FRBT_WIN_4, FRBT_WIN_5, FRBT_WIN_6, FRBT_WIN_7};
inline constexpr EventMessageRecord FRBT_MONEY_HINT_MESSAGES[]{
    {.message = "金を持ってるならクールＪにあいな", .frames = 60, .delay = 0},
    {.message = "", .frames = 0, .delay = 0}
};
} // namespace shenmue::s2::areas
