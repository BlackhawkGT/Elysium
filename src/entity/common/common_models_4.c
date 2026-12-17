#include "frame_counter.h"
#include "ps1_libc.h"
#include "angles.h"
#include "crusher_blast_work.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "models_props.h"
#include "packet_tags.h"
#include "player_status_trail_work.h"
#include "player_struct.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "screen_fade_tasks.h"
#include "sera_ray_drawing.h"
#include <INLINE_C.H>
#include "player.h"
#include "rotating_ice_blade_functions.h"
#include "sound_names.h"

/* 0x800D4628 */
int MoveAndBounceRubbleChunk(Model *self, int angle)
{
    unsigned collision = RUBBLE_CHUNK_DATA(self)->flags;
    int bounce;
    if (collision & 2) {
        bounce = (-(int)self->velocity.y) >> 1;
        self->velocity.y = bounce;
        self->velocity.z >>= 2;
        self->airborne = 1;
        return 1;
    }
    if (collision & 1)
        self->velocity.z >>= 1;
    MovePositionAtHeading(&self->position.coordinates, angle, 0, self->velocity.y, self->velocity.z);
    self->velocity.y += 72;
    return 0;
}

/* 0x800CFF8C */
void StartBusterShot(Effect *self)
{
    Player *player = &g_player;
    self->hit.flags = 0;
    self->spawn.settings.spawnSetting = 8;
    self->flags &= ~ENTITY_VISIBLE;
    self->spawn.settings.spawnSetting2 = (uint8_t)GetWeaponAttack(player, player->currentMainWeapon);
    self->position.components.x.value = (uint32_t)(int)player->partPositions[0].x << 16;
    self->position.components.y.value = (uint32_t)(int)player->partPositions[0].y << 16;
    self->position.components.z.value = (uint32_t)(int)player->partPositions[0].z << 16;
    self->previousPosition = self->position.coordinates;
    self->rotation.roll = 0;
    self->rotation.heading = 0;
    self->rotation.pitch = 0;
    self->collisionShape = &g_smallBusterShotCollisionShape;
    self->entityCollision = 0;
    PlaySoundAt(SOUND_SMALL_BUSTER_SHOT, &self->position.coordinates);
    self->state++;
}

/* 0x800DCAF4 */
CollisionShape g_smallBusterShotCollisionShape = { -8, 8, -8, 8, -8, 8 };

