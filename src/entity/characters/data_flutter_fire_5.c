#include "callbacks_entity.h"
#include "data_flutter_fire.h"
#include "data_ending_scene.h"
#include "data_scene_data.h"
#include "effects_small.h"
#include "entity.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flutter_fire.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "scene_entity_functions.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "world_functions.h"
#include "random.h"
#include "race_state.h"
#include "data_flutter_fire_arena.h"
#include "data_flutter_fire_steps.h"
#include "stage_shared_values.h"
#include "event_scene.h"
#include "flag_names.h"
#include "player.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "model_part_transform_views.h"

/* 0x800E909C */
void UpdateData_Ending(Actor *self)
{
    DataSceneData *data = DATA_DATA(self);
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_dataEndingStates[self->state](self, &g_eventScene);
    if (self->animation == self->previousAnimation) {
        AdvancePrimaryAnimationFrame(self);
    } else {
        SetPrimaryAnimationFrame(self, self->animation, data->animationFrame);
    }
    UpdateAnimationRootTransform(self);
    if ((self->flags & ENTITY_VISIBLE) != 0) {
        AddShadow((EntityBody *)self, 48, 192, 0);
    }
    AdvanceFaceAnimation(self, &data->face);
}

/* 0x800E7DB8 */
void Data_FlutterFire_RunStep(Actor *self)
{
    uint16_t status;
    short fullLife;
    Unit *heldUnit;
    int hurt;
    int damageResult;
    Unit *unit;
    short healedLife;
    ResidualVector partPoint;
    status = (uint16_t)g_dataFlutterFireData->flagData.flagsWord;
    hurt = 0;
    if ((status & 1) == 0) {
        if ((status & 2) != 0) {
            damageResult = Data_FlutterFire_TakeDamage(self);
            if (damageResult == -1) {
                g_dataFlutterFireData->flagData.flagsWord &= ~2;
                g_dataFlutterFireData->stageUnit->state = 2;
                g_dataFlutterFireData->stageUnit = 0;
                g_dataFireStatus->firesBurning--;
            } else if (damageResult == 1) {
                hurt = 1;
            } else {
                if ((short)self->maxLife > self->life) {
                    self->life += 16;
                    if ((short)self->maxLife < self->life) {
                        self->life = self->maxLife;
                    }
                }
            }
        } else {
            if ((g_dataFlutterFireData->hit.flags & HIT_ATTACK) != 0) {
                g_dataFlutterFireData->flagData.flagsWord = status | 2;
                self->step = 1;
                ENTITY_RESET_PHASE(self);
            }
        }
        if (g_dataFireStatus->firesBurning == 0 && self->step == 8) {
            g_dataFlutterFireData->flagData.flagsWord |= 1;
            self->step = 8;
            ENTITY_RESET_PHASE(self);
        }
    }
    g_dataFlutterFireSteps[self->step](self);
    if ((g_dataFlutterFireData->flagData.flagsWord & 1) == 0) {
        Data_FlutterFire_SetHitSphere(self);
    }
    if (self->animation == self->previousAnimation) {
        StepPrimaryAnimation(self);
    } else {
        SetEyesFrame(self, g_dataFlutterFireEyeFrames[self->animation]);
        SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
    }
    GetPointAlongModelPart(self, 6, -32, &partPoint);
    if (hurt) {
        unit = CreateStageUnit();
        if (unit != 0) {
            unit->flags = 1;
            unit->type = 0x12;
            unit->subtype = 1;
            /* The last halfword is copied even though the point helper leaves it untouched. */
            *(ResidualVector *)&unit->position = partPoint;
        }
    }
    if ((g_dataFlutterFireData->flagData.flagsWord & 2) != 0 && (heldUnit = g_dataFlutterFireData->stageUnit) != 0) {
        *(ResidualVector *)&heldUnit->position = partPoint;
        g_dataFlutterFireData->stageUnit->spawn.values.spawnValue = self->life >> 6;
    }
    if ((self->flags & ENTITY_VISIBLE) != 0) {
        AddShadow((EntityBody *)self, 24, 256, 0);
    }
}

/* 0x800E80BC */
void Data_FlutterFire_WanderAndChatter(Actor *self)
{
    uint32_t collision;
    int chirpSounds[4] = { 0x157, 0x15a, 0x15c, 0x15d };
    FlutterFireState *fire = &g_stageSharedValues.flutterFire;
    switch (self->phase) {
        case 0: {
            uint32_t seed;
            self->velocity.z = -192;
            self->animation = 1;
            seed = NEXT_RANDOM2();
            g_dataFlutterFireData->idleSoundTimer = (seed & 0x1f) + 120;
            self->phase++;
        }
        case 1: {
            uint32_t seed;
            MoveEntityLocal((EntityBody *)self, 0, 0, self->velocity.z);
            collision = Data_FlutterFire_ClampToArena(self);
            ReflectAnglesOnCollision(&self->rotation, collision);
            seed = NEXT_RANDOM2();
            self->rotation.heading += 128 - (seed & 0xff);
            if ((fire->dataFlags & 1) == 0) {
                if (g_dataFlutterFireData->idleSoundTimer == 0) {
                    g_dataFlutterFireData->idleSoundTimer = ((seed >> 8) & 0x1f) + 120;
                    PlaySoundAt(chirpSounds[seed >> 13 & 3], &self->position.coordinates);
                    return;
                }
                g_dataFlutterFireData->idleSoundTimer--;
            }
        }
    }
}

/* 0x800E7120 */
uint32_t g_dataFlutterFireEyeFrames[6] = {
    0, 0, 1, 1, 2, 2,
};

extern ActorSceneFunc g_dataEndingSteps[];

/* 0x800E92C0 */
void Data_Ending_RunStep(Actor *self, void *scene)
{
    g_dataEndingSteps[self->step](self, &g_eventScene);
}
