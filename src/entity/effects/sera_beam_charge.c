#include "angles.h"
#include "attached_flame_work.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "common_entity_dispatchers.h"
#include "common_unit_work.h"
#include "effect_functions.h"
#include "effects_small.h"
#include "electric_ball.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_views.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "gpu_primitives.h"
#include "libgpu.h"
#include "map_piece.h"
#include "model_part_transform_views.h"
#include "packet_tags.h"
#include "player_record.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "screen_fade_tasks.h"
#include "sera_beam_charge.h"
#include "sera_missile_glow_work.h"
#include "sera_particle_work.h"
#include "sera_ray_drawing.h"
#include "ps1_libgte.h"
#include "sound_names.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "world_functions.h"
#include <INLINE_C.H>

/* 0x800EDD4C */
void SeraBeamCharge_GatherSparks(Model *self, SeraParticleWork *data)
{
    PaddedShortVector point;
    uint32_t i;
    uint32_t random;
    SceneObject *child;
    if (data->owner->subPhase == 0) {
        RemoveModel(self);
        return;
    }
    --data->timeLeft;
    if (data->timeLeft != 0) {
        if (self->variant == 0)
            SeraBeamCharge_DrawSparkRing(self, data);
        else
            SeraBeamCharge_DrawRadiatingRays(self, data);
        return;
    }
    if (self->variant == 0) {
        child = CreateStageObject();
        if (child != 0) {
            child->flags = 1;
            child->type = 0x2b;
            child->subtype = 0;
            child->variant = 0;
            child->spawnFlags |= 2;
            child->spawn.owner = data->owner;
        }
        if (data->owner->subPhase != 0)
            data->owner->subPhase = 2;
        point = SeraBeamCharge_GetPart7Point(self, data);
        self->position.components.x.value = point.x << 16;
        self->position.components.y.value = point.y << 16;
        self->position.components.z.value = point.z << 16;
        for (i = 0; i < 32; i++) {
            random = NEXT_RANDOM2();
            data->angles[i] = ((i << 7) + (random & 0x7f)) & ANGLE_MASK;
            random = NEXT_RANDOM2();
            data->radii[i] = (random & 0x7f) + 32;
            random = NEXT_RANDOM2();
            data->lengths[i] = (random & 0x7f) - 64;
        }
        data->timeLeft = 4;
        SeraBeamCharge_DrawLayeredGlow(self, data);
        ++self->state;
        return;
    }
    RemoveModel(self);
}

/* 0x800EDFD8 */
void SeraBeamCharge_FlickerUntilFired(Model *self, SeraParticleWork *data)
{
    uint8_t state = data->owner->subPhase;
    if (!state || state == 3)
        ++self->state;
    SeraBeamCharge_DrawFlickeringGlow(self, data);
}

/* 0x800EE028 */
void SeraBeamCharge_FadeOut(Model *self, SeraParticleWork *data)
{
    --data->timeLeft;
    if (data->timeLeft) {
        SeraBeamCharge_DrawFlickeringGlow(self, data);
        return;
    }
    RemoveModel(self);
}

/* The sparks' own data starts at rotation and runs past it. */
/* 0x800EF064 */
void UpdateSeraBeamFloorSparks(Model *self)
{
    g_seraBeamFloorSparksStates[self->state](self, (SeraParticleWork *)&self->rotation);
}

/* 0x800EF0A0 */
void SeraBeamFloorSparks_Init(Model *self, SeraParticleWork *data)
{
    uint32_t i;
    uint32_t random;
    data->owner = self->spawn.owner;
    data->timeLeft = 4;
    data->particleSetting = 0;
    for (i = 0; i < 32; i++) {
        random = NEXT_RANDOM2();
        data->angles[i] = ((i << 7) + (random & 0x7f)) & ANGLE_MASK;
        random = NEXT_RANDOM2();
        data->radii[i] = (random & 0x7f) + 64;
        random = NEXT_RANDOM2();
        data->lengths[i] = (random & 0x3f) + 16;
    }
    DrawSeraBeamFloorSparks(self, data);
    self->state++;
}

