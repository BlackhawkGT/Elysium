#ifndef MML2_KLAYMOOR_SCENE_STATES_H
#define MML2_KLAYMOOR_SCENE_STATES_H
#include "entity.h"
#include "struct_copies.h"
#include "player.h"
#include "klaymoor.h"
extern void (*g_klaymoorNinoRuinsVariant4States[])(Actor *self, KlaymoorVariant4Data *data);
void Klaymoor_SpawnSmokeNearPart(Actor *self, KlaymoorVariant4Data *data);
#endif
