#include "shenmue.h"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "s2/motion_work_dc.hpp"
#include "s2/frame_dc.hpp"
#include "s2/event_matrix_dc.hpp"
#include "s2/motion_stream_dc.hpp"
#include "s2/motion_ground_dc.hpp"
#include "s2/motion_yaw_dc.hpp"
#include "s2/camera_dc.hpp"
#include "s2/hand_dc.hpp"
#include "s2/fight.hpp"
#include "s2/math.hpp"
#include <cstring>
#include "platform/dc/matrix.hpp"
#include "platform/dc/sdk.hpp"
#include "s2/event_vector_dc.hpp"
#include "platform/dc/am2_vector.hpp"
#include "common/native_sqrt.hpp"
#include <cmath>

namespace shenmue {
namespace s2 {

namespace {
inline IKRig &FrameRig(MotionWork *work) {
    return reinterpret_cast<MotionWorkBindings *>(work)->rig;
}
inline const IKRig &FrameRig(const MotionWork *work) {
    return reinterpret_cast<const MotionWorkBindings *>(work)->rig;
}

enum MotionRegionFlag {
    MRF_Unknown01 = 0x1U,
    MRF_Unknown02 = 0x2U,
    MRF_Loop = 0x4U,
    MRF_ExcludeEndFrame = 0x8U,
    MRF_Transition = 0x10U,
    MRF_LeadFoot = 0x20U,
    MRF_Mirrored = 0x40U,
    MRF_Reinitialize = 0x80U,
    MRF_Independent = 0x100U,
    MRF_FollowLowerBody = 0x200U,
    MRF_ReturnToLowerBody = 0x400U,
    MRF_BlendToLowerBody = 0x800U,
    MRF_Unknown1000 = 0x1000U,
};

} // namespace

bool MOTN_HasHoldCommand(std::uint16_t animation);
std::int32_t MOTN_IsEndlessMotion(std::uint16_t animation);

// @verified - d
void mtwkProcessLayers(MotionWork *work) {
    std::uint32_t flags;
    std::int32_t rootMode, wasTracked, processed;
    processed = 0;
    for (std::int32_t region = 0; region < 5; ++region) {
        if (work->queuedMotionId[region]) {
            processed = 1;
            wasTracked = 0;
            rootMode = 0;
            const std::uint16_t *header = reinterpret_cast<const std::uint16_t *>(MOTN_GetDataForAnimId(work->queuedMotionId[region]));
            if (!header) {
                if (work->useMatrixOverrides == 0)
                    work->queuedMotionId[region] = 0xf001U;
                else
                    work->queuedMotionId[region] = 0xf0ebU;
                header = reinterpret_cast<const std::uint16_t *>(MOTN_GetDataForAnimId(work->queuedMotionId[region]));
            }
            if (work->useMatrixOverrides != static_cast<std::uint32_t>(static_cast<char>(header[1]) == 16)) {
                if (work->useMatrixOverrides == 0)
                    work->queuedMotionId[region] = 0xf001U;
                else
                    work->queuedMotionId[region] = 0xf0ebU;
                header = reinterpret_cast<const std::uint16_t *>(MOTN_GetDataForAnimId(work->queuedMotionId[region]));
            }
            work->previousRegionTrack[region] = work->regionTrack[region];
            if (work->regionFlags[region] & MRF_Transition)
                work->previousLayerSampleFrame[region] = work->layerSampleFrame[region];
            else
                work->previousLayerSampleFrame[region] = g_motionRegionClocks[region]->current.ticksTime;
            MotionStreamContext context;
            if (region == 3)
                UpdatePointersForCurrentFrame(&context, header, reinterpret_cast<void * SHENMUE_DC_PTR32 *>(const_cast<std::uint16_t * SHENMUE_DC_PTR32 *>(&work->armHandTracks[0])),
                    reinterpret_cast<void * SHENMUE_DC_PTR32 *>(const_cast<std::uint16_t * SHENMUE_DC_PTR32 *>(&work->regionTrack[3])));
            else if (region == 4)
                UpdatePointersForCurrentFrame(&context, header, reinterpret_cast<void * SHENMUE_DC_PTR32 *>(const_cast<std::uint16_t * SHENMUE_DC_PTR32 *>(&work->armHandTracks[1])),
                    reinterpret_cast<void * SHENMUE_DC_PTR32 *>(const_cast<std::uint16_t * SHENMUE_DC_PTR32 *>(&work->regionTrack[4])));
            else
                UpdatePointersForCurrentFrame(&context, header, 0, reinterpret_cast<void * SHENMUE_DC_PTR32 *>(const_cast<std::uint16_t * SHENMUE_DC_PTR32 *>(&work->regionTrack[region])));
            flags = motionInitStream | motionInitChannels;
            if ((work->regionFlags[region] & MRF_LeadFoot) != MOTN_GetLeadFootFlag(work->queuedMotionId[region])) {
                flags = motionInitStream | motionInitMirror | motionInitChannels;
                work->regionFlags[region] |= MRF_Mirrored;
            } else {
                work->regionFlags[region] &= ~MRF_Mirrored;
            }
            work->layerSampleFrame[region] = -1.0f;
            if (work->regionStepFrames[region]) {
                flags |= ((work->regionStepFrames[region] + 1) & 0xff) << 8;
                work->blendTotalFrames[region] = work->regionStepFrames[region] & 0xff;
            } else {
                work->blendTotalFrames[region] = 0;
            }
            work->blendRemainingFrames[region] = work->blendTotalFrames[region];
            if (flags & motionInitGraphFrames) {
                if (work->regionFlags[region] & MRF_Transition)
                    wasTracked = 1;
                work->regionFlags[region] |= MRF_Transition;
            } else {
                work->regionFlags[region] &= ~MRF_Transition;
            }
            float loopStart = -1.0f;
            float localTime = 0.0f;
            if (!(work->regionFlags[region] & MRF_Reinitialize)) {
                if (work->regionFlags[region] & MRF_BlendToLowerBody)
                    rootMode = 1;
                else
                    rootMode = work->currentRootMode;
                float stepFrames = static_cast<float>(work->regionStepFrames[region]);
                if (rootMode == 5) {
                    MotionRigClock *const clock = g_motionRegionClocks[region];
                    if (clock->playbackSpeed * stepFrames + clock->current.ticksTime > clock->current.maxTime) {
                        stepFrames = stepFrames -
                            ::ceilf(
                                (clock->current.maxTime - clock->current.ticksTime) / (0.00000011920929f > clock->playbackSpeed ? 1.0f : clock->playbackSpeed));
                    } else {
                        stepFrames = 0.0f;
                    }
                }
                const float lastFrame = static_cast<float>(static_cast<std::int16_t>(context.frameCount) - 1);
                if (rootMode == 3 || rootMode == 5) {
                    if (0.0f > work->pendingLayerStartFrame[region]) {
                        work->layerSampleFrame[region] = g_motionRegionClocks[region]->playbackSpeed * stepFrames;
                    } else {
                        if (work->pendingLayerStartFrame[region] > lastFrame)
                            work->pendingLayerStartFrame[region] = work->pendingLayerStartFrame[region] - lastFrame;
                        if (!(work->motionFlags & 0x4000U))
                            loopStart = work->pendingLayerStartFrame[region];
                        work->layerSampleFrame[region] = g_motionRegionClocks[region]->playbackSpeed * stepFrames + work->pendingLayerStartFrame[region];
                    }
                    if (work->layerSampleFrame[region] > lastFrame) {
                        if (MOTN_HasHoldCommand(work->queuedMotionId[region])) {
                            Vector3 travel = {0.0f, 0.0f, 0.0f};
                            Vector3 sampled;
                            if (region == 0) {
                                while (work->layerSampleFrame[region] > lastFrame - 0.0001f) {
                                    work->layerSampleFrame[region] = work->layerSampleFrame[region] - lastFrame;
                                    SampleNativeMotionRoot(work->queuedMotionId[region], work->rigBoneId, lastFrame, &sampled);
                                    travel.x = travel.x + sampled.x;
                                    travel.z = travel.z + sampled.z;
                                    if (!(0.0f > loopStart)) {
                                        SampleNativeMotionRoot(work->queuedMotionId[region], work->rigBoneId, loopStart, &sampled);
                                        travel.x = travel.x - sampled.x;
                                        travel.z = travel.z - sampled.z;
                                    }
                                    SampleNativeMotionRoot(work->queuedMotionId[region], work->rigBoneId, 0.0f, &sampled);
                                    travel.x = travel.x - sampled.x;
                                    travel.z = travel.z - sampled.z;
                                    loopStart = -1.0f;
                                }
                                localTime = work->layerSampleFrame[region];
                                SampleNativeMotionRoot(work->queuedMotionId[region], work->rigBoneId, localTime, &sampled);
                                travel.x = travel.x + sampled.x;
                                travel.z = travel.z + sampled.z;
                                if (work->motionFlags & 1U)
                                    Matrix4x4::preTranslate(travel.x, travel.y, travel.z);
                            } else {
                                while (work->layerSampleFrame[region] > lastFrame) {
                                    work->layerSampleFrame[region] = work->layerSampleFrame[region] - lastFrame;
                                    loopStart = -1.0f;
                                }
                                localTime = work->layerSampleFrame[region];
                            }
                        } else {
                            localTime = lastFrame;
                        }
                    } else {
                        localTime = work->layerSampleFrame[region];
                    }
                } else if (!(0.0f > work->pendingLayerStartFrame[region])) {
                    if (work->pendingLayerStartFrame[region] > lastFrame)
                        localTime = lastFrame;
                    else
                        localTime = work->pendingLayerStartFrame[region];
                    work->layerSampleFrame[region] = work->pendingLayerStartFrame[region];
                }
                work->pendingLayerStartFrame[region] = -1.0f;
            }
            if (region == 0) {
                if (work->regionFlags[region] & MRF_Transition) {
                    float timer, limit;
                    if (!wasTracked) {
                        timer = g_motionRegionClocks[region]->current.ticksTime;
                        limit = static_cast<float>(static_cast<std::int32_t>(GetMotionFrameCount(work->currentMotionId[region]) - 1));
                    } else {
                        timer = work->transitionTimer;
                        limit = work->transitionTimerLimit;
                    }
                    float reset = 0.0f > loopStart ? 0.0f : loopStart;
                    work->baseTimeScale = g_motionRegionClocks[region]->playbackSpeed;
                    switch (rootMode) {
                    case 3:
                        work->transitionTimerReset = work->transitionTimer = reset;
                        work->transitionTimerLimit = g_motionRegionClocks[region]->playbackSpeed * static_cast<float>(work->blendTotalFrames[region]) + reset;
                        break;
                    case 4:
                        work->transitionTimerReset = work->transitionTimer = timer;
                        work->transitionTimerLimit = limit;
                        break;
                    case 5:
                        work->transitionTimerReset = reset;
                        work->transitionTimer = timer;
                        work->transitionTimerLimit = limit;
                        break;
                    }
                }
                if (rootMode == 3)
                    work->motionFlags |= 0x4000U;
                if (0.0f > work->layerSampleFrame[region]) {
                    if (work->motionFlags & 0x2000U)
                        flags |= motionInitTranslation;
                } else if (!(work->motionFlags & 0x4000U)) {
                    flags |= motionInitTranslation;
                }
            }
#if SHENMUE_TARGET_S2_DC_JP_GAMEJAM
            if (work->overrideBlendTime > 0.0f)
                SetOverrideBlendTime(work->overrideBlendTime);
#else
            if (work->overrideBlendTime > 0.0f) {
                if (region != 0) {
                    if ((work->regionFlags[region] & MRF_FollowLowerBody) && !(work->regionFlags[region] & MRF_Independent))
                        SetOverrideBlendTime(work->overrideBlendTime);
                } else {
                    SetOverrideBlendTime(work->overrideBlendTime);
                }
            }
#endif
            if (rootMode == 2) {
                Rig_SetupMotionGraph(reinterpret_cast<MotionWorkBindings *>(work)->rig, &context, localTime, flags, region,
                    reinterpret_cast<MotionWorkBindings *>(work)->targets, reinterpret_cast<MotionWorkBindings *>(work)->rotations);
            } else {
                if (region == 0 && (work->motionFlags & 0x8000U)) {
                    flags |= motionInitSplitWindow;
                    if (work->motionFlags & motionInitBaking)
                        flags |= motionInitSwapLeadFoot;
                }
                mtwkRigEvaluateControllers(work, &context, loopStart, localTime, flags, static_cast<MotionRegion>(region));
            }
            work->previousMotionId[region] = work->currentMotionId[region];
            work->currentMotionId[region] = work->queuedMotionId[region];
            work->queuedMotionId[region] = 0;
            if (region != 0) {
                if (!(work->regionFlags[region] & MRF_FollowLowerBody) || (work->regionFlags[region] & MRF_Independent))
                    work->regionFlags[region] |= MRF_Independent;
            } else {
                reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.pelvisTransform.rows[3].x = 0.0f;
                reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.pelvisTransform.rows[3].y = 0.0f;
                reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.pelvisTransform.rows[3].z = 0.0f;
                if (!(work->regionFlags[region] & MRF_Transition)) {
                    if (0.0f > work->layerSampleFrame[region]) {
                        if (work->motionFlags & 0x2000U)
                            TranslatePelvisFromChannels(reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody, MI_Hermite);
                    } else if (!(work->motionFlags & 0x4000U)) {
                        float start = work->layerSampleFrame[region];
                        Vector3 end, begin;
                        float scale;
                        TranslatePelvisFromChannels(reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody, MI_Hermite);
                        SampleNativeMotionRoot(work->currentMotionId[region], work->rigBoneId, start, &end);
                        if (g_motionRegionClocks[region]->playbackSpeed > start) {
                            SampleNativeMotionRoot(work->currentMotionId[region], work->rigBoneId, 0.0f, &begin);
                            scale = 0.00000011920929f > start ? 1.0f : g_motionRegionClocks[region]->playbackSpeed / start;
                        } else {
                            start = start - g_motionRegionClocks[region]->playbackSpeed;
                            SampleNativeMotionRoot(work->currentMotionId[region], work->rigBoneId, start, &begin);
                            scale = 1.0f;
                        }
                        end.x = end.x - begin.x;
                        end.z = end.z - begin.z;
                        reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.pelvisTransform.rows[3].x =
                            end.x * scale + reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.pelvisTransform.rows[3].x;
                        reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.pelvisTransform.rows[3].z =
                            end.z * scale + reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.pelvisTransform.rows[3].z;
                    }
                } else {
                    if (work->currentRootMode == 2) {
                        if (0.0f > work->layerSampleFrame[region]) {
                            if (work->motionFlags & 0x2000U)
                                TranslatePelvisFromChannels(reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody, MI_Hermite);
                        } else if (!(work->motionFlags & 0x4000U)) {
                            TranslatePelvisFromChannels(reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody, MI_Hermite);
                        }
                    }
                }
                work->motionFlags &= ~0x2000U;
                if (!(0.0f > work->gaitSplitFraction))
                    SetGaitSplitFraction(work->gaitSplitFraction);
            }
            work->regionFlags[region] |= MRF_Unknown01;
            if (work->currentRootMode == 2 || !(work->regionFlags[region] & MRF_Transition))
                g_motionLayerEvaluated[region] = 1;
        }
        std::uint16_t clear = work->regionFlags[region];
        clear &= ~MRF_FollowLowerBody;
        clear &= ~MRF_ReturnToLowerBody;
        clear &= ~MRF_LeadFoot;
        clear &= ~MRF_Reinitialize;
        work->regionFlags[region] = clear;
    }
    if (processed)
        work->overrideBlendTime = -1.0f;
}

std::uint32_t TimestepUpdate(MotionRigClock *clock, std::uint32_t allowOverflow, std::uint32_t allowReset) {
#if defined(SHENMUE_TARGET_S2_DC_EU)
    float step = 0.0f;
    if (g_renderCallbackState < 0)
        step = clock->playbackSpeed;
    else if (g_renderCallbackState)
        step = clock->playbackSpeed * 1.2f;
    if (clock->current.ticksTime + step > clock->current.maxTime) {
        if (allowOverflow) {
            clock->current.ticksTime += step;
            clock->current.ticksTime = clock->current.splitTimeFrames +
                (0.0f > clock->current.ticksTime - ::ceilf(clock->current.maxTime) ? 0.0f : clock->current.ticksTime - ::ceilf(clock->current.maxTime));
            return 3;
        }
        if (allowReset) {
            clock->current.ticksTime = clock->current.splitTimeFrames;
            return 2;
        }
        clock->current.ticksTime = clock->current.maxTime;
        return 1;
    }
    clock->current.ticksTime += step;
    return 0;
#else
    if (clock->current.ticksTime + clock->playbackSpeed > clock->current.maxTime) {
        if (allowOverflow) {
            clock->current.ticksTime += clock->playbackSpeed;
            clock->current.ticksTime = clock->current.splitTimeFrames +
                (0.0f > clock->current.ticksTime - ::ceilf(clock->current.maxTime) ? 0.0f : clock->current.ticksTime - ::ceilf(clock->current.maxTime));
            return 3;
        }
        if (allowReset) {
            clock->current.ticksTime = clock->current.splitTimeFrames;
            return 2;
        }
        clock->current.ticksTime = clock->current.maxTime;
        return 1;
    }
    clock->current.ticksTime += clock->playbackSpeed;
    return 0;
#endif
}

std::uint32_t AnimClock_ForceJump(MotionRigClock *clock) {
#if defined(SHENMUE_TARGET_S2_DC_EU)
    float step = 0.0f;
    if (g_renderCallbackState < 0)
        step = 1.0f;
    else if (g_renderCallbackState)
        step = 1.0f * 1.2f;
    clock->current.ticksTime += step;
#else
    clock->current.ticksTime += 1.0f;
#endif
    if (!(clock->current.ticksTime < clock->current.maxTime))
        return 4;
    return 0;
}

void mtwkAdvanceAnimFrameAndLayers(MotionWork *work) {
    int reread = 0;
    Matrix4x4 channels;
    Vector3 end;
    if (work->overrideBlendTime > 0.0f)
        mtwkRigRunOverrideBlendPass(work);
    int result;
    if (!g_motionLayerEvaluated[0]) {
        if ((work->regionFlags[0] & MRF_Transition) && work->currentRootMode != 0 && work->currentRootMode != 2) {
            result = AnimClock_ForceJump(g_motionRegionClocks[0]);
        } else if ((work->regionFlags[0] & MRF_Transition) && work->currentRootMode == 0) {
            result = 4;
            g_motionRegionClocks[0]->current.ticksTime = g_motionRegionClocks[0]->current.maxTime;
        } else {
            std::uint32_t allowOverflow = work->regionFlags[0] & MRF_Loop;
            std::uint32_t allowReset = work->regionFlags[0] & MRF_ExcludeEndFrame;
            if (work->motionFlags & 0x200U)
                allowOverflow = allowReset = 0;
            result = TimestepUpdate(g_motionRegionClocks[0], allowOverflow, allowReset);
        }
    } else {
        result = 0;
    }
    if (result) {
        if ((work->regionFlags[0] & MRF_Transition) && work->currentRootMode != 0 && work->currentRootMode != 2) {
            work->regionFlags[0] &= 0xffefU;
            work->transitionTimer = -1.0f;
        } else if ((work->regionFlags[0] & MRF_Transition) && work->currentRootMode == 2) {
            work->regionFlags[0] &= 0xffefU;
            work->transitionTimer = -1.0f;
        }
    }
    if (result == 4) {
        BuildChannelTransformAtTime(FrameRig(work).lowerBody, &channels, g_motionRegionClocks[0]->current.maxTime, MI_HermiteAuto);
        end.x = channels.rows[3].x + FrameRig(work).lowerBody.pelvisTransform.rows[3].x;
        end.z = channels.rows[3].z + FrameRig(work).lowerBody.pelvisTransform.rows[3].z;
        g_motionRegionClocks[0]->current.ticksTime = 0.0f;
        mtwkRigEvaluateControllers(work, 0, 0.0f, 0.0f, motionInitChannels, LowerBody);
        reread = 1;
        BuildChannelTransformAtTime(FrameRig(work).lowerBody, &channels, g_motionRegionClocks[0]->current.splitTimeFrames, MI_HermiteAuto);
        FrameRig(work).lowerBody.pelvisTransform.rows[3].x = -(channels.rows[3].x - end.x);
        FrameRig(work).lowerBody.pelvisTransform.rows[3].z = -(channels.rows[3].z - end.z);
        work->regionFlags[0] |= MRF_Unknown01;
    } else if (result == 3) {
        BuildChannelTransformAtTime(FrameRig(work).lowerBody, &channels, ::ceilf(g_motionRegionClocks[0]->current.maxTime), MI_HermiteAuto);
        end.x = channels.rows[3].x + FrameRig(work).lowerBody.pelvisTransform.rows[3].x;
        end.z = channels.rows[3].z + FrameRig(work).lowerBody.pelvisTransform.rows[3].z;
        mtwkRigEvaluateControllers(work, 0, 0.0f, 0.0f, motionInitChannels, LowerBody);
        reread = 1;
        BuildChannelTransformAtTime(FrameRig(work).lowerBody, &channels, g_motionRegionClocks[0]->current.splitTimeFrames, MI_HermiteAuto);
        FrameRig(work).lowerBody.pelvisTransform.rows[3].x = -(channels.rows[3].x - end.x);
        FrameRig(work).lowerBody.pelvisTransform.rows[3].z = -(channels.rows[3].z - end.z);
    } else if (result == 2) {
        mtwkRigEvaluateControllers(work, 0, 0.0f, 0.0f, motionInitChannels, LowerBody);
        reread = 1;
        BuildChannelTransformAtTime(FrameRig(work).lowerBody, &channels, g_motionRegionClocks[0]->current.splitTimeFrames, MI_HermiteAuto);
        FrameRig(work).lowerBody.pelvisTransform.rows[3].x = -channels.rows[3].x;
        FrameRig(work).lowerBody.pelvisTransform.rows[3].z = -channels.rows[3].z;
    }
    if (work->blendRemainingFrames[0] && work->currentRootMode == 2) {
        work->blendRemainingFrames[0]--;
#if SHENMUE_TARGET_S2_DC_EU
        if (g_renderCallbackState >= 0 && work->blendRemainingFrames[0] % 6 == 4)
            work->blendRemainingFrames[0]--;
#endif
        work->layerBlendAlpha[0] = 1.0f - static_cast<float>(work->blendRemainingFrames[0]) / static_cast<float>(work->blendTotalFrames[0]);
        if (!work->blendRemainingFrames[0]) {
            mtwkClearOverrideCallbacksForBodyRegion(work, LowerBody);
            work->blendTotalFrames[0] = 0;
            work->regionFlags[0] &= 0xffefU;
        }
    } else {
        work->layerBlendAlpha[0] = 1.0f;
        if (work->previousRootMode == 2 && work->currentRootMode != 2)
            mtwkClearOverrideCallbacksForBodyRegion(work, LowerBody);
    }
    for (int region = 1; region < 5; ++region) {
        if ((work->regionFlags[region] & MRF_Independent) && !g_motionLayerEvaluated[region]) {
            if ((work->regionFlags[region] & MRF_Transition) && work->currentRootMode != 0 && work->currentRootMode != 2) {
                result = AnimClock_ForceJump(g_motionRegionClocks[region]);
            } else if ((work->regionFlags[region] & MRF_Transition) && work->currentRootMode == 0) {
                result = 4;
                g_motionRegionClocks[region]->current.ticksTime = g_motionRegionClocks[region]->current.maxTime;
            } else {
                std::uint32_t allowOverflow = work->regionFlags[region] & MRF_Loop;
                std::uint32_t allowReset = work->regionFlags[region] & MRF_ExcludeEndFrame;
                if (work->motionFlags & 0x200U)
                    allowOverflow = allowReset = 0;
                result = TimestepUpdate(g_motionRegionClocks[region], allowOverflow, allowReset);
            }
            if (result) {
                if ((work->regionFlags[region] & MRF_Transition) && work->currentRootMode != 0 && work->currentRootMode != 2) {
                    work->regionFlags[region] &= 0xffefU;
                    if (result == 4) {
                        work->regionFlags[region] |= MRF_Unknown01;
                        if (work->regionFlags[region] & MRF_BlendToLowerBody) {
                            work->regionFlags[region] &= 0xf7ffU;
                            work->regionFlags[region] &= 0xfeffU;
                        }
                    }
                } else if ((work->regionFlags[region] & MRF_Transition) && work->currentRootMode == 0) {
                    work->regionFlags[region] &= 0xffefU;
                    work->regionFlags[region] |= MRF_Unknown01;
                    if (work->regionFlags[region] & MRF_BlendToLowerBody) {
                        work->regionFlags[region] &= 0xf7ffU;
                        work->regionFlags[region] &= 0xfeffU;
                    }
                }
            }
            if (result > 1) {
                g_motionRegionClocks[region]->current.ticksTime = 0.0f;
                mtwkRigEvaluateControllers(work, 0, 0.0f, 0.0f, motionInitChannels, static_cast<MotionRegion>(region));
            }
        } else {
            g_motionRegionClocks[region]->current.ticksTime = g_motionRegionClocks[0]->current.ticksTime;
            if (reread) {
                mtwkRigEvaluateControllers(work, 0, 0.0f, 0.0f, motionInitChannels, static_cast<MotionRegion>(region));
                if (work->regionFlags[0] & MRF_Unknown01)
                    work->regionFlags[region] |= MRF_Unknown01;
            }
            if (!(work->regionFlags[0] & MRF_Transition))
                work->regionFlags[region] &= 0xffefU;
        }
        if (work->blendRemainingFrames[region] && work->currentRootMode == 2) {
            work->blendRemainingFrames[region]--;
#if SHENMUE_TARGET_S2_DC_EU
            if (g_renderCallbackState >= 0 && work->blendRemainingFrames[region] % 6 == 4)
                work->blendRemainingFrames[region]--;
#endif
            work->layerBlendAlpha[region] = 1.0f - static_cast<float>(work->blendRemainingFrames[region]) / static_cast<float>(work->blendTotalFrames[region]);
            if (!work->blendRemainingFrames[region]) {
                mtwkClearOverrideCallbacksForBodyRegion(work, static_cast<MotionRegion>(region));
                work->blendTotalFrames[region] = 0;
                work->regionFlags[region] &= 0xffefU;
            }
            if (work->regionFlags[region] & MRF_Independent)
                work->layerBlendAlpha[region] = 1.0f;
        } else {
            work->layerBlendAlpha[region] = 1.0f;
            if (work->previousRootMode == 2 && work->currentRootMode != 2)
                mtwkClearOverrideCallbacksForBodyRegion(work, static_cast<MotionRegion>(region));
        }
    }
    if (work->transitionTimer >= 0.0f) {
#if SHENMUE_TARGET_S2_DC_EU
        float step = 0.0f;
        if (g_renderCallbackState < 0)
            step = work->baseTimeScale;
        else if (g_renderCallbackState)
            step = work->baseTimeScale * 1.2f;
        work->transitionTimer += step;
#else
        work->transitionTimer += work->baseTimeScale;
#endif
        if (work->transitionTimer > work->transitionTimerLimit) {
            work->transitionTimer = work->transitionTimerReset;
            work->previousMotionId[0] = work->currentMotionId[0];
        }
    }
}

void mtwkApplySequenceCommands(MotionWork *work) {
    for (std::int32_t region = 0; region < 5; ++region) {
        if ((work->regionFlags[region] & MRF_Unknown01) && (!(work->regionFlags[region] & MRF_Transition) || work->currentRootMode == 2)) {
            if (MOTN_GetLoopFrame(work->currentMotionId[region]) == 0xffffU)
                work->regionFlags[region] |= 4U;
            else if (work->regionFlags[region] & 0x1000U)
                work->regionFlags[region] |= 4U;
            else
                work->regionFlags[region] &= 0xfffbU;
            if (MOTN_HasHoldCommand(work->currentMotionId[region])) {
                float holdTime;
                work->regionFlags[region] |= 8U;
                mtwkCopyRegionTimes(work, 0, 0, &holdTime, static_cast<MotionRegion>(region));
                mtwkTimePairClampAndPropagate(work, -1.0f, -1.0f, holdTime - 0.001f, static_cast<MotionRegion>(region));
            } else
                work->regionFlags[region] &= 0xfff7U;
        }
        if ((work->regionFlags[region] & MRF_Transition) && work->currentRootMode != 2)
            continue;
        if (work->layerLoopStartTime[region] < 0.0f && work->pendingLayerStartFrame[region] < 0.0f && work->layerSampleFrame[region] < 0.0f &&
            work->layerEndFrame[region] < 0.0f)
            continue;
        const float previousTicks = g_motionRegionClocks[region]->current.ticksTime;
        if (work->layerSampleFrame[region] >= 0.0f)
            work->pendingLayerStartFrame[region] = work->layerSampleFrame[region];
        mtwkAssignStaticDataForBodyRegion(
            work, work->layerLoopStartTime[region], work->pendingLayerStartFrame[region], work->layerEndFrame[region], static_cast<MotionRegion>(region));
        const float current = mtwkTimePairClampAndPropagate(
            work, work->layerLoopStartTime[region], work->pendingLayerStartFrame[region], work->layerEndFrame[region], static_cast<MotionRegion>(region));
        if (previousTicks > current && (work->regionFlags[region] & MRF_Unknown01) == 0) {
            mtwkRigEvaluateControllers(work, 0, 0.0f, 0.0f, motionInitChannels, static_cast<MotionRegion>(region));
            mtwkTimePairClampAndPropagate(work, -1.0f, current, -1.0f, static_cast<MotionRegion>(region));
        }
        if (region == 0) {
            if (work->pendingLayerStartFrame[region] > 0.0f) {
                g_motionLayerEvaluated[region] = 1;
                if (work->motionFlags & 0x4000U) {
                    FrameRig(work).lowerBody.pelvisTransform.rows[3].x = 0.0f;
                    FrameRig(work).lowerBody.pelvisTransform.rows[3].y = 0.0f;
                    FrameRig(work).lowerBody.pelvisTransform.rows[3].z = 0.0f;
                } else if (work->regionFlags[region] & MRF_Unknown01) {
                    IKRig &rig = FrameRig(work);
                    Vector3 offset;
                    Matrix4x4 channels;
                    offset.x = rig.lowerBody.pelvisTransform.rows[3].x;
                    offset.z = rig.lowerBody.pelvisTransform.rows[3].z;
                    BuildChannelTransformAtTime(rig.lowerBody, &channels, g_motionRegionClocks[0]->current.splitTimeFrames, MI_HermiteAuto);
                    offset.x += channels.rows[3].x;
                    offset.z += channels.rows[3].z;
                    TranslatePelvisFromChannels(rig.lowerBody, MI_Hermite);
                    rig.lowerBody.pelvisTransform.rows[3].x += offset.x;
                    rig.lowerBody.pelvisTransform.rows[3].z += offset.z;
                } else {
                    float earlier = 0.0f;
                    const float alpha = work->layerBlendAlpha[0];
                    if (current - FrameRig(work).lowerBody.clock.playbackSpeed > 0.0f)
                        earlier = current - FrameRig(work).lowerBody.clock.playbackSpeed;
                    mtwkTimePairClampAndPropagate(work, -1.0f, earlier, -1.0f, static_cast<MotionRegion>(region));
                    if (work->regionFlags[0] & MRF_Transition)
                        work->layerBlendAlpha[0] = 1.0f - static_cast<float>(work->blendRemainingFrames[0] + 1) / static_cast<float>(work->blendTotalFrames[0]);
                    TranslatePelvisFromChannels(FrameRig(work).lowerBody, MI_Hermite);
                    mtwkTimePairClampAndPropagate(work, -1.0f, current, -1.0f, static_cast<MotionRegion>(region));
                    work->layerBlendAlpha[0] = alpha;
                }
            }
            for (std::int32_t dependent = 1; dependent < 5; ++dependent)
                if (!(work->regionFlags[dependent] & MRF_Independent))
                    g_motionRegionClocks[dependent]->current.ticksTime = current;
        }
        work->layerLoopStartTime[region] = -1.0f;
        work->pendingLayerStartFrame[region] = -1.0f;
        work->layerEndFrame[region] = -1.0f;
        work->layerSampleFrame[region] = -1.0f;
    }
    work->motionFlags &= ~0x4000U;
    if (work->motionFlags & 0x200U) {
        FrameRig(work).lowerBody.pelvisTransform.rows[3].x = 0.0f;
        FrameRig(work).lowerBody.pelvisTransform.rows[3].y = 0.0f;
        FrameRig(work).lowerBody.pelvisTransform.rows[3].z = 0.0f;
    }
    if (work->regionFlags[0] & MRF_Unknown01)
        work->activeRootYawOffset = work->requestedRootYawOffset;
    if (work->activeRootYawOffset && !(work->regionFlags[0] & MRF_Transition)) {
        const MotionTimePair &pair = g_motionRegionClocks[0]->current;
        float span = (pair.maxTime - pair.splitTimeFrames) * 0.5f;
        const float elapsed = pair.ticksTime - pair.splitTimeFrames;
        std::int32_t angle;
        if (span > elapsed)
            angle = static_cast<std::int32_t>((static_cast<float>(static_cast<std::int16_t>(work->activeRootYawOffset) / 2) * elapsed) / span);
        else {
            const float yaw = static_cast<float>(static_cast<std::int16_t>(work->activeRootYawOffset));
            span += span;
            angle = static_cast<std::int16_t>(static_cast<std::int32_t>(yaw - ((span - elapsed) * yaw) / span));
        }
        Matrix4x4::RotateAroundY_Wrapper(static_cast<std::int16_t>(angle));
    }
}

// @verified - d
void mtwkUpdatePelvisYaw(MotionWork *work) {
    MotionWork &state = *work;
    std::int16_t step = static_cast<std::int16_t>(state.pelvisYawStep);
    const std::int16_t clamp = state.pelvisYawClamp;
    const std::int16_t targetYaw = state.pelvisYawTarget;
    const std::int16_t threshold = static_cast<std::int16_t>(static_cast<std::int32_t>(static_cast<float>(clamp) * 0.30000001f));
    const std::int16_t delta = static_cast<std::int16_t>(targetYaw - state.pelvisYawCurrent);
    const std::int16_t distance = static_cast<std::int16_t>(static_cast<std::int32_t>(std::fabs(static_cast<float>(delta))));
    if (distance < threshold)
        step = static_cast<std::int16_t>(static_cast<std::int32_t>(static_cast<float>(step) * (static_cast<float>(delta) / static_cast<float>(threshold))));
    else
        step = delta < 0 ? static_cast<std::int16_t>(-step) : step;
    if (static_cast<float>(distance) < std::fabs(static_cast<float>(step)))
        step = delta;
    const float magnitude = std::fabs(static_cast<float>(step));
    if (0.00000011920929f > static_cast<float>(magnitude)) {
        state.pelvisYawRamp = 0.0f;
    } else {
        const float ramp = state.pelvisYawRamp + 0.2f;
        state.pelvisYawRamp = ramp;
        if (ramp > 1.0f)
            state.pelvisYawRamp = 1.0f;
    }
    std::int16_t &current = state.pelvisYawCurrent;
    current = static_cast<std::int16_t>(static_cast<std::int32_t>(static_cast<float>(step) * state.pelvisYawRamp)) + current;
    state.pelvisYawVelocity = step;
    if (state.pelvisYawCurrent > clamp)
        state.pelvisYawCurrent = clamp;
    else if (static_cast<std::int32_t>(state.pelvisYawCurrent) < -static_cast<std::int32_t>(clamp))
        state.pelvisYawCurrent = static_cast<std::int16_t>(-clamp);
    state.pelvisYawHalf = static_cast<std::int16_t>(state.pelvisYawCurrent / 2);
    if (state.pelvisYawHalf > 3640)
        state.pelvisYawHalf = 3640;
    else if (state.pelvisYawHalf < -3640)
        state.pelvisYawHalf = -3640;
}

void mtwkInstallConstraintTargetCallback(MotionWork *work, std::uint32_t controller) {
    switch (controller) {
    case 0:
        reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.pelvisPositionCallback.evaluate = Motionwork_PelvisOverride;
        reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.pelvisPositionCallback.parameters =
            &reinterpret_cast<MotionWorkBindings *>(work)->targets[0];
        break;
    case 1:
        if (!reinterpret_cast<MotionWorkBindings *>(work)->rig.useOverride)
            reinterpret_cast<MotionWorkBindings *>(work)->rig.chest.target.callback.evaluate = Motionwork_ChestIKEffectorOverride;
        else
            reinterpret_cast<MotionWorkBindings *>(work)->rig.chest.target.callback.evaluate = cbEvaluateTargetPosOverride;
        reinterpret_cast<MotionWorkBindings *>(work)->rig.chest.target.callback.parameters = &reinterpret_cast<MotionWorkBindings *>(work)->targets[4];
        break;
    case 2:
        reinterpret_cast<MotionWorkBindings *>(work)->rig.head.target.callback.evaluate = cbEvaluateLookAtOverride;
        reinterpret_cast<MotionWorkBindings *>(work)->rig.head.target.callback.parameters = &reinterpret_cast<MotionWorkBindings *>(work)->targets[6];
        break;
    case 3:
        if (!reinterpret_cast<MotionWorkBindings *>(work)->rig.useOverride)
            reinterpret_cast<MotionWorkBindings *>(work)->rig.rightArm.target.callback.evaluate = Arm_TargetEffectorOverride;
        else
            reinterpret_cast<MotionWorkBindings *>(work)->rig.rightArm.target.callback.evaluate = cbEvaluateTargetPosOverride;
        reinterpret_cast<MotionWorkBindings *>(work)->rig.rightArm.target.callback.parameters = &reinterpret_cast<MotionWorkBindings *>(work)->targets[7];
        break;
    case 4:
        if (!reinterpret_cast<MotionWorkBindings *>(work)->rig.useOverride)
            reinterpret_cast<MotionWorkBindings *>(work)->rig.leftArm.target.callback.evaluate = Arm_TargetEffectorOverride;
        else
            reinterpret_cast<MotionWorkBindings *>(work)->rig.leftArm.target.callback.evaluate = cbEvaluateTargetPosOverride;
        reinterpret_cast<MotionWorkBindings *>(work)->rig.leftArm.target.callback.parameters = &reinterpret_cast<MotionWorkBindings *>(work)->targets[8];
        break;
    case 5:
        reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.leftFoot.callback.evaluate = cbEvaluateTargetPosOverride;
        reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.leftFoot.callback.parameters = &reinterpret_cast<MotionWorkBindings *>(work)->targets[2];
        break;
    case 6:
        reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.rightFoot.callback.evaluate = cbEvaluateTargetPosOverride;
        reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.rightFoot.callback.parameters = &reinterpret_cast<MotionWorkBindings *>(work)->targets[3];
        break;
    default:
        if (reinterpret_cast<MotionWorkBindings *>(work)->rig.useOverride) {
            switch (controller) {
            case 7:
                reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.overridePelvisTarget->callback.evaluate = cbEvaluateTargetPosOverride;
                reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.overridePelvisTarget->callback.parameters =
                    &reinterpret_cast<MotionWorkBindings *>(work)->targets[1];
                break;
            case 8:
                reinterpret_cast<MotionWorkBindings *>(work)->rig.head.aimTargetNode->callback.evaluate = cbEvaluateTargetPosOverride;
                reinterpret_cast<MotionWorkBindings *>(work)->rig.head.aimTargetNode->callback.parameters =
                    &reinterpret_cast<MotionWorkBindings *>(work)->targets[5];
                break;
            }
        }
        break;
    }
}

void mtwkClearConstraintTargetCallbackIfInactive(MotionWork *work, std::uint32_t controller) {
    switch (controller) {
    case 0:
        if (!(work->regionFlags[0] & MRF_Transition) || work->currentRootMode != 2) {
            FrameRig(work).lowerBody.pelvisPositionCallback.evaluate = 0;
            FrameRig(work).lowerBody.pelvisPositionCallback.parameters = 0;
        }
        break;
    case 1:
        if (!(work->regionFlags[1] & MRF_Transition) || work->currentRootMode != 2) {
            FrameRig(work).chest.target.callback.evaluate = 0;
            FrameRig(work).chest.target.callback.parameters = 0;
        }
        break;
    case 2:
        if (!(work->regionFlags[2] & MRF_Transition) || work->currentRootMode != 2) {
            FrameRig(work).head.target.callback.evaluate = 0;
            FrameRig(work).head.target.callback.parameters = 0;
        }
        break;
    case 3:
        if (!(work->regionFlags[3] & MRF_Transition) || work->currentRootMode != 2) {
            FrameRig(work).rightArm.target.callback.evaluate = 0;
            FrameRig(work).rightArm.target.callback.parameters = 0;
        }
        break;
    case 4:
        if (!(work->regionFlags[4] & MRF_Transition) || work->currentRootMode != 2) {
            FrameRig(work).leftArm.target.callback.evaluate = 0;
            FrameRig(work).leftArm.target.callback.parameters = 0;
        }
        break;
    case 5:
        if (!(work->regionFlags[0] & MRF_Transition) || work->currentRootMode != 2) {
            FrameRig(work).lowerBody.leftFoot.callback.evaluate = 0;
            FrameRig(work).lowerBody.leftFoot.callback.parameters = 0;
        }
        break;
    case 6:
        if (!(work->regionFlags[0] & MRF_Transition) || work->currentRootMode != 2) {
            FrameRig(work).lowerBody.rightFoot.callback.evaluate = 0;
            FrameRig(work).lowerBody.rightFoot.callback.parameters = 0;
        }
        break;
    default:
        if (!FrameRig(work).useOverride)
            break;
        switch (controller) {
        case 7:
            if (!(work->regionFlags[0] & MRF_Transition) || work->currentRootMode != 2) {
                FrameRig(work).lowerBody.overridePelvisTarget->callback.evaluate = 0;
                FrameRig(work).lowerBody.overridePelvisTarget->callback.parameters = 0;
            }
            break;
        case 8:
            if (!(work->regionFlags[2] & MRF_Transition) || work->currentRootMode != 2) {
                FrameRig(work).head.aimTargetNode->callback.evaluate = 0;
                FrameRig(work).head.aimTargetNode->callback.parameters = 0;
            }
            break;
        }
        break;
    }
}

#define SHENMUE_BIND_FRAME_CALLBACK(callback, function, data)                                                                                                  \
    do {                                                                                                                                                       \
        (callback).evaluate = function;                                                                                                                        \
        (callback).parameters = data;                                                                                                                          \
    } while (0)

void mtwkInstallActiveOverrideCallbacks(MotionWork *work) {
    MotionWorkBindings *const bindings = reinterpret_cast<MotionWorkBindings *>(work);
    if (bindings->targets[0].callback)
        SHENMUE_BIND_FRAME_CALLBACK(bindings->rig.lowerBody.pelvisPositionCallback, Motionwork_PelvisOverride, &bindings->targets[0]);
    if (bindings->targets[6].callback)
        SHENMUE_BIND_FRAME_CALLBACK(bindings->rig.head.target.callback, cbEvaluateLookAtOverride, &bindings->targets[6]);
    if (bindings->targets[2].callback)
        SHENMUE_BIND_FRAME_CALLBACK(bindings->rig.lowerBody.leftFoot.callback, cbEvaluateTargetPosOverride, &bindings->targets[2]);
    if (bindings->targets[3].callback)
        SHENMUE_BIND_FRAME_CALLBACK(bindings->rig.lowerBody.rightFoot.callback, cbEvaluateTargetPosOverride, &bindings->targets[3]);
    if (!bindings->rig.useOverride) {
        if (bindings->targets[4].callback)
            SHENMUE_BIND_FRAME_CALLBACK(bindings->rig.chest.target.callback, Motionwork_ChestIKEffectorOverride, &bindings->targets[4]);
        if (bindings->targets[7].callback)
            SHENMUE_BIND_FRAME_CALLBACK(bindings->rig.rightArm.target.callback, Arm_TargetEffectorOverride, &bindings->targets[7]);
        if (bindings->targets[8].callback)
            SHENMUE_BIND_FRAME_CALLBACK(bindings->rig.leftArm.target.callback, Arm_TargetEffectorOverride, &bindings->targets[8]);
    } else {
        if (bindings->targets[4].callback)
            SHENMUE_BIND_FRAME_CALLBACK(bindings->rig.chest.target.callback, cbEvaluateTargetPosOverride, &bindings->targets[4]);
        if (bindings->targets[1].callback) {
            bindings->rig.lowerBody.overridePelvisTarget->callback.evaluate = cbEvaluateTargetPosOverride;
            bindings->rig.lowerBody.overridePelvisTarget->callback.parameters = &bindings->targets[1];
        }
        if (bindings->targets[5].callback) {
            bindings->rig.head.aimTargetNode->callback.evaluate = cbEvaluateTargetPosOverride;
            bindings->rig.head.aimTargetNode->callback.parameters = &bindings->targets[5];
        }
        if (bindings->targets[7].callback)
            SHENMUE_BIND_FRAME_CALLBACK(bindings->rig.rightArm.target.callback, cbEvaluateTargetPosOverride, &bindings->targets[7]);
        if (bindings->targets[8].callback)
            SHENMUE_BIND_FRAME_CALLBACK(bindings->rig.leftArm.target.callback, cbEvaluateTargetPosOverride, &bindings->targets[8]);
    }
}

#undef SHENMUE_BIND_FRAME_CALLBACK

std::int32_t mtwkUpdateOverrideCallbacks(MotionWork *work) {
    std::int32_t controllers = 7, controller;
    if (FrameRig(work).useOverride)
        controllers = 9;
    for (controller = 0; controller < controllers; ++controller) {
        Vector3 *const target = const_cast<Vector3 * SHENMUE_DC_PTR32 >(work->activeConstraintTarget[controller]);
        if (target) {
            Matrix4x4::TransformPoint(*target, *target);
            work->latchedConstraintTarget[controller] = work->activeConstraintTarget[controller];
            work->activeConstraintTarget[controller] = 0;
        }
    }
    for (controller = 0; controller < controllers; ++controller) {
        if (work->latchedConstraintTarget[controller]) {
            work->constraintStateBits &= ~(7U << controller * 3);
            work->constraintStateBits |= 1U << controller * 3;
            work->constraintStateBits |= 2U << controller * 3;
            mtwkInstallConstraintTargetCallback(work, controller);
        } else if ((work->constraintStateBits >> controller * 3) & 7U) {
            if ((work->constraintStateBits >> controller * 3) & 6U) {
                work->constraintStateBits &= ~(6U << controller * 3);
                work->constraintStateBits |= 4U << controller * 3;
                mtwkInstallConstraintTargetCallback(work, controller);
            } else {
                work->constraintStateBits &= ~(7U << controller * 3);
                mtwkClearConstraintTargetCallbackIfInactive(work, controller);
            }
        }
    }
    if (!FrameRig(work).useOverride) {
        if (work->pelvisYawCurrent == 0 && work->pelvisYawHalf == 0 && work->pelvisYawTarget == 0) {
            if (!(work->regionFlags[0] & MRF_Transition) || work->currentRootMode != 2)
                FrameRig(work).lowerBody.pelvisRotationCallback.evaluate = 0;
            if (!(work->regionFlags[1] & MRF_Transition) || work->currentRootMode != 2)
                FrameRig(work).chest.upperRotation.callback.evaluate = 0;
            work->lookAtYaw = 0;
        } else {
            FrameRig(work).lowerBody.pelvisRotationCallback.evaluate = ApplyRotY_ThenCopyOrRotZYX;
            FrameRig(work).lowerBody.pelvisRotationCallback.parameters = &reinterpret_cast<MotionWorkBindings *>(work)->rotations[0];
            FrameRig(work).chest.upperRotation.callback.evaluate = ApplyChannelRotZYX_WithIKXBias;
            FrameRig(work).chest.upperRotation.callback.parameters = &reinterpret_cast<MotionWorkBindings *>(work)->rotations[12];
            mtwkUpdatePelvisYaw(work);
        }
    }
    if (work->sequenceFlags & MSF_LookAt) {
        mtwkInstallConstraintTargetCallback(work, 2);
        if (!FrameRig(work).useOverride)
            mtwkInstallConstraintTargetCallback(work, 1);
        FrameRig(work).head.midRotation.callback.evaluate = ApplyChannelRotZYX_WithIKBlend;
        FrameRig(work).head.midRotation.callback.parameters = &reinterpret_cast<MotionWorkBindings *>(work)->rotations[15];
        const float blend = work->lookAtBlendTime + 0.1f;
        work->lookAtBlendTime = blend;
        if (blend > 1.0f)
            work->lookAtBlendTime = 1.0f;
    } else {
        mtwkClearConstraintTargetCallbackIfInactive(work, 1);
        const float blend = work->lookAtBlendTime - 0.1f;
        work->lookAtBlendTime = blend;
        if (0.0f > blend)
            work->lookAtBlendTime = 0.0f;
        if ((!(work->regionFlags[2] & MRF_Transition) || work->currentRootMode != 2) && 0.00000011920929f > work->lookAtBlendTime)
            FrameRig(work).head.midRotation.callback.evaluate = 0;
    }
    if ((work->sequenceFlags & MSF_TargetFacing) &&
        (*reinterpret_cast<const std::uint32_t *>(work->regionFlags) & ((MRF_Independent | MRF_BlendToLowerBody) << 16)) == MRF_Independent << 16) {
        FrameRig(work).chest.rotation.callback.evaluate = cbEvaluateChestOverride;
        FrameRig(work).chest.rotation.callback.parameters = &reinterpret_cast<MotionWorkBindings *>(work)->rotations[11];
        const float blend = work->chestBlendScale + work->chestRotationOverrideBlendTime;
        work->chestBlendScale = blend;
        if (blend > 1.0f)
            work->chestBlendScale = 1.0f;
    } else {
        const float blend = work->chestBlendScale - work->chestRotationOverrideBlendTime;
        work->chestBlendScale = blend;
        if (0.0f > blend)
            work->chestBlendScale = 0.0f;
        if ((!(work->regionFlags[1] & MRF_Transition) || work->currentRootMode != 2) && 0.00000011920929f > work->chestBlendScale)
            FrameRig(work).chest.rotation.callback.evaluate = 0;
    }
    mtwkInstallActiveOverrideCallbacks(work);
    return 1;
}

// @verified - d
void mtwkUpdateCollisionCluster(MotionWork *work) {
    Vector3 points[9];
    float spread = 0.0f;
    Vector3 center = {0.0f, 0.0f, 0.0f};
    std::uint8_t count;
    std::uint8_t index;
    if (reinterpret_cast<MotionWorkBindings *>(work)->rig.useOverride)
        count = 9;
    else
        count = 7;
    points[0] = *reinterpret_cast<const Vector3 *>(&reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.pelvisWorld.rows[3]);
    points[1] = *reinterpret_cast<const Vector3 *>(reinterpret_cast<MotionWorkBindings *>(work)->rig.chest.target.axes[2].dimensions);
    mtwkGetBonePosition(work, static_cast<MotionBoneId>(5), &points[2]);
    points[3] = *reinterpret_cast<const Vector3 *>(reinterpret_cast<MotionWorkBindings *>(work)->rig.rightArm.target.axes[2].dimensions);
    points[4] = *reinterpret_cast<const Vector3 *>(reinterpret_cast<MotionWorkBindings *>(work)->rig.leftArm.target.axes[2].dimensions);
    points[5] = *reinterpret_cast<const Vector3 *>(reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.leftFoot.axes[2].dimensions);
    points[6] = *reinterpret_cast<const Vector3 *>(reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.rightFoot.axes[2].dimensions);
    if (reinterpret_cast<MotionWorkBindings *>(work)->rig.useOverride) {
        points[7] = *reinterpret_cast<const Vector3 *>(reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.overridePelvisTarget->axes[2].dimensions);
        points[8] = *reinterpret_cast<const Vector3 *>(reinterpret_cast<MotionWorkBindings *>(work)->rig.head.aimTargetNode->axes[2].dimensions);
    }
    for (index = 0; index < count; ++index) {
        center.x = center.x + points[index].x;
        center.z = center.z + points[index].z;
    }
    center.x = center.x / static_cast<float>(count);
    center.z = center.z / static_cast<float>(count);
    for (index = 0; index < count; ++index) {
        float distance = points[index].x - center.x;
        const float z = points[index].z - center.z;
        distance = distance * distance + z * z;
        if (distance > spread)
            spread = distance;
    }
    work->clusterRadius = shenmue::NativeSqrt(spread);
    work->clusterCenter = center;
}

std::int32_t mtwkApplyInterpolatedTransforms(MotionWork *work) {
    if (work->regionFlags[0] & 1U) {
        work->layerPreviousTicks[0] = g_motionRegionClocks[0]->current.ticksTime - g_motionRegionClocks[0]->playbackSpeed;
        if (0.0f > work->layerPreviousTicks[0])
            work->layerPreviousTicks[0] = 0.0f;
    }
    float begin = work->layerPreviousTicks[0];
    std::int32_t index;
    for (index = 0; index < 5; ++index) {
        if (!(work->regionFlags[index] & MRF_Transition) || !work->currentRootMode || work->currentRootMode == 2) {
#if defined(SHENMUE_TARGET_S2_DC_EU)
            float step = g_motionRegionClocks[index]->playbackSpeed;
            if (g_renderCallbackState > 0)
                step *= 1.2f;
            else if (g_renderCallbackState == 0)
                step = 0.0f;
            MotionRigClock *const clock = g_motionRegionClocks[index];
            if (clock->current.ticksTime + step > clock->current.maxTime)
#else
            MotionRigClock *const clock = g_motionRegionClocks[index];
            if (clock->current.ticksTime + clock->playbackSpeed > clock->current.maxTime)
#endif
                work->regionFlags[index] |= MRF_Unknown02;
            work->regionFlags[index] &= ~MRF_Unknown1000;
        }
        work->layerPreviousTicks[index] = g_motionRegionClocks[index]->current.ticksTime;
    }
    if (work->activeRootYawOffset && (work->regionFlags[0] & MRF_Unknown02) && (*reinterpret_cast<const std::uint32_t *>(work->regionFlags) & 0x0cU))
        work->activeRootYawOffset = 0;
    work->entityYaw = static_cast<std::int32_t>(mtwkApplyTransforms(&FrameRig(work).lowerBody.pelvisWorld));
    work->previousRootPosition.x = work->cachedRootPosition.x;
    work->previousRootPosition.z = work->cachedRootPosition.z;
    if ((work->motionFlags & 9U) == 1U) {
        work->cachedRootPosition.x = FrameRig(work).lowerBody.pelvisWorld.rows[3].x;
        work->cachedRootPosition.z = FrameRig(work).lowerBody.pelvisWorld.rows[3].z;
    }
    FrameRig(work).lowerBody.rootPrepassTransform.rows[3].x = work->cachedRootPosition.x;
    FrameRig(work).lowerBody.rootPrepassTransform.rows[3].z = work->cachedRootPosition.z;
    if (g_motionUseEnvironment && work->retainedMotionParameter && !((work->regionFlags[0] & MRF_Transition) && work->currentRootMode == 1)) {
        float end;
        std::uint16_t motion;
        if ((work->regionFlags[0] & MRF_Transition) && work->currentRootMode != 2) {
            begin = work->transitionTimer - work->baseTimeScale;
            end = work->transitionTimer;
            if (work->currentRootMode != 3)
                motion = work->previousMotionId[0];
            else
                motion = work->currentMotionId[0];
        } else {
            end = g_motionRegionClocks[0]->current.ticksTime;
            motion = work->currentMotionId[0];
        }
        switch (motion) {
        case 0xf006:
        case 0xf035 ... 0xf03a:
            if (begin > end) {
                mtwkResolveAnimId(work, motion, 1, begin, static_cast<float>(static_cast<std::int32_t>(GetMotionFrameCount(motion))) - 1.0f);
                if (!work->pendingFootstepCue)
                    mtwkResolveAnimId(work, motion, 1, 0.0f, end);
            } else {
                mtwkResolveAnimId(work, motion, 1, begin, end);
            }
            break;
        case 0xf03b ... 0xf03d:
            if (begin > end) {
                mtwkResolveAnimId(work, motion, 0, begin, static_cast<float>(static_cast<std::int32_t>(GetMotionFrameCount(motion))) - 1.0f);
                if (!work->pendingFootstepCue)
                    mtwkResolveAnimId(work, motion, 0, 0.0f, end);
            } else {
                mtwkResolveAnimId(work, motion, 0, begin, end);
            }
            break;
        default:
            if (begin > end) {
                mtwkUpdateBoneForTime(work, motion, begin, g_motionRegionClocks[0]->current.maxTime);
                if (!work->pendingFootstepCue)
                    mtwkSelectRandomFootstepCue(work, motion, begin, g_motionRegionClocks[0]->current.maxTime);
                if (!work->pendingFootstepCue) {
                    mtwkUpdateBoneForTime(work, motion, g_motionRegionClocks[0]->current.splitTimeFrames, end);
                    if (!work->pendingFootstepCue)
                        mtwkSelectRandomFootstepCue(work, motion, g_motionRegionClocks[0]->current.splitTimeFrames, end);
                }
            } else {
                mtwkUpdateBoneForTime(work, motion, begin, end);
                if (!work->pendingFootstepCue)
                    mtwkSelectRandomFootstepCue(work, motion, begin, end);
            }
            break;
        }
    }
    if (work->regionFlags[0] & MRF_Unknown01)
        work->environmentFlags &= 0x0fU;
    if (work->environmentFlags & 0x0fU)
        work->environmentFlags = static_cast<std::uint8_t>((work->environmentFlags & 0x0fU) << 4);
    work->environmentFlags &= 0xf0U;
    work->parentBoneSelector = 9;
    for (index = 0; index < 9; ++index)
        work->latchedConstraintTarget[index] = 0;
    if (!(work->regionFlags[0] & MRF_Transition))
        work->requestedRootYawOffset = 0;
    work->gaitSplitFraction = -1.0f;
    work->motionFlags &= ~0x20000U;
    mtwkUpdateCollisionCluster(work);
    return 1;
}

Matrix4x4 mtwkBuildArmRebaseTransform(MotionWork *work) {
    Vector3 axis;
    Vector3 direction;
    Vector3 anchor;
    Matrix4x4 inverse;
    Matrix4x4 matrix;
    mtwkGetBonePosition(work, static_cast<MotionBoneId>(12), &anchor);
    matrix_stack::CopyMatrix(&matrix, mtwkGetBoneTransform(work, 12));
    const Vector3 *segment = work->ikTargetPosition;
    axis.x = segment[1].x - segment[0].x;
    axis.y = segment[1].y - segment[0].y;
    axis.z = segment[1].z - segment[0].z;
    const float length = Vector3::CalcMagnitude(axis);
    direction.x = axis.x / length;
    direction.y = axis.y / length;
    direction.z = axis.z / length;
    matrix.rows[0].x = direction.x;
    matrix.rows[0].y = direction.y;
    matrix.rows[0].z = direction.z;
    matrix.rows[1].x = matrix.rows[2].y * matrix.rows[0].z - matrix.rows[2].z * matrix.rows[0].y;
    matrix.rows[1].y = matrix.rows[2].z * matrix.rows[0].x - matrix.rows[2].x * matrix.rows[0].z;
    matrix.rows[1].z = matrix.rows[2].x * matrix.rows[0].y - matrix.rows[2].y * matrix.rows[0].x;
    axis.x = matrix.rows[1].x;
    axis.y = matrix.rows[1].y;
    axis.z = matrix.rows[1].z;
    float magnitude = Vector3::CalcMagnitude(axis);
    if (magnitude > 0.00000011920929f) {
        matrix.rows[1].x = matrix.rows[1].x / magnitude;
        matrix.rows[1].y = matrix.rows[1].y / magnitude;
        matrix.rows[1].z = matrix.rows[1].z / magnitude;
    }
    matrix.rows[2].x = matrix.rows[0].y * matrix.rows[1].z - matrix.rows[0].z * matrix.rows[1].y;
    matrix.rows[2].y = matrix.rows[0].z * matrix.rows[1].x - matrix.rows[0].x * matrix.rows[1].z;
    matrix.rows[2].z = matrix.rows[0].x * matrix.rows[1].y - matrix.rows[0].y * matrix.rows[1].x;
    axis.x = matrix.rows[2].x;
    axis.y = matrix.rows[2].y;
    axis.z = matrix.rows[2].z;
    magnitude = Vector3::CalcMagnitude(axis);
    if (magnitude > 0.00000011920929f) {
        matrix.rows[2].x = matrix.rows[2].x / magnitude;
        matrix.rows[2].y = matrix.rows[2].y / magnitude;
        matrix.rows[2].z = matrix.rows[2].z / magnitude;
    }
    matrix_stack::Matrix4x4_Push();
    matrix_stack::LoadMatrix(mtwkGetBoneTransform(work, 12));
#if SHENMUE_S2_GCC295
    matrix_stack::InvertMatrix(0);
#else
    matrix_stack::InvertMatrix(nullptr);
#endif
    matrix_stack::GetMatrix(&inverse);
    matrix_stack::LoadMatrix(&matrix);
    Matrix4x4::MultiplyWithPrePassMatrix(&inverse);
    matrix_stack::GetMatrix(&matrix);
    matrix.rows[3].x = anchor.x;
    matrix.rows[3].y = anchor.y;
    matrix.rows[3].z = anchor.z;
    PopCurrentMatrix(1);
    return matrix;
}

namespace {

// @verified - d
void RebaseSolvedMatrix(Matrix4x4 *matrix, const Matrix4x4 *root) {
    matrix_stack::Matrix4x4_Push();
    Matrix4x4::MultiplyWithPrePassMatrix(matrix);
    matrix_stack::GetMatrix(matrix);
    matrix_stack::LoadMatrix(root);
    Matrix4x4::MultiplyWithPrePassMatrix(matrix);
    matrix_stack::GetMatrix(matrix);
    PopCurrentMatrix(1);
}

} // namespace

// @verified - d
void mtwkRebaseSolvedMatrices(MotionWork *work) {
    matrix_stack::PushUnitMatrix();
    Vector3 origin;
    origin.x = work->transformStart->rows[3].x;
    origin.y = work->transformStart->rows[3].y;
    origin.z = work->transformStart->rows[3].z;
    Matrix4x4::preTranslate(origin.x, origin.y, origin.z);
    matrix_stack::InvertMatrix(0);
    RebaseSolvedMatrix(&reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.pelvisWorld, work->transformStart);
    RebaseSolvedMatrix(&reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.hipsWorld, work->transformStart);
    RebaseSolvedMatrix(&reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.leftThighWorld, work->transformStart);
    RebaseSolvedMatrix(&reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.leftShinWorld, work->transformStart);
    RebaseSolvedMatrix(&reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.leftAnkleWorld, work->transformStart);
    RebaseSolvedMatrix(&reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.rightThighWorld, work->transformStart);
    RebaseSolvedMatrix(&reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.rightShinWorld, work->transformStart);
    RebaseSolvedMatrix(&reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.rightAnkleWorld, work->transformStart);
    RebaseSolvedMatrix(&reinterpret_cast<MotionWorkBindings *>(work)->rig.chest.upperChestWorld, work->transformStart);
    RebaseSolvedMatrix(&reinterpret_cast<MotionWorkBindings *>(work)->rig.head.neckWorld, work->transformStart);
    RebaseSolvedMatrix(&reinterpret_cast<MotionWorkBindings *>(work)->rig.head.headWorld, work->transformStart);
    RebaseSolvedMatrix(&reinterpret_cast<MotionWorkBindings *>(work)->rig.rightArm.shoulderWorld, work->transformStart);
    RebaseSolvedMatrix(&reinterpret_cast<MotionWorkBindings *>(work)->rig.rightArm.upperArmWorld, work->transformStart);
    RebaseSolvedMatrix(&reinterpret_cast<MotionWorkBindings *>(work)->rig.rightArm.forearmWorld, work->transformStart);
    RebaseSolvedMatrix(&reinterpret_cast<MotionWorkBindings *>(work)->rig.rightArm.handWorld, work->transformStart);
    RebaseSolvedMatrix(&reinterpret_cast<MotionWorkBindings *>(work)->rig.leftArm.shoulderWorld, work->transformStart);
    RebaseSolvedMatrix(&reinterpret_cast<MotionWorkBindings *>(work)->rig.leftArm.upperArmWorld, work->transformStart);
    RebaseSolvedMatrix(&reinterpret_cast<MotionWorkBindings *>(work)->rig.leftArm.forearmWorld, work->transformStart);
    RebaseSolvedMatrix(&reinterpret_cast<MotionWorkBindings *>(work)->rig.leftArm.handWorld, work->transformStart);
    if (!reinterpret_cast<MotionWorkBindings *>(work)->rig.useOverride) {
        RebaseSolvedMatrix(&reinterpret_cast<MotionWorkBindings *>(work)->rig.chest.chestWorld, work->transformStart);
        RebaseSolvedMatrix(&reinterpret_cast<MotionWorkBindings *>(work)->rig.rightArm.wristWorld, work->transformStart);
        RebaseSolvedMatrix(&reinterpret_cast<MotionWorkBindings *>(work)->rig.leftArm.wristWorld, work->transformStart);
        RebaseSolvedMatrix(&reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.leftFootWorld, work->transformStart);
        RebaseSolvedMatrix(&reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.rightFootWorld, work->transformStart);
    } else {
        RebaseSolvedMatrix(reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.leftHipWorld, work->transformStart);
        RebaseSolvedMatrix(reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.rightHipWorld, work->transformStart);
        RebaseSolvedMatrix(reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.rightToe1World, work->transformStart);
        RebaseSolvedMatrix(reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.rightToe2World, work->transformStart);
        RebaseSolvedMatrix(reinterpret_cast<MotionWorkBindings *>(work)->rig.lowerBody.rightToe3World, work->transformStart);
        RebaseSolvedMatrix(reinterpret_cast<MotionWorkBindings *>(work)->rig.head.aimSourceWorld, work->transformStart);
        RebaseSolvedMatrix(reinterpret_cast<MotionWorkBindings *>(work)->rig.head.nodeAWorld, work->transformStart);
        RebaseSolvedMatrix(reinterpret_cast<MotionWorkBindings *>(work)->rig.head.nodeBWorld, work->transformStart);
        RebaseSolvedMatrix(reinterpret_cast<MotionWorkBindings *>(work)->rig.head.nodeCWorld, work->transformStart);
    }
    PopCurrentMatrix(1);
}

std::int32_t mtwkEvaluateMotionFrame(MotionWork *work) {
    if (!work)
        return 0;
    std::uint32_t interpolationMode = MI_Hermite;
    matrix_stack::PushUnitMatrix();
    mtwkApplyRootPos(work);
    mtwkGetRegionClocks(work, reinterpret_cast<MotionRegionClock **>(&g_motionRegionClocks[0]),
        reinterpret_cast<MotionRegionClock **>(&g_motionRegionClocks[1]), reinterpret_cast<MotionRegionClock **>(&g_motionRegionClocks[2]),
        reinterpret_cast<MotionRegionClock **>(&g_motionRegionClocks[3]), reinterpret_cast<MotionRegionClock **>(&g_motionRegionClocks[4]));
    mtwkApplyRootTranslation(work);
    mtwkProcessLayers(work);
    mtwkAdvanceAnimFrameAndLayers(work);
    mtwkApplySequenceCommands(work);
    mtwkUpdateOverrideCallbacks(work);
    mtwkAssignCallbacks(work);
    if (work->sequenceFlags & 0x1000000U)
        interpolationMode = MI_Hermite | MI_Linear;
    Vector3 bonePosition;
    Vector3 solved;
    if ((work->motionFlags & 9U) != 1U) {
        interpolationMode |= MI_Hermite;
        TranslatePelvisFromChannels(FrameRig(work).lowerBody, MI_Hermite);
        if (work->motionFlags & 8U) {
            Matrix4x4 matrix;
            BuildChannelTransformAtTime(FrameRig(work).lowerBody, &matrix, g_motionRegionClocks[0]->current.ticksTime, MI_HermiteAuto);
            FrameRig(work).lowerBody.pelvisTransform.rows[3].y = -matrix.rows[3].y;
        } else {
            FrameRig(work).lowerBody.pelvisTransform.rows[3].y = 0.0f;
        }
    }
    if ((work->parentBoneSelector & 0x1fU) < 9U && !(work->motionFlags & 8U))
        mtwkGetControllerTargetPosition(work, work->parentBoneSelector & 0x1fU, bonePosition);
    g_ikEnabled = 1;
    IK_BuildAndSolve(FrameRig(work), interpolationMode);
    g_ikEnabled = 0;
    if ((work->parentBoneSelector & 0x1fU) < 9U && !(work->motionFlags & 8U)) {
        mtwkGetControllerTargetPosition(work, work->parentBoneSelector & 0x1fU, solved);
        bonePosition.x -= solved.x;
        bonePosition.y -= solved.y;
        bonePosition.z -= solved.z;
        matrix_stack::Matrix4x4_Push();
        matrix_stack::InvertMatrix(0);
        Matrix4x4::Transform(bonePosition, bonePosition);
        if (work->parentBoneSelector & 0x80U)
            bonePosition.y = 0.0f;
        if (work->parentBoneSelector & 0x40U)
            bonePosition.x = 0.0f;
        if (work->parentBoneSelector & 0x20U)
            bonePosition.z = 0.0f;
        PopCurrentMatrix(1);
        Matrix4x4::Transform(bonePosition, bonePosition);
        if ((work->motionFlags & 1U) == 0) {
            bonePosition.x = 0.0f;
            bonePosition.z = 0.0f;
        }
        mtwkAdvanceInterpolated(work, bonePosition.x, bonePosition.y, bonePosition.z);
        mtwkCopyInterpolated(work, bonePosition.x, bonePosition.y, bonePosition.z);
        FrameRig(work).lowerBody.pelvisTransform.rows[3].y = bonePosition.y;
    }
    mtwkApplyInterpolatedTransforms(work);
    PopCurrentMatrix(1);
    if (work->ikTargetPosition) {
        mtwkGetBonePosition(work, 12, &bonePosition);
        Matrix4x4 matrix = mtwkBuildArmRebaseTransform(work);
        work->transformStart = &matrix;
    }
    if (work->transformStart)
        mtwkRebaseSolvedMatrices(work);
    if (work->ikTargetPosition) {
        const Vector3 *target = work->ikTargetPosition;
        bonePosition.x = target->x - bonePosition.x;
        bonePosition.y = target->y - bonePosition.y;
        bonePosition.z = target->z - bonePosition.z;
        mtwkAdvanceInterpolated(work, bonePosition.x, bonePosition.y, bonePosition.z);
        work->ikTargetPosition = 0;
        work->transformStart = 0;
    }
    if (!(work->sequenceFlags & MSF_SearchHand)) {
        if (!camCtrlIsInsideDepthScaledRect(work->cachedRootPosition, work->depthScale))
            return 0;
    }
    return 1;
}

std::int32_t GetMotionBankRange(std::int32_t index, void **data, std::uint16_t *firstAnimation, std::uint16_t *endAnimation) {
    const MotionRegistryEntry *bank = g_motionData;
    for (std::int32_t i = 0; bank; bank = bank->next, ++i) {
        if (i == index) {
            *data = bank->data;
            *firstAnimation = bank->firstAnimation;
            *endAnimation = bank->endAnimation;
            return 1;
        }
    }
    return 0;
}

std::int32_t MOTN_IsEndlessAnimationId(std::uint16_t animation) {
    return MOTN_IsEndlessMotion(animation);
}

// @verified - d
std::uint32_t mtwkGetRigBoneId(const MotionWork *work) {
    if (!work)
        return UINT32_MAX;
    return work->rigBoneId;
}

// @verified - d
std::uint16_t mtwkGetAnimationId(const MotionWork *work, MotionRegion region) {
    const std::uint32_t index = static_cast<std::uint32_t>(region);
    return work && index <= 5 ? work->currentMotionId[index] : 0;
}

std::uint16_t mtwkGetPreviousAnimationId(const MotionWork *work, MotionRegion region) {
    const std::uint32_t index = static_cast<std::uint32_t>(region);
    return work && index <= 5 ? work->previousMotionId[index] : 0;
}

// @verified - d
std::uint16_t mtwkGetQueuedAnimationId(const MotionWork *work, MotionRegion region) {
    return work && static_cast<std::uint32_t>(region) <= 5U ? work->queuedMotionId[region] : 0;
}

// @verified - d
bool mtwkIsMotionNonLooping(const MotionWork *work, std::uint32_t region) {
    if (!work || region > 5U)
        return false;
    if (MOTN_GetLoopFrame(work->currentMotionId[region]) == 0xffffU)
        return true;
    return false;
}

} // namespace s2
} // namespace shenmue

#endif
