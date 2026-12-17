#include "cutscene_battle_effect.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "packet_tags.h"
#include "flag_names.h"
#include "game_macros.h"
#include "player.h"
#include "scalar_types.h"
#include "struct_copies.h"
#include "units.h"
#include "effect_sprite.h"
#include "sound_names.h"

/* 0x800EB2BC */
void CutsceneBattleEffect_SmokePuff(Unit *self)
{
    TrailState *trail;
    RotatedVector velocity;
    EntityRotation direction;
    int brightness;
    uint32_t frameUV;
    uint32_t *packet;

    trail = (TrailState *)&self->data;
    if (self->state == 0) {
        ENTITY_START_STATE(self, 1);
        ZeroWordRange(trail, &self->data.words[3]);
        trail->age = 0;
        trail->lifetime = (signed char)self->spawn.settings.spawnSetting2 << 3;
        direction.pitch = 0;
        direction.heading = self->extra.heading;
        direction.roll = 0;
        velocity = RotateVectorYXZ(
            &direction, 0, g_cutsceneBattleEffectSmokePuffStyles[(signed char)self->spawn.settings.spawnSetting].a,
            g_cutsceneBattleEffectSmokePuffStyles[(signed char)self->spawn.settings.spawnSetting].b);
        trail->vx = velocity.x >> 16;
        trail->vy = velocity.y >> 16;
        trail->vz = velocity.z >> 16;
        trail->size = g_cutsceneBattleEffectSmokePuffStyles[(signed char)self->spawn.settings.spawnSetting].startSize;
    } else {
        self->position.x += trail->vx;
        self->position.y += trail->vy;
        self->position.z += trail->vz;
        trail->size += g_cutsceneBattleEffectSmokePuffStyles[(signed char)self->spawn.settings.spawnSetting].sizeStep;
    }
    frameUV = trail->age / (signed char)self->spawn.settings.spawnSetting2;
    frameUV = (frameUV < 4 ? 0 : 0x3000) | (frameUV & 3) * 48;
    brightness = ((trail->lifetime - trail->age) << 7) / trail->lifetime;
    packet = g_nextEffectPacket;
    packet[1] = brightness | (brightness << 8 | brightness << 16) | 0x2E000000;
    packet[2] = ((uint16_t)self->position.y << 16) | (self->position.x & 0xffff);
    packet[4] = self->position.z;
    packet[3] = frameUV + 0x7C930000;
    packet[5] = frameUV + 0x4E002F;
    packet[7] = frameUV + 0x2F00;
    packet[9] = frameUV + 0x2F2F;
    packet[6] = trail->size | ((trail->age << 2) & 0xFFF) << 16;
    packet[8] = 0;
    packet += 10;
    g_nextEffectPacket = packet;
    if (++trail->age == trail->lifetime) {
        RemoveUnit(self);
    }
}

