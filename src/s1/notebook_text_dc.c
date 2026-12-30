#include "shenmue_dc.h"
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_JP)
#define SHENMUE_NOTEBOOK_JP_DATA
#include "s1/notebook_text_dc.h"
#elif !defined(SHENMUE_S1_SHC) || !SHENMUE_IS_S1 || defined(SHENMUE_TARGET_S1_DC_PASSPORT)
#include "s1/notebook_text_dc.h"
#endif

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/font_dc.h"
#include "s1/pvr_decoder_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/task/wind_dc.h"
#include "platform/dc/ninja_dc.h"
#include "platform/dc/sdk_dc.h"

static const NotebookLineRecord *GetNotebookLines() {
    if (g_sceneId != 80)
        return kNotebookFullLines;
    return GetAreaJumpEnabled() ? kNotebookExtendedLines : kNotebookTrialLines;
}

static void DrawNotebookText(SHEN_BYTE *destination, const char *text) {
    uint8_t *cursor;
    const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
    const TrialFontStorage * font;

    HLib_GetTaskDataForTask(control->windTask);
    font = ((const TrialFontStorage *)(g_pFont));
    cursor = ((const uint8_t *)(text));
    while (*cursor) {
        if (!WIND_IsMultibyteLead(*cursor)) {
            WIND_RasterTextGlyph(font, ((uint16_t)(*cursor++ | 0x100U)), destination, 512, 0xb110, 0, 0);
            destination += 28;
        } else {
            const uint16_t glyph = ((uint16_t)((cursor[0] << 8 | cursor[1]) & 0x7f7fU));
            cursor += 2;
            WIND_RasterTextGlyph(font, glyph, destination, 512, 0xb110, 0, 0);
            destination += 52;
        }
    }
}

static void ReloadNotebookTexture(int32_t surface, PakChunkHeader *chunk) {
    int32_t bytes;
    uint32_t *texture = ((uint32_t *)(chunk)) + 4;
    const PvrHeader *const header = ((PvrHeader *)(*texture == SHEN_NAME4('G', 'B', 'I', 'X') ? texture + 3 : texture));
    bytes = ((int16_t)(header->height)) * ((int16_t)(header->width)) * 2;
    PurgeDataCache(((void *)(((uintptr_t)(header + 1)) & ~((uintptr_t)(31)))), bytes / 32 + 1);
    while (*texture != SHEN_NAME4('P', 'V', 'R', 'T') && *texture != SHEN_NAME4('G', 'B', 'I', 'X'))
        ++texture;
    njReLoadTextureNumG(surface, ((PvrHeader *)(header)) + 1, NJD_TEXATTR_TYPE_MEMORY, 0);
}

int32_t MEMO_FindLastPage() {
    int32_t index;
    int32_t page = 0;
    for (index = 0;; ++index) {
        const NotebookLineRecord *line = &(GetNotebookLines()[index]);
        if (line->page == 128)
            return page;
        if (GetFlag(((int32_t)(line->flag))) && page < line->page)
            page = line->page;
    }
}

