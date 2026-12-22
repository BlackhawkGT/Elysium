#include "entity.h"
#include "entity_views.h"
#include "flag_names.h"
#include "game_functions.h"
#include "gas_cloud_states.h"
#include "packet_tags.h"
#include "position_math_functions.h"
#include "sound_names.h"
#include "stage_data.h"

/* 0x800FD2F8 */
void UpdateGasCloud(SceneObject *self)
{
    if (!g_gasCloudStates[self->state](self, (GasCloudData *)&self->data)) {
        if (TestEntityMapCollision((EntityBody *)self) < 0)
            MoveEntityWithMapCollision((EntityBody *)self);
    } else
        RemoveObject(self);
}

/* 0x800F285C */
int GasCloud_DriftAndSpread(SceneObject *self, GasCloudData *data)
{
    int frameU;
    int frameV;
    int lifetime;
    int color;
    int dimColor;
    int size;
    short age;
    uint32_t *packet;
    PaddedShortVector position;

    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    if (self->step == 0) {
        age = data->age;
        frameU = (age & 3) * 0x30;
        frameV = ((age >> 2) & 1) * 0x30;
        if (age > 2) {
            self->step++;
        }
    } else {
        if (data->age & 1) {
            frameU = 0x90;
            frameV = 0;
        } else {
            frameU = 0;
            frameV = 0x30;
        }
    }
    lifetime = (uint16_t)self->spawn.values.spawnValue;
    color = ((lifetime - data->age) * 0xc0) / lifetime;
    dimColor = (color * 3) >> 2;
    color |= color << 16 | color << 8;
    dimColor |= dimColor << 16 | dimColor << 8;
    size = (data->age * 384) / lifetime + 16;
    if (data->age < lifetime) {
        self->velocity.z += 16;
        if (self->velocity.z > 0) {
            self->velocity.x = 0;
        }
        MovePositionByRotation(&self->position.coordinates, &self->rotation, 0, 0, self->velocity.z);
        packet = g_nextEffectPacket;
        packet[1] = color | 0x2e000000;
        packet[11] = dimColor | 0x2e000000;
        packet[2] = packet[12] =
            (uint16_t)self->position.components.x.parts.units | self->position.components.y.parts.units << 16;
        packet[4] = packet[14] = self->position.components.z.parts.units;
        packet[3] = frameV << 8 | GAS_CLOUD_PALETTE_BITS << 8 | frameU;
        packet[5] = frameV << 8 | 0x2e0000 | (frameU + 0x2f);
        packet[13] = frameV << 8 | EFFECT_SPRITE_PALETTE_BITS << 8 | frameU;
        packet[15] = frameV << 8 | 0x4e0000 | (frameU + 0x2f);
        packet[7] = packet[17] = (frameV + 0x2f) << 8 | frameU;
        packet[9] = packet[19] = (frameV + 0x2f) << 8 | (frameU + 0x2f);
        packet[6] = packet[16] = (((uint16_t)self->spawn.values.spawnValue * 64) & 0xfff) << 16 | size;
        packet[8] = packet[18] = 0;
        g_nextEffectPacket = packet + 20;
        position.x = self->position.components.x.parts.units;
        position.y = self->position.components.y.parts.units;
        position.z = self->position.components.z.parts.units;
        AddHitSphere(&position.x, &data->hit, self->index << 24 | HIT_CLASS_ENEMY_ATTACK | size >> 3,
                     HIT_ATTACK | HIT_ELECTRIC);
        data->hit.flags = 0;
        data->hit.x = self->previousPosition.x.parts.units;
        data->hit.z = self->previousPosition.z.parts.units;
        self->airborne = 1;
        self->onEntity = 0;
        self->groundEntity = 0;
        data->age++;
        return 0;
    }
    return 1;
}

/* 0x800FD36C */
int GasCloud_Init(SceneObject *self, GasCloudData *data)
{
    self->velocity.z = -512;
    self->flags &= ~ENTITY_VISIBLE;
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    SCENE_OBJECT_DATA(self)->velocity.xy = 0;
    self->velocity.z = -512;
    *(NeighborPosition *)&self->previousPosition = *(NeighborPosition *)&self->position;
    MovePositionByRotation(&self->previousPosition, &self->rotation, 0, 0, -self->velocity.z * 2);
    self->collisionShape = &g_gasCloudCollisionShape;
    self->entityCollision = 0;
    PlaySoundAt(SOUND_GAS_CLOUD, &self->position.coordinates);
    data->hit.flags = 0;
    data->age = 0;
    ++self->state;
    return 0;
}
