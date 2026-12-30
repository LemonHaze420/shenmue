#include "common/types_dc.h"
#include "shenmue_dc.h"
#include "s1/ui_help_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_DEMO
#include "s1/task/wzog_training_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/texture_loader_dc.h"
#include "s1/font_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/render_callbacks_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/task/scnt_dc.h"
#include "s1/task/wind_dc.h"
#include "s1/task/paus_dc.h"
#include "platform/dc/runtime_arithmetic_dc.h"
#include <string.h>

HelpPageStorage g_helpPages = SHEN_ZERO;
int32_t g_helpSpriteSurfaces[18] = {0};
uint8_t g_helpClosing = 0;
uint8_t g_helpOverlayState = 0;
uint8_t g_helpTransitionCommand = 0;
int8_t g_helpOnScreenCount = 0;
int8_t g_helpRestoreFrames = 0;
uint8_t g_helpAnimationFrame = 0;
uint8_t g_helpRetryId = 0;
uint16_t g_helpAlphaStep = 0;
int16_t g_helpAlpha = 0;
uint8_t g_moveListFontLoaded = 0;

static int16_t *HelpSurface(int32_t index) {
    return ((int16_t *)(((SHEN_BYTE *)(&g_helpPages)) + 0x24 + index * 2));
}

void UI_HELPDrawColouredIcon(const ScreenSpaceParams *params, uint32_t colour);

void UI_HELPDrawColouredIcon(const ScreenSpaceParams *params, uint32_t colour) {
    AdjustScreenSpaceWithParams(params, (colour & 0x00ffffffU) | 0xff000000U, 0);
}

bool WZOG_IsHelpBlocked() {
    return g_movesMenuState == 8 || g_moveListFontLoaded != 0;
}

bool UI_HELPCanOpen() {
    return !WZOG_IsHelpBlocked() && (!(g_helpIconFlags & 1U) || g_helpButtonId == 4 || g_helpButtonId == 5);
}

void SCNT_RestartSubtitleAllocation(Task *scenario) {
    ScenarioTaskData *const work = ((ScenarioTaskData *)(HLib_GetTaskDataForTask(scenario)));
    work->dialogue.surfaceAllocationDelay = 1;
}

void UI_HELPSelectFont(uint8_t restore) {
    switch ((int8_t)(g_defaultHelpTokenId)) {
    case 20:
    case 49:
    case 79:
    case 97:
        if (restore)
            WIND_SelectTextFont(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->windTask, 0);
        else
            WIND_SelectTextFont(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->windTask, 1);
        break;
    case 10:
    case 14:
    case 33:
    case 34:
    case 35:
    case 36:
    case 69:
    case 70:
    case 71:
    case 72:
    case 73:
        LoadFont(restore ? "WAZA.FON" : "DC_KANJI.FON");
        break;
    default:
        LoadFont("DC_KANJI.FON");
        WIND_SelectTextFont(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->windTask, 1);
        break;
    }
}

void UI_HELPMapTrialToken() {
    const uint8_t enabled = GetAreaJumpEnabled();
    if (enabled) {
        switch (((int8_t)(g_defaultHelpTokenId))) {
        case 0: g_defaultHelpTokenId = 56; break;
        case 1: g_defaultHelpTokenId = 57; break;
        case 2: g_defaultHelpTokenId = 58; break;
        case 3: g_defaultHelpTokenId = 60; break;
        case 4: g_defaultHelpTokenId = 61; break;
        case 5: g_defaultHelpTokenId = 62; break;
        case 6: g_defaultHelpTokenId = 63; break;
        case 7: g_defaultHelpTokenId = 64; break;
        case 8: g_defaultHelpTokenId = 67; break;
        case 9: g_defaultHelpTokenId = 68; break;
        case 10: g_defaultHelpTokenId = 69; break;
        case 15: g_defaultHelpTokenId = 74; break;
        case 16: g_defaultHelpTokenId = 75; break;
        case 17: g_defaultHelpTokenId = 76; break;
        case 18: g_defaultHelpTokenId = 77; break;
        case 19: g_defaultHelpTokenId = 78; break;
        case 20: g_defaultHelpTokenId = 79; break;
        case 21: g_defaultHelpTokenId = 80; break;
        case 23: g_defaultHelpTokenId = 82; break;
        case 24: g_defaultHelpTokenId = 83; break;
        case 25: g_defaultHelpTokenId = 84; break;
        case 26: g_defaultHelpTokenId = 85; break;
        case 27: g_defaultHelpTokenId = 86; break;
        case 28: g_defaultHelpTokenId = 87; break;
        case 29: g_defaultHelpTokenId = 65; break;
        case 30: g_defaultHelpTokenId = 66; break;
        case 31: g_defaultHelpTokenId = 59; break;
        case 32: g_defaultHelpTokenId = 88; break;
        case 33: g_defaultHelpTokenId = 70; break;
        case 34: g_defaultHelpTokenId = 71; break;
        case 35: g_defaultHelpTokenId = 72; break;
        case 36: g_defaultHelpTokenId = 73; break;
        case 37: g_defaultHelpTokenId = 81; break;
        case 38: g_defaultHelpTokenId = 89; break;
        case 39: g_defaultHelpTokenId = 91; break;
        case 40: g_defaultHelpTokenId = 92; break;
        case 41: g_defaultHelpTokenId = 93; break;
        case 42: g_defaultHelpTokenId = 94; break;
        case 43: g_defaultHelpTokenId = 95; break;
        case 44: g_defaultHelpTokenId = 90; break;
        case 45: g_defaultHelpTokenId = 52; break;
        case 46: g_defaultHelpTokenId = 53; break;
        case 47: g_defaultHelpTokenId = 54; break;
        case 48: g_defaultHelpTokenId = 55; break;
        case 50: g_defaultHelpTokenId = 96; break;
        case 49: g_defaultHelpTokenId = 97; break;
        case 51: g_defaultHelpTokenId = 98; break;
        }
    }
}

void Queue_HP_SetUpHelpIcon() {
    int8_t index;
    g_helpClosing = 0;
    g_helpOverlayState = 0;
    g_helpTransitionCommand = 0;
    g_defaultHelpTokenId = 0;
    g_helpButtonId = 0;
    g_helpOnScreenCount = 0;
    g_helpRestoreFrames = 0;
    g_helpIconFlags = 0;
    g_helpAnimationFrame = 0;
    for (index = 0; index < 2; ++index)
        g_helpSpriteSurfaces[index] = -1;
    for (index = 0; index < 20; ++index)
        g_helpPageSurfaces[index] = -1;
    HLib_EnqueueTaskWithoutParameter(UI_HELPInitCallback, 15, 0);
    g_helpRetryId = 127;
}

void UI_HELPInitCallback(TaskData * unused) {
    ScreenSpaceParams *button;
    ScreenSpaceParams *page = &(g_helpPageSprite);
    page->flags14 = 0;
    page->halfScreenX = 328.0f;
    page->scaledWidth = 1024;
    page->scaledHeight = 32;
    page->positionScaleX = 1.0f;
    page->positionScaleY = 1.0f;
    page->angle = 0;
    page->depthOrScale = 12.0f;
    page->alignmentType = 5;
    button = &(g_helpButtonSprite);
    button->pvrSurfaceIndex = 37;
    button->flags14 = 0;
    button->halfScreenX = 96.0f;
    button->scaledWidth = 32;
    button->scaledHeight = 32;
    button->positionScaleX = 1.2f;
    button->positionScaleY = 1.2f;
    button->angle = 0;
    button->depthOrScale = 13.0f;
    button->alignmentType = 5;
    HLib_SetCurrentTaskMainCallback(UI_HELPCallback);
}

void LoadRetrySprite(uint8_t sprite) {
    if (g_helpRetryId == sprite)
        return;
    if (sprite > 15)
        sprite = 14;
    g_helpRetryId = sprite;
    if (sprite != 8 && sprite != 14)
        UI_HELPLoadTextureFile(kHelpRetryFiles[sprite], HELP_FILE_RETRY, g_helpSpriteSurfaces);
    {
const char *const common = sprite == 14 ? (GetAreaJumpEnabled() ? "TNRETRY1.SPR" : "TNRETRY0.SPR") : "SWMOJICG.SPR";
    UI_HELPLoadTextureFile(common, HELP_FILE_COMMON, g_helpSpriteSurfaces + 3);
    g_helpSpriteSurfaces[8] = 0;
    g_helpSpriteSurfaces[9] = 0;
    g_helpSpriteSurfaces[10] = 0;
    if (!sprite)
        UI_HELPLoadTextureFile("SWFREBTL.SPR", HELP_FILE_BATTLE, g_helpSpriteSurfaces + 11);
    else if (sprite == 3 || sprite == 7 || sprite == 8)
        UI_HELPLoadTextureFile("SWBQTECG.SPR", HELP_FILE_QTE, g_helpSpriteSurfaces + 13);
    g_helpAnimationFrame = 0;

}
}

void shenLoadSprite(int8_t transition, uint8_t fadeTicks, uint8_t button) {
    int8_t index;
    const char *filename;
    int32_t size;
    void *data;
    if (!fadeTicks)
        g_helpAlphaStep = 256;
    else
        g_helpAlphaStep = 256 / fadeTicks;
    g_helpButtonId = button;
    g_helpTransitionCommand = ((uint8_t)(transition));
    g_helpIconFlags |= 1U;
    if (g_helpRetryId != 14 || g_helpButtonId == 4 || g_helpButtonId == 5)
        return;
    for (index = 0; index < 3; ++index) {
        if (g_helpSpriteSurfaces[index + 8])
            ReleaseSpriteTexture(g_helpSpriteSurfaces[index + 8]);
        g_helpSpriteSurfaces[index + 8] = 0;
    }
    filename = "TNGMOV00.SPR";
    if (GetAreaJumpEnabled()) {
        if (g_helpButtonId == 1)
            filename = "TNGMOV01.SPR";
        else if (g_helpButtonId == 2)
            filename = "TNTMOV01.SPR";
        else if (g_helpButtonId == 3)
            filename = "TNCHILDM.SPR";
    } else {
        if (g_helpButtonId == 1)
            filename = "TNGMOV00.SPR";
        else if (g_helpButtonId == 2)
            filename = "TNTMOV00.SPR";
        else if (g_helpButtonId == 3)
            filename = "TNADULTM.SPR";
    }
    size = ((int32_t)(shenOpenFile("sprite", filename)));
    data = HLib_AllocHeapMemBlock(size, SHEN_NAME_VALUE(HELP_FILE_COMMON));
    shenLoadFile("sprite", filename, data, size);
    LoadSpriteTextureListSized(data, size, g_helpSpriteSurfaces + 8);
    HLib_FreeTaskDataDefault(((TaskData *)(data)));
}

void UI_HELPCallback(TaskData * unused) {
    switch (g_helpOverlayState) {
    case 0:
        if (UI_HELPCanOpen() && (g_pauseActiveState & 2U)) {
            UI_HELPSelectFont(0);
            g_helpOverlayState = 1;
            g_pauseActiveState |= 0x10U;
            g_currentHelpTokenId = g_defaultHelpTokenId;
            if ((g_defaultHelpTokenId == 0 || g_defaultHelpTokenId == 39 || g_defaultHelpTokenId == 44) && !SCEN_IsActiveRuntimeObjectReady())
                g_defaultHelpTokenId = GetDialogueMode() ? 43 : 50;
            if ((g_defaultHelpTokenId == 22 || g_defaultHelpTokenId == 37) && g_sceneId == 80)
                g_defaultHelpTokenId = 51;
            UI_HELPMapTrialToken();
        }
        break;
    case 1: {
        int32_t index;
        for (index = ((int16_t)(g_currentHelpIconState)); index < 20; ++index) {
            int16_t *surface = HelpSurface(index);
            if ((*surface) != -1) {
                ReleaseSpriteTexture((*surface));
                (*surface) = -1;
            }
        }
        g_currentHelpIconState = 0xffffU;
        { int32_t index = 0;
for (; index < 20; ++index) {
            int16_t length;
            const char *const text = kHelpPages[((int8_t)(g_defaultHelpTokenId))][index];
            length = ((int16_t)(((int32_t)(((float)(strlen(text))) / 2.0f - 1.0f))));
            {
const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
            g_helpPageSurfaces[index] =
                ((int16_t)(WIND_CreateTextSurface(control->windTask, text, kHelpTextWidths[length], 0xffffU, ((int16_t)(0xf000U)), 1, 0)));

}
}
}
        g_currentHelpIconState = 0;
        g_helpOverlayState = 3;
        g_helpIconFlags |= 0x80U;
        g_helpOnScreenCount = ((int8_t)(g_helpOnScreenCount + 1));
        break;
    }
    case 2:
        g_helpOnScreenCount = 0;
        g_helpOverlayState = 0;
        break;
    case 3:
        if (!(g_pauseActiveState & 2U) || (g_pauseActiveState & 0x20U)) {
            UI_HELPSelectFont(1);
            g_helpOverlayState = 4;
            g_helpRestoreFrames = 4;
            {
const MapControlData *const control = ((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)));
            SCNT_RestartSubtitleAllocation(control->scenarioTask);

}
}
        break;
    case 4:
        g_helpRestoreFrames = ((int8_t)(g_helpRestoreFrames - 1));
        if (g_helpRestoreFrames < 0) {
            g_helpOverlayState = 0;
            g_helpOnScreenCount = ((int8_t)(g_helpOnScreenCount - 1));
            if (g_helpOnScreenCount < 0)
                g_helpOnScreenCount = 0;
            g_helpIconFlags &= 0x7fU;
            g_defaultHelpTokenId = g_currentHelpTokenId;
        }
        break;
    case 5:
        g_helpOverlayState = 0;
        g_helpOnScreenCount = ((int8_t)(g_helpOnScreenCount + 1));
        break;
    case 7:
        g_helpOverlayState = 0;
        break;
    }
    if (g_helpTransitionCommand == 5) {
        g_helpClosing = 0;
        g_helpAlpha = 0;
        g_helpTransitionCommand = 0;
        g_helpOnScreenCount = ((int8_t)(g_helpOnScreenCount + 1));
    } else if (g_helpTransitionCommand == 7) {
        g_helpClosing = 1;
        g_helpAlpha = 255;
        g_helpTransitionCommand = 0;
    }
    if ((g_pauseActiveState & 0x22U) != 2U && ((int16_t)(g_currentHelpIconState)) >= 0 && g_helpOverlayState == 4 && ((int16_t)(g_currentHelpIconState)) < 20) {
        int32_t index;
        const int32_t first = ((int16_t)(g_currentHelpIconState));
        for (index = first; index < first + 5; ++index) {
            int16_t *surface = HelpSurface(index);
            if ((*surface) != -1) {
                ReleaseSpriteTexture((*surface));
                (*surface) = -1;
            }
        }
        g_currentHelpIconState = ((uint16_t)(g_currentHelpIconState + 5));
    }
    if ((g_helpIconFlags & 0x81U) == 1U) {
        if (!g_helpClosing) {
            g_helpAlpha = ((int16_t)(g_helpAlpha + ((int16_t)(g_helpAlphaStep))));
            if (g_helpAlpha > 255)
                g_helpAlpha = 255;
        } else {
            g_helpAlpha = ((int16_t)(g_helpAlpha - ((int16_t)(g_helpAlphaStep))));
            if (g_helpAlpha < 0) {
                g_helpAlpha = 0;
                g_helpOnScreenCount = ((int8_t)(g_helpOnScreenCount - 1));
                if (g_helpOnScreenCount < 0)
                    g_helpOnScreenCount = 0;
                g_helpIconFlags &= 0xfeU;
            }
        }
        ++g_helpAnimationFrame;
    }
    if (g_helpOnScreenCount) {
        if ((g_helpIconFlags & 1U) && ((g_helpButtonId != 4 && g_helpButtonId != 5) || g_helpOverlayState != 3))
            SubmitRenderCallback(UI_HELPDrawRetry, nullptr);
        else if (g_helpOverlayState == 3)
            SubmitRenderCallback(UI_HELPDrawPage, nullptr);
    }
}

