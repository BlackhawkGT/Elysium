#ifndef MML2_FLYING_SHIP_DOCK_LOWERED_H
#define MML2_FLYING_SHIP_DOCK_LOWERED_H

#include "entity.h"
#include "models_props.h"
#include "position_spot.h"

extern PositionSpot g_flyingShipDockLowSpot;

void FlyingShipDockProps_LiftLower(Model *self);
uint32_t FlyingShipDockProps_WaitForInteraction(Model *self);
uint32_t StageProps_CarryPlayerOrJohnny(Model *self, PropData *data);

#endif
