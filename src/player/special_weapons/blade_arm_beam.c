#include "angles.h"
#include "blade_arm_beam.h"
#include "camera.h"
#include "common_unit_work.h"
#include "controller.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gpu_primitives.h"
#include "item_ids.h"
#include "items.h"
#include "main_disc.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "packet_tags.h"
#include "player.h"
#include "player_data.h"
#include "player_functions.h"
#include "player_record.h"
#include "player_views.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "screen_fade_tasks.h"
#include "spread_buster_spark.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"

#define TS(a) rcossin_tbl[((a) & ANGLE_MASK) * 2]
#define TC(a) *(rcossin_tbl + ((a) & ANGLE_MASK) * 2 + 1)

/* 0x8010A274 */
void UpdatePlayerWeaponHitCapsule(Effect *self, BladeArmBeamData *data)
{
    Player *player = &g_player;
    EntityRotation *aim;
    LongVector step;
    EntityPosition from;
    EntityPosition to;
    CapsulePoint capsuleStart;
    CapsulePoint capsuleEnd;
    uint32_t i;
    int collisionGroup, mapHit, radius;
    Unit *spark;

    aim = &data->angles;
    aim->pitch = player->rotation.pitch;
    data->angles.heading = player->rotation.heading;
    data->angles.roll = 0;
    step = RotateVectorYXZ(aim, 0, 0, -1280);
    data->end.x = (step.x >> 16) + player->partPositions[4].x;
    data->end.y = (step.y >> 16) + player->partPositions[4].y;
    data->end.z = (step.z >> 16) + player->partPositions[4].z;
    if (data->enabled != 0) {
        from.x.value = player->partPositions[4].x * 65536;
        from.y.value = player->partPositions[4].y * 65536;
        from.z.value = player->partPositions[4].z * 65536;
        step = RotateVectorYXZ(aim, 0, 0, -4096);
        collisionGroup = GetEntityCollisionGroup(self->index);
        for (i = 0; i < data->count; i++) {
            to.x.value = from.x.value + step.x;
            to.y.value = from.y.value + step.y;
            to.z.value = from.z.value + step.z;
            mapHit = TestLineMapCollision(&to, &from, self->collisionShape, collisionGroup);
            if (mapHit < 0) {
                QueueMapPieceHit(mapHit, data->damageFlags);
                spark = CreateCommonUnit();
                if (spark != 0) {
                    spark->flags = 1;
                    spark->type = 9;
                    spark->spawnFlags |= 5;
                    spark->variant = 0;
                    spark->position.x = to.x.parts.units;
                    spark->position.y = to.y.parts.units;
                    spark->position.z = to.z.parts.units;
                    spark->spawn.settings.spawnSetting = ((uint8_t)data->size + 4) * 4;
                    FINewestFlash(self, spark); /* frame interpolation */
                }
                break;
            }
            from = to;
        }
        data->segments = i + 1;
        capsuleStart = data->end;
        for (i = 0; i < data->segments; i++) {
            capsuleEnd.x = capsuleStart.x + ((step.x >> 16) * 4) / 5;
            capsuleEnd.y = capsuleStart.y + ((step.y >> 16) * 4) / 5;
            capsuleEnd.z = capsuleStart.z + ((step.z >> 16) * 4) / 5;
            radius = (data->size * 8 + 32) >> 2;
            AddHitCapsule(&capsuleStart.x, radius, &capsuleEnd.x, radius, &self->hit,
                          ((uint32_t)self->index << 24) | (HIT_RECORD_CONTACT_POINT | 0x201000),
                          data->damageFlags | (HIT_HEAVY | HIT_FROM_PLAYER));
            capsuleStart.x += step.x >> 16;
            capsuleStart.y += step.y >> 16;
            capsuleStart.z += step.z >> 16;
        }
        self->hit.flags = 0;
        self->hit.x = data->end.x;
        self->hit.z = data->end.z;
    }
}

