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
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
const ConversationIndexEntry *FindConversationIndexEntry(const std::uint32_t *index, const char *code) {
    MapInfoChunk *const first = reinterpret_cast<MapInfoChunk *>(const_cast<std::uint32_t *>(index));
    const MapInfoChunk *const table = FindNativeChunk("TABL", first);
    if (!table)
        return 0;
    const ConversationIndexEntry *const entries = reinterpret_cast<const ConversationIndexEntry *>(table + 1);
    const MapInfoChunk *const search = FindNativeChunk("SIDX", first);
    if (!search)
        return 0;
    const ConversationIndexBucket *bucket = reinterpret_cast<const ConversationIndexBucket *>(search + 1);
    std::uint32_t words[3];
    std::memcpy(words, code, sizeof(words));
    while (bucket->prefix != CONVERSATION_INDEX_END) {
        if (bucket->prefix == words[0]) {
            const ConversationIndexEntry *entry = entries + bucket->firstEntry;
            std::uint32_t prefix;
            std::memcpy(&prefix, entry->code, sizeof(prefix));
            while (prefix == words[0]) {
                std::uint32_t middle;
                std::memcpy(&middle, entry->code + 4, sizeof(middle));
                if (middle == words[1]) {
                    std::uint32_t tail;
                    std::memcpy(&tail, entry->code + 8, sizeof(tail));
                    if (tail == words[2])
                        return entry;
                }
                ++entry;
                std::memcpy(&prefix, entry->code, sizeof(prefix));
            }
        }
        ++bucket;
    }
    return 0;
}
#else
const ConversationIndexEntry *FindConversationIndexEntry(const std::uint32_t *index, const char *code) {
    MapInfoChunk *const first = reinterpret_cast<MapInfoChunk *>(const_cast<std::uint32_t *>(index));
    const MapInfoChunk *const table = FindNativeChunk("TABL", first);
    if (table) {
        const ConversationIndexEntry *const entries = reinterpret_cast<const ConversationIndexEntry *>(table + 1);
        const MapInfoChunk *const search = FindNativeChunk("SIDX", first);
        if (search) {
            const ConversationIndexBucket *bucket = reinterpret_cast<const ConversationIndexBucket *>(search + 1);
            const std::uint32_t *const words = reinterpret_cast<const std::uint32_t *>(code);
            const std::uint32_t firstWord = words[0], middleWord = words[1], lastWord = words[2];
            while (bucket->prefix != CONVERSATION_INDEX_END) {
                if (bucket->prefix == firstWord) {
                    const ConversationIndexEntry *entry = entries + bucket->firstEntry;
                    std::uint32_t prefix = reinterpret_cast<const std::uint32_t *>(entry->code)[0];
                    while (prefix == firstWord) {
                        const std::uint32_t middle = reinterpret_cast<const std::uint32_t *>(entry->code)[1];
                        if (middle == middleWord) {
                            const std::uint32_t tail = reinterpret_cast<const std::uint32_t *>(entry->code)[2];
                            if (tail == lastWord)
                                return entry;
                        }
                        ++entry;
                        prefix = reinterpret_cast<const std::uint32_t *>(entry->code)[0];
                    }
                }
                ++bucket;
            }
        }
    }
    return 0;
}
#endif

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

const ConversationIndexEntry *FindConversationIndexBEntry(const std::uint32_t *index, const char *code) {
    MapInfoChunk *const first = reinterpret_cast<MapInfoChunk *>(const_cast<std::uint32_t *>(index));
    const MapInfoChunk *const table = FindNativeChunk("TABL", first);
    if (table) {
        const ConversationIndexBEntry *const entries = reinterpret_cast<const ConversationIndexBEntry *>(table + 1);
        const MapInfoChunk *const search = FindNativeChunk("SIDX", first);
        if (search) {
            const ConversationIndexBucket *bucket = reinterpret_cast<const ConversationIndexBucket *>(search + 1);
            const std::uint32_t *const key = reinterpret_cast<const std::uint32_t *>(code);
            const std::uint32_t firstWord = key[0], middleWord = key[1], lastWord = key[2];
            while (bucket->prefix != compactIndexEnd) {
                if (bucket->prefix == firstWord) {
                    std::int32_t position = static_cast<std::int32_t>(bucket->firstEntry);
                    const ConversationIndexBEntry *entry = entries + position;
                    for (; position < static_cast<std::int32_t>((bucket + 1)->firstEntry); ++position, ++entry) {
                        if (entry->middle == middleWord && entry->tail == lastWord) {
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
        }
    }
    return 0;
}

const ConversationIndexEntry *FindConversationIndexCEntry(const std::uint32_t *index, const char *code) {
    MapInfoChunk *const first = reinterpret_cast<MapInfoChunk *>(const_cast<std::uint32_t *>(index));
    const MapInfoChunk *const table = FindNativeChunk("TABL", first);
    if (table) {
        const ConversationIndexCEntry *const entries = reinterpret_cast<const ConversationIndexCEntry *>(table + 1);
        const MapInfoChunk *const search = FindNativeChunk("SIXC", first);
        if (search) {
            const ConversationIndexCGroup *bucket = reinterpret_cast<const ConversationIndexCGroup *>(search + 1);
            const std::uint32_t *const key = reinterpret_cast<const std::uint32_t *>(code);
            const std::uint32_t firstWord = key[0], middleWord = key[1], lastWord = key[2];
            while (bucket->prefix != compactIndexEnd) {
                if (bucket->prefix == firstWord) {
                    std::int32_t position = bucket->firstEntry;
                    const ConversationIndexCEntry *entry = entries + position;
                    for (; position < (bucket + 1)->firstEntry; ++position, ++entry) {
                        if (entry->middle == middleWord && entry->tail == lastWord) {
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
        }
    }
    return 0;
}

const ConversationIndexEntry *FindConversationIndexDEntry(const std::uint32_t *index, const char *code) {
    MapInfoChunk *const first = reinterpret_cast<MapInfoChunk *>(const_cast<std::uint32_t *>(index));
    const MapInfoChunk *const table = FindNativeChunk("TABL", first);
    if (table) {
        const ConversationIndexDEntry *const entries = reinterpret_cast<const ConversationIndexDEntry *>(table + 1);
        const MapInfoChunk *const search = FindNativeChunk("SIXD", first);
        if (search) {
            std::uint32_t key[3] = {0x5f5f5f5fU, 0x5f5f5f5fU, 0x5f5f5f5fU};
            const char *source = code + 11;
            char *destination = reinterpret_cast<char *>(key) + 11;
            std::int32_t remaining = 12;
            do {
                if (*source)
                    *destination-- = *source;
                --source;
            } while (--remaining);
            const ConversationIndexDGroup *bucket = reinterpret_cast<const ConversationIndexDGroup *>(search + 1);
            const std::uint32_t firstWord = key[0], middleWord = key[1], lastWord = key[2];
            while (bucket->middle != compactIndexEnd) {
                if (bucket->prefix == firstWord && bucket->middle == middleWord) {
                    std::int32_t position = bucket->firstEntry;
                    const ConversationIndexDEntry *entry = entries + position;
                    for (; position < (bucket + 1)->firstEntry; ++position, ++entry) {
                        if (entry->tail == lastWord) {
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
        }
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
