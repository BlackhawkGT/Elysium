#include "buster_cannon_burst.h"
#include "callbacks_entity.h"
#include "common_model_functions.h"
#include "common_model_work_views.h"
#include "effect_functions.h"
#include "electric_ball.h"
#include "entity.h"
#include "explosion_particles.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "gpu_primitives.h"
#include "libgte.h"
#include "map_render_state.h"
#include "model_part_transform_views.h"
#include "packet_tags.h"
#include "pickup_states.h"
#include "player_record.h"
#include "random.h"
#include "rotating_ice_blade_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_entity_functions.h"
#include "shop_menu.h"
#include "sky_effects.h"
#include "sound_names.h"
#include "stage_sparks.h"
#include "state_tables.h"
#include "world_map_marker_data.h"
#include "wrapped_weapon_updates.h"
#include <INLINE_C.H>

/* 0x8010AAD0 */
void BusterCannonBurst_ExpandAndFlare(Model *self, signed char *sparks)
{
    int16_t timeLeft = self->spawn.values.spawnValue2;
    if (timeLeft) {
        --timeLeft;
        self->spawn.values.spawnValue2 = timeLeft;
        DrawBusterCannonBurst(self, sparks, ((int)(uint16_t)self->spawn.values.spawnValue * (18 - timeLeft)) >> 4);
        BusterCannonBurst_DrawFlare(self, sparks);
        return;
    }
    RemoveModel(self);
}

/* 0x8010A938 */
void BusterCannonBurst_Init(Model *self, signed char *sparks)
{
    uint32_t i;

    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    PlaySoundAt(SOUND_BUSTER_CANNON_BURST, &self->position.coordinates);
    for (i = 0; i < 16; i++) {
        sparks[i] = (i * 8 + (NEXT_RANDOM2() & 7) - 4) & 0x3f;
        sparks[i + 16] = NEXT_RANDOM2() & 0x3f;
    }
    for (i = 0; i < 32; i++) {
        signed char *row = sparks + i;
        row[32] = ((i * 8 + (NEXT_RANDOM2() & 7) - 4) & 0x3f) | (NEXT_RANDOM2() & 0xc0);
        row[64] = (NEXT_RANDOM2() & 0x3f) + 8;
    }
    self->spawn.values.spawnValue2 = 16;
    if (self->variant == 0) {
        DrawBusterCannonBurst(self, sparks, (*(uint16_t *)&self->spawn.values.spawnValue << 1) >> 4);
        self->state++;
    } else {
        self->state += 2;
    }
}

/* 0x8010AB54 */
void BusterCannonBurst_FadeFlare(Model *self, signed char *sparks)
{
    int16_t timeLeft = self->spawn.values.spawnValue2;
    if (timeLeft) {
        self->spawn.values.spawnValue2 = timeLeft - 1;
        BusterCannonBurst_DrawFadingFlare(self, sparks);
        return;
    }
    RemoveModel(self);
}

