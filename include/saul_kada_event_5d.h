#ifndef MML2_SAUL_KADA_EVENT_5D_H
#define MML2_SAUL_KADA_EVENT_5D_H

#include "entity_spawn.h"
#include "scene_script.h"
#include "event_timeline.h"
#include "event_scene.h"

extern SceneWord g_saulKadaEvent5DCameraScript[137];
extern EventStep g_saulKadaEvent5DTimeline[10];
extern EntitySpawn g_saulKadaEvent5DBlitzkrieg[7];
#define g_saulKadaEvent5DMudPatch (g_saulKadaEvent5DBlitzkrieg[6])

void SaulKadaEvent5D_PlacePlayer(EventScene *scene);

#endif
