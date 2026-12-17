#include "angles.h"
#include "common_unit_work.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_stats.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "geetz_wingtip_trail_work.h"
#include "gun_turret_points.h"
#include "machine_functions.h"
#include "models_misc.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "struct_copies.h"
#include "world_functions.h"
#include "world_units.h"
#include "entity_allocators.h"
#include "model_part_transform_views.h"

/* 0x800EDCCC */
void GunTurret_Init(Actor *self)
{
    EntityStats *stats;
    int life;
    int attached;
    Model *model;
    GunTurretData *data = GUN_TURRET_DATA(self);
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    stats = EntityStatsOf(self->type);
    life = (uint16_t)stats->life;
    self->maxLife = life;
    self->life = life;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->collisionShape = &g_gunTurretCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    ZeroWordRange(&self->data, &self->data.words[7]);
    switch (self->variant) {
        case 0:
            model = CreateStageModel();
            if (model != 0) {
                model->flags = 3;
                model->type = 1;
                model->subtype = 0;
                model->spawnFlags |= 2;
                model->variant = 0;
                model->position.components.x.value = self->position.components.x.value;
                model->position.components.y.value = self->position.components.y.value + 0x180000;
                model->position.components.z.value = self->position.components.z.value;
                model->rotation.heading = 0;
                data->model = model;
            }
            break;
        case 1:
            data->pitch = 342;
            break;
        case 2:
            self->animation = 2;
            self->rotation.roll = ANGLE_180;
            model = CreateStageModel();
            if (model != 0) {
                model->flags = 3;
                model->type = 1;
                model->subtype = 0;
                model->spawnFlags |= 2;
                model->variant = 3;
                model->position.components.x.value = self->position.components.x.value;
                model->position.components.y.value = self->position.components.y.value;
                model->position.components.z.value = self->position.components.z.value;
                model->rotation.heading = 0;
                data->model = model;
            }
            break;
    }
    ENTITY_START_STATE(self, 1);
}

/* 0x800EE268 */
void GunTurret_SlideTurnAndFire(Actor *self)
{
    short newTurnSpeed;
    SmallEntity *trail;
    uint32_t i;
    EventScene *scene = &g_eventScene;
    PaddedShortVector *partSpot;
    GunTurretData *data = GUN_TURRET_DATA(self);
    switch (self->step) {
        case 0:
            if (scene->cueTime != 115) {
                return;
            }
            self->step = 1;
        case 1:
            i = 0;
            self->velocity.z -= 8;
            if (self->velocity.z < -192) {
                self->velocity.z = -192;
            }
            MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
            if (self->position.components.x.parts.units < -768) {
                self->position.components.x.parts.units = -768;
                i = 1;
            }
            if (i == 1) {
                data->timer = 15;
                StartCameraShake(CAMERA_SHAKE_FORCE, 512, 32);
                self->rotation.heading &= ANGLE_MASK;
                self->turnSpeed = 1;
                self->step = 2;
                return;
            }
            break;
        case 2:
            data->timer--;
            if (data->timer == 0) {
                self->step = 3;
                return;
            }
            break;
        case 3:
            self->rotation.heading -= self->turnSpeed;
            newTurnSpeed = self->turnSpeed + 3;
            self->turnSpeed = newTurnSpeed;
            if (newTurnSpeed > 36) {
                self->turnSpeed = 36;
            }
            if (self->rotation.heading < 640 && (data->pitch -= 24) <= 0) {
                data->pitch = 0;
            }
            if (self->rotation.heading < 256) {
                self->rotation.heading = 256;
                data->timer = 8;
                self->step = 4;
                return;
            }
            break;
        case 4:
            self->rotation.heading = ((data->timer & 1) ? data->timer : 0) + 256;
            data->timer--;
            if (data->timer == 0) {
                data->timer = 15;
                self->rotation.heading = 256;
                self->step = 5;
                return;
            }
            break;
        case 5:
            data->timer--;
            if (data->timer == 0) {
                self->animation = 1;
                partSpot = g_gunTurretPoints.effectSpots;
                i = 1;
                do {
                    SpawnGunTurretPartEffect(self, 0x17, partSpot++);
                } while (i-- > 0);
                trail = CreateSmallEntity();
                if (trail != 0) {
                    trail->flags = 1;
                    trail->type = 0x1c;
                    TransformPointByModelPart(self, 1, &g_gunTurretPoints.trailStart, &trail->position);
                    TransformPointByModelPart(self, 1, &g_gunTurretPoints.trailEnd, &trail->data);
                    trail->spawn.values.spawnValue = 12;
                    trail->spawn.values.spawnValue2 = 0xffff;
                }
                self->step = 6;
                return;
            }
            break;
        case 6:
            if (self->animationFrame == 2) {
                StartCameraShake(CAMERA_SHAKE_FORCE, 1024, 64);
                self->step = 7;
            }
    }
}

