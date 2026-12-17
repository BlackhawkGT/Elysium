#include "frame_counter.h"
#include "ps1_libc.h"
#include "callbacks.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "menu_data.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "scalar_types.h"
#include "scene_functions.h"
#include "stage_data.h"
#include "wrapped_weapon_updates.h"
#include "drache_ships.h"
#include "hit_record.h"
#include "sera.h"
#include "weapon_functions.h"
#include "game_records.h"
#include "player_views.h"
#include "position_math_functions.h"
#include "struct_copies.h"
#include "spread_buster_shot.h"
#include "random.h"
#include "packet_tags.h"
#include "effect_sprite.h"
#include "electric_ball.h"
#include "weapon_shot_hit_spheres.h"
#include "sound_names.h"
#include "entity_allocators.h"

/* 0x8010A278 */
void AquaBlasterSpray_SprayWhileHeld(Effect *self, struct AquaBlasterSprayData *data,
                                     struct AquaBlasterTrailData *trail)
{
    Player *player = &g_player;
    int cost;
    self->position.components.x.value = 0;
    self->position.components.y.value = 0;
    self->position.components.z.value = 0;
    if ((player->buttonsHeld & player->specialWeaponButton) != 0 &&
        (player->weaponFireFlags & PLAYER_FIRING_SPECIAL) != 0) {
        cost = player->specialWeaponShotCost;
        player->specialWeaponEnergy -= cost;
        if (player->specialWeaponEnergy < cost) {
            player->weaponFireFlags &= ~(PLAYER_SPECIAL_WEAPON_READY | PLAYER_QUEUED_SHOTS);
        } else {
            trail->origin.x = player->partPositions[4].x >> g_mapScaleShift;
            trail->origin.y = player->partPositions[4].y >> g_mapScaleShift;
            trail->origin.z = player->partPositions[4].z >> g_mapScaleShift;
            player->specialWeaponFiring = 1;
            UpdatePlayerWeaponTrailHits(self, data, trail);
            if (--data->trailTimer == 0) {
                PlaySoundAtPlayer(SOUND_AQUA_BLASTER_SPRAY);
                data->trailTimer = 20;
            }
            return;
        }
    }
    UpdatePlayerWeaponTrailHits(self, data, trail);
    PlaySoundAtPlayer(SOUND_AQUA_BLASTER_STOP);
    self->state++;
}

/* 0x8010A520 */
void AddUnitHitSphereScaled(Effect *self, PlayerWeaponData *data)
{
    ShortVector center;
    center.x = self->position.components.x.parts.units;
    center.y = self->position.components.y.parts.units;
    center.z = self->position.components.z.parts.units;
    AddHitSphere(&center.x, &self->hit, (uint32_t)self->index << 24 | HIT_RECORD_CONTACT_POINT | 0x200008,
                 (data->attack << 2) | HIT_FROM_PLAYER);
    self->hit.flags = 0;
    self->hit.x = self->previousPosition.x.parts.units;
    self->hit.z = self->previousPosition.z.parts.units;
}

/* 0x8010A490 */
int SpreadBusterShot_Fly(Effect *self, PlayerWeaponData *data)
{
    int mapHit;
    int i;
    if ((self->hit.flags & (HIT_BODY | HIT_ARMOR)) != 0) {
        self->position.components.x.value =
            (self->position.components.x.value >> 1) + (self->previousPosition.x.value >> 1);
        self->position.components.y.value =
            (self->position.components.y.value >> 1) + (self->previousPosition.y.value >> 1);
        self->position.components.z.value =
            (self->position.components.z.value >> 1) + (self->previousPosition.z.value >> 1);
        return 1;
    }
    if (self->entityCollision != 0) {
        return 2;
    }
    self->previousPosition = self->position.coordinates;
    EFFECT_DATA(self)->facing.previous = EFFECT_DATA(self)->facing.current;
    if (--data->range != 0) {
        for (i = 0; i < 2; i++) {
            MovePositionByRotation(&self->position.coordinates, &self->rotation, self->velocity.x, 0, self->velocity.z);
            mapHit = TestEntityMapCollision(self);
            if (mapHit < 0) {
                QueueMapPieceHit(mapHit, data->attack);
                MoveEntityWithMapCollision((EntityBody *)self);
                return 2;
            }
        }
        self->airborne = 1;
        self->onEntity = 0;
        self->groundEntity = 0;
        AddDoubleGlowSprites(self, data);
        return 0;
    }
    return 3;
}

