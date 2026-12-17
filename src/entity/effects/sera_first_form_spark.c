#include "sera_first_form_spark_work.h"
#include "entity.h"
#include "player.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "packet_tags.h"
#include "parachute_cord_drawing.h"
#include "sera_first_form_sparks.h"
#include "struct_copies.h"
#include <INLINE_C.H>
#include "angles.h"
#include "random.h"
#include "sera_ray_drawing.h"
#include "effect_sprite.h"
#include "event_scene_views.h"
#include "gpu_primitives.h"
#include "effect_functions.h"
#include "common_model_functions.h"
#include "common_model_work_views.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "scene_entity_functions.h"
#include "pickup_states.h"
#include "explosion_particles.h"
#include "sky_effects.h"
#include "rotating_ice_blade_functions.h"
#include "sera_laser_beam.h"

/* 0x800EF218 */
void SeraFirstFormSpark_Init(Model *self, uint8_t *sparks)
{
    uint8_t speedMask;
    uint8_t minSpeed;
    uint8_t lifetime;
    uint32_t i;
    int basePitch;
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    speedMask = g_seraFirstFormSparkSettings[self->variant].speedMask;
    minSpeed = g_seraFirstFormSparkSettings[self->variant].minSpeed;
    self->step = g_seraFirstFormSparkSettings[self->variant].count;
    lifetime = g_seraFirstFormSparkSettings[self->variant].lifetime;
    self->subPhase = lifetime;
    self->phase = lifetime;
    for (i = 0; i < self->step; i++) {
        basePitch = *(short *)&self->spawn.settings.spawnSetting;
        sparks[i] = ((NEXT_RANDOM2() >> 4 & 0x1ff) + basePitch) >> 4;
        sparks[i + 32] = (*(short *)&self->spawn.settings.spawnSetting3 + (NEXT_RANDOM2() >> 8 & 0x1ff) - 2048) >> 4;
        sparks[i + 64] = minSpeed + (speedMask & (uint8_t)(NEXT_RANDOM2() >> 12));
    }
    DrawSeraFirstFormSparkTriangles(self, sparks);
    self->state++;
}

/* 0x800EF368 */
void SeraFirstFormSpark_DrawUntilDone(Model *self, uint8_t *sparks)
{
    if (self->phase) {
        --self->phase;
        DrawSeraFirstFormSparkTriangles(self, sparks);
        return;
    }
    RemoveModel(self);
}

/* The scale bytes hold this effect's timer and particle count. */
/* 0x800EF3D4 */
void SeraFirstFormSpark_ChooseSceneEffect(Model *self)
{
    SeraFirstFormSparkWork *work = SERA_FIRST_FORM_SPARK_WORK(self);
    self->flags &= ~ENTITY_VISIBLE;
    work->sparkCount = 0;
    work->timer = 0;
    switch (self->statsRow) {
        case 0:
            ENTITY_START_STATE(self, 1);
            return;
        case 1:
            ENTITY_START_STATE(self, 2);
            return;
        case 2:
            ENTITY_START_STATE(self, 3);
            return;
        case 3:
            ENTITY_START_STATE(self, 4);
            return;
        case 4:
            ENTITY_START_STATE(self, 5);
    }
}

