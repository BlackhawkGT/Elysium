#include "drache_ships.h"
#include "effect_light.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_views.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gpu_primitives.h"
#include "main_resource_sound_dispatch.h"
#include "models_misc.h"
#include "packet_tags.h"
#include "player_views.h"
#include "scalar_types.h"
#include "units.h"
#include "world_functions.h"
#include "cutscene_battle_effect_rising_cloud_streak.h"

/* 0x800F0C90 */
void CutsceneBattleEffect_GunShot(Unit *self)
{
    CutsceneBattleEffectData *data;
    uint8_t *packet;
    LongVector rotationOutput;
    EntityBody *owner;
    data = CUTSCENE_BATTLE_EFFECT_DATA(self);
    if (self->state == 0) {
        ENTITY_START_STATE(self, 1);
        ZeroWordRange(data, &self->data.words[3]);
        owner = GetEntityByHandle((signed char)self->spawn.settings.spawnSetting);
        rotationOutput = RotateVectorYXZ(&owner->rotation, 0, 0, -1024);
        data->kind.follow.x = rotationOutput.x >> 16;
        data->kind.follow.y = rotationOutput.y >> 16;
        data->kind.fade.speed = rotationOutput.z >> 16;
        data->kind.fade.age = 0;
    } else {
        self->position.x += data->kind.follow.x;
        self->position.y += data->kind.follow.y;
        self->position.z += data->kind.fade.speed;
    }
    packet = (uint8_t *)g_nextEffectPacket;
    ((EffectSprite *)packet)->colorCode = 0x2ec04040;
    ((EffectSprite *)packet)->xy = ((uint32_t)(uint16_t)self->position.y << 16) | ((uint32_t)self->position.x & 0xffff);
    ((EffectSprite *)packet)->z = self->position.z;
    ((EffectSprite *)packet)->uv0Clut = 0x7c112000;
    ((EffectSprite *)packet)->uv1Tpage = 0x2f201f;
    ((EffectSprite *)packet)->uv2 = 0x3f00;
    ((EffectSprite *)packet)->uv3 = 0x3f1f;
    ((EffectSprite *)packet)->sizeAngle = (((uint32_t)data->kind.fade.age << 23) & 0x0fff0000) | 0x60;
    ((EffectSprite *)packet)->x3y3 = 0;
    packet += 0x28;
    ((EffectLight *)packet)->color = 0xf0802020;
    ((EffectLight *)packet)->outerColor = 0x22000000;
    *(int *)&((EffectLight *)packet)->x = (uint16_t)self->position.x | ((uint32_t)self->position.y << 16);
    *(int *)&((EffectLight *)packet)->z = (uint16_t)self->position.z | 0x20000;
    *(int *)&((EffectLight *)packet)->innerSize = 0x500000;
    ((EffectLight *)packet)->arcShape = 0x4000;
    *(uint8_t **)&g_nextEffectPacket = packet + 0x18;
    if (++data->kind.fade.age == 16) {
        RemoveUnit(self);
    }
}

/* 0x800EA83C */
void CutsceneBattleEffect_RisingCloudStreak(Unit *self)
{
    uint32_t segment;
    int brightness;
    uint32_t side;
    ShortVector point;
    CutsceneBattleEffectData *data;
    BattleEffectStyle *style;
    uint8_t *packet;
    int spacing;
    int sideStep;
    uint32_t shade;
    uint32_t frameUV;
    int growth;
    int remaining;

    data = CUTSCENE_BATTLE_EFFECT_DATA(self);
    if (self->state == 0) {
        ENTITY_START_STATE(self, 1);
        ZeroWordRange(data, &self->data.words[3]);
        data->kind.fade.age = 0;
        data->kind.fade.lifetime = (short)((signed char)self->spawn.settings.spawnSetting2 << 2);
    }
    style = &g_cutsceneBattleEffectRisingCloudStreakStyles[(signed char)self->spawn.settings.spawnSetting];
    MoveShortPositionAtHeading(&self->position.x, self->extra.heading, 0, style->speed, style->speed);
    packet = (uint8_t *)g_nextEffectPacket;
    if (data->kind.fade.age < 16) {
        brightness = 16;
        if ((signed char)self->spawn.settings.spawnSetting3 != 0) {
            brightness = data->kind.fade.age * 2;
        }
    } else {
        remaining = data->kind.fade.lifetime - data->kind.fade.age;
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
            sideStep = style->segmentStep;
            spacing = style->size;
        } else {
            sideStep = style->segmentStep - style->segmentStepChange;
            spacing = style->size - style->sizeStep;
            segment = 1;
            MoveShortPositionAtHeading(&point.x, self->extra.heading, 0, -sideStep, sideStep);
        }
        for (; segment < 8; segment++) {
            shade = brightness * (8 - segment) >> 3;
            shade |= (shade << 8) | (shade << 16);
            frameUV = g_cutsceneBattleEffectRisingCloudStreakFrameUVs[(segment + (data->kind.fade.age >> 2)) & 3];
            ((EffectSprite *)packet)->colorCode = shade | 0x2e000000;
            ((EffectSprite *)packet)->xy = ((uint32_t)(uint16_t)point.y << 16) | (uint16_t)point.x;
            ((EffectSprite *)packet)->z = point.z;
            ((EffectSprite *)packet)->uv0Clut = frameUV + 0x7c910030;
            ((EffectSprite *)packet)->uv1Tpage = frameUV + 0x2e005f;
            ((EffectSprite *)packet)->uv2 = frameUV + 0x2f30;
            ((EffectSprite *)packet)->uv3 = frameUV + 0x2f5f;
            ((EffectSprite *)packet)->sizeAngle = spacing;
            ((EffectSprite *)packet)->x3y3 = 0;
            packet += 0x28;
            growth = self->spawn.settings.spawnSetting4 & 0xf;
            spacing -= style->sizeStep - growth;
            sideStep -= style->segmentStepChange - growth * 8;
            if (side == 0) {
                MoveShortPositionAtHeading(&point.x, self->extra.heading, 0, -sideStep, -sideStep);
            } else {
                MoveShortPositionAtHeading(&point.x, self->extra.heading, 0, sideStep, sideStep);
            }
        }
    }
    *(uint8_t **)&g_nextEffectPacket = packet;
    if (++data->kind.fade.age == data->kind.fade.lifetime) {
        RemoveUnit(self);
    }
}
