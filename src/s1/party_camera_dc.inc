void PTMV_UpdateCameraSpacing(PartyWork *work) {
    float distance;
    float amount;
    if (work->followSpeedScale != 1.0f)
        return;
    distance = CAME_SetPlayerFollowDistance(0.0f);
    CAME_SetPlayerFollowDistance(distance);
    amount = (distance - g_partyMinimumCameraDistance) / (g_partyMaximumCameraDistance - g_partyMinimumCameraDistance);
    work->walkDistance = SHEN_FMA(amount, g_partyMaximumWalkDistance - g_partyMinimumWalkDistance, g_partyMinimumWalkDistance);
    work->runDistance = SHEN_FMA(amount, g_partyMaximumRunDistance - g_partyMinimumRunDistance, g_partyMinimumRunDistance);
}

void PTMV_UpdateOpacity(Character *character, PartyWork *work) {
    int32_t yaw;
    float sourceDepth;
    float sideways;
    float followerDepth;
    float opacity;
    Vector3 eye, source, follower;
    if (work->followSpeedScale != 1.0f)
        return;
    CAME_GetEyePosition(&eye);
    CHAR_GetPosition(work->source, &source);
    CHAR_GetPosition(character, &follower);
    yaw = ((int32_t)(ArcTan2Fixed(source.x - eye.x, source.z - eye.z)));
    source.x -= eye.x;
    source.z -= eye.z;
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    sourceDepth = SHEN_FMA(source.x, njSin(yaw), source.z * njCos(yaw));
#else
    sourceDepth = SHEN_FMA(njSin(yaw), source.x, source.z * njCos(yaw));
#endif
    follower.x -= eye.x;
    follower.z -= eye.z;
    sideways = follower.x * njCos(yaw) - follower.z * njSin(yaw);
#if defined(SHENMUE_S1_SHC) && SHENMUE_IS_S1
    followerDepth = SHEN_FMA(follower.x, njSin(yaw), follower.z * njCos(yaw));
#else
    followerDepth = SHEN_FMA(njSin(yaw), follower.x, follower.z * njCos(yaw));
#endif
    opacity = 1.0f;
    if (sourceDepth > followerDepth) {
        const float absolute = sideways < 0.0f ? -sideways : sideways;
        const float width = 0.29999998f;
        if (width > absolute) {
            const float minimum = 0.29999998f;
            opacity = (((1.0f - minimum) * absolute) * absolute) / (width * width) + minimum;
        }
    }
    character->renderOpacity = opacity;
}
