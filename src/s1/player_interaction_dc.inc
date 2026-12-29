void CPCT_RequestInteraction(Character *character, PlayerControlWork *control) {
    Character *target;
    Vector3 position;
    if (!(control->pressedPriority & 0x400U))
        return;

    CHAR_GetLocalPosition(character, &position);
    if ((target = CCOW_FindInteractionTarget(character, &position, 0x40U)) != nullptr)
        CCOW_SetInteractionFlags(target, 1);
    control->flags |= 0x40U;
}
