#ifndef MML2_STAGE_52_H
#define MML2_STAGE_52_H

#include "main_disc.h"
#include "stage_palette_fades.h"
#include "stage_tables.h"
#include "state_tables.h"
#include "trigger_spawner.h"

#define EVENT_SCENE_STAGE52 0x3f

extern ActorFunc *g_stage52ActorTypes[];
extern ModelFunc *g_stage52ModelTypes[];
extern Handler g_stage52ObjectTypes[];
extern UnitFunc g_stage52UnitTypes[];
extern Handler g_stage52SmallTypes[];
extern SpawnTrigger *g_stage52SpawnTriggers[];
extern GroupSpawn *g_stage52SpawnGroups[];
extern AreaDoor *g_stage52AreaDoors[5];
extern StagePaletteFade g_stage52PaletteFades[];

#endif