/* 0x8010AB94 */
void DrawBusterCannonBurst(Model *self, signed char *sparks, int radius)
{
    ModelPartMatrixCopy matrix;
    SVECTOR screen;
    SVECTOR points[3];
    VECTOR viewPosition;
    int flag;
    EffectPacket *packet;
    uint32_t *polygon;
    uint32_t *firstPolygon;
    uint32_t *depthList;
    int fade;
    int a;
    int b;
    int g;
    int shift;
    unsigned i;
    int angle;
    int leftAngle;
    int rightAngle;
    int innerRadius;
    int outerRadius;
    int sortDepth;
    int halfRadius;
    points[0].x = (uint32_t)self->position.components.x.parts.units << g_mapScaleShift;
    points[0].y = (uint32_t)self->position.components.y.parts.units << g_mapScaleShift;
    points[0].z = (uint32_t)self->position.components.z.parts.units << g_mapScaleShift;
    gte_SetRotMatrix(&g_viewMatrix);
    gte_SetTransMatrix(&g_viewMatrix);
    gte_ldv0(&points[0]);
    gte_rt();
    gte_stlvnl(&viewPosition);
    if (viewPosition.z > (int)(g_pointDrawDistance * 4))
        return;
    if (viewPosition.z < 48)
        return;
    gte_rtps_b();
    gte_stflg(&flag);
    if (flag < 0)
        return;
    gte_stsxy(&screen);
    if (!IN_WIDE_RANGE(screen.x, 352, 1024)) /* widescreen */
        return;
    if ((uint16_t)(screen.y + 136) > 1024)
        return;
    packet = (EffectPacket *)g_nextEffectPacket;
    polygon = g_nextPacket;
    firstPolygon = polygon;
    fade = (self->spawn.values.spawnValue2 - 6) * 32;
    if (fade > 0) {
        a = fade * 255 >> 8;
        if (a > 255)
            a = 255;
        packet[0].c = a << 16 | 0xf0000000;
        packet[0].mode = 0x22000000;
        packet[0].xy =
            ((uint16_t)self->position.components.x.parts.units | self->position.components.y.parts.units << 16);
        packet[0].z = (uint16_t)self->position.components.z.parts.units | 0x20000;
        packet[0].tex = ((uint32_t)radius * 3 << 16) | (uint32_t)radius;
        packet[0].tag = 0x4000;
        packet[1].c = a << 16 | 0xf0000000;
        packet[1].mode = a << 16 | 0x22000000;
        packet[1].xy =
            ((uint16_t)self->position.components.x.parts.units | self->position.components.y.parts.units << 16);
        packet[1].z = (uint16_t)self->position.components.z.parts.units | 0x20000;
        packet[1].tex = (uint32_t)radius << 16;
        packet[1].tag = 0x4000;
        packet += 2;
    }
    fade = (self->spawn.values.spawnValue2 - 6) * 64;
    if (fade > 0) {
        a = fade * 127 >> 8;
        if (a > 255)
            a = 255;
        g = fade * 255 >> 8;
        if (g > 255)
            g = 255;
        b = g;
        /* The original has a loop here that runs once. */
        for (;;) {
            halfRadius = radius >> 1;
            packet[0].c = (a | 0xf0000000) | g << 8 | b << 16;
            packet[0].mode = 0x22000000;
            packet[0].xy =
                ((uint16_t)self->position.components.x.parts.units | self->position.components.y.parts.units << 16);
            packet[0].z = (uint16_t)self->position.components.z.parts.units | 0x20000;
            packet[0].tex = (uint32_t)halfRadius * 0x30000;
            packet[0].tag = 0x4000;
            break;
        }
        packet++;
    }
    fade = (self->spawn.values.spawnValue2 - 5) * 64;
    if (fade > 0) {
        a = fade * 127 >> 8;
        if (a > 255)
            a = 255;
        g = fade * 255 >> 8;
        if (g > 255)
            g = 255;
        b = g;
        /* The original has a loop here that runs once. */
        for (;;) {
            halfRadius = radius >> 1;
            packet[0].c = (a | 0xf0000000) | g << 8 | b << 16;
            packet[0].mode = 0x22000000;
            packet[0].xy =
                ((uint16_t)self->position.components.x.parts.units | self->position.components.y.parts.units << 16);
            packet[0].z = (uint16_t)self->position.components.z.parts.units | 0x20000;
            packet[0].tex = (uint32_t)halfRadius << 17;
            packet[0].tag = 0x4000;
            break;
        }
        packet++;
    }
    fade = (self->spawn.values.spawnValue2 - 6) * 32;
    if (fade > 0) {
        matrix.copy.v[0] = 4096;
        matrix.copy.v[1] = 0;
        matrix.copy.v[2] = 4096;
        matrix.copy.v[3] = 0;
        matrix.copy.v[4] = 4096;
        matrix.copy.v[5] = 0;
        matrix.copy.v[6] = 0;
        matrix.copy.v[7] = 0;
        gte_SetRotMatrix(&matrix.matrix);
        gte_SetTransMatrix(&matrix.matrix);
        GPU_PACKET_FIELD(polygon, DR_MODE, code[0]) = GPU_DRAW_MODE(0x20, 1, 0);
        GPU_PACKET_FIELD(polygon, DR_MODE, code[1]) = 0;
        GPU_PACKET_FIELD(polygon, DR_MODE, tag) =
            PACKET_TAG(polygon + GPU_PACKET_WORDS(DR_MODE), GPU_PACKET_WORDS(DR_MODE) - 1);
        polygon += GPU_PACKET_WORDS(DR_MODE);
        a = fade * 127 >> 8;
        if (a > 255)
            a = 255;
        g = b = a;
        shift = 12 - g_mapScaleShift;
        points[2].x = viewPosition.x;
        points[2].y = viewPosition.y;
        points[0].z = points[1].z = points[2].z = viewPosition.z;

        for (i = 0; i < 8; i++) {
            innerRadius = radius >> 1;
            angle = sparks[i];
            leftAngle = angle - 0x10 & 0x3f;
            rightAngle = angle + 0x10 & 0x3f;
            outerRadius = (sparks[i + 16] + 8) * 4 + (radius << 2);
            points[0].x = (innerRadius * g_cosTable64[leftAngle] >> shift) + viewPosition.x;
            points[0].y = (innerRadius * g_sinTable64[leftAngle] >> shift) + viewPosition.y;
            points[1].x = (outerRadius * g_cosTable64[angle] >> shift) + viewPosition.x;
            points[1].y = (outerRadius * g_sinTable64[angle] >> shift) + viewPosition.y;
            gte_ldv3c(points);
            GPU_PACKET_FIELD(polygon, POLY_G4, r0) = 0x3a000000;
            gte_rtpt_b();
            GPU_PACKET_FIELD(polygon, POLY_G4, r1) = 0;
            GPU_PACKET_FIELD(polygon, POLY_G4, r2) = a | g << 8 | b << 16;
            GPU_PACKET_FIELD(polygon, POLY_G4, r3) = 0;
            gte_stsxy3_g4(polygon);
            points[0].x = (innerRadius * g_cosTable64[rightAngle] >> shift) + viewPosition.x;
            points[0].y = (innerRadius * g_sinTable64[rightAngle] >> shift) + viewPosition.y;
            gte_ldv0(points);
            gte_rtps();
            GPU_PACKET_FIELD(polygon, POLY_G4, tag) =
                PACKET_TAG(polygon + GPU_PACKET_WORDS(POLY_G4), GPU_PACKET_WORDS(POLY_G4) - 1);
            gte_stsxy(&GPU_PACKET_FIELD(polygon, POLY_G4, x3));
            polygon += GPU_PACKET_WORDS(POLY_G4);
        }
        g_nextPacket = polygon;
        sortDepth = (viewPosition.z - ((outerRadius > innerRadius ? outerRadius : innerRadius) >> 1)) >> 2;
        if (sortDepth <= 0)
            sortDepth = 1;
        depthList = g_orderingTable + sortDepth;
        GPU_PACKET_FIELD(polygon - GPU_PACKET_WORDS(POLY_G4), POLY_G4, tag) = *depthList | 0x8000000;
        *depthList = PACKET_ADDRESS(firstPolygon);
        g >>= 1;
        b >>= 1;
        for (i = 8; i < 16; i++) {
            leftAngle = sparks[i];
            outerRadius = (sparks[i + 16] + 24) * 2 + (radius << 2);
            packet[0].c = g << 8 | 0xf0000000 | b << 16;
            packet[0].mode = 0x22000000;
            packet[0].xy =
                ((uint16_t)self->position.components.x.parts.units | self->position.components.y.parts.units << 16);
            packet[0].z = (uint16_t)self->position.components.z.parts.units;
            packet[0].tex = outerRadius << 16;
            packet[0].tag = (leftAngle + 1) | (leftAngle + 2) << 8;
            packet[1].c = b << 16 | 0xf0000000;
            packet[1].mode = 0x22000000;
            packet[1].xy =
                ((uint16_t)self->position.components.x.parts.units | self->position.components.y.parts.units << 16);
            packet[1].z = (uint16_t)self->position.components.z.parts.units;
            packet[1].tex = outerRadius << 16;
            packet[1].tag = leftAngle | (leftAngle + 3) << 8;
            packet += 2;
        }
    }
    g_nextEffectPacket = (uint32_t *)packet;
}

