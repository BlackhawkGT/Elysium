#include "callbacks.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_allocators.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "flutter_fire.h"
#include "flutter_fire_model.h"
#include "flutter_flames.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "hit_record.h"
#include "map_piece.h"
#include "packet_tags.h"
#include "player.h"
#include "player_record.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "sound_names.h"
#include "stage_shared_values.h"
#include "state_tables.h"
#include "struct_copies.h"

/* 0x800EF468 */
FlutterFireTexturePage g_flutterFireTexturePages[4] = {
    { 0x2f, 0x7cd2, 2048 },
    { 0x2e, 0x3c38, 4096 },
    { 0x2e, 0x3c38, 2048 },
    { 0x2e, 0x3c38, 7168 },
};

/* 0x800EF488 */
FlutterFireAnimationFrame g_flutterFireFrames[4][16] = {
    {
        { 0, 64, 31, 31, 1, 0, { 0, 0 } },
        { 32, 64, 31, 31, 1, 0, { 0, 0 } },
        { 64, 64, 31, 31, 1, 0, { 0, 0 } },
        { 96, 64, 31, 31, 1, 0, { 0, 0 } },
        { 128, 64, 31, 31, 1, 0, { 0, 0 } },
        { 160, 64, 31, 31, 1, 0, { 0, 0 } },
        { 192, 64, 31, 31, 1, 0, { 0, 0 } },
        { 224, 64, 31, 31, 1, 0xff, { 0, 0 } },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
    },
    {
        { 0, 128, 55, 55, 1, 0, { 0, 0 } },
        { 56, 128, 55, 55, 1, 0, { 0, 0 } },
        { 112, 128, 55, 55, 1, 0, { 0, 0 } },
        { 168, 128, 55, 55, 1, 0, { 0, 0 } },
        { 0, 184, 55, 55, 1, 0, { 0, 0 } },
        { 56, 184, 55, 55, 1, 0, { 0, 0 } },
        { 112, 184, 55, 55, 1, 0, { 0, 0 } },
        { 168, 184, 55, 55, 1, 0xff, { 0, 0 } },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
    },
    {
        { 0, 128, 55, 55, 1, 0, { 0, 0 } },
        { 56, 128, 55, 55, 1, 0, { 0, 0 } },
        { 112, 128, 55, 55, 1, 0, { 0, 0 } },
        { 168, 128, 55, 55, 1, 0, { 0, 0 } },
        { 0, 184, 55, 55, 1, 0, { 0, 0 } },
        { 56, 184, 55, 55, 1, 0, { 0, 0 } },
        { 112, 184, 55, 55, 1, 0, { 0, 0 } },
        { 168, 184, 55, 55, 1, 0xff, { 0, 0 } },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
    },
    {
        { 0, 128, 55, 55, 1, 0, { 0, 0 } },
        { 56, 128, 55, 55, 1, 0, { 0, 0 } },
        { 112, 128, 55, 55, 1, 0, { 0, 0 } },
        { 168, 128, 55, 55, 1, 0, { 0, 0 } },
        { 0, 184, 55, 55, 1, 0, { 0, 0 } },
        { 56, 184, 55, 55, 1, 0, { 0, 0 } },
        { 112, 184, 55, 55, 1, 0, { 0, 0 } },
        { 168, 184, 55, 55, 1, 0xff, { 0, 0 } },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
        { 0 },
    },
};

