#include "angles.h"
#include "callbacks_entity.h"
#include "collision_shape.h"
#include "common_unit_work.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "player.h"
#include "random.h"
#include "scalar_types.h"
#include "sera_laser_beam.h"
#include "state_tables.h"
#include "packet_tags.h"
#include "sera_ray_drawing.h"
#include "sera_spark_ring_work.h"
#include "struct_copies.h"
#include "effect_sprite.h"
#include "weapon_functions.h"
#include "hit_record.h"
#include <INLINE_C.H>
#include "rising_smoke_puffs.h"
#include "effect_functions.h"
#include "entity_dispatch.h"

/* 0x800F0924 */
void SeraLaserBeam_Init(Model *self, SeraLaserBeamWork *data)
{
    EntityBody *parent;
    parent = self->spawn.owner;
    data->timer = 4;
    data->owner = parent;
    data->segmentCount = 0;
    data->partIndex = self->position.components.x.parts.units;
    data->partHeight = self->position.components.y.parts.units;
    data->partRadius = self->position.components.z.parts.units;
    self->collisionShape = &g_seraLaserBeamCollisionShape;
    self->entityCollision = 0;
    data->hit.flags = 0;
    self->state++;
}

/* 0x800F0350 */
void SeraSparkRing_GetFlashColor(uint32_t *out, uint32_t phase, uint32_t mode)
{
    uint32_t red, green, blue;
    if (phase > 7) {
        phase &= 7;
        if (phase < 4)
            phase = 7 - phase;
    }
    phase <<= 5;
    phase *= 255;
    phase >>= 8;
    green = phase;
    red = green;
    blue = green;
    switch (mode) {
        case 0:
            *out = red | ((green & 0xfe) << 7) | ((blue & 0xfe) << 15);
            break;
        case 1:
            *out = (red >> 1) | ((green & 0xfe) << 7) | ((blue & 0xff) << 16);
            break;
        case 2:
            *out = (red >> 1) | ((green & 0xff) << 8) | ((blue & 0xfe) << 15);
            break;
        case 3:
            *out = red | ((green & 0xff) << 8) | ((blue & 0xfe) << 15);
            break;
        case 4:
            *out = (red >> 1) | ((green & 0xff) << 8) | ((blue & 0xff) << 16);
            break;
        case 5:
            *out = (red >> 2) | ((green & 0xfc) << 6) | ((blue & 0xfc) << 14);
            break;
    }
}

/* 0x800EF7CC */
void SeraSparkRing_Init(Model *self)
{
    self->flags &= ~ENTITY_VISIBLE;
    SERA_SPARK_RING_WORK(self)->sparkCount = 0;
    switch (self->statsRow) {
        case 0:
            ENTITY_START_STATE(self, 1);
            break;
        case 1:
            ENTITY_START_STATE(self, 2);
            break;
        case 2:
            ENTITY_START_STATE(self, 3);
            break;
    }
}

/* 0x800F1470 */
void SeraLaserBeam_DrawWallHitGlow(const void *self, const void *data, EntityPosition *point)
{
    uint32_t *packet;
    packet = g_nextEffectPacket;
    packet[1] = 0xf0ffffff;
    packet[3] = 0x22000000;
    packet[2] = (uint16_t)point->x.parts.units;
    packet[4] = (uint16_t)point->z.parts.units | 0x20000;
    packet[5] = 0x400000;
    packet[0] = 0x4000;
    packet += 6;
    packet[1] = 0xf0ffffff;
    packet[3] = 0x22000000;
    packet[2] = (uint16_t)point->x.parts.units;
    packet[4] = 0x30000 | (uint16_t)point->z.parts.units;
    packet[5] = 0x200000;
    packet[0] = 0x4000;
    packet += 6;
    g_nextEffectPacket = packet;
}

/* 0x800F0984 */
void SeraLaserBeam_GlowAtParentPart(Model *self, SeraLaserBeamWork *data)
{
    SeraLaserBeam_FollowParentPart(self, data);
    SeraLaserBeam_DrawGlowSprites(self, data);
    data->timer--;
    if (data->timer == 0) {
        data->timer = 8;
        self->state++;
    }
}

