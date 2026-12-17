#ifndef MML2_NINO_EVENT_37_H
#define MML2_NINO_EVENT_37_H

#include "entity_spawn.h"
#include "event_timeline.h"
#include "scene_script.h"
#include "event_scene.h"

extern EntitySpawn g_ninoEvent37Spawns[13];
#define g_ninoEvent37StageEntities (g_ninoEvent37Spawns)
#define g_ninoEvent37Drache (g_ninoEvent37Spawns[1])
#define g_ninoEvent37Birdbot1 (g_ninoEvent37Spawns[2])
#define g_ninoEvent37Birdbot2 (g_ninoEvent37Spawns[3])
#define g_ninoEvent37Birdbot3 (g_ninoEvent37Spawns[4])
#define g_ninoEvent37Birdbot4 (g_ninoEvent37Spawns[5])
#define g_ninoEvent37Birdbot5 (g_ninoEvent37Spawns[6])
#define g_ninoEvent37StageModels (g_ninoEvent37Spawns[11])

extern SceneWord g_ninoEvent37CameraScript[76];
extern EventStep g_ninoEvent37Timeline[5];

void NinoEvent37_PlayVoiceAndChangeArea(EventScene *scene);
void NinoEvent37_FireBusterAndChangeArea(EventScene *scene);

#endif
