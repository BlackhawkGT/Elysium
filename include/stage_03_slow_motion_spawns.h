#ifndef MML2_STAGE_03_SLOW_MOTION_SPAWNS_H
#define MML2_STAGE_03_SLOW_MOTION_SPAWNS_H
#include "entity_spawn.h"
#include "event_scene.h"
typedef struct Stage03SlowMotionEntities {
    EntitySpawn bluecher;
    EntitySpawn barrell;
    EntitySpawn sailorRight;
    EntitySpawn sailorLeft;
    EntitySpawn yuna;
    EntitySpawn yunaArm;
    EntitySpawn microphone1;
    EntitySpawn microphone2;
    EntitySpawn microphone3;
} Stage03SlowMotionEntities;
extern Stage03SlowMotionEntities g_stage03SlowMotionEntities;
extern EventEffectStep g_stage03EventSlowMotionSchedule[15];
#endif
