#include "actor_animation_status.h"
#include "angles.h"
#include "callbacks_entity.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_animation_functions.h"
#include "entity_dispatch.h"
#include "entity_stats.h"
#include "entity_views.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "johnny_defense_platform_data.h"
#include "johnny_defense_platform_functions.h"
#include "johnny_defense_platform_paths.h"
#include "johnny_scene.h"
#include "johnny_update.h"
#include "menu_data.h"
#include "player.h"
#include "reaverbot_functions.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "scene_entity_functions.h"
#include "sound_names.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"

/* 0x800F15C0 */
void Johnny_Run(Actor *self)
{
    if (self->variant == 0) {
        Johnny_RunWalkInSteps(self);
        return;
    }
    Johnny_RunCueAnimationSteps(self);
}

/* 0x800F14D4 */
void Johnny_Init(Actor *self)
{
    void *motion;
    int attached;
    motion = &self->data;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    if (self->variant == 0) {
        self->animation = 1;
    } else {
        self->animation = 0;
    }
    self->previousAnimation = ANIMATION_NONE;
    self->maxLife = 1;
    self->life = 1;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    *(uint32_t *)&self->pitchSpeed = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->collisionShape = &g_johnnyCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    SetEyesFrame(self, 0);
    ZeroWordRange(&self->data, &self->data.words[7]);
    InitializeDualMotionTrack(motion, g_johnnyEyeAnimations, 0);
    SetEyeAnimation(motion, 0, 0);
    ENTITY_START_STATE(self, 1);
}

/* 0x800F1890 */
void Johnny_AnimateEarlyCues(Actor *self)
{
    EventScene *scene = &g_eventScene;
    void *motion = &self->data;
    switch (scene->cueTime) {
        case 0:
            self->animation = 0;
        case 285:
            self->animation = 1;
            SetEyeAnimation(motion, 1, 0);
            break;
        case 315:
            SetEyeAnimation(motion, 0, 0);
            self->step = 1;
            ENTITY_RESET_PHASE(self);
            return;
    }
}

/* 0x800F163C */
void Johnny_WalkInAndStop(Actor *self)
{
    EventScene *scene = &g_eventScene;
    JohnnySceneData *data = JOHNNY_SCENE_DATA(self);
    switch (self->phase) {
        case 0:
            self->animation = 1;
            data->timer = 159;
            if ((uint8_t)scene->actorTimeData.actor.actorTime == 0) {
                data->holdAnimation = 1;
                return;
            }
            data->holdAnimation = 0;
            self->phase++;
        case 1:
            MoveEntityLocal((EntityBody *)self, 0, 0, -240);
            data->timer--;
            if (data->timer == 0) {
                self->animation = 2;
                self->phase++;
                return;
            }
            break;
        case 2:
            if (self->animationFrame < 11) {
                MoveEntityLocal((EntityBody *)self, 0, 0, -240);
            }
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0) {
                self->animation = 3;
                self->subPhase = 0;
                self->phase++;
                return;
            }
            break;
        case 3:
            if (((signed char)self->animationStatus & ANIMATION_FINISHED) != 0 && ++self->subPhase == 5) {
                self->phase++;
                data->holdAnimation = 1;
                return;
            }
            break;
        case 4:
            switch (scene->cueTime) {
                case 450:
                    SetEyeAnimation(data, 2, 0);
                    return;
                case 564:
                    SetEyeAnimation(data, 0, 0);
                    return;
                case 572:
                    SetEyeAnimation(data, 2, 0);
                    return;
                case 628:
                    SetEyeAnimation(data, 0, 0);
                    self->step = 1;
                    ENTITY_RESET_PHASE(self);
            }
    }
}

/* 0x800F13AC */
void UpdateJohnny(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    JohnnySceneData *data = JOHNNY_SCENE_DATA(self);
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_johnnyStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        AdvanceFaceAnimation(self, &data->face);
        if (self->animation == self->previousAnimation) {
            if (data->holdAnimation == 0) {
                StepPrimaryAnimation(self);
            } else {
                ProcessPrimaryAnimationFrame(self);
            }
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
        }
        AddShadow((EntityBody *)self, 48, 352, 0);
    }
}

/* 0x801071B0, 0x801071D4 */
CollisionShape g_johnnyCollisionShape = { -32, 32, -180, 0, -32, 32 };

