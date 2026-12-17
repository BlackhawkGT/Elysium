#include "effect_functions.h"
#include "flying_ship_dock_update.h"
#include "game_functions.h"
#include "state_tables.h"
#include "flying_ship_dock_lowered.h"
#include "handler_tables.h"
#include "collision_shape.h"
#include "position_spot.h"

void KimotomaEProps_Init(Model *self);
void KimotomaEProps_RunVariant(Model *self);

/* 0x800FE858 */
ModelFunc g_kimotomaEPropsStates[] = {
    KimotomaEProps_Init,
    KimotomaEProps_RunVariant,
};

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

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_objects_flying_ship_dock_props_data[] = {
    {"DAT/ST1703T.BIN", (void *)&g_flyingShipDockHighSpot, sizeof(g_flyingShipDockHighSpot)},
    {"DAT/ST1703T.BIN", (void *)&g_flyingShipDockKind1CollisionShapes, sizeof(g_flyingShipDockKind1CollisionShapes)},
    {"DAT/ST1703T.BIN", (void *)&g_flyingShipDockKind2CollisionShapes, sizeof(g_flyingShipDockKind2CollisionShapes)},
    {"DAT/ST1703T.BIN", (void *)&g_flyingShipDockLowSpot, sizeof(g_flyingShipDockLowSpot)},
    {"DAT/ST1703T.BIN", (void *)&g_flyingShipDockPropCollisionShape, sizeof(g_flyingShipDockPropCollisionShape)},
    {"DAT/ST1703T.BIN", (void *)&g_flyingShipDockPropsActiveSteps, sizeof(g_flyingShipDockPropsActiveSteps)},
    {"DAT/ST1703T.BIN", (void *)&g_flyingShipDockPropsLiftSteps, sizeof(g_flyingShipDockPropsLiftSteps)},
    {"DAT/ST1703T.BIN", (void *)&g_flyingShipDockPropsVariants, sizeof(g_flyingShipDockPropsVariants)},
    {"DAT/ST1704T.BIN", (void *)&g_flyingShipDockHighSpot, sizeof(g_flyingShipDockHighSpot)},
    {"DAT/ST1704T.BIN", (void *)&g_flyingShipDockKind1CollisionShapes, sizeof(g_flyingShipDockKind1CollisionShapes)},
    {"DAT/ST1704T.BIN", (void *)&g_flyingShipDockKind2CollisionShapes, sizeof(g_flyingShipDockKind2CollisionShapes)},
    {"DAT/ST1704T.BIN", (void *)&g_flyingShipDockLowSpot, sizeof(g_flyingShipDockLowSpot)},
    {"DAT/ST1704T.BIN", (void *)&g_flyingShipDockPropCollisionShape, sizeof(g_flyingShipDockPropCollisionShape)},
    {"DAT/ST1704T.BIN", (void *)&g_flyingShipDockPropsActiveSteps, sizeof(g_flyingShipDockPropsActiveSteps)},
    {"DAT/ST1704T.BIN", (void *)&g_flyingShipDockPropsLiftSteps, sizeof(g_flyingShipDockPropsLiftSteps)},
    {"DAT/ST1704T.BIN", (void *)&g_flyingShipDockPropsVariants, sizeof(g_flyingShipDockPropsVariants)},
    {"DAT/ST1706T.BIN", (void *)&g_flyingShipDockHighSpot, sizeof(g_flyingShipDockHighSpot)},
    {"DAT/ST1706T.BIN", (void *)&g_flyingShipDockKind1CollisionShapes, sizeof(g_flyingShipDockKind1CollisionShapes)},
    {"DAT/ST1706T.BIN", (void *)&g_flyingShipDockKind2CollisionShapes, sizeof(g_flyingShipDockKind2CollisionShapes)},
    {"DAT/ST1706T.BIN", (void *)&g_flyingShipDockLowSpot, sizeof(g_flyingShipDockLowSpot)},
    {"DAT/ST1706T.BIN", (void *)&g_flyingShipDockPropCollisionShape, sizeof(g_flyingShipDockPropCollisionShape)},
    {"DAT/ST1706T.BIN", (void *)&g_flyingShipDockPropsActiveSteps, sizeof(g_flyingShipDockPropsActiveSteps)},
    {"DAT/ST1706T.BIN", (void *)&g_flyingShipDockPropsLiftSteps, sizeof(g_flyingShipDockPropsLiftSteps)},
    {"DAT/ST1706T.BIN", (void *)&g_flyingShipDockPropsVariants, sizeof(g_flyingShipDockPropsVariants)},
    {"DAT/ST17T.BIN", (void *)&g_flyingShipDockHighSpot, sizeof(g_flyingShipDockHighSpot)},
    {"DAT/ST17T.BIN", (void *)&g_flyingShipDockKind1CollisionShapes, sizeof(g_flyingShipDockKind1CollisionShapes)},
    {"DAT/ST17T.BIN", (void *)&g_flyingShipDockKind2CollisionShapes, sizeof(g_flyingShipDockKind2CollisionShapes)},
    {"DAT/ST17T.BIN", (void *)&g_flyingShipDockLowSpot, sizeof(g_flyingShipDockLowSpot)},
    {"DAT/ST17T.BIN", (void *)&g_flyingShipDockPropCollisionShape, sizeof(g_flyingShipDockPropCollisionShape)},
    {"DAT/ST17T.BIN", (void *)&g_flyingShipDockPropsActiveSteps, sizeof(g_flyingShipDockPropsActiveSteps)},
    {"DAT/ST17T.BIN", (void *)&g_flyingShipDockPropsLiftSteps, sizeof(g_flyingShipDockPropsLiftSteps)},
    {"DAT/ST17T.BIN", (void *)&g_flyingShipDockPropsVariants, sizeof(g_flyingShipDockPropsVariants)},
    {"DAT/ST3BT.BIN", (void *)&g_kimotomaEPropsStates, sizeof(g_kimotomaEPropsStates)},
    {0},
};
