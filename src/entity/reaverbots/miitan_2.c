#include "ps1_libc.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "miitan_callbacks.h"
#include "models_misc.h"

/* 0x800F3CFC */
/* This halfword of the actor's data holds a heading here and a timer in later states. */
void Miitan_LookAround(Model *self)
{
    MiitanData *data = MIITAN_DATA(self);
    EntityBody *player = (EntityBody *)&g_player;
    int playerNear;
    short swing;

    self->velocity.z = 0;
    playerNear = Miitan_IsPlayerNear(self);
    switch (self->phase) {
        case 0:
            swing = self->turnAcceleration;
            if ((swing < 0 ? -swing : swing) > 256) {
                self->turnSpeed = -self->turnSpeed;
            }
            self->rotation.heading += self->turnSpeed;
            self->turnAcceleration += self->turnSpeed;
            if ((data->flags & MIITAN_WAS_HIT) != 0) {
                self->phase = 1;
                data->extra.timer = (short)GetHeadingTo(&player->position.coordinates, &self->position.coordinates);
                TurnEntityToward((struct EntityBody *)self, data->extra.timer, 48);
                Miitan_SpawnChildUnits(self);
            }
            break;
        case 1:
            if (TurnEntityToward((struct EntityBody *)self, data->extra.timer, 48) <= 48) {
                playerNear = 1;
            }
            break;
    }
    if (playerNear == 0) {
        return;
    }
    self->step = 2;
    self->phase = 0;
    data->extra.timer = 0;
    Miitan_SpawnChildUnits(self);
}

#include "drache_ships.h"
#include "flag_names.h"
#include "machine_functions.h"
#include "reaverbot_functions.h"

/* 0x800F0AD4 */
void BonneDrache_SaulKada_TurnTowardHomeAndGo(Model *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    int turnDelta;
    EntityPosition home;
    BonneDracheData *data;
    short *forwardSpeed;
    data = (BonneDracheData *)&self->data;
    if (self->phase == 0) {
        data->statusData.bytes.status = 0x20;
        data->flags &= ~BONNE_DRACHE_NO_WALL_COLLISION;
        self->acceleration.z = -16;
        home.x.parts.units = ((int32_t)((uint32_t)self->spawn.settings.spawnSetting3 << 24) >> 15) + 256;
        home.y.value = self->position.components.y.value;
        home.z.parts.units = ((int32_t)((uint32_t)self->spawn.settings.spawnSetting4 << 24) >> 15) + 256;
        turnDelta =
            ShortestAngleDelta12((int)self->rotation.heading, (int)GetHeadingTo(&home, &self->position.coordinates));
        if (turnDelta < 0) {
            self->turnAcceleration = 16;
        }
        if (turnDelta > 0) {
            *(short *)&self->turnAcceleration = -16;
        }
        self->targetZData.turnRemaining = 1024;
        ENTITY_START_PHASE(self, 1);
    }
    if ((data->statusData.bytes.moveFlags & 2) == 0) {
        data->flags |= 1;
        self->targetZData.turnRemaining -= abs(self->turnSpeed);
        forwardSpeed = &self->velocity.z;
        if (ApproachMagnitude(forwardSpeed, self->acceleration.z, 384) != 0) {
            *forwardSpeed = -384;
        }
    } else {
        self->targetZData.turnRemaining = 1024;
        forwardSpeed = &self->velocity.z;
        if (ApproachMagnitude(forwardSpeed, self->acceleration.z, 0) != 0) {
            data->flags &= 0xfc;
            *forwardSpeed = 0;
        }
    }
    BonneDrache_SaulKada_HoverAbovePlayer(self);
    ApplyBonneDracheTurnSpeed(self, 384);
    MoveEntityLocal((struct EntityBody *)self, 0, (int)self->velocity.y, (int)self->velocity.z);
    if (self->targetZData.turnRemaining < 0) {
        self->step = 4;
        ENTITY_RESET_PHASE(self);
    }
}
