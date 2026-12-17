#ifndef MML2_STAGE_SPAWNER_DATA_H
#define MML2_STAGE_SPAWNER_DATA_H

#include "entity_spawn.h"
#include "scalar_types.h"

typedef struct FrongelPairSpawn {
    int16_t x;
    int16_t y;
    int16_t z;
    int16_t heading;
    int16_t offsetX;
    int16_t offsetZ;
    signed char setting;
    uint8_t spawnFlags;
    uint8_t firstFlag;
    uint8_t secondFlag;
} FrongelPairSpawn;

typedef struct CountedSpawn {
    EntitySpawn spawn;
    int32_t stageFlag;
} CountedSpawn;

/* Copied without assuming word alignment. */
typedef struct SceneVariantPair {
    uint8_t values[8];
} SceneVariantPair;

/* A point of a ship dock route. The actor walks to g_ninoShipDockTargetSpot[spot]. */
typedef struct ShipDockRoutePoint {
    uint8_t spot;
    uint8_t spawnBits; /* ORed into the actor's spawnSetting */
    uint8_t action;    /* 0 = walk on to the next point; NinoShipDockSpawner_Variant0 acts on other values */
    uint8_t heading;   /* the heading >> 4 */
} ShipDockRoutePoint;

#endif
