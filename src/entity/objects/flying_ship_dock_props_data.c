#include "collision_shape.h"
#include "effect_functions.h"
#include "flying_ship_dock_lowered.h"
#include "flying_ship_dock_update.h"
#include "game_functions.h"
#include "handler_tables.h"
#include "position_spot.h"
#include "state_tables.h"

void FlyingShipDockProps_LiftWaitAtTop(Model *self);
void FlyingShipDockProps_LiftRaiseWhenCalled(Model *self);

/* 0x80107548 in DAT/ST1703T.BIN */
ModelFunc g_flyingShipDockPropsActiveSteps[] = {
    FlyingShipDockProps_LiftWaitAtTop,
    FlyingShipDockProps_LiftLower,
    FlyingShipDockProps_LiftRaiseWhenCalled,
};

void FlyingShipDockProps_RunStepWhenActive(Model *self);
void FlyingShipDockProps_RunLiftableSteps(Model *self);

/* 0x80107538 in DAT/ST1703T.BIN */
ModelFunc g_flyingShipDockPropsVariants[] = {
    DoNothing,
    FlyingShipDockProps_RunStepWhenActive,
    FlyingShipDockProps_RunLiftableSteps,
    DoNothing,
};

void FlyingShipDockProps_PopUp(Model *self);
void StageProps_Explode(Model *self);
void FlyingShipDockProps_WaitForLift(struct Model *self);
void FlyingShipDockProps_Carried(Model *self);
void FallStagePropUntilHit(struct Model *self);

/* 0x80107554 */
ModelFunc g_flyingShipDockPropsLiftSteps[] = {
    FlyingShipDockProps_PopUp, FlyingShipDockProps_WaitForLift, FlyingShipDockProps_Carried, FallStagePropUntilHit,
    StageProps_Explode,
};

/* 0x801074F8 */
CollisionShape g_flyingShipDockPropCollisionShape = { -16, 16, -16, 16, -16, 16 };

/* 0x80107504 */
CollisionCylinder g_flyingShipDockKind1CollisionShapes = { 0, 0, -88, 88, -48, 0 };

/* 0x80107510 */
CollisionCylinder g_flyingShipDockKind2CollisionShapes = { 0, 0, 0, 64, -160, 64 };

/* 0x8010751C */
PositionSpot g_flyingShipDockLowSpot = { -1266, -2480, 2138, 0 };

/* 0x80107524 */
PositionSpot g_flyingShipDockHighSpot = { -1326, -2480, 2138, 7 };

void FlyingShipDockProps_Init(Model *self);
void FlyingShipDockProps_RunVariant(Model *self);

/* 0x8010752C */
ModelFunc g_flyingShipDockPropsStates[] = {
    FlyingShipDockProps_Init,
    FlyingShipDockProps_RunVariant,
};
