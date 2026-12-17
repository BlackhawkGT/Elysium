#ifndef MML2_DOOR_SCENE_CUES_H
#define MML2_DOOR_SCENE_CUES_H

#include "event_scene.h"

void OpenBothDoors(EventScene *scene);
void CloseBothDoors(EventScene *scene);
void StopBothDoorsAndWalkPlayer(EventScene *scene);
void ReleaseSwingingDoor(EventScene *scene);

#endif
