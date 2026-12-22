#include "barrell_opening_work.h"
#include "bola_train_scenes.h"
#include "entity_animation_functions.h"
#include "flag_names.h"
#include "game_functions.h"
#include "opening_character_calls.h"
#include "reporter_scene_callbacks.h"
#include "scene_spawn_helpers.h"

extern CollisionShape g_reporterStage02CollisionShape;
extern FaceAnimation g_reporterStage02PartSwaps[3];

/* 0x800F5D4C */
CollisionShape g_reporterStage03CollisionShape = { -32, 32, -160, 0, -32, 32 };

/* 0x800E9BF8 */
void UpdateReporter_Stage02(Actor *self)
{
    BarrellOpeningWork *motion;
    int floorHeight;
    int attached;
    motion = (BarrellOpeningWork *)&self->data;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    motion->animationPose = self->animationPose;
    if (self->state == 0) {
        attached = AttachEntityModelDefault(self);
        if (attached == 0) {
            RemoveActor(self);
            return;
        }
        ZeroWordRange(motion, &self->data.words[7]);
        self->collisionShape = &g_reporterStage02CollisionShape;
        self->animation = 0;
        self->previousAnimation = ANIMATION_NONE;
        self->airborne = 0;
        motion->animationFlags = 0;
        motion->animationPose = 0;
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
        floorHeight = GetEntityFloorHeight(self);
        self->position.components.y.parts.units = floorHeight;
        motion->parts.table = g_reporterStage02PartSwaps;
        motion->parts.set = 0;
        motion->parts.step = 0;
        motion->parts.timer = 0;
        motion->parts.done = 0;
        ENTITY_START_STATE(self, 1);
    }
    g_reporterStage02Scripts[(signed char)self->spawn.settings.spawnSetting](self, motion, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        /* Each stage file has its own copy of this part-swap routine. */
        Reporter_Stage02_StepPartSwap(self, &motion->parts);
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation, (uint32_t)motion->animationFrame);
        } else {
            if ((motion->animationFlags & SCENE_ACTOR_HOLD_ANIMATION) != 0) {
                SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation, (int)motion->animationPose);
            } else {
                StepPrimaryAnimation(self);
            }
        }
        AddShadow((EntityBody *)self, 48, 352, 0);
    }
}

/* 0x800E9F00 */
void Reporter_Stage02_StepPartSwap(Actor *self, PartSwapSequence *sequence)
{
    FaceStep *frame;
    if (*(signed char *)&sequence->done == 0 && sequence->table != 0) {
        frame = sequence->table[*(signed char *)&sequence->set] + *(signed char *)&sequence->step;
        switch (frame->frame) {
            case 0:
                self->parts[10].display |= PART_HIDDEN;
                self->parts[1].display &= ~PART_HIDDEN;
                break;
            case 1:
                self->parts[1].display |= PART_HIDDEN;
                self->parts[10].display &= ~PART_HIDDEN;
                break;
        }
        if (++*(signed char *)&sequence->timer >= frame->frames) {
            switch (frame->command) {
                case 1:
                    sequence->done = 1;
                    break;
                case 2:
                    sequence->step = 0;
                    break;
                case 4:
                    sequence->step += frame->argument;
                    break;
                default:
                    sequence->step++;
                    break;
            }
            sequence->timer = 0;
        }
    }
}

/* 0x800E9DDC */
void Reporter_Stage02_SetTrackOnSceneCues(Actor *self, BarrellOpeningWork *motion, EventScene *scene)
{
    motion->animationFlags &= ~SCENE_ACTOR_HOLD_ANIMATION;
    switch (scene->actorTimeData.actor.actorCue) {
        case 2:
            switch (scene->actorTimeData.actor.actorTime) {
                case 5:
                case 27:
                case 77:
                    SetSceneMotionTrackIndices(&motion->parts, 2, 0);
                    return;
                case 16:
                case 67:
                case 138:
                    SetSceneMotionTrackIndices(&motion->parts, 0, 0);
                    return;
                case 10:
                    self->animation = 1;
                    return;
                case 40:
                    self->animation = 2;
                    return;
                case 90:
                    self->animation = 3;
                    break;
            }
            break;
        default:
            motion->animationFlags |= SCENE_ACTOR_HOLD_ANIMATION;
            break;
    }
}

/* 0x800EA824 */
void UpdateReporter_Stage03(Actor *self)
{
    int frame;
    int floorHeight;
    uint32_t animation;
    short shadowCenter[3];
    SceneActorData *data = SCENE_ACTOR_DATA(self);

    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_reporterStage03Variants[self->variant](self, &g_eventScene);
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
            frame = ((BolaData *)data)->rollSpeedData.animation.sceneAnimationFrame;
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

/* 0x800EA9C4 */
void Reporter_Stage03_ApplyDemoSceneCues(Actor *self, EventScene *scene)
{
    BolaData *data = (BolaData *)&self->data;
    switch (self->state) {
        case 0:
            if (AttachEntityModelDefault(self) == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_reporterStage03CollisionShape;
            ZeroWordRange(data, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 0;
            self->previousAnimation = ANIMATION_NONE;
            data->rollSpeedData.animation.sceneAnimationFrame = 0;
            return;
        case 1:
            if (scene->cueTime == 2) {
                self->animation = 1;
                self->previousAnimation = ANIMATION_NONE;
                ENTITY_START_STATE(self, 2);
            }
            return;
        case 2:
            if (scene->cueTime == 21) {
                FIObjectPlaced(self); /* frame interpolation */
                self->position.components.x.parts.units = 136;
                ENTITY_START_STATE(self, 3);
            }
            return;
    }
}