/* 0x8010B334 */
void BusterCannonBurst_DrawFlare(Model *self, signed char *sparks)
{
    short position[4];
    MapPoint screen;
    MapPoint point;
    uint16_t projected;
    short depth;
    int i;
    int size;
    int width;
    int angle;
    int distance;
    uint32_t intensity;
    uint32_t color;
    int spark;
    uint32_t *light;

    position[0] = self->position.components.x.parts.units;
    position[1] = self->position.components.y.parts.units;
    position[2] = self->position.components.z.parts.units;
    if (TransformPlayerRenderVector(position, &screen.x) < 0) {
        return;
    }
    size = ProjectRenderVector(position, 256, (short *)&projected);
    if (size == 0) {
        return;
    }
    intensity = (self->spawn.values.spawnValue2 << 3) * 0xff >> 8;
    if (intensity > 255) {
        intensity = 255;
    }
    light = g_nextEffectPacket;
    for (i = 0; i < 32; i++) {
        spark = sparks[i + 32];
        width = (size >> 5) + (spark >> 6);
        if (width < 1) {
            width = 1;
            color = intensity >> width;
        } else {
            color = intensity;
        }
        distance = sparks[i + 64] * (16 - self->spawn.values.spawnValue2) * size >> 8;
        depth = projected - (distance >> 2);
        if (depth < 1) {
            depth = 1;
        }
        angle = spark & 0x3f;
        point.x = screen.x + (distance * g_cosTable64[angle] >> 12);
        point.y = screen.y + (distance * g_sinTable64[angle] >> 12);
        light[1] = color | 0xf4000000 | (color << 8) | (color << 16);
        light[3] = 0x22000000;
        light[2] = ((MapPointWord *)&point)->word;
        HookScreenPointMadeFrom(&light[2], &screen); /* frame interpolation */
        light[4] = (depth & 0xffff) | 0x30000;
        light[5] = width << 16;
        light[0] = 0x4000;
        light += 6;
    }
    g_nextEffectPacket = light;
}

