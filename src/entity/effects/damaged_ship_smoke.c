#include "angles.h"
#include "damaged_ship_smoke_work.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "menu_data.h"
#include "player.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_objects.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"
#include "damaged_ship_smoke_attached.h"

/* 0x800F75D4 */
void DamagedShipSmoke_Init(Model *self)
{
    DamagedShipSmokeTrail *data;
    self->maxLife = 1;
    self->life = 1;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->collisionShape = 0;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    data = &((DamagedShipSmokeModel *)self)->smoke.trail;
    ZeroWordRange(data, &((DamagedShipSmokeModel *)self)->smoke.trail.state.puffWidth);
    if (self->variant == 0) {
        *(uint32_t *)&self->velocity = 0;
        self->pitchSpeed = ((NEXT_RANDOM2() & 1) * 16) + 128;
        if ((NEXT_RANDOM2() & 1) != 0) {
            self->pitchSpeed = -self->pitchSpeed;
        }
        self->acceleration.x = (NEXT_RANDOM2() & 1) + 5;
        data->state.puffWidth = 64;
    } else {
        self->velocity.x = 0;
        self->pitchSpeed = 128;
        if ((self->index & 1) != 0) {
            *(int16_t *)&self->pitchSpeed = -128;
        }
        self->acceleration.x = 5;
        data->state.puffWidth = 128;
    }
    data->state.puffTimer = 6;
    data->state.drawHead = 1;
    ENTITY_START_STATE(self, 1);
}

/* 0x800F7C30 */
void DamagedShipSmoke_FlyAndLeaveTrail(Model *self, PaddedShortVector *result)
{
    PaddedShortVector position;
    struct DamagedShipSmokePuff *puff;
    DamagedShipSmokeTrail *trail = &((DamagedShipSmokeModel *)self)->smoke.trail;
    self->velocity.y += 24;
    if (self->velocity.y > 384) {
        self->velocity.y = 384;
    }
    MoveEntityLocal((EntityBody *)self, 0, self->velocity.y, self->velocity.z);
    position.x = self->position.components.x.parts.units;
    position.y = self->position.components.y.parts.units;
    position.z = self->position.components.z.parts.units;
    if (self->step == 0) {
        switch (--trail->state.puffTimer) {
            case 0:
                puff = &trail->puffs[trail->state.nextPuff];
                if ((puff->flags & SMOKE_PUFF_IN_USE) == 0) {
                    puff->flags = SMOKE_PUFF_IN_USE | 1;
                    puff->verticalSpeed = 6;
                    puff->position.vector = position;
                    puff->position.components.angle = 0;
                    puff->width = trail->state.puffWidth;
                    trail->state.fade++;
                }
                trail->state.nextPuff = (trail->state.nextPuff + 1) & 7;
                trail->state.puffTimer = 6;
                break;
        }
        switch (self->variant) {
            case 1:
                trail->state.puffWidth -= 4;
                if (trail->state.puffWidth < 4) {
                    trail->state.drawHead = 0;
                    self->step = 1;
                }
                break;
            case 2:
                self->travelHeadingData.timer--;
                if (self->travelHeadingData.timer == 0) {
                    trail->state.drawHead = 0;
                    self->step = 1;
                }
                break;
        }
    } else {
        trail->state.drawHead = 0;
        trail->state.puffTimer--;
        if ((signed char)trail->state.fade <= 0) {
            RemoveModel(self);
            return;
        }
    }
    *result = position;
}

/* 0x800F4D1C */
int DamagedShipSmoke_GetAttachedPosition(Model *self, PaddedShortVector *position)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[24];
    EntityBody *ship;
    int handle = (signed char)self->spawn.settings.spawnSetting;

    if (handle) {
        ship = GetEntityByHandle(handle);
        if (!(ship->flags & ENTITY_ACTIVE) || ship->type != (signed char)self->spawn.settings.spawnSetting3)
            return -1;
        if (ship->spawnFlags & SPAWN_STAGE_TYPE) {
            *(ResidualVector *)position = MakeHeadingVectorXZ((short)(ship->rotation.heading + self->rotation.heading),
                                                              self->position.components.z.parts.units);
            position->x += ship->position.components.x.parts.units;
            position->y = ship->position.components.y.parts.units + self->position.components.y.parts.units;
            position->z += ship->position.components.z.parts.units;
        } else {
            return -1;
        }
    } else {
        *(ResidualVector *)position =
            MakeHeadingVectorXZ(self->rotation.heading, self->position.components.z.parts.units);
        position->y = self->position.components.y.parts.units;
    }
    return 0;
}
