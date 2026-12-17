#include "callbacks_entity.h"
#include "common_entity_dispatchers.h"
#include "effect_functions.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_views.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "models_misc.h"
#include "packet_tags.h"
#include "player.h"
#include "player_record.h"
#include "random.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "entity_dispatch.h"
#include "effect_sprite.h"
#include "rising_smoke_work_views.h"
#include "model_part_transform_views.h"

/* 0x800EF758 */
uint8_t g_risingSmokeSettings[38][4] = {
    { 0, 8, 4, 48 },  { 0, 8, 4, 64 },   { 0, 8, 4, 80 },   { 3, 8, 4, 48 },   { 3, 8, 4, 64 },   { 3, 8, 4, 80 },
    { 0, 8, 4, 16 },  { 0, 4, 4, 16 },   { 0, 8, 4, 24 },   { 1, 12, 4, 48 },  { 2, 1, 4, 48 },   { 2, 8, 4, 32 },
    { 2, 1, 4, 64 },  { 2, 1, 4, 128 },  { 2, 1, 4, 160 },  { 2, 8, 4, 64 },   { 2, 1, 8, 32 },   { 2, 2, 12, 48 },
    { 0, 3, 4, 12 },  { 0, 12, 8, 160 }, { 129, 8, 4, 48 }, { 129, 8, 4, 96 }, { 129, 8, 1, 96 }, { 2, 1, 4, 16 },
    { 0, 8, 8, 255 }, { 129, 8, 2, 32 }, { 0, 8, 4, 96 },   { 1, 8, 1, 96 },   { 0, 4, 12, 16 },  { 129, 8, 1, 64 },
    { 3, 8, 1, 96 },  { 2, 4, 4, 128 },  { 0, 8, 12, 32 },  { 0, 0, 12, 255 }, { 3, 8, 1, 192 },  { 2, 4, 4, 208 },
    { 2, 4, 4, 255 }, { 131, 8, 4, 16 },
};

/* 0x800EA81C */
void RisingSmoke_Init(Model *self)
{
    uint8_t *settings = g_risingSmokeSettings[self->variant];
    self->previousPosition.x.value = 0;
    self->previousPosition.y.value = 0;
    self->previousPosition.z.value = 0;
    FLYING_SMOKE_DATA(self)->timer = 0;
    FLYING_SMOKE_DATA(self)->puffTimer = 0;
    self->flags &= ~ENTITY_VISIBLE;
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    FLYING_SMOKE_DATA(self)->rise = self->spawn.values.spawnValue2;
    FLYING_SMOKE_DATA(self)->drift = settings[1];
    if ((settings[0] & 1) == 0)
        FLYING_SMOKE_DATA(self)->owner = 0;
    self->state = 1;
}

/* 0x800EAF28 */
void RisingSmoke_RemoveWhenDone(Model *self)
{
    if (FLYING_SMOKE_DATA(self)->timer == 0) {
        RemoveModel(self);
    }
}

/* 0x800EA7E0 */
void UpdateRisingSmoke(Model *self)
{
    ENTITY_HANDLER(self, g_risingSmokeStates, state)(self);
}

/* 0x800EA894 */
void RisingSmoke_AnimatePuffs(Model *self)
{
    uint8_t *settings;
    RisingSmokeTrail *trail;
    int16_t tpage;
    uint32_t random;
    int i;
    int age;
    int frameU;
    int frameV;
    int shade;
    int drift;
    EffectSprite *packet;

    settings = g_risingSmokeSettings[self->variant];
    trail = RISING_SMOKE_TRAIL(self);
    tpage = (settings[0] & 2) ? 0x2e : 0x4e;
    if (self->previousPosition.x.value != 0 || self->previousPosition.z.value != 0) {
        for (i = 0; i < 14; i++) {
            if ((FLYING_SMOKE_DATA(self)->timer >> i) & 1) {
                trail->work.points[i].x += self->previousPosition.x.parts.units;
                trail->work.points[i].z += self->previousPosition.z.parts.units;
            }
        }
        if (settings[0] & 0x80) {
            trail->position.components.x.parts.units -= self->previousPosition.x.parts.units;
            trail->position.components.z.parts.units -= self->previousPosition.z.parts.units;
        }
        self->previousPosition.x.value = 0;
        self->previousPosition.z.value = 0;
    }
    for (i = 0; i < 14; i++) {
        if ((FLYING_SMOKE_DATA(self)->timer >> i) & 1) {
            if (--trail->work.points[i].t != 0) {
                /* The same step as NEXT_RANDOM2(), written out. */
                random = g_randomSeed * 2;
                random += g_randomSeed >> 31;
                random += 1;
                random ^= RANDOM_SEED_XOR;
                g_randomSeed = random;
                trail->work.points[i].y =
                    trail->work.points[i].y + 3 - ((signed char)FLYING_SMOKE_DATA(self)->drift + (random & 7));
                if (trail->work.sway[i][0] > 0) {
                    drift = trail->driftX + 1;
                    trail->work.sway[i][0]--;
                } else {
                    drift = trail->driftX - 1;
                    trail->work.sway[i][0]++;
                }
                if (trail->work.sway[i][0] == 0) {
                    trail->work.sway[i][0] = ((random >> 4) & 0xf) - 8;
                }
                trail->work.points[i].x += drift;
                if (trail->work.sway[i][1] > 0) {
                    drift = trail->driftZ + 1;
                    trail->work.sway[i][1]--;
                } else {
                    drift = trail->driftZ - 1;
                    trail->work.sway[i][1]++;
                }
                if (trail->work.sway[i][1] == 0) {
                    trail->work.sway[i][1] = ((random >> 8) & 0xf) - 8;
                }
                trail->work.points[i].z += drift;
                age = 64 - trail->work.points[i].t;
                frameU = g_risingSmokeFrames[age >> 3];
                frameV = (age >> 5) ? 0x30 : 0;
                shade = trail->work.points[i].t * 2 + 16;
                shade |= (shade << 16) | (shade << 8);
                packet = (*(EffectSprite **)&g_nextEffectPacket)++;
                FIEffectPlace(packet, i, 0); /* frame interpolation */
                packet->colorCode = shade | 0x2e000000;
                packet->xy = (uint16_t)trail->work.points[i].x | trail->work.points[i].y << 16;
                packet->z = trail->work.points[i].z;
                packet->uv0Clut = frameV << 8 | (EFFECT_SPRITE_PALETTE_BITS << 8) | frameU;
                packet->uv1Tpage = (tpage << 16) | (frameV << 8) | (frameU + 0x2f);
                packet->uv2 = (frameV + 0x2f) << 8 | frameU;
                packet->uv3 = (frameV + 0x2f) << 8 | (frameU + 0x2f);
                packet->sizeAngle = ((((age * 4) + 64) * settings[3]) >> 6) & 0xffff;
                packet->x3y3 = 0;
            } else {
                FLYING_SMOKE_DATA(self)->timer &= ~(1 << i) & 0x3fff;
            }
        }
    }
    g_risingSmokeSteps[self->step](self);
}