/* 0x80107214 */
ActorFunc g_johnnyStates[2] = {
    Johnny_Init,
    Johnny_Run,
};

/* 0x800F1928 */
void Johnny_AnimateLaterCues(Actor *self)
{
    void *track = &self->data;
    EventScene *scene = &g_eventScene;

    if (scene->cue >= 5) {
        switch (scene->cueTime) {
            case 62:
                self->animation = 2;
                break;
            case 150:
                self->animation = 3;
                break;
            case 326:
                self->animation = 4;
                break;
            case 327:
                /* Any number from 327 to 379 compiles the same here. */
                break;
            case 380:
                SetEyeAnimation(track, 2, 0);
                break;
            case 430:
            case 470:
                self->animation = 5;
                SetEyeAnimation(track, 2, 0);
                break;
            case 395:
            case 450:
            case 540:
                SetEyeAnimation(track, 0, 0);
                break;
        }
    }
}

extern ActorFunc g_johnnyCueAnimationSteps[];

/* 0x800F1854 */
void Johnny_RunCueAnimationSteps(Actor *self)
{
    ENTITY_HANDLER(self, g_johnnyCueAnimationSteps, step)(self);
}

extern ActorFunc g_johnnyWalkInSteps[];

/* 0x800F1600 */
void Johnny_RunWalkInSteps(Actor *self)
{
    ENTITY_HANDLER(self, g_johnnyWalkInSteps, step)(self);
}

/* 0x800EFAB4 */
void Johnny_DefensePlatform_SprayAtRoutePoint(Actor *self)
{
    JohnnyDefensePlatformData *data;
    int headingToPoint;
    int turnLeft;
    SceneObject *stageObject;
    signed char settings;
    JohnnyDefensePlatformPath *path;
    data = JOHNNY_DEFENSE_PLATFORM_DATA(self);
    path = &g_johnnyDefensePlatformPaths[self->variant];
    headingToPoint = GetHeadingTo(&path->points[data->target], &self->position.coordinates);
    switch (self->phase) {
        case 0:
            data->status = 0;
            turnLeft = ShortestAngleDelta12(self->rotation.heading, headingToPoint);
            if ((uint32_t)(turnLeft + ANGLE_90) > ANGLE_180) {
                ENTITY_START_PHASE(self, 1);
                return;
            }
            self->animation = 6;
            ENTITY_START_PHASE(self, 2);
            return;
        case 1:
            turnLeft = TurnEntityToward((EntityBody *)self, headingToPoint, 64);
            if ((uint32_t)(turnLeft + 64) <= 128) {
                self->animation = 6;
                ENTITY_START_PHASE(self, 2);
            }
            return;
        case 2:
            turnLeft = TurnEntityToward((EntityBody *)self, headingToPoint, 64);
            if ((ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) != 0) {
                ENTITY_START_PHASE(self, 3);
                self->turnSpeed = 16;
                data->frameCount = 1;
                PlaySoundAt(SOUND_JOHNNY_SPRAY_START, &self->position.coordinates);
            }
            if ((uint32_t)(turnLeft + 256) >= 512) {
                return;
            }
            settings = self->spawn.settings.spawnSetting;
            if ((settings & (0x11 << data->target)) != 0) {
                return;
            }
            if (settings != 0) {
                Johnny_DefensePlatform_StartPathToNearestPoint(self, data);
            } else {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
            }
            return;
        case 3:
            if (self->subPhase == 0) {
                stageObject = Johnny_DefensePlatform_SpawnDamagingParticles(self);
                if (stageObject != 0) {
                    data->objectIndex = stageObject->index;
                } else {
                    data->objectIndex = 0;
                }
                self->subPhase = 1;
            } else {
                Johnny_DefensePlatform_TurnDamagingParticles(data->objectIndex, self->rotation.heading);
                if (++self->subPhase == 3) {
                    self->subPhase = 0;
                }
            }
            self->rotation.heading += self->turnSpeed;
            if (--data->frameCount == 0) {
                self->turnSpeed = -self->turnSpeed;
                data->frameCount = 16;
                PlaySoundAt(SOUND_JOHNNY_SPRAY, &self->position.coordinates);
            }
            if (((signed char)self->spawn.settings.spawnSetting & (0x11 << data->target)) != 0) {
                return;
            }
            ENTITY_START_PHASE(self, 4);
            return;
        case 4:
            if (self->subPhase == 0) {
                self->animation = 7;
                self->subPhase = 1;
                return;
            }
            if ((ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) != 0) {
                if ((signed char)self->spawn.settings.spawnSetting != 0) {
                    Johnny_DefensePlatform_StartPathToNearestPoint(self, data);
                } else {
                    self->step = 0;
                    ENTITY_RESET_PHASE(self);
                }
            }
            return;
    }
}

