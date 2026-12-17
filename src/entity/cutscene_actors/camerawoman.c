#include "entity.h"
#include "event_scene.h"
#include "flag_names.h"
#include "scene_actors.h"
#include "camerawoman_stage02.h"
#include "camerawoman_stage03.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "player.h"
#include "struct_copies.h"
#include "barrell_scene.h"
#include "bola_calls.h"
#include "bola_shared_fade.h"
#include "boss_functions.h"
#include "drill_bon.h"
#include "effects_small.h"
#include "entity_helpers.h"
#include "reporter_scene_callbacks.h"
#include "scalar_types.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "entity_animation_functions.h"

/* 0x800EAC5C */
void Camerawoman_Stage03_AnimateAndMoveOnCues(Actor *self, EventScene *scene)
{
    SceneActorData *motion = SCENE_ACTOR_DATA(self);
    switch (self->state) {
        case 0:
            if (AttachEntityModelDefault(self) == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_camerawomanStage03CollisionShape;
            ZeroWordRange(motion, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 0;
            self->previousAnimation = ANIMATION_NONE;
            motion->motionCueIndicesData.animation.animationFrame = 0;
            return;
        case 1:
            if (scene->cueTime == 5) {
                self->animation = 1;
                self->previousAnimation = ANIMATION_NONE;
                ENTITY_START_STATE(self, 2);
            }
            return;
        case 2:
            if (scene->cueTime == 21) {
                self->position.components.x.parts.units = -208;
                ENTITY_START_STATE(self, 3);
            }
            return;
    }
}

/* 0x800EA1F0 */
void Camerawoman_ApplySceneCues(Actor *self, SceneActorAnimationData *motion, EventScene *scene)
{
    motion->animationFlags &= ~SCENE_ACTOR_HOLD_ANIMATION;
    switch (scene->actorTimeData.actor.actorCue) {
        case 2:
            if (scene->actorTimeData.actor.actorTime == 0) {
                self->animation = 0;
            }
            break;
        default:
            motion->animationFlags |= SCENE_ACTOR_HOLD_ANIMATION;
            break;
    }
}

/* 0x800EA034 */
void UpdateCamerawoman_Stage02(Actor *self)
{
    SceneActorAnimationData *motion;
    int attached;
    motion = SCENE_ACTOR_ANIMATION_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    motion->heldFrame = self->animationPose;
    if (self->state == 0) {
        attached = AttachEntityModelDefault(self);
        if (attached == 0) {
            RemoveActor(self);
            return;
        }
        ZeroWordRange(motion, &self->data.words[7]);
        self->collisionShape = &g_camerawomanStage02CollisionShape;
        self->animation = 0;
        self->previousAnimation = ANIMATION_NONE;
        self->airborne = 0;
        motion->animationFlags = 0;
        motion->heldFrame = 0;
        motion->animationFrame = 0;
        self->velocity.z = 0;
        self->velocity.y = 0;
        self->velocity.x = 0;
        self->acceleration.z = 0;
        self->acceleration.y = 0;
        self->acceleration.x = 0;
        self->turnSpeed = 0;
        self->pitchSpeed = 0;
        self->turnAcceleration = 0;
        self->pitchAcceleration = 0;
        ENTITY_START_STATE(self, 1);
    }
    g_camerawomanStage02Scenes[(signed char)self->spawn.settings.spawnSetting](self, motion, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        self->position.components.y.parts.units = GetEntityFloorHeight((EntityBody *)self);
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, motion->animationFrame);
        } else if ((motion->animationFlags & SCENE_ACTOR_HOLD_ANIMATION) != 0) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, (signed char)motion->heldFrame);
        } else {
            StepPrimaryAnimation(self);
        }
        AddShadow((struct EntityBody *)self, 48, 352, 0);
    }
}

/* 0x800EAABC */
void UpdateCamerawoman_Stage03(Actor *self)
{
    int frame;
    int floorHeight;
    uint32_t animation;
    short shadowCenter[3];
    SceneActorData *data = SCENE_ACTOR_DATA(self);

    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_camerawomanStage03Variants[self->variant](self, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) == 0) {
        return;
    }
    if ((data->motionCueIndicesData.animation.animationFlags & SCENE_ACTOR_ON_FLOOR) != 0) {
        floorHeight = GetEntityFloorHeight(self);
        self->position.components.y.parts.units = floorHeight;
    }
    if (self->animation != self->previousAnimation ||
        (data->motionCueIndicesData.animation.animationFlags & SCENE_ACTOR_HOLD_ANIMATION) != 0) {
        animation = self->animation;
        if ((data->motionCueIndicesData.animation.animationFlags & SCENE_ACTOR_HOLD_ANIMATION) != 0) {
            frame = data->heldFrame;
        } else {
            frame = data->motionCueIndicesData.animation.animationFrame;
        }
        SetPrimaryAnimationFrameAndUpdate(self, animation, frame);
    } else {
        StepPrimaryAnimation(self);
    }
    if ((data->motionCueIndicesData.animation.animationFlags & SCENE_ACTOR_DRAW_SHADOW) != 0) {
        shadowCenter[0] =
            self->position.components.x.parts.units + (short)(signed char)data->shadowXData.key.primaryKey;
        shadowCenter[1] =
            self->position.components.y.parts.units + (short)(signed char)data->shadowXData.key.secondaryKey;
        shadowCenter[2] = self->position.components.z.parts.units + (short)(signed char)data->shadowXData.key.cuePlayed;
        AddShadowAt((struct EntityBody *)self, shadowCenter, data->shadowWidth, data->shadowDepth,
                    (short)(signed char)data->shadowXData.shadow.shadowSize);
    }
}