/* 0x800EF3A8 */
void DrawSeraFirstFormSparkTriangles(Model *self, uint8_t *angles)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[32];
    uint32_t brightness;
    LongVector rotated;
    PaddedShortVector tip, foot;
    EntityRotation direction;
    unsigned short screen[4];
    short depth;
    short length;
    uint32_t *ot;
    uint32_t *packet;
    int i;
    int angleGap;
    tip.x = self->position.components.x.parts.units;
    tip.y = self->position.components.y.parts.units;
    tip.z = self->position.components.z.parts.units;
    TransformPlayerRenderVector(&tip.x, screen);
    gte_ldv2(&tip);
    brightness = (g_seraFirstFormSparkSettings[self->variant].brightness * (self->phase << 4)) >> 8;
    if (brightness > 0xff) {
        brightness = 0xff;
    }
    length = g_seraFirstFormSparkSettings[self->variant].length;
    packet = g_nextPacket;
    direction.roll = 0;
    for (i = 0; i < self->step; i++) {
        angleGap = (angles[i] - 192) & 0xff;
        if ((angleGap < 0 ? -angleGap : angleGap) > 2) {
            if (((angles[i] + 64) & 0xff) <= 128) {
                angles[i] -= 2;
            } else {
                angles[i] += 2;
            }
        } else {
            angles[i] = 192;
        }
        direction.pitch = angles[i] << 4;
        direction.heading = angles[i + 32] << 4;
        rotated = RotateVectorYXZ(&direction, 0, 0, (self->subPhase - self->phase + 1) * angles[i + 64] * 16 + length);
        tip.x = ((short)(rotated.x >> 16) << g_mapScaleShift) + self->position.components.x.parts.units;
        tip.y = self->position.components.y.parts.units + ((short)(rotated.y >> 16) << g_mapScaleShift);
        tip.z = self->position.components.z.parts.units + ((short)(rotated.z >> 16) << g_mapScaleShift);
        rotated = RotateVectorYXZ(&direction, 0, 0, (self->subPhase - self->phase + 1) * angles[i + 64] * 16);
        foot.x = ((short)(rotated.x >> 16) << g_mapScaleShift) + self->position.components.x.parts.units;
        foot.y = ((short)(rotated.y >> 16) << g_mapScaleShift) + self->position.components.y.parts.units;
        foot.z = self->position.components.z.parts.units + ((short)(rotated.z >> 16) << g_mapScaleShift);
        {
            uint32_t green = brightness << 8;
            gte_SetRotMatrix(&g_viewMatrix);
            gte_SetTransMatrix(&g_viewMatrix);
            gte_ldv3(&tip, &foot, &foot);
            packet[4] = green | 0x52000000 | brightness;
            packet[6] = brightness;
            gte_rtpt_b();
            packet[1] = 0xe1000220;
            packet[2] = 0;
            packet[0] = PACKET_TAG(packet + 3, 2);
            gte_stsxy01(packet + 5, packet + 7);
            gte_stszotz(&depth);
            if (depth <= g_pointDrawDistance && depth >= 48) {
                ot = &g_orderingTable[depth];
                packet[3] = *ot | 0x4000000;
                *ot = PACKET_ADDRESS(packet);
                packet += 8;
            }
        }
    }
    g_nextPacket = packet;
}

/* 0x800EF460 */
void SeraFirstFormSpark_SpiralSparksUp(Model *self)
{
    int sparkIndex;
    int rise;
    PackedPoint points[2];
    uint32_t color;
    uint32_t *packet;
    SparkTrailPoint *spark;
    int angle;
    int reach;
    int dx;
    SeraFirstFormSparkWork *work = SERA_FIRST_FORM_SPARK_WORK(self);

    if ((signed char)self->spawn.settings.spawnSetting4 == 0) {
        RemoveModel(self);
        return;
    }
    self->spawn.settings.spawnSetting4--;
    if (work->sparkCount < 16) {
        work->sparks[work->sparkCount].x =
            (SERA_COS((signed char)self->spawn.settings.spawnSetting << 6) * 0x300 >> 12) +
            self->position.components.x.parts.units;
        work->sparks[work->sparkCount].y = (NEXT_RANDOM2() & 0xff) + self->position.components.y.parts.units;
        work->sparks[work->sparkCount].z =
            (SERA_SIN((signed char)self->spawn.settings.spawnSetting << 6) * 0x300 >> 12) +
            self->position.components.z.parts.units;
        work->sparks[work->sparkCount].w =
            ((signed char)self->spawn.settings.spawnSetting2 << 1) + (NEXT_RANDOM2() & 0xf);
        work->sizes[work->sparkCount] = (self->spawn.settings.spawnSetting3 & NEXT_RANDOM2()) + 3;
        self->spawn.settings.spawnSetting += 4;
        work->sparkCount++;
    }
    packet = g_nextEffectPacket;
    points[0].coordinates.x = self->position.components.x.parts.units;
    points[0].coordinates.y = self->position.components.y.parts.units;
    points[0].coordinates.z = self->position.components.z.parts.units;
    SeraSparkRing_GetFlashColor(&color, self->spawn.settings.spawnSetting4, self->variant);
    sparkIndex = work->sparkCount;
    while (sparkIndex != 0) {
        sparkIndex--;
        spark = &work->sparks[sparkIndex];
        FIEffectPlacePair(packet, 6, 2 * sparkIndex, 0); /* frame interpolation */
        angle = GetPitchToShort(&points[0].coordinates.x, &spark->x) + ANGLE_90;
        rise = spark->w * SERA_SIN(angle) >> 12;
        reach = spark->w * SERA_COS(angle) >> 12;
        angle = GetHeadingToShort(&points[0].coordinates.x, &spark->x) + ANGLE_90;
        dx = reach * SERA_SIN(angle) >> 12;
        reach = reach * SERA_COS(angle) >> 12;
        spark->x += dx;
        points[1].coordinates.x = spark->x;
        spark->y += rise;
        points[1].coordinates.y = spark->y;
        spark->z += reach;
        points[1].coordinates.z = spark->z;
        packet[1] = color | 0xf0000000;
        packet[3] = 0x22000000;
        packet[2] = points[1].packed.xy;
        packet[4] = points[1].packed.z | 0x20000;
        packet[5] = 0x400000;
        packet[0] = 0x4000;
        packet += 6;
        packet[1] = color | 0xf0000000;
        packet[3] = 0x22000000;
        packet[2] = points[1].packed.xy;
        packet[4] = points[1].packed.z | 0x20000;
        packet[5] = 0x200000;
        packet[0] = 0x4000;
        packet += 6;
    }
    g_nextEffectPacket = packet;
}

