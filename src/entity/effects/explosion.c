#include "angles.h"
#include "audio_listener.h"
#include "callbacks_entity.h"
#include "colors.h"
#include "crusher_blast_work.h"
#include "drache_ships.h"
#include "drill_bon.h"
#include "effect_functions.h"
#include "effects_small.h"
#include "entity.h"
#include "explosion_work.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "menu_data.h"
#include "models_misc.h"
#include "packet_tags.h"
#include "pickup_geometry.h"
#include "pickup_tables.h"
#include "player_position_words.h"
#include "player_status_spark_work.h"
#include "player_status_trail_work.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_geometry_packets.h"
#include "sera.h"
#include "shield_arm_shield.h"
#include "shop_menu.h"
#include "sound_names.h"
#include "stage_data.h"
#include "weapon_functions.h"
#include "world_functions.h"

/* 0x800D1460 */
void QueueDroppedPickupGeometry(Model *self, DroppedPickupData *data)
{
    PickupGeometryPacket *packet;
    g_pulsingShapesEnd->settings =
        *(signed char *)&self->spawn.settings.spawnSetting | data->colorIndex << 8 | data->riseSpeed << 16;
    packet = (PickupGeometryPacket *)g_pulsingShapesEnd;
    packet->xy = (uint32_t)(uint16_t)self->position.components.x.parts.units |
                 (uint32_t)(self->position.components.y.parts.units + (short)data->bobOffset) << 16;
    packet->z = (uint16_t)self->position.components.z.parts.units;
    packet->angleAndHeight = DROPPED_PICKUP_GEOMETRY_DATA(data)->words.angleAndHeight;
    packet->unused = 0;
    g_pulsingShapesEnd = (PulsingShape *)(packet + 1);
}

/* 0x800D37B8 */
void Explosion_StartParticle(Model *self, ExplosionWork *data)
{
    int i;
    uint32_t random;
    i = 0;
    do {
        switch (data->framesLeft[i]) {
            case 0:
                data->framesLeft[i] = 6;
                random = NEXT_RANDOM2();
                data->angle[i] = (random & 3) + 4;
                random = NEXT_RANDOM2();
                data->size[i] = (random & 3) + 17;
                random = NEXT_RANDOM2();
                data->spread[i] = (random & 1) + 2;
                return;
        }
        i++;
    } while (i < 4);
}

/* 0x800D0FB4 */
void FloatPickupTowardPlayer(Model *self, DroppedPickupData *data)
{
    int16_t velocity;
    int hit;
    EntityBody *player;
    if (self->airborne) {
        self->velocity.y += 48;
        data->bobPhase = 0;
        data->bobOffset = 0;
    } else {
        data->bobPhase = (data->bobPhase + 1) & 63;
        data->bobOffset = (g_cosTable64[(int16_t)data->bobPhase] >> 8) - 8;
    }
    if ((uint16_t)(self->velocity.y | self->velocity.z)) {
        MoveEntityLocal((EntityBody *)self, self->velocity.x, self->velocity.y, self->velocity.z);
        PullPickupTowardPlayer(self, data);
        hit = 1;
    } else
        hit = PullPickupTowardPlayer(self, data);
    if (hit != 0 && TestEntityMapCollision(self) < 0 &&
        ReflectAnglesOnCollision(&self->rotation, MoveEntityWithMapCollision((EntityBody *)self))) {
        velocity = self->velocity.y;
        if ((velocity < 0 ? -velocity : velocity) > 64) {
            self->airborne = 1;
            self->velocity.y = -(self->velocity.y >> 1);
        } else {
            self->velocity.y = 0;
            self->airborne = 0;
        }
    }
    player = (EntityBody *)&g_player;
    if (GetEntityDistance((EntityBody *)self, player) < 160) {
        self->rotation.heading = (uint16_t)GetHeadingTo(&self->position.coordinates, &player->position.coordinates);
        self->velocity.z = 576;
    } else
        self->velocity.z = 0;
    {
        uint16_t height = data->height;
        uint8_t riseSpeed = *(uint8_t *)&data->riseSpeed;
        data->spinAngle = 0;
        height += 128;
        data->height = height - (signed char)riseSpeed * 16;
    }
}

