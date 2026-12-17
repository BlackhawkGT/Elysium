#include "entity.h"
#include "fireball.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "hit_record.h"
#include "player_struct.h"
#include "scalar_types.h"
#include "scene_objects.h"

/* 0x800EFFCC */
void Fireball_LobAtPlayer(SceneObject *self)
{
    ShotHitData *hitSphere = SHOT_HIT_DATA(self);
    ShotHitData *hit = SHOT_HIT_DATA(self);
    Player *player;
    PaddedShortVector point;
    PaddedShortVector previousPoint;
    int flightTime;
    int rise;
    int result;
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];

    player = &g_player;
    if (self->step == 0) {
        self->step = 1;
        self->spawn.settings.spawnSetting = 0;
        self->velocity.x = 0;
        result = GetDistanceXZ(&player->position.coordinates, &self->position.coordinates);
        flightTime = result / 512;
        rise = (player->position.coordinates.y.parts.units - self->position.coordinates.y.parts.units) * 16;
        if (flightTime == 0)
            flightTime = 1;
        self->velocity.z = -8192;
        self->acceleration.y = 32;
        self->velocity.y = (rise - (((flightTime * 32) * flightTime) >> 1)) / flightTime;
    }
    MoveLoopingSound(hitSphere->loopSound, &self->position.coordinates, 0);
    Fireball_TurnTowardPlayer(self, 0, 1);
    MoveEntityLocal((EntityBody *)self, self->velocity.x, self->velocity.y, self->velocity.z);
    self->velocity.y += self->acceleration.y;
    result = TestEntityMapCollision((EntityBody *)self);
    if (result < 0) {
        QueueMapPieceHit(result, 0x81);
        if (MoveEntityWithMapCollision((EntityBody *)self) != 0) {
            ENTITY_START_STATE(self, 2);
            return;
        }
    }
    if (hit->hit.flags & HIT_TOUCH) {
        ENTITY_START_STATE(self, 2);
        return;
    }
    point.x = self->position.coordinates.x.parts.units;
    point.y = self->position.coordinates.y.parts.units;
    point.z = self->position.coordinates.z.parts.units;
    previousPoint.x = self->previousPosition.x.parts.units;
    previousPoint.y = self->previousPosition.y.parts.units;
    previousPoint.z = self->previousPosition.z.parts.units;
    AddHitCapsule(&point.x, 96, &previousPoint.x, 96, &hit->hit, (uint32_t)self->index << 24 | 0xc05000,
                  HIT_ATTACK | 0x40);
    hit->hit.flags = 0;
    hit->hit.x = self->position.coordinates.x.parts.units;
    hit->hit.z = self->position.coordinates.z.parts.units;
    AddFireballSprite(&point.x, 0x2e0000ff, 384, 0);
    point.x = self->position.coordinates.x.parts.units +
              ((g_sinTable64[(signed char)self->spawn.settings.spawnSetting] * 256) >> 12);
    point.y = self->position.coordinates.y.parts.units +
              ((g_sinTable64[(signed char)self->spawn.settings.spawnSetting] * 256) >> 12);
    point.z = self->position.coordinates.z.parts.units;
    AddFireballSprite(&point.x, 0x2e0080ff, 96, 1);
    point.x = self->position.coordinates.x.parts.units;
    point.y = self->position.coordinates.y.parts.units -
              ((g_sinTable64[(signed char)self->spawn.settings.spawnSetting] * 256) >> 12);
    point.z = self->position.coordinates.z.parts.units +
              ((g_sinTable64[(signed char)self->spawn.settings.spawnSetting] * 256) >> 12);
    AddFireballSprite(&point.x, 0x2e0080ff, 96, 1);
    self->spawn.settings.spawnSetting = (self->spawn.settings.spawnSetting + 4) & 0x3f;
    point.x = self->position.coordinates.x.parts.units;
    point.y = GetEntityFloorHeight((EntityBody *)self);
    point.z = self->position.coordinates.z.parts.units - 80;
    GetMapCellZone(&self->position.coordinates);
    Fireball_SpawnColoredStageUnit(self, (uint16_t *)&point, 0xff4040);
}
