#include "callbacks_entity.h"
#include "effect_functions.h"
#include "electric_ball.h"
#include "entity.h"
#include "entity_model_parts.h"
#include "entity_views.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gpu_primitives.h"
#include "libgte.h"
#include "models_misc.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "sera_dash_spark_work.h"
#include "sera_ray_drawing.h"
#include "ps1_libc.h"
#include "ps1_libgte.h"
#include "struct_copies.h"
#include "world_functions.h"
#include <INLINE_C.H>

/* 0x800EE2A4 */
void SeraDashSparks_SpiralWhileDashing(Model *self, SeraDashSparkWork *data)
{
    uint32_t random;
    int i;
    if (data->timeLeft < 16) {
        data->timeLeft++;
    }
    if (data->count < 8) {
        data->count++;
    }
    i = (short)data->nextSpark;
    random = NEXT_RANDOM2();
    data->sparks[i].tilt = random & 0x7f;
    random = g_randomSeed = NEXT_RANDOM_SEED2(random);
    data->sparks[i].heading = (i << 10) + ((short)random & 0x3ff) & ANGLE_MASK;
    random = g_randomSeed = NEXT_RANDOM_SEED2(random);
    data->sparks[i].size = (random & 0x3f) + 4;
    data->nextSpark = (i + 1) & 7;
    SeraDashSparks_DrawSparkSpiral(self, data);
    if (data->owner->subPhase == 0) {
        self->state++;
    }
}

/* 0x800EE3CC */
void SeraDashSparks_FinishAfterDash(Model *self, SeraDashSparkWork *data)
{
    uint32_t random;
    int next;
    data->timeLeft--;
    if (data->timeLeft != 0) {
        if (data->count < 8) {
            data->count++;
        }
        next = (short)data->nextSpark;
        random = NEXT_RANDOM2();
        data->sparks[next].tilt = random & 0x3f;
        random = g_randomSeed = NEXT_RANDOM_SEED2(random);
        data->sparks[next].heading = ((next << 10) + (random & 0x3ff)) & ANGLE_MASK;
        random = g_randomSeed = NEXT_RANDOM_SEED2(random);
        data->sparks[next].size = (random & 0x3f) + 4;
        data->nextSpark = (short)(next + 1) & 7;
        SeraDashSparks_DrawSparkSpiral(self, data);
        return;
    }
    RemoveModel(self);
}

/* 0x800EE4CC */
void SeraDashSparks_DrawSparkSpiral(Model *self, SeraDashSparkWork *data)
{
    uint32_t matrix[8]; /* A MATRIX, set to identity a word at a time. */
    /* Dead code - this stack space is never used. */
    uint32_t combined[8];
    int translated[4];
    PartPosition center;
    PaddedShortVector spot;
    PaddedShortVector point;
    PaddedShortVector rotation;
    /* Dead code - this stack space is never used. */
    uint8_t unusedEnd[16];
    uint32_t *packet;
    uint32_t brightness;
    int size;
    int i;
    center = SeraDashSparks_GetParentPart8Position(self, data);
    rotation.x = 1024;
    rotation.y = data->owner->rotation.heading;
    rotation.z = 0;
    matrix[0] = 4096;
    matrix[1] = 0;
    matrix[2] = 4096;
    matrix[3] = 0;
    matrix[4] = 4096;
    matrix[5] = 0;
    matrix[6] = 0;
    matrix[7] = 0;
    RotMatrixZYX_gte(&rotation, (MATRIX *)matrix);
    packet = g_nextEffectPacket;
    for (i = 0; i < data->count; i++) {
        data->sparks[i].tilt = (data->sparks[i].tilt + 128) & 0x3ff;
        spot.x = (SERA_COS(data->sparks[i].heading) * 3 >> 5) * SERA_SIN(data->sparks[i].tilt) >> 12;
        spot.y = SERA_COS(data->sparks[i].tilt) * -384 >> 12;
        spot.z = (SERA_SIN(data->sparks[i].heading) * 3 >> 5) * SERA_SIN(data->sparks[i].tilt) >> 12;
        gte_SetRotMatrix(matrix);
        gte_ldv0(&spot);
        gte_rtv0();
        gte_stsv(&point);
        point.x += center.x;
        point.y += center.y;
        point.z += center.z;
        brightness = data->timeLeft * (1024 - data->sparks[i].tilt) >> 6;
        size = data->sparks[i].size;
        GPU_PACKET_FIELD(packet, EffectPacket, c) = brightness | 0xf0000000 | brightness << 8 | brightness << 16;
        GPU_PACKET_FIELD(packet, EffectPacket, mode) = 0x22000000;
        GPU_PACKET_FIELD(packet, EffectPacket, xy) = *(uint32_t *)&point;
        GPU_PACKET_FIELD(packet, EffectPacket, z) = (uint16_t)point.z | 0x30000;
        GPU_PACKET_FIELD(packet, EffectPacket, tex) = size << 16;
        GPU_PACKET_FIELD(packet, EffectPacket, tag) = 0x4000;
        FIEffectPlace(packet, 2 * i, data->sparks[i].tilt < 0x100); /* frame interpolation */
        packet += GPU_PACKET_WORDS(EffectPacket);
        GPU_PACKET_FIELD(packet, EffectPacket, c) = brightness | 0xf0000000;
        GPU_PACKET_FIELD(packet, EffectPacket, mode) = 0x22000000;
        GPU_PACKET_FIELD(packet, EffectPacket, xy) = *(uint32_t *)&point;
        GPU_PACKET_FIELD(packet, EffectPacket, z) = (uint16_t)point.z | 0x30000;
        GPU_PACKET_FIELD(packet, EffectPacket, tex) = size << 17;
        GPU_PACKET_FIELD(packet, EffectPacket, tag) = 0x4000;
        FIEffectPlace(packet, 2 * i + 1, data->sparks[i].tilt < 0x100); /* frame interpolation */
        packet += GPU_PACKET_WORDS(EffectPacket);
    }
    g_nextEffectPacket = packet;
}

/* 0x800EE7A0 */
PartPosition SeraDashSparks_GetParentPart8Position(void *unused, SeraDashSparkWork *data)
{
    return *GetModelPartPosition(data->owner, 8);
}

/* 0x800EE27C */
void SeraDashSparks_Init(Model *self, SeraDashSparkWork *data)
{
    data->owner = self->spawn.owner;
    data->timeLeft = 0;
    data->count = 0;
    data->nextSpark = 0;
    ++self->state;
}

extern SeraDashSparkFunc g_seraDashSparksStates[];

/* 0x800EE240 */
void UpdateSeraDashSparks(Model *self)
{
    g_seraDashSparksStates[self->state](self, (SeraDashSparkWork *)&self->rotation);
}