void UI_HELPDrawMarkers() {
    ScreenSpaceFillParams marker;
    marker.scaledWidth = 10;
    marker.scaledHeight = 10;
    marker.positionScaleX = 1.0f;
    marker.positionScaleY = 1.0f;
    marker.angle = 0;
    marker.colour = 0xffff0000U;
    marker.maxExtent = 14.0f;
    if (g_defaultHelpTokenId == 51 || g_defaultHelpTokenId == 98) {
        marker.halfScreenX = g_defaultHelpTokenId == 51 ? 169.0f : 214.0f;
        marker.halfScreenY = kHelpRows[6] + 232.0f;
        DrawScreenSpaceFill(&marker);
        marker.halfScreenX += 24.0f;
        marker.halfScreenY = kHelpRows[7] + 232.0f;
        DrawScreenSpaceFill(&marker);
    } else {
        marker.halfScreenX = g_defaultHelpTokenId == 30 ? 319.5f : 343.5f;
        marker.halfScreenY = kHelpRows[6] + 244.0f;
        DrawScreenSpaceFill(&marker);
    }
}

#endif
#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "s1/ui_state_retail_dc.h"
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_JP)

static const char *helpPhrases[24] = {
    "0　戻る0",
    "0　もどる0",
    "0キャンセル0",
    "A00カメラ0縮小0ライト0拡大000字幕"
        "ＯＮC離すとＯＦＦ0000",
    "A修行方法を変える事ができます"
        "。0000選択0決定0C00",
    "Bしゅぎょうほうほうをかえられ"
        "ます。0000せんたく0けってい0C00",
    "Aダイヤルしたい番号に指先を合"
        "わせ、00　　を押してください。"
        "00電話をかけることができます。",
    "Bダイヤルしたい「ばんごう」に"
        "ゆびさきを0あわせ、0　　をおし"
        "てください。00でんわをかけるこ"
        "とができます。",
    "【カセット】A手に入れたカセッ"
        "トテープ",
    "【カセット】Bてにいれたカセッ"
        "トテープ",
    "【修行方法の変更・",
    "【しゅぎょうほうほう・",
    "技を重点的に練習します。00　　"
        "　",
    "わざを、じゅうてんてきにれんし"
        "ゅうします。00",
    "技は高い効果を得られます。0",
    "わざは、たかいこうかを、えられ"
        "ます",
    "Aここでは買い物ができます。00商"
        "品をロックオンして、00　　を押"
        "した後、00「買う／買わない」に"
        "答えてください。0",
    "Bここでは、かいものができます"
        "。00しょうひんを、ロックオンし"
        "て、00　　をおしたあと、00「かう"
        "／かわない」にこたえてくださ"
        "い。0",
    "0000左右で番号選択0ダイヤルを回す"
        "0C選択中の番号が0メモ帳0点滅表"
        "示します0",
    "0000さゆうで、0ダイヤルを0ばんご"
        "うえらぶ0まわす0まわすすうじが"
        "Cてんめつします0メモちょう0",
    "A棒グラフは、技の「熟練度」を"
        "表していま0す。0赤枠の技は、重"
        "点的に修行している技です0。0"
        "緑枠の技は、　　に登録されてい"
        "る技です0。""0コマンドは、涼が"
        "右向きのときのものです""0。""0",
    "Bぼうグラフは、わざの「じゅく"
        "れんど」で0す。0「あかわく」は"
        "、じゅうてんしゅぎょうわ0ざで"
        "す。0「みどりわく」は、とうろ"
        "くちゅうのわざ0です。0コマン"
        "ドは、りょうが、みぎむきじのも"
        "の""0です。""0",
    "ボタン：0000エキサイトＱＴＥがさ"
        "らにパワーアップ。00ハイスコア"
        "をぬりかえろ！0",
    "0000スカッとさわやか　コカ・コー"
        "ラ00Ａｌｗａｙｓ　Ｃｏｃａ−Ｃ"
        "ｏｌａ0",
};

