#if !defined(__cplusplus) && !defined(SHENMUE_S1_NOTEBOOK_TEXT_DC_HPP)
#define SHENMUE_S1_NOTEBOOK_TEXT_DC_HPP
#include "shenmue_dc.h"
#include "s1/notebook_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
struct NotebookLineRecord {
    int16_t page;
    int16_t flag;
    const char *text;
};

SHEN_INLINE constexpr char kNotebookBlankLine[] = "　　　　　　　　　";
SHEN_INLINE constexpr int32_t kNotebookTextRowOffsets[8] = {0x3800, 0x3000, 0x2800, 0x2000, 0x1800, 0x1000, 0x800, 0};
extern const NotebookLineRecord kNotebookFullLines[273];
extern const NotebookLineRecord kNotebookTrialLines[73];
extern const NotebookLineRecord kNotebookExtendedLines[89];

#endif

#if SHENMUE_IS_DC && SHENMUE_IS_S1

#if !defined(SHENMUE_NOTEBOOK_JP_DATA)
SHEN_INLINE constexpr int16_t kNotebookTextRowOffsets[8] = {0x3784, 0x2f84, 0x2784, 0x1f84, 0x1784, 0x0f84, 0x0784, 4};

#endif
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_JP) && !defined(SHENMUE_NOTEBOOK_JP_DATA)
extern const char *kNotebookJapaneseReplacements[160];
extern const char *kNotebookJapaneseText[1136];
#elif SHENMUE_DC_HOST || !SHENMUE_S1_DC_WESTERN
#if defined(SHENMUE_NOTEBOOK_JP_DATA)
const char *kNotebookJapaneseReplacements[160] = {
#else
SHEN_INLINE SHEN_CONSTEXPR const char *kNotebookJapaneseReplacements[160] = {
#endif
    "芭月", "伊藤", "原崎", "藍帝",
    "親父", "黒服の男", "福さん", "黒い車", "桜ヶ丘",
    "ドブ板", "チャーリー", "第８倉庫", "鳳凰鏡", "情報",
    "中国人", "トム", "中国", "バイク", "イレズミ", "公園",
    "電話", "チャイニーズ", "マフィア", "船員", "香港",
    "さん", "フクさん", "ている", "にいる", "世界旅行社",
    "アジア旅行社", "てみる", "バーヨコスカの",
    "ゲームセンター", "タトゥショップ", "道場",
    "岡山ハイツ", "旧倉庫街", "手紙", "麻衣ちゃん",
    "マイちゃん", "バイト", "マッドエンジェルス",
    "暗示あり", "旅行社", "倉庫", "明日", "間に合",
    "陳大人", "幸運", "蚩尤門", "ゴロー", "父なる天",
    "九つの龍", "母なる地", "我が友", "約束", "味壱",
    "ていた", "ハートビーツ", "三刀", "気持ち…",
    "３７−７４", "たずねる", "６１−５６４７",
    "（０４６８）", "天龍地友", "☆こううんのカギ",
    "アパート", "北極星", "合い言葉", "０００円", "龍札",
    "男２人", "マーク", "花屋アイダ", "チケット",
    "取り引き", "組織", "ハラサキ", "リュウサツ",
    "ランテイ", "チンタイジン", "スキンヘッド",
    "網浜町", "０４６８−", "場所", "タバコ",
    "ちゅうごく", "どうじょう", "とりひき", "そうこ",
    "みなと", "てがみ", "そしき", "くろいクルマ",
    "→しょくどうの", "じょうほう", "リュウ",
    "テンリュウチユウ", "しんぱい", "心配", "ネオン",
    "新しき友", "ジミー", "らしい", "みよう", "やくそく",
    "さくらがおか", "かがみ", "ひさか", "せんいん",
    "あった", "もとむるものあり", "わざわい",
    "あたらしきとも", "ちちなる", "テリー",
    "チョウソンメイ", "スカジャン", "読める", "桂林",
    "外国人", "よめる", "鳳凰", "として", "あり", "あんじ",
    "新横須賀港", "バー", "番号", "なければ",
    "くろいふくの男", "こうえん", "アルファ貿易",
    "すずめ", "（トニー＆スミス）", "１７",
    "りょこうしゃ", "こううん", "がいこく人",
    "じゅうような", "きもち…", "ひょうばん",
    "まにあう", "５００円", "わけにはいかない",
    "山本", "ドラゴンの", "べんとうやの", "イトウ",
    "ふなびん", "事務所", "でんわ", "ばんごう",
    "しれない", "した", "☆幸運の鍵", "陶器屋ロシヤ",
    nullptr};

#if defined(SHENMUE_NOTEBOOK_JP_DATA)
const char *kNotebookJapaneseText[1136] = {
    nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr,
    nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr,
#else
SHEN_INLINE SHEN_CONSTEXPR const char *kNotebookJapaneseText[1144] = {nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr,
    "＜電話番号＞", "警察　１１０", "火事　１１９",
    nullptr, "天気予報", "１７７", "電話番号案内", "１０４",
#endif
    "01＜"
    "30E0＞",
    "10武館（自宅）", "95", "0272２４", nullptr, "58との連絡", "95", "0274", nullptr,
    "11　直之", "95", "0272９２", nullptr, "12　望", "95",
    "02２２−５５０８", "龍の模様の",
    "02鏡が奪われた！", nullptr,
    "13（"
    "91）",
    "0114を殺G6男", "01服の背中には龍",
    "01見た事の無い拳法",
    "01腕に"
    "28",
    "孟村という地で、", "14は　趙孫明",
    "（"
    "C8）",
    "という人を殺G6？", nullptr, "あの日、", "0145で一体何が",
    "03C2んだ？",
    "稲"
    "35が、",
    "01毎日"
    "F5",
    "02下駄箱の上に", "03置いてくれる", nullptr, "45に行って",
    "0116に",
    "02聞い"
    "41か…",
    nullptr, nullptr, "14の仇は", "03俺がとる！！", nullptr,
    "あの日、"
    "15を",
    "03見た人を探す", nullptr, "45の鍵のかかった",
    "箱…鍵はどこに？", nullptr, "16を巻き込む", "01F6", nullptr,
    "住谷"
    "35が",
    "01何か知っ"
    "37？",
    nullptr,
    "お婆"
    "35が",
    "18の"
    "F735の",
    "02家を探し"
    "37",
    nullptr,
    "山岸"
    "35が"
    "17に",
    "ひかれそうになった", nullptr,
    "山岸"
    "35の家に",
    "04行っ"
    "41",
    nullptr, nullptr, "17は", "19に向かった", "→商店街の人なら",
    "01何か見"
    "68かも",
    "G7", "01花に囲まれし", "01少女が道を開く", nullptr,
    "12（"
    "85）",
    "01が、"
    "17に",
    "ドロをはねられた", nullptr, "ホットドッグ屋の",
    "0125が、"
    "17と",
    "03もめ"
    "68？",
    nullptr, "G7", "01陽気な音楽に",
    "01合わせ踊る人"
    "D6",
    nullptr, "25は",
    "0213を見"
    "68",
    "01→"
    "24から",
    "0323を集める", nullptr, "67の店主",
    "陶（トウ）おじ"
    "35",
    "01に聞い"
    "41",
    nullptr, "G7", "01調理場で働きし人", "01道を指し示す", nullptr,
    "67→ハットリ", "01スポーツの向かい", nullptr, nullptr, nullptr,
    "24を探すなら", "70（サントウ）を", "0273", nullptr, nullptr, nullptr,
    "70とは、", nullptr, "包丁…料理人", nullptr, "01→とりあえず",
    "03満福軒がある", nullptr, nullptr, "ハサミ…仕立て人", nullptr,
    "01→ワッペン屋の",
    "03糸井"
    "35",
    nullptr, "カミソリ…床屋", nullptr,
    "01→前田"
    "35",
    "永（エイ）"
    "35",
    "呉（ゴ）"
    "35",
    "04→元"
    "70　",
    "二人は夜、", "04D938", nullptr,
    "劉（"
    "A8）",
    "理髪店を"
    "73",
    nullptr, "劉老人に会いに行く",
    "→"
    "19の",
    "01E529で散歩", nullptr, "→そば屋の近く", nullptr, nullptr, "G7",
    "0129にてたたずむ", "01人導き手となる", nullptr, "13は",
    "26の闇の"
    "88か、",
    "31", "32の手の者？", nullptr, "34や上海に出入り",
    "する"
    "33なら、",
    "31", "32について",
    "23を持っ"
    "37？",
    nullptr,
    "→"
    "33を探す",
    "33なら夜、", "02D9に",
    "03集まっ"
    "37",
    nullptr, "G7", "01B2の灯りに",
    "05光明"
    "D6",
    nullptr,
    "↓"
    "33が来る"
    "D9",
    "01・ＭＪＱ",
    "01・"
    "69",
    nullptr, "G7", "01光明届かぬ路地に",
    "01求むる者"
    "D6",
    nullptr, "69なら", "33に会えそうだ！", nullptr,
    "→"
    "27屋の向かい",
    "→雀荘の側", "→スロットハウス横",
    "→スナックリンダの", "01そば", nullptr, "20という男",
    "・腕に"
    "28",
    "・黒の革ジャン", "・サングラス",
    "・ハーレーに",
    "04乗っ"
    "37",
    nullptr, nullptr,
    "→"
    "20は",
    "0127乗り"
    "B5",
    nullptr,
    "01…"
    "27屋を",
    "02あたってみれば",
    "02何か"
    "23が",
    "02つかめるか？", "20は",
    "02どこ"
    "38！？",
    nullptr, "G7", "01夜の通り、そこに",
    "01求むる者"
    "D6",
    nullptr, nullptr, nullptr, "28といえば…", "01永井興業？", "0120も",
    "01そこ"
    "38のか？",
    nullptr, "01→永井興業へ",
    "02行っ"
    "41か…",
    nullptr, "G7", "01進む先、", "03遊技場と見る", nullptr, "20は夜、",
    "0219に現れる", nullptr, "ミリタリーショップ",
    "03によくいる？", nullptr, "夜７時ごろ、", "C9屋で見た",
    nullptr,
    "鶴岡"
    "35に聞く",
    "（"
    "C9屋）",
    nullptr, "20が", "01タトゥを入れて", "02いるとG6ら…", nullptr,
    "→"
    "44を",
    "02あたって"
    "B6",
    nullptr, "44の", "0496は…", nullptr,
    "→"
    "42",
    "アケミ"
    "35が詳しい",
    nullptr,
    "→西条"
    "35に聞く",
    nullptr, nullptr, "G7",
    "01腕に刺青の"
    "83",
    nullptr, "G7",
    "0127横に"
    "83",
    nullptr, nullptr, "バイカーなら", "0144を",
    "03知っ"
    "37？",
    nullptr, "43に", "28をG6客？", nullptr,
    "01→確かめ"
    "41か",
    "G7",
    "01古びた"
    "78、",
    "04意外な"
    "96",
    nullptr, "G7", "01B2照らす２階",
    "01建ての"
    "78",
    "01龍の模様の扉", nullptr, "××ハイツに", "44が？", nullptr,
    "44は", "0146にある", nullptr, nullptr, "46は…", nullptr,
    "→満福軒のとなり",
    "→"
    "42前",
    nullptr, "20の", "01足跡をつかんだ！", nullptr, "44へ、",
    "0256また出直す", nullptr, "56３時、", "0143で", "0120と会う", nullptr, nullptr,
    "G7", "01桜の木と小さき池",
    "01そこに待ち人"
    "D6",
    nullptr, "12が、",
    "01俺のことを"
    "B1",
    "02してくれ"
    "37",
    "05みたいだ", nullptr,
    "稲"
    "35から、",
    "0126語で書かれた", "0148を受け取った", nullptr,
    "24の子、高文を", "（コウブン）助けた", nullptr,
    "今は、この"
    "48が",
    "01唯一の手がかり", nullptr, "ここから次に",
    "01つなげていく", "02しかないが…",
    "一体誰なら"
    "D0？",
    nullptr, "昨日の", "0112の言葉…",
    "0212の"
    "71",
    "…俺の…"
    "71？",
    nullptr,
    "劉"
    "35を",
    "01訪ね"
    "41のも",
    "01いいかもG5",
    "67へ行っ"
    "41",
    nullptr,
    "王（ワン）"
    "35なら",
    "D0かもG5", "01しかし出前中だ", "02一体どこに？",
    "01→"
    "19の裏通り",
    "01→自動販売機の所", "G7", "01困り人を助けよ、",
    "01されば道開かれん", nullptr,
    "王"
    "35には",
    "03読めなかった", nullptr, nullptr,
    "ほかに"
    "26語が",
    "D0人はいるか？", "01→とにかく探そう", nullptr, "G7",
    "01東に人"
    "D6",
    "01古き食器に囲まれ", "02静かにたたずむ", "G8の",
    "02秀玉"
    "35",
    "（シュウギョク）",
    "01なら"
    "D0B5",
    "01→ジーンズ屋の側", nullptr, "48の文字は",
    "02裏文字だった！", "48の内容は",
    "→鏡を狙う者"
    "D6",
    "01注意されたし", "01緊急の時は", "0158を頼れ",
    "01（"
    "92）",
    "0175", "0274", "48の裏には",
    "『"
    "62",
    "0163", "0164", "0265』", nullptr, "差出人は、朱元達",
    "（シュゲンタツ）",
    "48の"
    "E0に"
    "30",
    "02→"
    "97屋の前",
    nullptr, "仏間に",
    "01「"
    "76」と",
    "02書かれた掛け軸", nullptr, nullptr, "G7", "0176は輪廻す", nullptr, "G7",
    "01天は龍、地は友", "01友なる地龍なる天",
    "02…これすなわち", "05輪廻が証",
    "『"
    "62〜』は",
    "0280だった", nullptr, "21とは？",
    "01→"
    "21の",
    "0396を探す",
    "01→"
    "30E0から",
    "0396を調べる",
    "01１０４に"
    "30",
    nullptr, "G7", "01助けとなりし者、", "05慕いし者", nullptr,
    "局番６１、",
    "03それは"
    "94",
    "G7", "01バス停脇の小さき", "01店、新しき道への",
    "01きざはしとならん", nullptr, "21とは", "D8にある？",
    "01→バスで行ける", nullptr, "94行きの", "01バス停留所が",
    "97屋の先にある", nullptr, "G7", "01諦めずに探すこと", nullptr,
    "21はどこだ？",
    "→"
    "55の"
    "E0を見る",
    nullptr, "61という男に", "0121の", "0296を聞いた",
    "01→港に入って右へ", nullptr, "港に住む老人と",
    "01知り合いになった", nullptr,
    "正面からは"
    "55に",
    "02入れない…", "01他に入り口は", "03ないのか？", nullptr,
    "G7", "01木箱積まれし", "02裏通りを見よ", nullptr,
    "21は２つある", "01→もうひとつは", "0347の中", nullptr,
    "47か…", "01必ず見つけ出す！", nullptr, "C0（弁当屋）",
    "0135が港に詳しい", nullptr, "G7", "01北西に潮騒を聞け",
    "47の"
    "96は、",
    "港に入って北西方向", nullptr,
    "・入り口から道なり", "01に進んで左", nullptr,
    "夜の警備員が不足",
    "01し"
    "37B5",
    "昼間の警備は厳重！", "01→入るとG6ら",
    "03夜しかない！", nullptr, "C035が",
    "01妹の"
    "49を",
    "02B1し"
    "68",
    nullptr, "49は",
    "01どこ"
    "38んだ？",
    "01→新"
    "55街の奥",
    "02E7番"
    "55付近",
    nullptr, "49は", "01もう大丈夫だろう", nullptr,
    "一応、"
    "C035に",
    "03報告して", "安心させておくか…", nullptr, "油断G6…",
    "49は", "どうなっただろう？", nullptr, nullptr, "G7",
    "01潮の香りし", "01北西の地、",
    "02夜に"
    "59は",
    "05訪れん", nullptr, nullptr, "警備員の",
    "交代時間がねらい目", "01→夜８時", nullptr,
    "…夜を待って行動だ", nullptr, "55内に侵入する", nullptr,
    "旧"
    "21で",
    "0258と会った", nullptr,
    "13は"
    "60",
    "01（シユウモン）",
    "01という"
    "88の幹部",
    "恐ろしい", "01拳法の使い手", nullptr, nullptr,
    "奪われた鏡の他に",
    "「"
    "22」という",
    "02鏡がある"
    "B5",
    nullptr, nullptr, nullptr,
    "80は"
    "76",
    nullptr, "22は", "01家のどこかにある", "22が",
    "01唯一の手がかり",
    "何"
    "D5も",
    "02探さなくては！", "G7",
    "01身近に"
    "D6し者",
    "03求めて待てり", nullptr, "16が俺を",
    "01探し"
    "68B5",
    nullptr, nullptr, nullptr, "14が骨董屋に", "01何かあずけて",
    "03いた"
    "B5…",
    nullptr,
    "01…もしや"
    "22？",
    nullptr, nullptr, nullptr, "G7",
    "01北に"
    "D6し",
    "01閉ざされた扉、", "02老いし者",
    "01古きに囲まれて", "06待てり", nullptr, "骨董屋は",
    "弁当屋の向かい", nullptr, "14の形見は",
    "10家に代々伝わる", "01刀のつばだった", nullptr,
    "13に鏡は渡せない", "34島に伝わる伝説", nullptr,
    "02ー"
    "76ー",
    nullptr, "0162より",
    "生まれし"
    "63、",
    "母なる大地にて育ち", "やがて土地神となる",
    "神となった龍は",
    "01親"
    "D5、",
    "04友"
    "D5",
    "02人々に親しまれ", "04ながら、",
    "今も"
    "34島を",
    "02災厄から守り",
    "01続け"
    "37という",
    "G7", "01身に近き闇の中", "01求めし物は眠る", nullptr,
    "雪輪に", "02二つ星に", "05一つ剣",
    "01→"
    "10家の家紋",
    nullptr, "G7", "01広き間に点りし", "03ろうそくの炎",
    "02…刃そして鍔", nullptr, "掛け軸に",
    "02何か"
    "D6そうだ",
    "14の部屋に", "03何かがある？", nullptr, "45に隠し扉が…",
    "01通路の奥に", "02地下室を発見", nullptr,
    "ここに"
    "22が？",
    "G7", "01諦めなき者に",
    "03天佑神助"
    "D6",
    nullptr,
    "昔の"
    "14の写真を",
    "05見つけた", nullptr, "床に傷跡が…", "棚が動いた",
    "01…何かあるのか？", nullptr,
    "叩くと空洞"
    "B5",
    "04壁が"
    "C2",
    nullptr, "…何か壁を壊せる", "02ものはないか？",
    "16の気づいた点",
    "・床に傷跡が"
    "C2",
    "・壁の一部の",
    "02色が違っ"
    "37",
    nullptr, "22を手に入れた", "0258に", "会いに行かなくては",
    nullptr, "G7", "016263", "016465", "0276", "言葉、対に合わせん", nullptr, nullptr,
    "D4とは、古来より",
    "26で尊ばれ"
    "37",
    "伝説の神獣のこと", "04↓",
    "・"
    "79（上帝）を",
    "01守護し"
    "37",
    nullptr, nullptr, nullptr, "79を中心に", "01天を一周する",
    "02北斗七星も、",
    "26では"
    "79と",
    "01同じように愛され", "02尊ばれてきた…", nullptr,
    "0122は石鏡",
    "それも、"
    "D1付近で",
    "しかとれない貴重な",
    "石ででき"
    "37？",
    "01時の皇帝の勅命",
    "により、昔、"
    "D1",
    "の彫師が神獣を", "彫ったというが…",
    "〜陰陽の秘〜", "01あらゆる物は、",
    "01表と裏の二面で",
    "01でき"
    "37。",
    nullptr, "伝説の瑞鳥を写G6", "22にも、なにか",
    "別の意味が？", "龍が飛び立ち", "D4が",
    "01舞い降りる時、", "02何かが起こる", nullptr,
    "13はまだ、鏡が", "01２枚あることに",
    "02気づいていない", "93の", "02怪しげな男が、",
    "22を奪いに来た",
    "奴は"
    "60の手先？",
    nullptr, "60と", "52",
    "01→つながっ"
    "37",
    "52",
    "→"
    "58と",
    "01対立し"
    "3788",
    nullptr, "13は、", "01おそらく", "0234へ向かった", nullptr,
    "一刻も早く"
    "34へ",
    "02行か"
    "E1！",
    "だが、どうやって？",
    "ツテも"
    "E1",
    "01お金も足らない…", nullptr, "16に相談…",
    "03し"
    "41か？",
    "0219に", "安い旅行会社がある",
    "01↑"
    "16の答え",
    nullptr,
    "稲"
    "35をあまり"
    "B1",
    "させたくはないが…", "0134への道は、",
    "己の手で切り開く！", "とりあえず、",
    "19にあるという", "54をあたろう…", nullptr,
    "34に行くには", "01いくらかかるのか",
    "03調べ"
    "E1",
    nullptr, "恵ちゃんが、", "01いなくなった猫の",
    "02ことを"
    "B1",
    "04し"
    "68…",
    nullptr, "猫がみつかった。", "01…よかったな、",
    "04恵ちゃん", nullptr, nullptr, "39の", "03評判が", "04いいようだ", nullptr,
    nullptr, nullptr, "八百屋の近くの", "0140は", "02評判がよくない",
    nullptr, "34行きの", "0186は、", "01いくらで買える？", nullptr,
    "→"
    "39",
    "01１９８"
    "81",
    "→"
    "40",
    "01１５８"
    "81",
    nullptr, "34行きのパンフを", "01手に入れたが、",
    "03やはり高い…", nullptr, nullptr,
    "もう一度"
    "16に",
    "相談し"
    "41しか",
    "02ないのか…？", nullptr, nullptr, nullptr, nullptr, nullptr,
    "貯金し"
    "68お金を",
    "01渡してくれた",
    "16の"
    "71",
    "01無駄にはしない！", nullptr, nullptr, nullptr, nullptr,
    "誰か、もっと安く", "34に行ける方法を",
    "知らないだろうか？", nullptr, nullptr, nullptr,
    "85の"
    "12",
    "01にも聞いて"
    "B6",
    nullptr,
    "67の王"
    "35も",
    "01知っ"
    "37B5",
    nullptr, "D9横須賀の",
    "01西条"
    "35にも聞く",
    "古着屋・ウォーター", "F8辰巳",
    "（弁当屋の向かい）", "05が詳しい",
    "飛行機より", "01船の方が安い！", "01→もう一度",
    "54で聞い"
    "41",
    "G7", "0154に",
    "0259の兆し"
    "D6",
    nullptr, "G7", "0154に強き暗示", "01あれど、求めし者",
    "01既にこの地去れり", nullptr, nullptr, "01船便なら", "0140", nullptr, "40で",
    "0286を手配",
    "01→６９"
    "81",
    "４時間後、", "40に", "0186を", "02受け取りに行く", nullptr,
    "40の男と", "86の手配を", "0366", "40の", "01女店員に",
    "01金を持ち逃げ", "02されてしまった", nullptr, "0156", "0140",
    "01から連絡が来る", "12が花を",
    "01持って来てくれた", nullptr,
    "01B4から"
    "30",
    "→昼の１２時に", "0143に", "06行く", nullptr,
    "また"
    "93",
    "02の男が現れた！", "あいつは何者だ！？",
    "02どこへ消えた？", nullptr, "まさか…", "40の",
    "01B4もグル！？", "40に",
    "02行って"
    "B6…",
    nullptr, "B4にだまされた", nullptr, "93の男は", "52",
    "02の仲間だった", "52", "01→港の労働者を",
    "03仕切っ"
    "37",
    nullptr, "港で働けば、", "52", "01に近づけるはず…",
    "港をあたっ"
    "41か",
    nullptr, "G7", "01北東の地、", "01海に近きところ、",
    "0259をもたらす",
    "06者"
    "D6",
    nullptr, nullptr, nullptr,
    "港でアル"
    "51を",
    "01探すなら、監督に", "02聞くのが早い？", nullptr,
    "→１８番"
    "55で",
    "04みかけた", nullptr, "田嶋が、", "01最近元気のない",
    "0112のことを",
    "01B1し"
    "68…",
    nullptr, "俺もそれとなく", "気にかけておくか…", nullptr,
    "12が、"
    "1829",
    "01で待っ"
    "37…",
    nullptr,
    "涙を流す"
    "12に、",
    "01俺は…なにもして", "02やれなかった",
    "01…"
    "12、黙って",
    "帰ったりするなよ…",
    "61が"
    "51先を",
    "03探してくれる",
    "→"
    "56の１２時",
    "01第１"
    "55",
    "01青い扉の前に行く", nullptr, "61との",
    "0166の"
    "96に行く",
    "G7", "01求めし物の近く、", "01海に向いし建物、",
    "03釣り人たち…", nullptr, "２時までに", "E4G2",
    "01矢田"
    "35を尋ねる",
    "G2の"
    "96",
    "→「"
    "E4」",
    "01と書いてある建物", nullptr, "フォークリフトの",
    "アル"
    "51を始めた",
    "01→"
    "84が仕事を",
    "02教えてくれる", "51は、", "01朝９時出勤",
    "01昼休み２時間", "01夕方５時まで",
    "01箱１個につき", "02３００円", "01→ノルマ達成で",
    "03金額ＵＰ！", nullptr, nullptr, "51をしながら", "52",
    "01の"
    "23を",
    "02集め"
    "E1！",
    nullptr, nullptr, "52",
    "01…どんな"
    "88",
    "05なんだ？", nullptr,
    "01→"
    "D2の集まり",
    "01→裏に"
    "26の"
    "88",
    "01→海に沈められた", "02奴が何人もいる", "G7",
    "01悪しき天使たち、", "01B3、", "03もてあそぶ", nullptr,
    "84の様子が変だ",
    "→何か知っ"
    "37？",
    nullptr, nullptr, "58と", "52",
    "01→対立し"
    "37",
    nullptr, "52",
    "どこ"
    "38んだ！？",
    nullptr, "G7", "01闇に潜みし", "03悪の御使い、",
    "01危険をもたらす", "0553", nullptr, "最近、港の仕切りに",
    "01新しい動きが！？", "52",
    "→第"
    "E755裏に",
    "03集まっ"
    "37",
    nullptr, "G7", "01B3に", "02助力あおぐ時、", "03道は開かれる", nullptr,
    "84の弟は、",
    "01「重要な"
    "23」",
    "01をもらG6ために",
    "制裁を受けた"
    "B5",
    nullptr,
    "01その"
    "23とは？",
    nullptr,
    "重要な"
    "23とは、",
    "52",
    "の"
    "87相手が",
    "0360", "だということだった", "04↓",
    "01ヤツらを追えば、", "60につながる！", nullptr, "G7",
    "01闇夜に包まれし海", "01災いは満ちる",
    "01されど災いは、", "01やがて道標と成る", nullptr, nullptr,
    "夜になると集まって", "くるバイカーたちが",
    "いると聞いたが…", nullptr, "（食堂前あたり）", nullptr,
    "01やつらなのか！？", nullptr, "G7", "01恨み抱く者に",
    "01危険な"
    "53",
    nullptr,
    "13はまだ港"
    "38",
    nullptr, "87のことを", "01もっと調べるんだ", nullptr,
    "51仲間が、", "仕事中に不気味な",
    "視線を感じた"
    "B5",
    nullptr, "52", "なのか！？", nullptr, "俺も奴らに",
    "01見張られ"
    "37？",
    nullptr, "…ちょうどいい", "01探し出す手間が",
    "01省けるってものだ", nullptr, "来るなら来てみろ！",
    "84が掴んだ"
    "23",
    "82（"
    "90）",
    "01それは何か？", nullptr, "82とは、", "52",
    "01と"
    "26の"
    "88との",
    "03闇取引のこと",
    "次の"
    "82は",
    "一体いつ行われる？", nullptr, "G7",
    "01示されし道は２つ", "01されど時おかば、",
    "01いずれの道も", "01閉ざされん", "見なれない",
    "２人の"
    "D2？",
    "E6",
    "01…"
    "82と関係が？",
    nullptr, "01→食堂の辺りを", "02まだうろついて",
    "03いる"
    "B5",
    nullptr, "61と", "0149が",
    "02結婚する"
    "B5",
    nullptr, "C7という男を", "探し出す必要がある", nullptr, nullptr,
    nullptr, "12がさらわれた！", "01３時半までに",
    "02E7番"
    "55の",
    "奥へ行かなくては！", nullptr, nullptr, "急いで",
    "02港に行くには…", "→バス　×", "0157わない！", nullptr,
    "27なら"
    "57う",
    "02かもG5！", nullptr,
    "01→"
    "27の事なら",
    "27屋ノッキング",
    "01の小野"
    "35に聞く",
    nullptr,
    "11（"
    "18）から",
    "0127を借りられ",
    "02れば"
    "57う！",
    nullptr, "12は無事だった", nullptr,
    "交換条件"
    "D5",
    "貴章を倒すことを",
    "C7に"
    "66G6",
    nullptr, "56の夜１０時、",
    "02第９"
    "55に行く",
    nullptr, "25と、ランチを", "02一緒にとる", "0466をG6", nullptr, "51を",
    "02クビになった…", nullptr, "G7", "01親しき友",
    "01離れ行く"
    "53",
    nullptr, "一言、", "01みんなに挨拶", "03しておくか…", nullptr,
    nullptr, "25がアメリカに", "02帰ってしまった", nullptr,
    "C7は倒G6が、", "34か…",
    "01待ってろ、"
    "13！",
    nullptr, nullptr, "12にお守りを", "04もらった…", nullptr,
    "01元気でな、"
    "12",
    nullptr, "01それにみんなも", nullptr, nullptr, "34に住む",
    "02老師のひとり、", "02桃李少",
    "（トウリショウ）", "0135に宛てた",
    "紹介状を受け取った",
#if !defined(SHENMUE_NOTEBOOK_JP_DATA)
    nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr,
#endif
    nullptr};
#endif

#if !defined(SHENMUE_NOTEBOOK_JP_DATA)
SHEN_INLINE SHEN_CONSTEXPR const char *kNotebookEnglishText[1144] = {nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, "<Phone Numbers>",
    "Police  110", "Fire    119", nullptr, "Weather Forecast", "177", "Number Assistance", "104", "<Phone Numbers>", "Hazuki Dojo-Home", "0468-         ",
    "    37-7424   ", nullptr, "Master Chen", "0468-         ", "    61-5647   ", nullptr, "Naoyuki Ito   ", "0468-         ", "    37-7492  ", nullptr,
    "Nozomi Harasaki", "0468-        ", "    22-5508   ", "Mirror w/ Dragon", "design stolen!", nullptr, "Lan Di-", "murdered Dad", "wore dragon robe",
    "rare fight style", "Tattoo on his arm", "In Meng Cun", "Dad killed a man", "named Zhao", "Sun Ming?", nullptr, "What happened", "that day in", "the Dojo?",
    "Ine-san will    ", "leave 500\\ on", "the shoe cabinet", "for me daily.", nullptr, "I should go to ", "the Dojo and ask", "Fuku-san=@", "I'll get revenge",
    "for my father!!", nullptr, "Ask around to", "see if anyone", "saw men wearing", "black that day", nullptr, "I found a locked", "box in the Dojo",
    "Where's the key?", "I can't involve", "Fuku-san=@", nullptr, "Sumiya-san may", "know something?", "An elderly lady's", "looking for the", "Yamamoto house",
    "in Sakuragaoka", nullptr, "Yamagishi-san", "almost got hit by", "the black car", "I need to visit", "Yamagishi-san", nullptr, nullptr, "The blk. car went",
    "towards Dobuita", "_Maybe ppl. who", "work there saw it", "*Clue", "She surrounded by", "flowers can help.", nullptr, "Nozomi (Aida", "Florist) got mud",
    "splashed by the", "black car", "Tom (hot dog", "truck) had words", "with blk.car men?", nullptr, "*Clue", "Seek he who", "always dances to",
    "cheerful music", "Tom saw Lan Di &", "suggested I seek", "information from", "Chinese people", nullptr, "I'll ask Ajiichi", "Chinese Rest.",
    "owner Tao-san", "*Clue", "A cook will show", "you a new path", nullptr, "Ajiichi Chinese", "Restaurant_across", "from Hattori", "Sporting Goods\t",
    "When searching", "for Chinese, seek", "the 3 Blades", nullptr, nullptr, nullptr, nullptr, nullptr, "3 Blades:", "Knives=@cook", "_Manpukuken", "  Ramen",
    "Scissors=@Tailor", "_Itoi-san of", " Mary's Patches", " & Embroidery", "Razors=@Barber", "_Maeda-san", nullptr, nullptr, "Ex-3 Blades", "_Yong-san",
    "_Wu-san", nullptr, "(Yong & Wu", "frequent bars", "in the evenings) ", nullptr, "I should visit", "Liu Barber &", "Hair Salon", nullptr, "Must speak with",
    "Liu Senior who", "walks in Suzume", "Park,", "nearby Yamaji ", "Soba Noodles", nullptr, nullptr, "*Clue ", "Your guide awaits", "in a park for you",
    nullptr, "Lan Di - black-", "market Chinese", "Organization or", "Chinese Mafia?", "Sailors who work", "Hong Kong or", "Shanghai import", "may know about",
    "Chinese Mafia?", nullptr, "Must find sailors", nullptr, "Sailors hang out", "in bars at\t", "night", nullptr, "*Clue", "Neon lights shall",
    "guide your way", nullptr, "Bars that sailors", "frequent:", " -MJQ Jazz Bar", " -Heartbeats Bar", nullptr, "*Clue", "He you seek waits",
    "on a dark street", "Can find sailors", "at Heartbeats?", "Near Motorcycle", "Shop. ", "same side", "as Mahjong Parlor", "By Slot House", "Near Bar Linda",
    "Charlie", " -Has arm Tattoo", " -Black leather", "  jacket.", " -Sunglasses", " -Rides hawg", nullptr, nullptr, "Heard Charlie's", "a biker=@", nullptr,
    "I should visit", "Knocking Motor-", "cycle Shop for", "information", nullptr, "Where is", "Charlie?", nullptr, "*Clue", "The one you seek",
    "can be found on", "the night streets", nullptr, "Tattoo=@ ", "Nagai Industries?", "Could Charlie", "be yakuza?", nullptr, "I should visit",
    "Nagai Industries", nullptr, "*Clue", "Seek amusement", "to proceed=@", nullptr, "Charlie'll be in", "Dobuita at night", nullptr, nullptr,
    "He's often at the", "Military Surplus?", nullptr, "Seen at Jupitor's", "Jackets at 7ish?", nullptr, "Ask Tsuruoka-san", "(Jacket Shop)", "If Charlie had",
    "his tattoo done", "around here=@", nullptr, "Need to find a", "Tattoo Parlor=@", nullptr, nullptr, "Tattoo Parlor", "location=@", nullptr,
    "Yokosuka Bar's", "Akemi should know", nullptr, "Ask Saijo-san", nullptr, "*Clue", "Seek 2 men with", "arm tattoos.", "*Clue", "2 men standing",
    "near motocycles.", nullptr, nullptr, "Bikers may know", "about Tattoo ", "Parlor?", nullptr, "A tattooed man", "seen at the You", "Arcade?",
    "Go check it out", "*Clue", "An old apartment", "unexpected place", nullptr, "*Clue", "Neon reflecting", "an apt. bldg. w/", "a dragon door?",
    "Tattoo Parlor at", "XX Heights?", nullptr, "A Tattoo Parlor", "in Okayama", "Heights.", nullptr, nullptr, "Okayama", "Heights is ", "by Manpukuken ",
    "   Ramen", "near Yokosuka Bar", "Got a lead on", "Charlie!", nullptr, "Return to the", "Tattoo Parlor", "tom.", nullptr, "Meet Charlie", "at You Arcade",
    "tom. 3pm.", nullptr, "*Clue", "One awaits you by", "pond&cherry tree.", nullptr, "Nozomi seems", "to be worried", "about me=@", nullptr, "Ine-san gave me",
    "letter written", "in Chinese", nullptr, "Helped out ", "a Chinese boy", "named Gao Wen", nullptr, "This letter's my", "only lead now", nullptr,
    "I'm sure it will", "reveal the next", "step but=@who", "can read this", "letter for me?", "Nozomi spoke to", "me yesterday of", "her feelings=@but",
    "what are mine?", "It'd be a good", "idea to go talk", "to Liu-san", "Go to Ajiichi=@", "Maybe Wang-san", "can read it=@but", "he's on delivery", "Where?",
    "_Dobuita", " back street?", "_at vending ", " machine?", "*Clue", "Help one troubled", "to open the path", nullptr, "Wang-san was", "unable to read it",
    nullptr, nullptr, "Can anyone else", "read Chinese?", "_Ask around", nullptr, "*Clue", "To the East, one", "surrounded by old", "china awaits you",
    "Xia-san (Russiya", "China Shop) might", "be able to read", "it? ", "_near the", "Water Dragon 2", "The characters", "were reversed!",
    "Letter contents:", "Beware of those", "who seek a Mirror", "Should you need", "help, contact", "Master Chen at", "0468-", "  61-5647", "Back of letter",
    "|Father's Heaven", " Nine Dragons", " Mother's Earth", " Comrades|", nullptr, "Signed by:", "Zhu Yuan Da", "Call the # ", "_use the phone at",
    " the Tobacco Shop", nullptr, "Hanging scroll in", "altar room reads", "|Heaven, Dragon", "Earth, Comrades|", "*Clue", "These terms are",
    "interchangeable:", "Heaven is Dragon", "Earth is Comrade", "Comrade  Earth", "Dragon  Heaven", "and so on=@", "|Father's Heaven|", " is a password!",
    nullptr, "I need to locate", "Warehouse No. 8.", "_Can I get the", "address from the", "phone number?", "Need to call 104", nullptr, "*Clue",
    "One who is fond", "of you can help", nullptr, "Area code 61", "is for Amihama", "*Clue", "Sm. shop near Bus", "Stop is your gate", nullptr,
    "Warehouse # 8 is", "in New Yokosuka", "Harbor?", "_Go by bus", nullptr, "The Bus Stop for", "Amihama is near", "the Tobacco Shop", nullptr, "*Clue",
    "Keep searching=@", nullptr, "Where's Warehouse", "No. 8?", "_Check #'s", "Got directions", "from a guy", "named Goro=@", "_Enter harbor and",
    "take a right", "Made friends with", "old homeless man", "living in harbor.", nullptr, "Can't enter ware-", "house from front", "Wonder if there's",
    "another way in?", "*Clue", "Look for alleyway", "w/ wooden crates", nullptr, "2 Warehouse #8's", "_The other is in", "the Old Ware-", "house District",
    "I'll find Old #8!", nullptr, "Hisaka-san (Lunch", "Box Stand) knows", "the harbor well", "*Clue", "Listen to the sea", "wind from the NW", "Old Warehouse",
    "District is NW", nullptr, "From entrance go", "straight and left", nullptr, "Lack of guards", "on night shift=@", "Heavy security in", "day_Night is my",
    "only chance to", "sneak in", nullptr, "Hisaka-san is", "worried about her", "sister Mai=@", "Where's Mai?", "_the far side of", "New District near",
    "Warehouse No. 17", nullptr, "Mai should be", "all right now", nullptr, "Report to Hisaka-", "san so she won't", "worry anymore=@", nullptr,
    "I was careless=@", "What's happened", "to Mai?", nullptr, "*Clue", "To a sea scented", "land in the NW", "fortune shall", "visit at night", nullptr,
    nullptr, nullptr, "Aim for after", "guard shift", "change _8 pm.", "=@must wait ", " until nighttime", "to sneak into #8.", "Met with Master",
    "Chen in Old", "Warehouse No.8", "Lan Di is leader", "of a Chinese", "organization", "called ", " Chi You Men", "He uses a deadly", "martial art style",
    "It seems another ", "mirror, called", "the Phoenix", "Mirror,exists", nullptr, "Password:", "Heaven, Dragon,", " Earth, Comrades", "The Phoenix",
    "Mirror must be", "somewhere in our", "house=@it's my", "only lead so=@", "I must find it!", nullptr, nullptr, "*Clue", "Someone familiar",
    "is awaiting you", nullptr, nullptr, "I hear Fuku-san", "is looking for me", nullptr, "Father apparently", "took something to", "the Antique Shop", nullptr,
    "Could it be the", "Phoenix Mirror?", nullptr, nullptr, "*Clue", "An elder awaits,", "surrounded by", "antiques behind", "closed door to N.",
    "The Antique Shop", "is opposite the", "lunch box stand.", "Dad left me the", "Hazuki Family", "Sword Handguard.", nullptr, "Lan Di will never",
    "get the other", "mirror!", nullptr, "Legend of", " -Heaven, Dragon,", "Earth, Comrades-", "9 Dragons born of", "Father's Heaven", "grow on Mother's",
    "Earth to become", "land gods. Even", "today, they're ", "respected as both", "parents&comrades", "and are believed", "to protect Hong",
    "Kong from natural", "disasters.", nullptr, "*Clue", "In the dark, near", "is item you seek.", nullptr, "Snow ring, two", "stars, one sword", "_The Hazuki",
    " Family Crest", "*Clue", "Candlelight in a", "large room, sword", "& then handguard.", nullptr, "The hanging", "scroll must have ", "some meaning.",
    "Is there anything", "in Dad's room?", nullptr, "A hidden door", "in the Dojo=@", "Found a basement", "Could the Phoenix", "Mirror be here?", "*Clue",
    "The gods help ", "those who", "perseveres=@", "Found an old", "photo of Dad", nullptr, "Floor scratches?", "This shelf's been", "moved=@why?", nullptr,
    "Is there a space", "behind the wall?", nullptr, "I need to break ", "the wall=@how?", "Fuku-san Tips:", "-floor scratches", "-part of wall a",
    " different color", nullptr, "Got the Phoenix", "Mirror! Must go", "see Master Chen", "*Clue", "Father's Heaven,", "Nine Dragons, ", "Mother's Earth,",
    "Comrades,", "are words that", "interchangeable", nullptr, "The Phoenix is a", "sacred guardian", "of Chinese legend", "       ^         ",
    "Protector of the", "North Star", "(highest emperor)", nullptr, "In China", "the Big Dipper", "was also highly", "respected like", "the North Star",
    "for a long time", nullptr, nullptr, "Phoenix Mirror's", "made of precious", "stone only found", "in Gui Lin region", "Carved by master",
    "artist by mandate", "from an ancient", "emperor=@", "Secret of Ying-", "Yang - All items", "harbor both good", "and evil fortune.", nullptr,
    "Is there meaning", "other than that", "of the legend? ", "When the Dragon", "ascends & the", "Phoenix descends,", "Something occurs.", nullptr,
    "Lan Di still does", "not know there", "are two Mirrors.", "A creepy skinhead", "(from ChiYouMen?)", "tried to ", " steal the", "  Phoenix Mirror",
    "The Chi You Men", "and MAD ANGELS", "are connected.", "MAD ANGELS are", "enemies of Master", "Chen's group.", nullptr, "It appears Lan Di",
    "has already left", "for Hong Kong.", nullptr, "I must go to", "Hong Kong ASAP.", "But how?", "No connections", "No money.", nullptr, "I should talk to",
    "Fuku-san", "Fuku-san said", "A cheap Travel ", "Co. in Dobuita", nullptr, "I don't want to", "worry Ine-san", "I'll get to Hong", "Kong on my own!",
    "First I need to ", "check the Travel", "Co's in Dobuita.", nullptr, "Find out how", "much it costs ", "to get to ", "Hong Kong", "Megumi was",
    "worried because", "the kitten was", "missing=@", nullptr, "We found the", "kitten! I'm sure", "Megumi's happy.", nullptr, "I heard that the",
    "Global Travel ", "Agency has a good", "reputation=@", nullptr, nullptr, nullptr, "Asia Travel Co.", "near Yaokatsu", "Produce has bad", "reputation=@",
    nullptr, "How much is", "a ticket to", "Hong Kong?", "_Global Travel-", "  198,000Yen ,", "_Asia Travel-", "  158,000Yen", nullptr, "Got pamphlets for",
    "Hong Kong fares", "but too expensive", "Maybe I should", "discuss this with", "Fuku-san again?", nullptr, nullptr, nullptr, nullptr, nullptr, nullptr,
    nullptr, "Fuku-san gave me", "his life savings", "I mustn't waste", "his money!", nullptr, nullptr, nullptr, nullptr, "Someone must", "know a cheaper",
    "way of getting", "to Hong Kong!", nullptr, nullptr, "Should ask Nozomi", "at Aida Florist.", nullptr, "Wang-san(Ajiichi)", "may also know=@", nullptr,
    "Ask Saijo-san at", "Yokosuka Bar too.", "Tatsumi (Water", "Dragon) opposite", "Hokuhoku Lunches", "may have info.", "Boat fare is less",
    "than plane fare!", "_Ask at travel", " agencies again.", "*Clue", "A travel agency", "bodes lucky.", nullptr, "*Clue", "Strong sign from",
    "Travel Co. He you", "seek has gone.", "For boat fare go", "to Asia Travel", nullptr, "Purchased", "boat ticket at", "Asia Travel Co.", "_69,000 Yen",
    nullptr, "Pick up ticket", "at Asia Travel", "in 4 hours.", nullptr, "Arranged to", "get new ticket", "with man from", "Asia Travel Co.", "The woman at",
    "Asia Travel Co.", "ran off with my", "money!", nullptr, "Man from Asia", "Travel Co. will", "contact me tom.", "Nozomi brought", "flowers for altar",
    nullptr, "Jimmy (Asia", "Travel) called", "_Meet at You", " Arcade at Noon", nullptr, "That skinhead", "showed up again!", "Who is he?", "Where did he go?",
    nullptr, "Could Jimmy from", "Asia Travel Co.", "be one of them?", "Go to", "Asia Travel Co.", nullptr, "Jimmy swindled me", nullptr, "That skinhead",
    "is a member of", "the MAD ANGELS", "MAD ANGELS- gang", "who extort&harass", "harbor workers", nullptr, "I'll meet the MAD", "ANGELS if I work",
    "in harbor so I'll", "go look for work.", "*Clue", "To the NE near", "the sea there is", "a lucky person.", nullptr, nullptr, nullptr, nullptr,
    "Wonder if it'd", "be quicker to", "find work if I ", "ask the foreman?", nullptr, "_Saw him at", " Warehouse No.18", nullptr, "Eri was worried",
    "because Nozomi", "seems depressed", "lately=@", nullptr, "Suppose I should", "be concerned too ", nullptr, "Meet Nozomi at", "Sakuragaoka Park", nullptr,
    "She cried but I", "couldn't comfort", "her=@Nozomi, pls.", "don't leave w/out", "saying goodbye!", "Goro says he'll", "find a job for me", "_Tom. noon at",
    " Warehouse No.1", " at Blue door", nullptr, "Go to the place", "to meet Goro", "*Clue", "Near a bldg. w/", "fishermen & sea", "is that you seek.", nullptr,
    "Speak to Yada-san", "at Alpha Trading", "Office by 2pm", "The office is in", "a bldg. w/ |Alpha", "Trading| sign", nullptr, "Started job ",
    "driving forklifts", "_Mark will", " instruct me", "Part-time job:", "Start at 9 am.", "2hr lunch break", "untill 5pm daily", "Wage: 300\\ per",
    "crate, raise", "given once ", "quota is met", "I've got to try", "to gather info.", "about the MAD", "ANGELS while", "working at docks", nullptr, nullptr,
    nullptr, "MAD ANGELS", "what kind of", "gang is it?", "_Many foreigners", "_Backed by", "Chinese Cartel.", "_kills and dumps ", "bodies in the sea",
    "*Clue", "Fallen angels", "toy with your", "new friends.", nullptr, "Mark seems to be", "troubled=@ _He", "knows something?", "Master Chen and",
    "the MAD ANGELS", "are rivals.", nullptr, "Where are the", "MAD ANGELS?", nullptr, nullptr, "*Clue", "Be wary of evil", "lurking in the",
    "dark, seeking to", "do you harm.", nullptr, "People have been", "on edge lately?", "MAD ANGELS", "_meet up behind", " Warehouse No.17", nullptr, "*Clue",
    "When you help a", "new friend, a new", "path shall open.", "Mark's brother", "may have been", "killed after ", "leaking some", "|important info.|",
    nullptr, "But what info.?", nullptr, "The info. was:", "MAD ANGELS were", "making a deal w/", "the Chi You Men", nullptr, "If I follow them",
    "they'll lead me", "to Chi You Men!", "*Clue", "In the dark of ", "night the sea is", "full of evil but", "in good time,", "this evil may",
    "guide your way", nullptr, "I heard that", "bikers gather", "at night", nullptr, "(Near the ", "Harbor Cafeteria)", nullptr, "Is that them?", "*Clue",
    "One w/ grudge has", "dangerous hint", nullptr, "Lan Di is still", "in the harbor!", "Find out more", "about the trade=@", nullptr, nullptr, "A co-worker",
    "said he feels", "we're being spied", "on during work", nullptr, "The MAD ANGELS?", "Am I being spied", "on by them too?", nullptr, "Good=@that will ",
    "make it easier to", "look for them", nullptr, "Come on out!", "Mark heard about", "|Long Zha|", "What is it?", nullptr, "Long Zha - blk.",
    "market dealings", "between Chinese", "org.& MAD ANGELS", "When is the next", "Long Zha deal?", nullptr, "*Clue", "There are 2 paths", "and both may",
    "close should you", "hesitate.", "2 foreigners I", "rarely see ", "(Tony& Smith)", "=@are part of", "  Long Zha?", "_I hear they're", " hanging around",
    " the Cafeteria.", "It seems Goro", "and Mai are", "getting married", nullptr, nullptr, "I need to find a", "guy called Terry", nullptr, "Nozomi's been",
    "kidnapped!", "I have to get to", "Warehouse No.17", "by 3:30am!", nullptr, nullptr, nullptr, "To get to the", "harbor quickly=@", "_Bus X",
    "Won't make it!", nullptr, "I'll make it if I", "go by motorcycle!", nullptr, "_Ask Ono-san at", " Motorcycle Shop", " about borrowing.", nullptr,
    "Try to borrow", "Naoyuki Ito's", "(Sakuragaoka)", "motorcycle.", "Nozomi is fine.", nullptr, "Had to promise ", "Terry I'd beat up", "Chen Gui Zhang",
    nullptr, "Tom. at 10pm go", "to Warehouse # 9", "Promised to have", "lunch with Tom", nullptr, nullptr, "I got fired", "from my job=@", nullptr, nullptr,
    "*Clue", "Friends close to", "you are leaving.", nullptr, "I should", "check with", "everybody=@", nullptr, "Tom went home to", "the United States",
    nullptr, "I defeated Terry", "but Lan Di's gone", "to Hong Kong=@", nullptr, nullptr, "Nozomi gave me", "an amulet", nullptr, "Take care, Nozomi",
    "and everyone=@", nullptr, nullptr, nullptr, "Master Chen gave", "me a letter of", "introduction for", "Tao Li Shao-san,", "a martial arts",
    "master who lives", "in Hong Kong.", nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr};

#endif

#endif
#endif
