#include "entity.h"
#include "entity_animation_functions.h"
#include "entity_model_parts.h"
#include "entity_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "hit_record.h"
#include "models_misc.h"
#include "object_effect_records.h"
#include "packet_tags.h"
#include "scalar_types.h"
#include "scene_objects.h"
#include "sera_dash_orb_states.h"
#include "struct_copies.h"

/* 0x800F2174 */
void UpdateSeraDashOrb(SceneObject *self)
{
    uint32_t shade;
    g_seraDashOrbStates[self->state](self, (SeraDashOrbData *)&self->data);
    shade = (int)(int16_t)SERA_DASH_ORB_DATA(self)->glow >> 1;
    self->tint = shade | shade << 5 | shade << 10;
}

/* 0x800F24F4 */
EntityPosition GetSeraDashOrbPartPosition(SceneObject *self, SeraDashOrbData *data)
{
    EntityPosition position;
    PartPosition *partPosition = GetModelPartPosition(data->owner, 8);
    position.x.value = partPosition->x << 16;
    position.y.value = partPosition->y << 16;
    position.z.value = partPosition->z << 16;
    return position;
}

/* 0x800F21E0 */
void SeraDashOrb_Init(SceneObject *self, SeraDashOrbData *data)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    if (!AttachEntityModelDefault(self)) {
        RemoveObject(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE | ENTITY_NO_FOG;
    data->owner = self->spawn.owner;
    self->previousPosition = self->position.coordinates = GetSeraDashOrbPartPosition(self, data);
    self->rotation.pitch = 0;
    self->rotation.heading = data->owner->rotation.heading;
    self->rotation.roll = 0;
    SCENE_OBJECT_DATA(self)->velocity.xy = 0;
    SCENE_OBJECT_DATA(self)->velocity.tail.zAndTypeWork = 0;
    self->scale.x = 1024;
    self->scale.y = 1024;
    self->scale.z = 1024;
    self->entityCollision = 0;
    data->hit.flags = 0;
    data->glow = 0;
    data->unusedStartupWord = 0;
    SetSecondaryMotionModeBits(self, 1, 1);
    ++self->state;
}

/* 0x800F22D4 */
void SeraDashOrb_FollowPart(SceneObject *self, SeraDashOrbData *data)
{
    ShortVector position;

    self->previousPosition = self->position.coordinates;
    self->position.coordinates = GetSeraDashOrbPartPosition(self, data);
    self->rotation.heading = data->owner->rotation.heading;
    self->rotation.roll += 128;
    position.x = self->position.components.x.parts.units;
    position.y = self->position.components.y.parts.units;
    position.z = self->position.components.z.parts.units;
    data->hit.flags = 0;
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    AddHitSphere(&position.x, &data->hit, (uint32_t)self->index << 24 | HIT_CLASS_ENEMY_ATTACK | 0x60,
                 g_entityStats[data->owner->type]->shotDamage | HIT_ATTACK);
    self->airborne = 1;
    self->onEntity = 0;
    self->groundEntity = 0;
    if ((int16_t)data->glow < 16)
        ++data->glow;
    DrawSeraDashOrbGlow(self, data);
    if (data->owner->subPhase == 0)
        ++self->state;
}

/* 0x800F2568 */
void DrawSeraDashOrbGlow(SceneObject *self, SeraDashOrbData *data)
{
    uint32_t *packet;
    uint32_t color;
    PaddedShortVector position;
    packet = g_nextEffectPacket;
    color = (int16_t)data->glow << 3;
    color = color | (color << 8) | (color << 16);
    position.x = self->position.components.x.parts.units;
    position.y = 0;
    position.z = self->position.components.z.parts.units;
    packet[1] = color | 0xf8000000;
    packet[3] = 0x22000000;
    packet[2] = *(uint32_t *)&position.x;
    packet[4] = (uint16_t)position.z | 0x1020000;
    packet[5] = 0x1200180;
    packet[0] = ((g_frameCounter & 0x3f) << 16) | 0x200100f;
    packet[6] = 0x7c9120e0;
    packet[7] = 0x2f3fff;
    packet += 8;
    packet[1] = color | 0xf8000000;
    packet[3] = 0x22000000;
    packet[2] = *(uint32_t *)&position.x;
    packet[4] = (uint16_t)position.z | 0x1020000;
    packet[5] = 0xc00120;
    packet[0] = ((g_frameCounter & 0x3f) << 16) | 0x200100e;
    packet[6] = 0x7c9120e0;
    packet[7] = 0x2f3fff;
    packet += 8;
    g_nextEffectPacket = packet;
}

/* 0x800F242C */
void SeraDashOrb_CountDownAndRemove(SceneObject *self, SeraDashOrbData *data)
{
    EntityPosition *position;
    data->glow = (short)data->glow - 1;
    if ((short)data->glow != 0) {
        position = &self->position.coordinates;
        self->previousPosition = *position;
        *position = GetSeraDashOrbPartPosition(self, data);
        self->rotation.heading = data->owner->rotation.heading;
        self->rotation.roll += 128;
        self->airborne = 1;
        self->onEntity = 0;
        self->groundEntity = 0;
        DrawSeraDashOrbGlow(self, data);
        return;
    }
    RemoveObject(self);
}
