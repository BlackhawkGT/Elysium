#ifndef MML2_SCENE_RESOURCE_ALLOCATORS_H
#define MML2_SCENE_RESOURCE_ALLOCATORS_H

#include "cell_area.h"
#include "entity.h"
#include "scalar_types.h"

typedef struct SaulKadaWojigaironSpot {
    int16_t x;
    int16_t y;
    int16_t z;
    uint16_t heading;
} SaulKadaWojigaironSpot;

typedef struct SaulKadaSpawnStepWork {
    uint8_t alternateGroups;
    uint8_t areaIndex;
    uint8_t spare[6];
} SaulKadaSpawnStepWork;

extern CellArea g_saulKadaRuinsAWojigaironAreas[2];
extern SaulKadaWojigaironSpot g_saulKadaRuinsAWojigaironSpots[2];

void SpawnSaulKadaWojigaironAt(short *spot);
void SaulKadaRuinsA_RunSpawnStep_SpawnWojigaironOnEntry(SmallEntity *self);
void SpawnExplosionAtShortPosition(short *position);

#endif
