#include "collision_shape.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "scalar_types.h"
#include "effect_sprite.h"
#include "entity_allocators.h"
#include "flag_names.h"
#include "hit_record.h"
#include "lobbed_shot.h"
#include "packet_tags.h"
#include "scene_objects.h"
#include "struct_copies.h"
#include "effect_functions.h"
#include "entity_helpers.h"
#include "entity_views.h"
#include "scene_entity_functions.h"
#include "state_tables.h"
#include "weapon_functions.h"
#include "world_functions.h"

/* 0x800F43D4 */
void LobbedShot_Init(SceneObject *self)
{
    self->collisionShape = &g_lobbedShotCollisionShape;
    ZeroWordRange(&self->data, &self->data.words[7]);
    ENTITY_START_STATE(self, 1);
    if (self->spawn.values.spawnValue2 >= 0) {
        PlaySoundAt(self->spawn.values.spawnValue2, &self->position.coordinates);
    }
}

/* 0x800F4424 */
void LobbedShot_FlyAndHit(SceneObject *self)
{
    LobbedShotData *data = (LobbedShotData *)&self->data;
    PaddedShortVector position;
    PaddedShortVector previous;
    Model *explosion;
    EffectSprite *packet;
    TextureCorner *texture;
    int damage;
    int value;
    int u;
    int v;

    MoveEntityLocal((EntityBody *)self, 0, self->velocity.y, self->velocity.z);
    self->velocity.y += self->acceleration.y;
    damage = self->spawn.values.spawnValue;
    position.x = self->position.components.x.parts.units;
    position.y = self->position.components.y.parts.units;
    position.z = self->position.components.z.parts.units;
    value = TestEntityMapCollision((EntityBody *)self);
    if (value < 0 || (value & 0x20000000) != 0 || (data->hit.flags & HIT_TOUCH) != 0) {
        QueueMapPieceHit(value, damage);
        if ((self->variant & 0x80) == 0) {
            AllocateAuxRuntimeRecord(2, position.x, position.y, position.z);
        } else {
            explosion = CreateCommonModel();
            if (explosion != 0) {
                explosion->flags = 1;
                explosion->type = 7;
                explosion->spawnFlags |= 2;
                explosion->variant = 0;
                explosion->position.coordinates = self->position.coordinates;
                explosion->spawn.values.spawnValue = self->sizeGrowthData.blastSize;
                explosion->spawn.values.spawnValue2 = damage;
            }
        }
        RemoveObject(self);
        return;
    }
    previous.x = self->previousPosition.x.parts.units;
    previous.y = self->previousPosition.y.parts.units;
    previous.z = self->previousPosition.z.parts.units;
    data->hit.flags = 0;
    data->hit.x = previous.x;
    data->hit.z = previous.z;
    value = self->moveHeading - (self->moveHeading >> 2);
    value >>= 2;
    AddHitCapsule(&position.x, value, &previous.x, value, &data->hit, (uint32_t)self->index << 24 | 0x601000,
                  damage | HIT_ATTACK);
    texture = &g_lobbedShotTextureCorners[self->variant & 0xf];
    u = texture->u + data->textureU;
    v = texture->v;
    packet = (EffectSprite *)g_nextEffectPacket;
    packet->colorCode = 0x2c808080;
    packet->xy = (uint32_t)(uint16_t)self->position.components.y.parts.units << 16 |
                 (self->position.components.x.parts.units & 0xffff);
    packet->z = self->position.components.z.parts.units & 0xffff;
    packet->uv0Clut = g_lobbedShotPalettes[self->variant & 0xf] << 16 | v << 8 | u;
    packet->uv1Tpage = g_lobbedShotTexturePages[self->variant & 0xf] << 16 | v << 8 | (u + 0x1f);
    packet->uv2 = (v + 0x1f) << 8 | u;
    packet->uv3 = (v + 0x1f) << 8 | (u + 0x1f);
    packet->sizeAngle = self->moveHeading;
    packet->x3y3 = 0;
    g_nextEffectPacket = (uint32_t *)(packet + 1);
    data->textureU += 0x20;
    if (data->textureU >= 0xc0)
        data->textureU = 0;
}

extern SceneObjectFunc g_lobbedShotStates[];

/* 0x800F4358 */
void UpdateLobbedShot(SceneObject *self)
{
    self->previousPosition = self->position.coordinates;
    SCENE_OBJECT_DATA(self)->facing.previous = SCENE_OBJECT_DATA(self)->facing.current;
    self->wasAirborne = self->airborne;
    g_lobbedShotStates[self->state](self);
}
