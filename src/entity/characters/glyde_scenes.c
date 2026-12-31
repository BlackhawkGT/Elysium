#include "audio_state.h"
#include "bola_calls.h"
#include "bola_shared_fade.h"
#include "boss_functions.h"
#include "callbacks_entity.h"
#include "character_functions.h"
#include "collision_shape.h"
#include "common_unit_work.h"
#include "drache_ships.h"
#include "drill_bon.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_animation_functions.h"
#include "entity_helpers.h"
#include "entity_shadows.h"
#include "entity_variant_dispatch.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "glyde_nino_roof.h"
#include "glyde_train_scenes.h"
#include "jagd_krabbe.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "player.h"
#include "player_position_words.h"
#include "player_record.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "scene_entity_functions.h"
#include "scene_objects.h"
#include "sera.h"
#include "servbot_helpers.h"
#include "stage_data.h"
#include "stage_spawn_record_views.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "townsperson.h"
#include "tron_story.h"
#include "unit_spatial_views.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "wrapped_weapon_updates.h"

/* 0x801076AC */
CollisionShape g_glydeNinoRoofCollisionShape = { -32, 32, -180, 0, -32, 32 };

/* 0x80107748 */
uint8_t g_glydeNinoRoofAnimations[4] = {
    0,
    0,
    4,
    0,
};

extern ActorFunc g_glydeFlyingShipDockStates[2];

extern ActorFunc g_glydeNinoRoofVariants[];

extern ActorDataSceneFunc g_glydeTrainScenesVariant1Actions[];

extern FaceAnimation g_glydeTrainScenesVariant1EyeAnimations[];
extern FaceAnimation g_glydeTrainScenesVariant1MouthAnimations[];
extern CollisionShape g_glydeTrainScenesVariant1CollisionShape;

extern ActorFunc g_glydeFlyingShipDockVariants[];

extern ActorDataSceneFunc g_glydeTrainScenesActions[];

/* 0x800E9438 */
void Glyde_TrainScenes_Init(Actor *self, void *motion, EventScene *scene)
{
    int attached;
    attached = AttachEntityModelVariant(self, &self->variant);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    ZeroWordRange(&self->data, &self->data.words[7]);
    self->collisionShape = &g_glydeTrainScenesCollisionShape;
    self->extraCollisionShapeCount = 0;
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->airborne = 0;
    InitializeDualMotionTrack(motion, g_glydeTrainScenesEyeAnimations, g_glydeTrainScenesMouthAnimations);
    HoldEyes(self, motion, 8);
    HoldMouth(self, motion, 8);
    ENTITY_START_STATE(self, 1);
    Glyde_TrainScenes_RunAction(self, motion, scene);
}

/* 0x800E9558 */
void Glyde_TrainScenes_TalkOnCue7(Actor *self, void *motion, EventScene *scene)
{
    switch (scene->actorTimeData.actor.actorTime) {
        case 0:
            self->animation = 0;
            break;
        case 10:
            HoldEyes(self, motion, 11);
            SetMouthAnimation(motion, 0, 0);
            scene->actorTimeData.actor.speaker = 2;
            break;
        case 34:
            HoldMouth(self, motion, 8);
            scene->actorTimeData.actor.speaker = 0;
            break;
        case 55:
            scene->actorTimeData.actor.speaker = 4;
            break;
        case 118:
            scene->actorTimeData.actor.speaker = 0;
            break;
        case 138:
            SetEyeAnimation(motion, 0, 0);
            SetMouthAnimation(motion, 0, 0);
            scene->actorTimeData.actor.speaker = 2;
            break;
        case 160:
            HoldMouth(self, motion, 8);
            break;
        case 170:
            SetMouthAnimation(motion, 0, 0);
            break;
        case 206:
            HoldMouth(self, motion, 8);
            scene->actorTimeData.actor.speaker = 0;
            break;
    }
}

/* 0x800E98DC */
void Glyde_TrainScenes_Variant1_TalkOnCue1(Actor *self, void *motion, EventScene *scene)
{
    switch (scene->actorTimeData.actor.actorTime) {
        case 0:
            self->animation = 0;
            break;
        default:
            break;
        case 20:
            HoldEyes(self, motion, 12);
            SetMouthAnimation(motion, 0, 0);
            scene->actorTimeData.actor.speaker = 2;
            break;
        case 40:
            self->animation = 1;
            break;
        case 67:
            HoldMouth(self, motion, 8);
            scene->actorTimeData.actor.speaker = 0;
            break;
        case 87:
            StartCameraShake(CAMERA_SHAKE_IF_STRONGER, 1536, 256);
            self->animation = 2;
            break;
        case 124:
            HoldEyes(self, motion, 15);
            SetMouthAnimation(motion, 1, 0);
            scene->actorTimeData.actor.speaker = 2;
            break;
        case 196:
            scene->actorTimeData.actor.speaker = 0;
            break;
    }
}

