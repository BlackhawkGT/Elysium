#include "frame_counter.h"
#include "angles.h"
#include "drache_ships.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "machine_functions.h"
#include "models_misc.h"
#include "player_views.h"
#include "scalar_types.h"
#include "world_functions.h"
void Flutter_FlyingShipDock_SpawnRisingSmoke();


/* 0x800F05BC */
void Flutter_FlyingShipDock_EmitRisingSmoke(Actor *self, int damageLevel)
{
    ResidualVector smokeSpot;
    switch (damageLevel) {
        case 1:
            if ((g_frameCounter & 7) == 0) {
                smokeSpot.x = self->position.components.x.parts.units;
                smokeSpot.y = self->position.components.y.parts.units - 384;
                smokeSpot.z = self->position.components.z.parts.units;
                Flutter_FlyingShipDock_SpawnRisingSmoke(&smokeSpot.x);
            }
            break;
        case 2:
            if ((g_frameCounter & 7) == 0) {
                smokeSpot.x = self->position.components.x.parts.units;
                smokeSpot.y = self->position.components.y.parts.units - 384;
                smokeSpot.z = self->position.components.z.parts.units;
                Flutter_FlyingShipDock_SpawnRisingSmoke(&smokeSpot.x);
                smokeSpot = MakeHeadingVectorXZ((short)(self->rotation.heading + ANGLE_45), 384);
                smokeSpot.x += self->position.components.x.parts.units;
                smokeSpot.y = self->position.components.y.parts.units - 384;
                smokeSpot.z += self->position.components.z.parts.units;
                Flutter_FlyingShipDock_SpawnRisingSmoke(&smokeSpot.x);
                smokeSpot = MakeHeadingVectorXZ((short)(self->rotation.heading + ANGLE_135), 640);
                smokeSpot.x += self->position.components.x.parts.units;
                smokeSpot.y = self->position.components.y.parts.units;
                smokeSpot.z += self->position.components.z.parts.units;
                Flutter_FlyingShipDock_SpawnRisingSmoke(&smokeSpot.x);
            }
            break;
    }
}
