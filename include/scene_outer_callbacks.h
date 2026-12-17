#ifndef MML2_SCENE_OUTER_CALLBACKS_H
#define MML2_SCENE_OUTER_CALLBACKS_H

#include "event_scene.h"

extern void (*g_motherZoneEvent6CSteps[3])(EventScene *);
extern void (*g_flutterEvent0DSteps[3])(EventScene *);
void MotherZoneEvent6C_BuildUpQuake(EventScene *scene);
void MotherZoneEvent6C_PlacePlayerAndSpawnSera(EventScene *scene);
void MotherZoneEvent6C_FlashAndQuake(EventScene *scene);

#endif
