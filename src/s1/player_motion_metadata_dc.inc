void CPCT_SetMotionMetadata(Character *unused0, const PlayerMotionMetadata *metadata) {
    int32_t index;
    PlayerMotionMetadata *destination = g_pControlPadController->motionMetadata;
    index = 33;
    while (index > 0) {
        *destination = *metadata;
        ++destination;
        ++metadata;
        index--;
    }
}
