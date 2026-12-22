#include "callbacks_entity.h"
#include "entity.h"
#include "entity_allocators.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "flutter_fire.h"
#include "flutter_fire_model.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "map_piece.h"
#include "player.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "sound_names.h"
#include "stage_shared_values.h"
#include "struct_copies.h"
#include "world_functions.h"

/* 0x800EAA18 */
void FlutterExplosionFire_Init(Model *self)
{
    Unit *spawned;
    short kind;
    short count;
    uint32_t randomValue;
    int y;
    uint32_t mapRow;
    uint32_t mapColumn;
    uint32_t mapWidth;
    short heading;
    FlutterFireData *data;
    self->flags &= ~ENTITY_VISIBLE;
    data = FLUTTER_FIRE_DATA(self);
    ZeroWordRange(data, &self->axisScale);
    data->fullStrength = 4096;
    data->strength = 4096;
    spawned = CreateStageUnit();
    if (spawned != 0) {
        spawned->flags = 1;
        spawned->type = 0x12;
        spawned->subtype = 3;
    }
    count = 0;
    kind = count;
    do {
        if (kind == 3) {
            kind = 0;
        }
        spawned = CreateStageUnit();
        if (spawned != 0) {
            spawned->flags = 1;
            spawned->type = 0x12;
            spawned->subtype = 4;
            spawned->spawnFlags |= SPAWN_LATE_UPDATE;
            spawned->variant = kind;
            spawned->position.x = self->position.components.x.parts.units;
            y = (uint16_t)self->position.components.y.parts.units + 64;
            randomValue = NEXT_RANDOM_SEED2(g_randomSeed);
            spawned->position.y = y - ((uint16_t)randomValue & 0x7f);
            spawned->position.z = self->position.components.z.parts.units;
            heading = self->rotation.heading;
            g_randomSeed = randomValue;
            spawned->spawn.settings.spawnSetting = (heading >> 4) + 64 - ((uint8_t)(randomValue >> 7) & 0x7f);
            spawned->spawn.settings.spawnSetting3 = ((uint8_t)(g_randomSeed >> 14) & 0xf) + 24;
        }
        kind++;
        count++;
    } while (count < 16);
    mapRow = (int16_t)((self->position.components.z.parts.units >> 9) + 64) - (uint32_t)g_mapCellMinZ;
    mapWidth = g_mapCellCountX;
    mapColumn = (int16_t)((self->position.components.x.parts.units >> 9) + 64) - (uint32_t)g_mapCellMinX;
    SetMapPieceState(g_mapCells[mapWidth * mapRow + mapColumn].attribute, 1);
    StartCameraShake(CAMERA_SHAKE_FORCE, 24576, 2048);
    PlaySoundAt(SOUND_LARGE_EXPLOSION, &self->position.coordinates);
    ENTITY_START_STATE(self, 1);
}

/* 0x800EB014 */
void FlutterExplosionFire_PutOutAndSmoke(Model *self)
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

extern void (*g_flutterExplosionFireStates[])(Model *self);

/* 0x800EA994 */
void UpdateFlutterExplosionFire(Model *self)
{
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_flutterExplosionFireStates[self->state](self);
}
