#include "game_functions.h"
#include "scene_entity_functions.h"
#include "sera_teleport_sparkles.h"
#include "struct_copies.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "electric_ball.h"
#include "effect_light.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_globals.h"
#include "game_macros.h"
#include "map_piece.h"
#include "packet_tags.h"
#include "player_position_words.h"
#include "scalar_types.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_map_work_view.h"

/* 0x800ED54C */
void SeraTeleportSparkles_DrawUntilDone(Model *self, SparkleSet *data)
{
    ++data->count;
    if (data->count > 16) {
        data->count = 16;
        if (data->done == 16)
            RemoveModel(self);
    }
    DrawSeraTeleportSparkles(self, data);
}

/* 0x800ED5C4 */
void DrawSeraTeleportSparkles(void *unusedSelf, SparkleSet *sparks)
{
    EffectLight *packet;
    int i;
    int32_t timeLeft;
    uint32_t color;
    int distance;
    uint16_t angle;
    ShortVector position;
    packet = (EffectLight *)g_nextEffectPacket;
    for (i = 0; i < sparks->count; i++) {
        if (sparks->timer[i] != 0) {
            timeLeft = --sparks->timer[i];
            if (timeLeft == 0) {
                sparks->done++;
            } else {
                sparks->sparkles[i].y -= timeLeft;
                angle = (64 + sparks->sparkles[i].angle) & 0xfff;
                sparks->sparkles[i].angle = angle;
                distance = 8 * (32 - timeLeft);
                color = (timeLeft << 1) | (timeLeft << 9) | (timeLeft << 17);
                position.x = ((*(rcossin_tbl + angle * 2 + 1) * distance) >> 12) + sparks->sparkles[i].x;
                position.y = sparks->sparkles[i].y;
                position.z = ((rcossin_tbl[angle * 2] * distance) >> 12) + sparks->sparkles[i].z;
                FIEffectPlacePair(packet, 6, 2 * i, 0); /* frame interpolation */
                packet->color = 0xf0000000 | color;
                packet->outerColor = 0x22000000;
                *(uint32_t *)&packet->x = *(uint32_t *)&position.x;
                *(uint32_t *)&packet->z = (uint16_t)position.z | 0x30000;
                *(uint32_t *)&packet->innerSize = sparks->sizes[i] << 18;
                *(uint32_t *)packet = 0x4000;
                packet++;
                packet->color = (color << 1) | 0xf0000000;
                packet->outerColor = 0x22000000;
                *(uint32_t *)&packet->x = *(uint32_t *)&position.x;
                *(uint32_t *)&packet->z = (uint16_t)position.z | 0x30000;
                *(uint32_t *)&packet->innerSize = sparks->sizes[i] << 16;
                *(uint32_t *)packet = 0x4000;
                packet++;
            }
        }
    }
    g_nextEffectPacket = (uint32_t *)packet;
}