/* 0x8010B528 */
void BusterCannonBurst_DrawFadingFlare(Model *self, signed char *sparks)
{
    short position[4];
    MapPoint screen;
    MapPoint point;
    uint16_t projected;
    short depth;
    int i;
    int size;
    int width;
    int angle;
    int distance;
    uint32_t intensity;
    uint32_t color;
    int spark;
    uint32_t *light;

    position[0] = self->position.components.x.parts.units;
    position[1] = self->position.components.y.parts.units;
    position[2] = self->position.components.z.parts.units;
    if (TransformPlayerRenderVector(position, &screen.x) < 0) {
        return;
    }
    size = ProjectRenderVector(position, 192, (short *)&projected);
    if (size == 0) {
        return;
    }
    intensity = (self->spawn.values.spawnValue2 << 3) * 0xff >> 8;
    if (intensity > 255) {
        intensity = 255;
    }
    size = (24 - self->spawn.values.spawnValue2) * size >> 4;
    light = g_nextEffectPacket;
    light[1] = (intensity << 16) | 0xf4000000;
    light[3] = 0x22000000;
    CopyScreenPoint(&light[2], &screen); /* frame interpolation */
    light[4] = projected | 0x20000;
    light[0] = 0x4000;
    light[7] = intensity | 0xf4000000 | (intensity << 8) | (intensity << 16);
    light[9] = 0x22000000;
    light[6] = 0x4000;
    CopyScreenPoint(&light[8], &screen); /* frame interpolation */
    light[10] = projected | 0x20000;
    width = size * 3 >> 1;
    light[5] = width << 16;
    light[11] = size << 16;
    light += 12;
    intensity = (self->spawn.values.spawnValue2 << 2) * 0xff >> 8;
    if (intensity > 255) {
        intensity = 255;
    }
    for (i = 0; i < 32; i++) {
        spark = sparks[i + 32];
        width = (size >> 5) + (spark >> 6);
        if (width < 1) {
            width = 1;
            color = intensity >> width;
        } else {
            color = intensity;
        }
        distance = sparks[i + 64] * (16 - self->spawn.values.spawnValue2) * size >> 9;
        depth = projected - (distance >> 2);
        if (depth < 1) {
            depth = 1;
        }
        angle = spark & 0x3f;
        point.x = screen.x + (distance * g_cosTable64[angle] >> 12);
        point.y = screen.y + (distance * g_sinTable64[angle] >> 12);
        light[1] = color | 0xf4000000 | (color << 8) | (color << 16);
        light[3] = 0x22000000;
        light[2] = ((MapPointWord *)&point)->word;
        HookScreenPointMadeFrom(&light[2], &screen); /* frame interpolation */
        light[4] = (depth & 0xffff) | 0x40000;
        light[5] = width << 16;
        light[0] = 0x4000;
        light += 6;
    }
    g_nextEffectPacket = light;
}

extern void (*g_busterCannonBurstStates[])(Model *self, signed char *sparks);

/* 0x8010A8FC */
void UpdateBusterCannonBurst(Model *self)
{
    g_busterCannonBurstStates[self->state](self, COMMON_MODEL_WORK_DATA(self)->busterCannonBurst.work);
}
