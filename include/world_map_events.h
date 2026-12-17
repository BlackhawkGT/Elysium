#ifndef MML2_WORLD_MAP_EVENTS_H
#define MML2_WORLD_MAP_EVENTS_H
#include "event_scene.h"
void MoveCursorWithAnalogStick(EventScene *scene);
void Stage01_SyncLinkedEntityXZ(EventScene *scene);
void Stage01_KeepTargetInView(EventScene *scene);
void Stage01_PushCursorOffLinkedIcon(EventScene *scene);
int Stage01_FindCursorTarget(EventScene *scene);
void Stage01_UpdateMessageBox(EventScene *scene);
void Stage01_DrawMarkers(EventScene *scene);
void Stage01_DrawBackgroundTiles(EventScene *scene);
#endif