void MEMO_RenderPageText(uint16_t requested) {
    int32_t start;
    int16_t firstPage;
    int16_t row;
    const int32_t page = ((int16_t)(requested));
    const int32_t pair = page & 1 ? 2 : 0;
    PakChunkHeader *const left = g_notebookMemoChunks[pair];
    PakChunkHeader *const right = g_notebookMemoChunks[pair + 1];
    start = 0;

    for (;;) {
        firstPage = GetNotebookLines()[start].page;
        if (firstPage == 128 || firstPage == page)
            break;
        ++start;
    }
    {
bool stopped[2] = {false, false};
    for (row = 0; row < 8; ++row) {
        int32_t side;
        for (side = 0; side < 2; ++side) {
            const char *text = kNotebookBlankLine;
    PakChunkHeader * chunk;
    SHEN_BYTE * destination;


            if (firstPage != 128 && !stopped[side]) {
                const NotebookLineRecord *line = &(GetNotebookLines()[start + row + side * 8]);
                stopped[side] = line->page == 128;
                if (!stopped[side]) {
                    const bool enabled = GetFlag(((int32_t)(line->flag)));
                    if (enabled || !line->flag)
                        text = line->text;
                    if (g_sceneId == 80 && line->flag == 380 && GetFlag(370))
                        text = GetNotebookLines()[start + row + side * 8].text;
                    if (!text)
                        text = kNotebookBlankLine;
                }
            }
            chunk = side ? right : left;
            destination = ((SHEN_BYTE *)(chunk)) + 0x2c + kNotebookTextRowOffsets[row] * 4;
            DrawNotebookText(destination, text);
        }
    }
    ReloadNotebookTexture(g_notebookMemoSurfaceIds[pair], left);
    ReloadNotebookTexture(g_notebookMemoSurfaceIds[pair + 1], right);

}
}

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const NotebookLineRecord kNotebookFullLines[] = {{ 0,  0,  nullptr}, { 0,  0,  nullptr},
    { 0,  0,  nullptr}, { 0,  0,  nullptr}, { 0,  0,  nullptr},
    { 0,  0,  nullptr}, { 0,  0,  nullptr}, { 0,  0,  nullptr},
    { 0,  0,  "龍のもようの鏡　　"}, { 0,  0,  nullptr},
    { 0,  0,  "藍帝（ランテイ）　"},
    { 0,  0,  "　親父を殺した男　"},
    { 0,  0,  "　服の背中には龍　"},
    { 0,  0,  "　見た事の無い拳法"}, { 0,  0,  nullptr},
    { 0,  0,  nullptr}, { 1,  0,  "孟村という地で　　"},
    { 1,  0,  "親父は、趙孫明　　"},
    { 1,  0,  "（チョウソンメイ）"},
    { 1,  0,  "という人を殺した？"}, { 1,  0,  nullptr},
    { 1,  0,  "腕にイレズミ　　　"},
    { 1,  0,  "黒服の男　　　　　"}, { 1,  0,  nullptr},
    { 1,  0,  "あの雪の日、　　　"},
    { 1,  0,  "奴らを見た人が　　"},
    { 1,  0,  "　いるかもしれない"}, { 1,  0,  nullptr},
    { 1,  746,  "お婆さんが　　　　"},
    { 1,  746,  "桜ヶ丘の山本さんの"},
    { 1,  746,  "　　家を探している"}, { 1,  0,  nullptr},
    { 2,  10,  "山岸さん　　　　　"},
    { 2,  10,  "（自宅にいる）　　"},
    { 2,  10,  "黒い車に　　　　　"},
    { 2,  10,  "ひかれそうになった"},
    { 2,  20,  "黒い車は　　　　　"},
    { 2,  20,  "　ドブ板に向った　"},
    { 2,  602,  "原崎（花屋）　　　"},
    { 2,  602,  "　黒い車を見た　　"},
    { 2,  30,  "トム　　　　　　　"},
    { 2,  30,  "（ＨｏｔＤｏｇ屋）"},
    { 2,  30,  "　黒い車ともめた　"}, { 2,  0,  nullptr},
    { 2,  40,  "近所の中国人から　"},
    { 2,  40,  "　情報をあつめる　"},
    { 2,  603,  "味壱の店主　　　　"},
    { 2,  603,  "　（トウおじさん）"},
    { 3,  50,  "中国人を探すなら　"},
    { 3,  50,  "三刀（サントウ）を"},
    { 3,  50,  "　　　　たずねる　"}, { 3,  0,  nullptr},
    { 3,  0,  nullptr}, { 3,  0,  nullptr}, { 3,  0,  nullptr},
    { 3,  0,  nullptr}, { 3,  50,  "三刀とは、　　　　"},
    { 3,  50,  "　料理人…包丁　　"},
    { 3,  50,  "　　満腹軒　　　　"},
    { 3,  50,  "　仕立人…ハサミ　"},
    { 3,  50,  "　　糸井さん　　　"},
    { 3,  50,  "　　（ワッペン屋）"},
    { 3,  50,  "　床屋…カミソリ　"},
    { 3,  50,  "　　前田さん　　　"},
    { 4,  554,  "永（エイ）さん　　"},
    { 4,  554,  "呉（ゴ）さん　　　"},
    { 4,  554,  "　二人とも、元三刀"},
    { 4,  554,  "　夜、バーに居る　"}, { 4,  0,  nullptr},
    { 4,  552,  "林（リン）さん　　"},
    { 4,  552,  "マエダ理髪店の前に"},
    { 4,  552,  "　　　　よく居る　"},
    { 4,  60,  "劉（リュウ）理髪店"},
    { 4,  60,  "　　の中国人夫婦　"},
    { 4,  60,  "　　　　をたずねる"}, { 4,  0,  nullptr},
    { 4,  65,  "劉（リュウ）老人　"},
    { 4,  65,  "ドブ板のすずめ公園"}, { 4,  0,  nullptr},
    { 4,  0,  nullptr}, { 5,  70,  "藍帝はまだ横須賀に"},
    { 5,  70,  "　いるかもしれない"},
    { 5,  70,  "香港や上海に　　　"},
    { 5,  70,  "　出入りする船員を"},
    { 5,  70,  "　　　　　たずねる"},
    { 5,  70,  "チャイニーズ　　　"},
    { 5,  70,  "　マフィアのことは"},
    { 5,  70,  "　　　船員にきけ　"},
    { 5,  604,  "船員は夜、　　　　"},
    { 5,  604,  "　　バーに居る　　"},
    { 5,  614,  "船員が来るバー　　"},
    { 5,  614,  "　ＭＪＱ　　　　　"},
    { 5,  614,  "　ハートビーツ　　"}, { 5,  0,  nullptr},
    { 5,  80,  "ハートビーツに　　"},
    { 5,  80,  "　　　船員がいる　"},
    { 6,  100,  "チャーリー　　　　"},
    { 6,  100,  "　腕にイレズミ　　"},
    { 6,  100,  "　黒の皮ジャン　　"},
    { 6,  100,  "　サングラス　　　"}, { 6,  0,  nullptr},
    { 6,  103,  "永井興業（ドブ板）"},
    { 6,  103,  "　にチャーリーが　"},
    { 6,  103,  "　　　居るかも？　"},
    { 6,  586,  "チャーリーは　　　"},
    { 6,  586,  "　　夜に現れる　　"}, { 6,  0,  nullptr},
    { 6,  577,  "チャーリーは　　　"},
    { 6,  577,  "ミリタリーショップ"},
    { 6,  577,  "　　　によくいる　"}, { 6,  0,  nullptr},
    { 6,  0,  nullptr}, { 7,  110,  "タトゥショップ　　"},
    { 7,  0,  nullptr}, { 7,  768,  "ビートエンジェルス"},
    { 7,  768,  "　　バイク集団　　"},
    { 7,  768,  "　全員、イレズミ　"},
    { 7,  768,  "３時ごろ　　　　　"},
    { 7,  768,  "　バイク屋に来る　"}, { 7,  0,  nullptr},
    { 7,  0,  nullptr}, { 7,  120,  "岡山ハイツ　　　　"},
    { 7,  120,  "　裏路地にある　　"}, { 7,  0,  nullptr},
    { 7,  130,  "明日タトゥー　　　"},
    { 7,  130,  "　　ショップへ行く"}, { 7,  0,  nullptr},
    { 7,  0,  nullptr}, { 8,  912,  "原崎と公園で会う　"},
    { 8,  912,  "　　　約束をした　"},
    { 8,  140,  "明日３時、　　　　"},
    { 8,  140,  "　ゲームセンター　"},
    { 8,  160,  "　　　　→×　　　"},
    { 8,  160,  "チャーリーはシロ　"},
    { 8,  160,  "　中国人は知らない"}, { 8,  0,  nullptr},
    { 8,  150,  "中国語の手紙　　　"},
    { 8,  150,  "　　犯人と関係が　"},
    { 8,  669,  "味壱のワン　　　　"},
    { 8,  170,  "ロシア陶器店　　　"},
    { 8,  170,  "　シュウギョクさん"},
    { 8,  180,  "手紙の内容　　　　"},
    { 8,  180,  "　差出人は　　　　"},
    { 8,  180,  "　　　シュゲンタツ"},
    { 9,  180,  "注意されたし　　　"},
    { 9,  180,  "　鏡があぶない　　"},
    { 9,  180,  "もしもの時は　　　"},
    { 9,  180,  "陳大人　　　　　　"},
    { 9,  180,  "（チンタイジン）　"},
    { 9,  180,  "　　　を頼れ　　　"},
    { 9,  180,  "（０４６８）　　　"},
    { 9,  180,  "　　６１−５６４７"},
    { 9,  180,  "　父なる天　　　　"},
    { 9,  180,  "　九つの龍　　　　"},
    { 9,  180,  "　母なる地　　　　"},
    { 9,  180,  "　我が友　　　　　"}, { 9,  0,  nullptr},
    { 9,  190,  "第八倉庫　　　　　"},
    { 9,  200,  "局番６１　あみ浜町"}, { 9,  0,  nullptr},
    { 10,  210,  "新横須賀港　　　　"},
    { 10,  210,  "　行きのバス　　　"},
    { 10,  210,  "　　バス停は大通り"},
    { 10,  210,  "最終バスは２２時　"},
    { 10,  210,  "新港の第八倉庫　　"},
    { 10,  886,  "フォークリフトが　"},
    { 10,  886,  "　第八倉庫に　　　"},
    { 10,  886,  "　　出入りしている"},
    { 10,  230,  "第八倉庫は２つある"},
    { 10,  230,  "旧倉庫街にも　　　"},
    { 10,  230,  "　第八倉庫がある　"},
    { 10,  913,  "ひさかさんが　　　"},
    { 10,  913,  "　妹の麻衣ちゃんを"},
    { 10,  913,  "　　　心配していた"},
    { 10,  903,  "警備員の交代は　　"},
    { 10,  903,  "　　夜７時　　　　"},
    { 11,  260,  "鳳凰鏡はどこに　　"},
    { 11,  260,  "陳大人との連絡　　"},
    { 11,  260,  "（０４６８）　　　"},
    { 11,  260,  "　　６１ー５６４７"},
    { 11,  260,  "合い言葉は天龍地友"}, { 11,  0,  nullptr},
    { 11,  270,  "骨董屋に親父が　　"},
    { 11,  270,  "　何かあずけていた"},
    { 11,  280,  "刀のつば　　　　　"},
    { 11,  280,  "　親父のかたみ　　"},
    { 11,  942,  "雪輪に　　　　　　"},
    { 11,  942,  "　　二つ星に　　　"},
    { 11,  942,  "　　　　　一つ剣　"},
    { 11,  942,  "鳳凰鏡は道場の　　"},
    { 11,  942,  "　　　どこかにある"},
    { 11,  942,  "家紋と親父の教え　"},
    { 12,  290,  "陳大人に　　　　　"},
    { 12,  290,  "　　会いに行く　　"},
    { 12,  310,  "組織の名は　　　　"},
    { 12,  310,  "　　　蚩尤門　　　"},
    { 12,  310,  "　（シユウモン）　"},
    { 12,  310,  "その四天王の一人　"},
    { 12,  310,  "　藍帝（ランテイ）"}, { 12,  0,  nullptr},
    { 12,  310,  "朱元達　　　　　　"},
    { 12,  310,  "（シュゲンタツ）　"},
    { 12,  310,  "　　は香港にいる　"},
    { 12,  320,  "香港に行くには　　"},
    { 12,  320,  "　いくらかかるか　"},
    { 12,  320,  "　　　　　調べる　"},
    { 12,  330,  "ドブ板の　　　　　"},
    { 12,  330,  "　　旅行社を探す　"},
    { 13,  735,  "香港ツアーの　　　"},
    { 13,  735,  "　　パンフレット　"},
    { 13,  735,  "　　　→世界旅行社"},
    { 13,  735,  "世界旅行社　　　　"},
    { 13,  735,  "　１５８０００円　"},
    { 13,  735,  "福さんと相談しよう"},
    { 13,  918,  "やすい旅行社　　　"},
    { 13,  918,  "　→アジア旅行社　"},
    { 13,  360,  "アジア旅行社に　　"},
    { 13,  360,  "　チケットを　　　"},
    { 13,  360,  "　　取りに行く　　"},
    { 13,  370,  "明日アジア旅行社　"},
    { 13,  370,  "　　から電話がある"},
    { 13,  390,  "ゲームセンターに　"},
    { 13,  390,  "　　　３時にいく　"}, { 13,  0,  nullptr},
    { 14,  400,  "奇妙な風貌　　　　"},
    { 14,  400,  "　あいつは何者か？"},
    { 14,  410,  "アジア旅行社の　　"},
    { 14,  410,  "　男にだまされた　"},
    { 14,  410,  "もうチケットを　　"},
    { 14,  410,  "　　買うお金がない"},
    { 14,  410,  "あやしい奴が　　　"},
    { 14,  410,  "芭月家に向っている"},
    { 14,  420,  "香港に行く　　　　"},
    { 14,  420,  "　　方法を探す　　"},
    { 14,  430,  "港で仕事をすれば　"},
    { 14,  430,  "　船に乗り込める　"},
    { 14,  430,  "　　　かもしれない"},
    { 14,  430,  "港で　　　　　　　"},
    { 14,  430,  "アルバイトを探す　"}, { 14,  0,  nullptr},
    { 15,  440,  "香港への道は　　　"},
    { 15,  440,  "自分の力で切り開く"}, { 15,  0,  nullptr},
    { 15,  919,  "ゴローとの約束　　"},
    { 15,  919,  "　→１７：００に　"},
    { 15,  919,  "　　　第一倉庫の　"},
    { 15,  919,  "　　　　　青い扉前"}, { 15,  0,  nullptr},
    { 15,  450,  "明日１０：００　　"},
    { 15,  450,  "　第八倉庫に行く　"}, { 15,  0,  nullptr},
    { 15,  460,  "フォークリフトの　"},
    { 15,  460,  "　　　　アルバイト"},
    { 15,  460,  "→朝１０：００出勤"},
    { 15,  460,  "　　昼休み１時間　"},
    { 15,  460,  "　　１７：００まで"},
    { 16,  811,  "倉庫に潜り込む　　"},
    { 16,  811,  "　　　方法がある　"}, { 16,  0,  nullptr},
    { 16,  470,  "マッドエンジェルス"},
    { 16,  470,  "　　　のテリー　　"},
    { 16,  490,  "福さんが危ない　　"},
    { 16,  490,  "１時間以内に　　　"},
    { 16,  490,  "　新倉庫街に行く　"},
    { 16,  510,  "明日、夜１０時　　"},
    { 16,  510,  "　　　　第九倉庫　"}, { 16,  0,  nullptr},
    { 16,  0,  nullptr}, { 16,  0,  nullptr}, { 16,  0,  nullptr},
    { 16,  0,  nullptr}, { 16,  0,  nullptr}, { 128,  0,  nullptr}};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const NotebookLineRecord kNotebookTrialLines[] = {{ 0,  0,  nullptr}, { 0,  0,  nullptr},
    { 0,  0,  nullptr}, { 0,  0,  nullptr}, { 0,  0,  nullptr},
    { 0,  0,  nullptr}, { 0,  0,  nullptr}, { 0,  0,  nullptr},
    { 0,  0,  nullptr}, { 0,  0,  "後藤喜男から　　　"},
    { 0,  0,  "　湯川さんを　　　"},
    { 0,  0,  "　夜７時までに　　"},
    { 0,  0,  "　　探してほしい　"},
    { 0,  0,  "　　　と頼まれた　"}, { 0,  0,  nullptr},
    { 0,  0,  nullptr}, { 1,  0,  "湯川さんは　　　　"},
    { 1,  0,  "　ドブ板の　　　　"},
    { 1,  0,  "　　どこかにいる　"}, { 1,  0,  nullptr},
    { 1,  0,  "湯川さんは　　　　"},
    { 1,  0,  "　最新ゲームの　　"},
    { 1,  0,  "　　ディスクを　　"},
    { 1,  0,  "　　　持っている　"},
    { 1,  0,  "そのディスクを　　"},
    { 1,  0,  "　狙っている　　　"},
    { 1,  0,  "　　　奴がいる　　"}, { 1,  0,  nullptr},
    { 1,  0,  "湯川さんの特徴は　"},
    { 1,  0,  "　金縁のメガネ　　"},
    { 1,  0,  "　グレーのスーツ　"}, { 1,  0,  nullptr},
    { 2,  300,  "花屋アイダの　　　"},
    { 2,  300,  "トキばあさんは　　"},
    { 2,  300,  "　商店会の会長　　"},
    { 2,  300,  "　　何かわかるかも"}, { 2,  0,  nullptr},
    { 2,  320,  "原崎がスーツの人を"},
    { 2,  320,  "　すずめ公園で見た"}, { 2,  0,  nullptr},
    { 2,  330,  "公園でゴロツキに　"},
    { 2,  330,  "　からまれてる人を"},
    { 2,  330,  "湯川さんが助けた　"}, { 2,  0,  nullptr},
    { 2,  340,  "湯川さんは　　　　"},
    { 2,  340,  "ゲームセンターの　"},
    { 2,  340,  "　　　方に向かった"}, { 2,  0,  nullptr},
    { 3,  0,  nullptr}, { 3,  350,  "ゲームセンターで　"},
    { 3,  350,  "　湯川さんの　　　"},
    { 3,  350,  "　　名刺をかりた　"}, { 3,  0,  nullptr},
    { 3,  350,  "名刺の裏に　　　　"},
    { 3,  350,  "　何か書いてある　"}, { 3,  0,  nullptr},
    { 3,  0,  nullptr}, { 3,  370,  "４時すぎ　　　　　"},
    { 3,  380,  "　アジア旅行社　　"}, { 3,  0,  nullptr},
    { 3,  310,  "革ジャンの男が　　"},
    { 3,  310,  "　湯川さんを　　　"},
    { 3,  310,  "　　探している　　"}, { 3,  0,  nullptr},
    { 4,  0,  nullptr}, { 4,  360,  "湯川さんはどこか　"},
    { 4,  360,  "　店を探していた？"}, { 4,  0,  nullptr},
    { 4,  0,  nullptr}, { 4,  0,  nullptr}, { 4,  0,  nullptr},
    { 4,  0,  nullptr}, { 128,  0,  nullptr}};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const NotebookLineRecord kNotebookExtendedLines[] = {{ 0,  0,  nullptr}, { 0,  0,  nullptr},
    { 0,  0,  nullptr}, { 0,  0,  nullptr}, { 0,  0,  nullptr},
    { 0,  0,  nullptr}, { 0,  0,  nullptr}, { 0,  0,  nullptr},
    { 0,  0,  nullptr}, { 0,  0,  "ごとうよしおから　"},
    { 0,  0,  "　ゆかわさんを　　"},
    { 0,  0,  "　よる７じまでに　"},
    { 0,  0,  "　さがしてほしいと"},
    { 0,  0,  "　　　たのまれた　"}, { 0,  0,  nullptr},
    { 0,  0,  nullptr}, { 1,  0,  "ゆかわさんは　　　"},
    { 1,  0,  "　ドブいたの　　　"},
    { 1,  0,  "　　どこかにいる　"}, { 1,  0,  nullptr},
    { 1,  0,  "ゆかわさんは　　　"},
    { 1,  0,  "　さいしんゲームの"},
    { 1,  0,  "　　ディスクを　　"},
    { 1,  0,  "　　　もっている　"},
    { 1,  0,  "そのディスクを　　"},
    { 1,  0,  "　ねらっている　　"},
    { 1,  0,  "　　　やつがいる　"}, { 1,  0,  nullptr},
    { 1,  0,  "ゆかわさんは　　　"},
    { 1,  0,  "　きんぶちのメガネ"},
    { 1,  0,  "　グレーのスーツ　"}, { 1,  0,  nullptr},
    { 2,  0,  nullptr}, { 2,  300,  "はなやアイダの　　"},
    { 2,  300,  "　トキばあさんは　"},
    { 2,  300,  "しょうてんかいの　"},
    { 2,  300,  "　　かいちょう　　"},
    { 2,  300,  "　なにかわかるかも"}, { 2,  0,  nullptr},
    { 2,  0,  nullptr}, { 2,  0,  nullptr},
    { 2,  320,  "はらさきが　　　　"},
    { 2,  320,  "　スーツのひとを　"},
    { 2,  320,  "　すずめこうえんで"},
    { 2,  320,  "　　　　　みた　　"}, { 2,  0,  nullptr},
    { 2,  0,  nullptr}, { 2,  0,  nullptr}, { 3,  0,  nullptr},
    { 3,  330,  "こうえんで　　　　"},
    { 3,  330,  "　ゴロツキに　　　"},
    { 3,  330,  "からまれてるひとを"},
    { 3,  330,  "　ゆかわさんが　　"},
    { 3,  330,  "　　　　たすけた　"}, { 3,  0,  nullptr},
    { 3,  0,  nullptr}, { 3,  340,  "ゆかわさんは　　　"},
    { 3,  340,  "　ゲームセンターの"},
    { 3,  340,  "　　ほうにむかった"}, { 3,  0,  nullptr},
    { 3,  350,  "ゲームセンターで　"},
    { 3,  350,  "　ゆかわさんの　　"},
    { 3,  350,  "　　めいしをかりた"}, { 3,  0,  nullptr},
    { 4,  0,  nullptr}, { 4,  350,  "めいしのうらに　　"},
    { 4,  350,  "　なにかかいてある"}, { 4,  0,  nullptr},
    { 4,  370,  "４じすぎ　　　　　"},
    { 4,  380,  "　　アジア　　　　"},
    { 4,  380,  "　　　りょこうしゃ"}, { 4,  0,  nullptr},
    { 4,  0,  nullptr}, { 4,  310,  "かわジャンの　　　"},
    { 4,  310,  "　　　おとこが　　"},
    { 4,  310,  "　ゆかわさんを　　"},
    { 4,  310,  "　　さがしている　"}, { 4,  0,  nullptr},
    { 4,  0,  nullptr}, { 4,  0,  nullptr}, { 5,  0,  nullptr},
    { 5,  360,  "ゆかわさんは　　　"},
    { 5,  360,  "　どこか、みせを　"},
    { 5,  360,  "　　　さがしていた"}, { 5,  0,  nullptr},
    { 5,  0,  nullptr}, { 5,  0,  nullptr}, { 5,  0,  nullptr},
    { 128,  0,  nullptr}};
#endif
