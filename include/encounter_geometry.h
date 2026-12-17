#ifndef MML2_ENCOUNTER_GEOMETRY_H
#define MML2_ENCOUNTER_GEOMETRY_H

#include "animation_playback.h"
#include "encounters.h"
#include "formation_state.h"
#include "game_macros.h"
#include "map_trigger_search.h"
#include "scene_data.h"
#include "spawners.h"

/* x, y and z count from the formation's center. */
typedef struct FormationSpot {
    int16_t x, y, z;
    uint16_t heading;
} FormationSpot;

typedef struct Formation {
    FormationSpot *spots;
    uint8_t pauseRow;
    uint8_t unusedSetting;
    uint16_t _06;
} Formation;

Formation *PickFormation(int index, int angle);

#endif