/* 0x800EAC3C */
void RisingSmoke_UpdateTrailPoints(Model *self)
{
    uint8_t *settings;
    EntityBody *owner;
    RisingSmokeTrail *trail;
    int i;
    uint8_t interval;
    int random;
    short partPoint[3];
    short point[3];

    trail = RISING_SMOKE_TRAIL(self);
    settings = g_risingSmokeSettings[self->variant];
    if (FLYING_SMOKE_DATA(self)->puffTimer == 0) {
        for (i = 0; i < 14; i++) {
            if (((FLYING_SMOKE_DATA(self)->timer >> i) & 1) == 0) {
                if (settings[0] & 1) {
                    owner = FLYING_SMOKE_DATA(self)->owner;
                    if (owner != 0) {
                        if ((settings[0] & 0x80) == 0) {
                            trail->work.points[i].x = owner->position.components.x.parts.units;
                            trail->work.points[i].y = FLYING_SMOKE_DATA(self)->owner->position.components.y.parts.units;
                            trail->work.points[i].z = FLYING_SMOKE_DATA(self)->owner->position.components.z.parts.units;
                        } else {
                            partPoint[0] = self->position.components.x.parts.units;
                            partPoint[1] = self->position.components.y.parts.units;
                            partPoint[2] = self->position.components.z.parts.units;
                            TransformPointByModelPart(FLYING_SMOKE_DATA(self)->owner, self->statsRow, partPoint, point);
                            trail->work.points[i].x = point[0];
                            trail->work.points[i].y = point[1];
                            trail->work.points[i].z = point[2];
                        }
                    }
                } else {
                    trail->work.points[i].x = self->position.components.x.parts.units;
                    trail->work.points[i].y = self->position.components.y.parts.units;
                    trail->work.points[i].z = self->position.components.z.parts.units;
                }
                trail->work.points[i].t = (uint16_t)NEXT_RANDOM2() % 16 + 48;
                random = NEXT_RANDOM2();
                trail->work.sway[i][0] = ((random >> 4) & 0xf) - 8;
                trail->work.sway[i][1] = ((random >> 8) & 0xf) - 8;
                *(short *)&FLYING_SMOKE_DATA(self)->timer |= 1 << i;
                interval = settings[2];
                FLYING_SMOKE_DATA(self)->puffTimer = (uint16_t)NEXT_RANDOM2() % interval + interval;
                break;
            }
        }
    } else {
        FLYING_SMOKE_DATA(self)->puffTimer--;
    }
    if (trail->duration != 0) {
        if (--FLYING_SMOKE_DATA(self)->rise == 0) {
            self->step = 2;
        }
    }
    if (settings[0] & 1) {
        if (FLYING_SMOKE_DATA(self)->owner != 0 && (signed char)FLYING_SMOKE_DATA(self)->owner->flags == 0) {
            self->step = 2;
        }
    }
}

extern ModelFunc g_ninoRuinsCKeyPickupStates[];

/* 0x800F252C */
void UpdateNinoRuinsCKeyPickup(Model *self)
{
    ENTITY_HANDLER(self, g_ninoRuinsCKeyPickupStates, state)(self);
}
