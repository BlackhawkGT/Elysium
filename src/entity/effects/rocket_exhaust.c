#include "callbacks_entity.h"
#include "common_entity_dispatchers.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_dispatch.h"
#include "entity_pool_updates.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "model_part_transform_views.h"
#include "models_misc.h"
#include "player.h"
#include "random.h"
#include "rocket_exhaust.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "world_functions.h"

typedef struct ShortPoint {
    short x, y, z;
} ShortPoint;

/* 0x800EBBE0 */
void RocketExhaust_Init(Model *self)
{
    uint8_t *settings;
    RocketExhaustWork *work;
    settings = g_rocketExhaustSettings[self->variant];
    self->flags &= ~ENTITY_VISIBLE;
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    work = ROCKET_EXHAUST_WORK(self);
    *(uint32_t *)&ROCKET_EXHAUST_WORK(self)->points[1].z = 0;
    *(uint32_t *)&ROCKET_EXHAUST_WORK(self)->points[2].x = 0;
    *(uint32_t *)&ROCKET_EXHAUST_WORK(self)->points[2].z = 0;
    ROCKET_EXHAUST_DATA(self)->partMask = 0;
    ROCKET_EXHAUST_DATA(self)->puffTimer = 0;
    ROCKET_EXHAUST_DATA(self)->scaleY = work->initialScaleY;
    ROCKET_EXHAUST_DATA(self)->setting = settings[1];
    if (g_eventScenePart == 1) {
        work->flags = 2;
        work->nextFade = 1;
    } else {
        work->flags = 0;
    }
    if ((settings[0] & 1) == 0) {
        ROCKET_EXHAUST_DATA(self)->owner = 0;
    }
    self->state = 1;
}

/* 0x800EBC7C */
void RocketExhaust_DrawPuffs(Model *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    uint8_t *settings;
    RocketExhaustWork *work;
    EventScene *scene;
    EffectSprite *packet;
    uint32_t color;
    int i;
    int age;
    uint8_t frame;
    uint8_t shade;
    int texU;
    int texV;
    int texturePage;
    int size;

    frame = 0;
    settings = g_rocketExhaustSettings[self->variant];
    work = ROCKET_EXHAUST_WORK(self);
    scene = &g_eventScene;
    for (i = 0; i < 18; i++) {
        if (((uint16_t)ROCKET_EXHAUST_DATA(self)->partMask >> i) & 1) {
            if (scene->cue == 1 && scene->part == 1 && scene->entitiesData.entities[0][10] == 1) {
                work->flags |= 1;
            } else if ((work->flags & 1) == 0) {
                if (work->points[i].t > 0) {
                    work->points[i].t--;
                } else if (self->variant == 0 || self->variant == 2) {
                    ROCKET_EXHAUST_DATA(self)->partMask &= ~(1 << i) & 0x3fffu;
                }
            } else if (work->brightness[i] < 40) {
                if (work->points[i].t > 0) {
                    work->points[i].t--;
                } else if (self->variant == 0 || self->variant == 2) {
                    ROCKET_EXHAUST_DATA(self)->partMask &= ~(1 << i) & 0x3fffu;
                }
            }
            if (self->variant == 0 || self->variant == 2) {
                color = 0x606060;
                age = 16 - work->points[i].t;
            } else {
                if (scene->entitiesData.entities[0][10] == 1) {
                    if (work->flags & 2) {
                        age = 128 - work->points[i].t;
                    } else {
                        age = 64 - work->points[i].t;
                    }
                    frame = age >> 3;
                    shade = g_rocketExhaustBrightnessSteps[frame] + age % 8 * 2;
                    if (shade > 96) {
                        shade = 96;
                    }
                    color = shade << 16 | shade << 8 | shade;
                } else {
                    if (work->flags & 2) {
                        age = 128 - work->points[i].t;
                    } else {
                        age = 64 - work->points[i].t;
                    }
                    frame = age >> 3;
                    shade = g_rocketExhaustBrightnessSteps[frame] + age % 8 * 2;
                    if (shade > 96) {
                        shade = 96;
                    }
                    color = shade << 16 | shade << 8 | shade;
                }
            }
            packet = (EffectSprite *)g_nextEffectPacket;
            g_nextEffectPacket += 10;
            FIEffectPlace(packet, i, 0); /* frame interpolation */
            texU = 0;
            texV = 0;
            texturePage = 0x3c;
            /* Dead code - this has no effect. */
            if (frame == 7 || frame == 0) {
                shade = 96;
            }
            if ((work->flags & 1) && work->nextFade > i) {
                if ((g_frameCounter & 3) == 0) {
                    work->brightness[i] -= 2;
                }
                if (work->brightness[i] < 0) {
                    work->brightness[i] = 0;
                }
                color = work->brightness[i] << 16 | work->brightness[i] << 8 | work->brightness[i];
            }
            /* All four branches draw the same sprite. Any age limit compiles the same here. */
            if (frame < 7) {
                if (age < 64) {
                    packet->colorCode = color | 0x2e000000;
                } else {
                    packet->colorCode = color | 0x2e000000;
                }
                packet->xy = (uint16_t)work->points[i].x | work->points[i].y << 16;
                packet->z = work->points[i].z;
            } else {
                if (age < 64) {
                    packet->colorCode = color | 0x2e000000;
                } else {
                    packet->colorCode = color | 0x2e000000;
                }
                packet->xy = (uint16_t)work->points[i].x | work->points[i].y << 16;
                packet->z = work->points[i].z;
            }
            if (frame < 7) {
                packet->uv0Clut = texV << 8 | texU | 0x7d800000;
            } else {
                packet->uv0Clut = texV << 8 | texU | 0x7d800000;
            }
            packet->uv1Tpage = texturePage << 16 | texV << 8 | (texU + 0x3f);
            packet->uv2 = (texV + 0x3f) << 8 | texU;
            packet->uv3 = (texV + 0x3f) << 8 | (texU + 0x3f);
            size = (age * 4 + 64) * settings[3] >> 6;
            packet->x3y3 = 0;
            packet->sizeAngle = (NEXT_RANDOM2() & 0xfff) << 16 | size & 0xffff;
        }
    }
    if (work->flags & 1) {
        if (++work->nextFade > 19) {
            work->nextFade = 19;
        }
    }
    g_rocketExhaustSteps[self->step](self);
}

