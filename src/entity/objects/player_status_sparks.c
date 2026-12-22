#include "angles.h"
#include "colors.h"
#include "common_model_work_views.h"
#include "effect_functions.h"
#include "electric_arc.h"
#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gpu_primitives.h"
#include "model_part_transform_views.h"
#include "models_misc.h"
#include "packet_tags.h"
#include "player.h"
#include "player_status_spark_work.h"
#include "player_struct.h"
#include "position_math_functions.h"
#include "random.h"
#include "scene_entity_functions.h"
#include "screen_fade_tasks.h"
#include "sky_effects.h"
#include "sound_names.h"
#include <INLINE_C.H>

/* 0x800D6328 */
uint32_t DrawPlayerStatusSparks(void *self, PlayerStatusSparkWork *sparks)
{
    Player *player = &g_player;
    VECTOR viewPosition;
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    SVECTOR start;
    SVECTOR end;
    ScreenPoint p0, p1, p2, p3, q, q2;
    int i;
    int shown;
    uint32_t *packet;
    uint32_t *firstPacket;
    uint32_t *depthList;
    int halfLength;
    int width;
    uint16_t startAngle;
    uint16_t endAngle;
    short leftAngle;
    short rightAngle;
    int x;
    int y;
    if ((player->flags & ENTITY_VISIBLE) == 0) {
        return 0;
    }
    player->eyeFrame = 4;
    player->mouthFrame = 4;
    gte_SetRotMatrix(&g_viewMatrix);
    gte_SetTransMatrix(&g_viewMatrix);
    gte_ldv0(player->partPositions);
    gte_rt();
    gte_stlvnl(&viewPosition);
    if (viewPosition.z > (int)(g_pointDrawDistance * 4) || viewPosition.z < 48) {
        return 0;
    }
    gte_rtps_b();
    gte_stsxy(&start);
    if ((uint16_t)(start.x + 352) > 1024) {
        return 0;
    }
    if ((uint16_t)(start.y + 136) > 1024) {
        return 0;
    }
    packet = g_nextPacket;
    firstPacket = packet;
    shown = 0;
    for (i = 0; i < sparks->n; i++) {
        if ((NEXT_RANDOM2() & 3) == 0) {
            shown++;
            gte_ldv0(&player->partPositions[g_statusSparkPointPairs[i * 2]]);
            gte_rtps();
            startAngle = sparks->ang[i * 2] += (NEXT_RANDOM2() & 0xf) - 8;
            endAngle = sparks->ang[i * 2 + 1] += (NEXT_RANDOM2() & 0xf) - 8;
            gte_stsxy(&start);
            gte_ldv0(&player->partPositions[g_statusSparkPointPairs[i * 2 + 1]]);
            gte_rtps();
            gte_stsxy(&end);
            halfLength = GetDistance2D(&start.x, &end.x) >> 1;
            leftAngle = (startAngle - 2) & 0x3f;
            rightAngle = (startAngle + 2) & 0x3f;
            width = halfLength * ((NEXT_RANDOM2() & 0xf) + 4) >> 4;
            p0.x = (width * g_cosTable64[leftAngle] >> 12) + start.x;
            p0.y = (width * g_sinTable64[leftAngle] >> 12) + start.y;
            HookScreenPointMadeFrom(&p0, &start); /* frame interpolation */
            p1.x = (width * g_cosTable64[rightAngle] >> 12) + start.x;
            p1.y = (width * g_sinTable64[rightAngle] >> 12) + start.y;
            leftAngle = (endAngle - 2) & 0x3f;
            rightAngle = (endAngle + 2) & 0x3f;
            width = halfLength * ((NEXT_RANDOM2() & 0xf) + 4) >> 4;
            p2.x = (width * g_cosTable64[leftAngle] >> 12) + end.x;
            p2.y = (width * g_sinTable64[leftAngle] >> 12) + end.y;
            HookScreenPointMadeFrom(&p2, &end); /* frame interpolation */
            p3.x = (width * g_cosTable64[rightAngle] >> 12) + end.x;
            p3.y = (width * g_sinTable64[rightAngle] >> 12) + end.y;
            leftAngle = (startAngle - 8) & 0x3f;
            rightAngle = (startAngle + 8) & 0x3f;
            width = halfLength * ((NEXT_RANDOM2() & 0xf) + 4) >> 4;
            q.x = (width * g_cosTable64[leftAngle] >> 17) + start.x;
            q.y = (width * g_sinTable64[leftAngle] >> 17) + start.y;
            q2.x = (width * g_cosTable64[rightAngle] >> 17) + start.x;
            q2.y = (width * g_sinTable64[rightAngle] >> 17) + start.y;
            packet[1] = packet[4] = 0x3e000000;
            packet[7] = packet[10] = 0xe0e0e0;
            packet[2] = ((PackedScreenPoint *)&q)->word;
            packet[5] = ((PackedScreenPoint *)&q2)->word;
            packet[3] = 0x7d90bfa8;
            packet[6] = 0x2fa0a8;
            packet[8] = ((PackedScreenPoint *)&p0)->word;
            packet[11] = ((PackedScreenPoint *)&p1)->word;
            packet[9] = 0xbfb8;
            packet[12] = 0xa0b8;
            packet[0] = PACKET_TAG(packet + 13, 12);
            HookCornersMadeFrom(packet, 15, &start); /* frame interpolation */
            packet += 13;
            packet[1] = 0x2ee0e0e0;
            packet[2] = ((PackedScreenPoint *)&p0)->word;
            packet[4] = ((PackedScreenPoint *)&p1)->word;
            packet[3] = 0x7d90bfa8;
            packet[5] = 0x2fa0a8;
            leftAngle = (startAngle - 16) & 0x3f;
            rightAngle = (startAngle + 16) & 0x3f;
            x = p0.x + ((p2.x - p0.x) * HookCornerPart(0, (NEXT_RANDOM2() & 3) + 2) >> 3); /* frame interpolation */
            y = p0.y + ((p2.y - p0.y) * HookCornerPart(1, (NEXT_RANDOM2() & 3) + 2) >> 3); /* frame interpolation */
            q.x = x + (halfLength * g_cosTable64[leftAngle] >> 14);
            q.y = y + (halfLength * g_sinTable64[leftAngle] >> 14);
            q2.x = x + (halfLength * g_cosTable64[rightAngle] >> 14);
            q2.y = y + (halfLength * g_sinTable64[rightAngle] >> 14);
            packet[6] = ((PackedScreenPoint *)&q)->word;
            packet[8] = ((PackedScreenPoint *)&q2)->word;
            packet[7] = 0xbfb8;
            packet[9] = 0xa0b8;
            packet[0] = PACKET_TAG(packet + 10, 9);
            HookCornersMadeFrom(packet, 1 << 0 | 1 << 1, &start); /* frame interpolation */
            HookCornersMadeBetweenParts(packet, 1 << 2 | 1 << 3, &p0, &p2, 8); /* frame interpolation */
            packet += 10;
            packet[1] = 0x2ee0e0e0;
            packet[2] = ((PackedScreenPoint *)&q)->word;
            packet[4] = ((PackedScreenPoint *)&q2)->word;
            packet[3] = 0x7d90bfa8;
            packet[5] = 0x2fa0a8;
            packet[6] = ((PackedScreenPoint *)&p2)->word;
            packet[8] = ((PackedScreenPoint *)&p3)->word;
            packet[7] = 0xbfb8;
            packet[9] = 0xa0b8;
            packet[0] = PACKET_TAG(packet + 10, 9);
            HookCornersMadeBetweenParts(packet, 1 << 0 | 1 << 1, &p0, &p2, 8); /* frame interpolation */
            HookCornersMadeFrom(packet, 1 << 2 | 1 << 3, &end); /* frame interpolation */
            packet += 10;
            packet[1] = packet[4] = 0x3ee0e0e0;
            packet[7] = packet[10] = 0;
            packet[2] = ((PackedScreenPoint *)&p2)->word;
            packet[5] = ((PackedScreenPoint *)&p3)->word;
            packet[3] = 0x7d90bfa8;
            packet[6] = 0x2fa0a8;
            leftAngle = (endAngle - 8) & 0x3f;
            rightAngle = (endAngle + 8) & 0x3f;
            q.x = (width * g_cosTable64[leftAngle] >> 17) + end.x;
            q.y = (width * g_sinTable64[leftAngle] >> 17) + end.y;
            q2.x = (width * g_cosTable64[rightAngle] >> 17) + end.x;
            q2.y = (width * g_sinTable64[rightAngle] >> 17) + end.y;
            packet[8] = ((PackedScreenPoint *)&q)->word;
            packet[11] = ((PackedScreenPoint *)&q2)->word;
            packet[9] = 0xbfb8;
            packet[12] = 0xa0b8;
            packet[0] = PACKET_TAG(packet + 13, 12);
            HookCornersMadeFrom(packet, 15, &end); /* frame interpolation */
            packet += 13;
        }
    }
    if (firstPacket != packet) {
        depthList = g_orderingTable + (viewPosition.z >> 2) - 12;
        packet[-13] = *depthList | 0xc000000;
        *depthList = PACKET_ADDRESS(firstPacket);
        g_nextPacket = packet;
    }
    if (shown > 3) {
        return 2;
    }
    if (shown > 2) {
        return 1;
    }
    return 0;
}