/* 0x800EFFAC */
void Johnny_DefensePlatform_CarryModelAway(Actor *self)
{
    EntityPosition goal = {0}; /* original stack */
    JohnnyDefensePlatformData *data = JOHNNY_DEFENSE_PLATFORM_DATA(self);
    Model *linkedModel;
    int headingToGoal;
    linkedModel = &g_models[data->target - MODEL_FIRST_INDEX];
    /* The heading calculation uses leftover fractional coordinate bytes. */
    goal.x.parts.units = data->goalX;
    goal.z.parts.units = data->goalZ;
    ReadDefensePlatformFractions(&goal, 0x1F800370); /* original stack */
    headingToGoal = GetHeadingTo(&goal, &self->position.coordinates);
    switch (self->phase) {
        case 0:
            self->animation = 2;
            data->status = 8;
            self->velocity.z = -320;
            self->headTurnData.running = 1;
            ENTITY_START_PHASE(self, 1);
        case 1:
            if (Johnny_DefensePlatform_IsTargetCrateUnavailable(self, data) != 0) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
                break;
            }
            headingToGoal = TurnEntityToward((EntityBody *)self, headingToGoal, 64);
            if ((uint32_t)(headingToGoal + 64) <= 128) {
                *(signed char *)&linkedModel->spawn.settings.spawnSetting = 0x81;
                data->status |= 0x60;
                ENTITY_START_PHASE(self, 2);
                return;
            }
            break;
        case 2:
            self->animation = 4;
            ENTITY_START_PHASE(self, 3);
            self->headPitchData.travelHeading =
                ((linkedModel->rotation.heading + 0x1ff) & 0x400) - self->rotation.heading;
            return;
        case 3:
            if (self->animationEvents & 1) {
                Johnny_DefensePlatform_PlaceObjectBetweenParts(self, linkedModel, &g_johnnyDefensePlatformHandHoldPoint,
                                                               self->headPitchData.travelHeading);
            }
            if ((signed char)self->animationFrame == 17) {
                PlaySoundAt(0x198, &self->position.coordinates);
            }
            if (ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) {
                ENTITY_START_PHASE(self, 4);
                return;
            }
            break;
        case 4:
            data->goalX = 1280;
            data->goalZ = 512;
            self->animation = 5;
            ENTITY_START_PHASE(self, 5);
            return;
        case 5:
            headingToGoal = TurnEntityToward((EntityBody *)self, headingToGoal, 32);
            if ((uint32_t)(headingToGoal + ANGLE_45) <= ANGLE_90) {
                MoveEntityLocal((EntityBody *)self, 0, 0, -128);
            }
            if (GetDistanceXZ(&self->position.coordinates, &goal) <= 32) {
                ENTITY_START_PHASE(self, 6);
            }
            if (linkedModel->entityCollision != 0 || linkedModel->touchedEntity != 0) {
                ENTITY_START_PHASE(self, 6);
            }
            Johnny_DefensePlatform_PlaceObjectBetweenParts(self, linkedModel, &g_johnnyDefensePlatformHandHoldPoint,
                                                           self->headPitchData.travelHeading);
            return;
        case 6:
            self->animation = 14;
            self->velocity.z = 48;
            ENTITY_START_PHASE(self, 7);
            if (!(data->status & JOHNNY_DEFENSE_PLATFORM_CARRYING)) {
                ENTITY_START_PHASE(self, 8);
                return;
            }
            break;
        case 7:
            if (self->subPhase == 0) {
                if (ACTOR_ANIMATION_POSE(self) <= 28) {
                    if ((linkedModel->flags & ENTITY_ACTIVE) &&
                        (signed char)linkedModel->spawn.settings.spawnSetting2 == 0) {
                        linkedModel->spawn.settings.spawnSetting = 2;
                        linkedModel->velocity.y = 64;
                        linkedModel->velocity.z = 0;
                    }
                    data->status = (data->status & 0x9f) | JOHNNY_DEFENSE_PLATFORM_IGNORES_HITS;
                    self->subPhase = 1;
                } else {
                    Johnny_DefensePlatform_PlaceObjectBetweenParts(
                        self, linkedModel, &g_johnnyDefensePlatformHandHoldPoint, self->headPitchData.travelHeading);
                }
            } else {
                MoveEntityLocal((EntityBody *)self, 0, 0, self->velocity.z);
                if (self->velocity.z != 0) {
                    self->velocity.z -= 2;
                }
            }
        case 8:
            if (ACTOR_ANIMATION_STATUS(self) & ANIMATION_FINISHED) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
            }
            break;
    }
}

