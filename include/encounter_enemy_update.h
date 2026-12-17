#ifndef MML2_ENCOUNTER_ENEMY_UPDATE_H
#define MML2_ENCOUNTER_ENEMY_UPDATE_H

#include "encounter_projection.h"
#include "scene_functions.h"
#include "sky_effects.h"
#include "spawn_tracking.h"

typedef union UnitSpawnPosition {
    Unit unit;
    struct {
        EntityHeader header;
        SVECTOR position;
    } spawn;
} UnitSpawnPosition;

typedef union SmallEntitySpawnPosition {
    SmallEntity entity;
    struct {
        EntityHeader header;
        SVECTOR position;
    } spawn;
} SmallEntitySpawnPosition;

#endif
