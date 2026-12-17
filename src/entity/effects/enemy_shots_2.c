#include "angles.h"
#include "frame_counter.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "drill_bon.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "hit_record.h"
#include "map_piece.h"
#include "packet_tags.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "scene_objects.h"
#include "state_tables.h"
#include "world_units.h"
#include "wojigairon_trail_work.h"
#include "wojigairon_shot_collision.h"
#include "galgalfummi_bubble.h"
#include "gas_cloud_states.h"
#include "struct_copies.h"
#include "sound_names.h"
#include "position_math_functions.h"

/* 0x80106E74 */
CollisionShape g_galgalfummiBubbleCollisionShape = { -8, 8, -8, 8, -8, 8 };

/* 0x80100EE4 */
CollisionShape g_wojigaironShotCollisionShape = { -64, 64, -64, 64, -64, 64 };

/* 0x800FDC54 */
void GalgalfummiBubble_Init(SceneObject *self)
{
    int distanceXZ;
    EntityPosition target;
    GalgalfummiBubbleData *data = GALGALFUMMI_BUBBLE_DATA(self);
    CollisionShape **collisionShape = &self->collisionShape;

    target.x.value = g_playerEntity.position.components.x.value;
    target.y.value = g_playerEntity.position.components.y.value - WORLD_UNITS(128);
    target.z.value = g_playerEntity.position.components.z.value;
    distanceXZ = GetDistanceXZ(&target, &self->position.coordinates);
    data->distance = distanceXZ;
    data->hit.flags = 0;
    data->timer = 400;
    data->frame = 0;
    data->speed = self->velocity.z;
    data->spin = 0;
    *collisionShape = &g_galgalfummiBubbleCollisionShape;
    QueueFadingSpriteAtObject(self);
    self->state = 1;
}

/* 0x800F7F90 */
void WojigaironShot_InitImpactTrail(SceneObject *self)
{
    WojigaironTrailWork *work = WOJIGAIRON_TRAIL_WORK(self);
    signed char i;
    self->collisionShape = &g_wojigaironShotCollisionShape;
    work->initialTextureOffset = NEXT_RANDOM2() & 0x1f;
    work->width = (NEXT_RANDOM2() & 0x1f) + 32;
    i = 0;
    work->textureOffset = 0;
    self->acceleration.y = 192;
    work->age = 0;
    work->timeLeft = 60;
    do {
        work->points[i].position.x = self->position.coordinates.x.parts.units;
        work->points[i].position.y = self->position.coordinates.y.parts.units;
        work->points[i].position.z = self->position.coordinates.z.parts.units;
        work->points[i].heading = (short)i << 9;
        work->verticalSpeeds[i] = -768;
        work->forwardSpeeds[i] = -768;
        i++;
    } while (i < 8);
    self->state++;
}

/* 0x800EE008 */
void MatrixBatteryShell_FlyInArc(SceneObject *self)
{
    EntityPosition *position;
    MatrixBatteryShellData *data;
    uint32_t value;
    int mapHits;
    int distance;
    ShortVector point;
    EntityPosition target = {0}; /* original stack */

    self->rotation.roll += 64;
    self->velocity.y += self->acceleration.y;
    data = (MatrixBatteryShellData *)&self->data;
    MoveEntityLocal((EntityBody *)self, 0, self->velocity.y, self->velocity.z);
    if (self->variant != 3) {
        position = &self->position.coordinates;
        value = GetPitchTo(&self->previousPosition, position);
        self->rotation.pitch = (short)value + ANGLE_180;
        if (self->variant == 0 && data->warningPlayed == 0) {
            distance = GetDistanceXZ(&g_player.position.coordinates, position);
            if (distance < 6000) {
                target.x.parts.units = data->targetX;
                target.z.parts.units = data->targetZ;
                distance = GetDistanceXZ(&target, position);
                if ((distance << 4) / -self->velocity.z < 45) {
                    PlaySoundAlways(SOUND_MATRIX_BATTERY_SHELL_INCOMING);
                    data->warningPlayed = 1;
                }
            }
        }
    } else {
        if ((g_frameCounter & 3) == 0 && self->velocity.y < 0) {
            MatrixBatteryShell_SpawnSmokePuffAhead(self);
        }
    }
    value = TestEntityMapCollision(self);
    if ((int)value < 0) {
        QueueMapPieceHit(value, 0xff);
        mapHits = MatrixBatteryShell_MoveWithCollision(self);
        self->mapCollision = mapHits;
        ENTITY_START_STATE(self, 3);
        return;
    }
    data->hit.flags = 0;
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    point.x = self->position.components.x.parts.units;
    point.y = self->position.components.y.parts.units;
    point.z = self->position.components.z.parts.units;
    AddHitSphere(&point.x, &data->hit, (uint32_t)self->index << 24 | 0xc00020,
                 g_entityStats[0x14]->attackDamage | HIT_ATTACK);
}

/* 0x800F6584 */
void QueueSpriteAtObject(SceneObject *self)
{
    uint32_t *packet = g_nextEffectPacket;
    packet[1] = 0xf0008080;
    packet[3] = 0x22000000;
    packet[2] =
        (uint16_t)self->position.components.x.parts.units | ((uint32_t)self->position.components.y.parts.units << 16);
    packet[4] = (uint16_t)self->position.components.z.parts.units | 0x20000;
    packet[5] = (uint32_t)(((self->variant & 3) << 5) + 0x30) << 16;
    packet[0] = 0x4000;
    packet += 6;
    g_nextEffectPacket = packet;
}

/* 0x800FDFE0 */
void QueueFadingSpriteAtObject(SceneObject *self)
{
    GalgalfummiBubbleData *data = GALGALFUMMI_BUBBLE_DATA(self);
    int distance = data->distance;
    unsigned shade;
    ShortVector position;
    uint32_t *packet;
    if (distance < 1536)
        shade = 128;
    else if (distance < 3584)
        shade = 128 - ((distance - 1536) >> 4);
    else
        shade = 0;
    packet = g_nextEffectPacket;
    position.x = self->position.components.x.parts.units;
    position.y = self->position.components.y.parts.units;
    position.z = self->position.components.z.parts.units;
    packet[1] = shade | 0x2e000000 | shade << 8 | shade << 16;
    packet[2] = (unsigned)(uint16_t)position.x | ((unsigned)(uint16_t)position.y << 16);
    packet[3] = (unsigned)data->spin | 0x7dd3c000;
    packet[4] = (uint16_t)position.z;
    packet[5] = (data->spin + 0x1f) | 0x2ec000;
    packet[6] = 0x30;
    packet[7] = (unsigned)data->spin | 0xdf00;
    packet[8] = 0;
    packet[9] = (data->spin + 0x1f) | 0xdf00;
    packet += 10;
    g_nextEffectPacket = packet;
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