/* 0x800F09F0 */
void SeraLaserBeam_FireBeamToWall(Model *self, SeraLaserBeamWork *data)
{
    LongVector step;
    EntityPosition start;
    EntityPosition tip;
    ShortVector startUnits;
    ShortVector tipUnits;
    EntityRotation angles;
    int collisionGroup;
    int i;

    SeraLaserBeam_FollowParentPart(self, data);
    angles.pitch = self->rotation.pitch;
    angles.heading = data->owner->rotation.heading - self->rotation.heading - ANGLE_90;
    angles.roll = self->rotation.roll;
    step = RotateVectorYXZ(&angles, 0, 0, 2048);
    tip = self->position.coordinates;
    start = tip;
    collisionGroup = GetEntityCollisionGroup(self->index);
    for (i = 0; i < 7; i++) {
        tip.x.value += step.x;
        tip.y.value += step.y;
        tip.z.value += step.z;
        if (TestLineMapCollision(&tip, &start, self->collisionShape, collisionGroup) < 0) {
            SeraLaserBeam_DrawWallHitGlow(self, data, &tip);
            break;
        }
    }
    data->segmentCount = i + 1;
    SeraLaserBeam_DrawBeam(self, data);
    if (data->owner->subPhase != 0) {
        startUnits.x = start.x.parts.units;
        startUnits.y = start.y.parts.units;
        startUnits.z = start.z.parts.units;
        tipUnits.x = tip.x.parts.units;
        tipUnits.y = tip.y.parts.units;
        tipUnits.z = tip.z.parts.units;
        AddHitCapsule(&startUnits.x, 8, &tipUnits.x, 8, &data->hit, (uint32_t)self->index << 24 | 0x603000,
                      g_entityStats[data->owner->type]->shotDamage | HIT_ATTACK);
    } else {
        if (--data->timer == 0) {
            RemoveModel(self);
        }
    }
}

/* 0x800F0C14 */
void SeraLaserBeam_DrawGlowSprites(Model *self, SeraLaserBeamWork *data)
{
    uint32_t *packet;
    int size;
    int shade;
    uint32_t color;
    int ringSize;

    packet = g_nextEffectPacket;
    size = (5 - data->timer) * 16;
    packet[1] = 0xf0ffffff;
    packet[3] = 0x22000000;
    packet[2] =
        *(uint16_t *)&self->position.components.x.parts.units | (uint32_t)self->position.components.y.parts.units << 16;
    packet[4] = *(uint16_t *)&self->position.components.z.parts.units | 0x20000;
    packet[5] = (size * 2) << 16;
    packet[0] = 0x4000;
    packet += 6;
    packet[1] = 0xf0ffffff;
    packet[3] = 0x22000000;
    packet[2] =
        *(uint16_t *)&self->position.components.x.parts.units | (uint32_t)self->position.components.y.parts.units << 16;
    packet[4] = *(uint16_t *)&self->position.components.z.parts.units | 0x30000;
    packet[5] = size << 16;
    packet[0] = 0x4000;
    packet += 6;
    shade = (5 - data->timer) * 8 + 31;
    ringSize = data->timer * 16 + 64;
    color = (shade << 18) | 0x22000000 | (shade << 8);
    packet[1] = 0xf0000000;
    packet[3] = color;
    packet[2] =
        *(uint16_t *)&self->position.components.x.parts.units | (uint32_t)self->position.components.y.parts.units << 16;
    packet[4] = *(uint16_t *)&self->position.components.z.parts.units | 0x20000;
    packet[5] = ringSize << 16 | (ringSize + 8);
    packet[0] = 0x4000;
    packet += 6;
    packet[1] = 0xf0000000;
    packet[3] = color;
    packet[2] =
        *(uint16_t *)&self->position.components.x.parts.units | (uint32_t)self->position.components.y.parts.units << 16;
    packet[4] = *(uint16_t *)&self->position.components.z.parts.units | 0x20000;
    packet[5] = ringSize << 16 | (ringSize - 8);
    packet[0] = 0x4000;
    packet += 6;
    g_nextEffectPacket = packet;
}

/* 0x800EF834 */
void SeraSparkRing_AddGlowsOneByOne(Model *self)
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
    short distance;
    SeraSparkRingWork *work = SERA_SPARK_RING_WORK(self);

    if ((signed char)self->spawn.settings.spawnSetting4 == 0) {
        RemoveModel(self);
        return;
    }
    self->spawn.settings.spawnSetting4--;
    if (work->sparkCount < 8) {
        distance = (signed char)self->spawn.settings.spawnSetting + 224;
        work->sparks[work->sparkCount].x =
            (distance * SERA_COS(work->sparkCount * 512) >> 12) + self->position.components.x.parts.units;
        work->sparks[work->sparkCount].y = (NEXT_RANDOM2() & 0xff) + self->position.components.y.parts.units;
        work->sparks[work->sparkCount].z =
            (distance * SERA_SIN(work->sparkCount * 512) >> 12) + self->position.components.z.parts.units;
        work->sparks[work->sparkCount].w = (signed char)self->spawn.settings.spawnSetting2 << 1;
        work->sizes[work->sparkCount] = (self->spawn.settings.spawnSetting3 & NEXT_RANDOM2()) + 3;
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
        packet[4] = points[1].packed.z | 0x30000;
        packet[5] = 0x400000;
        packet[0] = 0x4000;
        packet += 6;
        packet[1] = color | 0xf0000000;
        packet[3] = 0x22000000;
        packet[2] = points[1].packed.xy;
        packet[4] = points[1].packed.z | 0x30000;
        packet[5] = 0x200000;
        packet[0] = 0x4000;
        packet += 6;
    }
    g_nextEffectPacket = packet;
}

