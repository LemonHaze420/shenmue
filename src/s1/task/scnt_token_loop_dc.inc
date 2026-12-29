    uint32_t result;
    int32_t column;
    int32_t row;
    uint16_t escape = 0;
    for (;;) {
        if (dialogue->reader.tokenReader.token) {
            WIND_GetCursor(window, &column, &row);
            if (column == dialogue->reader.columns - 2) {
                if (dialogue->reader.tokenReader.tokenKind != 2 ||
                    !IsValidDialogueToken(dialogue->reader.tokenReader.encodingMode, dialogue->reader.tokenReader.token))
                    AdvanceWindowRow(window);
            } else if (column > dialogue->reader.columns - 2) {
                AdvanceWindowRow(window);
            }
            if (dialogue->reader.tokenReader.tokenKind == 2) {
                uint16_t command;
                if (IsDialogueLineBreak(dialogue->reader.tokenReader.encodingMode, dialogue->reader.tokenReader.token)) {
                    WIND_GetCursor(window, &column, &row);
#if !SHENMUE_IS_DC || (SHENMUE_IS_S1 && (!defined(SHENMUE_S1_SHC) || !defined(SHENMUE_TARGET_S1_DC_JP)))
                    if (!row || column)
#endif
                        AdvanceWindowRow(window);
                    goto nextToken;
                }
                if (IsDialogueQuote(dialogue->reader.tokenReader.encodingMode, dialogue->reader.tokenReader.token))
                    goto nextToken;
                command = DecodeDialogueWaitCommand(dialogue->reader.tokenReader.encodingMode, dialogue->reader.tokenReader.token);
                switch (command) {
                case 0:
                    if (escape == 0x217c) {
                        escape = command;
                        goto nextToken;
                    }
                    break;
                case 0x217c:
                    if (escape != 0x217c) {
                        escape = command;
                        goto nextToken;
                    }
                    escape = 0;
                    break;
                case 0x4044:
                    if (escape == 0x217c) {
                        WIND_SetWait(window, 1);
                        escape = 0;
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
                        if (!(uint8_t)GetSettingsFlagBit0()) {
#else
                        if ((S1SettingsFlags_Get() & 1U) == 0) {
#endif
                            dialogue->reader.flags |= 1U;
                            return;
                        }
                        goto nextToken;
                    }
                    escape = 0;
                    break;
                case 0x4056:
                    if (escape == 0x217c) {
                        WIND_SetWait(window, 0);
                        escape = 0;
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
                        if (!(uint8_t)GetSettingsFlagBit0()) {
#else
                        if ((S1SettingsFlags_Get() & 1U) == 0) {
#endif
                            dialogue->reader.flags |= 1U;
                            return;
                        }
                        goto nextToken;
                    }
                    escape = 0;
                    break;
                default:
                    escape = command;
                    break;
                }
            }
        }
        result = WriteDialogueGlyph(window, dialogue->reader.tokenReader.token, dialogue->reader.tokenReader.encodingMode);
        if (result & 0x8000U)
            return;
nextToken:
        if (!AdvanceDialogueToken(&dialogue->reader.tokenReader)) {
            dialogue->reader.flags |= 1U;
            return;
        }
    }
