#include "entity.h"
#include "effect_sprite.h"
#include "game_functions.h"
#include "flag_names.h"
#include "hit_record.h"
#include "game_macros.h"
#include "golbesh_status_spray.h"
#include "packet_tags.h"
#include "scene_objects.h"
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
