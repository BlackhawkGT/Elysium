#include "machine_functions.h"
#include "drache_ships.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "scalar_types.h"
#include "struct_copies.h"

/* 0x800F7050 */
void GlydeDracheAce_Variant3_VeerAside(Model *self)
{
    GlydeDracheData *data;
    int side;
    EntityPosition target;
    ResidualVector offset;
    data = GLYDE_DRACHE_DATA(self);
    data->moveFlags |= 1;
    if (self->phase == 0) {
        data->status = 0x20;
        data->moveFlags = (data->moveFlags | 3) & ~GLYDE_DRACHE_NO_WALL_COLLISION;
        self->acceleration.z = -64;
        data->legTimer = 16;
        ENTITY_START_PHASE(self, 1);
    }
    side = -1536;
    if (data->waitTimerData.turning.turnLimit & 4) {
        side = 1536;
    }
    offset = MakeHeadingVectorXZ((int16_t)(self->rotation.heading + side), 1024);
    target.x.parts.units = self->position.components.x.parts.units + offset.x;
    target.y.parts.units = self->position.components.y.parts.units;
    target.z.parts.units = self->position.components.z.parts.units + offset.z;
    if (TurnTowardTargetSmoothly(self, &target, 1536, 48) == 0) {
        DecayTurnSpeed(self, 48);
    }
    if (ApproachMagnitude(&self->velocity.z, self->acceleration.z, 48) != 0) {
        self->velocity.z = -48;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
    if (--data->legTimer == 0) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
    GlydeDrache_AimAndFire(self, data);
    GlydeDrache_FlyAwayWhenSignaled(self);
}
