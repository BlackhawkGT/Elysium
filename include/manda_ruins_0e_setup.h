#ifndef MML2_MANDA_RUINS_0E_SETUP_H
#define MML2_MANDA_RUINS_0E_SETUP_H

#include "scene_script.h"
#include "event_timeline.h"
#include "entity_spawn.h"
#include "event_scene.h"

typedef struct MandaRuinsEvent0ESpawns {
    EntitySpawn galgalfummi;
    EntitySpawn model;
} MandaRuinsEvent0ESpawns;

extern SceneWord g_mandaRuinsEvent0ECameraScript[19];
extern EventStep g_mandaRuinsEvent0ETimeline[3];
extern MandaRuinsEvent0ESpawns g_mandaRuinsEvent0ESpawns;

void FinishMandaRuinsEvent0ELoad(EventScene *scene);

#endif