static const char *helpPageText[121] = {
    "【フリークエスト】A00メモ帳0ズー"
        "ム0アイテム0見る000走る0アクシ"
        "ョン0歩くC止まる0",
    "【探索】A様々な物を調べること"
        "ができます。0000つかむ0縮小0開け"
        "る0拡大C次の対象に移る00次の対"
        "象に移る0",
    "【調べる】A品物を見回すことが"
        "できます。0000取る0縮小0戻す0拡大"
        "C見る00回転0",
    "【ＮＥＯダーツ】A矢を投げて、"
        "合計得点を競います。00腕の動き"
        "を見て、タイミング良く00ボタン"
        "を押してください。00１ゲーム１"
        "００円です。0000矢を投げる""0000ダー"
        "ツは、バラ戦争時、英国兵士によ"
        "って""00生み出された伝統ある室内"
        "競技です。""0",
    "【エキサイトＱＴＥ２】A表示さ"
        "れるアイコンに合わせて、00ボタ"
        "ンをすばやく押すんだ。00ミスは"
        "３回まで。ついてこれるかな？00"
        "１ゲーム１００円、即チャレンジ"
        "だ！""0000　使用するW",
    "【ビリヤード】A上から見ている"
        "状態で、00ある程度狙いを定めま"
        "す。00　　を押すと00覗きこむ状態"
        "になるので、00　　で微調整して"
        "ください。""00　　で前の状態に戻"
        "ります。""0000再度　　を押すと白"
        "玉を突きます。""00９番の玉をポケ"
        "ット（穴）に落とせば勝ち""0です"
        "。""0",
    "【ガチャガチャ】Aいろいろなア"
        "イテムがあります。00何が出るか"
        "は、お楽しみです。00１回１００"
        "円です。0000取る0縮小00拡大00見る0"
        "0回転0",
    "【ジュークボックス】A全１０曲"
        "の中から好きな曲を選べます。00"
        "あなた好みのＢＧＭをお楽しみく"
        "ださい。00１曲１００円です。00"
        "00曲の選択0見る""0000曲の決定0",
    "【電話】GS",
    "【公衆電話】G00１回の通話ごとに"
        "１０円かかります。S",
    "A00　記録：ここまでのゲーム進行"
        "を記録00　設定：システムの確認"
        "、変更00　寝る：体力回復00　修行"
        "：修行方法の確認、変更0000寝る"
        "、修行は２０：００以降0",
    "【記録】Aここまでのゲーム進行"
        "を記録できます。00記録しておけ"
        "るファイルは３つまでです。0000フ"
        "ァイル選択0決定0C",
    "【設定】Aシステムの確認、変更"
        "ができます。0000選択0　　決定000※"
        "こどもモードでは、00　声と字幕"
        "がゲームモードに固定されます"
        "。0",
    "【重点的な修行】U00選択0ズーム0"
        "決定0回転0技の解説00表示切り替"
        "え0戻る0",
    "【技伝授】A教えを頼りに、00技コ"
        "マンドを入力してください。00覚"
        "えた技は、フリーバトルで使え"
        "ます。0000コマンド0足技00投技0ヒン"
        "ト0手技00防御0",
    "【練習中】Aヘルプを抜けるか、"
        "一定時間を過ぎると00練習を続け"
        "るかどうか聞いてきます。0000走る"
        "0足技0歩く0投技0コマンド0手技"
        "00防御""0全技巻物を見る0",
    "【練習】Aここで、技の練習をす"
        "る事ができます。00ただし、人が"
        "いる時は練習できません。0000練習"
        "による熟練度の上昇は、00全技巻"
        "物の棒グラフに青色で示されま"
        "す。""0",
    "【システムウィンドウ】Aアイテ"
        "ムなどを見ることができます。00"
        "また、レジュームや、設定の変更"
        "ができます。0000カーソル移動0　"
        "　決定00　　戻る0",
    "【アイテム】A回転させて、見る"
        "ことができます。00拡大、縮小す"
        "ることもできます。0000縮小0戻る0"
        "拡大00回転0000　　　　：状況に応"
        "じて、使うことができ""0ます。""0",
    "【メモ帳】A物語の進行に必要な"
        "事柄が、00メモされていきます。"
        "0000ページめくり0戻る0初めのペー"
        "ジ00最新のページ0",
    "【フリーバトル】A00走る0足技0歩"
        "く0投技0コマンド0手技00防御0登録"
        "技0",
    "0",
    "【バイク】A00アクセル00ブレーキ0"
        "0ハンドル000000Ｒ．ＴＩＭＥ（残り"
        "タイム）が00０’００”になるま"
        "でに、00港にたどりついてくださ"
        "い。0",
    "【フォークリフト】A00前進0視点切"
        "り替え0後退00ハンドル0000マップ0"
        "0アイテム0フォークの上下000荷物"
        "は倉庫の白線内に置きます。0",
    "【時計】A正確な時を刻む　　　"
        "の腕時計です。0000ライト0戻る0",
    "【自動販売機】A好きな飲み物を"
        "選んでください。00一缶１００円"
        "です。0000飲み物の選択0買う0CX",
    "【懐中電灯】A暗闇を明るく照ら"
        "し出す懐中電灯です。00システム"
        "ウィンドウを開き、00もう一度使"
        "う（　　）と消灯します。0",
    "【ＱＴＥ　ＴＩＴＬＥ】A表示さ"
        "れるアイコンに合わせて、00ボタ"
        "ンをすばやく押すんだ。00ミスは"
        "３回まで。00１ゲーム１００円。"
        "0000　使用するボタン：""0000起き上が"
        "ってくる的をパンチで倒せ。""00さ"
        "あ、君もチャンピオンに挑戦だ！"
        """0",
    "【スロットマシン】A１００円で"
        "、コイン２０枚です。00あまった"
        "コインは、店を出る際に預かりま"
        "0す。0　ＢＥＴ　　　　　：　"
        "賭ける""00　ＣＯＩＮ　　　　：　"
        "賭ける""00　ＳＴＡＲＴ　　　：　"
        "スタート""00　ＰＡＹ　ＯＵＴ　："
        "　払い出し""0000選択""0決定""0コイン合"
        "計""0戻る""0",
    "【調べる】A見回し、調べる事が"
        "できます。0000つかむ0縮小0戻す0拡"
        "大C見る00見る0",
    "【旧倉庫街潜入】A警備員に見つ"
        "からずに、00第８倉庫を探して下"
        "さい。0000物陰や、曲がり角で　　"
        "を押せば、00隠れる事ができます"
        "。""0000倉庫の番号は、　　で確認"
        "することができ""0ます。""0",
    "K全技】E全技：全ての技を均等に"
        "練習します。00　　　練習によっ"
        "て得られる効果も、00　　　均等"
        "に振り分けられます。0",
    "K手技】E手技：手M足技、投技に比"
        "べ、00　　　手O",
    "K足技】E足技：足M手技、投技に比"
        "べ、00　　　足O",
    "K投技】E投技：投M手技、足技に比"
        "べ、00　　　投O",
    "【ＱＴＥ】A中央にアイコンが表"
        "示されます。00アイコンに合わせ"
        "、00表示中にボタンをすばやく押"
        "してください0。　000　使用するボ"
        "タン：""000000ＱＴＥとは、""00クイック"
        "・タイマー・イベントの略です"
        "。""0",
    "【ＡＳ：アクション・セレクター"
        "】A選択したい項目に対応する00"
        "方向ボタンを押してください。00"
        "00選択決定0表示切り替え000　　　"
        "で表示文字が切り替えられます。"
        """00漢字の読み方を知りたい時は、"
        """00　か　を押してください。""0",
    "【ゲームセンター】Aゲーム機の"
        "前で　　を押すと、00そのゲーム"
        "で遊ぶことができます。00それぞ"
        "れ、１ゲーム１００円です。0000ゲ"
        "ームをする0",
    "【会話】A会話できる場所では、"
        "00右下に　　アイコンが表示され"
        "ます。0000会話0スキップ0",
    "【玲莎花】D純粋で素朴、00そして"
        "深い優しさを持った不思議な少"
        "女。0",
    "【芭月涼】D父、巌の創出した芭"
        "月流柔術。00その技と心を受け継"
        "いだ少年。0",
    "【紅秀瑛】D中国の伝統文化を愛"
        "する女性。00瞳に宿した憂いは何"
        "を物語るのか。0",
    "【マーク・キンバリー】Dフォー"
        "クリフトの運転手。00港で働く、"
        "気のいい男。0",
    "【会話】A会話できる場所では、"
        "00右下に　　アイコンが表示され"
        "ます。0000会話0",
    "【旧倉庫街潜入】A第８倉庫を探"
        "して下さい。0000物陰や、曲がり角"
        "で　　を押せば、00隠れる事がで"
        "きます。0000倉庫の番号は、　　"
        "で確認することができ0、　""0確認"
        "した番号は地図に書きこまれま"
        "す。""0000　　で地図を見ることがで"
        "きます。""0",
    "Aベッドの前で　　を押すことで"
        "、00記録、設定を呼び出すことが"
        "できます。00（寝る、修行は２０"
        "：００以降）0000涼は夜になると、"
        """00眠るためにここへ帰ってきます"
        "。""0",
    "A物に対し、　　でズームすると"
        "、00視点が合う物があります。00そ"
        "の時　　を押すと、00つかむ、開"
        "ける、などができます。00いろい"
        "ろな物を調べてみてください。"
        "0",
    "【ダーツセブン】A１ゲーム１０"
        "０円です。　　で矢を投げま0す"
        "。0１２０点を越えると２ｎｄス"
        "テージに、00２ｎｄステージで２"
        "４０点を越えると、00３ｒｄステ"
        "ージに進めます。""0000　中央の赤丸"
        "　　：５０点""00　中央の周囲　　"
        "：２５点""00　外側赤緑ライン：２"
        "倍""00　内側赤緑ライン：３倍""0",
    "【チャイ】D闇に潜む、獣のよう"
        "な目。00その生い立ちを知る者は"
        "ない。0",
    "【大石敬三】D深い知識を持つ、"
        "骨董屋の主人。00経験に裏付けら"
        "れた言葉は、何を語るのか0。　"
        "0",
    "【原崎望】Dあかるく、自由な性"
        "格の中に、強い意思を持つ。00澄"
        "んだ瞳は、何を見つめるのか。0",
    "【全技巻物】U00選択0ズーム0技の"
        "登録0回転0技の解説00表示切り替"
        "え0戻る0",
    "【スペースハリアー】A敵弾を避"
        "けて、00ショットで敵を倒してく"
        "ださい。0000　　　　　　　　移動"
        "00　　　　　　　　ショット0000タ"
        "イトル画面で　　を押せば、""00や"
        "める事ができます。""00残ったクレ"
        "ジットは返金されます。""0",
    "【ハングオン】Aバイクを操作し"
        "て、制限時間内に00チェックポイ"
        "ントを通過してください。0000ハン"
        "ドル0アクセル00ブレーキ000タイト"
        "ル画面で　　を押せば、""00やめる"
        "事ができます。""00残ったクレジッ"
        "トは返金されます。""0",
    "【占い】A水晶玉を使った占いで"
        "す。00１回３００円です。0000　幸"
        "運の鍵：ゲーム進行のカギを占い"
        "ます0。　0　運命の糸：涼の未"
        "来を占います。""00　勝利の扉：ラ"
        "ッキーナンバーを占います""0。　"
        "0",
    "【組手】A修得した技を、試すこ"
        "とができます。0000走る0足技0歩く"
        "0投技0コマンド0手技00防御0登録技"
        "0",
    "Q000自動販売機で手に入れた00当たり"
        "缶を、レジで使うか、00シェンム"
        "ー商品を購入すると、00くじが引"
        "けます。0",
    "Q",
    "【景品選択】A欲しい景品を選ん"
        "でください。0000選択0決定0",
    "【自動販売機】Aおすすめの飲み"
        "物を選んであげてください。00一"
        "缶１００円です。0000飲み物の選択"
        "0買う000X",
    "【全技巻物】Aここに記されてい"
        "るのは、涼が右向きで、00相手が"
        "右にいる場合のコマンドです。00"
        "涼の向きが逆の場合は、コマンド"
        "も逆にな0ります。0緑枠の技は"
        "、　　に登録中の技です。""0000選択"
        """0涼のズーム""0技の解説""0涼の回転"
        """000表示の切り替え""0戻る""0",
    "【コレクション】A手に入れたコ"
        "レクションアイテムを00見ること"
        "ができます。00コレクションが８"
        "５個以上になった場合は0、　0　"
        "　　　でウィンドウを切り替え"
        "できます""0。　""000カーソル移動""0　"
        "　見る""0000　　戻る""0",
    "Iを00見ることができます。0000カー"
        "ソル移動0　　見る0000　　戻る0",
    "【バス停】Aバスが停車している"
        "時に、00　　を押すと乗ることが"
        "できます。00運賃は１６０円です"
        "。0000バスに乗る0",
    "Iの00音楽を聴くことができます。"
        "0000カーソル移動0　　聴く0000　　"
        "戻る0",
    "【フリークエスト】B00メモちょう"
        "0ズーム0アイテム0みる000はしる"
        "0アクション0あるくCとまる0",
    "【たんさく】Bいろいろ、しらべ"
        "ることができます。0000つかむ0し"
        "ゅくしょう0あける0かくだいCつ"
        "ぎにうつる00つぎにうつる0",
    "【しらべる】Bしなものを、みま"
        "わすことができます。0000とる0し"
        "ゅくしょう0もどす0かくだいCみ"
        "る00かいてん0",
    "【しらべる】Bみまわし、しらべ"
        "ることができます。0000つかむ0し"
        "ゅくしょう0もどす0かくだいCみ"
        "る00みる0",
    "【ＮＥＯダーツ】Bやをなげて、"
        "「ごうけいとくてん」をきそいま"
        "す。00うでのうごきをみて、タイ"
        "ミングよく00ボタンをおしてくだ"
        "さい。""00１ゲーム１００えんです"
        "。""0000やをなげる""0000ダーツは、イギ"
        "リスのへいたいが""00かんがえた、"
        "しつないきょうぎです。""0",
    "【エキサイトＱＴＥ２】Bひょう"
        "じされるアイコンにあわせて、00"
        "ボタンをすばやくおすんだ。00ミ"
        "スは３かいまで。ついてこれるか"
        "な？""00１ゲーム１００えん、すぐ"
        "チャレンジだ！""0000　つかうW",
    "【ビリヤード】Bうえから、みて"
        "いるじょうたいで、00あるていど"
        "、ねらいをさだめます。00　　を"
        "おすと、00のぞきこむじょうたい"
        "になるので、""00　　で、びちょう"
        "せいしてください。""00　　でまえ"
        "のじょうたいにもどります。""0000さ"
        "いど　　で、しろいたまをつき"
        "ます。""00９ばんのたまを、あなに"
        "おとせばかちです""0。""0",
    "【ガチャガチャ】Bいろいろなア"
        "イテムがあります。00なにがでる"
        "かは、おたのしみ。00１かい１０"
        "０えんです。0000とる0しゅくしょ"
        "う00かくだい00みる""00かいてん""0",
    "【ジュークボックス】Bぜん「１"
        "０きょく」のなかから、00すきな"
        "きょくをえらべます。00あなたご"
        "のみのＢＧＭをおたのしみくださ"
        "い。""00１きょく、１００えんです"
        "。""0000きょくの""0みる""0せんたく""000き"
        "ょくの""00けってい""0",
    "【ＱＴＥ　ＴＩＴＬＥ】Bひょう"
        "じされるアイコンにあわせて、00"
        "ボタンをすばやくおすんだ。00ミ"
        "スは３かいまで。00１ゲーム１０"
        "０えん。""0000　つかうボタン：""0000お"
        "きあがってくるまとをパンチでた"
        "おせ。""00きみもチャンピオンにち"
        "ょうせんだ！""0",
    "【スロットマシン】B１００えん"
        "で、コイン２０まいです。00コイ"
        "ンは、みせをでるとき、あずかっ"
        "てく0れます。0　ＢＥＴ　　　"
        "　　　：　かける00　ＣＯＩＮ　"
        "　　　　：　かける""00　ＳＴＡＲ"
        "Ｔ　　　　：　スタート""00　ＰＡ"
        "Ｙ　ＯＵＴ　　：　はらいだし""00"
        "00せんたく""0けってい""0コインごうけ"
        "い""0もどる""0",
    "【でんわ】HT",
    "【こうしゅうでんわ】H00つかうと"
        "１０えんかかります。T",
    "B00　きろく　　：ここまでの00　　"
        "　　　　　ゲームしんこうをき"
        "ろく00　せってい　：システムの"
        "かくにん、へんこう00　ねる　　"
        "　：たいりょくかいふく""00　しゅ"
        "ぎょう：しゅぎょうほうほうの""00"
        "　　　　　　　かくにん、へんこ"
        "う""0000ねる、しゅぎょうは２０："
        "００いこう""0",
    "Lぜんわざ】Fすべて、きんとうに"
        "れんしゅうします。00れんしゅう"
        "によって、えられるこうかも、00"
        "きんとうにふりわけられます。0",
    "Lてわざ】FてNあしわざ、なげわざ"
        "にくらべ、00てP。0",
    "Lあしわざ】FあしNてわざ、なげわ"
        "ざにくらべ、00あしP0。　0",
    "Lなげわざ】FなげNてわざ、あしわ"
        "ざにくらべ、00なげP0。　0",
    "【わざでんじゅ】Bおしえをたよ"
        "りに、00わざコマンドを、にゅう"
        "りょくしてください。00おぼえた"
        "わざは、フリーバトルでつかえま"
        "す。0000コマンド0あしわざ00なげ"
        "わざ""0ヒント""0てわざ""00ぼうぎょ""0",
    "【れんしゅうちゅう】Bヘルプを"
        "ぬけるか、じかんがたつと、00れ"
        "んしゅうをつづけるか、きいてき"
        "ます。0000はしる0あしわざ0あるく"
        "0なげわざ0コマンド0てわざ00ぼ"
        "うぎょ""0まきものをみる""0",
    "【れんしゅう】Bここで、わざの"
        "れんしゅうを00することができま"
        "す。00ただし、ひとがいるときは"
        "00れんしゅうできません。0000れんし"
        "ゅうによる「じゅくれんど」の"
        "00じょうしょうは「ぜんわざまき"
        "もの」の""00ぼうグラフに、あおい"
        "ろでしめされます。""0",
    "【システムウィンドウ】Bアイテ"
        "ムなどを、みることができます。"
        "00また、レジュームや、00せって"
        "いのへんこうが、できます。0000カ"
        "ーソルいどう""0　　けってい""00　"
        "　もどる""0",
    "【アイテム】Bかいてんさせて、"
        "みることができます。00かくだい"
        "、しゅくしょうすることもできま"
        "す。0000しゅくしょう0もどる0かく"
        "だい00かいてん""0000　　　　：じょ"
        "うきょうにおうじて、""00　　　　"
        "　つかうことができます。""0",
    "【メモちょう】Bものがたりのし"
        "んこうに、00ひつようなことがら"
        "が、00メモされていきます。0000ペ"
        "ージめくり0もどる0はじめのペー"
        "ジ""00さいしんのページ0",
    "【フリーバトル】B00はしる0あしわ"
        "ざ0あるく0なげわざ0コマンド0て"
        "わざ00ぼうぎょ0とうろくわざ0",
    "【ＱＴＥ】Bちゅうおうに、アイ"
        "コンがひょうじされま0す。0アイ"
        "コンにあわせ、ひょうじちゅう"
        "に、00ボタンを、すばやくおして"
        "ください。""0000　つかうボタン：""0000"
        "ＱＴＥとは、""00クイック・タイマ"
        "ー・イベントのりゃくで""0す。""0",
    "【バイク】B00アクセル00ブレーキ0"
        "0ハンドル000000Ｒ．ＴＩＭＥ（のこ"
        "りタイム）が00０’００”になる"
        "までに、00みなとにたどりついて"
        "ください。0",
    "【フォークリフト】B00ぜんしん0し"
        "てんきりかえ0こうたい00ハンド"
        "ル0000マップ0フォークの0アイテム"
        "0あげさげ000にもつは、そうこの「"
        "はくせん」ないにお""0きます。""0",
    "【とけい】Bせいかくなときをき"
        "ざむ、00　　　のうでどけいです"
        "。0000ライト0もどる0",
    "【じどうはんばいき】Bすきな、"
        "のみものをえらんでください。00"
        "ひとかん１００えんです。0000のみ"
        "ものを0かう0えらぶCX",
    "【かいちゅうでんとう】Bくらや"
        "みを、あかるくてらしだす00かい"
        "ちゅうでんとうです。00システム"
        "ウィンドウをひらき、00もういち"
        "どつかう（　　）ときえます。0",
    "【きゅうそうこがいせんにゅう】"
        "Bけいびいんに、みつからずに、"
        "00「だい８そうこ」を、さがして"
        "ください。0000ものかげや、まが"
        "りかどで　　をおせば、00かくれ"
        "ることができます。""0000そうこのば"
        "んごうは、""00　　でかくにんする"
        "ことができます。""0",
    "【ＡＳ：アクション・セレクター"
        "】Bせんたくしたいこうもくに、"
        "たいおうする00ほうこうボタンを"
        "、おしてください。0000えらんで"
        "きめる0もじのきりかえ""000どんな「"
        "かんじ」か、しりたいときは""00　"
        "か　をおしてください。""00ひょう"
        "じされているもじが、""00きりかわ"
        "ります。""0",
    "【ゲームセンター】Bゲームきの"
        "まえで　　をおすと、00そのゲー"
        "ムであそぶことができます。00そ"
        "れぞれ、１ゲーム１００えんです"
        "。0000ゲームをする0",
    "【かいわ】Bかいわできるばしょ"
        "では、00みぎしたに　　アイコン"
        "が00ひょうじされます。0000かいわ"
        "0スキップ0",
    "【かいわ】Bかいわできるばしょ"
        "では、00みぎしたに　　アイコン"
        "が00ひょうじされます。0000かいわ"
        "0",
    "【きゅうそうこがいせんにゅう】"
        "B「だい８そうこ」をさがしてく"
        "ださい。0000ものかげや、まがり"
        "かどで　　をおせば、00かくれる"
        "ことができます。""0000そうこのばん"
        "ごうは、""00　　で、かくにんする"
        "ことができ、""00かくにんしたばん"
        "ごうは、ちずにかきこま""0れます"
        "。""0　　でちずをみることができ"
        "ます。""0",
    "Bベッドのまえで　　をおすこと"
        "で、00きろく、せっていをよびだ"
        "すことができま0す。0（ねる、し"
        "ゅぎょうは２０：００いこう）"
        "0000りょうはよるになると、""00ねるた"
        "めに、ここへかえってきます。"
        "0",
    "Bものにたいし、　　でズームす"
        "ると、00してんが、あうものがあ"
        "ります。00そのとき　　をおすと"
        "、00つかむ、あける、などができ"
        "ます。""00いろいろなものを、しら"
        "べてみてください。""0",
    "【ダーツセブン】B１ゲーム１０"
        "０えんです。　　で、やをな0げ"
        "ます。0１２０てんをこえると２"
        "ｎｄステージに、00２ｎｄステー"
        "ジで２４０てんをこえると、00３"
        "ｒｄステージにすすめます。""0000　"
        "ちゅうおうのあかまる　　：５"
        "０てん""00　ちゅうおうのしゅうい"
        "　　：２５てん""00　そとがわあか"
        "みどりライン：２ばい""00　うちが"
        "わあかみどりライン：３ばい""0",
    "【きろく】Bここまでのゲームし"
        "んこうをきろくできま0す。0きろ"
        "くしておけるファイルは３つま"
        "でです。0000ファイルを0けってい0"
        "えらぶC",
    "【ぜんわざまきもの】V00せんたく"
        "0ズーム0わざのとうろく0かいてん"
        "0わざのかいせつ00もじのきりか"
        "え0もどる0",
    "【スペースハリアー】Bてきのた"
        "まをよけて、00ショットで、てき"
        "をたおしてください。0000　　　　"
        "　　　　いどう00　　　　　　　"
        "　ショット""0000タイトルがめんで"
        "　　をおせば、""00やめることがで"
        "きます。""00のこったクレジットは"
        "、へんきんされます""0。　""0",
    "【ハングオン】Bバイクをそうさ"
        "して、せいげんじかんないに00チ"
        "ェックポイントをつうかしてくだ"
        "さい。0000ハンドル0アクセル00ブ"
        "レーキ""000タイトルがめんで　　を"
        "おせば、""00やめることができます"
        "。""00のこったクレジットは、へん"
        "きんされます""0。　""0",
    "【うらない】B「すいしょうだま"
        "」をつかったうらないで0す。0１"
        "かい３００えんです。0000　こう"
        "うんのかぎ　：ゲームしんこうの"
        """00　　　　　　　　　　カギをう"
        "らないます""0。　""0　うんめいの"
        "いと　：りょうのみらいを""00　　"
        "　　　　　　　　うらないます。"
        """00　しょうりのとびら：ラッキー"
        "ナンバーを""00　　　　　　　　　"
        "　うらないます。""0",
    "【くみて】Bしゅうとくしたわざ"
        "を、00ためすことができます。0000"
        "はしる0あしわざ0あるく0なげわ"
        "ざ0コマンド0てわざ00ぼうぎょ0と"
        "うろくわざ0",
    "R000じどうはんばいきでてにいれた"
        "00「あたりカン」を、レジでつか"
        "うか、00「シェンムーしょうひん"
        "」をこうにゅうすると、00くじが"
        "ひけます。0",
    "R",
    "【けいひんせんたく】Bほしい「"
        "けいひん」を、えらんでください"
        "。0000せんたく0けってい0",
    "【じどうはんばいき】Bおすすめ"
        "の、のみものをえらんであげてく"
        "ださい。00ひとかん１００えんで"
        "す。0000のみものを0かう0えらぶ00"
        "X",
    "【じゅうてんてきなしゅぎょう】"
        "V00せんたく0ズーム0けってい0かい"
        "てん0わざのかいせつ00もじのき"
        "りかえ0もどる0",
    "【せってい】Bシステムのかくに"
        "ん、へんこうができます0。　000せ"
        "んたく0　　けってい000※こども"
        "モードでは、00　こえとじまくが"
        "00　ゲームモードにこていされま"
        "す。""0",
    "【コレクション】Bてにいれたコ"
        "レクションアイテムを00みること"
        "ができます。00コレクションが「"
        "８５こ」いじょうになる0と、0　"
        "　　　でウィンドウを、きりか"
        "えできま""0す。""000カーソルいどう""0"
        "　　みる""0000　　もどる""0",
    "Jを00みることができます。0000カー"
        "ソルいどう0　　みる0000　　もど"
        "る0",
    "【バスてい】Bバスが、とまって"
        "いるときに、00　　をおすと、の"
        "ることができます。00うんちんは"
        "１６０えんです。0000バスにのる0",
    "Jの00おんがくを、きくことができ"
        "ます。0000カーソルいどう0　　き"
        "く0000　　もどる0",
};