/* 0x800F0DC0 */
void CutsceneBattleEffect_FlickeringGlow(Unit *self)
{
    CutsceneBattleEffectData *data;
    data = CUTSCENE_BATTLE_EFFECT_DATA(self);
    if (self->state == 0) {
        ENTITY_START_STATE(self, 1);
        ZeroWordRange(data, &self->data.words[3]);
        if ((signed char)self->spawn.settings.spawnSetting != 0) {
            data->kind.follow.owner = GetEntityByHandle((signed char)self->spawn.settings.spawnSetting);
        }
        data->kind.follow.x = 0;
        data->kind.follow.y =
            (signed char)self->spawn.settings.spawnSetting3 != 0 ? (signed char)self->spawn.settings.spawnSetting3 : 2;
        data->kind.follow.colorCode =
            (((signed char)self->spawn.settings.spawnSetting2 << 20) & 0x0fff0000) | (uint16_t)self->extra.color;
    }
    if (self->flags & ENTITY_VISIBLE) {
        int bob;
        int glowSize;
        uint32_t textureU;
        PaddedShortVector position;
        uint32_t *packet;
        switch ((data->kind.follow.x + (signed char)self->spawn.settings.spawnSetting4) & 3) {
            case 1:
                bob = 3;
                glowSize = 16;
                textureU = 0xc0;
                break;
            case 0:
                bob = 0;
                glowSize = 24;
                textureU = 0xa0;
                break;
            case 2:
                bob = 0;
                glowSize = 24;
                textureU = 0xa0;
                break;
            default:
                bob = -3;
                glowSize = 16;
                textureU = 0xc0;
                break;
        }
        position.x = self->position.x << g_mapScaleShift;
        position.y = (self->position.y + bob) << g_mapScaleShift;
        position.z = self->position.z << g_mapScaleShift;
        position.pad = 0;
        PlaySoundAtShortPosition(SOUND_MISSILE_LAUNCH, &self->position.x);
        packet = g_nextEffectPacket;
        packet[2] = *(uint32_t *)&position.x;
        packet[1] = 0x2e808080;
        packet[4] = *(uint32_t *)&position.z;
        packet[3] = textureU | 0x7dd28000;
        packet[5] = (textureU + 0x1f) | 0x2e8000;
        packet[7] = textureU | 0x9f00;
        packet[9] = (textureU + 0x1f) | 0x9f00;
        packet[6] = data->kind.follow.colorCode;
        packet[8] = 0;
        packet += 10;
        packet[1] = 0xf0000040;
        packet[3] = 0x22000000;
        packet[2] = *(uint32_t *)&position.x;
        packet[4] = *(uint32_t *)&position.z | 0x20000;
        packet[5] = glowSize << 16;
        packet[0] = 0x4000;
        packet += 6;
        g_nextEffectPacket = packet;
    }
    data->kind.follow.x++;
    if (data->kind.follow.y > 0 && data->kind.follow.x == data->kind.follow.y) {
        RemoveUnit(self);
        return;
    }
    if ((signed char)self->spawn.settings.spawnSetting != 0) {
        EntityBody *owner = data->kind.follow.owner;
        MoveShortPositionAtHeading(&self->position.x, owner->rotation.heading, owner->velocity.x, owner->velocity.y,
                                   owner->velocity.z);
    }
}

/* 0x800EB064 */
void CutsceneBattleEffect_BeamShot(Unit *self)
{
    EntityBody *owner;
    LongVector rotatedPoint;
    StreakState *data;
    uint32_t i;
    short size;
    EffectSprite *packet;
    PaddedShortVector point;

    data = (StreakState *)&self->data;
    if (self->state == 0) {
        ENTITY_START_STATE(self, 1);
        ZeroWordRange(data, &self->data.words[3]);
        owner = GetEntityByHandle((signed char)self->spawn.settings.spawnSetting);
        rotatedPoint = RotateVectorYXZ(&owner->rotation, 0, 0, -512);
        data->velocity.x = rotatedPoint.x >> 16;
        data->velocity.y = rotatedPoint.y >> 16;
        data->velocity.z = rotatedPoint.z >> 16;
        rotatedPoint = RotateVectorYXZ(&owner->rotation, 0, 0, 16);
        data->spacing.x = rotatedPoint.x >> 16;
        data->spacing.y = rotatedPoint.y >> 16;
        data->spacing.z = rotatedPoint.z >> 16;
        data->age = 0;
    } else {
        self->position.x += data->velocity.x;
        self->position.y += data->velocity.y;
        self->position.z += data->velocity.z;
    }
    point = *(PaddedShortVector *)&self->position;
    packet = (EffectSprite *)g_nextEffectPacket;
    size = 32;
    for (i = 0; i < 8; i++) {
        packet->colorCode = 0x2e404040;
        packet->xy = ((point.y & 0xffff) << 16) | (point.x & 0xffff);
        packet->z = point.z;
        packet->uv0Clut = 0x7d902020;
        packet->uv1Tpage = 0x2f203f;
        packet->uv2 = 0x3f20;
        packet->uv3 = 0x3f3f;
        packet->sizeAngle = size;
        packet->x3y3 = 0;
        packet++;
        point.x += (data->spacing.x * size) >> 1;
        point.y += (data->spacing.y * size) >> 1;
        point.z += (data->spacing.z * size) >> 1;
        size -= 4;
    }
    g_nextEffectPacket = (uint32_t *)packet;
    if (++data->age == 32) {
        RemoveUnit(self);
    }
}