/* 0x800EDB80 */
void SeraBeamCharge_Init(Model *self, SeraParticleWork *data)
{
    uint32_t i;
    data->owner = self->spawn.owner;
    data->timeLeft = 47;
    data->particleSetting = 0;
    if (self->variant == 0) {
        for (i = 0; i < 32; i++) {
            data->angles[i] = ((i << 7) + (NEXT_RANDOM2() & 0x7f)) & ANGLE_MASK;
            data->radii[i] = (NEXT_RANDOM2() & 0x7f) + 64;
            data->lengths[i] = (NEXT_RANDOM2() & 0x3f) + 16;
        }
        SeraBeamCharge_DrawSparkRing(self, data);
        PlaySoundAt(SOUND_SERA_BEAM_CHARGE, &self->position.coordinates);
    } else {
        for (i = 0; i < 32; i++) {
            data->angles[i] = ((i << 7) + (NEXT_RANDOM2() & 0x7f)) & ANGLE_MASK;
            data->radii[i] = (NEXT_RANDOM2() & 0xf) + 16;
            data->lengths[i] = (NEXT_RANDOM2() & 0x7f) + 64;
        }
        SeraBeamCharge_DrawRadiatingRays(self, data);
    }
    self->state++;
}

/* 0x800EEDBC */
void SeraBeamCharge_DrawFlickeringGlow(Model *self, SeraParticleWork *data)
{
    PaddedShortVector point;
    ElectricBallScreenPoint screen;
    uint16_t depth;
    uint32_t *packet;
    int scale;
    uint32_t size;
    point = SeraBeamCharge_GetPart7Point(self, data);
    if (TransformPlayerRenderVector(&point.x, &screen.x) >= 0) {
        scale = ProjectRenderVector(&point.x, (data->timeLeft << 4) + 128, (short *)&depth);
        if (scale != 0) {
            packet = g_nextEffectPacket;
            size = scale * 3 >> 1;
            GPU_PACKET_FIELD(packet, EffectPacket, c) = 0xf4ffffff;
            GPU_PACKET_FIELD(packet, EffectPacket, mode) = 0x22000000;
            CopyScreenPoint(&GPU_PACKET_FIELD(packet, EffectPacket, xy), &screen); /* frame interpolation */
            GPU_PACKET_FIELD(packet, EffectPacket, z) = depth | 0x20000;
            GPU_PACKET_FIELD(packet, EffectPacket, tag) = 0x4000;
            GPU_PACKET_FIELD(packet, EffectPacket, tex) = size << 16;
            packet += GPU_PACKET_WORDS(EffectPacket);
            size = scale * ((NEXT_RANDOM2() & 0x1f) + 320) >> 8;
            GPU_PACKET_FIELD(packet, EffectPacket, c) = 0xf400ffff;
            GPU_PACKET_FIELD(packet, EffectPacket, mode) = 0x22000000;
            CopyScreenPoint(&GPU_PACKET_FIELD(packet, EffectPacket, xy), &screen); /* frame interpolation */
            GPU_PACKET_FIELD(packet, EffectPacket, z) = depth | 0x20000;
            GPU_PACKET_FIELD(packet, EffectPacket, tag) = 0x4000;
            GPU_PACKET_FIELD(packet, EffectPacket, tex) = size << 16;
            packet += GPU_PACKET_WORDS(EffectPacket);
            size = scale * ((NEXT_RANDOM2() & 0x1f) + 512) >> 8;
            GPU_PACKET_FIELD(packet, EffectPacket, c) = 0xf4ffff00;
            GPU_PACKET_FIELD(packet, EffectPacket, mode) = 0x42000000;
            CopyScreenPoint(&GPU_PACKET_FIELD(packet, EffectPacket, xy), &screen); /* frame interpolation */
            GPU_PACKET_FIELD(packet, EffectPacket, z) = depth | 0x20000;
            GPU_PACKET_FIELD(packet, EffectPacket, tag) = 0x4000;
            GPU_PACKET_FIELD(packet, EffectPacket, tex) = size << 16;
            packet += GPU_PACKET_WORDS(EffectPacket);
            size = scale * ((NEXT_RANDOM2() & 7) + 768) >> 8;
            GPU_PACKET_FIELD(packet, EffectPacket, c) = 0xf4101000;
            GPU_PACKET_FIELD(packet, EffectPacket, mode) = 0x22000000;
            CopyScreenPoint(&GPU_PACKET_FIELD(packet, EffectPacket, xy), &screen); /* frame interpolation */
            GPU_PACKET_FIELD(packet, EffectPacket, z) = depth | 0x10000;
            GPU_PACKET_FIELD(packet, EffectPacket, tex) = (size - 2) << 16 | size;
            GPU_PACKET_FIELD(packet, EffectPacket, tag) = 0x4000;
            packet += GPU_PACKET_WORDS(EffectPacket);
            GPU_PACKET_FIELD(packet, EffectPacket, c) = 0xf4101000;
            GPU_PACKET_FIELD(packet, EffectPacket, mode) = 0x22000000;
            CopyScreenPoint(&GPU_PACKET_FIELD(packet, EffectPacket, xy), &screen); /* frame interpolation */
            GPU_PACKET_FIELD(packet, EffectPacket, z) = depth | 0x10000;
            GPU_PACKET_FIELD(packet, EffectPacket, tag) = 0x4000;
            GPU_PACKET_FIELD(packet, EffectPacket, tex) = (size + 2) << 16 | size;
            packet += GPU_PACKET_WORDS(EffectPacket);
            g_nextEffectPacket = packet;
        }
    }
}

