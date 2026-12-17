#include "calinca_train_scenes.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_stats.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "machine_functions.h"
#include "models_misc.h"
#include "player.h"
#include "player_views.h"
#include "render_data.h"
#include "save_summary.h"
#include "scalar_types.h"
#include "stage_data.h"
#include "townsperson.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "calinca_train_functions.h"
#include "struct_copies.h"
#include "random.h"
#include "calinca_train_side_switch.h"
#include "stage_shared_values.h"
#include "boss_functions.h"
#include "entity_helpers.h"
#include "game_macros.h"
#include "scene_entity_functions.h"
#include "teisel_train_scenes.h"
#include "character_functions.h"
#include "effect_functions.h"
#include "entity_dispatch.h"
#include "flag_names.h"

void CalincaTrain_TrainScenes_RunAction(Model *self, void *track, EventScene *scene);

/* 0x800EC150 */
void UpdateCalincaTrain_TrainScenes(Model *self)
{
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_calincaTrainTrainScenesStates[self->state](self, &self->data, &g_eventScene);
    if (self->flags & ENTITY_ACTIVE) {
        QueueCollisionProbe(self, 1, -1, 0);
    }
}

/* 0x800F7968 */
void UpdateCalincaTrain_CalincaTundra(Model *self)
{
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_calincaTrainStates[self->state](self);
}

