#include "s2/areas/bkw0_event_dc.h"
#define BKW0_PRACTICE
#include "bkw0_dialogue.cpp"
#include "bkw0_authored.cpp"

int Bkw0NeedsFacingReset(int practice) {
    Vector3i rotation;
    int yaw = 0, difference;
    switch (practice) {
    case 0:
    case 1:
    case 9:
        yaw = bkw0ThrowPlayerYaw;
        break;
    }
    FTBL.GetScenarioCharacterEulerAngles(BKW0_RYO, &rotation, 0x40000000);
    difference = TrainingFacingDifference(yaw, rotation.y);
    if (difference < 0)
        difference = -difference;
    if (difference > 10922)
        return 1;
    return 0;
}
void Bkw0ClearThrowTracking(Bkw0Work *work) {
    work->differentThrows = 0;
    work->repeatedThrows = 0;
    work->consecutiveThrows = 0;
    work->previousFailure = -1;
    work->throwDirection = 0;
    work->throwDirections[0] = 0;
    work->throwDirections[1] = 0;
    work->throwDirections[2] = 0;
    work->throwDirections[3] = 0;
}

#include "bkw0_training.cpp"

void Bkw0PracticeCameraSequence(void *data) {
    Thr *thr = data;
    Bkw0Work *work = ThrGetWork(thr);
    int camera = ThrGetUser(thr, 0);
    ThrResetLoopCount(thr);
    do {
        ThrBeginStep(thr);
        switch (ThrGetSeq(thr)) {
        case 0:
            ThrWaitFrames(thr, 100, 1, 2);
            break;
        case 100:
            ThrWaitEventCamera(thr, 101, 1);
            break;
        case 101:
            TrainingSetCamera((TrainingWork *)work, camera);
            ThrWaitFrames(thr, 100, 1, 2);
            break;
        default:
            ThrProcess(thr);
            break;
        }
        ThrEndStep(thr);
    } while (ThrIsContinue(thr));
}
int Bkw0SelectPracticeCamera(Bkw0Work *work, int practice) {
    TrainingStats *control = &work->control;
    int camera = 0;
    if (!control->changeCamera)
        return control->practiceCamera;
    switch (practice) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 9:
        camera = control->practiceCamera == 9010 ? 9011 : 9010;
        break;
    default:
        FTBL.EventAssertMessageNullsub("./src/et_bukan2.c", 1334, "Illigal step number !");
        break;
    }
    control->changeCamera = 0;
    return camera;
}
void Bkw0KillPracticeCamera(TrainingStats *control) {
    TrainingKillOtherHandle(&control->cameraSequence, SHEN_NAME4('W', 'D', 'C', 'A'));
}
void Bkw0SetPracticeCamera(Thr *thr, shen_name camera) {
    Bkw0Work *work = ThrGetWork(thr);
    TrainingStats *control = &work->control;
    Thr *child;
    if (work->camera != camera) {
        FTBL.DebugLogToFileRemoved("cam old %d new %d\n", work->camera, camera);
        TrainingSetCamera((TrainingWork *)work, camera);
    }
    Bkw0KillPracticeCamera(control);
    child = ThrMakeChild(thr, Bkw0PracticeCameraSequence, SHEN_NAME4('W', 'D', 'C', 'A'), work, 3);
    ThrSetUserName(child, 0, camera);
    control->cameraSequence = child;
}

#include "bkw0_practice.cpp"
#include "bkw0_decision.cpp"
