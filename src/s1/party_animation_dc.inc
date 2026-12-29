float g_partyLateralOffset = -0.59999996f;
float g_partyMinimumWalkDistance = 1.8f;
float g_partyMinimumRunDistance = 2.0f;
float g_partyMaximumWalkDistance = 2.3999999f;
float g_partyMaximumRunDistance = 2.6f;
float g_partyMinimumCameraDistance = 2.19999982f;
float g_partyMaximumCameraDistance = 3.0f;

void PTMV_RequestAnimation(PartyMotionWork *motion, uint16_t animation, PartyWork *work) {
    if (work->animationId != animation) {
        MOTI_SetPendingAnimation(motion, animation);
        work->animationId = animation;
    }
}