/* 0x800EE1CC */
void GunTurret_SpawnEffectAtOffset(Actor *self, short *spot, int effectVariant)
{
    Unit *effect;
    effect = CreateCommonUnit();
    if (effect != 0) {
        effect->flags = 3;
        effect->type = 3;
        effect->variant = effectVariant;
        effect->position.x = self->position.components.x.parts.units + *spot;
        effect->position.y = self->position.components.y.parts.units + spot[1];
        effect->position.z = self->position.components.z.parts.units + spot[2];
        effect->spawn.values.spawnValue = spot[3];
    }
}

/* 0x800EE558 */
void GunTurret_LowerIntoPlace(Actor *self)
{
    int shake;
    Model *model;
    GunTurretData *data = GUN_TURRET_DATA(self);
    switch (self->step) {
        case 0:
            self->position.components.y.value += 0x60000;
            if (self->position.components.y.value >= -0xc000000) {
                self->position.components.y.value = -0xc000000;
                data->timer = 15;
                self->step = 1;
            }
            break;
        case 1: {
            short timeLeft = data->timer;
            shake = (timeLeft & 1) ? (timeLeft >> 2) - 3072 : -3072;
        }
            self->position.components.y.parts.units = shake;
            data->timer--;
            if (data->timer == 0) {
                self->rotation.heading &= ANGLE_MASK;
                self->position.components.y.parts.units = -3072;
                self->turnSpeed = 1;
                self->step = 2;
            }
            break;
    }
    model = data->model;
    if (model != 0) {
        model->position.components.x.value = self->position.components.x.value;
        model->position.components.y.value = self->position.components.y.value - 0x80000;
        model->position.components.z.value = self->position.components.z.value;
    }
}

#include "game_macros.h"
#include "player.h"
#include "gun_turret_states.h"
#include "bola_calls.h"
#include "bola_shared_fade.h"
#include "boss_functions.h"
#include "drill_bon.h"
#include "entity_helpers.h"
#include "entity_variant_dispatch.h"
#include "state_tables.h"
#include "weapon_functions.h"

/* 0x800EDBA0 */
void UpdateGunTurret(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    GunTurretData *data = GUN_TURRET_DATA(self);
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_gunTurretStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) == 0) {
        return;
    }
    if (self->animation == self->previousAnimation) {
        AdvancePrimaryAnimationFrame(self);
    } else {
        SetPrimaryAnimationFrame(self, self->animation, 0);
    }
    g_poseParts[1].pitch += data->pitch;
    SetOriginalStackRootTransformCaller(0x1F8003B8, ORIGINAL_EVENT_SCENE_ADDRESS, 0); /* original stack */
    UpdateAnimationRootTransform(self);
    if (self->variant == 3) {
        QueueCollisionProbe(self, 1, -1, 0);
    }
}

