#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "reaverbot_functions.h"
#include "struct_copies.h"

/* 0x80104BAC */
void Otomarn_WiggleWhileCarried(Model *self)
{
    uint32_t release;
    signed char wobbleTimer;
    LongVector throwDirection;
    wobbleTimer = --self->spawn.settings.spawnSetting3;
    if (wobbleTimer < 8) {
        self->rotation.pitch = g_sinTable64[wobbleTimer * 8] >> 5;
    }
    if ((signed char)self->spawn.settings.spawnSetting3 == 0) {
        self->spawn.settings.spawnSetting3 = 24;
    }
    PlaceLiftedEntity((struct EntityBody *)self, 0, -16, 0);
    release = GetLiftedEntityRelease(self);
    if (release != 0) {
        if (release == 1) {
            BuildOrientationFromVector(&throwDirection, 0, -256, -1024);
            self->velocity.x = 0;
            self->velocity.y = throwDirection.y;
            self->velocity.z = throwDirection.z;
            self->acceleration.y = 64;
            self->rotation.pitch = 0;
            SetEntityPrevPositionToPlayer((struct EntityBody *)self);
            self->step = (uint8_t)release;
            Otomarn_FlyWhenThrown(self);
            return;
        }
        self->velocity.y = -512;
        self->velocity.z = -256;
        self->acceleration.y = 64;
        self->rotation.pitch = 0;
        SetEntityPrevPositionToPlayer((struct EntityBody *)self);
        self->step = 2;
        Otomarn_FallAfterDrop(self);
    }
}