/* 0x8010AA78 */
void DrawSpreadBusterSpark(Model *self, uint32_t *sparks)
{
    PackedPoint position;
    ScreenPoint screen;
    short depth;
    int screenScale;
    int size;
    uint32_t color;
    SparkSet *data = (SparkSet *)sparks;
    uint32_t centerColor;
    uint32_t *packet;
    uint32_t *polygon;
    int j;
    int radius;
    int length;
    int angle;
    int sparkAngle;
    int outerLength;
    uint32_t *layer;

    size = (9 - data->count) << 4;
    position.coordinates.x = self->position.components.x.parts.units;
    position.coordinates.y = self->position.components.y.parts.units;
    position.coordinates.z = self->position.components.z.parts.units;
    if (TransformPlayerRenderVector(&position.coordinates.x, &screen.x) < 0) {
        return;
    }
    screenScale = ProjectRenderVector(&position.coordinates.x, size, &depth);
    if (screenScale == 0) {
        return;
    }
    color = data->count * 0x180814;
    packet = g_nextEffectPacket;
    packet[1] = color | 0xf0000000;
    packet[3] = 0x22000000;
    packet[2] = position.packed.xy;
    packet[4] = position.packed.z | 0x20000;
    packet[5] = (size * 3 >> 2) * 0x10000;
    packet[0] = 0x4000;
    packet += 6;
    g_nextEffectPacket = packet;
    if (self->variant != 0) {
        return;
    }
    for (j = 0; j < 4; j++) {
        sparkAngle = data->c[j] << 4;
        radius = screenScale * (16 - data->d[j]) >> 5;
        length = screenScale * data->d[j] >> 6;
        packet[1] = color | 0xf4000000;
        packet[3] = 0x22000000;
        packet[2] = (uint16_t)(screen.x + (radius * TC(sparkAngle) >> 12)) |
                    ((screen.y + (radius * TS(sparkAngle) >> 12)) << 16);
        packet[4] = 0x20000 | (uint16_t)depth;
        packet[5] = length << 16;
        packet[0] = 0x4000;
        HookScreenPointMadeFrom(&packet[2], &screen); /* frame interpolation */
        packet += 6;
    }
    g_nextEffectPacket = packet;
    polygon = g_nextPacket;
    packet = polygon;
    polygon[1] = 0xe1000220;
    polygon[0] = PACKET_TAG(polygon + 2, 1);
    polygon += 2;
    color = data->count * 0xc040a;
    centerColor = data->count * 0x140712;
    for (j = 0; j < 8; j++) {
        angle = data->a[j] << 4;
        sparkAngle = (angle - 32) & ANGLE_MASK;
        length = data->b[j] * screenScale >> 4;
        radius = length - (length >> 1);
        outerLength = length + (length >> 1);
        polygon[1] = polygon[7] = polygon[10] = polygon[16] = 0x3a000000;
        polygon[3] = polygon[12] = color;
        polygon[5] = polygon[14] = centerColor;
        polygon[2] = polygon[11] = (uint16_t)(screen.x + (length * TC(sparkAngle) >> 12)) |
                                   ((screen.y + (length * TS(sparkAngle) >> 12)) << 16);
        polygon[4] =
            (uint16_t)(screen.x + (radius * TC(angle) >> 12)) | ((screen.y + (radius * TS(angle) >> 12)) << 16);
        polygon[13] = (uint16_t)(screen.x + (outerLength * TC(angle) >> 12)) |
                      ((screen.y + (outerLength * TS(angle) >> 12)) << 16);
        polygon[6] = polygon[15] =
            (uint16_t)(screen.x + (length * TC(angle) >> 12)) | ((screen.y + (length * TS(angle) >> 12)) << 16);
        polygon[8] = polygon[17] = (uint16_t)(screen.x + (length * TC(angle + 32) >> 12)) |
                                   ((screen.y + (length * TS(angle + 32) >> 12)) << 16);
        polygon[0] = PACKET_TAG(polygon + 9, 8);
        polygon[9] = PACKET_TAG(polygon + 18, 8);
        HookCornersMadeFrom(polygon, 15, &screen); /* frame interpolation */
        HookCornersMadeFrom(polygon + 9, 15, &screen); /* frame interpolation */
        polygon += 18;
    }
    if (depth < 1) {
        depth = 1;
    }
    layer = g_orderingTable + depth;
    polygon[-9] = *layer | 0x8000000;
    *layer = PACKET_ADDRESS(packet);
    g_nextPacket = polygon;
}

/* 0x8010A738 */
void BladeArmBeam_Init(Unit *unit)
{
    unit->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    ++unit->state;
}

/* 0x8010A754 */
void BladeArmBeam_DrawWhileFiring(Unit *self, void *data)
{
    Player *player = &g_player;
    if ((player->weaponFireFlags & PLAYER_FIRING_SPECIAL) && player->specialWeaponFiring) {
        DrawZetsabreBeam(self, data);
        return;
    }
    RemoveUnit(self);
}

extern Handler g_bladeArmBeamStates[];

/* 0x8010A6F8 */
void UpdateBladeArmBeam(Unit *self)
{
    g_bladeArmBeamStates[self->state](self, WEAPON_UNIT_DATA(self)->trail);
}