/* 0x800EF804 */
void SeraFirstFormSpark_SwirlSpriteSparks(Model *self)
{
    int sparkIndex;
    int rise;
    uint32_t color;
    PaddedShortVector points[2];
    EffectSprite *packet;
    int angle;
    int reach;
    int texU;
    int texRight;
    int dx;
    SparkTrailPoint *spark;
    SeraFirstFormSparkWork *work = SERA_FIRST_FORM_SPARK_WORK(self);

    if ((signed char)self->spawn.settings.spawnSetting4 == 0) {
        RemoveModel(self);
        return;
    }
    self->spawn.settings.spawnSetting4--;
    if (work->sparkCount < 16) {
        work->sparks[work->sparkCount].x =
            (SERA_COS((signed char)self->spawn.settings.spawnSetting << 6) * 0x300 >> 12) +
            self->position.components.x.parts.units;
        work->sparks[work->sparkCount].y = (NEXT_RANDOM2() & 0xff) + self->position.components.y.parts.units;
        work->sparks[work->sparkCount].z =
            (SERA_SIN((signed char)self->spawn.settings.spawnSetting << 6) * 0x300 >> 12) +
            self->position.components.z.parts.units;
        work->sparks[work->sparkCount].w = (signed char)self->spawn.settings.spawnSetting +
                                           (NEXT_RANDOM2() & (signed char)self->spawn.settings.spawnSetting3);
        work->sizes[work->sparkCount] = ((signed char)self->spawn.settings.spawnSetting3 & NEXT_RANDOM2()) + 64;
        self->spawn.settings.spawnSetting += 4;
        work->sparkCount++;
    }
    packet = (EffectSprite *)g_nextEffectPacket;
    points[0].x = self->position.components.x.parts.units;
    points[0].y = self->position.components.y.parts.units;
    points[0].z = self->position.components.z.parts.units;
    SeraSparkRing_GetFlashColor(&color, self->spawn.settings.spawnSetting4, 5);
    sparkIndex = work->sparkCount;
    while (sparkIndex != 0) {
        sparkIndex--;
        spark = &work->sparks[sparkIndex];
        FIEffectPlace(packet, sparkIndex, 0); /* frame interpolation */
        if (g_eventScene.cueTime > 220) {
            angle = GetPitchToShort(&points[0].x, &spark->x) + ANGLE_90;
            rise = spark->w * SERA_SIN(angle) >> 12;
            reach = spark->w * SERA_COS(angle) >> 10;
            angle = GetHeadingToShort(&points[0].x, &spark->x) - 1280;
            dx = reach * SERA_SIN(angle) >> 12;
            reach = reach * SERA_COS(angle) >> 12;
            spark->x += dx;
            points[1].x = spark->x << g_mapScaleShift;
            spark->y += rise;
            points[1].y = spark->y << g_mapScaleShift;
            spark->z += reach;
            points[1].z = spark->z << g_mapScaleShift;
        } else {
            angle = GetPitchToShort(&points[0].x, &spark->x) + ANGLE_90;
            rise = spark->w * SERA_SIN(angle) >> 12;
            reach = spark->w * SERA_COS(angle) >> 12;
            angle = GetHeadingToShort(&points[0].x, &spark->x) - ANGLE_90;
            dx = reach * SERA_SIN(angle) >> 12;
            reach = reach * SERA_COS(angle) >> 12;
            spark->x += dx;
            points[1].x = spark->x << g_mapScaleShift;
            spark->y += rise;
            points[1].y = spark->y << g_mapScaleShift;
            spark->z += reach;
            points[1].z = spark->z << g_mapScaleShift;
        }
        texU = (signed char)self->spawn.settings.spawnSetting2 << 5;
        texRight = texU + 0x1f;
        packet->colorCode = color | 0x2e000000;
        packet->xy = ((uint16_t)points[1].y << 16) | (uint16_t)points[1].x;
        packet->z = (uint16_t)points[1].z;
        packet->uv0Clut = texU | 0x3c78a000;
        packet->uv1Tpage = texRight | 0x2ea000;
        packet->uv2 = texU | 0xbf00;
        packet->uv3 = texRight | 0xbf00;
        packet->sizeAngle = work->sizes[sparkIndex];
        packet->x3y3 = 0;
        packet++;
    }
    g_nextEffectPacket = (uint32_t *)packet;
}

