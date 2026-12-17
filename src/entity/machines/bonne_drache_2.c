#include "ps1_libc.h"
#include "player_struct.h"
#include "bonne_drache_hover.h"
#include "bonne_drache_pokte_states.h"
#include "bonne_drache_turns.h"
#include "drache_ships.h"
#include "entity.h"
#include "event_scene.h"
#include "game_functions.h"
#include "game_globals.h"
#include "machine_functions.h"
#include "player_views.h"
#include "scalar_types.h"
#include "townsperson.h"
#include "world_functions.h"
#include "bonne_drache_line.h"
#include "collision_functions.h"
#include "game_macros.h"

/* 0x800EF8A0 */
void BonneDrache_Pokte_Init(Model *self, BonneDracheData *data, EventScene *scene)
{
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveModel(self);
        return;
    }
    ZeroWordRange(&self->data, &self->data.words[3]);
    self->collisionShape = &g_bonneDrachePokteCollisionShape;
    self->airborne = 1;
    ENTITY_START_STATE(self, 1);
    self->flags |= ENTITY_DRAWN_OFF_SCREEN;
    self->velocity.y = 256 - (signed char)self->spawn.settings.spawnSetting4;
    data->work.hover.baseHeight = GetEntityFloorHeight((EntityBody *)self) - 314;
    data->work.hover.topHeight = data->work.hover.baseHeight - 320;
    BonneDrache_Pokte_RunAction(self, data, scene);
}

/* 0x800F1E70 */
int ApproachVerticalSpeed(Model *entity, int maxSpeed)
{
    short speed;
    int oldSpeed;
    int newSpeed;
    speed = entity->velocity.y;
    oldSpeed = speed;
    if (maxSpeed >= abs(oldSpeed)) {
        entity->velocity.y = speed + entity->acceleration.y;
        if (maxSpeed <= abs(entity->velocity.y)) {
            return 1;
        }
    } else {
        entity->velocity.y = speed - entity->acceleration.y;
        newSpeed = entity->velocity.y;
        if (maxSpeed >= abs(newSpeed) || (oldSpeed ^ newSpeed) < 0) {
            return -1;
        }
    }
    return 0;
}

/* 0x800EFC24 */
void BonneDrache_SaulKada_HoverAbovePlayer(Model *self)
{
    int heightError;
    int homeLimit;
    int playerLimit;
    BonneDracheData *data = BONNE_DRACHE_DATA(self);
    Player *player = &g_player;
    if ((data->flags & 4) == 0) {
        if ((data->flags & 3) == 0) {
            BonneDrache_OscillateVerticalSpeed(self);
        }
        playerLimit = player->position.components.y.parts.units - 600;
        homeLimit = self->moveHeading - 400;
        if (playerLimit < homeLimit) {
            heightError = self->position.components.y.parts.units - playerLimit;
        } else {
            heightError = self->position.components.y.parts.units - homeLimit;
        }
        if (heightError > 200) {
            self->acceleration.y = -16;
            data->flags |= 4;
        }
        if (heightError < -200) {
            self->acceleration.y = 16;
            data->flags |= 4;
            return;
        }
    } else {
        heightError = BonneDrache_OscillateNearPlayerHeight(self, 512);
        if (heightError != 0) {
            data->climb = 48;
            data->flags &= ~4;
            if (self->acceleration.y > 0) {
                self->acceleration.y = -8;
            } else {
                self->acceleration.y = 8;
            }
        }
    }
}

/* 0x800F097C */
void BonneDrache_SaulKada_TurnBack(Model *self)
{
    if ((self->variant & 0xf) == 0) {
        BonneDrache_SaulKada_SlowAndTurnAround(self);
        return;
    }
    BonneDrache_SaulKada_TurnTowardHomeAndGo(self);
}

/* 0x800F1F10 */
int BonneDrache_SaulKada_CollideWithMap(Model *self)
{
    uint32_t result;
    int flags;
    int zone;
    int floorHeight;
    EntityPosition aheadSpot;
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    int lookDistance;
    BonneDracheData *data = BONNE_DRACHE_DATA(self);
    flags = 0;
    result = TestLineMapCollision(&self->position.coordinates, &self->previousPosition, self->collisionShape, 2);
    if (result & COLLISION_OFF_MAP) {
        data->statusData.bytes.moveFlags |= BONNE_DRACHE_OFF_MAP;
    }
    if ((int)result < 0) {
        flags = 8;
        if ((data->flags & BONNE_DRACHE_NO_WALL_COLLISION) == 0 &&
            (ResolveEntityMapCollision((EntityBody *)self, 2) & COLLISION_WALL) != 0) {
            flags = 9;
        }
    } else {
        zone = FindAreaZone(&self->position);
        if (zone != 0 && (CollideEntityWithAreaZone((EntityBody *)self, zone) & COLLISION_WALL) != 0) {
            flags = 1;
        }
    }
    self->moveHeading = GetEntityFloorHeight((EntityBody *)self);
    if (data->statusData.bytes.status & BONNE_DRACHE_LOOK_AHEAD) {
        lookDistance = ComputeFixedPointProjectionTerm(self->velocity.z, -self->acceleration.z);
        lookDistance = (lookDistance >> 16) + 640;
        if (BonneDrache_TestLineAhead(self, lookDistance, &self->rotation, &aheadSpot) < 0) {
            if (self->acceleration.y > 0) {
                flags |= 4;
            }
            floorHeight = FindFloorHeightAt(&aheadSpot, &g_bonneDracheCollisionShape, 0, 0xff);
            if (self->moveHeading - 400 > floorHeight) {
                flags |= 2;
                if (data->statusData.bytes.status & BONNE_DRACHE_SAVE_BLOCKED_SPOT) {
                    self->spawn.settings.spawnSetting3 = (uint8_t)(aheadSpot.x.parts.units >> 9);
                    self->spawn.settings.spawnSetting4 = (uint8_t)(aheadSpot.z.parts.units >> 9);
                }
            }
        } else if (FindAreaZone(&aheadSpot) != 0) {
            flags |= 2;
            if (data->statusData.bytes.status & BONNE_DRACHE_SAVE_BLOCKED_SPOT) {
                self->spawn.settings.spawnSetting3 = (uint8_t)(aheadSpot.x.parts.units >> 9);
                self->spawn.settings.spawnSetting4 = (uint8_t)(aheadSpot.z.parts.units >> 9);
            }
        }
    }
    data->statusData.bytes.moveFlags = (uint8_t)flags;
    return 0;
}

CollisionShape g_bonneDrachePokteCollisionShape = { -256, 256, -256, 256, -256, 256 };

/* 0x800FB44C */
CollisionShape g_bonneDracheCollisionShape = { -160, 160, -160, 160, -160, 160 };
