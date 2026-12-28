#include "wbbk_event_dc.h"

int bookStoryVariant = 0;
BookDropPlacement dropPoses[] = {
    {{.14f, .05f, -.63f}, {0xeb60, 0, 0x4000}}, {{.12f, .013f, -.7f}, {0xf05b, 0x8000, 0xc000}}, {{.34f, .058f, -.86f}, {0x360b, 0, 0x438e}}};
int bookCommands[19][4] = {{64, 4, 16, 1}, {64, 4}, {4, 64}, {64, 64}, {4, 4}, {16, 64}, {16, 4}, {64, 64, 4}, {4, 4, 64}, {16, 64, 4}, {16, 1, 16}, {64, 1, 4},
    {4, 1, 64}, {64, 64, 4, 64}, {4, 4, 64, 4}, {64, 16, 4, 16}, {16, 1, 1, 16}, {64, 4, 64, 4}, {4, 64, 4, 64}};
const char *patterns[5][2][4] = {
    {{"LLRRD,E,", "", "", ""}, {"", "LR,LRDD,E,", "LR,LR,LRDD,E,", ""}},
    {{"LRD,E,", "", "", ""}, {"", "LR,LRDD,E,", "LR,LRD,LRDD,E,", "LR,LR,LRD,LRDD,E,"}},
    {{"LRD,E,", "", "", ""}, {"", "LR,LRDD,E,", "LR,LRD,LRDD,E,", "LR,LR,LRD,LRDD,E,"}},
    {{"LRU,E,", "LRD,LRU,E,", "", ""}, {"", "LRD,LRUU,E,", "LRD,LRD,LRUU,E,", "LRD,LRD,LRD,LRUU,E,"}},
    {{"LRD,E,", "LRU,UD,E,", "LRD,LRU,UD,E,", ""}, {"", "", "LRD,LRD,LRUD,E,", "LRD,LRD,LRUD,LRUD,E,"}},
};
float bounds[5][2][2] = {
    {{1, 1}, {2, 3}},
    {{1, 1}, {2, 4}},
    {{1, 1}, {2, 4}},
    {{1, 2}, {2, 3.5f}},
    {{1, 2.5f}, {3, 4}},
};
signed char intervals[14] = {2, 2, 2, 3, 3, 3, 3, 3, 3, 4, 4, 4, 4, 4};
HLibTaskCallback bookCompanionCallbacks[] = {BookCompanionIdle, BookCompanionWaitCopy, BookCompanionChangeSide};
int bookItems[] = {3017, 3020, 3018, 3019, 3014, 0};
int authoredScene = 0;
void BookBurn(void) {
    FTBL.SetPlayerControlEnabled(0);
    FTBL.EV_stepSetFlags(43, 0);
    QueueBookAuthoredScene(4);
    ChangeBookEventState(5);
}
void BookStartCallback(void *data) {
    int next;
    FTBL.EV_NPC_NewLoadSw_0(0);
    FTBL.EV_ResetFreeTalkFlags();
    FTBL.EV_LoadCutsceneFromCurrentScene("0035A000");
    book.carryAnchorBlend = 0;
    book.carryAnchor.x = 0;
    book.carryAnchor.y = 0;
    book.carryAnchor.z = 0;
    book.difficulty = FTBL.EV_GetPlayerFlag(15, 10) & 15;
    if (book.difficulty >= 5)
        book.difficulty = 4;
    next = book.difficulty + 1;
    if (next >= 5)
        next = 4;
    FTBL.EV_SetPlayerFlag(16, 10, next | (FTBL.EV_GetPlayerFlag(15, 10) & 0xf0));
    FTBL.SetLowQualityHands(FTBL.ctrlGetCharaByName(BOOK_RYO));
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(BOOK_RYO), 1, 1, 0);
    FTBL.SetHighModelXYZ(FTBL.ctrlGetCharaByName(BOOK_RYO), 1, 0, 0);
    FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(BOOK_RYO), 1, bookHandCommand, 10);
    FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(BOOK_RYO), 0, bookHandCommand, 10);
    FTBL.EV_stepSetFlags(41, 0);
    FTBL.EV_EventSetUpHelpIcon_0(77, 0);
    CreateBookSmoke();
    FTBL.srchSetTarget(2, bookSearchTargets);
    FTBL.UpdateTempHourMinTimeScale(23, 30, 20);
    FTBL.npcResetDateTimeIfNeeded();
    bookCreatedCount = 0;
    FTBL.CheckIsArgEquZero(1, 1);
    FTBL.ReinitializeLights(1);
    FTBL.SetLightFlagForIndex(0, 2);
    FTBL.SetLightEntryIndex(0, 1);
    FTBL.SetObjectFlagByIndex(2, 0);
    FTBL.SetObjectFlagByIndex(4, 0);
    SelectBookStoryVariant();
    FTBL.EV_FreeAuthorPak(1, "0035");
    FTBL.HLib_SetCurrentTaskTo(BookScenarioInitializeCallback);
}
void SelectBookStoryVariant(void) {
    if (FTBL.EV_GetShenmueFlag(46))
        bookStoryVariant = 1;
    else if (FTBL.EV_GetShenmueFlag(253))
        bookStoryVariant = 2;
    else if (FTBL.EV_GetShenmueFlag(252))
        bookStoryVariant = 3;
    else if (!FTBL.EV_GetPlayerFlag(11, 420))
        bookStoryVariant = 4;
    else
        bookStoryVariant = 5;
}
void BookScenarioInitializeCallback(void *data) {
    Vector3 p;
    Vector3i r;
    int s, i;
    FTBL.EV_DisableCharacterDisplay(BOOK_BASE);
    FTBL.EV_DisableCharacterDisplay(BOOK_DYNAMIC);
    book.carryMinutes = 20;
    book.dropMinutes = 15;
    book.scaleX = 1;
    book.scaleY = 1;
    for (s = 0; s < 14; ++s)
        bookEnabled[s] = 1;
    bookAnchors.player = FTBL.CreateEventCharacter(3, 0, 0);
    bookAnchors.camera = FTBL.CreateEventCharacter(3, 0, 0);
    bookAnchors.stack = FTBL.CreateEventCharacter(3, 0, 0);
    FTBL.EV_DisableCharacterDisplay(bookAnchors.player);
    FTBL.EV_DisableCharacterDisplay(bookAnchors.camera);
    FTBL.EV_DisableCharacterDisplay(bookAnchors.stack);
    for (s = 0; bookStacks[s].p.y > 0; ++s) {
        unsigned char shuffled[32];
        float h;
        bookAnchors.stacks[s] = FTBL.CreateEventCharacter(3, "bkDyn2", 0);
        p.x = bookStacks[s].p.x;
        p.y = bookStacks[s].p.y;
        p.z = bookStacks[s].p.z;
        FTBL.EV_AT_SetPos(bookAnchors.stacks[s], 0x38000000, &p);
        r.x = bookStacks[s].yaw;
        r.y = 0;
        r.z = 16384;
        FTBL.EV_AT_SetAngY_0(bookAnchors.stacks[s], 0x38000000, &r, 0);
        FTBL.EV_EnableCharacterDisplay(bookAnchors.stacks[s]);
        FTBL.EV_EnsureCharacterDraw(bookAnchors.stacks[s]);
        for (i = 0; i < 20; ++i)
            shuffled[i] = i;
        for (i = 2; i < 20; ++i) {
            unsigned char j = FTBL.shenGetRandomInt32(18) + 2;
            unsigned char tmp = shuffled[j];
            shuffled[j] = shuffled[i];
            shuffled[i] = tmp;
        }
        h = 0;
        for (i = 0; i < 20; ++i) {
            int part;
            Vector3 partPos;
            Vector3i partRot = {0, 0, 49152};
            partPos.x = bookTypes[HELD.type].width * .5f + h;
            partPos.y = HELD.p.z;
            partPos.z = HELD.p.x;
            h += bookTypes[HELD.type].width;
            partRot.y = FTBL.shenGetRandomInt32(2184) - 1092;
            part = shuffled[i];
            if (part)
                ++part;
            FTBL.scenApplyPosOrRotToChildId(bookAnchors.stacks[s], part + 152, &partPos, &partRot, 0);
            bookStackTypes[s][i] = HELD.type;
        }
    }
    for (s = 0; s < 5; ++s) {
        Vector3 pos = {0, 0, 0};
        Vector3i rotation = {0, 0, 0};
        shen_name actor = FTBL.CreateEventCharacter(3, "putbook", 0);
        FTBL.CreateEventCharacter(3, "putbook", putNames[s]);
        FTBL.EV_AT_SetPos(actor, 0x38000000, &pos);
        FTBL.EV_AT_SetAngY_0(actor, 0x38000000, &rotation, 0);
    }
    FTBL.HLib_EnqueueTaskWithoutParameter(BookMotionSoundCallback, 6, 13, BOOK_TASK);
    book.playerFace = 0;
    book.lastPlayerFace = 0;
    book.companionFace = 0;
    book.lastCompanionFace = 0;
    FTBL.HLib_EnqueueTaskWithoutParameter(BookFaceLooksCallback, 6, 13, BOOK_TASK);
    {
        shen_name actors[5];
        actors[0] = BOOK_SAI;
        actors[1] = SHEN_NAME4('K', 'U', 'N', '_');
        actors[2] = SHEN_NAME4('S', 'Y', 'E', '_');
        actors[3] = SHEN_NAME4('K', 'N', 'K', '_');
        actors[4] = 0;
        InitializeSapAuthorEvent(0, 0, actors, UpdateBookGame);
    }
    ChangeBookEventState(0);
}
void SetBookCompanionPose(Vector3 *position, int yaw) {
    if (FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(BOOK_SAI), 58, 1))
        FTBL.CopyMotionTransition(FTBL.scenFindMotionwork(BOOK_SAI), 0, 0, 1, 0);
    SetBookActorPose(BOOK_SAI, position, yaw);
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(BOOK_SAI), 0x1897, 0);
    companion.state = 0;
}
void TransitionBookCompanion(Vector3 *position, int yaw) {
    Vector3i rotation;
    rotation.x = 0;
    rotation.z = 0;
    rotation.y = yaw;
    if (FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(BOOK_SAI), 58, 1))
        FTBL.CopyMotionTransition(FTBL.scenFindMotionwork(BOOK_SAI), 0, 0, 1, 0);
    companion.state = 1;
    FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(BOOK_SAI), 1);
    FTBL.SetMotionFrameTime(FTBL.scenFindMotionwork(BOOK_SAI), 20, 0);
    FTBL.CopyMotionTransition(FTBL.scenFindMotionwork(BOOK_SAI), position, yaw, 0, 0);
}
void SelectBookCompanionSide(int side) {
    book.playerFace = 10;
    book.companionFace = 1;
    companion.state = 2;
    companion.side = side;
    companion.frame = 0;
}
void BookCompanionChangeSide(void *data) {
    switch (companion.frame) {
    case 1:
        FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(BOOK_SAI), 0);
        FTBL.SetMotionFrameTime(FTBL.scenFindMotionwork(BOOK_SAI), 0, 0);
        FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(BOOK_SAI), 17, 0);
        if (companion.side)
            PlaceBookActor(BOOK_SAI, 328.29999f, 126.98f, 232.81f, 32768);
        else
            PlaceBookActor(BOOK_SAI, 332.70001f, 126.98f, 232.81f, 26214);
        FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(BOOK_SAI), 0xf006, 0);
        break;
    case 10:
        FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(BOOK_SAI), 1);
        FTBL.SetMotionFrameTime(FTBL.scenFindMotionwork(BOOK_SAI), 20, 0);
        FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(BOOK_SAI), 0x1897, 0);
        break;
    }
}
void BookCompanionIdle(void *data) {
}
void BookCompanionWaitCopy(void *data) {
    if (!FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(BOOK_SAI), 58, 1))
        companion.state = 0;
}
void BookCompanionControlCallback(void *data) {
    bookCompanionCallbacks[companion.state](data);
    ++companion.frame;
}
void UpdateBookGame(void *data) {
    Vector3 p;
    Vector3i r;
    ++book.frames;
    switch (book.state) {
    case 0:
        BookIntroduction();
        break;
    case 11:
        FTBL.spmFadeOut(0);
        QueueBookAuthoredScene(3);
        ChangeBookEventState(5);
        break;
    case 5:
        switch (book.phase) {
        case 0:
            if (FTBL.EV_GetPlayerFlag(11, 897) && !FTBL.EV_GetPlayerFlag(11, 188))
                FTBL.EV_DisableCharacterDisplay(BOOK_A092);
            else
                FTBL.EV_EnableCharacterDisplay(BOOK_A092);
            ResetBookMotionLayers();
            SetBookActorMotion(BOOK_RYO, 0xf002);
            FTBL.mtwkSetSpeed(RYO_MOTION, 1, 0);
            FTBL.EV_SetCharaControllerFlags(BOOK_RYO, 1, 1);
            FTBL.EV_SetCharaControllerFlags(BOOK_RYO, 2, 1);
            FTBL.EV_SetCharaControllerFlags(BOOK_RYO, 3, 1);
            FTBL.camCtrlSetFovTransitionTo(1);
            FTBL.camCtrlSetState(0);
            ++book.phase;
            break;
        case 1:
            FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(BOOK_RYO), 1, bookHandCommand, 10);
            FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(BOOK_RYO), 0, bookHandCommand, 10);
            FTBL.EV_EventSetUpHelpIcon_0(77, 0);
            FTBL.SetPlayerControlEnabled(1);
            book.idleFrames = 0;
            ++book.phase;
            break;
        case 2:
            UpdateBookCompanionPosition();
            BookIdleInput();
            break;
        }
        break;
    case 7:
        switch (book.phase) {
        case 0:
            FTBL.spmFadeOut(0);
            FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
            FTBL.HLib_SetupTaskDelay(30);
            ++book.phase;
            break;
        case 1: {
            Vector3 hidden;
            ResetBookMotionLayers();
            FTBL.camCtrlToggleSmoothing(0);
            hidden.x = 0;
            hidden.y = -100;
            hidden.z = 0;
            FTBL.EV_AT_SetPos(BOOK_BASE, 0x38000000, &hidden);
            FTBL.EV_authSceneCtrl(-8);
            FTBL.EV_authSceneCtrl(-10);
            QueueBookAuthoredScene(6);
            book.playerFace = 7;
            book.companionFace = 2;
            UpdateBookResult(bookRound, 0);
            UpdateBookProgress();
            ChangeBookEventState(1);
            break;
        }
        }
        break;
    case 6:
        BookLeaveShelf();
        break;
    case 3:
        switch (book.phase) {
        case 0:
            FTBL.SetPlayerGameFlags(31, 0);
            ++book.phase;
            break;
        case 1:
            if (FTBL.SetPlayerGameFlags(32, 0)) {
                FTBL.SetPlayerGameFlags(30, 0);
                ChangeBookEventState(4);
                BookPickUpStack();
            }
            break;
        }
        break;
    case 4:
        BookPickUpStack();
        break;
    case 8:
        switch (book.phase) {
        case 0:
            if (book.frames == 1) {
                ResetBookMotionLayers();
                SetBookActorMotion(BOOK_RYO, 6273);
                FTBL.mtwkSetSpeed(RYO_MOTION, 1.3f, 0);
                FTBL.SetMotionRegionEvalTime(RYO_MOTION, 538, 0);
                PlayBookVoice(6, bookRound + 1);
                FTBL.GetCharaPosition(BOOK_RYO, -1, &p, 0);
                FTBL.UpdateMotionWorkWithPosition(SAI_MOTION, &p, 1);
            }
            if (book.frames == 2) {
                FTBL.camCtrlToggleSmoothing(0);
                CopyBookPlayerAnchor(BOOK_RYO);
                SetBookPlayerCamera(FTBL.shenGetRandomInt32(2) + 1301);
            }
            PositionBookBase();
            if (book.frames == 69) {
                FTBL.Loop3DSoundEffect(930);
                book.complete = 0;
                ++book.phase;
            }
            break;
        case 1:
            if (book.frames == 76) {
                FTBL.SetScreenFilmFade(60, 0, 0, 0, 0, 255, 0, 0, 0);
                if (bookRound + 1 >= 14) {
                    book.complete = 1;
                    FTBL.spmFadeOut(0);
                }
                if (FTBL.EV_GetShenmueFlag(254) && bookRound == 8) {
                    book.complete = 2;
                    FTBL.spmFadeOut(0);
                }
            }
            if (book.frames == 146) {
                FTBL.UpdateMotionWorkWithPosition(SAI_MOTION, 0, 0);
                FTBL.SetRenderClockAndCompassTo(0);
                r.x = 0;
                r.y = 49152;
                r.z = 0;
                FTBL.EV_DisableCharacterDisplay(bookAnchors.stacks[bookStackIndex]);
                FTBL.EV_AT_SetAngY_0(BOOK_RYO, 0x38000000, &r, 0);
                ++book.phase;
            }
            break;
        case 2:
            FinishBookRound();
            ++bookRound;
            if (book.complete == 1) {
                UpdateBookProgress();
                ChangeBookEventState(1);
            } else if (book.complete == 2) {
                FTBL.EV_stepSetFlags(254, 0);
                book.complete = 0;
                ChangeBookEventState(11);
            } else {
                FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
                ChangeBookEventState(5);
            }
            break;
        }
        break;
    case 1:
        switch (book.phase) {
        case 0:
            FTBL.CheckHelpIcon(0, 0, 0);
            HideBookStack();
            book.entrySelection = -1;
            if (book.complete) {
                book.playerFace = 3;
                book.companionFace = 3;
                UpdateBookResult(14, 1);
                if (bookStoryVariant == 2) {
                    book.entrySelection = 2;
                    FTBL.EV_stepSetFlags(253, 0);
                    FTBL.EV_DisableCharacterDisplay(BOOK_SAI);
                } else if (bookStoryVariant == 3) {
                    book.entrySelection = 1;
                    FTBL.EV_stepSetFlags(252, 0);
                    FTBL.EV_DisableCharacterDisplay(BOOK_SAI);
                } else if (bookStoryVariant == 5 || bookStoryVariant == 1) {
                    FTBL.EV_SetPlayerFlag(12, 1354, 1);
                    book.entrySelection = 5;
                    FTBL.EV_authSceneCtrl(-8);
                }
            }
            if (book.entrySelection != -1) {
                FTBL.EV_authSceneCtrl(-10);
                QueueBookAuthoredScene(book.entrySelection);
            }
            ++book.phase;
            break;
        case 1:
            CleanupBookWork();
            FTBL.HLib_DestroyCurrentTask();
            ChangeBookEventState(2);
            FTBL.EV_SetPlayerFlag(12, 966, 1);
            FTBL.EV_SetPlayerFlag(12, 2192, 1);
            FTBL.scenSetTaskFlags(8);
            FTBL.EV_scenQueueLoad(g_actNumber, SHEN_NAME4('W', 'B', '0', '0'), 2);
            break;
        }
        break;
    }
}
unsigned SampleBookCarryTrack(BookPoseKey *track, Vector3 *p, float frame, int now) {
    BookPoseKey *a = track;
    int i = frame;
    float t = frame - i, u = 1 - t;
    int yaw;
    Vector3i rotation;
    Vector3 camera;
    Vector3i angle;
    if (a[i + 1].position.x < 0)
        return 0x10000;
    if (a[i + 1].position.y < 0)
        return 0x20000;
    p->x = a[i].position.x * u + a[i + 1].position.x * t;
    p->y = a[i].position.y * u + a[i + 1].position.y * t;
    p->z = a[i].position.z * u + a[i + 1].position.z * t;
    yaw = InterpolateBookAngle(a[i].yaw, a[i + 1].yaw, t);
    if (!now) {
        FTBL.GetCharaPosition(bookAnchors.camera, -1, &camera, 0);
        FTBL.GetScenarioCharacterEulerAngles(bookAnchors.camera, &angle, 0);
        camera.x = InterpolateBookPosition(camera.x, p->x, .2f);
        camera.y = InterpolateBookPosition(camera.y, p->y, .2f);
        camera.z = InterpolateBookPosition(camera.z, p->z, .2f);
        angle.y = InterpolateBookAngle(angle.y, yaw, .05f);
        FTBL.EV_AT_SetPos(bookAnchors.camera, 0x38000000, &camera);
        FTBL.EV_AT_SetAngY_0(bookAnchors.camera, 0x38000000, &angle, 0);
    } else {
        FTBL.EV_AT_SetPos(bookAnchors.camera, 0x38000000, p);
        rotation.x = 0;
        rotation.y = yaw;
        rotation.z = 0;
        FTBL.EV_AT_SetAngY_0(bookAnchors.camera, 0x38000000, &rotation, 0);
    }
    if (book.raised)
        p->y = 127.42f;
    else
        p->y = 126.97f;
    if (book.variant < 2) {
        if (bookMotionPresets[book.current].category <= 2) {
            if (p->x < 343.3f) {
                book.variant = 2;
                book.requested = 10;
                ChangeBookCarryMotion(10, 2);
                book.pendingQte = 1;
            }
        } else if (p->x < 343.3f) {
            book.variant = 2;
            book.requested = 16;
            ChangeBookCarryMotion(16, 2);
            book.pendingQte = 1;
        }
    }
    return yaw;
}
void InitializeBookCarryState(void) {
    int i;
    float interval;
    bookCarryTrack = bookInitialCarryTracks[bookStackIndex];
    book.carryDistance = 0;
    book.segmentFrame = 0;
    book.desiredCamera = 0;
    book.variant = 0;
    book.currentCamera = 1;
    book.complete = 0;
    book.carryMode = 0;
    book.carryPhase = 0;
    book.displayMode = 0;
    book.idleFrames = 0;
    book.timingIndex = 0;
    book.preset = 0;
    book.reserved22 = 0;
    book.input = 0;
    book.requested = 9;
    book.current = 9;
    book.raised = 1;
    book.side = 0;
    book.pendingQte = 0;
    book.frame = 0;
    book.radialOffset = 0;
    book.previousRootX = 0;
    book.exitTicks = 0;
    BookQteLoadingBusyNullsub();
    StartBookCarryMotion();
    FTBL.EV_SetCharaControllerFlags(BOOK_BASE, 1, 0);
    FTBL.EV_SetCharaControllerFlags(BOOK_BASE, 2, 0);
    FTBL.EV_SetCharaControllerFlags(BOOK_BASE, 3, 0);
    interval = bookCarryThresholds[bookRound] / intervals[bookRound];
    for (i = 0; i < 9; ++i)
        book.timings[i] = (i + 1) * interval;
    BookUnusedCallback();
}
void BookUnusedCallback(void) {
}
void BeginBookCarry(void) {
    int i;
    bookRound = 0;
    bookCarryTrack = bookInitialCarryTracks[bookStackIndex];
    book.carryDistance = 0;
    book.segmentFrame = 0;
    book.desiredCamera = 0;
    book.carryMode = 0;
    book.carryPhase = 0;
    book.idleFrames = 0;
    BookQteLoadingBusyNullsub();
    FTBL.EV_SetCharaControllerFlags(BOOK_RYO, 1, 0);
    FTBL.EV_ControlPackageResources(2, 1, 0, 0, 0);
    for (i = 0; i < 20; i++) {
        shen_name actor = BOOK_FIRST + i;
        SHENMUE_EVENT_BOUNDARY();
        FTBL.EV_SetupImageModule(actor, bookTypes[held[i].type].name);
        FTBL.EV_SetCharaControllerFlags(actor, 2, 0);
        FTBL.EV_SetCharaControllerFlags(actor, 3, 0);
        FTBL.EV_SetCharaControllerFlags(BOOK_FIRST + i, 1, 0);
    }
}
void UpdateBookCarry(void) {
    Vector3 p;
    FTBL.SetDebugScreenTextPosition(30, 11);
    if (book.carryPhase == 0) {
        book.playerFace = 0;
        book.companionFace = 0;
        if (bookRound <= 0) {
            FTBL.GetCharaPosition(BOOK_RYO, -1, &p, 0);
            p.y += 1.5f;
            FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(BOOK_SAI), &p, 1);
        }
    }
    if (book.carryPhase == 3) {
        book.playerFace = 4;
        book.companionFace = 1;
    }
    if (book.carryPhase == 8) {
        book.playerFace = 14;
        book.companionFace = 3;
    }
    if (book.carryPhase == 0 || book.carryPhase == 3 || book.carryPhase == 2)
        UpdateBookCarryLoop();
    if (book.carryPhase == 0 || book.carryPhase == 3 || book.carryPhase == 4 || book.carryPhase == 8 || book.carryPhase == 2 || book.carryPhase == 5)
        ResetBookBase();
    if (book.carryPhase == 8) {
        SampleBookCarryTrack(bookCarryTrack, &p, book.carryDistance * .125f, 1);
        FTBL.GetBattleDataConfig(0, BOOK_BTBA);
        if (FTBL.GetBattleDataConfig(2, BOOK_BTBA))
            book.carryPhase = 1;
    }
    if ((book.carryPhase == 0 || book.carryPhase == 8) && CheckBookTimeLimit()) {
        FTBL.EV_DisableCharacterDisplay(bookAnchors.stacks[bookStackIndex]);
        FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(BOOK_RYO), 0, 0);
        return;
    }
    if (book.carryPhase == 5)
        BeginDroppedBooks();
    if (book.carryPhase == 6)
        UpdateBookDrop();
    if (book.desiredCamera != book.currentCamera) {
        book.currentCamera = book.desiredCamera;
        FTBL.EVS_LoopCamera(book.desiredCamera, bookAnchors.camera, bookAnchors.camera);
    }
}
int CheckBookCarryQte(void) {
    int result = 0;
    if (book.carryPhase == 3) {
        int status = FTBL.GetCurrentQteStatus();
        if (status != 65535) {
            FTBL.FinishLoading();
            if ((status & 0xf000) == 0x2000) {
                int done = 0;
                if (bookCarryThresholds[bookRound] < book.carryDistance + 40 && book.variant == 3)
                    done = 1;
                else if (!AdvanceBookQteCommand())
                    done = 1;
                if (done) {
                    book.carryMode = 2;
                    book.carryPhase = 0;
                    book.displayMode = 0;
                    book.animationFrame = 0;
                    result = 1;
                }
            } else {
                book.carryPhase = 5;
                book.displayMode = 0;
                result = 2;
                book.mirror = -1;
            }
        }
    }
    return result;
}
void BeginDroppedBooks(void) {
    Vector3 p;
    Vector3i r;
    book.carryPhase = 6;
    book.displayMode = 1;
    book.animationFrame = 0;
    FTBL.SetMotionRegionFlag(RYO_MOTION, 71, 0, 0);
    ResetBookMotionLayers();
    if (book.mirror < 0) {
        FTBL.mtwkRequestMotion(RYO_MOTION, 6281, 0);
        FTBL.SetMotionRegionEvalTime(RYO_MOTION, 1, 0);
    } else {
        FTBL.mtwkRequestMotion(RYO_MOTION, 6282, 0);
        FTBL.SetMotionRegionEvalTime(RYO_MOTION, 1, 0);
    }
    FTBL.EV_SetCharaControllerFlags(BOOK_DYNAMIC, 1, 0);
    CopyBookPlayerAnchor(BOOK_RYO);
    FTBL.AT_SetLocalBaseChara(BOOK_DYNAMIC, BOOK_RYO);
    FTBL.GetCharaPosition(BOOK_RYO, -1, &p, 0);
    p.y += 1.5f;
    FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(BOOK_SAI), &p, 1);
    if (book.mirror < 0) {
        p.x = .05f;
        p.y = 1.03f;
        p.z = -.37f;
    } else {
        p.x = .05f;
        p.y = 1.03f;
        p.z = -.37f;
    }
    FTBL.EV_AT_SetPos(BOOK_DYNAMIC, 0x38000000, &p);
    r.x = 0;
    r.y = 0;
    r.z = 0;
    FTBL.EV_AT_SetAngY_0(BOOK_DYNAMIC, 0x38000000, &r, 0);
    if (book.variant > 2)
        PlayBookVoice(3, 0);
    else
        PlayBookVoice(2, 0);
    FTBL.camCtrlToggleSmoothing(0);
    SetBookPlayerCamera(FTBL.shenGetRandomInt32(2) + 2020);
}
void UpdateBookDrop(void) {
    Vector3 p, offset;
    Vector3i r;
    int i;
    if (book.animationFrame == 10) {
        FTBL.GetCharaPosition(BOOK_RYO, -1, &p, 0x40000000);
        FTBL.GetScenarioCharacterEulerAngles(BOOK_RYO, &r, 0x40000000);
        offset.x = book.mirror;
        offset.y = 0;
        offset.z = -1;
        FTBL.ApplyScenarioTranslationAndRotation(&p, &r, &offset);
    }
    if (book.animationFrame == 45)
        FTBL.Loop3DSoundEffect(1578);
    if (book.animationFrame < 89)
        ResetBookBase();
    if (book.animationFrame == 90) {
        Vector3 tmp, base;
        Vector3i rot;
        FTBL.SetMotionRegionFlag(RYO_MOTION, 69, 2, 0);
        SetBookActorMotion(BOOK_RYO, 6280);
        FTBL.mtwkSetSpeed(RYO_MOTION, 1, 0);
        FTBL.SetMotionRegionEvalTime(RYO_MOTION, 250, 0);
        CopyBookPlayerAnchor(BOOK_RYO);
        SetBookPlayerCamera(FTBL.shenGetRandomInt32(2) + 2030);
        StackBooks(20);
        book.displayMode = 2;
        ResetBookBase();
        for (i = 17; i < 20; ++i) {
            FTBL.AT_SetLocalBaseChara(BOOK_FIRST + i, bookPlayerAnchor);
            tmp.x = .3f;
            tmp.y = 1;
            tmp.z = 0;
            FTBL.EV_AT_SetPos(BOOK_FIRST + i, 0x38000000, &tmp);
        }
        base.x = -.357f;
        base.y = -.26f;
        base.z = -.499f;
        rot.x = 19114;
        rot.y = 0;
        rot.z = 16384;
        FTBL.AT_SetLocalBaseChara(BOOK_BASE, bookPlayerAnchor);
        FTBL.EV_AT_SetPos(BOOK_BASE, 0x38000000, &base);
        FTBL.EV_AT_SetAngY_0(BOOK_BASE, 0x38000000, &rot, 0);
        for (i = 17; i < 20; ++i) {
            FTBL.EV_AT_SetPos(BOOK_FIRST + i, 0x38000000, (Vector3 *)((unsigned)&dropPoses[0].p + i * sizeof(BookDropPlacement)));
            FTBL.EV_AT_SetAngY_0(BOOK_FIRST + i, 0x38000000, (Vector3i *)((unsigned)&dropPoses[0].r + i * sizeof(BookDropPlacement)), 0);
        }
    }
    if (book.animationFrame == 150) {
        FTBL.EV_SetCharaControllerFlags(BOOK_R, 3, 0);
        FTBL.EV_SetCharaControllerFlags(BOOK_RYO, 3, 0);
        p.x = .109f;
        p.y = .073f;
        p.z = -.17f;
        r.x = 3018;
        r.y = 0;
        r.z = 60220;
        FTBL.AttachScenarioCharacter(BOOK_R, BOOK_RYO, 14, &p, &r);
    }
    if (book.animationFrame == 170) {
        FTBL.ResetScenarioCharacterAttachment(BOOK_R);
        p.x = -.5286f;
        p.y = .2514f;
        p.z = -.5298f;
        r.x = 13848;
        r.y = 32768;
        r.z = 16384;
        MoveBookActor(BOOK_R, 0, 0, &p, &r.x, 8, 0x20072);
    }
    if (book.animationFrame == 192) {
        Vector3 q;
        Vector3i a;
        FTBL.EV_SetCharaControllerFlags(BOOK_S, 3, 0);
        FTBL.EV_SetCharaControllerFlags(BOOK_RYO, 3, 0);
        q.x = .129f;
        q.y = .048f;
        q.z = -.109f;
        a.x = 58980;
        a.y = 29855;
        a.z = 57526;
        FTBL.AttachScenarioCharacter(BOOK_S, BOOK_RYO, 14, &q, &a);
    }
    if (book.animationFrame == 214) {
        FTBL.ResetScenarioCharacterAttachment(BOOK_S);
        p.x = -.504f;
        p.y = .2831f;
        p.z = -.5284f;
        r.x = 49152;
        r.y = 0;
        r.z = 16384;
        MoveBookActor(BOOK_S, 0, 0, &p, &r.x, 5, 0x20072);
    }
    if (book.animationFrame == 240) {
        Vector3 q;
        Vector3i a;
        FTBL.EV_SetCharaControllerFlags(BOOK_T, 3, 0);
        FTBL.EV_SetCharaControllerFlags(BOOK_RYO, 3, 0);
        q.x = .154f;
        q.y = .016f;
        q.z = -.129f;
        a.x = 47331;
        a.y = 30037;
        a.z = 61531;
        FTBL.AttachScenarioCharacter(BOOK_T, BOOK_RYO, 14, &q, &a);
        FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(BOOK_SAI), 0, 0);
    }
    if (book.animationFrame == 299)
        FTBL.ResetScenarioCharacterAttachment(BOOK_T);
    if (book.animationFrame == 260) {
        Vector3 origin, q;
        Vector3i a;
        FTBL.GetCharaPosition(bookPlayerAnchor, -1, &origin, 0x40000000);
        FTBL.GetScenarioCharacterEulerAngles(bookPlayerAnchor, &a, 0x40000000);
        q.x = -.029f;
        q.y = .49f;
        q.z = -.378f;
        FTBL.ApplyScenarioTranslationAndRotation(&origin, &a, &q);
        QueueBookSmoke(&q, 20, 5);
    }
    if (book.animationFrame == 90)
        FTBL.SetMotionRegionEvalTime(RYO_MOTION, book.animationFrame + 160.f, 0);
    if (book.animationFrame == 270)
        FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
    if (book.animationFrame >= 180) {
        FTBL.GetCharaPosition(BOOK_RYO, 10, &p, 0x40000000);
        p.y -= .5f;
        FTBL.UpdateMotionWorkWithPosition(RYO_MOTION, &p, 0);
    }
    if (book.animationFrame == 330) {
        FTBL.UpdateMotionWorkWithPosition(RYO_MOTION, 0, 0);
        FTBL.SetRenderClockAndCompassTo(0);
        book.displayMode = 0;
        StackBooks(20);
        book.carryPhase = 0;
        book.pendingQte = 0;
        book.radialOffset = 0;
        book.requested = 9;
        ChangeBookCarryMotion(9, 0);
        BookQteLoadingBusyNullsub();
        book.idleFrames = 0;
        FTBL.EV_EnableCharacterDisplay(bookAnchors.stacks[bookStackIndex]);
        book.desiredCamera = 1220;
        book.currentCamera = 0;
        FTBL.HLib_SetupTimedTask(FTBL.HLib_EnqueueTaskWithoutParameter(FadeInBookScreen, 6, 13, BOOK_TASK), 1);
        AddBookMinutes(book.dropMinutes);
        SampleBookCarryTrack(bookCarryTrack, &p, book.carryDistance * .125f, 1);
    }
    if (book.animationFrame > 330) {
        FTBL.EV_EnsureCharacterDraw(BOOK_BASE);
        book.animationFrame = 0;
    }
    ++book.animationFrame;
}
void FadeInBookScreen(void *data) {
    FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
    FTBL.HLib_DestroyCurrentTask();
}
Vector3 *SampleBookRoot(int preset, float frame) {
    static Vector3 root;
    int motion = FTBL.GetMotionAnimationId(FTBL.scenFindMotionwork(BOOK_RYO), 0);
    int bone = FTBL.GetMotionRigBoneId(FTBL.scenFindMotionwork(BOOK_RYO));
    if (preset == 9)
        root.x = root.y = root.z = 0;
    else
        FTBL.SampleNativeMotionRoot((unsigned short)motion, bone, frame, &root);
    return &root;
}
int IsBookMotionComplete(short preset) {
    int done = 0;
    if (PRESET(preset).lastFrame < 0) {
        if (FTBL.SetMotionRegionFlag(RYO_MOTION, 65, 1, 0))
            done = 1;
    } else if ((int)FTBL.GetMotionFrame(RYO_MOTION, 0) == (int)PRESET(preset).lastFrame)
        done = 1;
    if (PRESET(book.current).sideFrame > 0 && (int)FTBL.GetMotionFrame(RYO_MOTION, 0) == (int)PRESET(preset).sideFrame) {
        book.side ^= 1;
        done = 1;
    }
    if (PRESET(book.requested).flags & 2)
        book.side ^= 1;
    return done;
}
void UpdateBookCarryLoop(void) {
    Vector3 position;
    int yaw, transition;
    float nextZ;
    book.transition = 0;
    book.frame = FTBL.GetMotionFrame(FTBL.scenFindMotionwork(BOOK_RYO), 0);
    SelectBookCarryInput();
    if (book.variant == 3 && book.timings[book.timingIndex] < book.carryDistance) {
        ++book.timingIndex;
        if (bookCarryThresholds[bookRound] > book.carryDistance)
            book.pendingQte = 1;
    }

    yaw = SampleBookCarryTrack(bookCarryTrack, &position, book.carryDistance * .125f, 0);
    if (yaw == 0x10000) {
        ResetBookCarryTrack();
        yaw = SampleBookCarryTrack(bookCarryTrack, &position, book.carryDistance * .125f, 0);
    }
    if (position.x - 343.29999f < -.69998777f && book.variant == 2) {
        ResetBookCarryTrack();
    }
    if (yaw == 0x20000) {
        book.carryPhase = 8;
        book.animationFrame = 0;
        FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(BOOK_RYO), 1);
        FTBL.SetMotionFrameTime(FTBL.scenFindMotionwork(BOOK_RYO), 10, 0);
        FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(BOOK_RYO), 0x188c, 0);
        FTBL.SetMotionRegionEvalTime(FTBL.scenFindMotionwork(BOOK_RYO), 40, 0);
        return;
    }
    if (CheckBookCarryQte() == 1) {
        if (book.current == 11) {
            if (book.requested == 11)
                book.requested = 9;
        } else if ((book.requested == 19 || book.requested == 20))
            book.requested = 9;
        ChangeBookCarryMotion(book.requested, 1);
        book.pendingQte = 0;
    }
    if (book.pendingQte) {
        if (bookMotionPresets[book.current].category == 3) {
            if (book.variant != 3 || bookCarryThresholds[bookRound] > book.carryDistance + 70)
                book.requested = 19;
        } else if (book.variant != 3 || bookCarryThresholds[bookRound] > book.carryDistance + 20)
            book.requested = 11;
    }
    transition = AdvanceBookCarryMotion();
    if (book.current == 11 && book.pendingQte && book.frame > 60) {
        book.pendingQte = 0;
        StartBookCarryQte(0);
    }
    if (transition == 19) {
        book.pendingQte = 0;
        StartBookCarryQte(2);
    }
    yaw = SampleBookCarryTrack(bookCarryTrack, &position, book.carryDistance * .125f, 0);
    PositionBookCarrier(&position, yaw);
    nextZ = SampleBookRoot(book.current, book.frame + 1)->z;
    book.carryDistance -= (nextZ - SampleBookRoot(book.current, book.frame)->z) * 25;
    switch (book.transition) {
    case 1:
        FTBL.SetMotionFrameTime(FTBL.scenFindMotionwork(BOOK_RYO), 3, 0);
        FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(BOOK_RYO), 1);
        break;
    case 2:
        FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(BOOK_RYO), 71, 0, 0);
        break;
    case 3:
        FTBL.SetMotionFrameTime(FTBL.scenFindMotionwork(BOOK_RYO), 5, 0);
        FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(BOOK_RYO), 2);
        break;
    default:
        break;
    }
    if ((bookRound == 9 || bookRound == 10) && book.carryDistance > 240)
        book.desiredCamera = 2007;
}
void ResetBookCarryTrack(void) {
    book.carryDistance = 0;
    book.segmentFrame = 0;
    book.variant = 3;
    bookCarryTrack = bookContinuationCarryTracks[bookRound];
}
void PositionBookCarrier(Vector3 *p, int yaw) {
    Vector3i rotation;
    Vector3 previous;
    float x, radius;
    rotation.x = rotation.z = 0;
    rotation.y = yaw;
    x = SampleBookRoot(book.current, book.frame)->x;
    book.radialOffset += x - book.previousRootX;
    book.previousRootX = x;
    radius = book.radialOffset;
    if (book.current != 9)
        book.radialOffset *= .98f;
    FTBL.GetCharaPosition(bookPlayerAnchor, -1, &previous, 0);
    previous.x = p->x * .1f + previous.x * .9f;
    previous.y = p->y * .1f + previous.y * .9f;
    previous.z = p->z * .1f + previous.z * .9f;
    FTBL.EV_AT_SetPos(bookPlayerAnchor, 0x38000000, p);
    FTBL.EV_AT_SetAngY_0(bookPlayerAnchor, 0x38000000, &rotation, 0);
    previous.x = FTBL.CalculateFixedCosine(yaw) * radius;
    previous.z = -FTBL.CalculateFixedSine(yaw) * radius;
    p->x += previous.x;
    p->z += previous.z;
    FTBL.EV_AT_SetPos(BOOK_RYO, 0x38000000, p);
    FTBL.EV_AT_SetAngY_0(BOOK_RYO, 0x38000000, &rotation, 0);
}
void SelectBookCarryInput(void) {
    int keys, input, button;
    unsigned char trigger;
    book.requested = 9;
    keys = FTBL.EVT_GetControllerInput(0, 0);
    input = 0;
    button = 4;
    if (FTBL.GetNormalTriggerMapping())
        button = 3;
    trigger = FTBL.EVT_GetControllerInput(0, button);
    if (keys & 4096)
        input = 1;
    if (trigger >= 1 && trigger <= 250)
        input = 2;
    if (trigger > 250)
        input = 3;
    if (input > 1 && book.carryDistance > bookCarryThresholds[bookRound] && book.variant > 2)
        input = 1;
    book.input = input;
    if (CURRENT.category == 0 || CURRENT.category == 4) {
        if (book.input == 1)
            book.requested = 0;
        if (book.input == 2)
            book.requested = 3;
        if (book.input == 3)
            book.requested = 6;
    }
    if (CURRENT.category >= 1 && CURRENT.category <= 3 && book.input == 0) {
        if (CURRENT.category == 1)
            book.requested = 2;
        if (CURRENT.category == 2)
            book.requested = 5;
        if (CURRENT.category == 3)
            book.requested = 8;
    }
    if (CURRENT.category >= 1 && CURRENT.category <= 3 && (unsigned char)(book.input - 1) <= 2) {
        if (book.input == 1)
            book.requested = 1;
        if (book.input == 2)
            book.requested = 4;
        if (book.input == 3)
            book.requested = 7;
    }
}
int AdvanceBookCarryMotion(void) {
    int result = 0;
    short complete;
    if (book.current != book.requested && CURRENT.category != 0) {
        if (CURRENT.category >= 1 && CURRENT.category <= 3) {
            complete = IsBookMotionComplete(book.current);
            if (complete) {
                if (complete & 2)
                    book.side ^= 1;
                if (PRESET(book.requested).flags & 2)
                    book.side ^= 1;
                ChangeBookCarryMotion(book.requested, 2);
                result = book.requested;
            }
        } else if (CURRENT.category == 4) {
            book.side = 0;
            ChangeBookCarryMotion(book.requested, 0);
            result = book.requested;
        }
    } else if (CURRENT.next >= 0 && IsBookMotionComplete(book.current)) {
        book.requested = CURRENT.next;
        ChangeBookCarryMotion(book.requested, 1);
        result = book.requested;
    }
    return result;
}
void ChangeBookCarryMotion(int preset, signed char transition) {
    if (book.current == 10 || book.current == 16)
        book.raised = 0;
    if (transition == 1)
        book.transition = 1;
    else if (!transition)
        book.transition = 2;
    else
        book.transition = 3;
    if ((PRESET(preset).flags & 1) && !PRESET(book.current).flags) {
        FTBL.mtwkRequestMotion(RYO_MOTION, PRESET(1).motion, 3);
        FTBL.mtwkRequestMotion(RYO_MOTION, PRESET(1).motion, 4);
    }
    if (!PRESET(preset).flags && (PRESET(book.current).flags & 1)) {
        FTBL.SetMotionRegionFlag(RYO_MOTION, 73, 0, 3);
        FTBL.SetMotionRegionFlag(RYO_MOTION, 73, 0, 4);
    }
    if (book.side)
        FTBL.SetMotionRegionFlag(RYO_MOTION, 69, 0, 0);
    FTBL.mtwkRequestMotion(RYO_MOTION, PRESET(preset).motion, 0);
    FTBL.SetMotionRegionEvalTime(RYO_MOTION, PRESET(preset).firstFrame, 0);
    book.frame = PRESET(preset).firstFrame;
    book.current = preset;
    book.previousRootX = 0;
}
void ResetBookBase(void) {
    Vector3 position = {0, 1.1f, -.3f};
    Vector3i rotation;
    PositionBookBase();
    rotation.x = 0;
    rotation.y = 0;
    rotation.z = 16384;
    FTBL.EV_AT_SetAngY_0(SHEN_NAME4('b', 'a', 's', 'e'), 0x38000000, &rotation, 0);
    StartBookAnimation(20);
}
void ChangeBookEventState(int state) {
    book.state = state;
    book.phase = 0;
    book.frames = 0;
}
void StartBookAnimation(int frame) {
    int i, n = 20;
    Vector3 p;
    Vector3i r;
    float h = 0;
    if (!book.displayMode) {
        FTBL.EV_DisableCharacterDisplay(BOOK_DYNAMIC);
        FTBL.EV_ToggleCharacterFlag(BOOK_DYNAMIC);
        FTBL.EV_EnableCharacterDisplay(STACK);
        FTBL.EV_EnsureCharacterDraw(STACK);
        for (i = 0; i < n; ++i) {
            FTBL.EV_DisableCharacterDisplay(BOOK_FIRST + i);
            FTBL.EV_ToggleCharacterFlag(BOOK_FIRST + i);
        }
    } else if (book.displayMode == 1) {
        FTBL.EV_EnableCharacterDisplay(BOOK_DYNAMIC);
        FTBL.EV_EnsureCharacterDraw(BOOK_DYNAMIC);
        FTBL.EV_DisableCharacterDisplay(STACK);
        FTBL.EV_ToggleCharacterFlag(STACK);
        for (i = 0; i < n; ++i) {
            FTBL.EV_DisableCharacterDisplay(BOOK_FIRST + i);
            FTBL.EV_ToggleCharacterFlag(BOOK_FIRST + i);
        }
    } else {
        FTBL.EV_DisableCharacterDisplay(BOOK_DYNAMIC);
        FTBL.EV_ToggleCharacterFlag(BOOK_DYNAMIC);
        FTBL.EV_DisableCharacterDisplay(STACK);
        FTBL.EV_ToggleCharacterFlag(STACK);
        for (i = 0; i < n; ++i) {
            FTBL.EV_EnableCharacterDisplay(BOOK_FIRST + i);
            FTBL.EV_EnsureCharacterDraw(BOOK_FIRST + i);
        }
    }
    for (i = 0; i < n; ++i) {
        if (i > 0) {
            p.x = (WIDTH(i) + WIDTH(i - 1)) * .5f + h;
            p.y = (held[i].p.z + held[i - 1].p.z) * .5f;
            p.z = (held[i].p.x + held[i - 1].p.x) * .5f;
            h += (WIDTH(i) + WIDTH(i - 1)) * .5f;
        } else
            p.x = p.y = p.z = 0;
        FTBL.EV_AT_SetPos(BOOK_FIRST + i, 0x38000000, &p);
        r.x = 0;
        r.y = 0;
        r.z = 0;
        FTBL.EV_AT_SetAngY_0(BOOK_FIRST + i, 0x38000000, &r, 0);
    }
    if (book.displayMode == 1) {
        Vector3 pos;
        int i;
        Vector3i angle;
        for (i = 0; i < 20; ++i) {
            FTBL.dynaReadEvaluate(i, 2 * book.animationFrame + 1, &pos, &angle, "DYNB");
            pos.x *= 10;
            pos.y *= 10;
            pos.z *= 10;
            if (book.mirror < 0.f)
                pos.x *= -1.f;
            if (i != 1)
                FTBL.scenApplyPosOrRotToChildId(BOOK_DYNAMIC, i + 152, &pos, &angle, 0);
            else
                FTBL.scenApplyPosOrRotToChildId(BOOK_DYNAMIC, 172, &pos, &angle, 0);
        }
    }
}
void StartBookCarryQte(int type) {
    Vector3 target;
    book.carryPhase = 3;
    book.displayMode = 0;
    book.animationFrame = 0;
    FTBL.SetLoadingBusy();
    FTBL.GetCharaPosition(BOOK_RYO, -1, &target, 0);
    target.y += 1.5f;
    FTBL.UpdateMotionWorkWithPosition(FTBL.scenFindMotionwork(BOOK_SAI), &target, 1);
    if (type == 2) {
        book.maximumFrames = 18;
        RandomizeBookQteCommands(1);
        AdvanceBookQteCommand();
    } else {
        book.maximumFrames = 20;
        RandomizeBookQteCommands(0);
        AdvanceBookQteCommand();
    }
}
unsigned AdvanceBookQteCommand(void) {
    unsigned char c = bookQteCommands[book.commandIndex++];
    unsigned button = 0;
    if (c == 'L')
        button = 64;
    if (c == 'R')
        button = 4;
    if (c == 'U')
        button = 1;
    if (c == 'D')
        button = 16;
    if (button)
        FTBL.SetShowQteFlagForButtonType(button, book.maximumFrames, 0);
    return button;
}
void StackBooks(int count) {
    Vector3 p;
    Vector3i r;
    int i;
    float h = 0;
    FTBL.AT_SetLocalBaseChara(BOOK_BASE, BOOK_RYO);
    p.x = 0;
    p.y = 0;
    p.z = 0;
    FTBL.EV_AT_SetPos(BOOK_BASE, 0x38000000, &p);
    r.x = 49152;
    r.y = 16384;
    r.z = 0;
    FTBL.EV_AT_SetAngY_0(BOOK_BASE, 0x38000000, &r, 0);
    for (i = 0; i < count; ++i) {
        p.x = held[i].p.x;
        p.y = held[i].p.z + h;
        p.z = held[i].p.y;
        h += p.y;
        FTBL.EV_AT_SetPos(BOOK_FIRST + i, 0x38000000, &p);
        r.x = 0;
        r.y = 0;
        r.z = 0;
        FTBL.EV_AT_SetAngY_0(BOOK_FIRST + i, 0x38000000, &r, 0);
        FTBL.AT_SetLocalBaseChara(BOOK_FIRST + i, BOOK_BASE);
    }
}
void CreatePlacedBookStack(int index, float x, float z) {
    Vector3 p;
    Vector3i r;
    shen_name actor = FTBL.CreateEventCharacter(3, "bkDyn2", 0);
    bookCreated[bookCreatedCount++] = actor;
    bookPlaced[index] = actor;
    FTBL.EV_EnsureCharacterDraw(actor);
    FTBL.EV_EnableCharacterDisplay(actor);
    FTBL.AT_SetLocalBaseChara(actor, 0);
    FTBL.EV_SetCharaControllerFlags(actor, 2, 0);
    FTBL.EV_SetCharaControllerFlags(actor, 3, 0);
    SHENMUE_EVENT_BOUNDARY();
    FTBL.EV_SetCharaControllerFlags(actor, 1, 0);
    p.x = x;
    p.y = 127.5f;
    p.z = z;
    FTBL.EV_AT_SetPos(actor, 0x38000000, &p);
    r.x = 0;
    r.y = 0;
    r.z = 0;
    FTBL.EV_AT_SetAngY_0(actor, 0x38000000, &r, 0);
}
void UpdatePlacedBookStack(int index, int mode) {
    Vector3 p;
    Vector3i r;
    int i;
    shen_name actor = bookPlaced[index];
    if (mode == 0) {
        p.x = -1000;
        p.y = -1000;
        p.z = -1000;
        for (i = 12; i < 20; ++i)
            PLACE_PART(actor, bookPlacementSamples[i].index, &p, &r);
    }
    if (mode == 1) {
        int id = groups[index].group;
        p.x = -1000;
        p.y = -1000;
        p.z = -1000;
        for (i = 6; i < 20; ++i)
            PLACE_PART(actor, bookPlacementSamples[i].index, &p, &r);
        if (!groups[index].count) {
            r.x = 0;
            r.y = 32768;
            r.z = 0;
            FTBL.EV_AT_SetPos(putNames[id], 0x38000000, &bookPositions[id]);
            FTBL.EV_AT_SetAngY_0(putNames[id], 0x38000000, &r, 0);
            FTBL.EV_EnsureCharacterDraw(putNames[id]);
            FTBL.EV_EnableCharacterDisplay(putNames[id]);
        }
        p.x = -1000;
        p.y = -1000;
        p.z = -1000;
        for (i = 0; i < 36; ++i)
            PLACE_PART(putNames[id], i, &p, &r);
        for (i = 0; i < 12 * groups[index].count + 6; ++i)
            PLACE_PART(putNames[id], i, &bookParts[i].position, &bookParts[i].rotation);
    }
    if (mode == 2) {
        int id = groups[index].group;
        FTBL.EV_ToggleCharacterFlag(actor);
        FTBL.EV_DisableCharacterDisplay(actor);
        p.x = -1000;
        p.y = -1000;
        p.z = -1000;
        for (i = 0; i < 36; ++i)
            PLACE_PART(putNames[id], i, &p, &r);
        for (i = 0; i < 12 * (groups[index].count + 1); ++i)
            PLACE_PART(putNames[id], i, &bookParts[i].position, &bookParts[i].rotation);
    }
}
void HideBookStack(void) {
    int i;
    for (i = 0; i < 20; i++) {
        FTBL.EV_DisableCharacterDisplay(SHEN_NAME4('A', 'Z', 'O', 'U') + i);
        FTBL.EV_ToggleCharacterFlag(SHEN_NAME4('A', 'Z', 'O', 'U') + i);
    }
}
void MoveBookActor(shen_name actor, Vector3 *from, int *fromAngle, Vector3 *to, int *toAngle, int duration, int flags) {
    int i;
    if (from)
        movement.from = *from;
    else
        FTBL.GetCharaPosition(actor, -1, &movement.from, 0);
    movement.to = *to;
    movement.frame = 0;
    movement.duration = duration;
    movement.flags = flags;
    movement.actor = actor;
    if (fromAngle)
        for (i = 0; i < 3; ++i)
            movement.fromAngle[i] = fromAngle[i];
    else
        FTBL.GetScenarioCharacterEulerAngles(actor, (Vector3i *)movement.fromAngle, 0);
    for (i = 0; i < 3; ++i)
        movement.toAngle[i] = toAngle[i];
    FTBL.HLib_EnqueueTaskWithoutParameter(BookSmoothMovementCallback, 6, 13, BOOK_TASK);
}
void BookSmoothMovementCallback(void *data) {
    Vector3 p;
    Vector3i r;
    float amount = 0, fraction, remaining;
    ++movement.frame;
    fraction = (float)movement.frame / movement.duration;
    switch (movement.flags & 0xffff0000) {
    case 0:
        amount = fraction;
        break;
    case 0x10000:
        amount = (1 - FTBL.CalculateFixedCosine((int)(32768.f * fraction))) * .5f;
        break;
    case 0x20000:
        amount = 1 - FTBL.CalculateFixedCosine((int)(16384.f * fraction));
        break;
    }
    remaining = 1 - amount;
    if (movement.flags & 1)
        p.x = movement.from.x * remaining + movement.to.x * amount;
    else
        p.x = movement.from.x;
    if (movement.flags & 2)
        p.y = movement.from.y * remaining + movement.to.y * amount;
    else
        p.y = movement.from.y;
    if (movement.flags & 4)
        p.z = movement.from.z * remaining + movement.to.z * amount;
    else
        p.z = movement.from.z;
    r.x = InterpolateBookAngle(movement.fromAngle[0], movement.toAngle[0], amount);
    r.y = InterpolateBookAngle(movement.fromAngle[1], movement.toAngle[1], amount);
    r.z = InterpolateBookAngle(movement.fromAngle[2], movement.toAngle[2], amount);
    if (movement.flags & 0x100)
        FTBL.AttachScenarioCharacter(movement.actor, BOOK_RYO, 21, &p, &r);
    else {
        FTBL.EV_AT_SetPos(movement.actor, 0x38000000, &p);
        FTBL.EV_AT_SetAngY_0(movement.actor, 0x38000000, &r, 0);
    }
    if (movement.frame >= movement.duration)
        FTBL.HLib_DestroyCurrentTask();
}
int InterpolateBookAngle(int from, int to, float amount) {
    float start;
    float result;
    float end, diff;
    from &= 65535;
    to &= 65535;
    start = from;
    end = to;
    diff = start - end;
    if (diff > 32768.0f || diff < -32767.0f) {
        if (start > end)
            end += 65536.0f;
        else
            end -= 65536.0f;
    }
    result = (((end - start) * amount) + start);
    return (int)result;
}
float InterpolateBookPosition(float from, float to, float amount) {
    return from * (1.0f - amount) + to * amount;
}
void CopyBookPlayerAnchor(shen_name actor) {
    Vector3 position;
    Vector3i rotation;
    FTBL.GetCharaPosition(actor, -1, &position, 0);
    FTBL.GetScenarioCharacterEulerAngles(actor, &rotation, 0);
    FTBL.EV_AT_SetPos(bookPlayerAnchor, 0x38000000, &position);
    FTBL.EV_AT_SetAngY_0(bookPlayerAnchor, 0x38000000, &rotation, 0);
}
void SetBookPlayerCamera(int camera) {
    FTBL.EVS_LoopCamera(camera, bookPlayerAnchor, bookPlayerAnchor);
}
void CleanupBookWork(void) {
    FTBL.EV_FreeAuthorPak(0, "0035");
    FTBL.EV_NPC_NewLoadSw_0(0);
    FTBL.SelectCharacterFacialNode(FTBL.ctrlGetCharaByName(BOOK_SAI), 0);
    FTBL.npcFree(BOOK_KNK);
    FTBL.npcFree(BOOK_SAI);
    FTBL.npcFree(BOOK_KUN);
    FTBL.npcLockUnlock(BOOK_KNK);
    FTBL.npcLockUnlock(BOOK_SAI);
    FTBL.npcLockUnlock(BOOK_KUN);
    FTBL.EV_ResetFreeTalkFlags();
    FTBL.npcAdvanceTime(-1, 0);
    FTBL.srchClearTarget(2);
}
void CreateBookSmoke(void) {
    Vector3 position = {333.15079f, 127.9809f, 247.705f}, volume = {.1f, 0, .1f};
    Vector3 variance = {.002f, .002f, .002f}, velocity = {0, -.001f, 0};
    unsigned int effect = FTBL.CreateSmokeEffect(&position, &volume, 70, .08f, 0, 0);
    bookSmokeEffect = effect;
    FTBL.SetSmokeEffectFadeFactor(bookSmokeEffect, 21);
    FTBL.SetSmokeEffectFalloff(bookSmokeEffect, 144);
    FTBL.SetParticleEffectColour(0, bookSmokeEffect, 0, 144, 144, 112);
    FTBL.SetParticleEffectInitialScale(0, bookSmokeEffect, .329f);
    FTBL.SetParticleEffectSize(0, bookSmokeEffect, 1.56f, 1.41f);
    FTBL.SetParticleEffectBirthRate(0, bookSmokeEffect, 0);
    FTBL.SetParticleEffectVelocity(0, bookSmokeEffect, &velocity, &variance);
    FTBL.ResumeParticleEffect(0, bookSmokeEffect);
}
void BookSmokeStartCallback(void *data) {
    FTBL.SetParticleEffectBirthRate(0, bookSmokeEffect, 0);
    FTBL.HLib_DestroyCurrentTask();
}
void QueueBookSmoke(Vector3 *position, float amount, int frames) {
    Vector3 volume = {.1f, .1f, .1f};
    HLibTask *task = FTBL.HLib_EnqueueTaskWithoutParameter(BookSmokeStartCallback, 6, 13, BOOK_TASK);
    FTBL.HLib_SetupTimedTask(task, frames < 1 ? 1 : frames);
    FTBL.SetParticleEffectPosition(0, bookSmokeEffect, position, &volume);
    FTBL.SetParticleEffectBirthRate(0, bookSmokeEffect, amount * .1f * (1.0f / 256));
}
void BookQteLoadingBusyNullsub(void) {
}
int CheckBookTimeLimit(void) {
    int timeout = 0;
    EventDateTime t;
    FTBL.GetCurrentDateTime((DateTime *)&t);
    if (t.hour * 60 + t.minute >= 720) {
        timeout = 1;
        FTBL.DebugLogToFileRemoved("time out\n");
        FTBL.SetPlayerControlEnabled(0);
        ChangeBookEventState(7);
    }
    return timeout;
}
int IsBookTargetFacing(Vector3 *position, float distance, int yaw, int range, Vector3 *target) {
    Vector3 offset;
    int angle;
    offset.x = target->x - position->x;
    offset.y = target->y - position->y;
    offset.z = target->z - position->z;
    if (FTBL.GetEuclideanDistance(target, position) > distance)
        return 0;
    angle = (yaw - FTBL.InverseFixedAtan2(offset.x, offset.z)) & 65535;
    if (angle > 32767) {
        angle = ~angle;
        angle++;
        angle &= 65535;
    }
    if (angle >= range)
        return 0;
    return 1;
}
void BookFadeCallback(void *data) {
    FTBL.SetScreenFilmFade(0, 0, 0, 0, 0, 0, 0, 0, 0);
    FTBL.HLib_DestroyCurrentTask();
}
void PrepareBookAuthoredActor(shen_name actor) {
    float reflector[4] = {1, .3f, .3f, .3f};
    if (FTBL.ctrlGetCharaByName(actor)) {
        FTBL.EV_EnableCharacterDisplay(actor);
        FTBL.EV_EnsureCharacterDraw(actor);
        FTBL.EV_SetCharaControllerFlags(actor, 1, 0);
        FTBL.EV_SetCharaControllerFlags(actor, 3, 0);
        if ((actor & 0xff000000) == 0x5f000000) {
            FTBL.mtwkSetExtraFlag(FTBL.scenFindMotionwork(actor), 6, 2);
            FTBL.EV_SetCharacterAlphaEnabled(actor, 0);
            FTBL.SetScenarioReflectorBoardValues(actor, reflector);
            FTBL.SetRefBoardParamsForCharaById(actor, 1);
            FTBL.hmdlSetFlagsFor(FTBL.ctrlGetCharaByName(actor), 0, 8, 16);
            FTBL.hmdlSetFlagsFor(FTBL.ctrlGetCharaByName(actor), 1, 8, 16);
        }
    } else
        BOOK_MISSING(actor);
}
void HideBookActor(shen_name actor) {
    if (FTBL.ctrlGetCharaByName(actor)) {
        FTBL.EV_DisableCharacterDisplay(actor);
        FTBL.EV_ToggleCharacterFlag(actor);
    } else
        BOOK_MISSING(actor);
}
void StartBookCarryMotion(void) {
    ResetBookMotionLayers();
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(BOOK_RYO), bookMotionPresets[book.preset].motion, 0);
}
void SetBookPlayerSpeed(float speed) {
    FTBL.mtwkSetSpeed(FTBL.scenFindMotionwork(BOOK_RYO), speed, 0);
}
void ResetBookMotionLayers(void) {
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(BOOK_RYO), 73, 0, 3);
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(BOOK_RYO), 73, 0, 4);
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(BOOK_RYO), 73, 0, 1);
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(BOOK_RYO), 73, 0, 2);
}
void BookLeaveShelf(void) {
    Vector3i r;
    switch (book.phase) {
    case 0: {
        Vector3 p, q;
        FTBL.GetCharaPosition(BOOK_RYO, -1, &p, 0);
        if (p.x > 329) {
            p.x = 329;
            FTBL.EV_AT_SetPos(BOOK_RYO, 0x38000000, &p);
            FTBL.SetMotionRegionFlag(RYO_MOTION, 71, 0, 0);
        }
        FTBL.EVS_LoopCamera(2004, BOOK_RYO, BOOK_RYO);
        PlayBookVoice(7, 0);
        FTBL.mtwkRequestMotion(RYO_MOTION, 0xf002, 0);
        FTBL.HLib_SetupTaskDelay(70);
        FTBL.GetCharaPosition(BOOK_RYO, -1, &q, 0);
        if (q.x > 328.5f)
            SelectBookCompanionSide(1);
        else
            SelectBookCompanionSide(0);
        ++book.phase;
        break;
    }
    case 1:
        FTBL.mtwkRequestMotion(RYO_MOTION, 0xf024, 0);
        ++book.phase;
        break;
    case 2:
        if (FTBL.SetMotionRegionFlag(RYO_MOTION, 65, 1, 0)) {
            r.x = 0;
            r.y = 0;
            r.z = 0;
            FTBL.mtwkRequestMotion(RYO_MOTION, 0xf005, 0);
            FTBL.EV_AT_SetAngY_0(BOOK_RYO, 0x38000000, &r, 0);
            ++book.phase;
        }
        break;
    case 3:
        if (FTBL.SetMotionRegionFlag(RYO_MOTION, 65, 1, 0)) {
            FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
            FTBL.HLib_SetupTaskDelay(30);
            ++book.phase;
        }
        break;
    case 4:
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        if (bookRound >= 2) {
            SetBookCompanionPose(&companionPlacements[bookRound - 1].p, companionPlacements[bookRound - 1].yaw);
            FTBL.mtwkRequestMotion(SAI_MOTION, 6297, 0);
            FTBL.SetMotionRegionFlag(SAI_MOTION, 66, 0, 0);
            FTBL.mtwkSetRequestedRootMode(SAI_MOTION, 1);
            FTBL.SetMotionFrameTime(SAI_MOTION, 20, 0);
            bookCompanionTarget = companionPlacements[bookRound - 1].p;
        } else {
            SetBookCompanionPose(&companionPlacements[0].p, companionPlacements[0].yaw);
            bookCompanionTarget = companionPlacements[0].p;
        }
        ChangeBookEventState(5);
        break;
    }
}
void UpdateBookCompanionPosition(void) {
    Vector3 p;
    if (FTBL.GetMotionAnimationId(FTBL.scenFindMotionwork(BOOK_SAI), 0) == 6297) {
        FTBL.GetCharaPosition(BOOK_SAI, -1, &p, 0);
        p.x += (bookCompanionTarget.x - p.x) * .003f;
        p.z += (bookCompanionTarget.z - p.z) * .003f;
        FTBL.EV_AT_SetPos(BOOK_SAI, 0x38000000, &p);
    }
}
void PositionBookBase(void) {
    Vector3 a, b;
    Vector3i rotation = {0, 0, 0}, base = {0, 0, 16384}, stack = {0, 0, 0};
    FTBL.GetCharaPosition(BOOK_RYO, 21, &a, 0x40000000);
    FTBL.GetCharaPosition(BOOK_RYO, 14, &b, 0x40000000);
    base.x = FTBL.InverseFixedAtan2(a.x - b.x, a.z - b.z) - 16384;
    stack.z = FTBL.InverseFixedAtan2(b.y - a.y, 1) + 32768;
    a.x += b.x;
    a.y += b.y;
    a.z += b.z;
    a.x *= .5f;
    a.y *= .5f;
    a.z *= .5f;
    b.x = 0;
    b.y = -.12f;
    b.z = -.1f;
    rotation.x = 0;
    rotation.y = base.x;
    rotation.z = 0;
    FTBL.ApplyScenarioTranslationAndRotation(&a, &rotation, &b);
    if (book.variant == 2)
        b.y -= .1f;
    b.x = book.carryAnchor.x * (1 - book.carryAnchorBlend) + b.x * book.carryAnchorBlend;
    b.y = book.carryAnchor.y * (1 - book.carryAnchorBlend) + b.y * book.carryAnchorBlend;
    b.z = book.carryAnchor.z * (1 - book.carryAnchorBlend) + b.z * book.carryAnchorBlend;
    FTBL.EV_AT_SetAngY_0(bookAnchors.stack, 0x38000000, &base, 0);
    FTBL.EV_AT_SetPos(bookAnchors.stack, 0x38000000, &b);
    FTBL.EV_AT_SetAngY_0(bookAnchors.stacks[bookStackIndex], 0x38000000, &stack, 0);
}
void BookPickupCameraCallback(void *data) {
    Vector3i r;
    Vector3 p;
    r.x = r.z = 0;
    r.y = SampleBookCarryTrack(bookInitialCarryTracks[bookStackIndex], &p, 0, 1);
    p.y = 127.42f;
    FTBL.EV_AT_SetPos(bookAnchors.camera, 0x38000000, &p);
    FTBL.EV_AT_SetAngY_0(bookAnchors.camera, 0x38000000, &r, 0);
    book.desiredCamera = book.currentCamera = 2005;
    FTBL.EVS_LoopCamera(book.desiredCamera, bookAnchors.camera, bookAnchors.camera);
    FTBL.HLib_DestroyCurrentTask();
}
void BookPickUpStack(void) {
    Vector3i r;
    Vector3 p;
    switch (book.phase) {
    case 0:
        FTBL.SetPlayerControlEnabled(0);
        FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(BOOK_RYO), 1, leftHand, 10);
        FTBL.ApplyCharacterHandPoseCommand(FTBL.ctrlGetCharaByName(BOOK_RYO), 0, rightHand, 10);
        FTBL.EV_SetCharaControllerFlags(BOOK_RYO, 2, 0);
        FTBL.EV_SetCharaControllerFlags(BOOK_RYO, 3, 0);
        SHENMUE_EVENT_BOUNDARY();
        FTBL.EV_SetCharaControllerFlags(BOOK_RYO, 1, 0);
        FTBL.EV_SetCharaControllerFlags(BOOK_BASE, 1, 0);
        FTBL.mtwkSetSpeed(RYO_MOTION, 1, 0);
        FTBL.mtwkRequestMotion(RYO_MOTION, 0xf002, 0);
        p.x = PLACEMENT.p.x;
        p.y = PLACEMENT.p.y - .5f;
        p.z = PLACEMENT.p.z;
        FTBL.EV_AT_SetPos(bookAnchors.camera, 0x38000000, &p);
        r.x = 0;
        r.y = PLACEMENT.yaw;
        r.z = 0;
        FTBL.EV_AT_SetAngY_0(bookAnchors.camera, 0x38000000, &r, 0);
        book.desiredCamera = book.currentCamera = 2006;
        FTBL.EVS_LoopCamera(book.desiredCamera, bookAnchors.camera, bookAnchors.camera);
        FTBL.HLib_SetupTimedTask(FTBL.HLib_EnqueueTaskWithoutParameter(BookPickupCameraCallback, 6, 13, BOOK_TASK), 60);
        p.x = 0;
        p.y = -.45f;
        p.z = -.7f;
        r.x = 0;
        r.y = PLACEMENT.yaw + 32768;
        r.z = 0;
        FTBL.ApplyScenarioTranslationAndRotation(&PLACEMENT.p, &r, &p);
        FTBL.mtwkSetRequestedRootMode(RYO_MOTION, 1);
        FTBL.SetMotionFrameTime(RYO_MOTION, 15, 0);
        FTBL.CopyMotionTransition(RYO_MOTION, &p, PLACEMENT.yaw, 0, 0);
        if (PLACEMENT.yaw == 32768)
            FTBL.SetMotionTimeRelated(RYO_MOTION, 1, 5, 6291);
        else
            FTBL.SetMotionTimeRelated(RYO_MOTION, 1, 5, 6276);
        FTBL.mtwkSetExtraFlag(RYO_MOTION, 15, 0);
        FTBL.SetMotionRegionEvalTime(RYO_MOTION, 29, 0);
        ++book.phase;
        break;
    case 1:
        if (!FTBL.mtwkSetExtraFlag(RYO_MOTION, 58, 1)) {
            ResetBookRound();
            FTBL.EV_EnsureCharacterDraw(BOOK_BASE);
            FTBL.AT_SetLocalBaseChara(BOOK_BASE, -1);
            book.displayMode = 0;
            StartBookAnimation(20);
            ++book.phase;
        }
        break;
    case 2:
        book.frames = 10;
        ++book.phase;
        break;
    case 3:
        if (book.frames == 28)
            FTBL.Loop3DSoundEffect(930);
        if (FTBL.GetMotionFrame(RYO_MOTION, 0) >= 76) {
            FTBL.GetCharaPosition(STACK, -1, &book.carryAnchor, 0);
            book.carryAnchorBlend = 0;
            FTBL.AT_SetLocalBaseChara(STACK, bookAnchors.stack);
            p.x = 0;
            p.y = 0;
            p.z = 0;
            r.x = 0;
            r.y = 0;
            r.z = 0;
            END(STACK, &p, &r);
            FTBL.AT_SetLocalBaseChara(STACK, bookAnchors.stack);
            PositionBookBase();
            ++book.phase;
        }
        break;
    case 4:
        PositionBookBase();
        if (book.carryAnchorBlend < 1)
            book.carryAnchorBlend += .1f;
        else
            book.carryAnchorBlend = 1;
        if (book.frames == 78)
            FTBL.Loop3DSoundEffect(930);
        if (book.frames == 142) {
            ++book.phase;
            book.frames = 0;
        }
        break;
    case 5: {
        Vector3 target;
        Vector3i rotation;
        InitializeBookCarryState();
        book.idleFrames = 0;
        book.carryDistance = 0;
        FTBL.GetCharaPosition(BOOK_RYO, -1, &p, 0);
        FTBL.GetScenarioCharacterEulerAngles(BOOK_RYO, &r, 0);
        FTBL.DebugLogToFileRemoved("Route:%d\n", bookRound);
        rotation.x = 0;
        rotation.y = 0;
        rotation.z = 0;
        rotation.y = SampleBookCarryTrack(bookInitialCarryTracks[bookStackIndex], &target, 0, 0);
        END(BOOK_RYO, &target, &rotation);
        FTBL.mtwkRequestMotion(RYO_MOTION, bookMotionPresets[book.current].motion, 0);
        FTBL.SetMotionRegionEvalTime(RYO_MOTION, bookMotionPresets[book.current].firstFrame, 0);
        FTBL.mtwkSetRequestedRootMode(RYO_MOTION, 1);
        FTBL.SetMotionFrameTime(RYO_MOTION, 10, 0);
        book.frames = 0;
        ++book.phase;
        break;
    }
    case 6:
        if (bookStackIndex == 13 && bookRound >= 2) {
            SetBookCompanionPose(&companionPlacements[bookRound - 1].p, companionPlacements[bookRound - 1].yaw);
            FTBL.mtwkRequestMotion(SAI_MOTION, 6297, 0);
            FTBL.SetMotionRegionFlag(SAI_MOTION, 66, 0, 0);
            FTBL.mtwkSetRequestedRootMode(SAI_MOTION, 1);
            FTBL.SetMotionFrameTime(SAI_MOTION, 20, 0);
            bookCompanionTarget = companionPlacements[bookRound - 1].p;
        }
        PositionBookBase();
        if (book.frames >= 10) {
            book.desiredCamera = book.currentCamera = 0;
            StackBooks(20);
            book.phase = 100;
            SetBookPlayerSpeed(1);
            SelectBookStoryVariant();
            if (bookStoryVariant == 4 && bookRound == 13) {
                book.exitTicks = 30;
                FTBL.SetScreenFilmFade(28, 0, 0, 0, 0, 255, 0, 0, 0);
            }
        }
        break;
    case 100:
        UpdateBookCarry();
        if (book.exitTicks && !--book.exitTicks) {
            CleanupBookWork();
            FTBL.HLib_DestroyCurrentTask();
            UpdateBookResult(bookRound, 1);
            FTBL.EV_SetPlayerFlag(12, 1873, 1);
            FTBL.scenSetTaskFlags(8);
            FTBL.EV_scenQueueLoad(g_actNumber, SHEN_NAME4('W', 'B', '0', '0'), 0);
        }
        UpdateBookCompanionPosition();
        if ((!book.carryPhase && book.requested != 9) || book.carryPhase || book.displayMode)
            book.idleFrames = 0;
        if (book.idleFrames++ > 300) {
            PlayBookVoice(9, 0);
            book.idleFrames = 0;
        }
        if (book.carryPhase == 1)
            ChangeBookEventState(8);
        break;
    }
}
void ResetBookRound(void) {
    int i;
    FTBL.EV_EnsureCharacterDraw(BOOK_SAI);
    FTBL.EV_EnableCharacterDisplay(BOOK_SAI);
    if (bookStackIndex != 13 && bookRound >= 2) {
        SetBookCompanionPose(&companionPlacements[bookRound - 1].p, companionPlacements[bookRound - 1].yaw);
        FTBL.mtwkRequestMotion(SAI_MOTION, 6297, 0);
        FTBL.SetMotionRegionFlag(SAI_MOTION, 66, 0, 0);
        FTBL.mtwkSetRequestedRootMode(SAI_MOTION, 1);
        FTBL.SetMotionFrameTime(SAI_MOTION, 20, 0);
        bookCompanionTarget = companionPlacements[bookRound - 1].p;
    }
    if (bookRound >= 2)
        UpdatePlacedBookStack(bookRound - 2, 0);
    if (bookRound >= 3)
        UpdatePlacedBookStack(bookRound - 3, 2);
    for (i = 0; i < 20; ++i)
        FTBL.EV_SetupImageModule(BOOK_FIRST + i, bookTypes[bookStackTypes[bookStackIndex][i]].name);
}
void FinishBookRound(void) {
    Vector3 p;
    Vector3i r;
    p.x = 0;
    p.y = -10;
    p.z = 0;
    FTBL.EV_AT_SetPos(BOOK_BASE, 0x38000000, &p);
    r.x = 0;
    r.y = 0;
    r.z = 16384;
    FTBL.EV_AT_SetAngY_0(BOOK_BASE, 0x38000000, &r, 0);
    if (bookRound >= 2)
        UpdatePlacedBookStack(bookRound - 2, 1);
    SetBookActorPose(BOOK_RYO, &rounds[bookRound].p, rounds[bookRound].yaw);
    CreatePlacedBookStack(bookRound, bookSinglePositions[bookRound].x, bookSinglePositions[bookRound].z);
}
void BookIntroduction(void) {

    switch (book.phase) {
    case 0:
        ++book.phase;
        break;
    case 1: {
        HideBookActor(BOOK_SYE);
        HideBookActor(BOOK_KUN);
        HideBookActor(BOOK_KNK);
        FTBL.EV_SetCharaControllerFlags(BOOK_SAI, 2, 1);
        FTBL.EV_SetCharaControllerFlags(BOOK_SAI, 3, 1);
        SHENMUE_EVENT_BOUNDARY();
        FTBL.UnknownCharaFunc(BOOK_SAI);
        SHENMUE_EVENT_USE(BOOK_SAI);
        ++book.phase;
        break;
    }
    case 2:
        FTBL.EV_SetCharaControllerFlags(BOOK_SAI, 2, 0);
        book.entrySelection = 0;
        if (FTBL.EV_GetShenmueFlag(0x3a)) {
            PrepareBookAuthoredActor(BOOK_RYO);
            PrepareBookAuthoredActor(BOOK_SYE);
            PrepareBookAuthoredActor(BOOK_KNK);
            QueueBookAuthoredScene(0);
        }
        ++book.phase;
        break;
    case 3: {
        EventDateTime time;
        FTBL.GetCurrentDateTime((DateTime *)&time);
        time.hour = 9;
        time.minute = 0;
        FTBL.Shenmue_SetCurrentDateTimeTo((DateTime *)&time);
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        BeginBookCarry();
        ++book.phase;
        break;
    }
    case 4:
        FTBL.EV_LoadAudio("0035A000", 1);
        FTBL.EV_spmBeginSampleExecute(0);
        FTBL.camCtrlSetFovTransitionTo(1);
        FTBL.camCtrlSetState(0);
        EVT_AT_SetCam(2008, -1, -1, 6, 0, 0);

        PlaceBookActor(BOOK_RYO, 349.10001f, 127.42f, 232.59f, 8192);
        PlaceBookActor(BOOK_SAI, 343.67001f, 127.42f, 231.69f, 48241);
        SetBookActorMotion(BOOK_RYO, 6294);
        SetBookActorMotion(BOOK_SAI, 61445);

        book.playerFace = 7;
        book.companionFace = 3;
        ++book.phase;
        FTBL.HLib_SetupTaskDelay(90);
        break;
    case 5:
        FTBL.SetScreenFilmFade(15, 0, 0, 0, 0, 255, 0, 0, 0);
        FTBL.HLib_SetupTaskDelay(15);
        ++book.phase;
        break;
    case 6:
        FTBL.SetScreenFilmFade(15, 255, 0, 0, 0, 0, 0, 0, 0);
        PlaceBookActor(BOOK_RYO, 348.10001f, 127.42f, 232.59f, 6912);
        PlaceBookActor(BOOK_SAI, 347.04001f, 127.42f, 231.14f, 40368);
        SetBookActorMotion(BOOK_RYO, 6294);
        SetBookActorMotion(BOOK_SAI, 6295);
        if (FTBL.EV_GetShenmueFlag(0x3a)) {
            FTBL.EV_stepSetFlags(58, 0);
            FTBL.HLib_SetupTaskDelay(PlayBookVoice(0, 0) - 47);

        } else {
            FTBL.HLib_SetupTaskDelay(PlayBookVoice(1, 0) - 40);
        }
        ++book.phase;
        break;
    case 7:
        PlaceBookActor(BOOK_SAI, 346.20999f, 127.42f, 232.03999f, 16384);
        FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(BOOK_SAI), 0xf005, 0);
        FTBL.HLib_SetupTaskDelay(40);
        ++book.phase;
        break;
    case 8:
        FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
        FTBL.HLib_SetupTaskDelay(30);
        ++book.phase;
        break;
    case 9:
        PlaceBookActor(BOOK_RYO, 350.10999f, 127.42f, 231.25f, 0);
        SetBookCompanionPose(&companionPlacements[0].p, companionPlacements[0].yaw);
        FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(BOOK_SAI), 0x1897, 0);
        FTBL.HLib_SetupTaskDelay(30);
        ++book.phase;
        break;
    case 10:
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(BOOK_RYO), 0xf002, 0);
        companion.state = 0;
        FTBL.HLib_EnqueueTaskWithoutParameter(BookCompanionControlCallback, 6, 0x0d, BOOK_TASK);
        FTBL.CheckHelpIcon(1, 0, 0);
        ChangeBookEventState(5);
        break;
    }
}
void BookIdleInput(void) {
    Vector3 p;
    Vector3i r;
    EventDateTime t;
    int i, selected;
    float nearest, d;
    shen_name focus;
    FTBL.GetCharaPosition(BOOK_RYO, -1, &p, 0);
    FTBL.GetScenarioCharacterEulerAngles(BOOK_RYO, &r, 0);
    if (p.x > 344.28f && p.x < 350.6f && p.z > 230.29f && p.z < 233.36f) {
        FTBL.SetPlayerGameFlags(7, 1);
        SetBookRouteFlags(1);
    } else
        SetBookRouteFlags(0);
    if (FTBL.EVT_GetControllerInput(0, 0))
        book.idleFrames = 0;
    FTBL.GetCurrentDateTime((DateTime *)&t);
    if (FTBL.srchHasActiveLockonTarget() && t.hour >= 12)
        FTBL.srchRequestLockonExit();
    if (FTBL.ryoNotBusy()) {
        if (CheckBookTimeLimit()) {
            FTBL.mtwkRequestMotion(RYO_MOTION, 0xf002, 0);
            FTBL.mtwkSetRequestedRootMode(RYO_MOTION, 1);
            FTBL.SetMotionFrameTime(RYO_MOTION, 20, 0);
        }
        if (book.idleFrames++ > 900) {
            PlayBookVoice(8, 0);
            book.idleFrames = 0;
        }
    }
    FTBL.shenUpdateFlagEvaluation(0);
    FTBL.GetCharaPosition(BOOK_RYO, -1, &p, 0);
    if (p.x < 331.73f && p.z > 236.91f && FTBL.ryoNotBusy()) {
        FTBL.SetPlayerControlEnabled(0);
        ChangeBookEventState(6);
    }
    FTBL.GetCharaPosition(BOOK_RYO, -1, &p, 0);
    FTBL.GetScenarioCharacterEulerAngles(BOOK_RYO, &r, 0);
    nearest = 99;
    selected = -1;
    for (i = 0; bookStacks[i].p.y > 0; i++) {
        if (IsBookTargetFacing(&bookStacks[i].p, 1.8f, bookStacks[i].yaw + 32768, 14563, &p) && IsBookTargetFacing(&p, 1.8f, r.y, 11832, &bookStacks[i].p) &&
            FTBL.ryoNotBusy() && bookEnabled[i]) {
            d = FTBL.GetEuclideanDistance(&p, &bookStacks[i].p);
            if (nearest > d) {
                nearest = d;
                selected = i;
            }
        }
    }
    focus = FOCUS();
    if ((focus & 0xffffff) == (SHEN_NAME4('E', 'V', '0', 'A') & 0xffffff))
        selected = (focus - SHEN_NAME4('E', 'V', '0', 'A')) >> 24;
    if (selected >= 0 && selected < 14 && bookEnabled[selected]) {
        FTBL.GetBattleDataConfig(0, BOOK_BTBA);
        if (FTBL.GetBattleDataConfig(2, BOOK_BTBA)) {
            FTBL.SetPlayerControlEnabled(0);
            bookStackIndex = selected;
            bookEnabled[selected] = 0;
            bookSearchTargets[selected].flags |= 2;
            book.carryPhase = 7;
            if (FOCUS()) {
                FTBL.srchReset();
                FTBL.camCtrlSetFovTransitionTo(1);
                FTBL.camCtrlSetState(0);
                book.playerAlpha = 0;
                FTBL.HLib_EnqueueTaskWithoutParameter(BookPlayerAlphaCallback, 6, 13, BOOK_TASK);
                FTBL.EV_SetCharacterAlphaEnabled(BOOK_RYO, 1);
                ChangeBookEventState(4);
            } else
                ChangeBookEventState(3);
        }
    }
}
void BookPlayerAlphaCallback(void *data) {
    FTBL.SetScenarioCharacterTransparency(BOOK_RYO, book.playerAlpha);
    book.playerAlpha += .015f;
    if (book.playerAlpha > 1) {
        FTBL.SetScenarioCharacterTransparency(BOOK_RYO, 1);
        FTBL.HLib_DestroyCurrentTask();
    }
}
void SetBookActorPose(shen_name actor, Vector3 *position, int yaw) {
    Vector3i rotation = {0, yaw, 0};
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(actor), 71, 0, 0);
    FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(actor), 0);
    FTBL.SetMotionFrameTime(FTBL.scenFindMotionwork(actor), 0, 0);
    FTBL.EV_AT_SetPos(actor, 0x38000000, position);
    FTBL.EV_AT_SetAngY_0(actor, 0x38000000, &rotation, 0);
}
void PlaceBookActor(shen_name actor, float x, float y, float z, int yaw) {
    Vector3 position = {x, y, z};
    SetBookActorPose(actor, &position, yaw);
}
void SetBookActorMotion(shen_name actor, int motion) {
    FTBL.SetMotionRegionFlag(FTBL.scenFindMotionwork(actor), 71, 0, 0);
    FTBL.SetMotionFrameTime(FTBL.scenFindMotionwork(actor), 0, 0);
    FTBL.mtwkSetRequestedRootMode(FTBL.scenFindMotionwork(actor), 0);
    FTBL.mtwkRequestMotion(FTBL.scenFindMotionwork(actor), motion, 0);
}
void UpdateBookResult(int mode, int count) {
    int value = (FTBL.EV_GetPlayerFlag(15, 11) & 15) + count;
    value |= mode << 4;
    FTBL.EV_SetPlayerFlag(16, 11, value);
}
float BookQteBound(int type, int stack) {
    float a = bounds[stack][type][0];
    return a + ((bounds[stack][type][1] - a) * 0.25f) * book.difficulty;
}
unsigned RandomizeBookQteCommands(int type) {
    float r = FTBL.GetRandomNumberInRange(1);
    return SelectBookQteCommands(type, (int)(r + BookQteBound(type, bookRound / 3)));
}
unsigned SelectBookQteCommands(int type, int pattern) {
    unsigned count = 0xffffffffU;
    char *output = (char *)bookQteCommands;
    const char *source = patterns[bookRound / 3][type][pattern - 1];
    int command;
    do {
        int length = 0;
        while (source[length] != ',')
            ++length;
        command = *output++ = source[FTBL.shenGetRandomInt32(length)];
        source += length + 1;
        ++count;
    } while (command != 'E');
    output[-1] = 0;
    book.commandIndex = 0;
    return count;
}
void BookMotionSoundCallback(void *data) {
    int animation = FTBL.GetMotionAnimationId(FTBL.scenFindMotionwork(BOOK_RYO), 0);
    int frame = (int)FTBL.GetMotionFrame(FTBL.scenFindMotionwork(BOOK_RYO), 0), i;
    for (i = 0; bookSounds[i].animation; i++)
        if (animation == bookSounds[i].animation && frame == bookSounds[i].frame) {
            if (book.variant == 1)
                FTBL.Loop3DSoundEffect(705);
            else
                FTBL.Loop3DSoundEffect(1399);
        }
}
void AddBookMinutes(int minutes) {
    EventDateTime time;
    FTBL.GetCurrentDateTime((DateTime *)&time);
    time.minute += minutes;
    FTBL.Shenmue_SetCurrentDateTimeTo((DateTime *)&time);
}
void BookFaceLooksCallback(void *data) {
    float amount = 1;
    if (book.lastPlayerFace != book.playerFace) {
        if (book.playerFace == 14)
            amount = .5f;
        FTBL.SetHighModelAndFaceFlagsForChara(FTBL.ctrlGetCharaByName(BOOK_RYO), book.playerFace, 10, amount);
        book.lastPlayerFace = book.playerFace;
    }
    if (book.lastCompanionFace != book.companionFace) {
        FTBL.SetHighModelAndFaceFlagsForChara(FTBL.ctrlGetCharaByName(BOOK_SAI), book.companionFace, 10, amount);
        book.lastCompanionFace = book.companionFace;
    }
}
int MissingBookItem(void) {
    int i;
    for (i = 0; bookItems[i]; ++i)
        if (!FTBL.GetItemState(bookItems[i]))
            return 1;
    return 0;
}
void UpdateBookProgress(void) {
    int progress;
    if (bookRound < 10) {
        FTBL.EV_stepSetFlags(41, 1);
        return;
    }
    progress = (FTBL.EV_GetPlayerFlag(15, 10) & 0xf0) + 16;
    FTBL.EV_stepSetFlags(41, 0);
    if (MissingBookItem()) {
        FTBL.EV_SetPlayerFlag(12, 2044, 1);
        FTBL.EV_SetPlayerFlag(16, 10, (FTBL.EV_GetPlayerFlag(15, 10) & 15) | progress);
    }
}
void QueueBookAuthoredScene(int scene) {
    shen_name id;
    const char *source = definitions[scene].actors;
    int count = 0;
    authoredScene = scene;
    while (*source) {
        if (*source != ' ') {

            shen_name id = ReadBookName(source);
            authoredActors[count++] = id;
            PrepareBookAuthoredActor(id);
            BOOK_LOG("WakeUp Chara", id);
            source += 4;
        }
        ++source;
    }
    authoredActors[count] = 0;
    id = definitions[scene].scene;
    BOOK_LOG("Start Author", id);
    if (definitions[scene].flags & 1) {
        FTBL.SetScreenFilmFade(30, 0, 0, 0, 0, 255, 0, 0, 0);
        FTBL.HLib_SetupTimedTask(FTBL.HLib_EnqueueTaskWithoutParameter(BookAuthoredPreCallback, 6, 13, BOOK_TASK), 30);
    } else {
        FTBL.EV_authSceneCtrl(id);
        FTBL.HLib_EnqueueTaskWithoutParameter(BookAuthoredPreCallback, 6, 13, BOOK_TASK);
    }
    FTBL.HLib_SetupTaskDelay(0);
}
void BookAuthoredPreCallback(void *data) {
    if (DEF.sound) {
        FTBL.EV_LoadAudio(DEF.sound, DEF.track);
        FTBL.EV_spmBeginSampleExecute(0);
    }
    FTBL.EV_authSceneCtrl(DEF.scene);
    FTBL.HLib_SetCurrentTaskTo(BookAuthoredCallback);
    if (DEF.flags & 2)
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
}
void BookAuthoredCallback(void *data) {
    if (CompleteBookAuthoredScene()) {
        FTBL.HLib_ResolveDeferredCallback(FTBL.HLib_GetCurrentParentTask());
        FTBL.HLib_DestroyCurrentTask();
    } else if (FTBL.EV_authSceneCtrl(-6) == FTBL.EV_authSceneCtrl(-5) - 60) {
        if (DEF.flags & 4)
            FTBL.SetScreenFilmFade(60, 0, 0, 0, 0, 255, 0, 0, 0);
        if (DEF.flags & 0x20)
            FTBL.spmFadeOut(0);
    }
}
int CompleteBookAuthoredScene(void) {
    shen_name *p = authoredActors;
    if (FTBL.EV_authSceneCtrl(-1))
        return 0;
    while (*p) {
        if (*p != BOOK_SAI) {
            BOOK_LOG("Sleep Chara", *p);
            HideBookActor(*p);
        }
        ++p;
    }
    if (DEF.flags & 0x10) {
        FTBL.SetScreenFilmFade(30, 255, 0, 0, 0, 0, 0, 0, 0);
        FTBL.EV_LoadAudio("0035A000", 2);
        FTBL.EV_spmBeginSampleExecute(0);
    }
    return 1;
}
shen_name ReadBookName(const char *p) {
    union Name {
        shen_name name;
        char c[4];
    } a;
    a.c[0] = *p++;
    {
        char *c = a.c;
        c[1] = *p++;
        c[2] = *p++;
        c[3] = *p++;
        return a.name;
    }
}
void SetBookRouteFlags(int on) {
    int i;
    for (i = 0; i < 14; ++i) {
        if (on && bookEnabled[i])
            bookSearchTargets[i].flags &= ~2;
        else
            bookSearchTargets[i].flags |= 2;
    }
}
