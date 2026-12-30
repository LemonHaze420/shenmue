#include "s2/areas/area_ksht.hpp"
#include "s2/event_runtime.hpp"
#include "s2/input.hpp"
#include <cstring>
namespace shenmue::s2::areas {
namespace {
struct KshtSubtitleRecord {
    std::int32_t frames;
    char text[80];
};
static_assert(sizeof(KshtSubtitleRecord) == 84);
const KshtSubtitleRecord subtitles[]{
    {.frames = 45, .text = "●青莎花"},
    {.frames = 60, .text = "もう少し待ってね"},
    {.frames = 60, .text = "あ、涼。おはよう。"},
    {.frames = 45, .text = "●青おはよう"},
    {.frames = 105, .text = "今、お弁当の準備をしているの。＆もう少し待ってね。"},
    {.frames = 45, .text = "●青そろそろいくか"},
    {.frames = 75, .text = "●青寝室には入らない方がいいな"},
};
struct KshtSubtitleState {
    HLib::Task *task;
    std::int32_t read, write, count, active, countdown;
    std::int32_t messages[16], delays[16];
    std::uint32_t reserved9c;
};
static_assert(sizeof(KshtSubtitleState) == 0xa0 && offsetof(KshtSubtitleState, messages) == 0x1c);
KshtSubtitleState subtitleState;
void KshtSubtitleCallback(void *) {
    if (subtitleState.active == 1) {
        if (subtitleState.delays[subtitleState.read]) {
            --subtitleState.delays[subtitleState.read];
            return;
        }
        --subtitleState.countdown;
        if (GetCurrentControlInput(INPUT_PRESSED) & 0x600)
            subtitleState.countdown = 0;
        else if (subtitleState.countdown > 0)
            return;
        ctrlStopSubtitles();
        --subtitleState.count;
        subtitleState.active = 0;
        subtitleState.read = (subtitleState.read + 1) & 15;
    } else if (subtitleState.count) {
        subtitleState.active = 1;
        const KshtSubtitleRecord &record = subtitles[subtitleState.messages[subtitleState.read]];
        subtitleState.countdown = record.frames;
        dbgPrintEventMessage(record.text);
    }
}
} // namespace
void ResetKshtSubtitles() {
    std::memset(&subtitleState, 0, sizeof(subtitleState));
}
void StartKshtSubtitles() {
    subtitleState.task = HLib::EnqueueTaskWithoutParameter(KshtSubtitleCallback, 4, 0x0b, static_cast<std::int32_t>(SHEN_NAME(kshS)));
    subtitleState.read = 0;
    subtitleState.write = 0;
    subtitleState.count = 0;
    subtitleState.active = 0;
    subtitleState.countdown = 0;
    std::memset(subtitleState.messages, 0, sizeof(subtitleState.messages));
    std::memset(subtitleState.delays, 0, sizeof(subtitleState.delays));
}
void QueueKshtSerif(std::int32_t message, std::int32_t delay) {
    if (subtitleState.count < 16) {
        ++subtitleState.count;
        subtitleState.messages[subtitleState.write] = message;
        subtitleState.delays[subtitleState.write] = delay;
        subtitleState.write = (subtitleState.write + 1) & 15;
    }
}
} // namespace shenmue::s2::areas