/* 0x800E9E68 */
void FlutterFire_Init(Model *self)
{
    FlutterFireData *data;
    int size;
    Model *flames;
    uint32_t seed;
    FlutterFireTexturePage *pages;
    uint8_t(*frames)[sizeof(g_flutterFireFrames)];
    data = FLUTTER_FIRE_DATA(self);
    self->flags &= ~ENTITY_VISIBLE;
    ZeroWordRange(data, &self->axisScale);
    pages = g_flutterFireTexturePages;
    frames = (uint8_t(*)[sizeof(g_flutterFireFrames)])g_flutterFireFrames;
    size = *(uint16_t *)&pages[self->variant].strength;
    data->strength = data->fullStrength = size;
    data->frameTime = ((FlutterFireAnimationFrame *)(*frames + ((data->frame << 3) + (self->variant << 7))))->dur;
    seed = NEXT_RANDOM2();
    data->spreadTimer = (seed & 0x3f) + 144;
    data->soundTimer = (self->index & 0xf) << 1;
    flames = CreateStageModel();
    data->smoke = flames;
    if (flames != 0) {
        flames->flags = 1;
        data->smoke->type = 0x3e;
        if ((self->spawn.settings.spawnSetting3 & 1) != 0) {
            data->smoke->variant = 1;
            data->smoke->spawn.settings.spawnSetting3 = self->spawn.settings.spawnSetting & 1;
        } else {
            data->smoke->variant = 3;
        }
        data->smoke->spawnFlags |= 4;
        data->smoke->position.coordinates = self->position.coordinates;
        ENTITY_START_STATE(self, 1);
        return;
    }
    ENTITY_START_STATE(self, 1);
}

/* The step from the fire toward where its ember lands, kept in fast memory. */
#define towardEmber (*(LongVector *)FAST_MEMORY(0x1F800160))

/* 0x800E9FD8 */
void FlutterFire_Burn(Model *self)
{
    int hitResult;
    short heading;
    Model *spawnedModel;
    Unit *ember;
    EntityPosition arcEnds[2];
    FlutterFireData *data = FLUTTER_FIRE_DATA(self);
    FlutterFireState *counters = &g_stageSharedValues.flutterFire;
    hitResult = FlutterFire_TakeDamage(self);
    if (hitResult == -1) {
        if (self->spawn.settings.spawnSetting3 & 2) {
            counters->extraFireTrigger = 1;
        }
        counters->firesBurning--;
        counters->firesPutOut++;
        ENTITY_START_STATE(self, 2);
    } else if (hitResult == 0) {
        if (data->fullStrength > data->strength) {
            data->strength += 16;
            if (data->fullStrength < data->strength) {
                data->strength = data->fullStrength;
            }
        }
    } else if (data->hit.flags & HIT_WATER) {
        data->douseSmokeTime = 0;
        if (data->douseSmoke == 0) {
            spawnedModel = CreateStageModel();
            data->douseSmoke = spawnedModel;
            if (spawnedModel != 0) {
                spawnedModel->flags = 1;
                data->douseSmoke->type = 0x3e;
                data->douseSmoke->variant = 0;
                data->douseSmoke->spawnFlags |= 4;
                data->douseSmoke->position.coordinates = self->position.coordinates;
            }
        }
    }
    if (data->douseSmoke != 0) {
        data->douseSmokeTime++;
        if (data->douseSmokeTime >= 8) {
            data->douseSmoke->spawn.settings.spawnSetting = 1;
            data->douseSmoke = 0;
        }
    }
    if ((self->spawn.settings.spawnSetting3 & 4) && data->strength >= 3072 && !(counters->dataFlags & 1) &&
        --data->spreadTimer == 0) {
        data->spreadTimer = (NEXT_RANDOM2() & 0x7f) + 144;
        ember = CreateStageUnit();
        if (ember != 0) {
            ember->flags = 1;
            ember->type = 0x12;
            ember->subtype = 5;
            arcEnds[1].x.value = (g_flutterFireEmberTarget.x + 128 - (NEXT_RANDOM2() & 0xff)) << 16;
            arcEnds[1].y.value = g_flutterFireEmberTarget.y << 16;
            arcEnds[1].z.value = (g_flutterFireEmberTarget.z + 64 - ((g_randomSeed >> 8) & 0x7f)) << 16;
            heading = GetHeadingTo(&arcEnds[1], &self->position.coordinates);
            ember->spawn.values.spawnValue = heading;
            towardEmber = BuildScaledAngleVector(heading, 768);
            ember->position.x = (towardEmber.x + self->position.components.x.value) >> 16;
            ember->position.y = self->position.components.y.parts.units - 64 - (NEXT_RANDOM2() & 0xf);
            ember->position.z = (towardEmber.z + self->position.components.z.value) >> 16;
            arcEnds[0].x.value = ember->position.x << 16;
            arcEnds[0].y.value = ember->position.y << 16;
            arcEnds[0].z.value = ember->position.z << 16;
            ember->extra.verticalSpeed = CalcArcSpeedY(&arcEnds[0], &arcEnds[1], 256, 12, -1);
        }
    }
    if (data->soundTimer == 0) {
        data->soundTimer = 33;
        PlaySoundAt(SOUND_FIRE_BURNING, &self->position.coordinates);
    } else {
        data->soundTimer--;
    }
    FlutterFire_DrawSprite(self);
    FlutterFire_AddHitSphere(self);
    AddFlutterFirePlayerProximity(self);
}