/* 0x800DD1B0 */
uint8_t g_statusSparkPoints[8] = { 2, 4, 5, 7, 10, 11, 13, 14 };

/* 0x800D6C4C */
void PlayerStatusSparks_DrawSparks(void *unusedSelf, PlayerStatusSparkWork *unusedData)
{
    ModelPartMatrixCopy matrix;
    ScreenPoint screen;
    SVECTOR vertex[3];
    VECTOR projected;
    uint32_t flags;
    uint32_t *packet, *head, *bucket;
    uint32_t outerRadius, innerRadius, radius;
    int shift, left, right, depth;
    int point, angle;

    NEXT_RANDOM2();
    point = g_statusSparkPoints[g_randomSeed & 7];
    NEXT_RANDOM2();
    vertex[0].x = (g_player.partPositions[point].x + (g_randomSeed & 0x1f) - 16) << g_mapScaleShift;
    NEXT_RANDOM2();
    vertex[0].y = (g_player.partPositions[point].y + (g_randomSeed & 0x1f) - 16) << g_mapScaleShift;
    NEXT_RANDOM2();
    vertex[0].z = (g_player.partPositions[point].z + (g_randomSeed & 0x1f) - 16) << g_mapScaleShift;
    gte_SetRotMatrix(&g_viewMatrix);
    gte_SetTransMatrix(&g_viewMatrix);
    gte_ldv0(&vertex[0]);
    gte_rt();
    gte_stlvnl(&projected);
    if (projected.z > (int)(g_pointDrawDistance * 4) || projected.z < 48) {
        return;
    }
    gte_rtps_b();
    NEXT_RANDOM2();
    outerRadius = ((g_randomSeed & 0xf) + 8) * 4;
    innerRadius = outerRadius >> 5;
    gte_stflg(&flags);
    if ((int)flags < 0) {
        return;
    }
    gte_stsxy(&screen);
    if (!IN_WIDE_RANGE(screen.x, 352, 1024) || (uint16_t)(screen.y + 136) > 1024) { /* widescreen */
        return;
    }
    packet = g_nextPacket;
    head = packet;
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
    packet[1] = GPU_DRAW_MODE(0x20, 1, 0);
    *packet = PACKET_TAG(packet + 2, 1);
    packet += 2;
    vertex[2].x = projected.x;
    vertex[2].y = projected.y;
    vertex[0].z = vertex[1].z = vertex[2].z = projected.z;
    point = 0;
    do {
        angle = point << 5;
        left = (angle - 16) & 0x3f;
        right = (angle + 16) & 0x3f;
        shift = 12 - g_mapScaleShift;
        vertex[0].x = (innerRadius * g_cosTable64[left] >> shift) + projected.x;
        vertex[0].y = (innerRadius * g_sinTable64[left] >> shift) + projected.y;
        vertex[1].x = (outerRadius * g_cosTable64[angle] >> shift) + projected.x;
        vertex[1].y = (outerRadius * g_sinTable64[angle] >> shift) + projected.y;
        gte_ldv3c(&vertex[0]);
        GPU_PACKET_FIELD(packet, POLY_G4, r0) = 0x3a000000;
        gte_rtpt_b();
        GPU_PACKET_FIELD(packet, POLY_G4, r1) = 0x2040;
        GPU_PACKET_FIELD(packet, POLY_G4, r2) = 0xffffff;
        GPU_PACKET_FIELD(packet, POLY_G4, r3) = 0;
        gte_stsxy3_g4(packet);
        vertex[0].x = (innerRadius * g_cosTable64[right] >> shift) + projected.x;
        vertex[0].y = (innerRadius * g_sinTable64[right] >> shift) + projected.y;
        gte_ldv0(&vertex[0]);
        gte_rtps();
        *packet = PACKET_TAG(packet + 9, 8);
        gte_stsxy(packet + 8);
        point++;
        packet += 9;
    } while (point < 2);
    g_nextPacket = packet;
    radius = outerRadius > innerRadius ? outerRadius : innerRadius;
    depth = (projected.z - (radius >> 1)) >> 2;
    if (depth < 0) {
        depth = 1;
    }
    bucket = &g_orderingTable[depth];
    packet[-9] = *bucket | 0x08000000;
    *bucket = PACKET_ADDRESS(head);
}

