#include "player.h"
#include "callbacks_entity.h"
#include "effects_small.h"
#include "entity.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "johnny_scene.h"
#include "menu_data.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "world_functions.h"
#include "johnny_update.h"
#include "entity_dispatch.h"
#include "event_scene.h"
#include "reaverbot_functions.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "entity_animation_functions.h"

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
