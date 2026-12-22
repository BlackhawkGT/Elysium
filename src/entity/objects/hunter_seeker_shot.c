#include "angles.h"
#include "callbacks_entity.h"
#include "drache_ships.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "hit_record.h"
#include "hunter_seeker_updates.h"
#include "libgpu.h"
#include "libgte.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "packet_tags.h"
#include "player.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_views.h"
#include "position_math_functions.h"
#include "random.h"
#include "rotating_ice_blade_functions.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scaled_sprite.h"
#include "sera.h"
#include "sky_effects.h"
#include "sound_names.h"
#include "stage_data.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "weapon_shot_hit_spheres.h"
#include "world_map_marker_data.h"
#include "wrapped_weapon_updates.h"
#include <INLINE_C.H>

/* 0x8010A73C */
uint32_t HunterSeekerShot_Launch(Model *self, PlayerWeaponData *data)
{
    Player *player = &g_player;
    int weaponAttack;
    uint32_t mapHit;
    self->flags &= ~ENTITY_VISIBLE;
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    data->work.hit.flags = 0;
    self->previousPosition.x.value = self->position.components.x.value;
    self->previousPosition.y.value = self->position.components.y.value;
    *(uint32_t *)&self->velocity = 0;
    self->velocity.z = -1024;
    self->previousPosition.z.value = self->position.components.z.value;
    MovePositionByRotation(&self->previousPosition, &self->rotation, 0, 0, -self->velocity.z * 2);
    data->range = 0x20;
    weaponAttack = GetWeaponAttack(player, player->equippedSpecialWeapon);
    data->attack = weaponAttack;
    data->level = (signed char)player->weaponLevels[player->equippedSpecialWeapon][0];
    self->collisionShape = &g_hunterSeekerShotCollisionShape;
    self->entityCollision = 0;
    AddScaledSprite((EntityBody *)self, data, 1);
    PlaySoundAt(SOUND_BUSTER_SHOT, &self->position.coordinates);
    self->state++;
    mapHit = TestEntityMapCollision(self);
    if ((int)mapHit < 0) {
        QueueMapPieceHit(mapHit, data->attack);
        MoveEntityWithMapCollision((struct EntityBody *)self);
        return 2;
    }
    return 0;
}

/* 0x8010B1B8 */
CollisionShape g_hunterSeekerShotCollisionShape = { -16, 16, -8, 8, -16, 16 };

/* 0x8010A634 */
void UpdateHunterSeekerShot(Model *self)
{
    PlayerWeaponData *data;
    int result;
    data = (PlayerWeaponData *)&self->matrix;
    result = (int)g_hunterSeekerShotStates[self->state](self, data);
    switch (result) {
        case 0:
            QueueCollisionBody(self);
            HunterSeekerShot_AddHitSphere(self, data);
            return;
        case 1:
            SpawnAnimatedSpriteAtEntity((struct EntityBody *)self, data, 0);
            self->state++;
            return;
        case 2:
            SpawnColorBurstAtEntity((struct EntityBody *)self, data, 0);
            HunterSeekerShot_AddHitSphere(self, data);
            self->state++;
            return;
        case 3:
            SpawnColorBurstAtEntity((struct EntityBody *)self, data, 1);
            self->state++;
    }
}

/* 0x8010AEF8 */
void HunterSeekerShot_AddHitSphere(Model *self, PlayerWeaponData *data)
{
    ShortVector center;
    int hitClass;
    center.x = self->position.components.x.parts.units;
    center.y = self->position.components.y.parts.units;
    center.z = self->position.components.z.parts.units;
    hitClass = HIT_CLASS_PLAYER_ATTACK | HIT_RECORD_CONTACT_POINT;
    AddHitSphere(&center.x, &data->work.hit,
                 (uint32_t)self->index << 24 | ((int)((uint32_t)data->level * 8 + 0x20) >> 2 | hitClass),
                 data->attack | HIT_FROM_PLAYER);
    data->work.hit.flags = 0;
    data->work.hit.x = self->previousPosition.x.parts.units;
    data->work.hit.z = self->previousPosition.z.parts.units;
}

/* 0x8010AED8 */
uint32_t HunterSeekerShot_Despawn(Model *self, PlayerWeaponData *unusedData)
{
    RemoveModel(self);
    return 0xffffffff;
}

/* 0x8010B1B4 */
signed char g_hunterSeekerShotSizes[4] = { 4, 7, 10, 13 };

