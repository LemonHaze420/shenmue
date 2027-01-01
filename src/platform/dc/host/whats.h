#pragma once

#include "shenmue_dc.h"
#include "s1/task/cycle_man_dc.h"
#include "s1/task/mobj_dc.h"
#include "s1/task/char_dc.h"
#include "s1/task/came_dc.h"
#include "s1/task/ctrl_dc.h"
#include "s1/task/sond_dc.h"
#include "s1/task/vf_collision_dc.h"
#include "s1/task/vf_contact_data_dc.h"
#include "s1/task/vf_vm_dc.h"
#include "s1/task/wave_dc.h"
#include "s1/task/cycle_program_dc.h"
#include "s1/task/fork_dc.h"
#include "s1/spline_dc.h"
#include "s1/file_loader_dc.h"
#include "s1/motion_dc.h"
#include "s1/motion_manager_dc.h"
#include "s1/motion_keyframes_dc.h"
#include "s1/collision_dc.h"
#include "s1/player_control_dc.h"
#include "s1/dynamic_map_dc.h"
#include "s1/render_callbacks_dc.h"
#include "platform/dc/matrix_dc.h"
#include "platform/dc/sdk_dc.h"
#include "platform/dc/runtime_arithmetic_dc.h"
#include "s1/subtitles_dc.h"
#include "s1/player_stats_dc.h"
#include "s1/input_dc.h"
#include "s1/task/scen/scen_dc.h"
#include "s1/task/padc_dc.h"
#include "s1/task/scnt_dc.h"
#include "s1/task/dswk_dc.h"
#include "s1/model_types_dc.h"

uint32_t BeginChairVisit(MobjCycle *cycle, const uint32_t *command);
uint32_t TickChairVisit(MobjCycle *cycle, const Vector3 *player, int32_t time, int32_t active, int32_t flags);
uint32_t BeginMnrBRectangle(MobjCycle *cycle, int32_t angle);
uint32_t GetMnrBQueuePosition(Vector3 *first, Vector3 *second, MnrBReservation *reservation, float radius);
uint32_t TickMnrBQueue(MobjCycle *cycle, int32_t active, int32_t time);
uint32_t InitializeMnrBRectangle(MobjCycle *cycle, const uint32_t *target, float snapDistance);
void WaveBuildRectangularPolygons(uint16_t *output, Mt5Object *source, int32_t columns, int32_t rows);
int32_t WaveDivide(int32_t numerator, int32_t denominator);
float WaveEvaluate(int32_t phase);
int32_t WaveRemainder(int32_t numerator, int32_t denominator);
Task *Wave_EnqueueTask(TaskCallback callback, int16_t queue, uint16_t order);
float Wave_NormalizeVector(Vector3 *vector);
void shenmue_vf_signed_divmod(int32_t numerator, int32_t denominator, uint32_t *quotient, uint32_t *remainder);
