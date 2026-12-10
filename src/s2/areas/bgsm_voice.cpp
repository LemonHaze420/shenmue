#include "s2/areas/area_bgsm.hpp"
#if !defined(SHENMUE_EVENT_OVERLAY)
#include "s2/conversation.hpp"
#include "s2/event_queued.hpp"
#include "s2/input.hpp"
#include <cstring>
namespace shenmue::s2::areas {
std::int32_t bgsmVoiceCount{};
char bgsmVoices[16][12]{}, bgsmVoicePrefixes[4][16]{}, bgsmMessage[52]{};
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void BgsmWaitVoice(void *data) {
    BgsmVoiceWork *work = data;
    if (!FTBL.cvsHasValidConverseData(0)) {
        if (bgsmVoices[work->index][0]) {
            EVT_AT_SetVoice(bgsmVoices[work->index], work->delay);
            if (work->delay > 0)
                FTBL.HLib_SetupTaskDelay(work->delay);
            ++work->index;
            work->conversationFrames = 0;
            if (bgsmVoices[work->index][0])
                return;
            if (!(work->flags & 0x20000000))
                return;
        }
        if (work->parent)
            FTBL.HLib_ResolveDeferredCallback(work->parent);
        FTBL.HLib_DestroyCurrentTask();
    } else {
        if (work->conversationFrames++ > 600)
            FTBL.scenCvsCtrlFree(0);
        if ((work->flags & 0x40000000) && FTBL.CheckMediatedDoublePress())
            FTBL.scenCvsCtrlFree(0);
    }
}
#else
void BgsmWaitVoice(void *data) {
    BgsmVoiceWork &work = *static_cast<BgsmVoiceWork *>(data);
    if (cvsHasValidConverseData(nullptr)) {
        if (work.conversationFrames++ > 600)
            scenCvsCtrlFree(nullptr);
        if ((work.flags & 0x40000000U) && CheckMediatedDoublePress())
            scenCvsCtrlFree(nullptr);
        return;
    }
    const char *voice = bgsmVoices[work.index];
    if (*voice) {
        EVT_AT_SetVoice(voice, 1, work.delay);
        if (work.delay > 0)
            HLib::SetupTaskDelay(work.delay);
        ++work.index;
        work.conversationFrames = 0;
        if (bgsmVoices[work.index][0] || !(work.flags & 0x20000000U))
            return;
    }
    if (work.parent)
        HLib::ResolveDeferredCallback(work.parent);
    HLib::DestroyCurrentTask();
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void BgsmQueueVoices(HLibTask *parent, int delay, unsigned int flags, int startDelay) {
    HLibTask *task = FTBL.HLib_EnqueueTaskWithParameter(BgsmWaitVoice, 6, 11, sizeof(BgsmVoiceWork), BGSM_TASK);
    BgsmVoiceWork *work;
    if (startDelay > 0)
        FTBL.HLib_SetupTimedTask(task, startDelay);
    work = FTBL.HLib_GetTaskParameter(task);
    work->delay = delay;
    work->flags = flags;
    work->parent = parent;
    work->index = 0;
    work->reserved0c = 0;
    work->conversationFrames = 0;
    bgsmVoices[bgsmVoiceCount][0] = 0;
    bgsmVoiceCount = 0;
    if (work->parent)
        FTBL.HLib_SetupTimedTask(work->parent, 0);
}
#else
void BgsmQueueVoices(HLib::Task *parent, std::uint32_t flags) {
    HLib::Task *task = HLib::EnqueueTaskWithParameter(BgsmWaitVoice, 6, 0x0b, sizeof(BgsmVoiceWork), BGSM_TASK);
    if (!task)
        return;
    BgsmVoiceWork *work = static_cast<BgsmVoiceWork *>(HLib::GetTaskParameter(task));
    work->parent = parent;
    work->delay = 8;
    work->flags = flags;
    work->index = 0;
    work->reserved10 = 0;
    work->conversationFrames = 0;
    bgsmVoices[bgsmVoiceCount][0] = 0;
    bgsmVoiceCount = 0;
    if (parent)
        HLib::SetupTimedTask(parent, 0);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void BgsmSetVoicePrefix(int speaker, const char *prefix) {
    strcpy(bgsmVoicePrefixes[speaker], prefix);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void BgsmAppendVoice(int speaker, const char *suffix) {
    strcpy(bgsmVoices[bgsmVoiceCount], bgsmVoicePrefixes[speaker]);
    strcat(bgsmVoices[bgsmVoiceCount], suffix);
    ++bgsmVoiceCount;
}
#else
void BgsmAppendVoice(std::int32_t speaker, const char *suffix) {
    char *voice = bgsmVoices[bgsmVoiceCount++];
    std::strcpy(voice, bgsmVoicePrefixes[speaker]);
    std::strcat(voice, suffix);
}
#endif
#if defined(SHENMUE_EVENT_OVERLAY)
void BgsmPlayVoice(int speaker, const char *suffix, int delay) {
    char voice[64];
    strcpy(voice, bgsmVoicePrefixes[speaker]);
    strcat(voice, suffix);
    EVT_AT_SetVoice(voice, delay);
}
#else
void BgsmPlayVoice(std::int32_t speaker, const char *suffix) {
    char voice[64];
    std::strcpy(voice, bgsmVoicePrefixes[speaker]);
    std::strcat(voice, suffix);
    EVT_AT_SetVoice(voice, 1, 0);
}
#endif
#if !defined(SHENMUE_EVENT_OVERLAY)
} // namespace shenmue::s2::areas
#endif