/* 0x800EF1E8 */
void DrawSeraBeamFloorSparks(Model *self, SeraParticleWork *data)
{
    PaddedShortVector point;
    ElectricBallScreenPoint screen;
    uint16_t depth;
    uint32_t *packet;
    int scale;
    uint32_t size;
    uint16_t brightness;

    point.x = self->position.components.x.parts.units;
    point.y = self->position.components.y.parts.units;
    point.z = self->position.components.z.parts.units;
    if (TransformPlayerRenderVector(&point.x, &screen) < 0) {
        return;
    }
    scale = ProjectRenderVector(&point.x, 80, (short *)&depth);
    if (scale == 0) {
        return;
    }
    brightness = (data->timeLeft << 6) - 1;
    packet = g_nextEffectPacket;
    size = scale * 3 >> 1;
    GPU_PACKET_FIELD(packet, EffectPacket, c) = brightness | 0xf4000000 | (brightness << 8) | (brightness << 16);
    GPU_PACKET_FIELD(packet, EffectPacket, mode) = 0x22000000;
    CopyScreenPoint(&GPU_PACKET_FIELD(packet, EffectPacket, xy), &screen); /* frame interpolation */
    GPU_PACKET_FIELD(packet, EffectPacket, z) = depth | 0x20000;
    GPU_PACKET_FIELD(packet, EffectPacket, tag) = 0x4000;
    GPU_PACKET_FIELD(packet, EffectPacket, tex) = size << 16;
    packet += GPU_PACKET_WORDS(EffectPacket);
    size = scale * ((NEXT_RANDOM2() & 0x1f) + 320) >> 8;
    GPU_PACKET_FIELD(packet, EffectPacket, c) = brightness | 0xf4000000 | (brightness << 8);
    GPU_PACKET_FIELD(packet, EffectPacket, mode) = 0x22000000;
    CopyScreenPoint(&GPU_PACKET_FIELD(packet, EffectPacket, xy), &screen); /* frame interpolation */
    GPU_PACKET_FIELD(packet, EffectPacket, z) = depth | 0x20000;
    GPU_PACKET_FIELD(packet, EffectPacket, tag) = 0x4000;
    GPU_PACKET_FIELD(packet, EffectPacket, tex) = size << 16;
    packet += GPU_PACKET_WORDS(EffectPacket);
    size = scale * ((NEXT_RANDOM2() & 0x1f) + 512) >> 8;
    GPU_PACKET_FIELD(packet, EffectPacket, c) = (brightness << 8) | 0xf4000000 | (brightness << 16);
    GPU_PACKET_FIELD(packet, EffectPacket, mode) = 0x42000000;
    CopyScreenPoint(&GPU_PACKET_FIELD(packet, EffectPacket, xy), &screen); /* frame interpolation */
    GPU_PACKET_FIELD(packet, EffectPacket, z) = depth | 0x20000;
    GPU_PACKET_FIELD(packet, EffectPacket, tag) = 0x4000;
    GPU_PACKET_FIELD(packet, EffectPacket, tex) = size << 16;
    packet += GPU_PACKET_WORDS(EffectPacket);
    g_nextEffectPacket = packet;
}

