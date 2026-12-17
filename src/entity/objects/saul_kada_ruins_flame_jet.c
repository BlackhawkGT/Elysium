#include "character_functions.h"
#include "common_unit_work.h"
#include "effect_sprite.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "hit_record.h"
#include "models_misc.h"
#include "object_functions.h"
#include "packet_tags.h"
#include "player_record.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "struct_copies.h"

/* 0x800F7F38 */
void UpdateSaulKadaRuinsFlameJet(Model *self)
{
    short center[3];
    FlameJetData *data = FLAME_JET_DATA(self);
    uint32_t *packet;
    uint32_t brightness;
    int texU;
    int texRight;
    int sphereFlags;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    switch (self->state) {
        case 0:
            ZeroWordRange(data, &self->data.words[3]);
            data->timer = 15;
            data->size = 48;
            data->fade = 128;
            self->velocity.z = -256;
            self->collisionShape = &g_saulKadaRuinsFlameJetCollisionShape;
            ENTITY_START_STATE(self, 1);
        case 1:
            MoveEntityByRotation((struct EntityBody *)self, 0, 0, self->velocity.z);
            data->size += 6;
            if (--data->timer == 0) {
                ENTITY_START_STATE(self, 2);
            }
            center[0] = self->position.components.x.parts.units;
            center[1] = self->position.components.y.parts.units;
            center[2] = self->position.components.z.parts.units;
            data->hit.x = self->previousPosition.x.parts.units;
            data->hit.z = self->previousPosition.z.parts.units;
            sphereFlags = (uint32_t)self->index << 24;
            AddHitSphere(center, &data->hit, (sphereFlags | HIT_CLASS_ENEMY_ATTACK) | ((data->size - 32) >> 2),
                         self->spawn.values.spawnValue | (HIT_ATTACK | HIT_FIRE));
            break;
        case 2:
            MoveEntityByRotation((struct EntityBody *)self, 0, 0, self->velocity.z);
            data->size += 6;
            data->fade -= 16;
            if (data->fade <= 0) {
                RemoveModel(self);
                return;
            }
            break;
    }
    packet = g_nextEffectPacket;
    brightness = data->fade & 0xff;
    texU = data->textureU;
    texRight = texU + 31;
    packet[1] = brightness | ((brightness << 16) | (brightness << 8)) | 0x2e000000;
    packet[2] = ((uint32_t)(uint16_t)self->position.components.y.parts.units << 16) |
                (self->position.components.x.parts.units & 0xffff);
    packet[4] = self->position.components.z.parts.units & 0xffff;
    packet[3] = texU | 0x7cd24000;
    packet[5] = texRight | 0x2f4000;
    packet[7] = texU | 0x5f00;
    packet[9] = texRight | 0x5f00;
    packet[6] = data->size;
    packet[8] = 0;
    g_nextEffectPacket += sizeof(EffectSprite) / sizeof(uint32_t);
    data->textureU = (data->textureU + 32) & 0xff;
}
