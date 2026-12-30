EasyOptionLabel easyOptionLabels[18] = {
    {"声と字幕", 2},
    {"サウンド", 2},
    {"アナログ", 2},
    {"走りボタン", 4},
    {"変更", 1},
    {"シェンムーモード", 4},
    {"シネマモード", 4},
    {"テキストモード", 4},
    {"ゲームモード", 4},
    {"モノラル", 2},
    {"ステレオ", 2},
    {"オン", 1},
    {"オフ", 1},
    {"　：走る　", 4},
    {"　：ズーム", 4},
    {"見回し", 4},
    {"移動", 4},
    {"方向キー", 2},
};

static const char textOnly[] =
    "字幕だけでゲームを進行します。";
const char easyOptionSkipText[] = EASY_OPTION_SKIP_TEXT;
static const char dialogAndText[] =
    "声と字幕でゲームを進行します。";
static const char dialogOnly[] =
    "声だけでゲームを進行します。";
const char *easyOptionDescriptions[4] = {dialogOnly, dialogAndText, easyOptionSkipText, textOnly};
const char *easyOptionDescriptionLines[6] = {
    "ステレオとモノラルの切りかえを",
    "おこないます。",
    "アナログ方向キーの機能を",
    "入れ替えます。",
    "走りボタンとズームボタンの",
    "機能を入れかえます。",
};