/* 0x800F0434 */
void SeraFirstFormSpark_SpiralScatteredSparks(Model *self)
{
    int sparkIndex;
    int rise;
    uint32_t color;
    PackedPoint points[2];
    int distance;
    int reach;
    int dx;
    int angle;
    SparkTrailPoint *spark;
    uint32_t *packet;
    SeraFirstFormSparkWork *work = SERA_FIRST_FORM_SPARK_WORK(self);

    if ((signed char)self->spawn.settings.spawnSetting4 == 0) {
        RemoveModel(self);
        return;
    }
    self->spawn.settings.spawnSetting4--;
    if (work->sparkCount < 16) {
        distance = (NEXT_RANDOM2() >> 8) & 0x3ff;
        work->sparks[work->sparkCount].x =
            (distance * SERA_COS((signed char)self->spawn.settings.spawnSetting << 6) >> 12) +
            self->position.components.x.parts.units;
        work->sparks[work->sparkCount].y = (NEXT_RANDOM2() & 0xff) + self->position.components.y.parts.units;
        work->sparks[work->sparkCount].z =
            (distance * SERA_SIN((signed char)self->spawn.settings.spawnSetting << 6) >> 12) +
            self->position.components.z.parts.units;
        work->sparks[work->sparkCount].w = (signed char)self->spawn.settings.spawnSetting +
                                           (NEXT_RANDOM2() & (signed char)self->spawn.settings.spawnSetting3);
        work->sizes[work->sparkCount] = (self->spawn.settings.spawnSetting3 & NEXT_RANDOM2()) + 10;
        self->spawn.settings.spawnSetting += 4;
        work->sparkCount++;
    }
    packet = g_nextEffectPacket;
    points[0].coordinates.x = self->position.components.x.parts.units;
    points[0].coordinates.y = self->position.components.y.parts.units;
    points[0].coordinates.z = self->position.components.z.parts.units;
    SeraSparkRing_GetFlashColor(&color, self->spawn.settings.spawnSetting4, self->variant);
    sparkIndex = work->sparkCount;
    while (sparkIndex != 0) {
        sparkIndex--;
        spark = &work->sparks[sparkIndex];
        FIEffectPlace(packet, sparkIndex, 0); /* frame interpolation */
        angle = GetPitchToShort(&points[0].coordinates.x, &spark->x) + ANGLE_90;
        rise = spark->w * SERA_SIN(angle) >> 13;
        reach = spark->w * SERA_COS(angle) >> 12;
        angle = GetHeadingToShort(&points[0].coordinates.x, &spark->x) + ANGLE_90;
        dx = reach * SERA_SIN(angle) >> 12;
        reach = reach * SERA_COS(angle) >> 12;
        spark->x += dx;
        points[1].coordinates.x = spark->x;
        spark->y += rise;
        points[1].coordinates.y = spark->y;
        spark->z += reach;
        points[1].coordinates.z = spark->z;
        packet[1] = color | 0xf0000000;
        packet[3] = 0x22000000;
        packet[2] = points[1].packed.xy;
        packet[4] = points[1].packed.z | 0x40000;
        packet[5] = work->sizes[sparkIndex] << 16;
        packet[0] = 0x4000;
        packet += 6;
    }
    g_nextEffectPacket = packet;
}

