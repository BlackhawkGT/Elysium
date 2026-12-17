#include "zimmerman_variant1_states.h"
#include "entity_views.h"
#include "drache_ships.h"
#include "drill_bon.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_stats.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_records.h"
#include "machine_functions.h"
#include "menu_data.h"
#include "model_state_views.h"
#include "models_misc.h"
#include "player.h"
#include "player_hit_views.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "stage_data.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "zimmerman_glyde_gun.h"
#include "sound_names.h"
#include "entity_allocators.h"
#include "life_and_energy.h"

/* 0x800F2664 */
void Zimmerman_Die(Actor *self)
{
    ZimmermanData *data;
    Actor *spawnedActor;
    Model *spawnedModel;
    EntityPosition *position;
    uint32_t oldStatus;
    data = ZIMMERMAN_DATA(self);
    if (self->step == 0) {
        oldStatus = data->status;
        if ((oldStatus & 2) != 0) {
            ReleaseHeldModel(self, data);
        }
        if ((oldStatus & 1) != 0) {
            Zimmerman_ReleaseChildActors(self, data);
        }
        data->status = 4;
        self->previousAnimation = ANIMATION_NONE;
        self->animation = 7;
        data->moveHeading = self->rotation.heading;
        self->step = 1;
        self->collisionShape = &g_zimmermanDownedCollisionShape;
        CountEnemyDefeat();
    } else if ((signed char)self->animationPose > 21 || (data->contact & 2) != 0) {
        spawnedModel = CreateCommonModel();
        if (spawnedModel != 0) {
            spawnedModel->flags = 1;
            spawnedModel->type = 7;
            spawnedModel->spawnFlags |= 2;
            spawnedModel->variant = 0;
            spawnedModel->position.coordinates = self->position.coordinates;
            spawnedModel->spawn.values.spawnValue = 192;
            spawnedModel->spawn.values.spawnValue2 = 4;
        }
        spawnedActor = CreateActor();
        if (spawnedActor != 0) {
            spawnedActor->flags = 1;
            spawnedActor->spawnFlags |= 2;
            spawnedActor->type = 0x2d;
            spawnedActor->subtype = 0;
            spawnedActor->variant = 0x80;
            spawnedActor->spawn.settings.spawnSetting = 0;
            spawnedActor->position.coordinates = self->position.coordinates;
            spawnedActor->rotation.heading = self->rotation.heading;
        }
        RemoveActor(self);
        return;
    }
    self->velocity.y += 16;
    self->rotation.heading += 24;
    self->rotation.roll += 24;
    position = &self->position.coordinates;
    MovePositionAtHeading(position, data->moveHeading, 0, self->velocity.y, self->velocity.z);
    if ((data->turnTimer & 3) == 0) {
        spawnedModel = CreateStageModel();
        if (spawnedModel != 0) {
            spawnedModel->flags = 1;
            spawnedModel->type = 3;
            spawnedModel->spawnFlags |= 2;
            spawnedModel->variant = 0;
            spawnedModel->position.coordinates = *position;
            spawnedModel->spawn.settings.spawnSetting = 0;
            spawnedModel->spawn.settings.spawnSetting2 = 0;
            spawnedModel->spawn.values.spawnValue2 = 4;
        }
    }
    data->turnTimer++;
    Zimmerman_MoveWithCollision(self);
}

/* 0x800F32FC */
void Zimmerman_Variant1_Init(Actor *self)
{
    EntityStats *stats;

    int life;
    int attached;
    ZimmermanData *data = ZIMMERMAN_DATA(self);
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    stats = EntityStatsOf(self->type);
    life = stats->life;
    self->maxLife = life;
    self->life = life;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    *(uint32_t *)&self->pitchSpeed = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->collisionShape = &g_zimmermanVariant1CollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    ZeroWordRange(data, &self->data.words[7]);
    data->homeX = self->position.components.x.parts.units;
    data->homeZ = self->position.components.z.parts.units;
    data->areaSignal = FindAreaSignalForEntity(self, 0);
    ENTITY_START_STATE(self, 1);
}

