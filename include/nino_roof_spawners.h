#ifndef MML2_NINO_ROOF_SPAWNERS_H
#define MML2_NINO_ROOF_SPAWNERS_H

#include "entity.h"
#include "gameplay_state.h"
#include "race_state.h"
#include "stage_data.h"

typedef union NinoRoofSpawnSpots {
    SpawnSpot spots[8];
    struct {
        SpawnSpot drache[4];
        SpawnSpot rotating[4];
    } tables;
} NinoRoofSpawnSpots;

#define NINO_ROOF_SPAWN_SPOTS ((NinoRoofSpawnSpots *)(void *)g_ninoRoofGlydeDracheSpots)

typedef struct GlydeDracheRotatingSpawnerData {
    int16_t timer;
    uint8_t spotIndex;
    uint8_t _03;
    uint8_t modelIndex;
} GlydeDracheRotatingSpawnerData;

#define GLYDE_DRACHE_ROTATING_SPAWNER_DATA(e) ((GlydeDracheRotatingSpawnerData *)&(e)->data)

uint32_t TriggerListedModel(const void *unused, uint8_t *modelList, int index);
void RespawnGlydeDracheAtRotatingSpots(SmallEntity *spawner);

#endif