#else
#include "s1/ui_help_text_dc.h"
#endif
#include "s1/texture_loader_dc.h"
#include "s1/ui_sprite_data_retail_dc.h"
#include "platform/dc/ninja_dc.h"
#include "s1/initialization_dc.h"
#include "s1/render_callbacks_dc.h"
#include "s1/subtitles_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/moves_state_retail_dc.h"
#include "s1/task/paus_dc.h"
#include "s1/task/scen/retail_dc.h"
#include "s1/task/srch_dc.h"
#include "s1/task/wind_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/font_dc.h"
#include <mathf.h>
#include <string.h>

#if defined(SHENMUE_S1_SHC)
static ScreenSpaceParams helpPage;
static int16_t helpSurfaces[20];
static int16_t helpLengths[20];
#if defined(SHENMUE_TARGET_S1_DC_JP)
static char helpText[52];
static char *helpTextCursor;
static int16_t *helpSurfaceCursor;
static int16_t *helpLengthCursor;
#else

static int16_t helpTabs[21];
#if defined(SHENMUE_TARGET_S1_DC_EU) || defined(SHENMUE_TARGET_S1_DC_PASSPORT)
static char helpText[82];
#else
static char helpText[40];
#endif
static int8_t helpLine;
static int8_t helpColumn;
static int8_t helpLength;
static HelpTextIcon helpIcons[10];
static int16_t helpIconCount;
static int8_t helpColumnOffset;
#endif
static int32_t helpTextWidth;
static int32_t helpRunLength;
static ScreenSpaceParams helpButton;
#else
HelpTextWork g_helpTextWork = SHEN_ZERO;
#define helpPage (g_helpTextWork.page)
#define helpSurfaces (g_helpTextWork.surfaces)
#define helpLengths (g_helpTextWork.lengths)
#define helpTabs (g_helpTextWork.tabs)
#define helpText (g_helpTextWork.text)
#define helpLine (g_helpTextWork.line)
#define helpColumn (g_helpTextWork.column)
#define helpLength (g_helpTextWork.length)
#define helpIcons (g_helpTextWork.icons)
#define helpIconCount (g_helpTextWork.iconCount)
#define helpColumnOffset (g_helpTextWork.columnOffset)
#define helpTextWidth (g_helpTextWork.textWidth)
#define helpRunLength (g_helpTextWork.runLength)
#define helpButton (g_helpTextWork.button)
#endif

uint8_t g_helpClosing = 0;
uint8_t g_helpOverlayState = 0;
uint8_t g_helpOverlayPageToken = 0;
int8_t g_helpOnScreenCount = 0;
int8_t g_helpRestoreFrames = 0;
int16_t g_helpAlpha = 0;
int16_t g_helpRetryFrames = 0;
int16_t g_helpRetryChoice = 0;
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_JP)
static const int16_t helpRunWidths[23] = {
    64, 64, 128, 128, 256, 256, 256, 256, 256, 512, 512, 512, 512, 512, 512, 512, 512, 512, 512, 1024, 1024, 1024, 1024};
static void MapJapaneseHelpToken(void);
#else
static constexpr int16_t helpRunWidths[40] = {64, 64, 64, 64, 128, 128, 128, 128, 128, 256, 256, 256, 256, 256, 256, 256, 256, 256, 512, 512, 512, 512, 512,
    512, 512, 512, 512, 512, 512, 512, 512, 512, 512, 512, 512, 512, 1024, 1024, 0, 0};
static constexpr int8_t helpColumnOffsets[4] = {0, 22, 36, 32};

#if defined(SHENMUE_S1_SHC) && (defined(SHENMUE_TARGET_S1_DC_EU) || defined(SHENMUE_TARGET_S1_DC_PASSPORT))
#include "s1/task/scnt_dialogue_dc.h"
#define HELP_MULTIBYTE
#else
#include "s1/ui_help_format_dc.inc"
#endif
#endif

static int32_t helpMaxTextWidth = 0;
static constexpr int16_t helpButtonIcons[11] = {298, 293, 264, 265, 268, 269, 296, 297, 294, 300, 301};
static constexpr uint32_t helpButtonColours[11] = {
    0xff0f0f0fU, 0xff0f0f0fU, 0xff3f0000U, 0xff00003fU, 0xff3f3f00U, 0xff003f00U, 0xbf000000U, 0xbf000000U, 0xff0f0f0fU, 0xff000000U, 0xff000000U};
#if defined(SHENMUE_S1_SHC)
static constexpr float helpFrameLeftY[10] = {56, 96, 136, 176, 216, 256, 296, 336, 376, 416};
static constexpr float helpFrameRightY[10] = {75, 115, 155, 195, 235, 275, 315, 355, 395, 320};
#else
static constexpr float helpFrameY[2][10] = {{56, 96, 136, 176, 216, 256, 296, 336, 376, 416}, {75, 115, 155, 195, 235, 275, 315, 355, 395, 320}};
#endif
static constexpr float helpFrameX[4] = {320, 165, 475, 210};
static constexpr int16_t helpFrameHeights[9] = {46, 86, 126, 166, 206, 246, 286, 326, 366};
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_JP)
static constexpr int16_t helpFrameWidths[3] = {580, 290, 380};
#else
static constexpr int16_t helpFrameWidths[3] = {600, 290, 380};
#endif
static constexpr uint32_t helpFrameColours[4] = {0x3b8c0000U, 0x3b00008cU, 0x3b008c00U, 0x3b8c8c00U};
static constexpr uint32_t helpBorderColours[4] = {0xffc04040U, 0xff4040c0U, 0xff40c040U, 0xffc0c040U};

static void DrawHelpFrame(int8_t side, int8_t colour, int8_t column, int8_t line, int8_t width, int8_t height);
static void DrawHelpMarker(int8_t line, float x, float y);

#if SHENMUE_IS_S1
void UI_NoOp_0() {
}
#endif

#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
void UI_NoOp_8() {
}
#endif

static bool HelpMenuBlocked() {
    const uint8_t state = g_wzogTraining.menuState;
    return state == 3 || state == 4 || state == 5 || state == 6 || state == 7 || state == 9;
}

static void SelectHelpFont(uint8_t restore) {
    switch (((int8_t)(g_currentHelpTokenId))) {
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_JP)
    case 88:
#endif
    case 19: {
        Task *task = g_mapControlTask;
        if (restore)
            WIND_SelectTextFont(((const MapControlData *)(HLib_GetTaskDataForTask(task)))->windTask, 0);
        else
            WIND_SelectTextFont(((const MapControlData *)(HLib_GetTaskDataForTask(task)))->windTask, 1);
        break;
    }
    case 10:
    case 13:
    case 31:
    case 32:
    case 33:
    case 34:
    case 51:
    case 60:
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_JP)
    case 78:
    case 79:
    case 80:
    case 81:
    case 82:
    case 106:
    case 115:
#endif
        if (restore)
            LoadFont("WAZA.FON");
        else
            LoadFont("DC_KANJI.FON");
        break;
    default:
        LoadFont("DC_KANJI.FON");
        WIND_SelectTextFont(((const MapControlData *)(HLib_GetTaskDataForTask(g_mapControlTask)))->windTask, 1);
        break;
    }
}

static int16_t *HelpSurface(int32_t index) {
    return &helpSurfaces[index];
}

void Queue_HP_SetUpHelpIcon() {
    int8_t surfaceIndex;
    int16_t *surface;
    g_helpClosing = 0;
    g_helpOverlayState = 0;
    g_helpTransitionCommand = 0;
    g_helpOverlayPageToken = 0;
    g_defaultHelpTokenId = 0;
    g_currentHelpTokenId = 0;
    g_helpButtonId = 0;
    g_helpOnScreenCount = 0;
    g_helpRestoreFrames = 0;
    g_helpIconFlags = 0;
    g_helpTransitionPending = 0;
    surface = helpSurfaces;
    for (surfaceIndex = 0; surfaceIndex < (int32_t)(sizeof(helpSurfaces) / sizeof(helpSurfaces[0])); ++surfaceIndex)
        *surface++ = -1;
    HLib_EnqueueTaskWithoutParameter(UI_HELPInitCallback, 15, 0);
    g_helpRetryId = 127;
    g_helpRetryFrames = 0;
    g_helpRetryChoice = 0;
    g_helpRetryPromptRequested = 0;
}

void UI_HELPInitCallback(TaskData *unused0) {
    ScreenSpaceParams *button;
    ScreenSpaceParams *page = &(helpPage);
    page->flags14 = 0;
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_JP)
    page->halfScreenX = 328.0f;
#endif
    page->scaledWidth = 1024;
    page->scaledHeight = 32;
    page->positionScaleX = page->positionScaleY = 1.0f;
    page->angle = 0;
    page->depthOrScale = 15.0f;
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_JP)
    page->alignmentType = 5;
#else
    page->alignmentType = 4;
#endif
    button = &(helpButton);
    button->pvrSurfaceIndex = helpButtonIcons[0];
    button->flags14 = 0;
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_JP)
    button->halfScreenX = 96.0f;
#endif
    button->scaledWidth = button->scaledHeight = 32;
    button->positionScaleX = button->positionScaleY = 1.2f;
    button->angle = 0;
    button->depthOrScale = 16.0f;
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_JP)
    button->alignmentType = 5;
#else
    button->alignmentType = 4;
#endif
    HLib_SetCurrentTaskMainCallback(UI_HELPCallback);
}

void UI_HELPCallback(TaskData *unused0) {
    switch (g_helpOverlayState) {
    case 0:
        if (!HelpMenuBlocked() && (!(g_helpIconFlags & 1U) || g_helpButtonId == 4 || g_helpButtonId == 5) && (g_pauseActiveState & 2U)) {
#if !defined(SHENMUE_S1_SHC) || !defined(SHENMUE_TARGET_S1_DC_JP)
            uint8_t *count;
#endif
            SelectHelpFont(0);
            g_helpOverlayState = 1;
            g_defaultHelpTokenId = g_currentHelpTokenId;
            if ((g_currentHelpTokenId == 0 || g_currentHelpTokenId == 37 || g_currentHelpTokenId == 45 || g_currentHelpTokenId == 46) &&
                SCEN_IsHelpConversationAvailable())
                g_currentHelpTokenId = GetDialogueMode() ? 38 : 43;
            if (g_currentHelpTokenId == 21)
                g_currentHelpTokenId = 35;
            if (g_currentHelpTokenId != 36 && ((g_scenarioFunctionWork->u.flagBytes[1] & 0x40U) || SRCH_ExecuteCommand(6)))
                g_currentHelpTokenId = GetDialogueMode() ? 38 : 43;
            if (((int8_t)(g_currentHelpTokenId)) < 0 || g_currentHelpTokenId >= 65)
                g_currentHelpTokenId = 21;
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_JP)
            MapJapaneseHelpToken();
#else
            count = &(g_playerStats.pages.helpCounts[g_currentHelpTokenId]);
            if (++(*count) == 0)
                --(*count);
#endif
            g_helpOverlayPageToken = g_currentHelpTokenId;
        }
        break;
    case 1: {
        int32_t index;
        KMUINT32 total, largest;
        for (index = ((int16_t)(g_currentHelpIconState)); index < 20; ++index) {
            int16_t *surface = HelpSurface(index);
            if (*surface == -1)
                continue;
            ReleaseSpriteTexture((*surface));
            (*surface) = -1;
        }
        helpRunLength = 0;
        helpTextWidth = 0;
        UI_HELPMeasureText(helpPageText[g_helpOverlayPageToken]);
        if (helpMaxTextWidth < helpTextWidth)
            helpMaxTextWidth = helpTextWidth;
        kmGetFreeTextureMem(&total, &largest);
        if (largest && largest < ((uint32_t)(helpTextWidth)) * 32U)
            g_helpOverlayPageToken = 21;
        g_currentHelpIconState = 0xffff;
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_JP)
        helpTextCursor = helpText;
        helpSurfaceCursor = helpSurfaces;
        helpLengthCursor = helpLengths;
#else
        helpLengths[0] = 0;
        helpLength = helpColumn = helpLine = 0;
        helpIconCount = 0;
        helpColumnOffset = helpColumnOffsets[0];
#endif
        UI_HELPFormatText(helpPageText[g_helpOverlayPageToken]);
        g_currentHelpIconState = 0;
        g_helpOverlayState = 3;
        g_helpIconFlags |= 0x80U;
        g_helpOnScreenCount = ((int8_t)(g_helpOnScreenCount + 1));
        break;
    }
    case 2:
        g_helpOnScreenCount = 0;
        g_helpOverlayState = 0;
        break;
    case 3:
        SEQ_Cleanup();
        if (!(g_pauseActiveState & 2U) || (g_pauseActiveState & 0x20U)) {
            SelectHelpFont(1);
            g_helpOverlayState = 4;
            g_helpRestoreFrames = 4;
        }
        break;
    case 4:
        g_helpRestoreFrames = ((int8_t)(g_helpRestoreFrames - 1));
        if (g_helpRestoreFrames < 0) {
            g_helpOverlayState = 0;
            g_helpOnScreenCount = ((int8_t)(g_helpOnScreenCount - 1));
            if (g_helpOnScreenCount < 0)
                g_helpOnScreenCount = 0;
            g_helpIconFlags &= 0x7fU;
            g_currentHelpTokenId = g_defaultHelpTokenId;
        }
        break;
    case 5:
        g_helpOverlayState = 0;
        g_helpOnScreenCount = ((int8_t)(g_helpOnScreenCount + 1));
        break;
    case 7:
        g_helpOverlayState = 0;
        break;
    }
    if (g_helpTransitionCommand == 5) {
        g_helpClosing = 0;
        g_helpAlpha = 0;
        g_helpTransitionCommand = 0;
        g_helpOnScreenCount = ((int8_t)(g_helpOnScreenCount + 1));
    } else if (g_helpTransitionCommand == 7) {
        g_helpClosing = 1;
        g_helpAlpha = 255;
        g_helpTransitionCommand = 0;
    }
    if ((g_pauseActiveState & 0x22U) != 2U && ((int16_t)(g_currentHelpIconState)) >= 0 && g_helpOverlayState == 4 && ((int16_t)(g_currentHelpIconState)) < 20) {
        int32_t index;
        const int16_t first = ((int16_t)(g_currentHelpIconState));
        for (index = first; index < first + 5; ++index) {
            int16_t *surface = HelpSurface(index);
            if ((*surface) != -1) {
                ReleaseSpriteTexture((*surface));
                (*surface) = -1;
            }
        }
        g_currentHelpIconState = ((uint16_t)(g_currentHelpIconState + 5));
    }
    if ((g_helpIconFlags & 0x81U) == 1U) {
        if (!g_helpClosing) {
            g_helpAlpha = ((int16_t)(g_helpAlpha + ((int16_t)(g_helpAlphaStep))));
            if (g_helpAlpha > 255)
                g_helpAlpha = 255;
        } else {
            g_helpAlpha = ((int16_t)(g_helpAlpha - ((int16_t)(g_helpAlphaStep))));
            if (g_helpAlpha < 0) {
                g_helpAlpha = 0;
                g_helpOnScreenCount = ((int8_t)(g_helpOnScreenCount - 1));
                if (g_helpOnScreenCount < 0)
                    g_helpOnScreenCount = 0;
                g_helpIconFlags &= 0xfeU;
                g_helpRetryPromptRequested = 0;
            }
        }
        ++g_helpTransitionPending;
    }
    if (g_helpOnScreenCount) {
        if ((g_helpIconFlags & 1U) && ((g_helpButtonId != 4 && g_helpButtonId != 5) || g_helpOverlayState != 3))
            SubmitRenderCallback(UI_HELPDrawRetry, nullptr);
        else if (g_helpOverlayState == 3 && !(g_pauseActiveState & 0x10U))
            SubmitRenderCallback(UI_HELPDrawPage, nullptr);
    }
}