/* 0x800D3880 */
void Explosion_DrawParticles(Model *self, ExplosionWork *data, int size)
{
    uint32_t *packet;
    int i;
    uint32_t v;
    int a;
    uint32_t halfColor;
    int b;
    packet = g_nextEffectPacket;
    for (i = 0; i < 4; i++) {
        a = data->framesLeft[i];
        if (a != 0) {
            v = ((uint32_t)a << 20) | ((uint32_t)a << 12) | ((uint32_t)a << 4);
            halfColor = v >> 1;
            packet[1] = halfColor | 0xf8000000;
            packet[3] = v | 0x22000000;
            packet[9] = v | 0xf8000000;
            packet[11] = halfColor | 0x22000000;
            packet[2] = packet[10] = (uint16_t)self->position.components.x.parts.units |
                                     (uint32_t)self->position.components.y.parts.units << 16;
            packet[4] = packet[12] = (uint16_t)self->position.components.z.parts.units | 0x1020000;
            a = (int32_t)((uint32_t)size * (uint32_t)(int32_t)data->size[i]) >> 2;
            packet[5] = packet[13] = (uint32_t)a << 16 | a;
            a = data->spread[i];
            b = data->angle[i] + a;
            packet[0] = (uint32_t)(b - a) | (uint32_t)b << 8 | (uint32_t)(g_frameCounter & 0x3f) << 16;
            packet[8] = (uint32_t)b | (uint32_t)(b + a) << 8 | (uint32_t)(g_frameCounter & 0x3f) << 16;
            packet[6] = ((uint16_t *)data->texture)[5] << 16 | 0x20e0;
            packet[14] = ((uint16_t *)data->texture)[5] << 16 | 0x3fe0;
            packet[7] = ((uint16_t *)data->texture)[4] << 16 | 0x3fff;
            packet[15] = ((uint16_t *)data->texture)[4] << 16 | 0x20ff;
            FIEffectPlacePair(packet, 8, 8 + 2 * i, data->framesLeft[i] == 6); /* frame interpolation */
            data->framesLeft[i]--;
            data->angle[i] += 3;
            packet += 16;
        }
    }
    g_nextEffectPacket = packet;
}

/* 0x800D3588 */
void DrawExplosion(Model *self, ExplosionWork *data, uint32_t size)
{
    uint32_t *packet;
    uint32_t brightness;
    uint32_t color;
    uint32_t e;
    uint32_t i;
    packet = g_nextEffectPacket;
    brightness = data->brightness;
    color = (brightness << 19) | (brightness << 11) | (brightness << 3);
    for (i = 0; i < 32; i += 4) {
        e = (i << 8) + 0x400;
        packet[1] = color | 0xf8000000;
        packet[3] = color | 0x22000000;
        packet[2] = *(uint16_t *)&self->position.components.x.parts.units |
                    (uint32_t)self->position.components.y.parts.units << 16;
        packet[4] = *(uint16_t *)&self->position.components.z.parts.units | 0x30000;
        packet[5] = (size << 18) | (size << 2);
        packet[0] = i | e | ((g_frameCounter & 0x3f) << 16) | 0x02000000;
        FIEffectPlace(packet, i >> 2, 0); /* frame interpolation */
        if (i < 16) {
            packet[6] = ((uint16_t *)data->texture)[3] << 16 | 0x2000 | (i * 8 + 0x60);
            packet[7] = ((uint16_t *)data->texture)[2] << 16 | 0x3f00 | (i * 8 + 0x7f);
        } else {
            packet[6] = ((uint16_t *)data->texture)[3] << 16 | 0x3f00 | ((0x1c - i) * 8 + 0x60);
            packet[7] = ((uint16_t *)data->texture)[2] << 16 | 0x2000 | ((0x1c - i) * 8 + 0x7f);
        }
        packet += 8;
    }
    packet[1] = ((brightness << 19 | brightness << 9 | brightness << 3) & *(uint32_t *)data->texture) | 0xf0000000;
    packet[3] = 0x22000000;
    packet[2] =
        *(uint16_t *)&self->position.components.x.parts.units | (uint32_t)self->position.components.y.parts.units << 16;
    packet[4] = *(uint16_t *)&self->position.components.z.parts.units | 0x20000;
    packet[5] = size * 0x50000 | size * 4;
    packet[0] = 0x4000;
    packet[7] = ((brightness << 19 | brightness << 10 | brightness << 3) & *(uint32_t *)data->texture) | 0xf0000000;
    packet[9] = brightness << 19 | 0x22000000 | brightness << 10 | brightness << 3;
    packet[8] =
        *(uint16_t *)&self->position.components.x.parts.units | (uint32_t)self->position.components.y.parts.units << 16;
    packet[10] = *(uint16_t *)&self->position.components.z.parts.units | 0x20000;
    packet[11] = size << 18;
    packet[6] = 0x4000;
    packet += 12;
    g_nextEffectPacket = packet;
}

