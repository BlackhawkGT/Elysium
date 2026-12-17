#include "common_unit_work.h"
#include "cutscene_battle_effect.h"
#include "entity.h"
#include "entity_views.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "model_part_group.h"
#include "geetz_wingtip_trail_work.h"
#include "packet_tags.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "units.h"
#include "entity_model_parts.h"

/* 0x800F0E60 */
void CutsceneBattleEffect_ChargeGlow(Unit *self)
{
    LongVector rotatedPoint;
    CutsceneBattleEffectData *data;
    PartPosition *partPosition;
    EntityBody *owner;
    uint32_t *packet;
    uint32_t spriteCount, i, color, mode;
    data = CUTSCENE_BATTLE_EFFECT_DATA(self);
    if (self->state == 0) {
        int localX, localY, localZ;
        ENTITY_START_STATE(self, 1);
        ZeroWordRange(data, &self->data.words[3]);
        owner = GetEntityByHandle(*(signed char *)&self->spawn.settings.spawnSetting);
        localX = 512 - (NEXT_RANDOM2() & 0x3ff);
        localY = 512 - (NEXT_RANDOM2() & 0x3ff);
        localZ = (NEXT_RANDOM2() & 0x3ff) - 1152;
        rotatedPoint = RotateVectorYXZ(&owner->rotation, localX, localY, localZ);
        data->kind.follow.x = rotatedPoint.x >> 16;
        data->kind.follow.y = rotatedPoint.y >> 16;
        data->kind.fade.speed = rotatedPoint.z >> 16;
        data->kind.fade.age = 0;
    }
    owner = GetEntityByHandle(*(signed char *)&self->spawn.settings.spawnSetting);
    rotatedPoint = RotateVectorYXZ(&owner->rotation, 0, 0, -1568);
    partPosition = &((ModelPartGroup *)GetModelPartGroup(owner, 0))->positions[0];
    self->position.x = (rotatedPoint.x >> 16) + partPosition->x;
    self->position.y = (rotatedPoint.y >> 16) + partPosition->y;
    self->position.z = (rotatedPoint.z >> 16) + partPosition->z;
    if ((signed char)self->spawn.settings.spawnSetting2 == 0) {
        color = (data->kind.fade.age << 6) / 20 + 8;
        mode = (data->kind.fade.age * 24) / 20;
        spriteCount = 6;
    } else {
        self->position.x += (data->kind.follow.x * (8 - data->kind.fade.age)) / 8;
        self->position.y += (data->kind.follow.y * (8 - data->kind.fade.age)) / 8;
        self->position.z += (data->kind.fade.speed * (8 - data->kind.fade.age)) / 8;
        mode = 2;
        spriteCount = 1;
        color = ((4 - data->kind.fade.age) * 16) / 4 + 0x20;
    }
    color = (color << 8 | color << 16) | color;
    packet = g_nextEffectPacket;
    for (i = 0; i < spriteCount; i++) {
        packet[1] = color | 0x2e000000;
        packet[2] = ((uint16_t)self->position.y << 16) | (self->position.x & 0xffff);
        packet[4] = self->position.z;
        packet[3] = 0x7d902020;
        packet[5] = 0x2f203f;
        packet[7] = 0x3f20;
        packet[9] = 0x3f3f;
        packet[6] = mode;
        packet[8] = 0;
        packet += 10;
        if (mode > 3)
            mode -= 3;
    }
    g_nextEffectPacket = packet;
    ++data->kind.fade.age;
    if (data->kind.fade.age == ((signed char)self->spawn.settings.spawnSetting2 == 0 ? 20 : 8))
        RemoveUnit(self);
}
