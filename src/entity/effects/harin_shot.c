#include "boss_functions.h"
#include "collision_shape.h"
#include "effect_functions.h"
#include "effect_sprite.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_views.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "harin_shot.h"
#include "hit_record.h"
#include "items.h"
#include "klaymoor_ring_points.h"
#include "main_resource_table_flags.h"
#include "packet_tags.h"
#include "player_record.h"
#include "scalar_types.h"
#include "scene_objects.h"
#include "sound_names.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"

/* 0x800F60C4 */
void HarinShot_Init(SceneObject *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    HarinShotData *data = HARIN_SHOT_DATA(self);
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    self->collisionShape = &g_harinShotCollisionShapes[self->variant];
    self->velocity.y = 0;
    ZeroWordRange(&self->data.words[1], &self->data.words[7]);
    data->hit.x = self->position.components.x.parts.units;
    data->hit.z = self->position.components.z.parts.units;
    ENTITY_START_STATE(self, 1);
}

extern SceneObjectFunc g_harinShotVariants[];

/* 0x800F614C */
void HarinShot_RunVariant(SceneObject *self)
{
    HarinShotData *data = HARIN_SHOT_DATA(self);
    g_harinShotVariants[self->variant](self);
    data->hit.flags = 0;
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
}

/* 0x800F61B4 */
void HarinShot_FallUntilImpact(SceneObject *self)
{
    HarinShotData *data = HARIN_SHOT_DATA(self);
    SceneObject *impact;
    short center[4];
    EntityPosition *position;
    self->velocity.y += 64;
    self->position.components.y.value += self->velocity.y * 4096;
    if (TestEntityMapCollision(self) < 0 &&
        (MoveEntityWithMapCollision((EntityBody *)self) & (COLLISION_FLOOR | COLLISION_CEILING)) != 0) {
        ENTITY_START_STATE(self, 2);
        impact = CreateStageObject();
        if (impact == 0) {
            return;
        }
        impact->flags = 1;
        impact->spawnFlags |= 2;
        impact->type = 3;
        impact->variant = 0xe;
        impact->statsRow = 0;
        position = &self->position.coordinates;
        impact->position.coordinates = *position;
        impact->spawn.settings.spawnSetting = 1;
        impact->spawn.settings.spawnSetting2 = 0;
        PlaySoundAt(SOUND_HARIN_SHOT_IMPACT, position);
        return;
    }
    center[0] = self->position.components.x.parts.units;
    center[1] = self->position.components.y.parts.units;
    center[2] = self->position.components.z.parts.units;
    AddHitSphere(center, &data->hit, (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | 0x40000f),
                 g_entityStats[0x7f]->hitRadiusData.hitRadius | (HIT_NO_DANGER_WARNING | HIT_ATTACK));
    HarinShot_QueueOpaqueQuad(self);
}

/* 0x800F6958 */
void QueueTexturedQuadAtObject(SceneObject *object)
{
    uint16_t *data = object->data.halves;
    EffectSprite *packet;
    uint32_t left;
    uint32_t right;
    left = data[8];
    packet = (EffectSprite *)g_nextEffectPacket;
    right = left + 0x1f;
    packet->colorCode = 0x2e808080;
    packet->xy = ((uint32_t)object->position.components.y.parts.units << 16) |
                 (object->position.components.x.parts.units & 0xffff);
    packet->z = object->position.components.z.parts.units & 0xffff;
    packet->uv0Clut = ((uint32_t)data[11] << 16) | (0xc000U | left);
    packet->uv1Tpage = right | 0x2ec000;
    packet->uv2 = left | 0xdf00;
    packet->uv3 = right | 0xdf00;
    packet->sizeAngle = 60;
    packet->x3y3 = 0;
    g_nextEffectPacket += 10;
}

/* 0x800F67DC */
void PlayQuadFramesThenAdvance(SceneObject *object)
{
    int16_t *data = object->data.halves;
    switch (object->variant) {
        case 0:
            object->state++;
            break;
        case 1:
        case 2:
            if (object->step == 0) {
                object->step++;
                data[2] = 7;
            }
            data[2]--;
            if (data[2] == 0) {
                object->state++;
            }
            data[8] += 0x20;
            QueueTexturedQuadAtObject(object);
            break;
    }
}

extern SceneObjectFunc g_harinShotStates[];

/* 0x800F6050 */
void UpdateHarinShot(SceneObject *self)
{
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    g_harinShotStates[self->state](self);
}

/* 0x800F68A4 */
void HarinShot_QueueOpaqueQuad(SceneObject *self)
{
    uint16_t *data;
    EffectSprite *packet;
    uint32_t frameU;
    uint32_t frameRight;
    uint32_t z;
    uint32_t x;
    data = (uint16_t *)&self->data;
    packet = (EffectSprite *)g_nextEffectPacket;
    frameU = data[8];
    packet->colorCode = 0x2c808080;
    x = self->position.components.x.parts.units & 0xffff;
    frameRight = frameU + 0x1f;
    packet->xy = (uint32_t)self->position.components.y.parts.units << 16 | x;
    z = self->position.components.z.parts.units & 0xffff;
    packet->z = z;
    packet->uv0Clut = frameU | 0x7c908000;
    packet->uv1Tpage = frameRight | 0x2f8000;
    packet->uv2 = frameU | 0x9f00;
    packet->uv3 = frameRight | 0x9f00;
    packet->sizeAngle = 60;
    packet->x3y3 = 0;
    data[8] += 0x20;
    if (data[8] >= 0xc0) {
        data[8] = 0;
    }
    g_nextEffectPacket += 10;
}