/* 0x800EFD64 */
void Johnny_DefensePlatform_JumpOntoLinkedModel(Actor *self)
{
    int turnLeft;
    uint32_t landed;
    Model *linkedModel;
    int awayFromPlayer;
    JohnnyDefensePlatformData *data = JOHNNY_DEFENSE_PLATFORM_DATA(self);
    EntityPosition *position = &self->position.coordinates;
    EntityPosition goal = {0}; /* original stack */

    goal.x.parts.units = data->goalX;
    goal.z.parts.units = data->goalZ;
    GetHeadingTo(&goal, position);
    switch (self->phase) {
        case 0:
            self->animation = 2;
            data->status = 0x18;
            self->velocity.z = -320;
            self->headTurnData.running = 1;
            ENTITY_START_PHASE(self, 1);
        case 1:
            turnLeft = TurnEntityToward((EntityBody *)self, ANGLE_270, 64);
            if (turnLeft + 64U <= 128) {
                self->rotation.heading = ANGLE_270;
                ENTITY_START_PHASE(self, 2);
            }
            awayFromPlayer = Johnny_DefensePlatform_IsLinkedModelAwayFromPlayer(self, data);
            if (awayFromPlayer == 0) {
                self->step = 0;
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
        case 2:
            self->animation = 11;
            self->velocity.y = -512;
            self->velocity.z = 0;
            ENTITY_START_PHASE(self, 3);
            return;
        case 3:
            if (*(signed char *)&self->animationPose == 9) {
                self->airborne = 1;
                data->status |= JOHNNY_DEFENSE_PLATFORM_BOUNCES;
                ENTITY_START_PHASE(self, 4);
                return;
            }
            break;
        case 4:
            landed = Johnny_DefensePlatform_Bounce(self, self->rotation.heading);
            if (landed != 0 && self->velocity.y > 0) {
                self->step = 7;
                ENTITY_RESET_PHASE(self);
            }
            if ((((self->touchedEntity == 0) &&
                  (linkedModel = Johnny_DefensePlatform_GetLinkedModel(self), linkedModel != 0)) &&
                 ((unsigned int)(-self->position.components.y.parts.units +
                                 linkedModel->position.components.y.parts.units + 236) < 32)) &&
                (*(signed char *)&linkedModel->spawn.settings.spawnSetting2 == 0)) {
                linkedModel->spawn.settings.spawnSetting2 = 2;
                data->status &= ~JOHNNY_DEFENSE_PLATFORM_BOUNCES;
                ENTITY_START_PHASE(self, 5);
                PlaySoundAt(0x19a, &self->position.coordinates);
                return;
            }
            break;
        case 5:
            self->animation = 12;
            ENTITY_START_PHASE(self, 6);
        case 6:
            linkedModel = Johnny_DefensePlatform_GetLinkedModel(self);
            if (linkedModel != 0) {
                if (*(signed char *)&linkedModel->spawn.settings.spawnSetting2 == 0) {
                    self->step = 7;
                    ENTITY_RESET_PHASE(self);
                }
                if (self->touchedEntity != 0) {
                    if (*(signed char *)&linkedModel->spawn.settings.spawnSetting2 == 2) {
                        linkedModel->spawn.settings.spawnSetting2 = 0;
                    }
                    self->step = 7;
                    ENTITY_RESET_PHASE(self);
                }
            }
    }
}