/* 0x800EFC78 */
void SeraFirstFormSpark_CircleThenSpiralUp(Model *self)
{
    int angle;
    int sparkIndex;
    int rise;
    int reach;
    uint32_t *packet;
    uint32_t color;
    PackedPoint points[2];
    SparkTrailPoint *spark;
    int dx;
    SeraFirstFormSparkWork *work = SERA_FIRST_FORM_SPARK_WORK(self);

    if (self->phase == 0) {
        work->sparkCount = 0;
        angle = (NEXT_RANDOM2() & ANGLE_MASK) >> 6;
        while (work->sparkCount < 16) {
            work->sparks[work->sparkCount].x =
                (SERA_COS(angle << 6) * 0x300 >> 12) + self->position.components.x.parts.units;
            work->sparks[work->sparkCount].y = self->position.components.y.parts.units;
            work->sparks[work->sparkCount].z =
                (SERA_SIN(angle << 6) * 0x300 >> 12) + self->position.components.z.parts.units;
            work->sparks[work->sparkCount].w = 16;
            work->sizes[work->sparkCount] = angle;
            angle += 4;
            work->sparkCount++;
        }
        self->phase++;
        work->timer = 400;
    }
    if (work->timer == 0) {
        RemoveModel(self);
        return;
    }
    work->timer--;
    packet = g_nextEffectPacket;
    points[0].coordinates.x = self->position.components.x.parts.units;
    points[0].coordinates.y = self->position.components.y.parts.units;
    points[0].coordinates.z = self->position.components.z.parts.units;
    SeraSparkRing_GetFlashColor(&color, (uint8_t)work->timer, 4);
    sparkIndex = work->sparkCount;
    while (sparkIndex != 0) {
        sparkIndex--;
        spark = &work->sparks[sparkIndex];
        if (work->timer < 300) {
            angle = GetPitchToShort(&points[0].coordinates.x, &spark->x) + ANGLE_90;
            rise = spark->w * SERA_SIN(angle) >> 12;
            reach = spark->w * SERA_COS(angle) >> 12;
            angle = GetHeadingToShort(&points[0].coordinates.x, &spark->x) + ANGLE_90;
            dx = reach * SERA_SIN(angle) >> 12;
            reach = reach * SERA_COS(angle) >> 12;
            spark->x += dx;
            points[1].coordinates.x = spark->x;
            spark->y += rise;
            points[1].coordinates.y = spark->y;
            spark->z += reach;
            points[1].coordinates.z = spark->z;
        } else {
            angle = GetHeadingToShort(&points[0].coordinates.x, &spark->x) - ANGLE_90;
            dx = spark->w * SERA_SIN(angle) >> 12;
            reach = spark->w * SERA_COS(angle) >> 12;
            spark->x += dx;
            points[1].coordinates.x = spark->x;
            points[1].coordinates.y = spark->y;
            spark->z += reach;
            points[1].coordinates.z = spark->z;
        }
        packet[1] = color | 0xf0000000;
        FIEffectColorsJumped(packet, work->timer == 255); /* frame interpolation */
        packet[3] = 0x22000000;
        packet[2] = points[1].packed.xy;
        packet[4] = points[1].packed.z | 0x40000;
        packet[5] = 0x400000;
        packet[0] = 0x4000;
        packet += 6;
        packet[1] = color | 0xf0000000;
        FIEffectColorsJumped(packet, work->timer == 255); /* frame interpolation */
        packet[3] = 0x22000000;
        packet[2] = points[1].packed.xy;
        packet[4] = points[1].packed.z | 0x40000;
        packet[5] = 0x200000;
        packet[0] = 0x4000;
        packet += 6;
    }
    g_nextEffectPacket = packet;
}

