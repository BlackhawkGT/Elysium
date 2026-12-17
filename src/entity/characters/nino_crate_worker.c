#include "audio_state.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_stats.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "player_struct.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "small_actors.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "nino_crate_worker.h"
#include "player.h"
#include "stage_data.h"
#include "entity_dispatch.h"
#include "reaverbot_functions.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "hit_record.h"
#include "angles.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_model_parts.h"

/* 0x800F0D1C */
void NinoCrateWorker_WaitForSignal(Actor *self)
{
    if (self->phase == 0) {
        self->rotation.heading = self->moveHeading;
        FIObjectPlaced(self); /* frame interpolation */
        self->position.components.x.value = 0x8000000;
        self->position.components.y.value = -0xb800000;
        self->position.components.z.value = 0x5400000;
        self->flags &= ~ENTITY_VISIBLE;
        self->spawn.settings.spawnSetting = 0;
        ENTITY_START_PHASE(self, 1);
    }
    if ((signed char)self->spawn.settings.spawnSetting != 0) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800F1038 */
void NinoCrateWorker_WalkBack(Actor *self)
{
    NinoCrateWorkerData *data = NINO_CRATE_WORKER_DATA(self);
    switch (self->phase) {
        case 0:
            self->animation = 2;
            data->swing = ANGLE_180;
            ENTITY_START_PHASE(self, 1);
        case 1:
            self->rotation.heading += 64;
            data->swing -= 64;
            if (data->swing <= 0) {
                ENTITY_START_PHASE(self, 2);
            }
            break;
        case 2:
            MoveEntityLocal((EntityBody *)self, 0, 0, -160);
            if (self->position.components.x.parts.units > 2048) {
                self->position.components.x.parts.units = 2048;
                self->step = 0;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
}

/* 0x800F0C28 */
void NinoCrateWorker_Init(Actor *self)
{
    EntityStats *stats;
    int attached;
    int life;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->previousAnimation = ANIMATION_NONE;
    self->animation = 0;
    stats = EntityStatsOf(self->type);
    life = stats->life;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    *(uint32_t *)&self->pitchSpeed = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->extraCollisionShapes = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->moveHeading = self->rotation.heading;
    self->collisionShape = g_ninoCrateWorkerCollisionShape;
    self->extraCollisionShapeCount = 2;
    self->maxLife = life;
    self->life = life;
    ZeroWordRange(&self->data, &self->data.words[7]);
    ENTITY_START_STATE(self, 1);
}

/* 0x800F110C */
void NinoCrateWorker_PlayAnimationsThenWalkBack(Actor *self)
{
    switch (self->phase) {
        case 0:
            self->animation = 3;
            ENTITY_START_PHASE(self, 1);
            break;
        case 1:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 4;
                ENTITY_START_PHASE(self, 2);
                return;
            }
            break;
        case 2:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->step = 2;
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
    }
}

/* 0x800F0AD0 */
void UpdateNinoCrateWorker(Actor *self)
{
    NinoCrateWorkerData *hit;
    short center[3];
    self->previousAnimation = self->animation;
    hit = NINO_CRATE_WORKER_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    if (self->life >= 0) {
        self->tint = ENTITY_TINT_NORMAL;
    } else {
        self->tint = 0x190c;
    }
    g_ninoCrateWorkerStates[(uint32_t)self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            StepPrimaryAnimation(self);
            WriteOriginalStackAfterPoseDecode(0x1F800360, self, ORIGINAL_GAME_LOOP_S2); /* original stack */
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation, 0);
        }
        hit->hit.flags = 0;
        hit->hit.x = self->previousPosition.x.parts.units;
        hit->hit.z = self->previousPosition.z.parts.units;
        center[0] = self->position.components.x.parts.units;
        center[1] = self->position.components.y.parts.units - 100;
        center[2] = self->position.components.z.parts.units;
        AddHitSphere(center, &hit->hit,
                     (uint32_t)self->index << 24 |
                         (HIT_NO_LOCK_ON | HIT_RECORD_ATTACKER_DIRECTION | (HIT_CLASS_OBJECT | 0x10)),
                     HIT_BODY);
    }
}

