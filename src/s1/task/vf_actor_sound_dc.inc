void vfPlayActorSound(uint32_t command, VFActor *actor) {
    if ((actor->game->flags & (PlayerAggro | FreeBattleIntroActive)) == 0 && actor->character)
        SNDWrapper(command, 5U, actor->character);
}