/* 0x800F006C */
void SeraFirstFormSpark_PullSparksInward(Model *self)
{
    uint32_t color;
    int rise;
    PackedPoint points[2];
    uint32_t *packet;
    SparkTrailPoint *spark;
    int i;
    int angle;
    int reach;
    int size;
    int dx;
    SeraFirstFormSparkWork *work = SERA_FIRST_FORM_SPARK_WORK(self);

    if ((signed char)self->spawn.settings.spawnSetting4 == 0) {
        RemoveModel(self);
        return;
    }
    self->spawn.settings.spawnSetting4--;
    if (work->sparkCount < 16) {
        angle = (NEXT_RANDOM2() & 0x1ff) + 768;
        work->sparks[work->sparkCount].x = (SERA_COS(angle) * 0x4b0 >> 12) + self->position.components.x.parts.units;
        work->sparks[work->sparkCount].y = (NEXT_RANDOM2() & 0xf) + self->position.components.y.parts.units;
        work->sparks[work->sparkCount].z = (SERA_SIN(angle) * 0x4b0 >> 12) + self->position.components.z.parts.units;
        work->sparks[work->sparkCount].w = (signed char)self->spawn.settings.spawnSetting2 + (NEXT_RANDOM2() & 0x1f);
        work->sizes[work->sparkCount] = ((NEXT_RANDOM2() >> 8) & self->spawn.settings.spawnSetting3) + 3;
        work->sparkCount++;
    }
    packet = g_nextEffectPacket;
    points[0].coordinates.x = self->position.components.x.parts.units;
    points[0].coordinates.y = self->position.components.y.parts.units;
    points[0].coordinates.z = self->position.components.z.parts.units;
    SeraSparkRing_GetFlashColor(&color, self->spawn.settings.spawnSetting4, self->variant);
    i = work->sparkCount;
    while (i != 0) {
        i--;
        spark = &work->sparks[i];
        FIEffectPlacePair(packet, 6, 2 * i, 0); /* frame interpolation */
        angle = GetPitchToShort(&points[0].coordinates.x, &spark->x) + ANGLE_90;
        rise = spark->w * SERA_SIN(angle) >> 14;
        reach = spark->w * SERA_COS(angle) >> 9;
        angle = GetHeadingToShort(&points[0].coordinates.x, &spark->x) + ANGLE_180;
        dx = reach * SERA_SIN(angle) >> 12;
        reach = reach * SERA_COS(angle) >> 12;
        spark->x += dx;
        points[1].coordinates.x = spark->x;
        spark->y += rise;
        points[1].coordinates.y = spark->y;
        spark->z += reach;
        points[1].coordinates.z = spark->z;
        size = (uint8_t)work->sizes[i];
        packet[1] = color | 0xf0000000;
        packet[3] = 0x22000000;
        packet[2] = points[1].packed.xy;
        packet[4] = points[1].packed.z | 0x20000;
        packet[5] = size << 24 >> 8;
        packet[0] = 0x4000;
        packet += 6;
        packet[1] = color | 0xf0000000;
        packet[3] = 0x22000000;
        packet[2] = points[1].packed.xy;
        packet[4] = points[1].packed.z | 0x20000;
        packet[5] = size << 24 >> 7;
        packet[0] = 0x4000;
        packet += 6;
    }
    g_nextEffectPacket = packet;
}

extern void (*g_seraFirstFormSparkStates[])(Model *self, uint8_t *sparks);

/* 0x800EF1DC */
void UpdateSeraFirstFormSpark(Model *self)
{
    g_seraFirstFormSparkStates[self->state](self, COMMON_MODEL_WORK_DATA(self)->hitSparks.work);
}