/* 0x800F191C */
void Zimmerman_LiftAndThrowCrate(Actor *self)
{
    EntityPosition target;
    ZimmermanData *data;
    Model *crate;
    int result;
    data = ZIMMERMAN_DATA(self);
    crate = &g_models[data->crate];
    target.x.value = crate->position.components.x.value;
    target.y.value = crate->position.components.y.value;
    target.z.value = crate->position.components.z.value;
    RaiseAreaSignal(data->areaSignal, 1);
    switch (self->phase) {
        case 0:
            data->status = 0;
            self->turnSpeed = 48;
            self->velocity.y = 0;
            self->acceleration.z = -16;
            data->moveHeading = ComputeFixedPointProjectionTerm(-256, 16) >> 16;
            ENTITY_START_PHASE(self, 1);
        case 1:
            result = Zimmerman_WalkToPoint(self, &target, -256);
            if (self->variant != 2) {
                if (result == 2) {
                    ENTITY_START_PHASE(self, result);
                }
            } else if (result != 0) {
                self->subPhase = 1;
            }
            Zimmerman_TurnAwayIfAgainstWall(self);
            if (Zimmerman_IsCrateUnavailable(crate) != 0) {
                Zimmerman_PickClosestWaypoint(self, data);
                return;
            }
            break;
        case 2:
            target.y.value -= 0x1e00000;
            if (Zimmerman_FlyTowardPoint(self, &target, -256) == 2) {
                if (target.y.parts.units == self->position.components.y.parts.units) {
                    ENTITY_START_PHASE(self, 4);
                } else {
                    ENTITY_START_PHASE(self, 3);
                }
            }
            if ((data->contact & 2) || Zimmerman_IsCrateUnavailable(crate) != 0) {
                Zimmerman_PickClosestWaypoint(self, data);
                return;
            }
            break;
        case 3:
            target.y.value -= 0x1e00000;
            if (Zimmerman_MoveTowardPoint(self, &target, 128) != 0) {
                ENTITY_START_PHASE(self, 4);
            }
        case 4:
            result = ShortestAngleDelta12(self->rotation.heading & 0x3ff, crate->rotation.heading & 0x3ff);
            if ((unsigned)(result + 48) >= 96) {
                self->rotation.heading += result > 0 ? 48 : -48;
            } else {
                self->rotation.heading += result;
                ACTOR_PHASE_PAIR(self)++;
            }
            if (Zimmerman_IsCrateUnavailable(crate) != 0) {
                Zimmerman_PickClosestWaypoint(self, data);
                return;
            }
            break;
        case 5:
            self->animation = 2;
            ENTITY_START_PHASE(self, 6);
            PlaySoundAt(SOUND_ZIMMERMAN_GRAB_ATTEMPT, &self->position.coordinates);
            return;
        case 6:
            if ((signed char)self->animationStatus & ANIMATION_FINISHED) {
                if (Zimmerman_IsCrateUnavailable(crate) == 0) {
                    result = crate->position.components.y.parts.units - self->position.components.y.parts.units;
                    if (result > 310 && result < 512) {
                        crate->spawn.settings.spawnSetting = 1;
                        crate->rotation.heading = self->rotation.heading;
                        data->status |= ZIMMERMAN_CARRYING_CRATE;
                        self->velocity.y = 0;
                        self->animation = 3;
                        ENTITY_START_PHASE(self, 7);
                        PlaySoundAt(SOUND_ZIMMERMAN_GRAB, &self->position.coordinates);
                        return;
                    }
                }
                self->step = 3;
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
        case 7:
            if ((signed char)self->animationPose >= 5) {
                self->velocity.y -= 32;
                if (self->velocity.y < -512) {
                    self->velocity.y = -512;
                }
                self->position.components.y.value += self->velocity.y << 12;
            }
            if (self->animationFrame == 17) {
                PlaySoundAt(0x115, &self->position.coordinates);
            }
            if ((signed char)self->animationStatus & ANIMATION_FINISHED) {
                if ((crate->flags & 1) && crate->type == 0x25 &&
                    (signed char)crate->spawn.settings.spawnSetting2 == 0) {
                    crate->spawn.settings.spawnSetting = 2;
                    crate->velocity.y = -1152;
                    crate->velocity.z = 512;
                    crate->rotation.heading = self->rotation.heading;
                }
                self->animation = 4;
                data->status &= ~ZIMMERMAN_CARRYING_CRATE;
                ENTITY_START_PHASE(self, 8);
                return;
            }
            break;
        case 8:
            if ((signed char)self->animationStatus & ANIMATION_FINISHED) {
                Zimmerman_PickClosestWaypoint(self, data);
                self->animation = 0;
            }
            break;
    }
}

/* 0x80105984 */
CollisionShape g_zimmermanVariant1CollisionShape = { -80, 80, -64, 160, -80, 80 };
