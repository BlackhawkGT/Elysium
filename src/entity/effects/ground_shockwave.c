#include "frame_counter.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "ground_shockwave.h"
#include "hit_record.h"
#include "scalar_types.h"
#include <INLINE_C.H>
#include "camera_orbit.h"
#include "gpu_primitives.h"
#include "gpu_textured_quads.h"
#include "packet_tags.h"
#include "screen_fade_tasks.h"
#include "struct_copies.h"
#include "angles.h"
#include "models_misc.h"
#include "player_struct.h"
#include "rotating_ice_blade_functions.h"
#include "sound_names.h"
#include "weapon_shot_hit_spheres.h"

/* 0x800F5BA8 */
void UpdateGroundShockwave(Model *self)
{
    g_groundShockwaveStates[self->state](self, (GroundShockwaveWork *)&self->model);
}

/* 0x800F25E0 */
void GroundShockwave_Init(Model *self, GroundShockwaveWork *data)
{
    if ((self->variant & 0x10) == 0) {
        StartCameraShakeAt(8192, 768, 256, 7168, &self->position.coordinates);
        StartVibrationFromPoint(0x501, 0x412c0, 256, 7168, &self->position.coordinates);
        PlaySoundAt(SOUND_LARGE_EXPLOSION, &self->position.coordinates);
    }
    data->texture = &g_groundShockwaveTextures[self->variant & 0xf];
    data->modelData.timeLeft = 16;
    if (self->variant & 0x20)
        DrawGroundShockwave(self, data, *(uint16_t *)&self->spawn.values.spawnValue);
    ++self->state;
}

/* 0x800F38A8 */
void DrawGroundShockwave(Model *self, GroundShockwaveWork *data, int radius)
{
    LongVector viewPosition;
    PaddedShortVector center;
    PaddedShortVector point;
    ScreenPoint screen[2];
    short scrollEnd;
    int sortDepth;
    int fade;
    uint32_t j;
    int shift;
    uint32_t i;
    POLY_GT4 *packet;
    uint32_t bottomColor;
    int topColor;
    short angle;
    uint32_t *depthList;
    short scrollStart;

    gte_SetRotMatrix(&g_viewMatrix);
    gte_SetTransMatrix(&g_viewMatrix);
    packet = (POLY_GT4 *)g_nextPacket;
    fade = data->modelData.timeLeft;
    center.x = self->position.components.x.parts.units << g_mapScaleShift;
    center.y = self->position.components.y.parts.units << g_mapScaleShift;
    center.z = self->position.components.z.parts.units << g_mapScaleShift;
    gte_ldv0(&center);
    gte_rt();
    gte_stlvnl(&viewPosition);
    if (viewPosition.z > g_pointDrawDistance * 4) {
        return;
    }
    if (viewPosition.z < 48) {
        return;
    }
    gte_rtps_b();
    gte_stsxy(&screen[0]);
    if (!IN_WIDE_RANGE(screen[0].x, 352, 1024)) { /* widescreen */
        return;
    }
    if ((uint16_t)(screen[0].y + 136) > 1024) {
        return;
    }
    BEGIN_FI_GROUND_SHOCKWAVE(self, radius, fade, data->texture); /* frame interpolation */
    shift = 12 - g_mapScaleShift;
    for (i = 0; i < 8; i++) {
        point.x = (radius * g_cosTable64[0] >> shift) + center.x;
        point.y = center.y - (i * self->spawn.settings.spawnSetting3 << g_mapScaleShift);
        point.z = (radius * g_sinTable64[0] >> shift) + center.z;
        gte_ldv0(&point);
        if (fade < 8) {
            if (i >= 4) {
                bottomColor = ((128 - ((i - 4) << 5)) * fade >> 3) * data->texture->brightness >> 8;
                topColor = ((128 - ((i - 3) << 5)) * fade >> 3) * data->texture->brightness >> 8;
            } else {
                topColor = bottomColor = ((fade << 7) >> 3) * data->texture->brightness >> 8;
            }
        } else {
            if (i >= 4) {
                bottomColor = (128 - ((i - 4) << 5)) * data->texture->brightness >> 8;
                topColor = (128 - ((i - 3) << 5)) * data->texture->brightness >> 8;
            } else {
                bottomColor = topColor = (data->texture->brightness << 7) >> 8;
            }
        }
        gte_rtps_b();
        bottomColor = bottomColor | (bottomColor << 8) | (bottomColor << 16);
        topColor = topColor | (topColor << 8) | (topColor << 16);
        gte_stsxy(&screen[0]);
        point.y = center.y - ((i + 1) * self->spawn.settings.spawnSetting3 << g_mapScaleShift);
        gte_ldv0(&point);
        gte_rtps();
        scrollStart = (g_frameCounter * data->texture->scrollSpeed + (0x40 - (i << 5))) % 0x60;
        scrollEnd = scrollStart + 0x1f;
        gte_stsxy(&screen[1]);
        for (j = 0; j < 16; j++) {
            angle = ((j + 1) * 4) & 0x3f;
            CopyScreenPoint(&PRIM_XY(packet, 0), &screen[0]); /* frame interpolation */
            CopyScreenPoint(&PRIM_XY(packet, 1), &screen[1]); /* frame interpolation */
            point.x = (radius * g_cosTable64[angle] >> shift) + center.x;
            point.y = center.y - (i * self->spawn.settings.spawnSetting3 << g_mapScaleShift);
            point.z = (radius * g_sinTable64[angle] >> shift) + center.z;
            gte_ldv0(&point);
            PRIM_VERTEX_COLOR(packet, 2) = bottomColor | 0x3e000000;
            PRIM_RGBC(packet) = bottomColor | 0x3e000000;
            gte_rtps_b();
            PRIM_VERTEX_UV(packet, 0) = 0xc0 | scrollEnd << 8 | data->texture->clut << 16;
            PRIM_VERTEX_UV(packet, 1) = 0xc0 | scrollStart << 8 | data->texture->tpage << 16;
            gte_stsxy(&screen[0]);
            point.y = center.y - ((i + 1) * self->spawn.settings.spawnSetting3 << g_mapScaleShift);
            gte_ldv0(&point);
            PRIM_VERTEX_COLOR(packet, 3) = topColor;
            PRIM_VERTEX_COLOR(packet, 1) = topColor;
            gte_rtps_b();
            PRIM_VERTEX_UV(packet, 2) = scrollEnd << 8 | 0xdf;
            PRIM_VERTEX_UV(packet, 3) = scrollStart << 8 | 0xdf;
            gte_stsxy(&screen[1]);
            gte_avsz4();
            CopyScreenPoint(&PRIM_XY(packet, 2), &screen[0]); /* frame interpolation */
            CopyScreenPoint(&PRIM_XY(packet, 3), &screen[1]); /* frame interpolation */
            gte_stotz(&sortDepth);
            if (sortDepth < 1) {
                sortDepth = 1;
            }
            depthList = &g_orderingTable[sortDepth];
            packet->tag = *depthList | 0xc000000;
            *depthList = PACKET_ADDRESS(packet);
            packet++;
        }
    }
    g_nextPacket = (uint32_t *)packet;
    EndFIGroundShockwave(); /* frame interpolation */
}