/* 0x800EC0A4 */
void RocketExhaust_EmitPuffs(Model *self)
{
    uint8_t *settings;
    Actor *source;
    RocketExhaustWork *work;
    uint32_t random;
    int i;
    uint8_t interval;
    ShortPoint offset;
    ShortPoint out;

    work = ROCKET_EXHAUST_WORK(self);
    settings = g_rocketExhaustSettings[self->variant];
    source = ROCKET_EXHAUST_DATA(self)->owner;
    if (ROCKET_EXHAUST_DATA(self)->puffTimer == 0) {
        for (i = 0; i < 18; i++) {
            if ((((uint16_t)ROCKET_EXHAUST_DATA(self)->partMask >> i) & 1) == 0) {
                if (settings[0] & 0x80) {
                    offset.x = 0;
                    offset.y = 160;
                    offset.z = 0;
                    TransformPointByModelPart(ROCKET_EXHAUST_DATA(self)->owner, 0, &offset, &out);
                    work->points[i].x = out.x;
                    work->points[i].y = out.y;
                    work->points[i].z = out.z;
                } else {
                    work->points[i].x = source->position.components.x.parts.units;
                    work->points[i].y = source->position.components.y.parts.units;
                    work->points[i].z = source->position.components.z.parts.units;
                }
                if (self->variant == 0 || self->variant == 2) {
                    work->points[i].t = 16;
                } else if (work->flags & 2) {
                    work->points[i].t = 128;
                } else {
                    work->points[i].t = 64;
                }
                work->brightness[i] = 96;
                *(uint16_t *)&ROCKET_EXHAUST_DATA(self)->partMask |= 1 << i;
                random = NEXT_RANDOM_SEED2(g_randomSeed);
                interval = settings[2];
                g_randomSeed = random;
                ROCKET_EXHAUST_DATA(self)->puffTimer = (int)(random & 0xffff) % interval + interval;
                return;
            }
        }
    } else {
        ROCKET_EXHAUST_DATA(self)->puffTimer--;
    }
}

extern ModelFunc g_rocketExhaustStates[];

/* 0x800EBBA4 */
void UpdateRocketExhaust(Model *self)
{
    ENTITY_HANDLER(self, g_rocketExhaustStates, state)(self);
}