/* 0x800E988C */
void Glyde_TrainScenes_Variant1_RunAction(Actor *self, void *track, EventScene *scene)
{
    if ((scene->actorTimeData.actor.actorPart != 0xff) &&
        (g_glydeTrainScenesVariant1Actions[scene->actorTimeData.actor.actorCue] != 0)) {
        g_glydeTrainScenesVariant1Actions[scene->actorTimeData.actor.actorCue](self, track, scene);
    }
}

/* 0x800E97BC */
void Glyde_TrainScenes_Variant1_Init(Actor *self, void *motion, EventScene *scene)
{
    int attached;
    attached = AttachEntityModelVariant(self, &self->variant);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    ZeroWordRange(&self->data, &self->data.words[7]);
    self->collisionShape = &g_glydeTrainScenesVariant1CollisionShape;
    self->extraCollisionShapeCount = 0;
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->airborne = 0;
    InitializeDualMotionTrack(motion, g_glydeTrainScenesVariant1EyeAnimations,
                              g_glydeTrainScenesVariant1MouthAnimations);
    HoldEyes(self, motion, 8);
    HoldMouth(self, motion, 8);
    ENTITY_START_STATE(self, 1);
    Glyde_TrainScenes_Variant1_RunAction(self, motion, scene);
}

/* 0x800E931C */
void UpdateGlyde_TrainScenes(Actor *self)
{
    SceneActorData *track = SCENE_ACTOR_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_glydeTrainScenesStates[self->state](self, track, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        AdvanceFaceAnimation(self, &track->faceData.face);
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation,
                                              track->motionCueIndicesData.animation.animationFrame);
        } else {
            if ((track->motionCueIndicesData.animation.animationFlags & SCENE_ACTOR_HOLD_ANIMATION) != 0) {
                ProcessPrimaryAnimationFrame(self);
            } else {
                StepPrimaryAnimation(self);
            }
        }
        AddShadow((struct EntityBody *)self, 48, 256, 0);
    }
}

/* 0x800E96A0 */
void UpdateGlyde_TrainScenes_Variant1(Actor *self)
{
    SceneActorData *track = SCENE_ACTOR_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_glydeTrainScenesVariant1States[self->state](self, track, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        AdvanceFaceAnimation(self, &track->faceData.face);
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation,
                                              track->motionCueIndicesData.animation.animationFrame);
        } else {
            if ((track->motionCueIndicesData.animation.animationFlags & SCENE_ACTOR_HOLD_ANIMATION) != 0) {
                ProcessPrimaryAnimationFrame(self);
            } else {
                StepPrimaryAnimation(self);
            }
        }
        AddShadow((struct EntityBody *)self, 48, 256, 0);
    }
}

/* 0x800E9508 */
void Glyde_TrainScenes_RunAction(Actor *self, void *track, EventScene *scene)
{
    if ((scene->actorTimeData.actor.actorPart != 0xff) &&
        (g_glydeTrainScenesActions[scene->actorTimeData.actor.actorCue] != 0)) {
        g_glydeTrainScenesActions[scene->actorTimeData.actor.actorCue](self, track, scene);
    }
}

/* 0x800EE968 */
void Glyde_NinoRoof_Variant2_ChangeMouth(Actor *self)
{
    int cueTime = g_eventSceneCueTime;
    SceneActorData *motion = SCENE_ACTOR_DATA(self);
    if (cueTime == 125) {
        SetMouthAnimation(motion, 4, 0);
    }
}

/* 0x800EE79C */
void Glyde_NinoRoof_Variant0_Talk(Actor *self)
{
    EventScene *scene = &g_eventScene;
    SceneActorData *motion = SCENE_ACTOR_DATA(self);
    if (self->phase == 0) {
        self->animation = 0;
        self->phase++;
    }
    switch (scene->cueTime) {
        case 30:
            self->animation = 1;
            SetMouthAnimation(motion, 1, 0);
            break;
        case 175:
            SetMouthAnimation(motion, 0, 0);
            return;
    }
}

/* 0x800EE62C */
void Glyde_NinoRoof_Init(Actor *self)
{
    SceneActorData *motion;
    motion = SCENE_ACTOR_DATA(self);
    if (AttachEntityModelDefault(self) == 0) {
        RemoveActor(self);
        return;
    }
    self->animation = g_glydeNinoRoofAnimations[self->variant];
    self->previousAnimation = ANIMATION_NONE;
    self->maxLife = 1;
    self->life = 1;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    *(uint32_t *)&self->pitchSpeed = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->collisionShape = &g_glydeNinoRoofCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->parts[17].display |= PART_HIDDEN;
    self->parts[4].display &= ~PART_HIDDEN;
    ZeroWordRange(motion, &self->data.words[7]);
    InitializeDualMotionTrack(motion, g_glydeNinoRoofEyeAnimations, g_glydeNinoRoofMouthAnimations);
    SetEyeAnimation(motion, 0, 0);
    SetMouthAnimation(motion, 0, 0);
    if (self->variant == 2) {
        SetEyeAnimation(motion, 1, 0);
        SetMouthAnimation(motion, 3, 0);
    }
    ENTITY_START_STATE(self, 1);
}