/* 0x800EA600 */
int FlutterFire_TakeDamage(Model *self)
{
    int distance;
    /* The fire keeps its own values in the model's drawing members. */
    FlutterFireData *data = FLUTTER_FIRE_DATA(self);
    uint32_t hit = data->hit.flags;
    int damage = (hit & HIT_DAMAGE) * 32;
    if (hit & (HIT_FROM_PLAYER | HIT_WATER)) {
        if (hit & HIT_WATER) {
            distance = GetEntityDistance((struct EntityBody *)&g_player, (struct EntityBody *)self);
            if (distance > 256) {
                distance = 256;
            } else if (distance < 128) {
                distance = 128;
            }
            distance = 256 - distance;
            damage += (((distance * 832) >> 7) + 960) >> 3;
        }
        if (damage != 0) {
            data->strength -= damage;
            if (data->strength <= 512) {
                data->strength = 0;
                return -1;
            }
            return 1;
        }
    }
    return 0;
}

/* 0x800EA7A4 */
void FlutterFire_DrawSprite(Model *self)
{
    int size;
    uint8_t u;
    uint8_t v;
    uint8_t width;
    uint8_t height;
    EffectSprite *packet;
    FlutterFireData *data = FLUTTER_FIRE_DATA(self);
    u = g_flutterFireFrames[self->variant][data->frame].u;
    v = g_flutterFireFrames[self->variant][data->frame].v;
    width = g_flutterFireFrames[self->variant][data->frame].w;
    height = g_flutterFireFrames[self->variant][data->frame].h;
    size = (data->strength >> 4) - (data->strength >> 6);
    packet = (EffectSprite *)g_nextEffectPacket;
    packet->colorCode = 0x2e808080;
    packet->xy = (uint32_t)(uint16_t)(self->position.components.y.parts.units - (short)(data->strength >> 5)) << 16 |
                 (uint16_t)self->position.components.x.parts.units;
    packet->z = (uint16_t)self->position.components.z.parts.units;
    packet->uv0Clut = (uint32_t)g_flutterFireTexturePages[self->variant].clut << 16 | (uint32_t)v << 8 | u;
    packet->uv1Tpage = (uint32_t)g_flutterFireTexturePages[self->variant].tpage << 16 | (uint32_t)v << 8 | (u + width);
    packet->uv2 = ((uint32_t)v + height) << 8 | u;
    packet->uv3 = ((uint32_t)v + height) << 8 | (u + width);
    packet->sizeAngle = size;
    packet->x3y3 = 0;
    g_nextEffectPacket += 10;
    if (--data->frameTime == 0) {
        if (g_flutterFireFrames[self->variant][data->frame].next == 255) {
            data->frame = 0;
        } else {
            data->frame++;
        }
        data->frameTime = g_flutterFireFrames[self->variant][data->frame].dur;
    }
}

/* 0x800EA6E4 */
void FlutterFire_AddHitSphere(Model *self)
{
    uint16_t shift;
    uint16_t radius;
    FlutterFireData *data = FLUTTER_FIRE_DATA(self);
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    data->hit.flags = 0;
    shift = 6;
    if (self->variant == 0) {
        shift = 5;
    }
    if (data->strength < 64 << shift) {
        radius = 64;
    } else {
        radius = data->strength >> shift;
    }
    g_workPoint.parts.x = self->position.components.x.parts.units;
    g_workPoint.parts.y = self->position.components.y.parts.units - radius;
    g_workPoint.parts.z = self->position.components.z.parts.units;
    AddHitSphere(&g_workPoint.parts.x, &data->hit,
                 ((uint32_t)self->index << 24) | (((radius >> 2) | HIT_CLASS_ENEMY) & 0x00ffffffU),
                 self->spawn.settings.spawnSetting2 | (HIT_NO_DANGER_WARNING | HIT_KNOCKDOWN | HIT_BODY));
}