/* 0x800EF19C */
void SeraBeamFloorSparks_DrawUntilDone(Model *self, SeraParticleWork *data)
{
    --data->timeLeft;
    if (data->timeLeft) {
        DrawSeraBeamFloorSparks(self, data);
        return;
    }
    RemoveModel(self);
}

/* 0x800EE348 */
void SeraBeamCharge_DrawRadiatingRays(Model *self, SeraParticleWork *data)
{
    int matrix[8];
    VECTOR viewPosition;
    uint32_t *firstPacket;
    int angle;
    int rightAngle;
    PaddedShortVector points[4];
    int outerLength;
    int j;
    int outerColor;
    int innerColor;
    int innerLength;
    int leftAngle;
    uint32_t *packet;
    int shift;
    int length;
    int i;
    int sortDepth;
    uint32_t *depthList;
    points[0] = SeraBeamCharge_GetPart7Point(self, data);
    SetRotMatrix(&g_viewMatrix);
    SetTransMatrix(&g_viewMatrix);
    gte_ldv0(&points[0]);
    gte_rt();
    gte_stlvnl(&viewPosition);
    if (viewPosition.z > (int)(g_pointDrawDistance * 4))
        return;
    if (viewPosition.z < 48)
        return;
    matrix[0] = 4096;
    matrix[1] = 0;
    matrix[2] = 4096;
    matrix[3] = 0;
    matrix[4] = 4096;
    matrix[5] = 0;
    matrix[6] = 0;
    matrix[7] = 0;
    SetRotMatrix((MATRIX *)matrix);
    SetTransMatrix((MATRIX *)matrix);
    firstPacket = packet = g_nextPacket;
    packet[1] = 0xe1000220;
    packet[0] = PACKET_TAG(packet + 2, 1);
    packet += 2;
    shift = 12 - g_mapScaleShift;
    points[2].z = viewPosition.z;
    points[1].z = viewPosition.z;
    points[0].z = viewPosition.z;
    for (i = 0; i < 32; i++) {
        if (--data->radii[i] == 0) {
            data->radii[i] = (NEXT_RANDOM2() & 0xf) + 16;
        }
        angle = data->angles[i];
        for (j = 0; j < 2; j++) {
            if (j != 0) {
                leftAngle = angle - 0x10 & ANGLE_MASK;
                rightAngle = angle + 0x10 & ANGLE_MASK;
                innerColor = 0x10;
                outerColor = 0xff;
            } else {
                leftAngle = angle - 8 & ANGLE_MASK;
                rightAngle = angle + 8 & ANGLE_MASK;
                innerColor = 0x80808;
                outerColor = 0x404040;
            }
            length = data->lengths[i] * data->radii[i];
            innerLength = length - (length >> (2 - j));
            outerLength = length + (length >> (2 - j));
            points[2].x = (length * SERA_COS(angle) >> shift) + viewPosition.x;
            points[2].y = (length * SERA_SIN(angle) >> shift) + viewPosition.y;
            points[0].x = (length * SERA_COS(leftAngle) >> shift) + viewPosition.x;
            points[0].y = (length * SERA_SIN(leftAngle) >> shift) + viewPosition.y;
            points[1].x = (innerLength * SERA_COS(angle) >> shift) + viewPosition.x;
            points[1].y = (innerLength * SERA_SIN(angle) >> shift) + viewPosition.y;
            gte_ldv3c(points);
            packet[1] = packet[7] = 0x3a000000;
            gte_rtpt_b();
            packet[3] = innerColor;
            packet[5] = outerColor;
            gte_stsxy3_g3((struct POLY_G3 *)packet);
            points[0].x = (length * SERA_COS(rightAngle) >> shift) + viewPosition.x;
            points[0].y = (length * SERA_SIN(rightAngle) >> shift) + viewPosition.y;
            gte_ldv0(&points[0]);
            gte_rtps();
            packet[0] = PACKET_TAG(packet + 9, 8);
            gte_stsxy(packet + 8);
            points[0].x = (length * SERA_COS(leftAngle) >> shift) + viewPosition.x;
            points[0].y = (length * SERA_SIN(leftAngle) >> shift) + viewPosition.y;
            points[1].x = (outerLength * SERA_COS(angle) >> shift) + viewPosition.x;
            points[1].y = (outerLength * SERA_SIN(angle) >> shift) + viewPosition.y;
            gte_ldv3c(points);
            packet[10] = packet[0x10] = 0x3a000000;
            gte_rtpt_b();
            packet[0xc] = innerColor;
            packet[0xe] = outerColor;
            gte_stsxy3_g3((struct POLY_G3 *)(packet + 9));
            points[0].x = (length * SERA_COS(rightAngle) >> shift) + viewPosition.x;
            points[0].y = (length * SERA_SIN(rightAngle) >> shift) + viewPosition.y;
            gte_ldv0(&points[0]);
            gte_rtps();
            packet[9] = PACKET_TAG(packet + 0x12, 8);
            gte_stsxy(packet + 0x11);
            packet += 0x12;
        }
    }
    sortDepth = (viewPosition.z - (innerLength > outerLength ? innerLength : outerLength)) >> 2;
    if (sortDepth <= 0)
        sortDepth = 1;
    depthList = &g_orderingTable[sortDepth];
    packet[-9] = *depthList | 0x8000000;
    *depthList = PACKET_ADDRESS(firstPacket);
    g_nextPacket = packet;
}

