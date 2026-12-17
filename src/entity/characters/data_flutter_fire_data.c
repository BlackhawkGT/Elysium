#include "scene_entity_functions.h"
#include "state_tables.h"

void Data_FlutterFire_RunToPathPoint(Actor *self);
void Data_FlutterFire_JumpToPathPoint(Actor *self);
void Data_FlutterFire_ClimbToPathPoint(Actor *self);

/* 0x800EF428 */
ActorFunc g_dataPathMoves[] = {
    Data_FlutterFire_RunToPathPoint,
    Data_FlutterFire_JumpToPathPoint,
    Data_FlutterFire_ClimbToPathPoint,
};
