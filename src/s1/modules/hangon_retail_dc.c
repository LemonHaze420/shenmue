#include "shenmue_dc.h"

#define ENUM_VALUE(type, name) name
#include "s1/modules/arcade_retail_dc.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S1
#include "platform/dc/sdk_dc.h"
#include "s1/arcade_scores_dc.h"
#include "s1/boot_dc.h"
#include "s1/character_models_retail_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/task/time_dc.h"
#include <string.h>

void ReleaseWeatherTextureSurfaces();
HangOnModuleHost g_hangOnModuleHost = SHEN_ZERO;
#if defined(SHENMUE_S1_SHC)
ArcadeScoreEntry *g_spaceHarrierScoreTable = g_spaceHarrierScores;
#endif
ArcadeScoreEntry *g_hangOnScoreTable = g_hangOnScores;

#if defined(SHENMUE_S1_SHC)
void Arcade_InitDefaultHangOnRanking() {
    size_t i;
    memset(g_hangOnScoreTable, 0, sizeof(g_hangOnScores));
    memcpy(g_hangOnScoreTable, kHangOnDefaultRankingImage, sizeof(g_hangOnScores));
    for (i = 0; i < 20; ++i)
        g_hangOnScoreTable[i].score = DecodeArcadeScoreBcd(kHangOnDefaultRankingImage[i]);
}
#endif

void HangOnCreate(TaskData *parameter) {
    GameDateTime current;
    SHEN_BYTE audioWork[0x44];
    HangOnModuleWork work;
    int32_t previousCredits;
    int32_t statistics;
    EmulatorSessionContext *session;
    const GameDateTime *deadline;
    const ArcadeScoreEntry *source;
    HangOnModuleRanking *entry;
    uint32_t score;
    register uint32_t bestScore;
    int32_t index;
    bool play = true;
    memset(&work, 0, sizeof(work));
    memset(audioWork, 0, sizeof(audioWork));
    session = GetEmulatorSession();
    session->result = -1;
    session->mode = 2;
    session->deadlinePacked = 0;
    session->systemSoundMode = SOND_GetSystemOutputMode();
    session->lastScoreBcd = 0;
    session->flags = 0;
    session->elapsedFrames = 0;
    if (((const ModuleTaskData *)(parameter))->previousModule == ENUM_VALUE(SystemModule, Map)) {
        shenGetCurrentDateTime(&current);
        session->currentTimePacked = (((uint32_t)(((int32_t)(((int8_t)(current.hours)))))) << 16) |
            (((uint32_t)(((int32_t)(((int8_t)(current.minutes)))))) << 8) | ((uint32_t)(((int32_t)(((int8_t)(current.seconds))))));
        deadline = GetArcadeDeadline();
        if (deadline) {
            if (CompareDates(&current, deadline) != ENUM_VALUE(DateComparisonResult, lessThan)) {
                play = false;
            } else {
                session->deadlinePacked = (((uint32_t)(((int32_t)(((int8_t)(deadline->hours)))))) << 16) |
                    (((uint32_t)(((int32_t)(((int8_t)(deadline->minutes)))))) << 8) | ((uint32_t)(((int32_t)(((int8_t)(deadline->seconds))))));
                if (current.day != deadline->day)
                    session->deadlinePacked |= 0x1000000U;
            }
        } else {
            session->deadlinePacked = 0x7f000000;
        }
        if (session->credits == -1) {
            work.demo = 1;
            statistics = 2;
        } else {
            statistics = 1;
        }
    } else {
        session->currentTimePacked = 0;
        session->credits = -1;
        statistics = 0;
    }
    previousCredits = session->credits;
    if (play) {
        ReleaseBuiltInCharacterModels();
        if (((const ModuleTaskData *)(parameter))->previousModule == ENUM_VALUE(SystemModule, Map))
            ReleaseWeatherTextureSurfaces();
        if (HLib_ReserveMemBlock(kArcadeWorkAddress, kArcadeWorkBytes, TASK_HANG)) {
            memset(((void *)(kArcadeWorkAddress)), 0, kArcadeWorkBytes);
            shenLoadFile("hangon", "hangon.emu", ((void *)(kArcadeWorkAddress)), -1);
            shenLoadFile("hangon", "HANGON.BIN", ((void *)(kHangOnImageAddress)), -1);
            SubmitFrame();
            SubmitFrame();
            RegisterInterruptCallback(nullptr);
            RegisterWeatherTaskCallback(nullptr);
            if (((const ModuleTaskData *)(parameter))->previousModule == ENUM_VALUE(SystemModule, Map) && session->credits == -1) {
                play = false;
            } else {
                source = g_hangOnScoreTable;
                for (index = 0; index < 20; ++index) {
                    entry = &(work.rankings[index]);
                    EncodeArcadeScoreBcd(((int32_t)(source->score)), entry->scoreBcd);
                    entry->initials[0] = source->initials[0];
                    entry->initials[1] = source->initials[1];
                    entry->initials[2] = source->initials[2];
                    entry->initials[3] = ((char)(source->reserved[0]));
                    entry->retained = *((const uint32_t *)(source->reserved + 1));
                    ++source;
                }
                play = true;
            }
            g_hangOnModuleHost.audioWork = audioWork;
            g_hangOnModuleHost.work = &work;
            ((void (*)(HangOnModuleHost *, EmulatorSessionContext *))(kHangOnEntryAddress))(&g_hangOnModuleHost, session);
            score = session->lastScoreBcd;
            session->lastScoreBcd = ((score & 0xffU) << 24) | ((score & 0xff00U) << 8) | ((score & 0xff0000U) >> 8) | (score >> 24);
            bestScore = DecodeArcadeScoreBcd(((const uint8_t *)(&session->lastScoreBcd)));
            if (((const ModuleTaskData *)(parameter))->previousModule == ENUM_VALUE(SystemModule, Map)) {
                current.hours = ((uint8_t)(session->currentTimePacked >> 16));
                current.minutes = ((uint8_t)(session->currentTimePacked >> 8));
                if (session->currentTimePacked & 0xff000000U)
                    ++current.day;
                SetNewDateTime(&(current));
            }
            if (play) {
                memcpy(g_hangOnScoreTable, work.rankings, sizeof(work.rankings));
                for (index = 0; index < 20; ++index)
                    g_hangOnScoreTable[index].score = DecodeArcadeScoreBcd(work.rankings[index].scoreBcd);
            }
            if (statistics) {
                PlayerStatShadowRecord *const records = g_playerStatShadowRecords;
                if (records[statistics + 1].bestValue < bestScore)
                    records[statistics + 1].bestValue = bestScore;
                previousCredits -= session->credits;
                records[statistics + 1].count += previousCredits;
                records[statistics + 1].accumulatedValue += session->elapsedFrames >> 1;
                RecordArcadeFrames(session->elapsedFrames >> 1);
            }
            HLib_FreeTaskDataDefault(((TaskData *)(kArcadeWorkAddress)));
            SubmitFrame();
        }
        SubmitFrame();
        Reinit_Shenmue();
    }
    HLib_UpdateTaskQueue(((const ModuleTaskData *)(parameter))->previousModule, 0);
}

#endif
