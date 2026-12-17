#include "angles.h"
#include "drache_ships.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "machine_functions.h"
#include "model_state_views.h"
#include "player_position_words.h"
#include "random.h"
#include "struct_copies.h"

/* 0x800F74FC */
void GlydeDracheAce_Variant3_FlyAway(Model *self)
{
    GlydeDracheData *data = GLYDE_DRACHE_DATA(self);
    short *forwardSpeed;
    int result;
    int distance;
    EntityPosition target = {0}; /* original stack */
    ResidualVector kick;
    if (self->phase == 0) {
        self->spawn.settings.spawnSetting = 1;
        kick = MakeHeadingVectorXZ((short)((signed char)self->spawn.settings.spawnSetting4 << 4), -28672);
        self->travelHeadingData.targetX += kick.x;
        self->targetZData.targetZ += kick.z;
        data->status = 0;
        data->moveFlags = (data->moveFlags | 3) & ~GLYDE_DRACHE_NO_WALL_COLLISION;
        self->acceleration.z = -32;
        ENTITY_START_PHASE(self, 1);
    }
    target.x.parts.units = self->travelHeadingData.targetX;
    target.z.parts.units = self->targetZData.targetZ;
    result = TurnTowardTargetSmoothly(self, &target, 768, 24);
    if (result == 0) {
        DecayTurnSpeed(self, 24);
    }
    forwardSpeed = &self->velocity.z;
    result = ApproachMagnitude(forwardSpeed, self->acceleration.z, 1280);
    if (result != 0) {
        *forwardSpeed = -1280;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, *forwardSpeed);
    distance = GetDistanceXZ(&self->position.coordinates, &g_player.position.coordinates);
    if (distance > (int)((uint32_t)g_drawDistance * 4)) {
        data->status |= GLYDE_DRACHE_NO_LOCK_ON;
    }
    if (distance > 14336) {
        ENTITY_START_STATE(self, 3);
    }
}