/* 0x8010A608 */
void UpdatePlayerWeaponTrailHits(Effect *self, struct AquaBlasterSprayData *data, struct AquaBlasterTrailData *trail)
{
    Player *player = &g_player;
    uint32_t *packet;
    EntityPosition pointPosition;
    EntityPosition hand;
    PaddedShortVector point;
    EntityRotation nextAngles;
    EntityRotation angles;
    int collisionGroup;
    int i;
    int j;
    uint32_t hit;
    Unit *spark;
    uint16_t texU;
    uint16_t texRight;
    EffectSprite *flame;
    EffectPacket *glow;

    packet = g_nextEffectPacket;
    if (data->trailLength < 16) {
        data->trailLength++;
    }
    hand.x.value = player->partPositions[4].x * 0x10000;
    nextAngles.roll = 0;
    angles.roll = 0;
    hand.y.value = player->partPositions[4].y * 0x10000;
    hand.z.value = player->partPositions[4].z * 0x10000;
    collisionGroup = GetEntityCollisionGroup(self->index);
    for (i = 0; i < data->trailLength; i++) {
        if (i != 0) {
            nextAngles.pitch = trail->pitch[i];
            nextAngles.heading = trail->heading[i];
            self->velocity.y += i << 2;
            self->velocity.z -= i << 4;
            MoveShortPositionByRotation(&point.x, &angles, 0, 0, self->velocity.z);
            point.y += self->velocity.y >> 4;
            data->points[i] = point;
            trail->pitch[i] = angles.pitch;
            trail->heading[i] = angles.heading;
            pointPosition.x.value = data->points[i].x * 0x10000;
            pointPosition.y.value = data->points[i].y * 0x10000;
            pointPosition.z.value = data->points[i].z * 0x10000;
            *(uint32_t *)&angles = *(uint32_t *)&nextAngles;
            hit = trail->hits[i].flags & (HIT_BODY | HIT_ARMOR);
            if (hit != 0 || TestLineMapCollision(&pointPosition, &hand, self->collisionShape, collisionGroup) < 0) {
                spark = CreateCommonUnit();
                if (spark != 0) {
                    spark->flags = 3;
                    spark->type = 0;
                    spark->variant = 9;
                    spark->position.x = (((NEXT_RANDOM2() & 0x3f) - 32) * (i + 1) >> 3) + data->points[i].x;
                    spark->position.y = (((NEXT_RANDOM2() & 0x3f) - 32) * (i + 1) >> 3) + data->points[i].y;
                    spark->position.z = (((NEXT_RANDOM2() & 0x3f) - 32) * (i + 1) >> 3) + data->points[i].z;
                    spark->spawn.values.spawnValue = i * 6 + 12;
                }
                if (hit != 0) {
                    data->trailLength = i;
                } else {
                    data->trailLength = i - 1;
                }
                for (j = i; j < 16; j++) {
                    trail->hits[j].flags = 0;
                }
                break;
            }
        } else {
            point = trail->origin;
            memcpy(&angles, &player->rotation, sizeof(uint32_t));
            self->velocity.y = -64;
            self->velocity.z = -288;
            MoveShortPositionByRotation(&point.x, &angles, 0, 0, -288);
            point.y += self->velocity.y >> 4;
            data->points[0] = point;
            trail->pitch[0] = angles.pitch;
            trail->heading[0] = angles.heading;
        }
        if (i >= data->age) {
            flame = (EffectSprite *)packet;
            FIEffectPlace(flame, i, 0); /* frame interpolation */
            flame->colorCode = 0x2e404030 - i * 0x40403;
            flame->sizeAngle = i * 10;
            texU = ((g_frameCounter + i) & 3) << 5;
            flame->xy = *(uint32_t *)&point;
            flame->z = *(uint16_t *)&point.z;
            texRight = texU + 0x1f;
            flame->uv0Clut = texU | 0x7c12e000;
            flame->x3y3 = 0;
            flame->uv1Tpage = texRight | 0x2fe000;
            flame->uv2 = texU | 0xff00;
            flame->uv3 = texRight | 0xff00;
            packet += 10;
            glow = (EffectPacket *)packet;
            FIEffectPlace(glow, i, 0); /* frame interpolation */
            glow->c = 0xf0c0c0b0 - i * 0xc0c0b;
            glow->xy = *(uint32_t *)&point;
            glow->mode = 0x22000000;
            glow->z = *(uint16_t *)&point.z | 0x20000;
            glow->tex = (i * 6 + 12) << 16;
            glow->tag = 0x4000;
            packet += 6;
            AddHitSphere(&point.x, &trail->hits[i],
                         ((uint32_t)self->index << 24) | HIT_CLASS_PLAYER_ATTACK | ((i * 6 + 12) >> 2),
                         data->attack | HIT_WATER);
            trail->hits[i].flags = 0;
            trail->hits[i].x = player->partPositions[4].x;
            trail->hits[i].z = player->partPositions[4].z;
        }
    }
    g_nextEffectPacket = packet;
}
