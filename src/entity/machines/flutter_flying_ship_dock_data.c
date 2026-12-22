#include "collision_shape.h"
#include "state_tables.h"

void Flutter_FlyingShipDock_Init(Actor *self);
void Flutter_FlyingShipDock_Variant1_RunStep(Actor *self);
void Flutter_FlyingShipDock_Variant1_TiltAndSink(Actor *self);

/* 0x80107150 */
ActorFunc g_flutterFlyingShipDockVariant1States[] = {
    Flutter_FlyingShipDock_Init,
    Flutter_FlyingShipDock_Variant1_RunStep,
    Flutter_FlyingShipDock_Variant1_TiltAndSink,
};

void Flutter_FlyingShipDock_WaitForDamageStage(Actor *self);
void Flutter_FlyingShipDock_RockAndSettle(Actor *self);

/* 0x8010715C */
ActorFunc g_flutterFlyingShipDockVariant1Steps[] = {
    Flutter_FlyingShipDock_WaitForDamageStage,
    Flutter_FlyingShipDock_RockAndSettle,
};

/* 0x800F49EC in DAT/ST08T.BIN */
CollisionShape g_flutterCollisionShape = { -768, 768, -952, 960, -800, 792 };