/* 0x800EE81C */
void Glyde_NinoRoof_Variant1_TalkAndSwapPart(Actor *self)
{
    int cueTime = g_eventSceneCueTime;
    SceneActorData *track;
    track = SCENE_ACTOR_DATA(self);
    switch (cueTime) {
        case 15:
            self->animation = 2;
            SetEyeAnimation(track, 0, 0);
            SetMouthAnimation(track, 2, 0);
            break;
        case 390:
            self->animation = 3;
        case 70:
        case 140:
        case 470:
            SetMouthAnimation(track, 2, 0);
            break;
        case 60:
        case 130:
        case 250:
        case 440:
        case 570:
            SetMouthAnimation(track, 0, 0);
            break;
    }
    if ((((GlydeAnimationFrame *)&self->animation)->word & GLYDE_ANIMATION_FRAME_MASK) ==
        GLYDE_ANIMATION_FRAME(3, 28)) {
        self->parts[4].display |= PART_HIDDEN;
        self->parts[17].display &= ~PART_HIDDEN;
    }
}

/* 0x800EE760 */
void Glyde_NinoRoof_RunVariant(Actor *self)
{
    ENTITY_HANDLER(self, g_glydeNinoRoofVariants, variant)(self);
}

/* 0x800EE500 */
void UpdateGlyde_NinoRoof(Actor *self)
{
    ShortVector shadowCenter;
    struct FaceMotion *motion = (struct FaceMotion *)&self->data;

    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_glydeNinoRoofStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        AdvanceFaceAnimation(self, motion);
        if (self->animation == self->previousAnimation) {
            StepPrimaryAnimation(self);
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
        }
        if (self->variant == 2) {
            shadowCenter.x = self->position.components.x.parts.units;
            shadowCenter.y = self->position.components.y.parts.units;
            shadowCenter.z = self->position.components.z.parts.units;
            AddShadowAt((EntityBody *)self, &shadowCenter.x, 64, 128, 0);
        }
    }
}

/* 0x800F1C44 */
void Glyde_FlyingShipDock_TalkOnCueTimes(Actor *self)
{
    int cueTime = g_eventSceneCueTime;
    SceneActorData *track;
    track = SCENE_ACTOR_DATA(self);
    switch (cueTime) {
        case 15:
            self->animation = 1;
            SetEyeAnimation(track, 0, 0);
            SetMouthAnimation(track, 1, 0);
            return;
        case 112:
            self->animation = 2;
            SetEyeAnimation(track, 1, 0);
            SetMouthAnimation(track, 2, 0);
            return;
        case 100:
        case 175:
            SetMouthAnimation(track, 0, 0);
            break;
    }
}

/* 0x800F1A34 */
void UpdateGlyde_FlyingShipDock(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    struct FaceMotion *motion = (struct FaceMotion *)&self->data;
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_glydeFlyingShipDockStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        AdvanceFaceAnimation(self, motion);
        if (self->animation == self->previousAnimation) {
            StepPrimaryAnimation(self);
            return;
        }
        SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
    }
}

/* 0x800F1C08 */
void Glyde_FlyingShipDock_RunVariant(Actor *self)
{
    ENTITY_HANDLER(self, g_glydeFlyingShipDockVariants, variant)(self);
}

/* 0x800F1B24 */
void Glyde_FlyingShipDock_Init(Actor *self)
{
    uint8_t oldFlags;
    SceneActorData *motion = SCENE_ACTOR_DATA(self);
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->previousAnimation = ANIMATION_NONE;
    self->maxLife = 1;
    self->life = 1;
    oldFlags = self->flags;
    self->animation = 0;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    *(uint32_t *)&self->pitchSpeed = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->collisionShape = &g_dataAndGlydeCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->flags = oldFlags | ENTITY_VISIBLE;
    ZeroWordRange(motion, &self->data.words[7]);
    InitializeDualMotionTrack(motion, g_glydeFlyingShipDockEyeAnimations, g_glydeFlyingShipDockMouthAnimations);
    SetEyeAnimation(motion, 0, 0);
    SetMouthAnimation(motion, 0, 0);
    ENTITY_START_STATE(self, 1);
}

/* 0x80107740 */
ActorFunc g_glydeNinoRoofStates[2] = {
    Glyde_NinoRoof_Init,
    Glyde_NinoRoof_RunVariant,
};
