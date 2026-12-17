#include "units.h"
#include "cutscene_battle_chain.h"
#include "cutscene_battle_effect.h"
#include "effect_sprite.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_views.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "packet_tags.h"
#include "player.h"
#include "player_views.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "zimmerman_glyde_gun.h"

/* 0x800F00F4 */
void CutsceneBattleEffect_FallingDebris(Unit *self)
{
    CutsceneBattleEffectData *data;
    int brightness;
    EffectSprite *packet;
    data = CUTSCENE_BATTLE_EFFECT_DATA(self);
    if (self->state == 0) {
        ENTITY_START_STATE(self, 1);
        ZeroWordRange(data, &self->data.words[3]);
        data->kind.fade.age = 0;
        data->kind.fade.lifetime = (signed char)self->spawn.settings.spawnSetting4;
        data->kind.follow.x = (short)(signed char)self->spawn.settings.spawnSetting << 4;
        data->kind.frames.frame = 0;
        data->kind.frames.frameCount = (g_trigComponentPairs[self->spawn.settings.spawnSetting & 0x7f].c & 3) + 4;
        data->kind.fade.speed = (short)(signed char)self->spawn.settings.spawnSetting3 << 5;
        data->kind.fade.rise = (short)(signed char)self->spawn.settings.spawnSetting2 << 5;
        data->kind.follow.sizeAngle = (self->extra.color & 0xff00) << 12 | *(uint8_t *)&self->extra.color;
    }
    if (data->kind.fade.age == data->kind.fade.lifetime) {
        RemoveUnit(self);
        return;
    }
    if (self->step == 0) {
        brightness = 96;
        MoveShortPositionAtHeading(&self->position.x, 224, 0, data->kind.fade.speed >> 5, data->kind.fade.rise >> 3);
        if (++data->kind.frames.frame == data->kind.frames.frameCount) {
            self->step++;
        }
    } else {
        MoveShortPositionAtHeading(&self->position.x, data->kind.follow.x, 0, data->kind.fade.speed,
                                   data->kind.fade.rise);
        brightness = ((data->kind.fade.lifetime - data->kind.fade.age) * 96) / data->kind.fade.lifetime;
        data->kind.fade.age++;
    }
    brightness |= brightness << 8 | brightness << 16;
    if ((self->flags & ENTITY_VISIBLE) != 0) {
        packet = (EffectSprite *)g_nextEffectPacket;
        packet->colorCode = brightness | 0x2e000000;
        packet->xy = (((uint32_t)self->position.x << g_mapScaleShift) & 0xffff) |
                     ((uint32_t)self->position.y << g_mapScaleShift << 16);
        packet->z = (self->position.z << g_mapScaleShift) & 0xffff;
        packet->uv0Clut = 0x7c850000;
        packet->uv1Tpage = 0x39002f;
        packet->uv2 = 0x2f00;
        packet->uv3 = 0x2f2f;
        packet->sizeAngle = data->kind.follow.sizeAngle;
        packet->x3y3 = 0;
        packet++;
        g_nextEffectPacket = (uint32_t *)packet;
    }
}

/* 0x800F06E4 */
void CutsceneBattleEffect_CloudStreak(Unit *self)
{
    uint32_t side;
    ChainSpacing *style;
    ChainPoint point;
    CutsceneBattleEffectData *data;
    EffectSprite *packet;
    int brightness;
    int remaining;
    uint32_t segment;
    uint32_t shade;
    int frameUV;
    int spacing;
    short age;

    data = CUTSCENE_BATTLE_EFFECT_DATA(self);
    if (self->state == 0) {
        ENTITY_START_STATE(self, 1);
        ZeroWordRange(data, &self->data.words[3]);
        data->kind.fade.age = 0;
        data->kind.fade.lifetime = (signed char)self->spawn.settings.spawnSetting2 << 2;
    }
    style = &g_cutsceneBattleEffectCloudStreakStyles[(signed char)self->spawn.settings.spawnSetting];
    MoveShortPositionAtHeading(&self->position.x, self->extra.heading, 0, 0, style->speed);
    age = data->kind.fade.age;
    packet = (EffectSprite *)g_nextEffectPacket;
    if (age < 16) {
        brightness = 16;
        if ((signed char)self->spawn.settings.spawnSetting3 != 0) {
            brightness = age * 2;
        }
    } else {
        remaining = data->kind.fade.lifetime - age;
        brightness = 16;
        if (remaining < brightness) {
            brightness = remaining;
        }
    }
    for (side = 0; side < 2; side++) {
        point.x = self->position.x;
        point.y = self->position.y;
        point.z = self->position.z;
        if (side == 0) {
            segment = 0;
            spacing = style->spacing;
        } else {
            spacing = style->spacing - style->spacingStep;
            segment = 1;
            MoveShortPositionAtHeading(&point.x, self->extra.heading, 0, 0, spacing * 8);
        }
        for (; segment < 8; segment++) {
            shade = (brightness * (8 - segment)) >> 3;
            shade |= (shade << 8) | (shade << 16);
            frameUV = g_cutsceneBattleEffectCloudStreakFrameUVs[(segment + (data->kind.fade.age >> 2)) & 3];
            packet->colorCode = shade | 0x2e000000;
            packet->xy = ((uint32_t)(uint16_t)point.y << 16) | (uint16_t)point.x;
            packet->z = point.z;
            packet->uv0Clut = frameUV + 0x7c910030;
            packet->uv1Tpage = frameUV + 0x2e005f;
            packet->uv2 = frameUV + 0x2f30;
            packet->uv3 = frameUV + 0x2f5f;
            packet->sizeAngle = spacing;
            packet->x3y3 = 0;
            packet++;
            spacing -= style->spacingStep - (self->spawn.settings.spawnSetting4 & 0xf);
            MoveShortPositionAtHeading(&point.x, self->extra.heading, 0, 0, side == 0 ? -(spacing * 8) : spacing * 8);
        }
    }
    g_nextEffectPacket = (uint32_t *)packet;
    if (++data->kind.fade.age == data->kind.fade.lifetime) {
        RemoveUnit(self);
    }
}
