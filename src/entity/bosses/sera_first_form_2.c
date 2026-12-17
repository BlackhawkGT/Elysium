#include "boss_functions.h"
#include "callbacks_entity.h"
#include "drache_ships.h"
#include "entity.h"
#include "entity_stats.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "model_state_views.h"
#include "player_hit_views.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "sera.h"
#include "stage_data.h"
#include "state_tables.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "zimmerman_glyde_gun.h"
#include "sera_first_form_states.h"
#include "player.h"
#include "hit_record.h"
#include "audio_functions.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_model_parts.h"
#include "model_part_transform_views.h"

/* 0x800EAF78 */
void SeraFirstForm_SpawnScatteredEffects(Actor *self)
{
    Unit *spawned;
    int i;
    uint32_t randomX, randomY, randomZ;
    for (i = 0; i < 4; i++) {
        spawned = CreateStageUnit();
        if (spawned != 0) {
            spawned->flags = 1;
            spawned->type = 0x1d;
            spawned->variant = 0;
            spawned->spawnFlags |= 6;
            randomX = NEXT_RANDOM2();
            spawned->position.x =
                ((short)*(rcossin_tbl + (randomX & 0xfff) * 2 + 1) >> 5) + self->position.components.x.parts.units;
            randomY = NEXT_RANDOM2();
            spawned->position.y = self->position.components.y.parts.units - ((uint16_t)randomY & 0x7f);
            randomZ = NEXT_RANDOM2();
            spawned->position.z =
                ((short)rcossin_tbl[(randomZ & 0xfff) * 2] >> 5) + self->position.components.z.parts.units;
        }
    }
}

/* 0x800EBFB8 */
void SeraFirstForm_SpawnRandomUnit(Actor *self, uintptr_t scene)
{
    uint32_t r;
    short spot;
    Unit *spawned;
    NEXT_RANDOM2();
    if ((g_randomSeed & 3) == 0) {
        if (((EventScene *)scene)->cueTime < 550) {
            NEXT_RANDOM2();
            spot = (g_randomSeed >> 4 & 7) * 3;
            NEXT_RANDOM2();
            r = (g_randomSeed >> 8 & 0x1f) | 0x20;
        } else {
            NEXT_RANDOM2();
            spot = (g_randomSeed >> 4 & 7) * 3 + 24;
            NEXT_RANDOM2();
            r = (g_randomSeed >> 8 & 0x1f) + 0x10;
        }
        spawned = CreateStageUnit();
        if (spawned != 0) {
            PlaySoundPanned(0x2c8, 0, 123);
            spawned->flags = 1;
            spawned->type = 0x22;
            spawned->spawnFlags |= SPAWN_LATE_UPDATE;
            spawned->spawn.settings.spawnSetting = (uint8_t)spot;
            spawned->spawn.settings.spawnSetting2 = 0;
            spawned->spawn.settings.spawnSetting3 = (uint8_t)r;
            spawned->spawn.settings.spawnSetting4 = 0;
            spawned->position.x = g_seraRandomUnitSpots[spot];
            spawned->position.y = g_seraRandomUnitSpots[spot + 1];
            spawned->position.z = g_seraRandomUnitSpots[spot + 2];
            spawned->extra.ownerIndex = self->index;
        }
    }
}

/* 0x800EAAF4 */
uint32_t SeraFirstForm_FadeInParts(Actor *self, SeraFirstFormData *data)
{
    int partDelay;
    PartPosition *part;
    signed char *nextDelay;
    uint32_t partIndex;
    uint32_t brightness;
    int fadeTimer;
    fadeTimer = (int)data->timer;
    nextDelay = (signed char *)(&g_seraFirstFormPartFadeDelays);
    self->tint = 0;
    partIndex = 10;
    do {
        partDelay = *nextDelay;
        nextDelay++;
        part = GetModelPartPosition(self, 10 - partIndex);
        if (fadeTimer <= partDelay) {
            brightness = partDelay - fadeTimer;
            if (16 < (int)brightness) {
                brightness = 16;
            }
            part->blend = (brightness | (brightness << 5)) | (brightness << 10);
        } else {
            part->blend = 0;
        }
    } while (partIndex-- > 0);
    fadeTimer--;
    if (fadeTimer < 0) {
        SetPrimaryMotionModeBits(self, 0, 1);
        return 1;
    }
    data->timer = (short)fadeTimer;
    return 0;
}

/* 0x800E9608 */
void SeraFirstForm_Fight(Actor *self, SeraFirstFormData *data)
{
    EntityStats *stats;
    uint32_t hitKind;
    PartPosition *spherePosition;
    PaddedShortVector partPoint;
    data->hitSpheresData.hitSpheres = 0;
    g_seraFirstFormFightSteps[self->step](self, data);
    if ((self->flags & ENTITY_VISIBLE) != 0) {
        data->hit.x = self->previousPosition.x.parts.units;
        data->hit.z = self->previousPosition.z.parts.units;
        data->hit.flags = 0;
        if ((data->hitSpheresData.hitSpheres & SERA_HIT_SPHERES_ON) != 0) {
            hitKind = HIT_TOUCH;
            if (self->life >= 0) {
                hitKind = HIT_BODY;
            }
            stats = g_entityStats[self->type];
            spherePosition = GetModelPartPosition(self, 0);
            AddHitSphere(&spherePosition->x, &data->hit,
                         (uint32_t)self->index << 24 | HIT_CLASS_ENEMY | stats->hitStrength << 9 | 0x18,
                         hitKind | stats->contactDamage);
            partPoint.x = 0;
            partPoint.y = 104;
            partPoint.z = 0;
            TransformPointByModelPart(self, 8, &partPoint, spherePosition);
            AddHitSphere(&spherePosition->x, &data->hit,
                         (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY) | stats->hitStrength << 9 |
                             0x18,
                         hitKind | stats->contactDamage);
            partPoint.x = 104;
            partPoint.y = 192;
            partPoint.z = 0;
            TransformPointByModelPart(self, 9, &partPoint, spherePosition);
            AddHitSphere(&spherePosition->x, &data->hit,
                         (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY) | stats->hitStrength << 9 |
                             0xc,
                         hitKind | stats->contactDamage);
            partPoint.x = -104;
            partPoint.y = 192;
            partPoint.z = 0;
            TransformPointByModelPart(self, 10, &partPoint, spherePosition);
            AddHitSphere(&spherePosition->x, &data->hit,
                         (uint32_t)self->index << 24 | (HIT_NO_LOCK_ON | HIT_CLASS_ENEMY) | stats->hitStrength << 9 |
                             0xc,
                         hitKind | stats->contactDamage);
        }
    }
}