void NinoCrateWorker_RunStep(Actor *self);

/* 0x80105898 */
ActorFunc g_ninoCrateWorkerStates[2] = {
    NinoCrateWorker_Init,
    NinoCrateWorker_RunStep,
};

/* 0x800F0D84 */
void NinoCrateWorker_CarryCrateIn(Actor *self)
{
    Model *carried;
    uint16_t *handle;
    DefensePlatformBSpawnerData *group;
    unsigned i;
    NinoCrateWorkerData *data = NINO_CRATE_WORKER_DATA(self);
    switch (self->phase) {
        case 0:
            self->animation = 5;
            self->flags |= ENTITY_VISIBLE;
            carried = CreateStageModel();
            data->carriedHandle = 0;
            if (carried != 0) {
                carried->flags = ENTITY_ACTIVE | ENTITY_VISIBLE;
                carried->type = 0x25;
                carried->subtype = 0;
                carried->variant = 0x80;
                carried->spawn.spawnSettings = 0;
                carried->rotation.heading = self->rotation.heading;
                data->carriedHandle = carried->index;
                group = &((DefensePlatformBSpawnerData *)
                              g_smallEntities)[self->spawn.settings.spawnSetting2 - SMALL_ENTITY_FIRST_INDEX];
                handle = group->models.crates.modelIds;
                for (i = 4; i-- > 0; handle++) {
                    if (*handle == 0) {
                        *handle = carried->index;
                        break;
                    }
                }
            }
            PlaySoundAt(0x19d, &self->position.coordinates);
            ENTITY_START_PHASE(self, 1);
        case 1:
            MoveEntityLocal((EntityBody *)self, 0, 0, -160);
            if (self->position.components.x.parts.units < 1552) {
                self->position.components.x.parts.units = 1552;
                ENTITY_START_PHASE(self, 2);
            }
            i = data->carriedHandle;
            if (i != 0) {
                carried = &g_models[i - MODEL_FIRST_INDEX];
                if ((carried->flags & ENTITY_ACTIVE) && (signed char)carried->spawn.settings.spawnSetting2 == 0) {
                    ResidualVector ahead;
                    PartPosition *partPosition;
                    ahead = MakeHeadingVectorXZ(self->rotation.heading, 110);
                    partPosition = GetModelPartPosition(self, 3);
                    carried->previousPosition = carried->position.coordinates;
                    SAVE_PREVIOUS_FACING(carried);
                    carried->position.components.x.parts.units = self->position.components.x.parts.units + ahead.x;
                    carried->position.components.y.parts.units = partPosition->y + 64;
                    carried->position.components.z.parts.units = self->position.components.z.parts.units + ahead.z;
                    return;
                }
            }
            break;
        case 2:
            self->animation = 1;
            ENTITY_START_PHASE(self, 3);
            i = data->carriedHandle;
            if (i != 0) {
                carried = &g_models[i - MODEL_FIRST_INDEX];
                if ((carried->flags & ENTITY_ACTIVE) && (signed char)carried->spawn.settings.spawnSetting2 == 0) {
                    carried->spawn.settings.spawnSetting = 2;
                    carried->velocity.y = 0;
                    carried->velocity.z = 0;
                }
            }
        case 3:
            if ((signed char)self->animationStatus & ANIMATION_FINISHED) {
                self->step = 2;
                ENTITY_RESET_PHASE(self);
            }
    }
}

extern ActorFunc g_ninoCrateWorkerSteps[];

/* 0x800F0CE0 */
void NinoCrateWorker_RunStep(Actor *self)
{
    ENTITY_HANDLER(self, g_ninoCrateWorkerSteps, step)(self);
}
