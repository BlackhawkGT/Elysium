#include "character_functions.h"
#include "common_unit_work.h"
#include "effects_small.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "object_functions.h"
#include "player.h"
#include "player_record.h"
#include "random.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "entity_allocators.h"

/* 0x800F7F90 */
void BlitzkriegThrownGoods_TumbleAndBounce(Model *self)
{
    Unit *puff;
    int collision;
    EntityRotation angles; /* Only the heading is used. */
    uint32_t seed;
    if ((g_thrownGoodsData->flags & (HIT_TOUCH | HIT_FROM_PLAYER)) != 0) {
        ENTITY_START_STATE(self, 2);
        self->flags &= ~ENTITY_VISIBLE;
        return;
    }
    self->rotation.pitch += self->pitchSpeed;
    self->rotation.roll += self->turnSpeed;
    self->velocity.y += self->acceleration.y;
    {
        ResidualVector step = MakeHeadingVectorXZ(self->rotation.heading, (short)-self->velocity.z);
        g_workPoint.parts = step;
    }
    self->position.components.x.value += g_workPoint.parts.x * 4096;
    self->position.components.y.value += self->velocity.y * 4096;
    self->position.components.z.value += g_workPoint.parts.z * 4096;
    if (TestEntityMapCollision(self) < 0) {
        collision = MoveEntityWithMapCollision((struct EntityBody *)self);
        if ((collision & COLLISION_FLOOR) != 0) {
            ENTITY_START_STATE(self, 2);
            self->flags &= ~ENTITY_VISIBLE;
            return;
        }
        angles.heading = self->rotation.heading;
        ReflectAnglesOnCollision(&angles, collision);
        self->rotation.heading = angles.heading;
        puff = CreateCommonUnit();
        if (puff != 0) {
            puff->flags = 1;
            puff->type = 0;
            puff->spawnFlags |= 5;
            puff->variant = 3;
            puff->position.x = self->position.components.x.parts.units;
            puff->position.y = self->position.components.y.parts.units;
            puff->position.z = self->position.components.z.parts.units;
            seed = NEXT_RANDOM2();
            puff->spawn.values.spawnValue = (seed & 0x1f) + 32;
        }
    }
    SetBlitzkriegThrownGoodsHitSphere(self);
}