/* 0x800EDF50 */
void SeraBeamCharge_GrowGlow(Model *self, SeraParticleWork *data)
{
    if (data->owner->subPhase) {
        data->timeLeft--;
        if (data->timeLeft != 0) {
            SeraBeamCharge_DrawLayeredGlow(self, data);
        } else {
            data->timeLeft = 8;
            SeraBeamCharge_DrawFlickeringGlow(self, data);
            self->state++;
        }
    } else {
        RemoveModel(self);
    }
}

/* 0x800EE074 */
void SeraBeamCharge_DrawSparkRing(Model *self, SeraParticleWork *data)
{
    PaddedShortVector center;
    ElectricBallScreenPoint screen;
    ElectricBallScreenPoint point;
    uint16_t depth;
    int scale;
    uint32_t *packet;
    uint32_t brightness;
    uint32_t shade;
    int sparkSize;
    int i;

    center = SeraBeamCharge_GetPart7Point(self, data);
    if (TransformPlayerRenderVector(&center.x, &screen.x) < 0) {
        return;
    }
    scale = ProjectRenderVector(&center.x, 640, (short *)&depth);
    if (scale == 0) {
        return;
    }
    depth -= 32;
    if ((short)depth <= 0) {
        depth = 1;
    }
    brightness = 192 - (data->timeLeft << 2);
    packet = g_nextEffectPacket;
    for (i = 0; i < 32; i++) {
        sparkSize = (scale * data->radii[i] * (data->timeLeft + 8) * 3) >> 15;
        point.x = (sparkSize * *(rcossin_tbl + (data->angles[i] & ANGLE_MASK) * 2 + 1) >> 12) + screen.x;
        point.y = (sparkSize * rcossin_tbl[(data->angles[i] & ANGLE_MASK) * 2] >> 12) + screen.y;
        sparkSize = scale * data->lengths[i] >> 7;
        shade = brightness >> 3;
        GPU_PACKET_FIELD(packet, EffectPacket, c) = shade | 0xf4000000 | (shade << 8);
        GPU_PACKET_FIELD(packet, EffectPacket, mode) = 0x22000000;
        GPU_PACKET_FIELD(packet, EffectPacket, xy) = *(uint32_t *)&point;
        HookScreenPointMadeFrom(&GPU_PACKET_FIELD(packet, EffectPacket, xy), &screen); /* frame interpolation */
        GPU_PACKET_FIELD(packet, EffectPacket, z) = depth | 0x30000;
        GPU_PACKET_FIELD(packet, EffectPacket, tex) = (uint32_t)sparkSize << 16;
        GPU_PACKET_FIELD(packet, EffectPacket, tag) = 0x4000;
        packet += GPU_PACKET_WORDS(EffectPacket);
        if (data->timeLeft < 32) {
            shade = 128 - data->timeLeft * 4;
            sparkSize = scale * data->lengths[i] >> 9;
            GPU_PACKET_FIELD(packet, EffectPacket, c) = shade | 0xf4000000 | (shade << 8) | (shade << 16);
            GPU_PACKET_FIELD(packet, EffectPacket, mode) = 0x22000000;
            GPU_PACKET_FIELD(packet, EffectPacket, xy) = *(uint32_t *)&point;
            HookScreenPointMadeFrom(&GPU_PACKET_FIELD(packet, EffectPacket, xy), &screen); /* frame interpolation */
            GPU_PACKET_FIELD(packet, EffectPacket, z) = depth | 0x40000;
            GPU_PACKET_FIELD(packet, EffectPacket, tex) = (uint32_t)sparkSize << 16;
            GPU_PACKET_FIELD(packet, EffectPacket, tag) = 0x4000;
            packet += GPU_PACKET_WORDS(EffectPacket);
        }
    }
    sparkSize = scale;
    GPU_PACKET_FIELD(packet, EffectPacket, c) = (brightness << 8) | 0xf4000000 | (brightness << 16);
    GPU_PACKET_FIELD(packet, EffectPacket, mode) = 0x42000000;
    CopyScreenPoint(&GPU_PACKET_FIELD(packet, EffectPacket, xy), &screen); /* frame interpolation */
    GPU_PACKET_FIELD(packet, EffectPacket, z) = depth | 0x30000;
    GPU_PACKET_FIELD(packet, EffectPacket, tex) = (uint32_t)sparkSize << 16;
    GPU_PACKET_FIELD(packet, EffectPacket, tag) = 0x4000;
    packet += GPU_PACKET_WORDS(EffectPacket);
    sparkSize = sparkSize * 3 >> 2;
    GPU_PACKET_FIELD(packet, EffectPacket, c) = brightness | 0xf4000000 | (brightness << 8) | (brightness << 16);
    GPU_PACKET_FIELD(packet, EffectPacket, mode) = 0x42000000;
    CopyScreenPoint(&GPU_PACKET_FIELD(packet, EffectPacket, xy), &screen); /* frame interpolation */
    GPU_PACKET_FIELD(packet, EffectPacket, z) = depth | 0x30000;
    GPU_PACKET_FIELD(packet, EffectPacket, tex) = (uint32_t)sparkSize << 16;
    GPU_PACKET_FIELD(packet, EffectPacket, tag) = 0x4000;
    packet += GPU_PACKET_WORDS(EffectPacket);
    g_nextEffectPacket = packet;
}