/* 0x800D62B4 */
void PlayerStatusSparks_FadeOut(Model *self, PlayerStatusSparkWork *data)
{
    Player *player = &g_player;
    data->n -= 2;
    if (data->n < 0 || (player->status & (PLAYER_NUMB | PLAYER_ON_ELECTRIC_FLOOR)) != 0) {
        player->status &= (PLAYER_STATUSES | PLAYER_FLOOR_STATUSES | PLAYER_FREEZING_EFFECT_SHOWN |
                           PLAYER_BURNING_EFFECT_SHOWN | PLAYER_WEAKENED_EFFECT_SHOWN);
        player->eyeFrame = 0;
        player->mouthFrame = 0;
        RemoveModel(self);
    } else {
        DrawPlayerStatusSparks(self, data);
    }
}

/* 0x800D61B0 */
void PlayerStatusSparks_SparkWhileNumb(Model *self, PlayerStatusSparkWork *data)
{
    int flashPhase;
    Player *player = &g_player;
    flashPhase = DrawPlayerStatusSparks(self, data);
    if ((player->status & (PLAYER_FREEZING | PLAYER_BURNING | PLAYER_BUSTER_WEAKENED | PLAYER_ON_FREEZING_FLOOR |
                           PLAYER_ON_HOT_FLOOR | PLAYER_ON_WEAKENING_FLOOR)) == 0) {
        if (flashPhase == 0) {
            player->tint = COLOR_NEUTRAL;
        } else if (flashPhase == 1) {
            player->tint = 0xa0c0;
        } else {
            player->tint = 0xc0ff;
            PlaySoundAtPlayer(SOUND_PLAYER_STATUS_SPARKS);
        }
    }
    if (flashPhase == 2) {
        PlayerStatusSparks_DrawSparks(self, data);
    }
    if ((player->status & (PLAYER_NUMB | PLAYER_ON_ELECTRIC_FLOOR)) == 0 && player->life >= 0 && player->action != 14 &&
        player->action != 15) {
        if ((player->status & (PLAYER_FREEZING | PLAYER_BURNING | PLAYER_BUSTER_WEAKENED | PLAYER_ON_FREEZING_FLOOR |
                               PLAYER_ON_HOT_FLOOR | PLAYER_ON_WEAKENING_FLOOR)) == 0) {
            player->tint = COLOR_NEUTRAL;
        }
        self->state++;
    }
}

