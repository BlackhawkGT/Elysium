#ifndef MML2_KIMOTOMA_F_SPAWNS_H
#define MML2_KIMOTOMA_F_SPAWNS_H

#include "entity_spawn.h"

typedef struct KimotomaFArea1Spawns {
    EntitySpawn townspeople[2];
    EntitySpawn founderStatue;
    EntitySpawn story12Npc[2];
} KimotomaFArea1Spawns;

extern KimotomaFArea1Spawns g_kimotomaFArea1Spawns;

#endif