void UI_HELPDrawRetry(void *unused0) {
    OriginalStrip strip;
    if (!g_framePresentationPermission)
        return;

    strip.flags = 0;
    strip.corner0 = 0xffffffffU;
    strip.vertexCount = 0;
    strip.normalizedY1 = strip.normalizedX2 = strip.normalizedY3 = 0.0f;
    strip.normalizedY2 = strip.normalizedX3 = 1.0f;
    strip.normalizedX1 = 0.0f;
    strip.flags |= 0x400U;
    if (g_helpButtonId == 0) {
        if (!(g_helpTransitionPending & 0x10U)) {
            PlaceScreenQuad(&strip, 5, 320, 256, 512, 96);
            strip.normalizedY1 = 0.0f;
            strip.normalizedX2 = .4f;
            strip.normalizedY2 = 1.0f;
            strip.normalizedX3 = .6f;
            SetRenderFlags_UnmapAndDraw_0(&strip, g_helpIconSurfaces[0], 17.0f);
        }
        DrawMiddleOfScreenStretchedAdjusted(0xbf000000U, 7.0f);
        return;
    }
    strip.corner0 = (((uint32_t)(g_helpAlpha)) << 24U) | 0x00ffffffU;
    switch (g_helpButtonId) {
    case 1:
    case 2: {
#if defined(SHENMUE_S1_SHC)
        register float x;
        int32_t size;
        if (GetLanguage()) {
            x = 320.0f;
            size = 512;
        } else {
            x = 240.0f;
            size = g_helpButtonId == 1 ? 256 : 128;
        }
#else
        const bool jump = GetAreaJumpEnabled() != 0;
        const int32_t size = jump ? 512 : g_helpButtonId == 1 ? 256 : 128;
        const int32_t x = jump ? 320 : 240;
#endif
        PlaceScreenQuad(&strip, 5, (int32_t)x, 240, size, size);
        SetRenderFlags_UnmapAndDraw_0(&strip, g_helpIconSurfaces[0], 15.0f);
        if (size != 512) {
            PlaceScreenQuad(&strip, 5, 416, 240, 256, 256);
            SetRenderFlags_UnmapAndDraw_0(&strip, g_helpIconSurfaces[1], 15.0f);
        }
        break;
    }
    case 3:
        if (!((uint8_t)(g_helpRetryPromptRequested))) {
            g_helpRetryFrames = 320;
            g_helpRetryChoice = 240;
        }
        PlaceScreenQuad(&strip, 5, g_helpRetryFrames, g_helpRetryChoice, 256, 256);
        strip.corner0 = (((uint32_t)(g_helpAlpha)) << 24U) | 0x00ffffffU;
        SetRenderFlags_UnmapAndDraw_0(&strip, g_helpIconSurfaces[0], 1.0f);
        break;
    case 4:
    case 5: {
#if defined(SHENMUE_S1_SHC)
        register float x;
        int32_t size;
        if (GetLanguage()) {
            x = 260.0f;
            size = 256;
        } else {
            x = 288.0f;
            size = 128;
        }
#else
        const bool jump = GetAreaJumpEnabled() != 0;
        const int32_t x = jump ? 260 : 288;
        const int32_t size = jump ? 256 : 128;
#endif
        PlaceScreenQuad(&strip, 5, (int32_t)x, 240, 64, 64);
        SetRenderFlags_UnmapAndDraw_0(&strip, g_helpRetrySurfaces[g_helpButtonId == 4 ? 0 : 1], 15.0f);
        PlaceScreenQuad(&strip, 5, 360, 240, size, size);
        SetRenderFlags_UnmapAndDraw_0(&strip, g_helpRetrySurfaces[2], 15.0f);
        break;
    }
    }
}

#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_JP)

