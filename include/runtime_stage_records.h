#ifndef MML2_RUNTIME_STAGE_RECORDS_H
#define MML2_RUNTIME_STAGE_RECORDS_H

#include "entity_spawn.h"
#include "scalar_types.h"

struct MapPiece;
struct MapPieceDef;

typedef void (*MapPieceDamageCallback)(struct MapPiece *, struct MapPieceDef *, uint32_t *);

typedef struct NinoRuinsAArea5Spawns {
    EntitySpawn klaymoor[2];
    EntitySpawn doorKey;
} NinoRuinsAArea5Spawns;

#endif