/* 0x8010A878 */
uint32_t HunterSeekerShot_FlyAndDraw(Model *self, PlayerWeaponData *data)
{
    int viewPosition[4];
    PaddedShortVector points[6];
    MapPoint screen[7];
    TexturePageAndGouraudTriangleBlock *packet;
    uint32_t *layer;
    int mapHit;
    int size;
    int i;
    if (data->work.hit.flags & HIT_BODY) {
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
    SAVE_PREVIOUS_FACING(self);
    if (--data->range != 0) {
        for (i = 0; i < 2; i++) {
            MovePositionByRotation(&self->position.coordinates, &self->rotation, 0, 0, self->velocity.z);
            points[i].x = self->position.components.x.parts.units;
            points[i].y = self->position.components.y.parts.units;
            points[i].z = self->position.components.z.parts.units;
            mapHit = TestEntityMapCollision((EntityBody *)self);
            if (mapHit < 0) {
                QueueMapPieceHit(mapHit, data->attack);
                MoveEntityWithMapCollision((EntityBody *)self);
                return 2;
            }
        }
        gte_SetRotMatrix(&g_viewMatrix);
        gte_SetTransMatrix(&g_viewMatrix);
        packet = (TexturePageAndGouraudTriangleBlock *)g_nextPacket;
        size = g_hunterSeekerShotSizes[data->level];
        points[2].z = (size * g_sinCosPairs[self->rotation.pitch & ANGLE_MASK][0]) >> 12;
        points[2].y = (size * g_sinCosPairs[self->rotation.pitch & ANGLE_MASK][1]) >> 12;
        points[2].x = (points[2].z * g_sinCosPairs[self->rotation.heading & ANGLE_MASK][0]) >> 12;
        points[2].z = (points[2].z * g_sinCosPairs[self->rotation.heading & ANGLE_MASK][1]) >> 12;
        points[3].x = (size * g_sinCosPairs[(self->rotation.heading + ANGLE_90) & ANGLE_MASK][0]) >> 12;
        points[3].z = (size * g_sinCosPairs[(self->rotation.heading + ANGLE_90) & ANGLE_MASK][1]) >> 12;
        points[3].y = 0;
        points[4].x = (points[0].x + points[1].x) >> 1;
        points[4].y = (points[0].y + points[1].y) >> 1;
        points[4].z = (points[0].z + points[1].z) >> 1;
        points[5].x = points[0].x - points[1].x;
        points[5].x += points[5].x;
        points[5].y = points[0].y - points[1].y;
        points[5].y += points[5].y;
        points[5].z = points[0].z - points[1].z;
        points[5].z += points[5].z;
        points[0].x = points[4].x + points[5].x;
        points[0].y = points[4].y + points[5].y;
        points[0].z = points[4].z + points[5].z;
        points[1].x = points[4].x - points[5].x;
        points[1].y = points[4].y - points[5].y;
        points[1].z = points[4].z - points[5].z;
        gte_ldv0(&points[0]);
        gte_rt();
        gte_stlvnl(viewPosition);
        if (viewPosition[2] > g_pointDrawDistance * 4 || viewPosition[2] < 48) {
            return 0;
        }
        gte_rtps();
        gte_stsxy(&screen[0]);
        gte_ldv0(&points[1]);
        gte_rtps();
        gte_stsxy(&screen[1]);
        points[5].x = points[4].x + points[2].x;
        points[5].y = points[4].y + points[2].y;
        points[5].z = points[4].z + points[2].z;
        gte_ldv0(&points[5]);
        gte_rtps();
        gte_stsxy(&screen[2]);
        points[5].x = points[4].x + points[3].x;
        points[5].y = points[4].y + points[3].y;
        points[5].z = points[4].z + points[3].z;
        gte_ldv0(&points[5]);
        gte_rtps();
        gte_stsxy(&screen[3]);
        points[5].x = points[4].x - points[2].x;
        points[5].y = points[4].y - points[2].y;
        points[5].z = points[4].z - points[2].z;
        gte_ldv0(&points[5]);
        gte_rtps();
        gte_stsxy(&screen[4]);
        points[5].x = points[4].x - points[3].x;
        points[5].y = points[4].y - points[3].y;
        points[5].z = points[4].z - points[3].z;
        gte_ldv0(&points[5]);
        gte_rtps();
        gte_stsxy(&screen[5]);
        CopyScreenPoint(&screen[6], &screen[2]); /* frame interpolation */
        layer = &g_orderingTable[viewPosition[2] >> 2];
        for (i = 0; i < 8; i++) {
            packet->page.code[0] = 0xe1000220;
            packet->page.tag = PACKET_LINK((uint32_t *)&packet->gouraudTriangle) | 0x1000000;
            GPU_PACKET_FIELD((uint32_t *)packet, TexturePageAndGouraudTriangleBlock, gouraudTriangle.r0) = 0x32000000;
            GPU_PACKET_FIELD((uint32_t *)packet, TexturePageAndGouraudTriangleBlock, gouraudTriangle.x0) =
                *(uint32_t *)&screen[i >> 2];
                CopyScreenPoint(&packet->gouraudTriangle.x0, &screen[i >> 2]); /* frame interpolation */
            GPU_PACKET_FIELD((uint32_t *)packet, TexturePageAndGouraudTriangleBlock, gouraudTriangle.x1) =
                *(uint32_t *)&screen[(i & 3) + 2];
                CopyScreenPoint(&packet->gouraudTriangle.x1, &screen[(i & 3) + 2]); /* frame interpolation */
            GPU_PACKET_FIELD((uint32_t *)packet, TexturePageAndGouraudTriangleBlock, gouraudTriangle.x2) =
                *(uint32_t *)&screen[(i & 3) + 3];
                CopyScreenPoint(&packet->gouraudTriangle.x2, &screen[(i & 3) + 3]); /* frame interpolation */
            GPU_PACKET_FIELD((uint32_t *)packet, TexturePageAndGouraudTriangleBlock, gouraudTriangle.r1) =
                GPU_PACKET_FIELD((uint32_t *)packet, TexturePageAndGouraudTriangleBlock, gouraudTriangle.r2) =
                    g_pl00r0fScaledSpriteColors[data->level >> 1];
            packet->gouraudTriangle.tag = *layer | 0x6000000;
            *layer = PACKET_ADDRESS(packet);
            packet++;
        }
        g_nextPacket = (uint32_t *)packet;
        self->airborne = 1;
        self->onEntity = 0;
        self->groundEntity = 0;
        return 0;
    }
    return 3;
}
