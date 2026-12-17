#include "glow_wall_work.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gpu_primitives.h"
#include "libgpu.h"
#include "map_piece.h"
#include "menu_data.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "shop_menu.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "angles.h"
#include "packet_tags.h"
#include "parachute_cord_drawing.h"
#include "rotating_ice_blade_functions.h"
#include "struct_copies.h"
#include <INLINE_C.H>
#include "effect_functions.h"
#include "entity_dispatch.h"

/* 0x800F3E88 */
void GlowWall_Init(Model *self)
{
    GlowWallWork *data;
    self->maxLife = 1;
    self->life = 1;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->collisionShape = 0;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    data = (GlowWallWork *)&self->mapCollision;
    ZeroWordRange(data, &data->clearEnd);
    data->timeLeft = self->spawn.values.spawnValue;
    ENTITY_START_STATE(self, 1);
}

/* 0x800F3EFC */
void GlowWall_HitAndDrawUntilDone(Model *self)
{
    int edges[2];
    ResidualVector corners[4];
    ResidualVector forward;
    ResidualVector point;
    uint32_t screen[4];
    LongVector projected;
    int depth;
    GlowWallWork *data;
    GlowWallShape *shape;
    uint32_t *packet;
    uint32_t gray;
    uint32_t layersLeft;
    int width;
    int length;
    int wave;
    int waveHeight;
    int brightness;

    data = (GlowWallWork *)&self->mapCollision;
    shape = &g_glowWallShapes[self->variant];
    data->brightnessPhase = (data->brightnessPhase + 512) & 0x7ff;
    data->wavePhase = (data->wavePhase + 256) & 0x7ff;
    if (--data->timeLeft == 0) {
        RemoveModel(self);
        return;
    }
    layersLeft = shape->layerCount;
    corners[0].x = self->position.components.x.parts.units;
    corners[0].y = corners[1].y = self->position.components.y.parts.units;
    corners[0].z = self->position.components.z.parts.units;
    forward = MakeHeadingVectorXZ(self->rotation.heading, shape->length);
    corners[1].x = corners[0].x + forward.x;
    corners[1].z = corners[0].z + forward.z;
    while (layersLeft-- > 0) {
        width = shape->width >> 2;
        AddHitCapsule(&corners[0].x, width, &corners[1].x, width, &data->hit, (uint32_t)self->index << 24 | 0xc03000,
                      g_entityVariantStats[self->type]->contactDamage | 0x180000);
        corners[0].y -= shape->layerStep;
        corners[1].y -= shape->layerStep;
    }
    gte_SetRotMatrix(&g_viewMatrix);
    gte_SetTransMatrix(&g_viewMatrix);
    brightness = g_sinCosPairs[data->brightnessPhase & ANGLE_MASK][0] * 128 >> 12;
    gray = brightness << 16 | brightness << 8 | brightness;
    point.x = self->position.components.x.parts.units;
    point.y = self->position.components.y.parts.units;
    point.z = self->position.components.z.parts.units;
    gte_ldv0(&point);
    gte_rt();
    gte_stlvnl(&projected);
    if (projected.z + shape->length > g_pointDrawDistance * 4 || projected.z < 48) {
        return;
    }
    layersLeft = shape->layerCount;
    edges[0] = self->position.components.y.parts.units - 32;
    edges[1] = self->position.components.y.parts.units + 32;
    packet = g_nextPacket;
    forward = MakeHeadingVectorXZ(self->rotation.heading, 64);
    while (layersLeft-- > 0) {
        length = shape->length;
        wave = data->wavePhase;
        corners[0].x = corners[1].x = self->position.components.x.parts.units;
        corners[0].z = corners[1].z = self->position.components.z.parts.units;
        corners[3].x = corners[2].x = corners[1].x + forward.x;
        corners[3].z = corners[2].z = corners[1].z + forward.z;
        waveHeight = g_sinCosPairs[wave & ANGLE_MASK][0] * 40 >> 12;
        corners[0].y = edges[0] - waveHeight;
        corners[1].y = edges[1] + waveHeight;
        for (; length > 0; length -= 64) {
            wave = (wave + 512) & 0x7ff;
            waveHeight = g_sinCosPairs[wave & ANGLE_MASK][0] * 40 >> 12;
            corners[2].y = edges[0] - waveHeight;
            corners[3].y = edges[1] + waveHeight;
            gte_ldv3c(&corners[0]);
            ((POLY_FT4 *)packet)->tag = 0x9000000;
            gte_rtpt_b();
            gte_stsxy3c(screen);
            gte_ldv0(&corners[3]);
            packet[1] = (gray + 0x7f7f7f) | 0x2e000000;
            setTPage((POLY_FT4 *)packet, 0, 1, 960, 0);
            gte_rtps_b();
            gte_stsxy(&screen[3]);
            setClut((POLY_FT4 *)packet, 272, 503);
            CopyScreenPoint(&PRIM_XY((POLY_FT4 *)packet, 0), &screen[0]); /* frame interpolation */
            CopyScreenPoint(&PRIM_XY((POLY_FT4 *)packet, 1), &screen[2]); /* frame interpolation */
            CopyScreenPoint(&PRIM_XY((POLY_FT4 *)packet, 2), &screen[1]); /* frame interpolation */
            CopyScreenPoint(&PRIM_XY((POLY_FT4 *)packet, 3), &screen[3]); /* frame interpolation */
            *(uint16_t *)&((POLY_FT4 *)packet)->u0 = 0xa080;
            *(uint16_t *)&((POLY_FT4 *)packet)->u1 = 0xbf80;
            *(uint16_t *)&((POLY_FT4 *)packet)->u2 = 0xa09f;
            *(uint16_t *)&((POLY_FT4 *)packet)->u3 = 0xbf9f;
            gte_avsz4();
            gte_stszotz(&depth);
            addPrims(g_orderingTable + depth, packet, packet);
            corners[0] = corners[2];
            corners[1] = corners[3];
            corners[2].x += forward.x;
            corners[2].z += forward.z;
            corners[3].x += forward.x;
            corners[3].z += forward.z;
            packet += 10;
        }
        edges[0] -= shape->layerStep;
        edges[1] -= shape->layerStep;
    }
    g_nextPacket = packet;
}

extern ModelFunc g_glowWallStates[];

/* 0x800F3E4C */
void UpdateGlowWall(Model *self)
{
    ENTITY_HANDLER(self, g_glowWallStates, state)(self);
}
