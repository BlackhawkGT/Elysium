#include "bola_calls.h"
#include "state_tables.h"
#include "game_functions.h"
#include "gun_turret_points.h"
#include "scalar_types.h"

void GunTurret_Init(Actor *self);
void GunTurret_RunVariant(Actor *self);

/* 0x80104BE4 in DAT/ST15T.BIN */
ActorFunc g_gunTurretStates[] = {
    GunTurret_Init,
    GunTurret_RunVariant,
};

void GunTurret_RiseTurnAndFire(Actor *self);
void GunTurret_SlideTurnAndFire(Actor *self);
void GunTurret_LowerIntoPlace(Actor *self);

/* 0x80104BEC in DAT/ST15T.BIN */
ActorFunc g_gunTurretVariants[] = {
    GunTurret_RiseTurnAndFire,
    GunTurret_SlideTurnAndFire,
    GunTurret_LowerIntoPlace,
    DoNothing,
};

/* 0x80104BA0 in DAT/ST15T.BIN */
CollisionShape g_gunTurretCollisionShape = {
    -16, 16, -64, 0, -16, 16,
};

/* 0x80104BAC in DAT/ST15T.BIN */
GunTurretPoints g_gunTurretPoints = {
    { 0, 0, -220, 0 },
    { { 48, 0, -220, 0 }, { -48, 0, -220, 0 }, { 0, 48, -220, 0 }, { 0, -48, -220, 0 } },
    { 0, 0, -600, 0 },
    { 0, 0, -1200, 0 }
};

/* 0x80104BFC in DAT/ST15T.BIN */
int16_t g_gunTurretRiseEffectSpots[4][4] = {
    { -256, 24, -256, 512 },
    { -256, 24, 256, 1536 },
    { 256, 24, 256, 2560 },
    { 256, 24, -256, 3584 },
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_machines_gun_turret_data[] = {
    {"DAT/ST15T.BIN", (void *)&g_gunTurretCollisionShape, sizeof(g_gunTurretCollisionShape)},
    {"DAT/ST15T.BIN", (void *)&g_gunTurretPoints, sizeof(g_gunTurretPoints)},
    {"DAT/ST15T.BIN", (void *)&g_gunTurretRiseEffectSpots, sizeof(g_gunTurretRiseEffectSpots)},
    {"DAT/ST15T.BIN", (void *)&g_gunTurretStates, sizeof(g_gunTurretStates)},
    {"DAT/ST15T.BIN", (void *)&g_gunTurretVariants, sizeof(g_gunTurretVariants)},
    {"DAT/ST16T.BIN", (void *)&g_gunTurretCollisionShape, sizeof(g_gunTurretCollisionShape)},
    {"DAT/ST16T.BIN", (void *)&g_gunTurretPoints, sizeof(g_gunTurretPoints)},
    {"DAT/ST16T.BIN", (void *)&g_gunTurretRiseEffectSpots, sizeof(g_gunTurretRiseEffectSpots)},
    {"DAT/ST16T.BIN", (void *)&g_gunTurretStates, sizeof(g_gunTurretStates)},
    {"DAT/ST16T.BIN", (void *)&g_gunTurretVariants, sizeof(g_gunTurretVariants)},
    {"DAT/ST1703T.BIN", (void *)&g_gunTurretCollisionShape, sizeof(g_gunTurretCollisionShape)},
    {"DAT/ST1703T.BIN", (void *)&g_gunTurretPoints, sizeof(g_gunTurretPoints)},
    {"DAT/ST1703T.BIN", (void *)&g_gunTurretRiseEffectSpots, sizeof(g_gunTurretRiseEffectSpots)},
    {"DAT/ST1703T.BIN", (void *)&g_gunTurretStates, sizeof(g_gunTurretStates)},
    {"DAT/ST1703T.BIN", (void *)&g_gunTurretVariants, sizeof(g_gunTurretVariants)},
    {"DAT/ST1704T.BIN", (void *)&g_gunTurretCollisionShape, sizeof(g_gunTurretCollisionShape)},
    {"DAT/ST1704T.BIN", (void *)&g_gunTurretPoints, sizeof(g_gunTurretPoints)},
    {"DAT/ST1704T.BIN", (void *)&g_gunTurretRiseEffectSpots, sizeof(g_gunTurretRiseEffectSpots)},
    {"DAT/ST1704T.BIN", (void *)&g_gunTurretStates, sizeof(g_gunTurretStates)},
    {"DAT/ST1704T.BIN", (void *)&g_gunTurretVariants, sizeof(g_gunTurretVariants)},
    {"DAT/ST1706T.BIN", (void *)&g_gunTurretCollisionShape, sizeof(g_gunTurretCollisionShape)},
    {"DAT/ST1706T.BIN", (void *)&g_gunTurretPoints, sizeof(g_gunTurretPoints)},
    {"DAT/ST1706T.BIN", (void *)&g_gunTurretRiseEffectSpots, sizeof(g_gunTurretRiseEffectSpots)},
    {"DAT/ST1706T.BIN", (void *)&g_gunTurretStates, sizeof(g_gunTurretStates)},
    {"DAT/ST1706T.BIN", (void *)&g_gunTurretVariants, sizeof(g_gunTurretVariants)},
    {"DAT/ST17T.BIN", (void *)&g_gunTurretCollisionShape, sizeof(g_gunTurretCollisionShape)},
    {"DAT/ST17T.BIN", (void *)&g_gunTurretPoints, sizeof(g_gunTurretPoints)},
    {"DAT/ST17T.BIN", (void *)&g_gunTurretRiseEffectSpots, sizeof(g_gunTurretRiseEffectSpots)},
    {"DAT/ST17T.BIN", (void *)&g_gunTurretStates, sizeof(g_gunTurretStates)},
    {"DAT/ST17T.BIN", (void *)&g_gunTurretVariants, sizeof(g_gunTurretVariants)},
    {"DAT/ST1902T.BIN", (void *)&g_gunTurretCollisionShape, sizeof(g_gunTurretCollisionShape)},
    {"DAT/ST1902T.BIN", (void *)&g_gunTurretPoints, sizeof(g_gunTurretPoints)},
    {"DAT/ST1902T.BIN", (void *)&g_gunTurretRiseEffectSpots, sizeof(g_gunTurretRiseEffectSpots)},
    {"DAT/ST1902T.BIN", (void *)&g_gunTurretStates, sizeof(g_gunTurretStates)},
    {"DAT/ST1902T.BIN", (void *)&g_gunTurretVariants, sizeof(g_gunTurretVariants)},
    {"DAT/ST19T.BIN", (void *)&g_gunTurretCollisionShape, sizeof(g_gunTurretCollisionShape)},
    {"DAT/ST19T.BIN", (void *)&g_gunTurretPoints, sizeof(g_gunTurretPoints)},
    {"DAT/ST19T.BIN", (void *)&g_gunTurretRiseEffectSpots, sizeof(g_gunTurretRiseEffectSpots)},
    {"DAT/ST19T.BIN", (void *)&g_gunTurretStates, sizeof(g_gunTurretStates)},
    {"DAT/ST19T.BIN", (void *)&g_gunTurretVariants, sizeof(g_gunTurretVariants)},
    {0},
};
