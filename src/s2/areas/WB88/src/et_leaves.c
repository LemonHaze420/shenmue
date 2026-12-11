#if defined(SHENMUE_EVENT_OVERLAY)
#include "s2/areas/WB88/src/wb88.h"
static Vector3 wb88CameraEye, wb88CameraCentre, wb88CameraSide, wb88CameraOtherSide;
static int wb88CameraFov, wb88CameraZoom, wb88CameraPreviousZoom, wb88CameraHold;
static float wb88CameraOffsetX, wb88CameraOffsetY;
static int wb88LastLookX, wb88LastLookY;
void Wb88SetupLeaf(int i) {
    Wb88LeafWork *leaf;
    FTBL.EV_AT_SetPos(wb88LeafNames[i], 0x38000000, &wb88LeafOrigin);
    FTBL.EV_AT_SetAngY_0(wb88LeafNames[i], 0x38000000, &wb88LeafRotation, 0);
    FTBL.EV_DisableCharacterDisplay(wb88LeafNames[i]);
    leaf = &wb88Work.leaves[i];
    leaf->position.x = wb88LeafOrigin.x + FTBL.GetRandomNumberInRange(1);
    leaf->position.y = wb88LeafOrigin.y;
    leaf->position.z = wb88LeafOrigin.z;
    leaf->direction.x = 0;
    leaf->direction.y = 0;
    leaf->direction.z = 0;
    leaf->rotation.x = wb88LeafRotation.x;
    leaf->rotation.y = wb88LeafRotation.y;
    leaf->rotation.z = wb88LeafRotation.z;
    leaf->phase = 0;
    leaf->step = FTBL.shenGetRandomInt32(512);
    if (leaf->step < 256)
        leaf->step += 256;
    leaf->limit = FTBL.shenGetRandomInt32(15) * 4096;
    leaf->accumulated = 0;
    leaf->reserved34 = 0;
    leaf->inside = 0;
    leaf->state = 0;
    leaf->delay = FTBL.shenGetRandomInt32(10) * 30;
    leaf->blur = 0;
    leaf->alpha = 1;
    FTBL.ResetScenarioCharacterAttachment(wb88LeafNames[i]);
}
void Wb88MoveLeaves(void *data) {
    Vector3 ryoPosition, handPosition, unusedPosition, angles;
    Vector3i target, rotation;
    Vector3 direction, down = {0, -1, 0};
    int i;
    for (i = 20; i--;) {
        Wb88LeafWork *leaf = &wb88Work.leaves[i];
        switch (leaf->state) {
        case 0:
            leaf->direction.x = 0;
            leaf->direction.y = 0;
            leaf->direction.z = 0;
            leaf->delay--;
            if (wb88LeafNames[i] != SHEN_NAME4('H', 'A', 'P', 'J')) {
                if (leaf->delay < 1) {
                    leaf->state = 1;
                    FTBL.EV_EnableCharacterDisplay(wb88LeafNames[i]);
                    FTBL.Loop3DSoundEffect(189);
                }
            } else {
                if (wb88Work.duckTokens) {
                    leaf->state = 1;
                    FTBL.EV_EnableCharacterDisplay(wb88LeafNames[i]);
                    FTBL.Loop3DSoundEffect(189);
                    wb88Work.duckTokens--;
                    if (wb88Work.duckTokens < 1)
                        wb88Work.duckTokens = 0;
                    EVT_AT_SetSound(3102, 0);
                    EVT_AT_SetSound(3102, 10);
                } else
                    Wb88SetupLeaf(i);
            }
            break;
        case 1:
            direction.x = 1;
            direction.y = 0;
            direction.z = 0;
            FTBL.TransformScenarioDirection(0, &leaf->rotation, &direction);
            {
                float fall = FTBL.GetVector3DotProduct(&down, &direction);
                fall *= .009f;
                fall = __builtin_fabsf(fall);
                leaf->position.y -= fall + .003f;
            }
            leaf->direction.x = direction.x;
            leaf->direction.y = direction.y;
            leaf->direction.z = direction.z;
            leaf->position.x += FTBL.CalculateFixedSine(leaf->phase) * .007f;
            leaf->phase += leaf->step;
            leaf->accumulated += leaf->step;
            FTBL.EV_AT_SetPos(wb88LeafNames[i], 0x38000000, &leaf->position);
            leaf->rotation.x += 2 * leaf->step;
            leaf->rotation.y += 2 * leaf->step;
            leaf->rotation.z += 2 * leaf->step;
            FTBL.EV_AT_SetAngY_0(wb88LeafNames[i], 0x38000000, &leaf->rotation, 0);
            switch (wb88Work.alphaMode) {
            case 1:
                leaf->alpha -= .0083f;
                if (leaf->alpha < 0)
                    leaf->alpha = 0;
                break;
            case 2:
                leaf->alpha -= .016f;
                if (leaf->alpha < 0)
                    leaf->alpha = 0;
                break;
            }
            FTBL.SetCharacterAlpha(FTBL.ctrlGetCharaByName(wb88LeafNames[i]), leaf->alpha);
            if (leaf->position.y < .5f)
                Wb88SetupLeaf(i);
            if (leaf->accumulated >= leaf->limit) {
                leaf->accumulated = 0;
                leaf->step = FTBL.shenGetRandomInt32(512);
                if (leaf->step < 256)
                    leaf->step += 256;
                leaf->limit = FTBL.shenGetRandomInt32(15) * 4096;
            }
            break;
        case 2:
            FTBL.GetScenarioCharacterEulerAngles(RUDE, &target, 0);
            FTBL.GetScenarioCharacterEulerAngles(wb88LeafNames[i], &rotation, 0);
            if (wb88Work.approach) {
                angles.x = (float)((rotation.x - target.x) & 65535) / 182.04445f;
                angles.y = (float)((rotation.y - target.y) & 65535) / 182.04445f;
                angles.z = (float)((rotation.z - target.z) & 65535) / 182.04445f;
                if (angles.x > 180)
                    angles.x = 360 - angles.x;
                if (angles.y > 180)
                    angles.y = 360 - angles.y;
                if (angles.z > 180)
                    angles.z = 360 - angles.z;
                angles.x /= (float)wb88Work.approach;
                angles.y /= (float)wb88Work.approach;
                angles.z /= (float)wb88Work.approach;
                rotation.x += ((int)(angles.x * 8192 / 45)) & 65535;
                rotation.y += ((int)(angles.y * 8192 / 45)) & 65535;
                rotation.z += ((int)(angles.z * 8192 / 45)) & 65535;
            } else {
                rotation.x = target.x;
                rotation.y = target.y;
                rotation.z = target.z;
            }
            FTBL.EV_AT_SetAngY_0(wb88LeafNames[i], 0x38000000, &rotation, 0);
            break;
        case 3:
            FTBL.GetCharaPosition(RUDE, -1, &ryoPosition, 0x40000000);
            FTBL.GetScenarioCharacterEulerAngles(RUDE, &target, 0x40000000);
            FTBL.scenApplyPosOrRotToChildId(RUDE, 152, &handPosition, 0, 2);
            FTBL.ApplyScenarioTranslationAndRotation(&ryoPosition, &target, &handPosition);
            FTBL.EV_AT_SetPos(wb88LeafNames[i], 0x78000000, &handPosition);
            FTBL.EV_AT_SetAngY_0(wb88LeafNames[i], 0x78000000, &target, 0);
            break;
        }
    }
}
void Wb88AttachCaughtLeaves(void) {
    int n = 0;
    int i;
    for (i = 20; i--;)
        if (wb88Work.leaves[i].state == 3) {
            FTBL.AttachScenarioCharacter(wb88LeafNames[i], RYO, 14, &wb88Attachments[n].position, &wb88Attachments[n].rotation);
            wb88Work.leaves[i].state = -1;
            n++;
            FTBL.DebugLogToFileRemoved("Mode4 - %d!!\n", i);
        }
}
void Wb88CameraInitialize(void *camera) {
    Vector3 difference;
    FTBL.camCtrlGetNextCamPos(&wb88CameraEye);
    FTBL.camCtrlGetTargetPosition(&wb88CameraCentre);
    difference.x = wb88CameraCentre.x - wb88CameraEye.x;
    difference.y = wb88CameraCentre.y - wb88CameraEye.y;
    difference.z = wb88CameraCentre.z - wb88CameraEye.z;
    FTBL.Vector3_NormalizeInPlace(&difference);
    wb88CameraCentre.x = difference.x + wb88CameraEye.x;
    wb88CameraCentre.y = difference.y + wb88CameraEye.y;
    wb88CameraCentre.z = difference.z + wb88CameraEye.z;
    FTBL.camCtrlSetTargetPosition(&wb88CameraCentre);
    wb88CameraSide.x = -difference.z * 1.4f;
    wb88CameraSide.y = difference.y;
    wb88CameraSide.z = difference.x * 1.4f;
    wb88CameraOtherSide.x = -difference.z * 1.4f;
    wb88CameraOtherSide.y = difference.y;
    wb88CameraOtherSide.z = difference.x * 1.4f;
    wb88CameraFov = 10922;
    wb88CameraOffsetX = wb88CameraOffsetY = 0;
    wb88LastLookX = wb88LastLookY = 0;
    wb88CameraHold = 0;
    wb88CameraPreviousZoom = wb88CameraZoom = 0;
    FTBL.camCtrlSetUpdateCallback(Wb88CameraUpdate);
    Wb88CameraUpdate();
}
void Wb88CameraUpdate(void) {
    Vector3 position, previous;
    register Vector3 *side __asm__("r2");
    register float *centre __asm__("r3");
    register float *centreY __asm__("r7");
    float centreX;
    float *offset;
    int x, y;
    if (wb88CameraHold < 1) {
        x = FTBL.GetCurrentControlInput(5) - 128;
        y = FTBL.GetCurrentControlInput(6) - 128;
        wb88LastLookX = x;
        wb88LastLookY = y;
    } else {
        x = wb88LastLookX;
        y = wb88LastLookY;
        wb88CameraHold--;
        if (wb88CameraHold < 1)
            wb88CameraHold = 0;
    }
    do {
        if (Wb88GetZoomPercent() < 70) {
            offset = &wb88CameraOffsetX;
            centre = (float *)&wb88CameraCentre;
            centreX = *offset;
            centreY = centre;
            centreX += *centreY++;
            side = &wb88CameraSide;
        } else {
            offset = &wb88CameraOffsetX;
            centre = (float *)&wb88CameraCentre;
            centreX = *offset;
            centreY = centre;
            centreX += *centreY++;
            side = &wb88CameraOtherSide;
        }
        SHENMUE_EVENT_USE(side);
        SHENMUE_EVENT_USE(centre);
        SHENMUE_EVENT_USE(centreY);
        centreX += side->x * (float)x * .0078125f;
        position.x = centreX;
        position.y = wb88CameraOffsetY + *centreY - (float)y * .4f * .0078125f;
        position.z = (centre += 2, (float)x * side->z * .0078125f + *centre);
    } while (0);
    FTBL.camCtrlGetTargetPosition(&previous);
    position.x = (position.x - previous.x) / 28 + previous.x;
    position.y = (position.y - previous.y) / 28 + previous.y;
    position.z = (position.z - previous.z) / 28 + previous.z;
    FTBL.camCtrlSetTargetPosition(&position);
    switch (wb88CameraZoom) {
    case 1:
        if (wb88CameraFov > 1820) {
            wb88CameraFov -= 91;
            goto finish;
        }
        wb88CameraFov = 1820;
        break;
    case 2:
        if (wb88CameraFov < 10922) {
            wb88CameraFov += 273;
            goto finish;
        }
        wb88CameraFov = 10922;
        break;
    default:
        goto finish;
    }
    wb88CameraPreviousZoom = wb88CameraZoom;
    wb88CameraZoom = 0;
finish:
    FTBL.camCtrlSetPerspective((short)wb88CameraFov);
}
void Wb88SetCameraOffset(float x, float y) {
    wb88CameraOffsetX = x;
    wb88CameraOffsetY = y;
}
void Wb88SetCameraZoom(int mode) {
    wb88CameraPreviousZoom = wb88CameraZoom;
    wb88CameraZoom = mode;
    if (mode == 2)
        wb88CameraHold = 10;
    else
        wb88CameraHold = 0;
}
int Wb88GetCameraZoom(void) {
    return wb88CameraZoom;
}
int Wb88GetZoomPercent(void) {
    return (int)((((float)(0x2aaa - wb88CameraFov) / 182.04445f) / 49.99878f) * 100.0f);
}
int Wb88CameraControl(int mode) {
    int result;
    switch (mode) {
    case 0:
    case 1:
    case 2:
        Wb88SetCameraZoom(mode);
        result = 0;
        break;
    case 3:
        result = Wb88GetCameraZoom();
        break;
    case 4:
        result = Wb88GetZoomPercent();
        break;
    default:
        result = 0;
    }
    return result;
}
#endif
