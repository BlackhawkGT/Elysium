#ifndef MML2_GLYDES_BASE_TANK_H
#define MML2_GLYDES_BASE_TANK_H

#include "scalar_types.h"
#include "state_tables.h"

struct Actor;
struct EntityBody;

void GlydeTank_TryDefeatAndSetGameFlag(struct Actor *self);
void GlydeTank_DefeatAndSetGameFlag(struct Actor *self);
uint32_t GlydeTank_CollideWithAreaZone(struct Actor *self);
uint32_t GlydeTank_MoveAlongFloor(struct Actor *self);
uint32_t GlydeTank_PickCellFromTargetZone(struct Actor *self, struct EntityBody *target);
extern ActorFunc g_glydesBaseTankSteps[];

#define GLYDE_TANK_IGNORES_BUMPS 0x1

#endif
