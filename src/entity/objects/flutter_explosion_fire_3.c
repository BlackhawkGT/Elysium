#include "stage_shared_values.h"
#include "flutter_fire.h"
#include "flutter_fire_model.h"
#include "entity.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "random.h"
#include "entity_allocators.h"

/* 0x800EAC2C */
void FlutterExplosionFire_TakeHitsAndSmoke(Model *self)
{
    int hitResult;
    Model *spawnedModel;
    Unit *spawnedUnit;
    int sway;
    FlutterFireData *data = FLUTTER_FIRE_DATA(self);
    FlutterFireState *counters = &g_stageSharedValues.flutterFire;
    hitResult = FlutterFire_TakeDamage(self);
    if (hitResult == -1) {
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
    data->swayTimer++;
    data->frameCount++;
    if (data->frameCount == 4) {
        data->frameCount = 0;
        spawnedUnit = CreateStageUnit();
        if (spawnedUnit != 0) {
            spawnedUnit->flags = 1;
            spawnedUnit->type = 0x12;
            spawnedUnit->subtype = 2;
            spawnedUnit->position.x = self->position.components.x.parts.units + 15 - (NEXT_RANDOM2() & 0x1f);
            spawnedUnit->position.y = self->position.components.y.parts.units + 15 - ((g_randomSeed >> 5) & 0x1f);
            spawnedUnit->position.z = self->position.components.z.parts.units + 15 - ((g_randomSeed >> 10) & 0x1f);
            if (data->swayTimer & 0x20) {
                sway = 16 - (data->swayTimer & 0x1f);
            } else {
                sway = (data->swayTimer & 0x1f) - 16;
            }
            spawnedUnit->spawn.settings.spawnSetting = (self->rotation.heading >> 4) + sway;
            spawnedUnit->spawn.settings.spawnSetting2 = self->spawn.settings.spawnSetting2;
            spawnedUnit->spawn.settings.spawnSetting3 = data->strength >> 7;
        }
    }
    if ((signed char)self->spawn.settings.spawnSetting3 <= 8) {
        self->spawn.settings.spawnSetting3++;
        spawnedUnit = CreateStageUnit();
        if (spawnedUnit != 0) {
            spawnedUnit->flags = 1;
            spawnedUnit->type = 0x12;
            spawnedUnit->subtype = 4;
            spawnedUnit->spawnFlags |= SPAWN_LATE_UPDATE;
            spawnedUnit->variant = NEXT_RANDOM2() % 3;
            spawnedUnit->position.x = self->position.components.x.parts.units;
            spawnedUnit->position.y = self->position.components.y.parts.units + 64 - (NEXT_RANDOM2() & 0x7f);
            spawnedUnit->position.z = self->position.components.z.parts.units;
            spawnedUnit->spawn.settings.spawnSetting =
                (self->rotation.heading >> 4) + (64 - ((g_randomSeed >> 7) & 0x7f));
            spawnedUnit->spawn.settings.spawnSetting3 = ((g_randomSeed >> 14) & 0xf) + 24;
        }
    }
    if (data->soundTimer == 0) {
        data->soundTimer = 28;
        PlaySoundAt(0x158, &self->position.coordinates);
    } else {
        data->soundTimer--;
    }
    FlutterFire_AddFrontHitSphere(self);
    AddFlutterFirePlayerProximity(self);
}
