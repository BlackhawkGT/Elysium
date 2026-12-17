#include "frame_counter.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "hit_record.h"
#include "object_effect_records.h"
#include "packet_tags.h"
#include "scalar_types.h"
#include "scene_objects.h"
#include "struct_copies.h"

/* 0x800F5CD8 */
void RushMammooBeam_AddHitSphereAtPlayer(SceneObject *self)
{
    RushMammooBeamData *data = (RushMammooBeamData *)&self->data;
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    data->hit.flags = 0;
    g_workPoint.parts.x = g_player.position.components.x.parts.units;
    g_workPoint.parts.y = g_player.position.components.y.parts.units - 64;
    g_workPoint.parts.z = g_player.position.components.z.parts.units;
    AddHitSphere(&g_workPoint.point.x, &data->hit, ((unsigned)self->index << 24) | HIT_CLASS_ENEMY_ATTACK | 0x80,
                 HIT_ATTACK | 0x28);
}

/* 0x800F5DEC */
void RushMammooBeam_QueueGraySprite(SceneObject *self)
{
    uint32_t *packet = g_nextEffectPacket;
    g_workPoint.parts.x = self->position.components.x.parts.units;
    g_workPoint.parts.y = self->position.components.y.parts.units;
    g_workPoint.parts.z = self->position.components.z.parts.units;
    packet[1] = 0xf8606060;
    packet[3] = 0x22000000;
    packet[2] = g_workPointWord;
    packet[4] = (uint16_t)g_workPoint.parts.z | 0x1010000;
    packet[5] = RUSH_MAMMOO_BEAM_DATA(self)->scale | (RUSH_MAMMOO_BEAM_DATA(self)->scale << 16);
    packet[0] = (g_frameCounter & 0x3f) << 16 | 0x200100e;
    packet[6] = 0x7c9120e0;
    packet[7] = 0x2f3fff;
    packet += 8;
    g_nextEffectPacket = packet;
}