/* 0x800EA938 */
void AddFlutterFirePlayerProximity(Model *self)
{
    uint32_t distance;
    uint32_t heatRadius;
    FlutterFireData *data = FLUTTER_FIRE_DATA(self);
    int32_t *flicker = &g_stageSharedValues.flutterFire.flicker;
    distance = GetEntityDistance((EntityBody *)&g_player, (EntityBody *)self);
    heatRadius = data->strength >> 2;
    if (distance < heatRadius) {
        distance = heatRadius - distance;
        *flicker += distance;
    }
}

extern void (*g_flutterFireStates[])(Model *self);

/* 0x800E9DE4 */
void UpdateFlutterFire(Model *self)
{
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_flutterFireStates[self->state](self);
}

#define ahead (*(ResidualVector *)FAST_MEMORY(0x1F800128))

/* 0x800EA3CC */
void FlutterFire_PutOut(Model *self)
{
    Model *smoke;
    Model *spawnedModel;
    Unit *spawnedUnit;
    FlutterFireData *data;
    uint32_t randomValue;
    int x;
    int z;
    data = FLUTTER_FIRE_DATA(self);
    switch (self->phase) {
        case 0:
            if (data->smoke != 0) {
                data->smoke->spawn.settings.spawnSetting = 1;
            }
            if (data->douseSmoke != 0) {
                data->douseSmoke->spawn.settings.spawnSetting = 1;
            }
            PlaySoundAt(SOUND_FIRE_PUT_OUT, &self->position.coordinates);
            data->frameCount = 0;
            self->phase++;
        case 1:
            data->frameCount++;
            if ((data->frameCount & 1) != 0) {
                spawnedUnit = CreateStageUnit();
                if (spawnedUnit != 0) {
                    spawnedUnit->flags = 1;
                    spawnedUnit->type = 0x12;
                    spawnedUnit->subtype = 1;
                    spawnedUnit->variant = 2;
                    x = (uint16_t)self->position.components.x.parts.units + 32;
                    randomValue = NEXT_RANDOM_SEED2(g_randomSeed);
                    spawnedUnit->position.x = x - ((uint16_t)randomValue & 0x3f);
                    spawnedUnit->position.y =
                        self->position.components.y.parts.units - ((uint16_t)(randomValue >> 6) & 7);
                    z = (uint16_t)self->position.components.z.parts.units + 32;
                    g_randomSeed = randomValue;
                    spawnedUnit->position.z = z - ((uint16_t)(randomValue >> 9) & 0x3f);
                }
                self->subPhase++;
            }
            if (self->subPhase >= 3) {
                spawnedModel = CreateCommonModel();
                data->smoke = spawnedModel;
                if (spawnedModel != 0) {
                    spawnedModel->flags = 1;
                    data->smoke->type = 0x14;
                    data->smoke->spawnFlags |= 4;
                    smoke = data->smoke;
                    smoke->position = self->position;
                }
                self->phase++;
                data->frameCount = 0;
            }
            break;
        case 2:
            data->frameCount++;
            if (data->frameCount < 464) {
                return;
            }
            data->smoke->subPhase++;
            RemoveModel(self);
            break;
    }
}

/* 0x800EB23C */
void FlutterFire_AddFrontHitSphere(Model *self)
{
    HitRecord *hitResult = &FLUTTER_FIRE_DATA(self)->hit;
    hitResult->x = self->previousPosition.x.parts.units;
    hitResult->z = self->previousPosition.z.parts.units;
    hitResult->flags = 0;
    ahead = MakeHeadingVectorXZ(self->rotation.heading, 32);
    g_workPoint.parts.x = self->position.components.x.parts.units + ahead.x;
    g_workPoint.parts.y = self->position.components.y.parts.units;
    g_workPoint.parts.z = self->position.components.z.parts.units + ahead.z;
    AddHitSphere(&g_workPoint.parts.x, hitResult, (uint32_t)self->index << 24 | 0x400010,
                 self->spawn.settings.spawnSetting2 | (HIT_NO_DANGER_WARNING | HIT_KNOCKDOWN | HIT_BODY));
}
