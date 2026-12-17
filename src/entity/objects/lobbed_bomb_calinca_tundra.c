#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "lobbed_bomb_states.h"
#include "scalar_types.h"
#include "scene_objects.h"
#include "callbacks_entity.h"
#include "drache_ships.h"
#include "fixed_point.h"
#include "game_macros.h"
#include "hit_record.h"
#include "menu_data.h"
#include "packet_tags.h"
#include "player_position_words.h"
#include "player_views.h"
#include "scene_data.h"
#include "sera.h"
#include "shop_menu.h"
#include "stage_data.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "effect_sprite.h"
#include "lobbed_bomb_calinca_tundra.h"
#include "scene_spawn_helpers.h"
#include "wrapped_weapon_updates.h"
#include "zimmerman_variant1_steps.h"
#include "collision_shape.h"
#include "sound_names.h"
#include "entity_allocators.h"

/* 0x800F5084 */
void UpdateLobbedBomb_CalincaTundra(SceneObject *self)
{
    g_lobbedBombCalincaTundraStates[self->state](self);
    if ((signed char)self->spawn.settings.spawnSetting2 == 0 || self->subPhase != 0) {
        QueueCollisionBody(self);
    }
}

/* 0x800F535C */
void LobbedBomb_CalincaTundra_Explode(SceneObject *self)
{
    Unit *explosion;
    if (LOBBED_BOMB_DATA(self)->muteExplosionSound == 0) {
        PlaySoundAt(SOUND_SMALL_EXPLOSION, &self->position.coordinates);
    }
    if ((self->variant & 2) != 0) {
        explosion = CreateCommonUnit();
        if (explosion != 0) {
            explosion->flags = 3;
            explosion->type = 0;
            explosion->variant = 0;
            explosion->position.x = self->position.components.x.parts.units;
            explosion->position.y = self->position.components.y.parts.units;
            explosion->position.z = self->position.components.z.parts.units;
            explosion->spawn.values.spawnValue = 144;
            explosion->spawn.settings.spawnSetting3 = 1;
        }
    } else {
        explosion = CreateStageUnit();
        if (explosion != 0) {
            explosion->flags = 3;
            explosion->type = 7;
            explosion->spawnFlags |= SPAWN_LATE_UPDATE;
            explosion->variant = self->variant;
            explosion->position.x = self->position.components.x.parts.units;
            explosion->position.y = self->position.components.y.parts.units;
            explosion->position.z = self->position.components.z.parts.units;
            explosion->spawn.values.spawnValue = 192;
        }
    }
    StartCameraShakeAt(8192, 768, 256, 7168, &self->position.coordinates);
    StartVibrationFromPoint(0x201, 0x208b0, 256, 7168, &self->position.coordinates);
    RemoveObject(self);
}

/* 0x800F54A0 */
void LobbedBomb_CalincaTundra_QueueQuad(SceneObject *self)
{
    LobbedBombData *data = LOBBED_BOMB_DATA(self);
    uint32_t shade;
    int left;
    int right;
    EffectSprite *packet;
    short *frame;
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    shade = data->shade & 0xff;
    packet = (EffectSprite *)g_nextEffectPacket;
    left = self->spawn.values.spawnValue2;
    right = left + 31;
    packet->colorCode = shade | (shade << 16 | shade << 8) | 0x2c000000;
    packet->xy =
        ((uint16_t)self->position.components.y.parts.units << 16) | (uint16_t)self->position.components.x.parts.units;
    packet->z = self->position.components.z.parts.units & 0xffff;
    packet->uv0Clut = left | 0x7c936000;
    packet->uv1Tpage = right | 0x2f6000;
    packet->uv2 = left | 0x7f00;
    packet->uv3 = right | 0x7f00;
    packet->sizeAngle = data->quadSize;
    g_nextEffectPacket = (uint32_t *)(packet + 1);
    packet->x3y3 = 0;
    frame = (short *)&self->spawn.settings.spawnSetting3;
    if (*frame > 128) {
        *frame = 0;
    } else if (data->blinkTimer == 0) {
        *frame += 32;
        data->blinkTimer = 4;
    } else {
        data->blinkTimer--;
    }
}

/* 0x800F5184 */
void LobbedBomb_CalincaTundra_FlyUntilHit(SceneObject *self)
{
    LobbedBombData *data;
    void *object;
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    short center[3];
    object = g_secondStageEntity.bytes;
    data = LOBBED_BOMB_DATA(self);
    if ((signed char)self->spawn.settings.spawnSetting2 == 0) {
        MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
        self->velocity.y += self->acceleration.y;
    } else if (self->subPhase != 0) {
        MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
        self->velocity.y += self->acceleration.y;
    }
    LobbedBomb_CalincaTundra_QueueQuad(self);
    if (CheckShieldArmBlockAndSpawnFlash((struct EntityBody *)self, 96) != 0) {
        if (self->velocity.y != 0) {
            self->state = 2;
            self->variant = 2;
        }
        return;
    }
    /* Both branches are the same in the game's code. */
    if (data->counter > 170) {
        if ((data->hit.flags & (HIT_FROM_PLAYER | HIT_TOUCH)) != 0 && self->velocity.y != 0) {
            self->state = 2;
            self->variant = 2;
        }
    } else {
        if ((data->hit.flags & (HIT_FROM_PLAYER | HIT_TOUCH)) != 0 && self->velocity.y != 0) {
            self->state = 2;
            self->variant = 2;
        }
    }
    if (TestEntityMapCollision(self) < 0 && self->velocity.y != 0) {
        self->state = 2;
        self->variant = 0;
    }
    if (self->entityCollision != 0) {
        if (self->velocity.y != 0) {
            self->state = 2;
            self->variant = 2;
        }
        if (IsGameFlagSet(FLAG_GEMEINSCHAFT_DEFEATED) == 0) {
            AddEntityLife(object, -(signed char)self->spawn.settings.spawnSetting);
        }
    }
    data->hit.flags = 0;
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    center[0] = self->position.components.x.parts.units;
    center[1] = self->position.components.y.parts.units;
    center[2] = self->position.components.z.parts.units;
    if (self->velocity.y != 0) {
        if ((signed char)self->spawn.settings.spawnSetting2 == 0) {
            AddHitSphere(center, &data->hit, (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | (HIT_CLASS_OBJECT | 0x18)),
                         (signed char)self->spawn.settings.spawnSetting | (HIT_NO_DAMAGE_FROM_TARGETS | HIT_ATTACK));
        } else {
            AddHitSphere(center, &data->hit, (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | (HIT_CLASS_OBJECT | 0xc)),
                         (signed char)self->spawn.settings.spawnSetting | (HIT_NO_DAMAGE_FROM_TARGETS | HIT_ATTACK));
        }
    }
}

/* 0x800F50F0 */
void LobbedBomb_CalincaTundra_Init(SceneObject *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    LobbedBombData *data = LOBBED_BOMB_DATA(self);
    data->hit.flags = 0;
    data->counter = 10;
    data->muteExplosionSound = 0;
    data->unusedStartupByte = 0;
    data->shade = -128;
    if ((signed char)self->spawn.settings.spawnSetting2 == 0) {
        data->quadSize = 128;
        self->collisionShape = &g_lobbedBombLargeCollisionShape;
    } else {
        data->quadSize = 64;
        self->collisionShape = &g_lobbedBombSmallCollisionShape;
    }
    self->spawn.values.spawnValue2 = 0;
    self->state = 1;
    self->subPhase = 0;
    self->phase = 0;
    self->step = 0;
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    LobbedBomb_CalincaTundra_FlyUntilHit(self);
}