#define HELP_COLUMNS(a, b, c, d) ((a) | ((b) << 2) | ((c) << 4) | ((d) << 6))
static const uint8_t helpJapaneseColumns[] = {
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(1, 1, 1, 1), HELP_COLUMNS(0, 0, 1, 1), HELP_COLUMNS(1, 1, 1, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 1, 1), HELP_COLUMNS(1, 1, 1, 1), HELP_COLUMNS(0, 1, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 1, 1), HELP_COLUMNS(1, 1, 1, 1), HELP_COLUMNS(0, 1, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(1, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 2), HELP_COLUMNS(0, 2, 0, 0), HELP_COLUMNS(0, 0, 0, 3), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 1, 1), HELP_COLUMNS(0, 1, 0, 1), HELP_COLUMNS(0, 1, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 1, 1), HELP_COLUMNS(0, 0, 0, 1), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 1, 1), HELP_COLUMNS(0, 1, 1, 1), HELP_COLUMNS(1, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(1, 1, 0, 1), HELP_COLUMNS(1, 1, 1, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(1, 1, 0, 1), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 1, 1), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(1, 1, 1, 1), HELP_COLUMNS(1, 1, 1, 1),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 1, 1), HELP_COLUMNS(1, 1, 1, 1), HELP_COLUMNS(1, 1, 1, 1),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(1, 1, 1, 1), HELP_COLUMNS(1, 1, 1, 1), HELP_COLUMNS(1, 1, 1, 1),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(1, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 1, 1), HELP_COLUMNS(1, 1, 1, 1), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(1, 1, 1, 1), HELP_COLUMNS(1, 1, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(1, 1, 1, 1), HELP_COLUMNS(1, 1, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(1, 1, 1, 1), HELP_COLUMNS(1, 1, 1, 1), HELP_COLUMNS(1, 1, 1, 1), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(1, 0, 1, 0), HELP_COLUMNS(1, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(1, 1, 1, 0), HELP_COLUMNS(1, 0, 0, 0), HELP_COLUMNS(1, 0, 1, 1), HELP_COLUMNS(0, 0, 1, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 1, 1), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(1, 1, 0, 1), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 2, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(1, 1, 1, 1),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 1, 1), HELP_COLUMNS(1, 1, 1, 1), HELP_COLUMNS(1, 1, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 3), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 1, 1), HELP_COLUMNS(0, 1, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 1, 1), HELP_COLUMNS(0, 1, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 1, 1), HELP_COLUMNS(0, 1, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 1, 1), HELP_COLUMNS(0, 1, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(1, 1, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 1, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(1, 1, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(1, 1, 1, 1), HELP_COLUMNS(0, 0, 1, 1), HELP_COLUMNS(1, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(1, 1, 1, 1), HELP_COLUMNS(0, 0, 1, 1), HELP_COLUMNS(1, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(1, 1, 1, 1), HELP_COLUMNS(0, 0, 1, 1), HELP_COLUMNS(1, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(1, 1, 1, 1), HELP_COLUMNS(0, 0, 1, 1), HELP_COLUMNS(1, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(1, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 3), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(1, 1, 1, 1), HELP_COLUMNS(0, 0, 1, 1), HELP_COLUMNS(1, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(1, 1, 1, 1), HELP_COLUMNS(0, 0, 1, 1), HELP_COLUMNS(1, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(1, 1, 1, 1), HELP_COLUMNS(0, 0, 1, 1), HELP_COLUMNS(1, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(1, 1, 1, 1), HELP_COLUMNS(1, 1, 1, 1),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 1, 1), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(1, 1, 0, 1), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 1, 1), HELP_COLUMNS(1, 1, 1, 1), HELP_COLUMNS(1, 1, 1, 1), HELP_COLUMNS(1, 1, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 1, 1), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(1, 1, 0, 1), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 2), HELP_COLUMNS(0, 2, 0, 0), HELP_COLUMNS(1, 1, 1, 1), HELP_COLUMNS(1, 1, 1, 1),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 2), HELP_COLUMNS(0, 2, 0, 0), HELP_COLUMNS(1, 1, 0, 0), HELP_COLUMNS(0, 1, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(1, 1, 0, 0), HELP_COLUMNS(0, 1, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 1, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(1, 1, 0, 0), HELP_COLUMNS(0, 1, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(1, 1, 1, 1), HELP_COLUMNS(0, 0, 1, 1), HELP_COLUMNS(1, 1, 1, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 1, 1), HELP_COLUMNS(1, 1, 1, 1), HELP_COLUMNS(0, 1, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 1, 1), HELP_COLUMNS(1, 1, 1, 1), HELP_COLUMNS(0, 1, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 1, 1), HELP_COLUMNS(1, 1, 1, 1), HELP_COLUMNS(1, 1, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(1, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 1, 1), HELP_COLUMNS(0, 1, 0, 1), HELP_COLUMNS(0, 1, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 1, 1), HELP_COLUMNS(1, 1, 1, 1), HELP_COLUMNS(1, 1, 1, 1),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(1, 1, 1, 1),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 1, 1), HELP_COLUMNS(1, 1, 1, 1), HELP_COLUMNS(1, 1, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(1, 1, 1, 1), HELP_COLUMNS(1, 1, 1, 1),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 1, 1), HELP_COLUMNS(0, 1, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 1, 1), HELP_COLUMNS(0, 1, 0, 0), HELP_COLUMNS(0, 2, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 1, 1), HELP_COLUMNS(0, 1, 0, 0), HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 1, 1), HELP_COLUMNS(0, 1, 0, 0), HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 2, 1, 1), HELP_COLUMNS(1, 1, 1, 1), HELP_COLUMNS(1, 1, 1, 1),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 2, 0, 0), HELP_COLUMNS(1, 1, 1, 1), HELP_COLUMNS(1, 1, 1, 1), HELP_COLUMNS(1, 1, 1, 1),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(1, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(1, 1, 1, 1), HELP_COLUMNS(1, 1, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(1, 1, 1, 1), HELP_COLUMNS(1, 1, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 1, 1), HELP_COLUMNS(1, 1, 1, 1), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(1, 1, 1, 1), HELP_COLUMNS(1, 1, 1, 1), HELP_COLUMNS(1, 1, 1, 1), HELP_COLUMNS(1, 1, 0, 0),
    HELP_COLUMNS(0, 3, 0, 2), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 2), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(1, 0, 1, 0), HELP_COLUMNS(1, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(1, 1, 1, 0), HELP_COLUMNS(1, 0, 0, 0), HELP_COLUMNS(1, 1, 1, 1), HELP_COLUMNS(0, 0, 1, 3),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(1, 1, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(1, 1, 1, 1), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(1, 1, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 1, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 1, 1), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 1, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 3), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 2), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(1, 1, 1, 1), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 3), HELP_COLUMNS(0, 3, 0, 3), HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(1, 1, 1, 1), HELP_COLUMNS(1, 1, 1, 1),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(1, 1, 0, 1), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 1, 1), HELP_COLUMNS(1, 1, 1, 1), HELP_COLUMNS(1, 1, 1, 1), HELP_COLUMNS(1, 1, 1, 1),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 1, 1), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(1, 1, 1, 1), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 3), HELP_COLUMNS(0, 3, 0, 3), HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(1, 1, 1, 1), HELP_COLUMNS(1, 1, 1, 1),
    HELP_COLUMNS(0, 3, 0, 2), HELP_COLUMNS(0, 0, 1, 1), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 2), HELP_COLUMNS(0, 2, 0, 0), HELP_COLUMNS(1, 1, 0, 0), HELP_COLUMNS(0, 1, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(1, 1, 0, 0), HELP_COLUMNS(0, 1, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 1, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
    HELP_COLUMNS(0, 3, 0, 0), HELP_COLUMNS(0, 0, 0, 0), HELP_COLUMNS(1, 1, 0, 0), HELP_COLUMNS(0, 1, 0, 0), HELP_COLUMNS(0, 0, 0, 0),
};
#undef HELP_COLUMNS

static const int16_t helpSurfaceWidths[5] = {64, 128, 256, 512, 1024};
static const float helpTextX[5] = {0, 96, 160, 288, 544};
static const float helpOffsetX[5] = {0, 32, 96, 160, 224};
static const float helpRows[10] = {-176, -136, -96, -56, -16, 24, 64, 104, 144, 184};

static void DrawHelpRowIcon(int8_t line, int8_t icon, float x);

void UI_HELPDrawPage(void *unused0) {
    int16_t icon;
    int16_t index;
    int16_t row;
    int16_t pageStart;
    int32_t token;
    int8_t line;
    DrawMiddleOfScreenStretchedAdjusted(0x9f000000U, 13.0f);
    pageStart = (int8_t)g_helpOverlayPageToken * 20;
    for (index = 0; index < 20; ++index) {
        if ((helpPage.pvrSurfaceIndex = helpSurfaces[index]) >= 0) {
            int32_t slot = pageStart + index;
            uint8_t column = helpJapaneseColumns[slot / 4];
            int16_t shift = slot % 4;
            int16_t length;
            const int16_t *width;
            if (shift)
                column >>= shift * 2;
            column &= 3;
            length = helpLengths[index];
            helpPage.scaledWidth = helpRunWidths[length];
            width = &helpRunWidths[length];
            if (index % 2) {
                for (row = 0; row < 5; ++row) {
                    if (helpSurfaceWidths[row] == *width) {

                        if (!column)
                            helpPage.halfScreenX = helpTextX[row];
                        if (column == 1)
                            helpPage.halfScreenX = helpOffsetX[row] + 450.0f;
                        else
                            helpPage.halfScreenX = helpOffsetX[row] + 560.0f;
                    }
                }
            } else {
                for (row = 0; row < 5; ++row) {
                    if (helpSurfaceWidths[row] == *width) {
                        if (column == 1)
                            helpPage.halfScreenX = helpOffsetX[row] + 135.0f;
                        else
                            helpPage.halfScreenX = helpTextX[row];
                    }
                }
            }
            helpPage.halfScreenY = helpRows[index / 2] + 232.0f;
            helpPage.pvrSurfaceIndex = helpSurfaces[index];
            if (helpPage.pvrSurfaceIndex != -1)
                DrawScreenSpaceSprite(&helpPage);
        }
    }
    helpButton.halfScreenX = 96.0f;
    helpButton.halfScreenY = 232.0f;
    helpButton.depthOrScale = 16.0f;
    helpButton.scaledWidth = 32;
    helpButton.scaledHeight = 32;
    helpButton.positionScaleX = 1.2f;
    helpButton.positionScaleY = 1.2f;
    helpButton.angle = 0;
    DrawHelpRowIcon(0, 8, 508.0f);
    token = (int8_t)g_helpOverlayPageToken;
    switch ((int8_t)g_helpOverlayPageToken) {
    case 0:
    case 65:
        DrawHelpFrame(1, 3, 1, 2, 1, 1);
        DrawHelpFrame(1, 1, 2, 2, 1, 1);
        DrawHelpFrame(0, 0, 1, 6, 1, 2);
        DrawHelpFrame(1, 2, 2, 5, 1, 1);
        if (GetDefaultTriggerLayout()) {
            DrawHelpRowIcon(2, 6, 375.5f);
            DrawHelpRowIcon(5, 7, 64.0f);
        } else {
            DrawHelpRowIcon(2, 7, 375.5f);
            DrawHelpRowIcon(5, 6, 64.0f);
        }
        DrawHelpRowIcon(2, 4, 64.0f);
        DrawHelpRowIcon(3, 5, 64.0f);
        DrawHelpRowIcon(3, 1, 375.5f);
        DrawHelpRowIcon(5, 2, 375.5f);
        DrawHelpRowIcon(6, 0, 64.0f);
        DrawHelpRowIcon(6, 3, 375.5f);
        DrawHelpRowIcon(7, 3, 64.0f);
        break;
    case 1:
    case 2:
    case 29:
    case 66:
    case 67:
    case 68:
        DrawHelpFrame(0, 2, 1, 4, 1, 2);
        DrawHelpFrame(1, 1, 2, 4, 1, 3);
        DrawHelpRowIcon(3, 2, 64.0f);
        DrawHelpRowIcon(3, 6, 375.5f);
        DrawHelpRowIcon(4, 7, 375.5f);
        DrawHelpRowIcon(5, 3, 64.0f);
        DrawHelpRowIcon(6, 0, 375.5f);
        DrawHelpRowIcon(5, 1, 375.5f);
        break;
    case 5:
    case 71:
        DrawHelpRowIcon(3, 2, 56.0f);
        DrawHelpRowIcon(5, 0, 56.0f);
        DrawHelpRowIcon(6, 3, 56.0f);
        if ((int8_t)g_helpOverlayPageToken == 5)
            DrawHelpRowIcon(8, 2, 110.0f);
        else
            DrawHelpRowIcon(8, 2, 134.0f);
        break;
    case 6:
    case 72:
        DrawHelpFrame(0, 2, 1, 5, 1, 0);
        DrawHelpFrame(1, 1, 2, 6, 1, 3);
        DrawHelpRowIcon(5, 2, 64.0f);
        DrawHelpRowIcon(5, 6, 375.5f);
        DrawHelpRowIcon(6, 7, 375.5f);
        DrawHelpRowIcon(7, 1, 375.5f);
        DrawHelpRowIcon(8, 0, 375.5f);
        break;
    case 7:
        DrawHelpFrame(0, 0, 1, 5, 1, 0);
        DrawHelpFrame(0, 1, 2, 5, 1, 0);
        DrawHelpFrame(0, 2, 2, 7, 1, 0);
        DrawHelpRowIcon(5, 0, 64.0f);
        DrawHelpRowIcon(5, 1, 375.5f);
        DrawHelpRowIcon(7, 2, 375.5f);
        break;
    case 73:
        DrawHelpFrame(1, 0, 1, 6, 1, 1);
        DrawHelpFrame(0, 1, 2, 6, 1, 0);
        DrawHelpFrame(1, 2, 2, 8, 1, 1);
        DrawHelpRowIcon(6, 0, 64.0f);
        DrawHelpRowIcon(6, 1, 375.5f);
        DrawHelpRowIcon(8, 2, 375.5f);
        break;
    case 8:
    case 9:
    case 76:
    case 77:
        line = (token == 8 || token == 76) ? 5 : 6;
        DrawHelpFrame(1, 0, 1, line + 1, 1, 3);
        if ((int8_t)g_helpOverlayPageToken == 76 || (int8_t)g_helpOverlayPageToken == 77)
            DrawHelpFrame(1, 2, 2, line + 1, 1, 3);
        else
            DrawHelpFrame(0, 2, 2, line + 1, 1, 2);
        DrawHelpRowIcon(line, 0, 64.0f);
        DrawHelpRowIcon(line, 2, 375.5f);
        if ((int8_t)g_helpOverlayPageToken == 76 || (int8_t)g_helpOverlayPageToken == 77)
            DrawHelpRowIcon(line + 2, 3, 375.5f);
        else
            DrawHelpRowIcon(line + 1, 3, 375.5f);
        if ((int8_t)g_helpOverlayPageToken == 76 || (int8_t)g_helpOverlayPageToken == 77)
            DrawHelpRowIcon(line + 3, 4, 375.5f);
        else
            DrawHelpRowIcon(line + 2, 4, 375.5f);
        DrawHelpRowIcon(2, 2, 56.0f);
        break;
    case 10:
        DrawHelpFrame(1, 2, 0, 3, 0, 3);
        break;
    case 78:
        DrawHelpFrame(1, 2, 0, 4, 0, 5);
        break;
    case 54:
        DrawHelpFrame(0, 2, 0, 5, 0, 2);
        break;
    case 109:
        DrawHelpFrame(1, 2, 0, 6, 0, 5);
        break;
    case 3:
    case 37:
    case 69:
    case 98:
        line = (token == 3 || token == 69) ? 6 : 5;
        if (token == 37)
            DrawHelpRowIcon(1, 2, 240.2f);
        else if (token == 98)
            DrawHelpRowIcon(1, 2, 266.0f);
        DrawHelpFrame(0, 2, 1, line, 1, 0);
        DrawHelpRowIcon(line, 2, 64.0f);
        break;
    case 17:
    case 86:
        line = token == 17 ? 4 : 5;
        DrawHelpFrame(0, 0, 1, line, 1, 0);
        DrawHelpFrame(1, 2, 2, line, 1, 1);
        DrawHelpRowIcon(line, 0, 64.0f);
        DrawHelpRowIcon(line, 2, 375.5f);
        DrawHelpRowIcon(line, 5, 428.5f);
        DrawHelpRowIcon(line + 1, 3, 375.5f);
        break;
    case 18:
    case 87:
        DrawHelpFrame(0, 1, 1, 5, 1, 2);
        DrawHelpFrame(0, 2, 2, 4, 1, 0);
        DrawHelpRowIcon(4, 6, 64.0f);
        DrawHelpRowIcon(5, 7, 64.0f);
        DrawHelpRowIcon(6, 0, 64.0f);
        DrawHelpRowIcon(4, 3, 375.5f);
        DrawHelpRowIcon(8, 2, 56.0f);
        DrawHelpRowIcon(8, 5, 101.0f);
        break;
    case 19:
    case 88:
        line = token == 19 ? 4 : 5;
        DrawHelpFrame(0, 0, 1, line + 1, 1, 2);
        DrawHelpFrame(0, 2, 2, line, 1, 0);
        DrawHelpRowIcon(line, 0, 64.0f);
        DrawHelpRowIcon(line + 1, 0, 64.0f);
        DrawHelpRowIcon(line + 2, 0, 64.0f);
        DrawHelpRowIcon(line, 3, 375.5f);
        DrawHelpMarker(line, 52.0f, 0.0f);
        DrawHelpMarker(line, 76.0f, 0.0f);
        DrawHelpMarker(line + 1, 64.0f, -12.0f);
        DrawHelpMarker(line + 2, 64.0f, 12.0f);
        break;
    case 14:
    case 83:
        DrawHelpFrame(0, 0, 1, 5, 1, 0);
        DrawHelpFrame(1, 2, 2, 6, 1, 3);
        DrawHelpFrame(0, 3, 1, 7, 1, 0);
        DrawHelpRowIcon(5, 0, 64.0f);
        DrawHelpRowIcon(5, 2, 375.5f);
        DrawHelpRowIcon(6, 3, 375.5f);
        DrawHelpRowIcon(7, 9, 64.0f);
        DrawHelpRowIcon(7, 4, 375.5f);
        DrawHelpRowIcon(8, 5, 375.5f);
        break;
    case 15:
    case 20:
    case 55:
    case 84:
    case 89:
    case 110:
        if (token == 15 || token == 84)
            line = 4;
        else if (token == 55)
            line = 3;
        else if (token == 110)
            line = 4;
        else
            line = 2;
        DrawHelpFrame(0, 0, 1, line + 1, 1, 2);
        DrawHelpFrame(1, 2, 2, line + 1, 1, 3);
        DrawHelpFrame(0, 3, 1, line + 4, 1, 0);
        DrawHelpRowIcon(line, 6, 64.0f);
        DrawHelpRowIcon(line, 2, 375.5f);
        DrawHelpRowIcon(line + 1, 0, 64.0f);
        DrawHelpRowIcon(line + 1, 3, 375.5f);
        DrawHelpRowIcon(line + 2, 4, 375.5f);
        DrawHelpRowIcon(line + 3, 5, 375.5f);
        DrawHelpRowIcon(line + 4, 7, 64.0f);
        break;
    case 22:
    case 91:
        DrawHelpFrame(0, 0, 1, 3, 1, 2);
        DrawHelpRowIcon(2, 7, 64.0f);
        DrawHelpRowIcon(3, 6, 64.0f);
        DrawHelpRowIcon(4, 1, 64.0f);
        break;
    case 23:
    case 92:
        if (token == 23) {
            DrawHelpFrame(0, 2, 2, 7, 1, 0);
            DrawHelpRowIcon(7, 2, 375.5f);
        } else {
            DrawHelpFrame(1, 2, 2, 6, 1, 1);
            DrawHelpRowIcon(6, 2, 375.5f);
        }
        DrawHelpFrame(0, 0, 1, 3, 1, 2);
        DrawHelpFrame(0, 1, 2, 2, 1, 0);
        DrawHelpFrame(1, 3, 1, 6, 1, 1);
        DrawHelpRowIcon(2, 7, 64.0f);
        DrawHelpRowIcon(2, 3, 375.5f);
        DrawHelpRowIcon(3, 6, 64.0f);
        DrawHelpRowIcon(4, 1, 64.0f);
        DrawHelpRowIcon(6, 4, 64.0f);
        DrawHelpRowIcon(7, 5, 64.0f);
        break;
    case 24:
    case 93:
        line = token == 24 ? 3 : 4;
        DrawHelpFrame(0, 3, 1, line, 1, 0);
        DrawHelpFrame(0, 2, 2, line, 1, 0);
        DrawHelpRowIcon(line, 2, 64.0f);
        DrawHelpRowIcon(line, 3, 375.5f);
        helpButton.pvrSurfaceIndex = helpButtonIcons[10];
        helpButton.scaledWidth = 128;
        helpButton.scaledHeight = 64;
        helpButton.positionScaleX = helpButton.positionScaleY = .6f;
        helpButton.halfScreenX = 96.0f;
        if ((int8_t)g_helpOverlayPageToken == 24) {
            helpButton.halfScreenY = helpRows[1] + 232.0f;
            helpButton.halfScreenX += 155.09998f;
        } else {
            helpButton.halfScreenY = helpRows[2] + 232.0f;
            helpButton.halfScreenX -= 28.5f;
        }
        AdjustScreenSpaceWithParams(&helpButton, helpButtonColours[10], 0);
        break;
    case 25:
    case 94:
        if (token == 25)
            DrawHelpFrame(0, 0, 1, 4, 1, 0);
        else
            DrawHelpFrame(1, 0, 1, 4, 1, 1);
        DrawHelpFrame(1, 2, 2, 4, 1, 1);
        DrawHelpRowIcon(4, 0, 64.0f);
        DrawHelpRowIcon(4, 2, 375.5f);
        DrawHelpRowIcon(5, 3, 375.5f);
        break;
    case 59:
    case 114:
        if (token == 59)
            DrawHelpFrame(0, 0, 1, 4, 1, 0);
        else
            DrawHelpFrame(1, 0, 1, 4, 1, 1);
        DrawHelpFrame(0, 2, 2, 4, 1, 0);
        DrawHelpRowIcon(4, 0, 64.0f);
        DrawHelpRowIcon(4, 2, 375.5f);
        break;
    case 28:
    case 75:
        DrawHelpFrame(1, 2, 2, 8, 1, 1);
        DrawHelpFrame(1, 0, 1, 8, 1, 1);
        DrawHelpRowIcon(8, 0, 64.0f);
        DrawHelpRowIcon(8, 2, 375.5f);
        DrawHelpRowIcon(9, 4, 64.0f);
        DrawHelpRowIcon(9, 3, 375.5f);
        break;
    case 30:
        DrawHelpRowIcon(4, 2, 293.6f);
        DrawHelpRowIcon(7, 2, 230.0f);
        break;
    case 96:
        DrawHelpRowIcon(4, 2, 368.0f);
        DrawHelpRowIcon(8, 2, 56.0f);
        break;
    case 13:
    case 51:
    case 106:
    case 115:
        DrawHelpFrame(1, 0, 1, 7, 1, 3);
        DrawHelpFrame(1, 1, 2, 6, 1, 1);
        DrawHelpFrame(0, 3, 2, 9, 1, 0);
        if ((int8_t)g_helpOverlayPageToken == 13 || (int8_t)g_helpOverlayPageToken == 51)
            DrawHelpRowIcon(3, 7, 208.0f);
        DrawHelpRowIcon(6, 0, 64.0f);
        DrawHelpRowIcon(6, 7, 375.5f);
        DrawHelpRowIcon(7, 2, 64.0f);
        DrawHelpRowIcon(7, 1, 375.5f);
        DrawHelpRowIcon(8, 4, 64.0f);
        DrawHelpRowIcon(9, 6, 64.0f);
        DrawHelpRowIcon(9, 3, 375.5f);
        break;
    case 31:
    case 32:
    case 33:
    case 34:
    case 79:
    case 80:
    case 81:
    case 82:

        line = token == 13 ? 7 : 3;
        DrawHelpFrame(0, 0, 1, line, 1, 0);
        DrawHelpFrame(1, 2, 2, line, 1, 1);
        DrawHelpRowIcon(line, 0, 64.0f);
        DrawHelpRowIcon(line, 2, 375.5f);
        DrawHelpRowIcon(line + 1, 3, 375.5f);
        break;
    case 27:
    case 74:
        DrawHelpFrame(0, 2, 0, 6, 0, 0);
        if ((int8_t)g_helpOverlayPageToken == 27) {
            for (icon = 2; icon < 5; ++icon)
                DrawHelpRowIcon(6, (int8_t)icon, SHEN_FMA(49.0f, (float)(icon - 1), 246.0f));
        } else {
            for (icon = 2; icon < 5; ++icon)
                DrawHelpRowIcon(6, (int8_t)icon, SHEN_FMA(49.0f, (float)(icon - 1), 216.0f));
        }
        break;
    case 4:
    case 35:
    case 70:
    case 90:
        line = token == 4 || token == 70 ? 6 : 5;
        DrawHelpFrame(0, 2, 0, line, 0, 0);
        if ((int8_t)g_helpOverlayPageToken == 70 || (int8_t)g_helpOverlayPageToken == 90)
            DrawHelpRowIcon(line, 0, 264.0f);
        else
            DrawHelpRowIcon(line, 0, 296.0f);
        for (icon = 2; icon < 6; ++icon)
            DrawHelpRowIcon(line, (int8_t)icon, helpButton.halfScreenX + 49.0f);
        break;
    case 36:
    case 97:
        DrawHelpFrame(0, 0, 1, 4, 1, 0);
        DrawHelpFrame(0, 3, 2, 4, 1, 0);
        DrawHelpRowIcon(4, 0, 64.0f);
        for (icon = 6; icon < 8; ++icon) {
            DrawHelpRowIcon(4, (int8_t)icon, SHEN_FMA(33.0f, (float)(icon - 6), 362.6f));
            if ((int8_t)g_helpOverlayPageToken == 36)
                DrawHelpRowIcon(6, (int8_t)icon, SHEN_FMA(45.0f, (float)(icon - 5), 2.0f));
        }
        line = (int8_t)g_helpOverlayPageToken == 36 ? 8 : 7;
        DrawHelpRowIcon(line, 6, 44.0f);
        DrawHelpRowIcon(line, 7, 99.0f);
        break;
    case 39:
    case 40:
    case 41:
    case 42:
    case 48:
    case 49:
    case 50:
        DrawHelpFrame(1, 0, 1, 2, 1, 1);
        DrawHelpFrame(1, 1, 2, 2, 1, 1);
        DrawHelpFrame(0, 3, 2, 5, 1, 0);
        DrawHelpFrame(1, 2, 1, 5, 1, 1);
        DrawHelpRowIcon(2, 0, 64.0f);
        DrawHelpRowIcon(2, 6, 375.5f);
        DrawHelpRowIcon(3, 1, 64.0f);
        DrawHelpRowIcon(3, 7, 375.5f);
        DrawHelpRowIcon(5, 2, 64.0f);
        DrawHelpRowIcon(5, 3, 375.5f);
        break;
    case 26:
    case 95:
        if (token == 26)
            DrawHelpRowIcon(3, 2, 240.9f);
        else
            DrawHelpRowIcon(4, 2, 291.5f);
        break;
    case 38:
    case 43:
    case 99:
    case 100:
        if (token == 38 || token == 43) {
            line = 4;
            DrawHelpRowIcon(2, 2, 136.0f);
        } else {
            line = 5;
            DrawHelpRowIcon(2, 2, 187.0f);
        }
        if ((int8_t)g_helpOverlayPageToken == 38 || (int8_t)g_helpOverlayPageToken == 99)
            DrawHelpFrame(0, 2, 0, line, 0, 0);
        else
            DrawHelpFrame(0, 2, 1, line, 1, 0);
        DrawHelpRowIcon(line, 2, 64.0f);
        if ((int8_t)g_helpOverlayPageToken == 38 || (int8_t)g_helpOverlayPageToken == 99)
            DrawHelpRowIcon(line, 3, 375.5f);
        break;
    case 44:
        DrawHelpRowIcon(3, 2, 293.6f);
        DrawHelpRowIcon(6, 2, 230.0f);
        DrawHelpRowIcon(9, 4, 56.0f);
        break;
    case 101:
        DrawHelpRowIcon(3, 2, 368.0f);
        DrawHelpRowIcon(7, 2, 56.0f);
        DrawHelpRowIcon(9, 4, 56.0f);
        break;
    case 46:
        DrawHelpRowIcon(1, GetDefaultTriggerLayout() ? 6 : 7, 188.0f);
        DrawHelpRowIcon(3, 2, 136.0f);
        break;
    case 103:
        DrawHelpRowIcon(1, GetDefaultTriggerLayout() ? 6 : 7, 240.0f);
        DrawHelpRowIcon(3, 2, 162.0f);
        break;
    case 47:
    case 104:
        DrawHelpFrame(1, 2, 0, 7, 0, 3);
        if ((int8_t)g_helpOverlayPageToken == 47)
            DrawHelpRowIcon(1, 2, 337.5f);
        else
            DrawHelpRowIcon(1, 2, 364.0f);
        break;
    case 11:
    case 105:
        if (token == 11)
            DrawHelpFrame(0, 0, 1, 4, 1, 0);
        else
            DrawHelpFrame(1, 0, 1, 4, 1, 1);
        DrawHelpFrame(1, 2, 2, 4, 1, 1);
        DrawHelpRowIcon(4, 0, 64.0f);
        DrawHelpRowIcon(4, 2, 375.5f);
        DrawHelpRowIcon(5, 3, 375.5f);
        break;
    case 45:
    case 102:
        if (token == 45)
            DrawHelpRowIcon(1, 2, 215.0f);
        else
            DrawHelpRowIcon(1, 2, 239.0f);
        break;
    case 52:
    case 107:
        DrawHelpFrame(1, 0, 3, 4, 2, 1);
        DrawHelpRowIcon(4, 1, 56.0f);
        DrawHelpRowIcon(5, 2, 56.0f);
        DrawHelpRowIcon(5, 3, 101.0f);
        DrawHelpRowIcon(5, 4, 146.0f);
        DrawHelpRowIcon(5, 5, 191.0f);
        if ((int8_t)g_helpOverlayPageToken == 52)
            DrawHelpRowIcon(7, 3, 241.0f);
        else
            DrawHelpRowIcon(7, 3, 265.5f);
        break;
    case 53:
    case 108:
        DrawHelpFrame(1, 0, 0, 4, 0, 1);
        DrawHelpRowIcon(4, 1, 76.0f);
        DrawHelpRowIcon(4, 7, 375.5f);
        DrawHelpRowIcon(5, 6, 375.5f);
        if ((int8_t)g_helpOverlayPageToken == 53)
            DrawHelpRowIcon(7, 3, 241.0f);
        else
            DrawHelpRowIcon(7, 3, 265.5f);
        break;
    case 56:
    case 57:
    case 111:
    case 112:
        DrawHelpRowIcon(3, 2, 56.0f);
        break;
    case 58:
    case 113:
        DrawHelpFrame(0, 0, 1, 3, 1, 0);
        DrawHelpFrame(0, 2, 2, 3, 1, 0);
        DrawHelpRowIcon(3, 0, 64.0f);
        DrawHelpRowIcon(3, 2, 375.5f);
        DrawHelpMarker(3, 52.0f, 0.0f);
        DrawHelpMarker(3, 76.0f, 0.0f);
        break;
    case 60:
        DrawHelpFrame(1, 0, 1, 6, 1, 1);
        DrawHelpFrame(0, 2, 1, 9, 1, 0);
        DrawHelpFrame(1, 1, 2, 6, 1, 1);
        DrawHelpFrame(0, 3, 2, 9, 1, 0);
        DrawHelpRowIcon(4, 7, 208.0f);
        DrawHelpRowIcon(6, 0, 64.0f);
        DrawHelpRowIcon(6, 7, 375.5f);
        DrawHelpRowIcon(7, 2, 64.0f);
        DrawHelpRowIcon(7, 1, 375.5f);
        DrawHelpRowIcon(9, 6, 64.0f);
        DrawHelpRowIcon(9, 3, 375.5f);
        break;
    case 12:
    case 116:
        DrawHelpFrame(0, 0, 1, 3, 1, 0);
        DrawHelpFrame(0, 2, 2, 3, 1, 0);
        DrawHelpRowIcon(3, 0, 64.0f);
        DrawHelpRowIcon(3, 2, 375.5f);
        DrawHelpRowIcon(3, 3, 428.5f);
        break;
    case 61:
    case 62:
    case 64:
    case 117:
    case 118:
    case 120:
        if (token == 61 || token == 117) {
            DrawHelpRowIcon(4, 6, 56.0f);
            DrawHelpRowIcon(4, 7, 101.0f);
            line = 6;
        } else {
            line = 4;
        }
        DrawHelpFrame(0, 0, 1, line, 1, 0);
        DrawHelpFrame(0, 2, 2, line, 1, 0);
        DrawHelpFrame(0, 3, 2, line + 2, 1, 0);
        DrawHelpRowIcon(line, 0, 64.0f);
        DrawHelpRowIcon(line, 2, 375.5f);
        DrawHelpRowIcon(line, 5, 428.5f);
        DrawHelpRowIcon(line + 2, 3, 375.5f);
        if ((int8_t)g_helpOverlayPageToken == 64 || (int8_t)g_helpOverlayPageToken == 120) {
            DrawHelpMarker(4, 64.0f, -12.0f);
            DrawHelpMarker(4, 64.0f, 12.0f);
        }
        break;
    case 63:
    case 119:
        DrawHelpFrame(0, 2, 1, 5, 1, 0);
        DrawHelpRowIcon(5, 2, 64.0f);
        DrawHelpRowIcon(2, 2, 56.0f);
        break;
    }
}

#else
void UI_HELPDrawPage(void *unused0) {
    int16_t index;
    if (!g_framePresentationPermission)
        return;
    DrawMiddleOfScreenStretchedAdjusted(0x9f000000U, 13.0f);
    for (index = 0; index < 20; ++index) {
        if ((helpPage.pvrSurfaceIndex = helpSurfaces[index]) >= 0) {
            helpPage.scaledWidth = helpRunWidths[helpLengths[index]];
            helpPage.halfScreenX = SHEN_FMA(14.0f, ((float)(helpColumnOffsets[helpTabs[index]])), 16.0f);
            helpPage.halfScreenY = SHEN_FMA(40.0f, ((float)(index / 2)), 56.0f);
            DrawScreenSpaceSprite(&helpPage);
        }
    }
    for (index = 0; index < helpIconCount; ++index) {
        ScreenSpaceParams *button = &(helpButton);
        helpButton.halfScreenX = SHEN_FMA(14.0f, ((float)(helpIcons[index].column)), 18.0f);
        helpButton.halfScreenY = SHEN_FMA(40.0f, ((float)(helpIcons[index].line)), 56.0f);
        helpButton.depthOrScale = 16.0f;
        helpButton.scaledWidth = 32;
        helpButton.scaledHeight = 32;
        helpButton.positionScaleX = helpButton.positionScaleY = 1.2f;
        helpButton.angle = 0;
        if (helpIcons[index].id == 8) {
            helpButton.scaledWidth = 64;
            helpButton.scaledHeight = 64;
            helpButton.positionScaleX = 1.0f;
            helpButton.positionScaleY = .8f;
            helpButton.halfScreenY += 5.0f;
        }
#if !defined(SHENMUE_S1_SHC)
        else
#endif
        if (helpIcons[index].id == 10) {
            helpButton.scaledWidth = 128;
            helpButton.scaledHeight = 64;
            helpButton.positionScaleX = helpButton.positionScaleY = .6f;
        }
        helpButton.pvrSurfaceIndex = helpButtonIcons[helpIcons[index].id];
        DrawIconSprite(&helpButton, helpButtonColours[helpIcons[index].id]);
    }
#if defined(SHENMUE_S1_SHC)
    switch ((int8_t)g_helpOverlayPageToken) {
#else
    switch (g_helpOverlayPageToken) {
#endif
    case 0:
        DrawHelpFrame(1, 3, 1, 2, 1, 1);
        DrawHelpFrame(1, 1, 2, 2, 1, 1);
        DrawHelpFrame(0, 0, 1, 6, 1, 2);
        DrawHelpFrame(1, 2, 2, 5, 1, 1);
        break;
    case 1:
        DrawHelpFrame(0, 2, 1, 5, 1, 2);
        DrawHelpFrame(1, 1, 2, 5, 1, 3);
        break;
    case 2:
    case 29:
        DrawHelpFrame(0, 2, 1, 4, 1, 2);
        DrawHelpFrame(1, 1, 2, 4, 1, 3);
        break;
    case 6:
        DrawHelpFrame(0, 2, 1, 5, 1, 0);
        DrawHelpFrame(1, 1, 2, 6, 1, 3);
        break;
    case 7:
        DrawHelpFrame(0, 0, 1, 5, 1, 0);
        DrawHelpFrame(0, 1, 2, 5, 1, 0);
        DrawHelpFrame(0, 2, 2, 7, 1, 0);
        break;
    case 8:
        DrawHelpFrame(0, 0, 1, 6, 1, 2);
        DrawHelpFrame(0, 2, 2, 6, 1, 2);
        break;
    case 9:
        DrawHelpFrame(0, 0, 1, 7, 1, 2);
        DrawHelpFrame(0, 2, 2, 7, 1, 2);
        break;
    case 10:
        DrawHelpFrame(1, 2, 0, 3, 0, 3);
        break;
    case 54:
        DrawHelpFrame(0, 2, 0, 5, 0, 2);
        break;
    case 3:
#if defined(SHENMUE_S1_SHC) && (defined(SHENMUE_TARGET_S1_DC_EU) || defined(SHENMUE_TARGET_S1_DC_PASSPORT))
        if (GetMenuLanguage() == kMenuFrench)
            DrawHelpFrame(0, 2, 0, 6, 0, 0);
        else
#endif
            DrawHelpFrame(0, 2, 1, 6, 1, 0);
        break;
    case 37:
        DrawHelpFrame(0, 2, 1, 5, 1, 0);
        break;
    case 17:
        DrawHelpFrame(0, 0, 1, 4, 1, 0);
        DrawHelpFrame(1, 2, 2, 4, 1, 1);
        break;
    case 18:
        DrawHelpFrame(0, 1, 1, 5, 1, 2);
        DrawHelpFrame(0, 2, 2, 4, 1, 0);
        break;
    case 19:
        DrawHelpFrame(1, 0, 1, 5, 1, 3);
        DrawHelpFrame(0, 2, 2, 4, 1, 0);
        DrawHelpMarker(4, 21.0f, 0.0f);
        DrawHelpMarker(4, 45.0f, 0.0f);
        DrawHelpMarker(6, 33.0f, -12.0f);
        DrawHelpMarker(7, 33.0f, 12.0f);
        break;
    case 14:
        DrawHelpFrame(0, 0, 1, 5, 1, 0);
        DrawHelpFrame(1, 2, 2, 6, 1, 3);
        DrawHelpFrame(0, 3, 1, 7, 1, 0);
        break;
    case 15:
        DrawHelpFrame(0, 0, 1, 5, 1, 2);
        DrawHelpFrame(1, 2, 2, 5, 1, 3);
        DrawHelpFrame(0, 3, 1, 8, 1, 0);
        break;
    case 20:
        DrawHelpFrame(0, 0, 1, 3, 1, 2);
        DrawHelpFrame(1, 2, 2, 3, 1, 3);
        DrawHelpFrame(0, 3, 1, 6, 1, 0);
        break;
    case 55:
        DrawHelpFrame(0, 0, 1, 4, 1, 2);
        DrawHelpFrame(1, 2, 2, 4, 1, 3);
        DrawHelpFrame(0, 3, 1, 7, 1, 0);
        break;
    case 22:
        DrawHelpFrame(0, 0, 1, 3, 1, 2);
        break;
    case 23:
        DrawHelpFrame(0, 0, 1, 3, 1, 2);
        DrawHelpFrame(1, 1, 2, 2, 1, 1);
        DrawHelpFrame(1, 3, 1, 6, 1, 1);
        DrawHelpFrame(1, 2, 2, 6, 1, 1);
        break;
    case 24:
        DrawHelpFrame(0, 3, 1, 3, 1, 0);
        DrawHelpFrame(0, 2, 2, 3, 1, 0);
        break;
    case 25:
        DrawHelpFrame(0, 0, 1, 4, 1, 0);
        DrawHelpFrame(1, 2, 2, 4, 1, 1);
        break;
    case 59:
        DrawHelpFrame(0, 0, 1, 4, 1, 0);
        DrawHelpFrame(0, 2, 2, 4, 1, 0);
        break;
    case 28:
        DrawHelpFrame(1, 2, 2, 8, 1, 1);
        DrawHelpFrame(1, 0, 1, 8, 1, 1);
        break;
    case 13:
    case 51:
        DrawHelpFrame(1, 0, 1, 7, 1, 3);
        DrawHelpFrame(1, 1, 2, 6, 1, 1);
        DrawHelpFrame(0, 3, 2, 9, 1, 0);
        break;
    case 31:
    case 32:
    case 33:
    case 34:
        DrawHelpFrame(0, 0, 1, 3, 1, 0);
        DrawHelpFrame(1, 2, 2, 3, 1, 1);
        break;
    case 27:
        DrawHelpFrame(0, 2, 0, 6, 0, 0);
        break;
    case 4:
        DrawHelpFrame(0, 2, 0, 6, 0, 0);
        break;
    case 35:
        DrawHelpFrame(0, 2, 0, 5, 0, 0);
        break;
    case 36:
        DrawHelpFrame(0, 0, 1, 4, 1, 0);
        break;
    case 38:
        DrawHelpFrame(0, 2, 0, 5, 0, 0);
        break;
    case 43:
        DrawHelpFrame(0, 2, 1, 5, 1, 0);
        break;
    case 47:
        DrawHelpFrame(1, 2, 0, 7, 0, 3);
        break;
    case 11:
#if defined(SHENMUE_S1_SHC) && (defined(SHENMUE_TARGET_S1_DC_EU) || defined(SHENMUE_TARGET_S1_DC_PASSPORT))
        if (GetMenuLanguage() == kMenuSpanish)
            DrawHelpFrame(1, 0, 1, 4, 1, 1);
        else
#endif
            DrawHelpFrame(0, 0, 1, 4, 1, 0);
        DrawHelpFrame(1, 2, 2, 4, 1, 1);
        break;
    case 52:
        DrawHelpFrame(1, 0, 3, 4, 2, 1);
        break;
    case 53:
        DrawHelpFrame(1, 0, 0, 4, 0, 1);
        break;
    case 58:
        DrawHelpFrame(0, 0, 1, 3, 1, 0);
        DrawHelpFrame(0, 2, 2, 3, 1, 0);
        DrawHelpMarker(3, 21.0f, 0.0f);
        DrawHelpMarker(3, 45.0f, 0.0f);
        break;
    case 60:
        DrawHelpFrame(1, 0, 1, 6, 1, 1);
        DrawHelpFrame(0, 2, 1, 9, 1, 0);
        DrawHelpFrame(1, 1, 2, 6, 1, 1);
        DrawHelpFrame(0, 3, 2, 9, 1, 0);
        break;
    case 12:
        DrawHelpFrame(0, 0, 1, 3, 1, 0);
        DrawHelpFrame(0, 2, 2, 3, 1, 0);
        break;
    case 61:
        DrawHelpFrame(0, 0, 1, 6, 1, 0);
        DrawHelpFrame(0, 2, 2, 6, 1, 0);
        DrawHelpFrame(0, 3, 2, 8, 1, 0);
        break;
    case 62:
        DrawHelpFrame(0, 0, 1, 4, 1, 0);
        DrawHelpFrame(0, 2, 2, 4, 1, 0);
        DrawHelpFrame(0, 3, 2, 6, 1, 0);
        break;
    case 64:
        DrawHelpFrame(0, 0, 1, 4, 1, 0);
        DrawHelpFrame(0, 2, 2, 4, 1, 0);
        DrawHelpFrame(0, 3, 2, 6, 1, 0);
        DrawHelpMarker(4, 33.0f, -12.0f);
        DrawHelpMarker(4, 33.0f, 12.0f);
        break;
    case 63:
        DrawHelpFrame(0, 2, 1, 5, 1, 0);
        break;
    case 39:
    case 40:
    case 41:
    case 42:
    case 48:
    case 49:
    case 50:
        DrawHelpFrame(1, 0, 1, 2, 1, 1);
        DrawHelpFrame(1, 1, 2, 2, 1, 1);
        DrawHelpFrame(0, 3, 2, 5, 1, 0);
        DrawHelpFrame(0, 2, 1, 5, 1, 0);
        break;
    }
}
#endif

static void DrawHelpFrame(int8_t side, int8_t colour, int8_t column, int8_t line, int8_t width, int8_t height) {
#if defined(SHENMUE_S1_SHC)
    ScreenSpaceFillParams panel;
    ScreenSpaceFillParams edge;
    panel.halfScreenX = helpFrameX[column];
    panel.scaledWidth = helpFrameWidths[width];
    panel.scaledHeight = helpFrameHeights[height];
    panel.positionScaleX = 1.0f;
    panel.positionScaleY = 1.0f;
    panel.angle = 0;
    panel.colour = helpFrameColours[colour];
    panel.maxExtent = 14.0f;
    if (!side)
        panel.halfScreenY = helpFrameLeftY[line];
    else
        panel.halfScreenY = helpFrameRightY[line];

    edge.scaledWidth = (int16_t)(helpFrameWidths[width] + 2.0f);
    edge.scaledHeight = 2;
    edge.positionScaleX = 1.0f;
    edge.positionScaleY = 1.0f;
    edge.angle = 0;
    edge.colour = helpBorderColours[colour];
    edge.maxExtent = 14.0f;
    edge.halfScreenX = helpFrameX[column];
    if (!side)
        edge.halfScreenY = (helpFrameLeftY[line] - helpFrameHeights[height] * .5f) - 1.0f;
    else
        edge.halfScreenY = (helpFrameRightY[line] - helpFrameHeights[height] * .5f) - 1.0f;
    DrawScreenSpaceFill(&panel);
    DrawScreenSpaceFill(&edge);
    if (!side)
        edge.halfScreenY = helpFrameHeights[height] * .5f + helpFrameLeftY[line] + 1.0f;
    else
        edge.halfScreenY = helpFrameHeights[height] * .5f + helpFrameRightY[line] + 1.0f;
    DrawScreenSpaceFill(&edge);
    edge.halfScreenX = (helpFrameX[column] - helpFrameWidths[width] * .5f) - 1.0f;
    if (!side)
        edge.halfScreenY = helpFrameLeftY[line];
    else
        edge.halfScreenY = helpFrameRightY[line];
    edge.scaledWidth = 2;
    edge.scaledHeight = (int16_t)(helpFrameHeights[height] + 2.0f);
    edge.colour = helpBorderColours[colour];
    DrawScreenSpaceFill(&edge);
    edge.halfScreenX = helpFrameWidths[width] * .5f + helpFrameX[column] + 1.0f;
    DrawScreenSpaceFill(&edge);
#else
    ScreenSpaceFillParams edge;
    ScreenSpaceFillParams panel;
    panel.halfScreenX = helpFrameX[column];
    panel.halfScreenY = helpFrameY[side != 0][line];
    panel.scaledWidth = helpFrameWidths[width];
    panel.scaledHeight = helpFrameHeights[height];
    panel.positionScaleX = panel.positionScaleY = 1.0f;
    panel.angle = 0;
    panel.colour = helpFrameColours[colour];
    panel.maxExtent = 14.0f;

    edge.scaledWidth = ((int16_t)(panel.scaledWidth + 2));
    edge.scaledHeight = 2;
    edge.positionScaleX = edge.positionScaleY = 1.0f;
    edge.angle = 0;
    edge.colour = helpBorderColours[colour];
    edge.maxExtent = 14.0f;
    edge.halfScreenX = panel.halfScreenX;
    edge.halfScreenY = (panel.halfScreenY - ((float)(panel.scaledHeight)) * .5f) - 1.0f;
    DrawScreenSpaceFill(&panel);
    DrawScreenSpaceFill(&edge);
    edge.halfScreenY = ((float)(panel.scaledHeight)) * .5f + panel.halfScreenY + 1.0f;
    DrawScreenSpaceFill(&edge);
    edge.halfScreenX = (panel.halfScreenX - ((float)(panel.scaledWidth)) * .5f) - 1.0f;
    edge.halfScreenY = panel.halfScreenY;
    edge.scaledWidth = 2;
    edge.scaledHeight = ((int16_t)(panel.scaledHeight + 2));
    DrawScreenSpaceFill(&edge);
    edge.halfScreenX = ((float)(panel.scaledWidth)) * .5f + panel.halfScreenX + 1.0f;
    DrawScreenSpaceFill(&edge);
#endif
}

#if defined(HELP_MULTIBYTE)
#include "s1/ui_help_format_dc.inc"
#undef HELP_MULTIBYTE
#endif

#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_JP)
static void DrawHelpRowIcon(int8_t line, int8_t icon, float x) {
    helpButton.halfScreenX = x;
    helpButton.halfScreenY = 232.0f;
    helpButton.scaledWidth = 32;
    helpButton.scaledHeight = 32;
    helpButton.positionScaleX = 1.2f;
    helpButton.positionScaleY = 1.2f;
    if (icon == 8) {
        helpButton.scaledWidth = 64;
        helpButton.scaledHeight = 64;
        helpButton.positionScaleX = 1.0f;
        helpButton.positionScaleY = .8f;
        helpButton.halfScreenY += 5.0f;
    }
    helpButton.pvrSurfaceIndex = helpButtonIcons[icon];
    helpButton.halfScreenY = helpRows[line] + 232.0f;
    AdjustScreenSpaceWithParams(&helpButton, helpButtonColours[icon], 0);
}

static void MapJapaneseHelpToken(void) {
    uint8_t language = GetLanguage();
    if (language) {
        switch ((int8_t)g_currentHelpTokenId) {
        case 0: g_currentHelpTokenId = 65; break;
        case 1: g_currentHelpTokenId = 66; break;
        case 2: g_currentHelpTokenId = 67; break;
        case 3: g_currentHelpTokenId = 69; break;
        case 4: g_currentHelpTokenId = 70; break;
        case 5: g_currentHelpTokenId = 71; break;
        case 6: g_currentHelpTokenId = 72; break;
        case 7: g_currentHelpTokenId = 73; break;
        case 8: g_currentHelpTokenId = 76; break;
        case 9: g_currentHelpTokenId = 77; break;
        case 10: g_currentHelpTokenId = 78; break;
        case 11: g_currentHelpTokenId = 105; break;
        case 12: g_currentHelpTokenId = 116; break;
        case 13: g_currentHelpTokenId = 115; break;
        case 14: g_currentHelpTokenId = 83; break;
        case 15: g_currentHelpTokenId = 84; break;
        case 16: g_currentHelpTokenId = 85; break;
        case 17: g_currentHelpTokenId = 86; break;
        case 18: g_currentHelpTokenId = 87; break;
        case 19: g_currentHelpTokenId = 88; break;
        case 20: g_currentHelpTokenId = 89; break;
        case 22: g_currentHelpTokenId = 91; break;
        case 23: g_currentHelpTokenId = 92; break;
        case 24: g_currentHelpTokenId = 93; break;
        case 25: g_currentHelpTokenId = 94; break;
        case 26: g_currentHelpTokenId = 95; break;
        case 27: g_currentHelpTokenId = 74; break;
        case 28: g_currentHelpTokenId = 75; break;
        case 29: g_currentHelpTokenId = 68; break;
        case 30: g_currentHelpTokenId = 96; break;
        case 31: g_currentHelpTokenId = 79; break;
        case 32: g_currentHelpTokenId = 80; break;
        case 33: g_currentHelpTokenId = 81; break;
        case 34: g_currentHelpTokenId = 82; break;
        case 35: g_currentHelpTokenId = 90; break;
        case 36: g_currentHelpTokenId = 97; break;
        case 37: g_currentHelpTokenId = 98; break;
        case 38: g_currentHelpTokenId = 99; break;
        case 43: g_currentHelpTokenId = 100; break;
        case 44: g_currentHelpTokenId = 101; break;
        case 45: g_currentHelpTokenId = 102; break;
        case 46: g_currentHelpTokenId = 103; break;
        case 47: g_currentHelpTokenId = 104; break;
        case 51: g_currentHelpTokenId = 106; break;
        case 52: g_currentHelpTokenId = 107; break;
        case 53: g_currentHelpTokenId = 108; break;
        case 54: g_currentHelpTokenId = 109; break;
        case 55: g_currentHelpTokenId = 110; break;
        case 56: g_currentHelpTokenId = 111; break;
        case 57: g_currentHelpTokenId = 112; break;
        case 58: g_currentHelpTokenId = 113; break;
        case 59: g_currentHelpTokenId = 114; break;
        case 61: g_currentHelpTokenId = 117; break;
        case 62: g_currentHelpTokenId = 118; break;
        case 63: g_currentHelpTokenId = 119; break;
        case 64: g_currentHelpTokenId = 120; break;
        }
    }
    if (++g_playerStats.pages.helpCounts[(int8_t)g_currentHelpTokenId] == 0)
        --g_playerStats.pages.helpCounts[(int8_t)g_currentHelpTokenId];
}

void UI_HELPFormatText(const char *text) {
    int8_t character;
    while ((character = *text++) != 0) {
        if (character == '0') {
            *helpTextCursor = '\0';
            if ((*helpLengthCursor = (int16_t)(strlen(helpText) / 2 - 1)) >= 0) {
                *helpSurfaceCursor = (int16_t)WIND_CreateLeftAlignedTextSurface(
                    ((const MapControlData *)HLib_GetTaskDataForTask(g_mapControlTask))->windTask,
                    helpText, helpRunWidths[*helpLengthCursor], 0xffff, 0xf000, 1);
            }
            helpTextCursor = helpText;
            ++helpSurfaceCursor;
            ++helpLengthCursor;
        } else if (character >= 'A' && character <= 'Z') {
            UI_HELPFormatText(helpPhrases[(int16_t)(character - 'A')]);
        } else if (character >= 'a' && character <= 'z') {
            UI_HELPFormatText(helpPhrases[(int16_t)(character - 'a' + 26)]);
        } else {
            *helpTextCursor++ = character;
            *helpTextCursor++ = *text++;
        }
    }
}

void UI_HELPMeasureText(const char *text) {
    int8_t character;
    while ((character = *text++) != 0) {
        if (character == '0') {
            if (helpRunLength)
                helpTextWidth += helpRunWidths[helpRunLength - 1];
            helpRunLength = 0;
        } else if (character >= 'A' && character <= 'Z') {
            UI_HELPMeasureText(helpPhrases[(int16_t)(character - 'A')]);
        } else if (character >= 'a' && character <= 'z') {
            UI_HELPMeasureText(helpPhrases[(int16_t)(character - 'a' + 26)]);
        } else {
            ++text;
            ++helpRunLength;
        }
    }
}
#endif

static void DrawHelpMarker(int8_t line, float x, float y) {
    ScreenSpaceFillParams marker;
    marker.scaledWidth = 10;
    marker.scaledHeight = 10;
    marker.positionScaleX = marker.positionScaleY = 1.0f;
    marker.angle = 0;
    marker.colour = 0xffff0000U;
    marker.maxExtent = 17.0f;
#if defined(SHENMUE_S1_SHC) && defined(SHENMUE_TARGET_S1_DC_JP)
    marker.halfScreenX = x;
    marker.halfScreenY = helpRows[line] + y + 232.0f;
#else
    marker.halfScreenX = x + 18.0f;
    marker.halfScreenY = SHEN_FMA(40.0f, ((float)(line)), y) + 56.0f;
#endif
    DrawScreenSpaceFill(&marker);
}

#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const int16_t kHelpTextWidths[28] = {
    32, 64, 128, 128, 256, 256, 256, 256, 256, 512, 512, 512, 512, 512, 512, 512, 512, 512, 512, 1024, 1024, 1024, 1024, 64, 128, 256, 512, 1024};
#endif

#if (SHENMUE_IS_DC && SHENMUE_IS_DEMO)
const float kHelpRows[10] = {
    -176.0f, -136.0f, -96.0f, -56.0f, -16.0f, 24.0f, 64.0f, 104.0f, 144.0f, 184.0f};
const uint32_t kHelpIconColours[14] = {
    0xff0f0f0fU, 0xff0f0f0fU, 0xff3f0000U, 0xff00003fU, 0xff3f3f00U, 0xff003f00U, 0xbf000000U, 0xbf000000U, 0xff0f0f0fU, 0xff000000U,
    0xff003f00U, 0xff000000U, 0xff000000U, 0xff000000U};
const int16_t kHelpIconSurfaces[14] = {
    37, 30, 18, 19, 23, 24, 35, 36, 32, 39,
    108, 44, 27, 27};

const float kHelpCoordinates[68] = {
    216.0f, 216.0f, 224.0f, 224.0f, 224.0f, 224.0f, 216.0f, 224.0f, 224.0f, 230.0f,
    232.0f, 224.0f, 224.0f, 224.0f, 224.0f, 0.0f, 320.0f, 288.0f, 320.0f, 284.0f,
    320.0f, 320.0f, 320.0f, 320.0f, 320.0f, 320.0f, 320.0f, 320.0f, 320.0f, 320.0f,
    320.0f, 136.0f, 120.0f, 120.0f, 120.0f, 128.0f, 128.0f, 136.0f, 128.0f, 128.0f,
    120.0f, 120.0f, 128.0f, 128.0f, 128.0f, 128.0f, 56.0f, 96.0f, 136.0f, 176.0f,
    216.0f, 256.0f, 296.0f, 336.0f, 376.0f, 416.0f, 75.0f, 115.0f, 155.0f, 195.0f,
    235.0f, 275.0f, 315.0f, 355.0f, 395.0f, 320.0f, 165.0f, 475.0f};

const int16_t kHelpFrameDimensions[12] = {
    46, 86, 126, 166, 206, 246, 286, 326, 366, 580,
    290, 0};
const uint32_t kHelpPanelColours[4] = {
    0x3b8c0000U, 0x3b00008cU, 0x3b008c00U, 0x3b8c8c00U};
const uint32_t kHelpEdgeColours[4] = {
    0xffc04040U, 0xff4040c0U, 0xff40c040U, 0xffc0c040U};
const float kHelpTextX[5] = {
    0.0f, 96.0f, 160.0f, 288.0f, 544.0f};
const float kHelpOffsetX[5] = {
    0.0f, 32.0f, 96.0f, 160.0f, 224.0f};
#endif
