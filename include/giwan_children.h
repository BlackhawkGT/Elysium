#ifndef MML2_GIWAN_CHILDREN_H
#define MML2_GIWAN_CHILDREN_H

#include "entity.h"
#include "player_struct.h"

typedef struct GiwanChildUnitsData {
    uint8_t unused[28];
    uint8_t unitIds[4];
} GiwanChildUnitsData;

#define GIWAN_CHILD_UNITS_DATA(e) ((GiwanChildUnitsData *)&(e)->data)

extern int16_t g_giwanUnitPositions[16];
extern uint8_t g_giwanSmokeParts[4];

void Giwan_SpawnSmoke(const PartPosition *position);

#endif
