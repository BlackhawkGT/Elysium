#include "state_tables.h"
#include "collision_shape.h"

void Flutter_FlyingShipDock_Init(Actor *self);
void Flutter_FlyingShipDock_Variant1_RunStep(Actor *self);
void Flutter_FlyingShipDock_Variant1_TiltAndSink(Actor *self);

/* 0x80107150 */
ActorFunc g_flyingShipDockAirshipStates[] = {
    Flutter_FlyingShipDock_Init,
    Flutter_FlyingShipDock_Variant1_RunStep,
    Flutter_FlyingShipDock_Variant1_TiltAndSink,
};

void Flutter_FlyingShipDock_WaitForDamageStage(Actor *self);
void Flutter_FlyingShipDock_RockAndSettle(Actor *self);

/* 0x8010715C */
ActorFunc g_flyingShipDockAirshipSteps[] = {
    Flutter_FlyingShipDock_WaitForDamageStage,
    Flutter_FlyingShipDock_RockAndSettle,
};

/* 0x800F49EC in DAT/ST08T.BIN */
CollisionShape g_flutterCollisionShape = { -768, 768, -952, 960, -800, 792 };

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_machines_flutter_flying_ship_dock_data[] = {
    {"DAT/ST08T.BIN", (void *)&g_flutterCollisionShape, sizeof(g_flutterCollisionShape)},
    {"DAT/ST1001T.BIN", (void *)&g_flutterCollisionShape, sizeof(g_flutterCollisionShape)},
    {"DAT/ST10T.BIN", (void *)&g_flutterCollisionShape, sizeof(g_flutterCollisionShape)},
    {"DAT/ST1703T.BIN", (void *)&g_flutterCollisionShape, sizeof(g_flutterCollisionShape)},
    {"DAT/ST1703T.BIN", (void *)&g_flyingShipDockAirshipStates, sizeof(g_flyingShipDockAirshipStates)},
    {"DAT/ST1703T.BIN", (void *)&g_flyingShipDockAirshipSteps, sizeof(g_flyingShipDockAirshipSteps)},
    {"DAT/ST1704T.BIN", (void *)&g_flutterCollisionShape, sizeof(g_flutterCollisionShape)},
    {"DAT/ST1704T.BIN", (void *)&g_flyingShipDockAirshipStates, sizeof(g_flyingShipDockAirshipStates)},
    {"DAT/ST1704T.BIN", (void *)&g_flyingShipDockAirshipSteps, sizeof(g_flyingShipDockAirshipSteps)},
    {"DAT/ST1706T.BIN", (void *)&g_flutterCollisionShape, sizeof(g_flutterCollisionShape)},
    {"DAT/ST1706T.BIN", (void *)&g_flyingShipDockAirshipStates, sizeof(g_flyingShipDockAirshipStates)},
    {"DAT/ST1706T.BIN", (void *)&g_flyingShipDockAirshipSteps, sizeof(g_flyingShipDockAirshipSteps)},
    {"DAT/ST17T.BIN", (void *)&g_flutterCollisionShape, sizeof(g_flutterCollisionShape)},
    {"DAT/ST17T.BIN", (void *)&g_flyingShipDockAirshipStates, sizeof(g_flyingShipDockAirshipStates)},
    {"DAT/ST17T.BIN", (void *)&g_flyingShipDockAirshipSteps, sizeof(g_flyingShipDockAirshipSteps)},
    {"DAT/ST1F01T.BIN", (void *)&g_flutterCollisionShape, sizeof(g_flutterCollisionShape)},
    {"DAT/ST1F02T.BIN", (void *)&g_flutterCollisionShape, sizeof(g_flutterCollisionShape)},
    {"DAT/ST1FT.BIN", (void *)&g_flutterCollisionShape, sizeof(g_flutterCollisionShape)},
    {"DAT/ST23T.BIN", (void *)&g_flutterCollisionShape, sizeof(g_flutterCollisionShape)},
    {"DAT/ST24T.BIN", (void *)&g_flutterCollisionShape, sizeof(g_flutterCollisionShape)},
    {"DAT/ST3C01T.BIN", (void *)&g_flutterCollisionShape, sizeof(g_flutterCollisionShape)},
    {"DAT/ST3CT.BIN", (void *)&g_flutterCollisionShape, sizeof(g_flutterCollisionShape)},
    {"DAT/ST3FT.BIN", (void *)&g_flutterCollisionShape, sizeof(g_flutterCollisionShape)},
    {"DAT/ST48T.BIN", (void *)&g_flutterCollisionShape, sizeof(g_flutterCollisionShape)},
    {0},
};