/* 0x800EFBC0 */
void SeraSparkRing_SpiralSpriteSparks(Model *self)
{
    int sparkIndex;
    int rise;
    uint32_t color;
    PaddedShortVector points[2];
    short distance;
    EffectSprite *packet;
    int angle;
    int reach;
    int texU;
    int texRight;
    int dx;
    SparkTrailPoint *spark;
    SeraSparkRingWork *work = SERA_SPARK_RING_WORK(self);

    if ((signed char)self->spawn.settings.spawnSetting4 == 0) {
        RemoveModel(self);
        return;
    }
    self->spawn.settings.spawnSetting4--;
    if (work->sparkCount < 16) {
        distance = ((NEXT_RANDOM2() >> 4) & 0x7f) + 224;
        work->sparks[work->sparkCount].x =
            (distance * SERA_COS((signed char)self->spawn.settings.spawnSetting << 6) >> 12) +
            self->position.components.x.parts.units;
        work->sparks[work->sparkCount].y = (NEXT_RANDOM2() & 0xff) + self->position.components.y.parts.units;
        work->sparks[work->sparkCount].z =
            (distance * SERA_SIN((signed char)self->spawn.settings.spawnSetting << 6) >> 12) +
            self->position.components.z.parts.units;
        work->sparks[work->sparkCount].w = (signed char)self->spawn.settings.spawnSetting +
                                           (NEXT_RANDOM2() & (signed char)self->spawn.settings.spawnSetting3);
        work->sizes[work->sparkCount] = ((signed char)self->spawn.settings.spawnSetting3 & NEXT_RANDOM2()) + 40;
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

/* 0x800EFFD8 */
void SeraSparkRing_BurstGlowRing(Model *self)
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
    SeraSparkRingWork *work = SERA_SPARK_RING_WORK(self);

    if ((signed char)self->spawn.settings.spawnSetting4 == 0) {
        RemoveModel(self);
        return;
    }
    self->spawn.settings.spawnSetting4--;
    if (self->phase == 0) {
        work->sparkCount = 0;
        angle = (NEXT_RANDOM2() & ANGLE_MASK) >> 6;
        while (work->sparkCount < 16) {
            work->sparks[work->sparkCount].x =
                (SERA_COS(angle << 6) * 0xe0 >> 13) + self->position.components.x.parts.units;
            work->sparks[work->sparkCount].y = self->position.components.y.parts.units;
            work->sparks[work->sparkCount].z =
                (SERA_SIN(angle << 6) * 0xe0 >> 13) + self->position.components.z.parts.units;
            work->sparks[work->sparkCount].w = 16;
            work->sizes[work->sparkCount] = angle;
            angle += 4;
            work->sparkCount++;
        }
        self->phase++;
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
        angle = GetPitchToShort(&points[0].coordinates.x, &spark->x) + ANGLE_90;
        rise = spark->w * SERA_SIN(angle) >> 12;
        reach = spark->w * SERA_COS(angle) >> 12;
        angle = GetHeadingToShort(&points[0].coordinates.x, &spark->x) - ANGLE_90;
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
        packet[5] = 0x400000;
        packet[0] = 0x4000;
        packet += 6;
        packet[1] = color | 0xf0000000;
        packet[3] = 0x22000000;
        packet[2] = points[1].packed.xy;
        packet[4] = points[1].packed.z | 0x40000;
        packet[5] = 0x200000;
        packet[0] = 0x4000;
        packet += 6;
    }
    g_nextEffectPacket = packet;
}

extern void (*g_seraLaserBeamStates[])(Model *self, SeraLaserBeamWork *data);

/* 0x800F08E8 */
void UpdateSeraLaserBeam(Model *self)
{
    g_seraLaserBeamStates[self->state](self, (SeraLaserBeamWork *)&self->matrix);
}

extern ModelFunc g_seraSparkRingStates[4];

/* 0x800EF790 */
void UpdateSeraSparkRing(Model *self)
{
    ENTITY_HANDLER(self, g_seraSparkRingStates, state)(self);
}