/* 0x800D60AC */
void PlayerStatusSparks_Init(Model *self, PlayerStatusSparkWork *data)
{
    Player *player = &g_player;
    int value;
    uint32_t seed;
    value = 0;
    do {
        seed = NEXT_RANDOM_SEED2(g_randomSeed);
        g_randomSeed = seed;
        data->ang[value] = seed & 0x3f;
        value++;
    } while (value < 16);
    data->n = 8;
    value = DrawPlayerStatusSparks(self, data);
    if ((player->status & (PLAYER_FREEZING | PLAYER_BURNING | PLAYER_BUSTER_WEAKENED | PLAYER_ON_FREEZING_FLOOR |
                           PLAYER_ON_HOT_FLOOR | PLAYER_ON_WEAKENING_FLOOR)) == 0) {
        if (value == 0) {
            player->tint = COLOR_NEUTRAL;
        } else if (value == 1) {
            player->tint = 0xa0c0;
        } else {
            player->tint = 0xc0ff;
            PlaySoundAtPlayer(SOUND_PLAYER_STATUS_SPARKS);
        }
    }
    if ((player->status & (PLAYER_NUMB | PLAYER_ON_ELECTRIC_FLOOR)) == 0) {
        self->state += 2;
        return;
    }
    self->state++;
}

extern PlayerStatusSparkFunc g_playerStatusSparksStates[];

/* 0x800D6070 */
void UpdatePlayerStatusSparks(Model *self)
{
    g_playerStatusSparksStates[self->state](self, &COMMON_MODEL_WORK_DATA(self)->statusSparks.work);
}
