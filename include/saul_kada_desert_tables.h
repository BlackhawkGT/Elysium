#ifndef MML2_SAUL_KADA_DESERT_TABLES_H
#define MML2_SAUL_KADA_DESERT_TABLES_H

#include "auto_nav.h"
#include "entity_spawn.h"

extern uint32_t g_saulKadaDesertAutoNavAreas[25];
extern uint32_t g_saulKadaDesertStory13AutoNavAreas[25];
extern AutoNavMarker g_saulKadaDesertAutoNavExits[50];
extern AutoNavMarker g_saulKadaDesertStory13AutoNavExits[50];
extern EntitySpawn g_saulKadaDesertArea1Story12MessageTriggers[7];

void UpdateSaulKadaDesertArea1_Story12(StageEventState *state);

#endif
