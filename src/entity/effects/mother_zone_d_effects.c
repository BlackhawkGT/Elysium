#include "angles.h"
#include "effect_functions.h"
#include "electric_ball.h"
#include "entity.h"
#include "entity_dispatch.h"
#include "game_functions.h"
#include "game_macros.h"
#include "packet_tags.h"
#include "random.h"
#include "state_tables.h"
#include "unit_sprite_animation.h"
#include "units.h"

extern UnitFunc g_motherZoneDSpriteAnimationVariants[];

extern UnitFunc g_seraFirstFormSparkleMotherZoneDVariants[];

/* 0x800F5034 */
void UpdateMotherZoneDUnit(Unit *self)
{
    ENTITY_HANDLER(self, g_motherZoneDSpriteAnimationVariants, variant)(self);
}

/* 0x800F33A0 */
void QueueDoubleGlowSprite(Unit *self, CounterUnitData *data)
{
    EffectPacket *packet = (EffectPacket *)g_nextEffectPacket;

    packet->c = (int16_t)data->timer * 0x100e0e | 0xF0000000;
    packet->mode = 0x22000000;
    packet->xy = *(uint32_t *)&self->position.x;
    packet->z = (uint16_t)self->position.z | 0x30000;
    packet->tex = (int16_t)data->valueData.value << 16;
    packet->tag = 0x60004000;
    packet++;
    packet->c = (int16_t)data->timer * 0xc0000 | 0xF0000000;
    packet->mode = 0x22000000;
    packet->xy = *(uint32_t *)&self->position.x;
    packet->z = (uint16_t)self->position.z | 0x30000;
    packet->tex = (int16_t)data->valueData.value << 18;
    packet->tag = 0x60004000;
    packet++;
    g_nextEffectPacket = (uint32_t *)packet;
}

/* 0x800F4D44 */
void UpdateSeraFirstFormSparkle_MotherZoneD(Unit *self)
{
    ENTITY_HANDLER(self, g_seraFirstFormSparkleMotherZoneDVariants, variant)(self);
}

/* 0x800F5070 */
void MotherZoneDUnit_PlaySpriteAnimation(Unit *self)
{
    UnitSpriteAnimationData *scroll;
    EffectSprite *packet;
    FlameDrawPoint scaledPosition;
    int textureLeft;
    int textureRight;
    /* Dead code - this stack space is never used. */
    uint8_t unused[24];
    scroll = (UnitSpriteAnimationData *)&self->data;
    if (self->state == 0) {
        self->spawnFlags |= SPAWN_LATE_UPDATE;
        ZeroWordRange(scroll, &self->data.words[3]);
        scroll->frame = 6;
        scroll->step = 2;
        self->state = 1;
    }
    scaledPosition = *(FlameDrawPoint *)&self->position;
    scaledPosition.vx <<= g_mapScaleShift;
    scaledPosition.vy <<= g_mapScaleShift;
    scaledPosition.vz <<= g_mapScaleShift;
    textureLeft = scroll->timer;
    textureRight = textureLeft + 0x1f;
    packet = (EffectSprite *)g_nextEffectPacket;
    packet->colorCode = 0x2e808080;
    packet->xy = ((uint32_t)(uint16_t)scaledPosition.vy << 16) | (uint16_t)scaledPosition.vx;
    packet->z = (uint16_t)scaledPosition.vz;
    packet->uv0Clut = textureLeft | 0x3c388000;
    packet->uv1Tpage = textureRight | 0x2e8000;
    packet->uv2 = textureLeft | 0x9f00;
    packet->uv3 = textureRight | 0x9f00;
    packet->sizeAngle = (signed char)self->spawn.settings.spawnSetting3;
    packet->x3y3 = 0;
    g_nextEffectPacket += 10;
    if (scroll->frame == 0) {
        if ((signed char)self->spawn.settings.spawnSetting == 0) {
            RemoveUnit(self);
            return;
        }
        self->spawn.settings.spawnSetting--;
        return;
    }
    if (--scroll->step == 0) {
        scroll->step = 2;
        scroll->timer += 32;
        scroll->frame--;
    }
}

/* 0x800F4D80 */
void SeraFirstFormSparkle_MotherZoneD_PlaySpriteAnimation(Unit *self)
{
    AngledSpriteAnimationData *scroll;
    EffectSprite *packet;
    FlameDrawPoint scaledPosition;
    int textureLeft;
    int textureRight;
    /* Dead code - this stack space is never used. */
    uint8_t unused[24];
    scroll = (AngledSpriteAnimationData *)&self->data;
    if (self->state == 0) {
        self->spawnFlags |= SPAWN_LATE_UPDATE;
        ZeroWordRange(scroll, &self->data.words[3]);
        scroll->frame = 5;
        scroll->step = 1;
        scroll->angle = (NEXT_RANDOM2() >> 2) & ANGLE_MASK;
        self->extra.ownerIndex -= ACTOR_FIRST_INDEX;
        self->state = 1;
    }
    self->position.x += g_actors[self->extra.ownerIndex].position.components.x.parts.units -
                        g_actors[self->extra.ownerIndex].previousPosition.x.parts.units;
    self->position.y += g_actors[self->extra.ownerIndex].position.components.y.parts.units -
                        g_actors[self->extra.ownerIndex].previousPosition.y.parts.units;
    self->position.z += g_actors[self->extra.ownerIndex].position.components.z.parts.units -
                        g_actors[self->extra.ownerIndex].previousPosition.z.parts.units;
    scaledPosition = *(FlameDrawPoint *)&self->position;
    scaledPosition.vx <<= g_mapScaleShift;
    scaledPosition.vy <<= g_mapScaleShift;
    scaledPosition.vz <<= g_mapScaleShift;
    textureLeft = scroll->timer;
    textureRight = textureLeft + 0x1f;
    packet = (EffectSprite *)g_nextEffectPacket;
    packet->colorCode = 0x2e808080;
    packet->xy = ((uint32_t)(uint16_t)scaledPosition.vy << 16) | (uint16_t)scaledPosition.vx;
    packet->z = (uint16_t)scaledPosition.vz;
    packet->uv0Clut = textureLeft | 0x3c388000;
    packet->uv1Tpage = textureRight | 0x2e8000;
    packet->uv2 = textureLeft | 0x9f00;
    packet->uv3 = textureRight | 0x9f00;
    packet->sizeAngle = (signed char)self->spawn.settings.spawnSetting3 | scroll->angle << 16;
    packet->x3y3 = 0;
    g_nextEffectPacket = (uint32_t *)(packet + 1);
    if (scroll->frame == 0) {
        if ((signed char)self->spawn.settings.spawnSetting == 0) {
            RemoveUnit(self);
            return;
        }
        self->spawn.settings.spawnSetting--;
        return;
    }
    if (--scroll->step == 0) {
        scroll->timer += 32;
        scroll->frame--;
        scroll->step = 1;
    }
}
