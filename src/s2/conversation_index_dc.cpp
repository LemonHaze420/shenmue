#include "s2/conversation_playback_dc.hpp"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "s2/map_info.hpp"
#include <cstring>
#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
#include "s2/hlib.hpp"
#include "s2/map_control_dc.hpp"
#include "s2/scenario_dc.hpp"
#endif

namespace shenmue {
namespace s2 {

// @verified - d
const ConversationIndexEntry *FindConversationIndexEntry(const std::uint32_t *index, const char *code) {
    const MapInfoChunk *table = FindNativeChunk("TABL", reinterpret_cast<MapInfoChunk *>(const_cast<std::uint32_t *>(index)));
    if (!table)
        return 0;
    table++;
    const ConversationIndexBucket *bucket =
        reinterpret_cast<const ConversationIndexBucket *>(FindNativeChunk("SIDX", reinterpret_cast<MapInfoChunk *>(const_cast<std::uint32_t *>(index))));
    if (!bucket)
        return 0;
    bucket++;
    const std::uint32_t *const words = reinterpret_cast<const std::uint32_t *>(code);
    const std::uint32_t firstWord = words[0], middleWord = words[1], lastWord = words[2];
    while (bucket->prefix != CONVERSATION_INDEX_END) {
        if (bucket->prefix == firstWord) {
            const ConversationIndexEntry *entry = reinterpret_cast<const ConversationIndexEntry *>(table) + bucket->firstEntry;
            std::uint32_t prefix = reinterpret_cast<const std::uint32_t *>(entry->code)[0];
            while (firstWord == prefix) {
                const std::uint32_t middle = reinterpret_cast<const std::uint32_t *>(entry->code)[1];
                if (middleWord == middle) {
                    const std::uint32_t tail = reinterpret_cast<const std::uint32_t *>(entry->code)[2];
                    if (lastWord == tail)
                        return entry;
                }
                ++entry;
                prefix = reinterpret_cast<const std::uint32_t *>(entry->code)[0];
            }
        }
        ++bucket;
    }
    return 0;
}

#if !SHENMUE_TARGET_S2_DC_JP_GAMEJAM
namespace {
struct ConversationIndexBEntry {
    std::uint32_t middle, tail;
    std::uint16_t audioEntry, packetEntry;
    std::int32_t packetOffset;
};
struct ConversationIndexCEntry {
    std::uint32_t middle, tail;
    std::uint16_t audioEntry, offsetWords;
};
struct ConversationIndexCGroup {
    std::uint32_t prefix;
    std::uint16_t firstEntry, packetEntry;
};
struct ConversationIndexDEntry {
    std::uint32_t tail;
    std::uint16_t audioEntry, offsetWords;
};
struct ConversationIndexDGroup {
    std::uint32_t prefix, middle;
    std::uint16_t firstEntry, packetEntry;
};
ConversationIndexEntry indexBRecord = {}, indexCRecord = {}, indexDRecord = {};
enum { compactIndexEnd = SHEN_NAME4('e', 'N', 'D', 'i') };
}

// @verified - d
const ConversationIndexEntry *FindConversationIndexBEntry(const std::uint32_t *index, const char *code) {
    const MapInfoChunk *table = FindNativeChunk("TABL", reinterpret_cast<MapInfoChunk *>(const_cast<std::uint32_t *>(index)));
    if (!table)
        return 0;
    table++;
    const ConversationIndexBucket *bucket =
        reinterpret_cast<const ConversationIndexBucket *>(FindNativeChunk("SIDX", reinterpret_cast<MapInfoChunk *>(const_cast<std::uint32_t *>(index))));
    if (!bucket)
        return 0;
    bucket++;
    const std::uint32_t *const key = reinterpret_cast<const std::uint32_t *>(code);
    const std::uint32_t firstWord = key[0], middleWord = key[1], lastWord = key[2];
    while (bucket->prefix != compactIndexEnd) {
        if (bucket->prefix == firstWord) {
            std::int32_t position = static_cast<std::int32_t>(bucket->firstEntry);
            const ConversationIndexBEntry *entry = reinterpret_cast<const ConversationIndexBEntry *>(table) + position;
            const std::int32_t end = static_cast<std::int32_t>((bucket + 1)->firstEntry);
            for (; position < end; ++position, ++entry) {
                if (middleWord == entry->middle && lastWord == entry->tail) {
                    std::uint32_t *const words = reinterpret_cast<std::uint32_t *>(indexBRecord.code);
                    words[0] = firstWord;
                    words[1] = middleWord;
                    words[2] = lastWord;
                    indexBRecord.audioEntry = entry->audioEntry;
                    indexBRecord.packetEntry = entry->packetEntry;
                    indexBRecord.packetOffset = entry->packetOffset;
                    return &indexBRecord;
                }
            }
        }
        ++bucket;
    }
    return 0;
}

// @verified - d
const ConversationIndexEntry *FindConversationIndexCEntry(const std::uint32_t *index, const char *code) {
    const MapInfoChunk *table = FindNativeChunk("TABL", reinterpret_cast<MapInfoChunk *>(const_cast<std::uint32_t *>(index)));
    if (!table)
        return 0;
    table++;
    const ConversationIndexCGroup *bucket =
        reinterpret_cast<const ConversationIndexCGroup *>(FindNativeChunk("SIXC", reinterpret_cast<MapInfoChunk *>(const_cast<std::uint32_t *>(index))));
    if (!bucket)
        return 0;
    bucket++;
    const std::uint32_t *const key = reinterpret_cast<const std::uint32_t *>(code);
    const std::uint32_t firstWord = key[0], middleWord = key[1], lastWord = key[2];
    while (bucket->prefix != compactIndexEnd) {
        if (bucket->prefix == firstWord) {
            const ConversationIndexCEntry *entry = reinterpret_cast<const ConversationIndexCEntry *>(table) + bucket->firstEntry;
            std::int32_t position = bucket->firstEntry;
            const std::int32_t end = (bucket + 1)->firstEntry;
            for (; position < end; ++position, ++entry) {
                if (middleWord == entry->middle && lastWord == entry->tail) {
                    std::uint32_t *const words = reinterpret_cast<std::uint32_t *>(indexCRecord.code);
                    words[0] = firstWord;
                    words[1] = middleWord;
                    words[2] = lastWord;
                    indexCRecord.audioEntry = entry->audioEntry;
                    indexCRecord.packetEntry = bucket->packetEntry;
                    indexCRecord.packetOffset = static_cast<std::uint32_t>(entry->offsetWords) << 2U;
                    return &indexCRecord;
                }
            }
        }
        ++bucket;
    }
    return 0;
}

// @verified - d
const ConversationIndexEntry *FindConversationIndexDEntry(const std::uint32_t *index, const char *code) {
    const MapInfoChunk *table = FindNativeChunk("TABL", reinterpret_cast<MapInfoChunk *>(const_cast<std::uint32_t *>(index)));
    if (!table)
        return 0;
    table++;
    const MapInfoChunk *const search = FindNativeChunk("SIXD", reinterpret_cast<MapInfoChunk *>(const_cast<std::uint32_t *>(index)));
    if (!search)
        return 0;
    const ConversationIndexDGroup *bucket = reinterpret_cast<const ConversationIndexDGroup *>(search + 1);
    std::uint32_t key[3] = {0x5f5f5f5fU, 0x5f5f5f5fU, 0x5f5f5f5fU};
    const char *source = code + 11;
    char *destination = reinterpret_cast<char *>(key) + 11;
    std::int32_t remaining = 12;
    do {
        if (*source)
            *destination-- = *source;
        --source;
    } while (--remaining);
    const std::uint32_t firstWord = key[0], middleWord = key[1], lastWord = key[2];
    while (bucket->middle != compactIndexEnd) {
        if (bucket->middle == middleWord && bucket->prefix == firstWord) {
            const ConversationIndexDEntry *entry = reinterpret_cast<const ConversationIndexDEntry *>(table) + bucket->firstEntry;
            std::int32_t position = bucket->firstEntry;
            const std::int32_t end = (bucket + 1)->firstEntry;
            for (; position < end; ++position, ++entry) {
                if (lastWord == entry->tail) {
                    std::uint32_t *const words = reinterpret_cast<std::uint32_t *>(indexDRecord.code);
                    words[0] = firstWord;
                    words[1] = middleWord;
                    words[2] = lastWord;
                    indexDRecord.audioEntry = entry->audioEntry;
                    indexDRecord.packetEntry = bucket->packetEntry;
                    indexDRecord.packetOffset = static_cast<std::uint32_t>(entry->offsetWords) << 2U;
                    return &indexDRecord;
                }
            }
        }
        ++bucket;
    }
    return 0;
}

shen_name ResolveConversationSpeaker(shen_name speaker);
void PrepareConversationPacketSubtitles(HLib::Task *scenarioTask, const char *text, std::int32_t speakerName);

void ApplyConversationPacket(void *packet, ConversationBuffer &buffer) {
    MapInfoChunk *const first = static_cast<MapInfoChunk *>(packet);
    ConversationBuffer *const target = &buffer;
    MapInfoChunk *chunk;
    const MapControlData *const control = reinterpret_cast<const MapControlData *>(HLib::GetTaskParameter(g_mapControlTask));
    const shen_name speaker = target->speaker;
    HLib::Task *const scenarioTask = control->scenarioTask;
    if (!speaker) {
        chunk = FindNativeChunk("CHID", first);
        if (chunk)
            target->speaker = *reinterpret_cast<const shen_name *>(chunk + 1);
    }
    target->speaker = ResolveConversationSpeaker(target->speaker);
    if (!target->retained58) {
        chunk = FindNativeChunk("STDL", first);
        if (chunk)
            PrepareConversationPacketSubtitles(scenarioTask, reinterpret_cast<const char *>(chunk + 1), target->speaker);
    }
    chunk = FindNativeChunk("CLIP", first);
    if (chunk)
        scenAssignFacialClip(scenarioTask, reinterpret_cast<const std::int16_t *>(chunk + 1), target->speaker);
}
#endif


// @verified - d
bool FindCachedConversationPacket(ConversationPacketBuffer &packet, const char *bankName, std::uint32_t entry, std::int32_t sector) {
    if (packet.sector == sector && packet.entry == entry && !std::strcmp(packet.bankName, bankName))
        return true;
    ConversationBuffer *buffer = g_conversationTaskData->buffers;
    for (std::int32_t count = sizeof(g_conversationTaskData->buffers) / sizeof(g_conversationTaskData->buffers[0]); count; --count, ++buffer) {
        if (buffer->packet != &packet && !buffer->packet->pending && buffer->packet->sector == sector && buffer->packet->entry == entry &&
            !std::strcmp(buffer->packet->bankName, bankName)) {
            std::memcpy(&packet, buffer->packet, sizeof(packet));
            return true;
        }
    }
    return false;
}

} // namespace s2
} // namespace shenmue

#endif
