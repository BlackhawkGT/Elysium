#include "game_functions.h"
#include "state_tables.h"
#include "collision_shape.h"
#include "scalar_types.h"

void GlydesAirship_FlyingShipDock_Init(Actor *self);
void GlydesAirship_FlyingShipDock_RunVariant(Actor *self);
void GlydesAirship_FlyingShipDock_FlyForwardFast(Actor *self);
void GlydesAirship_FlyingShipDock_FlyForwardSlowly(Actor *self);
void GlydesAirship_NinoRoof_FireRippleBeam(Actor *self);
void GlydesAirship_NinoRoof_TakeThreeHits(Actor *self);
void GlydesAirship_NinoRoof_ExplodeAndSink(Actor *self);
void GlydesAirship_NinoRoof_BobUpAndDown(Actor *self);

/* 0x8010717C in DAT/ST1703T.BIN */
ActorFunc g_glydesAirshipFlyingShipDockStates[] = {
    GlydesAirship_FlyingShipDock_Init,
    GlydesAirship_FlyingShipDock_RunVariant,
};

/* 0x80107184 in DAT/ST1703T.BIN */
uint8_t g_glydesAirshipFlyingShipDockAnimations[4] = {
    0,
    0,
    0,
    0,
};

/* 0x80107188 in DAT/ST1703T.BIN */
ActorFunc g_glydesAirshipFlyingShipDockVariants[] = {
    GlydesAirship_FlyingShipDock_FlyForwardFast,
    GlydesAirship_FlyingShipDock_FlyForwardSlowly,
};

/* 0x80107544 in DAT/ST1802T.BIN */
ActorFunc g_glydesAirshipNinoRoofVariants[] = {
    DoNothing,
    GlydesAirship_NinoRoof_FireRippleBeam,
    GlydesAirship_NinoRoof_TakeThreeHits,
    GlydesAirship_NinoRoof_ExplodeAndSink,
    GlydesAirship_NinoRoof_BobUpAndDown,
};

void GlydesAirship_NinoRoof_Init(Actor *self);
void GlydesAirship_NinoRoof_RunVariant(Actor *self);

/* 0x80107534 in DAT/ST1802T.BIN */
ActorFunc g_glydesAirshipNinoRoofStates[] = {
    GlydesAirship_NinoRoof_Init,
    GlydesAirship_NinoRoof_RunVariant,
};

/* 0x80107528 */
CollisionShape g_glydesAirshipNinoRoofCollisionShape = { -16, 16, -64, 0, -16, 16 };

/* 0x8010753C */
uint8_t g_glydesAirshipNinoRoofAnimations[8] = {
    0, 0, 1, 0, 0, 0, 0, 0,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_machines_glydes_airship_flying_ship_dock_data[] = {
    {"DAT/ST1703T.BIN", (void *)&g_glydesAirshipFlyingShipDockAnimations, sizeof(g_glydesAirshipFlyingShipDockAnimations)},
    {"DAT/ST1703T.BIN", (void *)&g_glydesAirshipFlyingShipDockStates, sizeof(g_glydesAirshipFlyingShipDockStates)},
    {"DAT/ST1703T.BIN", (void *)&g_glydesAirshipFlyingShipDockVariants, sizeof(g_glydesAirshipFlyingShipDockVariants)},
    {"DAT/ST1704T.BIN", (void *)&g_glydesAirshipFlyingShipDockAnimations, sizeof(g_glydesAirshipFlyingShipDockAnimations)},
    {"DAT/ST1704T.BIN", (void *)&g_glydesAirshipFlyingShipDockStates, sizeof(g_glydesAirshipFlyingShipDockStates)},
    {"DAT/ST1704T.BIN", (void *)&g_glydesAirshipFlyingShipDockVariants, sizeof(g_glydesAirshipFlyingShipDockVariants)},
    {"DAT/ST1706T.BIN", (void *)&g_glydesAirshipFlyingShipDockAnimations, sizeof(g_glydesAirshipFlyingShipDockAnimations)},
    {"DAT/ST1706T.BIN", (void *)&g_glydesAirshipFlyingShipDockStates, sizeof(g_glydesAirshipFlyingShipDockStates)},
    {"DAT/ST1706T.BIN", (void *)&g_glydesAirshipFlyingShipDockVariants, sizeof(g_glydesAirshipFlyingShipDockVariants)},
    {"DAT/ST17T.BIN", (void *)&g_glydesAirshipFlyingShipDockAnimations, sizeof(g_glydesAirshipFlyingShipDockAnimations)},
    {"DAT/ST17T.BIN", (void *)&g_glydesAirshipFlyingShipDockStates, sizeof(g_glydesAirshipFlyingShipDockStates)},
    {"DAT/ST17T.BIN", (void *)&g_glydesAirshipFlyingShipDockVariants, sizeof(g_glydesAirshipFlyingShipDockVariants)},
    {"DAT/ST1802T.BIN", (void *)&g_glydesAirshipNinoRoofAnimations, sizeof(g_glydesAirshipNinoRoofAnimations)},
    {"DAT/ST1802T.BIN", (void *)&g_glydesAirshipNinoRoofCollisionShape, sizeof(g_glydesAirshipNinoRoofCollisionShape)},
    {"DAT/ST1802T.BIN", (void *)&g_glydesAirshipNinoRoofStates, sizeof(g_glydesAirshipNinoRoofStates)},
    {"DAT/ST1802T.BIN", (void *)&g_glydesAirshipNinoRoofVariants, sizeof(g_glydesAirshipNinoRoofVariants)},
    {"DAT/ST1804T.BIN", (void *)&g_glydesAirshipNinoRoofAnimations, sizeof(g_glydesAirshipNinoRoofAnimations)},
    {"DAT/ST1804T.BIN", (void *)&g_glydesAirshipNinoRoofCollisionShape, sizeof(g_glydesAirshipNinoRoofCollisionShape)},
    {"DAT/ST1804T.BIN", (void *)&g_glydesAirshipNinoRoofStates, sizeof(g_glydesAirshipNinoRoofStates)},
    {"DAT/ST1804T.BIN", (void *)&g_glydesAirshipNinoRoofVariants, sizeof(g_glydesAirshipNinoRoofVariants)},
    {"DAT/ST18T.BIN", (void *)&g_glydesAirshipNinoRoofAnimations, sizeof(g_glydesAirshipNinoRoofAnimations)},
    {"DAT/ST18T.BIN", (void *)&g_glydesAirshipNinoRoofCollisionShape, sizeof(g_glydesAirshipNinoRoofCollisionShape)},
    {"DAT/ST18T.BIN", (void *)&g_glydesAirshipNinoRoofStates, sizeof(g_glydesAirshipNinoRoofStates)},
    {"DAT/ST18T.BIN", (void *)&g_glydesAirshipNinoRoofVariants, sizeof(g_glydesAirshipNinoRoofVariants)},
    {0},
};
