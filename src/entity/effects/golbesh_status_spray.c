#include "blitzkrieg_missile_functions.h"
#include "effect_sprite.h"
#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_macros.h"
#include "golbesh_status_spray.h"
#include "hit_record.h"
#include "packet_tags.h"
#include "scene_objects.h"
#include "sound_names.h"
#include "struct_copies.h"

/* 0x800FD630 */
void UpdateGolbeshStatusSpray(SceneObject *self)
{
    FlameData *data;
    EffectSprite *packet;
    PaddedShortVector center;
    int color;
    int left;
    int right;
    int brightness;
    int textureTop = 0x40;
    int textureBottom = 0x5f;
    color = 0;
    data = FLAME_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;

    switch (self->state) {
        case 0:
            ZeroWordRange(data, &self->data.words[7]);
            data->lifetime = (signed char)self->spawn.settings.spawnSetting4;
            data->size = self->moveHeading;
            data->fade = 128;
            self->velocity.y = 0;
            self->collisionShape = &g_golbeshStatusSprayCollisionShape;
            ENTITY_START_STATE(self, 1);
        case 1:
            MoveEntityByRotation((EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            self->velocity.y -= 6;
            data->size += self->sizeGrowthData.sizeGrowth;
            if (--data->lifetime == 0) {
                ENTITY_START_STATE(self, 2);
            }
            if (TestEntityMapCollision((EntityBody *)self) < 0) {
                self->velocity.z = 0;
                ENTITY_START_STATE(self, 2);
            }
            if ((signed char)self->spawn.settings.spawnSetting3 != 0) {
                center.x = self->position.components.x.parts.units;
                center.y = self->position.components.y.parts.units;
                center.z = self->position.components.z.parts.units;
                data->hit.x = self->previousPosition.x.parts.units;
                data->hit.z = self->previousPosition.z.parts.units;
                AddHitSphere(&center.x, &data->hit,
                             ((uint32_t)self->index << 24) | HIT_CLASS_ENEMY_ATTACK | ((data->size - 32) >> 2),
                             self->spawn.values.spawnValue | (HIT_ATTACK | HIT_RECORD_ATTACKER_DIRECTION));
            }
            break;
        case 2:
            MoveEntityLocal((EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            self->velocity.y -= 6;
            data->size += self->sizeGrowthData.sizeGrowth;
            data->fade -= 16;
            if (data->fade <= 0) {
                RemoveObject(self);
                return;
            }
            break;
    }
    left = data->frame;
    right = left + 31;
    if (++data->frameStep > 2) {
        data->frameStep = 0;
    }
    brightness = data->fade;
    switch (data->frameStep) {
        case 0:
            color = ((brightness * 3 << 20) >> 7) | ((brightness * 5 << 13) >> 7) | ((brightness * 5 << 4) >> 7);
            break;
        case 1:
            color = ((brightness * 3 << 20) >> 7) | ((brightness << 15) >> 7) | ((brightness * 5 << 4) >> 7);
            break;
        case 2:
            color = ((brightness * 3 << 20) >> 7) | ((brightness * 5 << 13) >> 7) | ((brightness * 5 << 5) >> 7);
            break;
    }
    packet = (EffectSprite *)g_nextEffectPacket;
    packet->colorCode = color | 0x2e000000;
    packet->xy = ((uint32_t)(uint16_t)self->position.components.y.parts.units << 16) |
                 (self->position.components.x.parts.units & 0xffffU);
    packet->z = self->position.components.z.parts.units & 0xffffU;
    packet->uv0Clut = (textureTop << 8) | 0x7c920000 | left;
    packet->uv1Tpage = (textureTop << 8) | 0x2f0000 | right;
    packet->uv2 = (textureBottom << 8) | left;
    packet->uv3 = (textureBottom << 8) | right;
    packet->sizeAngle = data->size;
    packet->x3y3 = 0;
    g_nextEffectPacket = (uint32_t *)(packet + 1);
    data->frame = (data->frame + 32) & 0xff;
}

/* 0x800F3C10 */
void UpdateGolbeshSprayShot(SceneObject *self)
{
    FlameData *data;
    RecoveredShortVector3 point;
    EffectSprite *packet;
    uint32_t shade;
    uint32_t frameLeft;
    uint32_t frameRight;
    uint32_t sphereFlags;
    uint32_t indexBits;
    data = (FlameData *)&self->data;
    *(WorldPoint *)&self->previousPosition = *(WorldPoint *)&self->position;
    *(EntityFacing *)&self->previousRotation = *(EntityFacing *)&self->rotation;
    self->wasAirborne = self->airborne;
    switch (self->state) {
        case 0:
            ZeroWordRange(data, &self->data.words[7]);
            data->lifetime = *(signed char *)&self->spawn.settings.spawnSetting4;
            data->size = self->moveHeading;
            data->fade = 128;
            self->velocity.y = 0;
            self->collisionShape = &g_golbeshSprayShotCollisionShape;
            if (self->variant == 0) {
                PlaySoundAt(SOUND_GOLBESH_SPRAY_SHOT, &self->position.coordinates);
            }
            ENTITY_START_STATE(self, 1);
        case 1:
            MoveEntityByRotation((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            self->velocity.y -= 4;
            data->size += self->sizeGrowthData.sizeGrowth;
            if (--data->lifetime == 0) {
                ENTITY_START_STATE(self, 2);
            }
            if (TestEntityMapCollision(self) < 0) {
                self->velocity.z = 0;
                ENTITY_START_STATE(self, 3);
            }
            if (*(signed char *)&self->spawn.settings.spawnSetting3 != 0) {
                if (data->hit.flags & HIT_TOUCH) {
                    self->velocity.z = 0;
                    ENTITY_START_STATE(self, 3);
                } else {
                    data->hit.flags = 0;
                    point.x = self->position.components.x.parts.units;
                    point.y = self->position.components.y.parts.units;
                    point.z = self->position.components.z.parts.units;
                    data->hit.x = self->previousPosition.x.parts.units;
                    data->hit.z = self->previousPosition.z.parts.units;
                    indexBits = (uint32_t)self->index << 24;
                    sphereFlags = (short)(data->size >> 2) | HIT_CLASS_ENEMY_ATTACK;
                    AddHitSphere(&point.x, &data->hit, indexBits | sphereFlags,
                                 (short)self->spawn.values.spawnValue | HIT_ATTACK);
                }
            }
            break;
        case 2:
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            self->velocity.y -= 4;
            data->fade -= 16;
            if (TestEntityMapCollision(self) < 0) {
                self->velocity.z = 0;
            }
            if (data->fade <= 0) {
                RemoveObject(self);
                return;
            }
            break;
        case 3:
            MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
            self->velocity.y -= 4;
            if (++data->frame > 7) {
                RemoveObject(self);
                return;
            }
            break;
    }
    shade = data->fade & 0xff;
    packet = (EffectSprite *)g_nextEffectPacket;
    shade = (shade << 16) | (shade << 8) | shade;
    frameLeft = (uint32_t)data->frame << 5;
    packet->colorCode = shade | 0x2e000000;
    packet->xy = ((uint32_t)(uint16_t)self->position.components.y.parts.units << 16) |
                 (self->position.components.x.parts.units & 0xffff);
    frameRight = frameLeft + 31;
    packet->z = self->position.components.z.parts.units & 0xffff;
    packet->uv0Clut = frameLeft | 0x3c388000;
    packet->uv1Tpage = frameRight | 0x2e8000;
    packet->uv2 = frameLeft | 0x9f00;
    packet->uv3 = frameRight | 0x9f00;
    packet->sizeAngle = data->size;
    packet->x3y3 = 0;
    g_nextEffectPacket += 10;
}