/* 0x800D76D0 */
void DrawPlayerStatusTrails(Model *self, PlayerStatusTrailWork *trail)
{
    int matrix[8];
    VECTOR viewPosition;
    SVECTOR point, spot;
    ScreenPoint center;
    ScreenPoint left;
    ScreenPoint right;
    uint32_t idx;
    int remaining;
    int heading;
    int width;
    int halfWidth;
    int spread;
    int16_t depth;
    uint32_t *packet;
    uint32_t color0;
    uint32_t *depthList;
    uint32_t color1;
    if ((g_player.flags & ENTITY_VISIBLE) == 0) {
        return;
    }
    g_player.eyeFrame = 4;
    g_player.mouthFrame = 4;
    matrix[0] = 4096;
    matrix[1] = 0;
    matrix[2] = 4096;
    matrix[3] = 0;
    matrix[4] = 4096;
    matrix[5] = 0;
    matrix[6] = 0;
    matrix[7] = 0;
    gte_SetRotMatrix(&g_viewMatrix);
    gte_SetTransMatrix(&g_viewMatrix);
    idx = trail->head;
    point.x = trail->x[idx];
    point.y = trail->y[idx];
    point.z = trail->z[idx];
    gte_ldv0(&point);
    gte_rt();
    gte_stlvnl((unsigned int *)&viewPosition);
    if (viewPosition.z > (int)(g_pointDrawDistance * 4)) {
        return;
    }
    if (viewPosition.z < 48) {
        return;
    }
    gte_rtps_b();
    gte_stsxy(&center);
    if ((uint16_t)(center.x + 352) > 1024) {
        return;
    }
    if ((uint16_t)(center.y + 136) > 1024) {
        return;
    }
    BeginFIStatusTrail(self, &point, trail->head, trail->count, trail->width, trail->pageUv, trail->colorStep); /* frame interpolation */
    gte_SetRotMatrix(matrix);
    gte_SetTransMatrix(matrix);
    spot.x = viewPosition.x;
    spot.y = viewPosition.y;
    spot.z = viewPosition.z;
    gte_ldv0(&spot);
    gte_rtps();
    width = trail->width;
    spot.x = width + viewPosition.x;
    gte_stsxy(&center);
    gte_ldv0(&spot);
    gte_rtps();
    gte_stsxy(&left);
    halfWidth = (left.x - center.x < 0 ? center.x - left.x : left.x - center.x) << g_mapScaleShift;
    left.x = center.x - halfWidth;
    right.x = center.x + halfWidth;
    right.y = center.y;
    left.y = center.y;
    color0 = trail->colorStep * trail->count | 0x3a000000;
    packet = g_nextPacket;
    color1 = color0 - trail->colorStep;
    remaining = trail->count;
    while (remaining > 1) {
        idx = (idx - 1) & 0xf;
        packet[1] = trail->pageUv;
        packet[0] = PACKET_TAG(packet + 2, 1);
        packet[3] = packet[7] = packet[0xe] = packet[0x12] = 0x3a000000;
        packet[0xc] = color0;
        packet[5] = color0;
        packet[0x10] = color1;
        packet[9] = color1;
        memcpy(&packet[4], &left, sizeof(left));
        memcpy(&packet[0xf], &right, sizeof(right));
        CopyScreenPoint(&packet[0xd], &center); /* frame interpolation */
        CopyScreenPoint(&packet[6], &center); /* frame interpolation */
        gte_SetRotMatrix(&g_viewMatrix);
        gte_SetTransMatrix(&g_viewMatrix);
        if (self->variant != 2) {
            heading = trail->heading - ((g_frameCounter + remaining) << 6);
            spread = (trail->count - remaining) * 2;
        } else {
            NEXT_RANDOM2();
            heading = trail->heading - (((g_frameCounter + (g_randomSeed & 1)) + remaining) << 8);
            spread = trail->count - remaining;
        }
        spot.x = (spread * g_sinCosPairs[heading & ANGLE_MASK][1] >> 11) + trail->x[idx];
        spot.y = trail->y[idx] - spread * trail->verticalStep;
        spot.z = (spread * g_sinCosPairs[heading & ANGLE_MASK][0] >> 11) + trail->z[idx];
        AddFIStatusTrailPoint(&spot, idx); /* frame interpolation */
        gte_ldv0(&spot);
        gte_rt();
        gte_stlvnl((unsigned int *)&viewPosition);
        if (viewPosition.z > (int)(g_pointDrawDistance * 4)) {
            break;
        }
        if (viewPosition.z < 48) {
            break;
        }
        gte_rtps_b();
        gte_stsxy(&center);
        if ((uint16_t)(center.x + 352) > 1024) {
            break;
        }
        if ((uint16_t)(center.y + 136) > 1024) {
            break;
        }
        gte_SetRotMatrix(matrix);
        gte_SetTransMatrix(matrix);
        spot.x = viewPosition.x;
        spot.y = viewPosition.y;
        spot.z = viewPosition.z;
        gte_ldv0(&spot);
        gte_rtps();
        spot.x = width + viewPosition.x;
        gte_stsxy(&center);
        gte_ldv0(&spot);
        gte_rtps();
        depth = viewPosition.z >> 2;
        gte_stsxy(&left);
        halfWidth = (left.x - center.x < 0 ? center.x - left.x : left.x - center.x) << g_mapScaleShift;
        left.x = center.x - halfWidth;
        left.y = center.y;
        right.x = center.x + halfWidth;
        right.y = center.y;
        memcpy(&packet[8], &left, sizeof(left));
        memcpy(&packet[0x13], &right, sizeof(right));
        CopyScreenPoint(&packet[0x11], &center); /* frame interpolation */
        CopyScreenPoint(&packet[0xa], &center); /* frame interpolation */
        packet[2] = PACKET_TAG(packet + 0xb, 8);
        HOOK_QUAD_MADE_FROM(packet + 2, &packet[6], &packet[0xa]); /* frame interpolation */
        HOOK_QUAD_MADE_FROM(packet + 0xb, &packet[0xd], &packet[0x11]); /* frame interpolation */
        if (depth < 1) {
            depth = 1;
        }
        depthList = &g_orderingTable[depth];
        packet[0xb] = *depthList | 0x8000000;
        *depthList = PACKET_ADDRESS(packet);
        packet += 0x14;
        remaining--;
        width += trail->width;
        color0 -= trail->colorStep;
        color1 -= trail->colorStep;
    }
    g_nextPacket = packet;
    EndFIStatusTrail(); /* frame interpolation */
}