/* 0x800F81B4 */
void CalincaTrain_CalincaTundra_CruiseUntilBossPhaseChange(Model *self)
{
    if (self->velocity.z > -640) {
        self->velocity.z -= self->acceleration.z;
    } else {
        self->velocity.z = -640;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
    if (IsGameFlagSet(0x582)) {
        self->spawn.values.spawnValue2 = 1024;
        self->step++;
    }
}

/* 0x800EC30C */
void CalincaTrain_TrainScenes_BackAwayOnCue(Model *self, void *data, EventScene *scene)
{
    if (scene->actorTimeData.actor.actorTime == 0) {
        self->velocity.z = 512;
        self->acceleration.z = -4;
    }
    if (self->velocity.z != 0) {
        MoveEntityLocal((struct EntityBody *)self, 0, 0, -self->velocity.z);
        self->velocity.z += self->acceleration.z;
        if (self->velocity.z <= 0) {
            self->velocity.z = 0;
            self->acceleration.z = 0;
        }
    }
}

/* 0x800F7E20 */
void CalincaTrain_CalincaTundra_CatchUp(Model *self)
{
    uint8_t *stageEntity;
    CalincaTrainData *data;
    stageEntity = g_stageEntities.bytes;
    ClearGameFlag(0x582);
    if (((EntityBody *)stageEntity)->position.components.x.parts.units - self->position.components.x.parts.units <=
        self->spawn.values.spawnValue2) {
        if (self->velocity.z < -640) {
            self->velocity.z += self->acceleration.z;
        } else {
            self->velocity.z = -640;
            data = CALINCA_TRAIN_DATA(self);
            RaiseAreaSignal(data->signal, 1);
            if ((signed char)self->spawn.settings.spawnSetting2 == 4) {
                self->step = 3;
            } else {
                self->step = 1;
            }
        }
    } else if (self->velocity.z > -768) {
        self->velocity.z -= self->acceleration.z;
    } else {
        self->velocity.z = -768;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
}

/* 0x800F8230 */
void CalincaTrain_CalincaTundra_CatchUpAndHold(Model *self)
{
    CalincaTrainData *data = CALINCA_TRAIN_DATA(self);
    if (g_stageEntities.body->position.components.x.parts.units - self->position.components.x.parts.units <=
        self->spawn.values.spawnValue2) {
        if (self->velocity.z < -640) {
            self->velocity.z += self->acceleration.z;
        } else {
            self->velocity.z = -640;
            if (!self->phase) {
                ClearGameFlag(0x582);
                self->phase++;
            }
            if (IsGameFlagSet(0x586)) {
                self->phase = 0;
                self->step++;
                data->timer = 60;
                self->spawn.values.spawnValue2 = -1024;
            }
        }
    } else {
        if (self->velocity.z > -768) {
            self->velocity.z -= self->acceleration.z;
        } else {
            self->velocity.z = -768;
        }
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
}

/* 0x800EC208 */
void CalincaTrain_TrainScenes_Init(Model *self, void *data, EventScene *scene)
{
    if (!AttachEntityModelVariant(self, &self->variant)) {
        RemoveModel(self);
        return;
    }
    ZeroWordRange(&self->data, &self->data.words[3]);
    self->collisionShape = 0;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    ENTITY_START_STATE(self, 1);
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    self->flags |= ENTITY_VISIBLE | ENTITY_DRAWN_OFF_SCREEN;
    CalincaTrain_TrainScenes_RunAction(self, data, scene);
}

/* 0x800F79F4 */
void CalincaTrain_CalincaTundra_Init(Model *self)
{
    uint8_t savedIndex;
    EntityStats *stats;
    uint8_t areaSignal;
    int result;
    CalincaTrainData *data = CALINCA_TRAIN_DATA(self);
    result = AttachEntityModelVariant(self, &self->variant);
    if (result == 0) {
        RemoveModel(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE | ENTITY_DRAWN_OFF_SCREEN;
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    IsGameFlagSet(FLAG_STAGE53_SCENE_61_SEEN);
    stats = VariantStatsOf(self->type);
    self->maxLife = (uint16_t)stats->life << 4;
    result = IsGameFlagSet(FLAG_STAGE53_SCENE_61_SEEN);
    if (result != 0) {
        self->life = (uint16_t)g_stageSharedValues.trainLife;
    } else {
        self->life = self->maxLife;
    }
    ShowBottomLifeGauge((struct EntityBody *)self, 0, 2, 0x2222aa);
    self->collisionShape = 0;
    self->extraCollisionShapes = 0;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->velocity.y = 0;
    self->acceleration.y = 64;
    self->acceleration.z = 16;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    data->timer = 3;
    data->flags = 0;
    if (IsGameFlagSet(FLAG_STAGE53_SCENE_61_SEEN) != 0) {
        self->state = 1;
        self->step = 6;
        self->phase = 0;
    } else {
        self->state = 1;
        self->step = 0;
        self->phase = 0;
        self->type = 0x7b;
        savedIndex = self->index;
        self->index = ACTOR_FIRST_INDEX;
        areaSignal = FindAreaSignalForEntity(self, 0);
        data->signal = areaSignal;
        self->type = 0x4e;
        self->index = savedIndex;
    }
    CalincaTrain_CalincaTundra_RunStep(self);
}

/* 0x800EF1F0 */
void CalincaTrain_YosyonkeCity_Init(Model *self)
{
    if (AttachEntityModelVariant(self, &self->variant)) {
        ENTITY_START_STATE(self, 1);
    }
}

/* 0x800F7C90 */
void CalincaTrain_CalincaTundra_WaitToStart(Model *self)
{
    CalincaTrainData *data = CALINCA_TRAIN_DATA(self);
    if (data->timer) {
        data->timer--;
    } else {
        self->step++;
    }
}

/* 0x800FD9B4 */
ModelFunc g_calincaTrainStates[3] = {
    CalincaTrain_CalincaTundra_Init,
    CalincaTrain_CalincaTundra_RunStep,
    RemoveModelState,
};

/* 0x800F7F04 */
void CalincaTrain_CalincaTundra_CruiseUntilTimeUp(Model *self)
{
    uint8_t choice;
    CalincaTrainData *data = CALINCA_TRAIN_DATA(self);
    if (self->step == 5) {
        SetGameFlag(0x582);
    } else {
        ClearGameFlag(0x582);
    }
    if (data->timer != 0) {
        data->timer--;
    } else if (self->step == 5) {
        self->step = 2;
        *(uint16_t *)&self->spawn.values.spawnValue2 = 2048;
        choice = NEXT_RANDOM2();
        if (choice >= 51) {
            if (choice < 102) {
                choice = 1;
            } else if (choice < 153) {
                choice = 2;
            } else {
                choice = choice < 204 ? 3 : 4;
            }
            data->timer = g_calincaTrainPauseTimes[choice];
        }
    } else {
        self->step = 4;
        self->spawn.values.spawnValue2 = 3168;
    }
    if (self->velocity.z > -640) {
        self->velocity.z -= self->acceleration.z;
    } else {
        self->velocity.z = -640;
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
}

/* 0x800F8334 */
void CalincaTrain_CalincaTundra_CatchUpAndSwitchGap(Model *self)
{
    CalincaTrainData *data = CALINCA_TRAIN_DATA(self);
    if (g_stageEntities.body->position.components.x.parts.units - self->position.components.x.parts.units <=
        self->spawn.values.spawnValue2) {
        if (self->velocity.z < -640) {
            self->velocity.z += self->acceleration.z;
        } else {
            self->velocity.z = -640;
            if (data->timer) {
                data->timer--;
            } else if (!IsGameFlagSet(FLAG_GEMEINSCHAFT_DEFEATED)) {
                if (self->spawn.values.spawnValue2 == 1024) {
                    self->spawn.values.spawnValue2 = -1024;
                    ClearGameFlag(0x586);
                } else {
                    self->spawn.values.spawnValue2 = 1024;
                    SetGameFlag(0x586);
                    self->step = 9;
                }
                NEXT_RANDOM2();
                data->timer = g_calincaTrainSwitchDelays[g_randomSeed & 3];
            }
        }
    } else {
        if (self->velocity.z > -768) {
            self->velocity.z -= self->acceleration.z;
        } else {
            self->velocity.z = -768;
        }
    }
    MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
}

extern ModelDataSceneFunc g_calincaTrainTrainScenesSteps[];

/* 0x800EC2BC */
void CalincaTrain_TrainScenes_RunAction(Model *self, void *track, EventScene *scene)
{
    if (scene->actorTimeData.actor.actorPart != 0xff &&
        g_calincaTrainTrainScenesSteps[scene->actorTimeData.actor.actorCue] != 0) {
        g_calincaTrainTrainScenesSteps[scene->actorTimeData.actor.actorCue](self, track, scene);
    }
}

extern ModelFunc g_calincaTrainYosyonkeStates[];

/* 0x800EF1B4 */
void UpdateCalincaTrain_YosyonkeCity(Model *self)
{
    ENTITY_HANDLER(self, g_calincaTrainYosyonkeStates, state)(self);
}