/* 0x800EE92C */
void SeraBeamCharge_DrawLayeredGlow(Model *self, SeraParticleWork *data)
{
    PaddedShortVector center;
    ElectricBallScreenPoint screen;
    ElectricBallScreenPoint point;
    short z;
    int size;
    int radius;
    int brightness;
    uint32_t color;
    int innerRadius;
    uint32_t *effectPacket;
    uint32_t *packet;
    int i;
    int angle;
    int spread;
    short leftAngle;
    short rightAngle;
    int length;
    uint32_t *orderingTable;
    center = SeraBeamCharge_GetPart7Point(self, data);
    if (TransformPlayerRenderVector(&center.x, &screen.x) < 0) {
        return;
    }
    size = ProjectRenderVector(&center.x, 256, &z);
    if (size == 0) {
        return;
    }
    size = size * (5 - data->timeLeft) >> 1;
    brightness = data->timeLeft << 4;
    effectPacket = g_nextEffectPacket;
    GPU_PACKET_FIELD(effectPacket, EffectPacket, c) = 0xf4ffffff;
    GPU_PACKET_FIELD(effectPacket, EffectPacket, mode) = 0x22000000;
    CopyScreenPoint(&GPU_PACKET_FIELD(effectPacket, EffectPacket, xy), &screen); /* frame interpolation */
    GPU_PACKET_FIELD(effectPacket, EffectPacket, z) = z & 0xffff | 0x20000;
    GPU_PACKET_FIELD(effectPacket, EffectPacket, tag) = 0x4000;
    radius = size * 3 >> 1;
    GPU_PACKET_FIELD(effectPacket, EffectPacket, tex) = radius << 16;
    effectPacket += GPU_PACKET_WORDS(EffectPacket);
    GPU_PACKET_FIELD(effectPacket, EffectPacket, c) = 0xf400ffff;
    GPU_PACKET_FIELD(effectPacket, EffectPacket, mode) = 0x22000000;
    CopyScreenPoint(&GPU_PACKET_FIELD(effectPacket, EffectPacket, xy), &screen); /* frame interpolation */
    GPU_PACKET_FIELD(effectPacket, EffectPacket, z) = z & 0xffff | 0x20000;
    GPU_PACKET_FIELD(effectPacket, EffectPacket, tag) = 0x4000;
    radius = size * 320 >> 8;
    GPU_PACKET_FIELD(effectPacket, EffectPacket, tex) = radius << 16;
    effectPacket += GPU_PACKET_WORDS(EffectPacket);
    GPU_PACKET_FIELD(effectPacket, EffectPacket, c) = 0xf4ffff00;
    GPU_PACKET_FIELD(effectPacket, EffectPacket, mode) = 0x42000000;
    CopyScreenPoint(&GPU_PACKET_FIELD(effectPacket, EffectPacket, xy), &screen); /* frame interpolation */
    GPU_PACKET_FIELD(effectPacket, EffectPacket, z) = z & 0xffff | 0x20000;
    GPU_PACKET_FIELD(effectPacket, EffectPacket, tex) = (size * 512 >> 8) << 16;
    GPU_PACKET_FIELD(effectPacket, EffectPacket, tag) = 0x4000;
    effectPacket += GPU_PACKET_WORDS(EffectPacket);
    radius = size * 1024 >> 8;
    color = 0xf4000000 | (brightness << 8) | (brightness << 16);
    innerRadius = size * 256 >> 8;
    GPU_PACKET_FIELD(effectPacket, EffectPacket, c) = color;
    GPU_PACKET_FIELD(effectPacket, EffectPacket, mode) = 0x42000000;
    CopyScreenPoint(&GPU_PACKET_FIELD(effectPacket, EffectPacket, xy), &screen); /* frame interpolation */
    GPU_PACKET_FIELD(effectPacket, EffectPacket, z) = z & 0xffff | 0x10000;
    GPU_PACKET_FIELD(effectPacket, EffectPacket, tex) = (radius - innerRadius) << 16 | radius;
    GPU_PACKET_FIELD(effectPacket, EffectPacket, tag) = 0x4000;
    effectPacket += GPU_PACKET_WORDS(EffectPacket);
    GPU_PACKET_FIELD(effectPacket, EffectPacket, c) = color;
    GPU_PACKET_FIELD(effectPacket, EffectPacket, mode) = 0x42000000;
    CopyScreenPoint(&GPU_PACKET_FIELD(effectPacket, EffectPacket, xy), &screen); /* frame interpolation */
    GPU_PACKET_FIELD(effectPacket, EffectPacket, z) = z & 0xffff | 0x10000;
    GPU_PACKET_FIELD(effectPacket, EffectPacket, tex) = (radius + innerRadius) << 16 | radius;
    GPU_PACKET_FIELD(effectPacket, EffectPacket, tag) = 0x4000;
    effectPacket += GPU_PACKET_WORDS(EffectPacket);
    g_nextEffectPacket = effectPacket;
    size = ProjectRenderVector(&center.x, ((4 - data->timeLeft) << 8) + 768, &z);
    if (size == 0) {
        return;
    }
    z -= 8;
    if ((short)z <= 0) {
        z = 1;
    }
    effectPacket = g_nextPacket;
    effectPacket[1] = 0xe1000240;
    effectPacket[0] = PACKET_TAG(effectPacket + 2, 1);
    packet = effectPacket + 2;
    for (i = 0; i < 32; i++) {
        spread = (160 - data->radii[i]) * 3 >> 2;
        angle = data->angles[i];
        leftAngle = angle - spread & ANGLE_MASK;
        rightAngle = angle + spread & ANGLE_MASK;
        length = size * data->radii[i] * (8 - data->timeLeft);
        radius = length >> 8;
        innerRadius = length >> 11;
        packet[1] = packet[3] = 0x3a000000;
        packet[5] = packet[7] = (brightness << 8) | (brightness << 16);
        point.x = (radius * SERA_COS(leftAngle) >> 12) + screen.x;
        point.y = (radius * SERA_SIN(leftAngle) >> 12) + screen.y;
        packet[2] = *(uint32_t *)&point;
        point.x = (radius * SERA_COS(rightAngle) >> 12) + screen.x;
        point.y = (radius * SERA_SIN(rightAngle) >> 12) + screen.y;
        packet[4] = *(uint32_t *)&point;
        point.x = (innerRadius * SERA_COS(leftAngle) >> 12) + screen.x;
        point.y = (innerRadius * SERA_SIN(leftAngle) >> 12) + screen.y;
        packet[6] = *(uint32_t *)&point;
        point.x = (innerRadius * SERA_COS(rightAngle) >> 12) + screen.x;
        point.y = (innerRadius * SERA_SIN(rightAngle) >> 12) + screen.y;
        packet[8] = *(uint32_t *)&point;
        packet[0] = PACKET_TAG(packet + 9, 8);
        HookCornersMadeFrom(packet, 15, &screen); /* frame interpolation */
        packet += 9;
    }
    g_nextPacket = packet;
    orderingTable = &g_orderingTable[(short)z];
    packet[-9] = *orderingTable | 0x8000000;
    *orderingTable = PACKET_ADDRESS(effectPacket);
}

/* 0x8010124C */
SeraParticleFunc g_seraBeamChargeStates[5] = {
    SeraBeamCharge_Init,    SeraBeamCharge_GatherSparks, SeraBeamCharge_GrowGlow, SeraBeamCharge_FlickerUntilFired,
    SeraBeamCharge_FadeOut,
};

/* 0x800EDB44 */
void UpdateSeraBeamCharge(Model *self)
{
    g_seraBeamChargeStates[self->state](self, &((SeraBeamChargeModel *)self)->charge.particles);
}

/* The fourth halfword of the result is never set. */
/* 0x800EDAE0 */
ResidualVector GetOwnerPosition(void *unused, SeraMissileGlowWork *data)
{
    ResidualVector result;
    (void)unused;
    result.x = data->owner->position.components.x.parts.units;
    result.y = data->owner->position.components.y.parts.units;
    result.z = data->owner->position.components.z.parts.units;
    return result;
}
