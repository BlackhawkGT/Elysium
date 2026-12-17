#ifndef MML2_CALINCA_RUINS_SCENE_TABLES_H
#define MML2_CALINCA_RUINS_SCENE_TABLES_H

#include "scene_script.h"
#include "event_timeline.h"
#include "entity_spawn.h"

typedef struct CalincaRuinsEvent49Entities {
    EntitySpawn firstHangekal;
    EntitySpawn secondHangekal;
    EntitySpawn thirdHangekal;
} CalincaRuinsEvent49Entities;

extern CalincaRuinsEvent49Entities g_calincaRuinsEvent49Entities;
extern SceneWord g_calincaRuinsEvent49CameraScript[29];
extern EventStep g_calincaRuinsEvent49Timeline[5];
extern EntitySpawn g_calincaRuinsEvent4ARimblemenji;
extern EntitySpawn g_calincaRuinsEvent4AStageEntities[1];
extern SceneWord g_calincaRuinsEvent4BCameraScript[22];
extern EventStep g_calincaRuinsEvent4BTimeline[2];

#endif
