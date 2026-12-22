#include "callbacks_entity.h"
#include "common_entity_dispatchers.h"
#include "controller.h"
#include "effect_sprite.h"
#include "effects_small.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "message_window.h"
#include "packet_tags.h"
#include "random.h"
#include "runtime_effect_tables.h"
#include "scalar_types.h"
#include "sound_names.h"
#include "state_tables.h"

/* 0x800D7D70 */
void UpdateAnimatedSpriteUnit(Unit *unit)
{
    g_spriteUnitStates[unit->state](unit);
}

void UpdateAnimatedSpriteUnit_Stage00(Unit *unit)
{
    g_stage00SpriteUnitStates[unit->state](unit);
}

void UpdateAnimatedSpriteUnit_KitoVillage(Unit *unit)
{
    g_kitoVillageSpriteUnitStates[unit->state](unit);
}

/* 0x800D7FD4 */
void UpdateColorBurstUnit(Unit *unit)
{
    g_colorBurstUnitStates[unit->state](unit, unit->data.bytes);
}

/* 0x800D7E48 */
void PlaySpriteFrameAnimation(Unit *unit)
{
    SpriteKeyframe *frame;
    SpriteKeyframe *drawFrame;
    EffectSprite *out;
    int u0;
    int v0;
    int u1;
    int v1;
    uint32_t colorCode;
    AnimatedSpriteVariant *texture;
    unit->spawn.settings.spawnSetting4++;
    frame = ANIMATED_SPRITE_UNIT_DATA(unit)->frame;
    if ((signed char)unit->spawn.settings.spawnSetting3 < (signed char)unit->spawn.settings.spawnSetting4) {
        if ((signed char)frame->next < 0) {
            if ((signed char)frame->next == -1)
                RemoveUnit(unit);
            else
                ANIMATED_SPRITE_UNIT_DATA(unit)->frame = ANIMATED_SPRITE_UNIT_DATA(unit)->frames + (frame->next & 0x7f);
        } else {
            ANIMATED_SPRITE_UNIT_DATA(unit)->frame = frame + 1;
        }
        unit->spawn.settings.spawnSetting3 = ANIMATED_SPRITE_UNIT_DATA(unit)->frame->frames;
        unit->spawn.settings.spawnSetting4 = 0;
    }
    drawFrame = ANIMATED_SPRITE_UNIT_DATA(unit)->frame;
    texture = &g_spriteTextureInfos[unit->variant];
    colorCode = drawFrame->color | (uint32_t)texture->semitransparency << 25;
    out = (EffectSprite *)g_nextEffectPacket;
    u0 = drawFrame->u0;
    v0 = drawFrame->v0;
    u1 = drawFrame->u1;
    v1 = drawFrame->v1;
    out->colorCode = colorCode;
    out->xy = (uint16_t)unit->position.x | (unit->position.y << 16);
    out->z = unit->position.z;
    out->uv0Clut = ((uint32_t)g_spriteTextureInfos[unit->variant].clut << 16) | (v0 << 8) | u0;
    out->uv1Tpage = ((uint32_t)g_spriteTextureInfos[unit->variant].texturePage << 16) | (v0 << 8) | u1;
    out->uv2 = (v1 << 8) | u0;
    out->uv3 = (v1 << 8) | u1;
    out->sizeAngle =
        ((uint32_t)ANIMATED_SPRITE_UNIT_DATA(unit)->frame->angleStep << 20) |
        ((uint16_t)unit->spawn.values.spawnValue + (uint8_t)ANIMATED_SPRITE_UNIT_DATA(unit)->frame->sizeStep);
    out->x3y3 = 0;
    g_nextEffectPacket += 10;
}

extern UnitFunc g_saulKadaRuinsBAnimatedSpriteUnitStates[];

/* 0x800F96A0 */
void SaulKadaRuinsB_UpdateAnimatedSpriteUnit(Unit *unit)
{
    g_saulKadaRuinsBAnimatedSpriteUnitStates[unit->state](unit);
}

/* 0x800D7DAC */
void InitAnimatedSpriteUnit(Unit *self)
{
    int sound;
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    ANIMATED_SPRITE_UNIT_DATA(self)->frames = ANIMATED_SPRITE_UNIT_DATA(self)->frame =
        g_animatedSpriteAnimations[self->variant];
    self->spawn.settings.spawnSetting3 = ANIMATED_SPRITE_UNIT_DATA(self)->frame->frames;
    self->spawn.settings.spawnSetting4 = 0;
    sound = g_spriteTextureInfos[self->variant].sound;
    if (sound >= 0) {
        PlaySoundAtShortPosition(sound, &self->position.x);
    }
    self->state++;
}

/* 0x800D8010 */
void InitColorBurstUnit(Unit *self, uint8_t *data)
{
    uint32_t color;
    uint32_t seed;
    uint32_t nextSeed;
    uint32_t i;
    int variant;
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    color = g_colorBurstColors[self->spawn.settings.spawnSetting3 >> 1];
    variant = self->variant;
    i = color;
    self->phase = (char)(i >> 8);
    self->step = (char)i;
    self->subPhase = (char)(i >> 16);
    if (variant == 0) {
        i = 0;
        do {
            /* Combines low bits from two consecutive random seeds. */
            seed = NEXT_RANDOM_SEED2(g_randomSeed);
            nextSeed = NEXT_RANDOM_SEED2(seed);
            g_randomSeed = nextSeed;
            data[i] = (seed & 0x3f) | ((nextSeed & 3) << 6);
            i++;
        } while (i < 16);
        PlaySoundAtShortPosition(SOUND_ENERGY_BURST, &self->position.x);
        self->spawn.settings.spawnSetting4 = 6;
        self->state = 1;
        return;
    }
    self->spawn.settings.spawnSetting4 = 6;
    self->state = 2;
}

/* 0x800DD41C */
uint32_t g_colorBurstColors[4] = { 0x006060FF, 0x0060FF60, 0x0040C0C0, 0x00FF6060 };