/* 0x800EFC04 */
void GroundShockwave_ExpandAndHit(Model *self, GroundShockwaveWork *data)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    int radius;
    int timeLeft;
    unsigned hitKind, damageKind;
    PaddedShortVector bottom, top;
    int targets;
    if ((self->variant & 0x20) || (timeLeft = data->modelData.timeLeft)) {
        if (self->variant & 0x20) {
            radius = *(uint16_t *)&self->spawn.values.spawnValue;
            DrawGroundShockwave(self, data, radius);
            targets = (g_player.rotation.heading - g_player.rotationOffset.heading) & ANGLE_MASK;
            GROUND_SHOCKWAVE_DATA(self)->textureData.position.x =
                self->position.components.x.parts.units - (g_sinCosPairs[targets][0] >> 8);
            GROUND_SHOCKWAVE_DATA(self)->textureData.position.z =
                self->position.components.z.parts.units - (g_sinCosPairs[targets][1] >> 8);
        } else {
            radius = (*(uint16_t *)&self->spawn.values.spawnValue * (16 - timeLeft)) >> 4;
            DrawGroundShockwave(self, data, radius);
            --data->modelData.timeLeft;
            GROUND_SHOCKWAVE_DATA(self)->textureData.position.x = self->position.components.x.parts.units;
            GROUND_SHOCKWAVE_DATA(self)->textureData.position.z = self->position.components.z.parts.units;
        }
        GROUND_SHOCKWAVE_DATA(self)->hitData.hit = 0;
        bottom.x = self->position.components.x.parts.units;
        bottom.y = self->position.components.y.parts.units;
        bottom.z = self->position.components.z.parts.units;
        top.x = self->position.components.x.parts.units;
        top.y = self->position.components.y.parts.units - self->spawn.settings.spawnSetting3 * 8;
        top.z = self->position.components.z.parts.units;
        targets = self->spawnFlags & 3;
        if (!targets) {
            hitKind = 0xc00000;
            damageKind = 0x60000;
        } else if (targets & 1) {
            hitKind = HIT_CLASS_PLAYER_ATTACK;
            damageKind = HIT_FROM_PLAYER;
        } else {
            hitKind = HIT_CLASS_ENEMY_ATTACK;
            damageKind = 0x20000;
        }
        AddHitCapsule(&bottom.x, radius >> 2, &top.x, radius >> 2, HIT_RECORD_DATA(self),
                      ((unsigned)self->index << 24) | (HIT_NO_LOCK_ON | 0x2000) | hitKind,
                      damageKind | self->spawn.settings.spawnSetting4);
    } else {
        RemoveModel(self);
    }
}
