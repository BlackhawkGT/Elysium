#include "entity.h"
#include "flag_names.h"
#include "flame_spray.h"
#include "game_functions.h"
#include "game_macros.h"
#include "packet_tags.h"
#include "player.h"
#include "scene_objects.h"
#include "struct_copies.h"
#include "sound_names.h"

/* 0x800F4E48 */
void UpdateFlameSpray(SceneObject *self)
{
    EntityPosition *position;
    FlameData *data;
    ShortVector point;
    uint32_t *packet;
    int brightness;
    int frameLeft;
    uint32_t texturePage;
    int frameRight;
    uint32_t indexBits;
    int sphereFlags;
    data = (FlameData *)&self->data;
    position = &self->position.coordinates;
    self->previousPosition = *position;
    *(EntityFacing *)&self->previousRotation = *(EntityFacing *)&self->rotation;
    self->wasAirborne = self->airborne;
    switch (self->state) {
        case 0:
            ZeroWordRange(data, &self->data.words[7]);
            data->lifetime = (signed char)self->spawn.settings.spawnSetting4;
            data->size = self->moveHeading;
            data->fade = 128;
            self->velocity.y = 0;
            self->collisionShape = &g_flameSprayCollisionShape;
            if ((self->variant & 0x7f) == 0) {
                PlaySoundAt(SOUND_FLAME_SPRAY, position);
            }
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
                point.x = self->position.components.x.parts.units;
                point.y = self->position.components.y.parts.units;
                point.z = self->position.components.z.parts.units;
                data->hit.x = self->previousPosition.x.parts.units;
                data->hit.z = self->previousPosition.z.parts.units;
                indexBits = (uint32_t)self->index << 24;
                sphereFlags = ((data->size - 32) >> 2) | HIT_CLASS_ENEMY_ATTACK;
                AddHitSphere(&point.x, &data->hit, indexBits | sphereFlags,
                             ((self->variant & 0x80) ? HIT_WATER : HIT_FIRE) | self->spawn.values.spawnValue |
                                 HIT_ATTACK);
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
    brightness = data->fade & 0xff;
    brightness = brightness << 16 | brightness << 8 | brightness;
    frameLeft = data->frame;
    frameRight = frameLeft + 31;
    texturePage = ((self->variant & 0x80) ? 0x7dd1 : 0x7cd2) << 16;
    packet = g_nextEffectPacket;
    packet[1] = brightness | 0x2e000000;
    packet[2] =
        (uint16_t)self->position.components.y.parts.units << 16 | (self->position.components.x.parts.units & 0xffff);
    packet[4] = self->position.components.z.parts.units & 0xffff;
    packet[3] = texturePage | (frameLeft | 0x4000);
    packet[5] = frameRight | 0x2f4000;
    packet[7] = frameLeft | 0x5f00;
    packet[9] = frameRight | 0x5f00;
    packet[6] = data->size;
    packet[8] = 0;
    g_nextEffectPacket += 10;
    data->frame = (data->frame + 32) & 0xff;
}