/* 0x800ECF20 */
void SpawnGunTurretPartEffect(Actor *self, int effectVariant, PaddedShortVector *partSpot)
{
    PaddedShortVector spot;
    Unit *effect;
    spot = *partSpot;
    TransformPointByModelPart(self, 1, &spot, &spot);
    effect = CreateCommonUnit();
    if (effect != 0) {
        effect->flags = 3;
        effect->type = 3;
        effect->variant = effectVariant;
        effect->position.x = spot.x;
        effect->position.y = spot.y;
        effect->position.z = spot.z;
        effect->spawn.values.spawnValue = self->rotation.heading;
    }
}

/* 0x800EDEB4 */
void GunTurret_RiseTurnAndFire(Actor *self)
{
    SmallEntity *trail;
    uint32_t i;
    PaddedShortVector *partSpot;
    EventScene *scene = &g_eventScene;
    GunTurretData *data = GUN_TURRET_DATA(self);
    Model *model;
    if (scene->cue == 1) {
        switch (self->step) {
            case 0:
                self->position.components.y.value -= 0x60000;
                if (self->position.components.y.value <= -0x8800000) {
                    self->position.components.y.value = -0x8800000;
                    data->timer = 15;
                    GunTurret_SpawnEffectAtOffset(self, g_gunTurretRiseEffectSpots[0], 0x15);
                    GunTurret_SpawnEffectAtOffset(self, g_gunTurretRiseEffectSpots[1], 0x15);
                    GunTurret_SpawnEffectAtOffset(self, g_gunTurretRiseEffectSpots[2], 0x15);
                    GunTurret_SpawnEffectAtOffset(self, g_gunTurretRiseEffectSpots[3], 0x15);
                    self->step = 1;
                }
                break;
            case 1:
                self->position.components.y.parts.units = (((data->timer & 1) ? data->timer : 0) >> 2) - 2176;
                if (--data->timer == 0) {
                    self->position.components.y.parts.units = -2176;
                    self->turnSpeed = 1;
                    self->step = 2;
                    self->rotation.heading &= ANGLE_MASK;
                }
                break;
            case 2:
                self->rotation.heading -= self->turnSpeed;
                self->turnSpeed += 2;
                if (self->turnSpeed > 24) {
                    self->turnSpeed = 24;
                }
                if (self->rotation.heading < ANGLE_180) {
                    self->step = 3;
                    self->rotation.heading = ANGLE_180;
                    data->timer = 8;
                }
                break;
            case 3:
                self->rotation.heading = ((data->timer & 1) ? data->timer : 0) + 2048;
                if (--data->timer == 0) {
                    data->timer = 15;
                    self->rotation.heading = ANGLE_180;
                    self->step = 4;
                }
                break;
            case 4:
                if (--data->timer == 0) {
                    self->animation = 1;
                    partSpot = g_gunTurretPoints.effectSpots;
                    i = 2;
                    while (i-- > 0) {
                        SpawnGunTurretPartEffect(self, 0x17, partSpot++);
                    }
                    trail = CreateSmallEntity();
                    if (trail != 0) {
                        trail->flags = 1;
                        trail->type = 0x1c;
                        TransformPointByModelPart(self, 1, &g_gunTurretPoints.trailStart, &trail->position);
                        partSpot = &g_gunTurretPoints.state2TrailEnd;
                        TransformPointByModelPart(self, 1, partSpot, &trail->data);
                        trail->spawn.values.spawnValue = 8;
                        trail->spawn.values.spawnValue2 = -1;
                    }
                    self->step = 5;
                }
                break;
            case 5:
                if (self->animationFrame == 2) {
                    StartCameraShake(CAMERA_SHAKE_FORCE, 1024, 64);
                    self->step = 6;
                }
                break;
            case 6:
                break;
        }
        model = data->model;
        if (model != 0) {
            model->position.components.x.value = self->position.components.x.value;
            model->position.components.y.value = self->position.components.y.value + 0x180000;
            model->position.components.z.value = self->position.components.z.value;
        }
    }
}

extern ActorFunc g_gunTurretVariants[];

/* 0x800EDE78 */
void GunTurret_RunVariant(Actor *self)
{
    ENTITY_HANDLER(self, g_gunTurretVariants, variant)(self);
}
