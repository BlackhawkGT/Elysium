#ifndef MML2_OPENING_EVENT_CUES_H
#define MML2_OPENING_EVENT_CUES_H

#include "entity_spawn.h"
#include "event_scene.h"
#include "scene_data.h"

extern OpeningCrowdPlacement g_stage02EventPart2Cue0Crowd[9];
extern ScheduledSpawn g_stage02EventPart2Cue13Schedule[12];

void Stage02_DrawBlinkingQuad(EventScene *scene);

extern OpeningCrowdPlacement g_stage02EventPart2Cue2Crowd[13];
extern ScheduledSpawn g_stage02EventPart2Cue2Schedule[8];
extern ScheduledSpawn g_stage02EventPart2Cue3Schedule[4];
extern ScheduledSpawn g_stage02EventPart2Cue4Schedule[7];
extern ScheduledSpawn g_stage02EventPart2Cue5Schedule[10];
extern ScheduledSpawn g_stage02EventStartSchedule[6];
extern EntitySpawn g_stage02BonneSpawns[4];

void Stage02_ClearFixedScreenRect(EventScene *scene);

extern ScheduledSpawn g_stage02EventFadeOutSchedule[9];

#endif
