#ifndef MML2_FLUTTER_ROOM_MODELS_H
#define MML2_FLUTTER_ROOM_MODELS_H

#include "entity_spawn.h"
#include "stage_data.h"

enum { FLUTTER_ROOM_COMIC_BOOK = 4, FLUTTER_ROOM_GAME_CARTRIDGE = 5, FLUTTER_ROOM_PAINTING = 6, FLUTTER_ROOM_VASE = 7 };

void SpawnFlutterRoomModel(EntitySpawn *placement);
void UpdateFlutterB_MegaMansRoom(void);
void UpdateFlutterB_BarrellsRoom(void);

#endif
