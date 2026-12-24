#pragma once
#include <math.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
bool PushUnitMatrix(void);

#if (defined(__linux__) || defined(_WIN32)) && !defined(SHENMUE_TARGET_WHATS_DC)
#include <stdint.h>

struct Matrix4x4;
struct Vector3;
struct Vector3i;

void CalculateAttachmentRelativeTransform(const struct Matrix4x4 *source, struct Vector3 *position, struct Vector3i *rotation);
void ClearScenarioFlags(void);
void ResetNotebookJingle(void);
void ResetSceneClock(void);
void Arcade_InitDefaultRankings(void);
void ResetClock(void);
int32_t CAME_GetAuthorGameState(void);
void SetNewAuthorGameState(int32_t state);
int32_t GetScenarioFlagOrStat(int32_t mode, int16_t index);
void SetScenarioFlagOrStat(int32_t mode, int16_t index, int32_t value);
void GetFightPosition(uint32_t id, struct Vector3 *position);
void SetFightPosition(uint32_t id, const struct Vector3 *position);
int kmGarbageCollectTexture(void);
#endif