/* 0x800D31E0 */
void Explosion_GrowAndDealDamage(Model *self, ExplosionWork *data)
{
    int targets, timeLeft, size, radius, collisionGroup, damage, hit;
    EntityPosition *position;
    EntityPosition point;
    PaddedShortVector center;
    timeLeft = data->brightness;
    if (timeLeft != 0) {
        size = ((uint16_t)self->spawn.values.spawnValue * (16 - timeLeft)) >> 3;
        radius = size >> 2;
        DrawExplosion(self, data, radius);
        if (self->variant & 1) {
            if (!(NEXT_RANDOM2() & 1) && data->brightness > 4)
                Explosion_StartParticle(self, data);
            Explosion_DrawParticles(self, data, radius);
        }
        data->brightness--;
        radius <<= 1;
        self->collisionShape->minX = self->collisionShape->minY = self->collisionShape->minZ = -radius;
        self->collisionShape->maxX = self->collisionShape->maxY = self->collisionShape->maxZ = radius;
        collisionGroup = GetEntityCollisionGroup(self->index);
        damage = (uint16_t)self->spawn.values.spawnValue2 >> 6;
        if (damage == 0)
            damage = 1;
        position = &self->position.coordinates;
        hit = TestLineMapCollision(position, position, self->collisionShape, collisionGroup);
        if (hit < 0)
            QueueMapPieceHit(hit, damage);
        point = *position;
        point.x.value = position->x.value - (radius << 15);
        hit = TestLineMapCollision(&point, position, self->collisionShape, collisionGroup);
        if (hit < 0)
            QueueMapPieceHit(hit, damage);
        point.x.value = position->x.value + (radius << 15);
        hit = TestLineMapCollision(&point, position, self->collisionShape, collisionGroup);
        if (hit < 0)
            QueueMapPieceHit(hit, damage);
        point.x.value = position->x.value;
        point.y.value = self->position.components.y.value - (radius << 15);
        hit = TestLineMapCollision(&point, position, self->collisionShape, collisionGroup);
        if (hit < 0)
            QueueMapPieceHit(hit, damage);
        point.y.value = self->position.components.y.value + (radius << 15);
        hit = TestLineMapCollision(&point, position, self->collisionShape, collisionGroup);
        if (hit < 0)
            QueueMapPieceHit(hit, damage);
        point.y.value = self->position.components.y.value;
        point.z.value = self->position.components.z.value - (radius << 15);
        hit = TestLineMapCollision(&point, position, self->collisionShape, collisionGroup);
        if (hit < 0)
            QueueMapPieceHit(hit, damage);
        point.z.value = self->position.components.z.value + (radius << 15);
        hit = TestLineMapCollision(&point, position, self->collisionShape, collisionGroup);
        if (hit < 0)
            QueueMapPieceHit(hit, damage);
        targets = self->spawnFlags & 3;
        if (targets != 0) {
            if (targets == 3) {
                hit = 0xc00000;
                damage = HIT_BODY | HIT_FROM_PLAYER;
            } else if (targets & 1) {
                hit = 0x200000;
                damage = HIT_FROM_PLAYER;
            } else {
                hit = 0x600000;
                damage = HIT_BODY;
            }
            center.x = self->position.components.x.parts.units;
            center.y = self->position.components.y.parts.units;
            center.z = self->position.components.z.parts.units;
            AddHitSphere(&center.x, HIT_RECORD_DATA(self),
                         (uint32_t)self->index << 24 | hit | HIT_NO_LOCK_ON | (size >> 2),
                         damage | (uint16_t)self->spawn.values.spawnValue2);
            HIT_RECORD_DATA(self)->flags = 0;
            HIT_RECORD_DATA(self)->x = self->position.components.x.parts.units;
            HIT_RECORD_DATA(self)->z = self->position.components.z.parts.units;
        }
    } else {
        RemoveModel(self);
    }
}
