#include "common_entity_dispatchers.h"
#include "entity.h"
#include "scalar_types.h"
#include "game_functions.h"
#include "game_globals.h"
#include "runtime_effect_tables.h"
#include "packet_tags.h"
#include "effect_sprite.h"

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
