#if SHENMUE_IS_DC && (SHENMUE_IS_DEMO || SHENMUE_IS_S1)
static const uint16_t kDialogueOpeningQuotes[] = {0x2156};

int32_t FindOpeningDialogueQuote(int32_t encoding, ScntDialogueTokenReader *reader) {
    uint16_t (*decode)(uint16_t) = encoding ? DecodeEucJpGlyph : DecodeShiftJisGlyph;
    while (AdvanceDialogueToken(reader)) {
        if (reader->tokenKind == 2) {
            uint16_t glyph = decode(reader->token);
            uint32_t index;
            for (index = 0; index < sizeof(kDialogueOpeningQuotes) / sizeof(kDialogueOpeningQuotes[0]); ++index) {
                if (kDialogueOpeningQuotes[index] == glyph)
                    return 1;
            }
        } else if (!reader->tokenKind) {
            return 0;
        }
    }
    return 0;
}
#endif

int32_t IsDialogueLineBreak(int32_t encoding, uint16_t token) {
    if (!encoding)
        token = DecodeShiftJisGlyph(token);
    else
        token = DecodeEucJpGlyph(token);
    if (token == 0x2175)
        return 1;
    return 0;
}

int32_t IsDialogueQuote(int32_t encoding, uint16_t token) {
    if (!encoding)
        token = DecodeShiftJisGlyph(token);
    else
        token = DecodeEucJpGlyph(token);
    if (token >= 0x2156 && token <= 0x2157)
        return 1;
    return 0;
}

static const uint16_t kDialogueBucket0[] = {0x2139, 0x2465, 0x2529, 0x2576, 0};
static const uint16_t kDialogueBucket1[] = {0x2427, 0x2443, 0x2523, 0};
static const uint16_t kDialogueBucket2[] = {0x2421, 0x2467, 0x2563, 0x2126, 0};
static const uint16_t kDialogueBucket3[] = {0x2429, 0x2525, 0x213c, 0};
static const uint16_t kDialogueBucket4[] = {0x2423, 0x2565, 0x2144, 0x213d, 0};
static const uint16_t kDialogueBucket5[] = {0x2122, 0x2463, 0x2527, 0x2543, 0x2129, 0};
static const uint16_t kDialogueBucket6[] = {0x2123, 0x2425, 0x2521, 0x2567, 0x212a, 0};
static const uint16_t *const kValidDialogueTokenBuckets[] = {
    kDialogueBucket0, kDialogueBucket1, kDialogueBucket2, kDialogueBucket3, kDialogueBucket4, kDialogueBucket5, kDialogueBucket6
};

int32_t IsValidDialogueToken(int32_t encoding, uint16_t token) {
    const uint16_t *bucket;
    if (!encoding)
        token = DecodeShiftJisGlyph(token);
    else
        token = DecodeEucJpGlyph(token);
    bucket = kValidDialogueTokenBuckets[token % 7U];
    while (*bucket) {
        if (*bucket == token)
            return 1;
        ++bucket;
    }
    return 0;
}

uint16_t DecodeDialogueWaitCommand(int32_t encoding, uint16_t token) {
    if (!encoding)
        token = DecodeShiftJisGlyph(token);
    else
        token = DecodeEucJpGlyph(token);
    if (token == 0x217c || token == 0x4044 || token == 0x4056)
        return token;
    return 0;
}

#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
void ConsumeSubtitleTokens(WindEntry *window, ScntDialogueWork *dialogue) {
#include "s1/task/scnt_token_loop_dc.inc"
}

void ConsumeNativeSubtitleTokens(WindEntry *window, ScntDialogueWork *dialogue) {
#include "s1/task/scnt_token_loop_dc.inc"
}
#else
void ConsumeDialogueTokens(ScntDialogueWork *dialogue, WindEntry *window) {
#include "s1/task/scnt_token_loop_dc.inc"
}
#endif
