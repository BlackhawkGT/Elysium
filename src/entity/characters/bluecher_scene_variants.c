#include "actor_part_flags.h"
#include "angles.h"
#include "callbacks_entity.h"
#include "collision_shape.h"
#include "common_unit_work.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_animation_functions.h"
#include "entity_shadows.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "jagd_krabbe.h"
#include "menu_data.h"
#include "opening_character_calls.h"
#include "player.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "scene_entity_functions.h"
#include "sera.h"
#include "stage_data.h"
#include "stage_spawn_record_views.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "tanks.h"
#include "townsperson.h"
#include "weapon_functions.h"
#include "wrapped_weapon_updates.h"

/* 0x800E7EA4 */
void Bluecher_SulphurBottomScene_Variant3(Actor *self, EventScene *scene)
{
    SceneActorData *data = SCENE_ACTOR_DATA(self);
    int attached;
    switch (self->state) {
        case 0:
            attached = AttachEntityModelDefault(self);
            if (attached == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_bluecherSulphurBottomSceneCollisionShape;
            ZeroWordRange(data, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 9;
            self->previousAnimation = ANIMATION_NONE;
            self->velocity.z = 0;
            self->velocity.y = 0;
            self->velocity.x = 0;
            self->acceleration.z = 0;
            self->acceleration.y = 0;
            self->acceleration.x = 0;
            data->motionCueIndicesData.animation.animationFrame = 0;
            InitializeDualMotionTrack(data, g_bluecherSulphurBottomSceneEyeAnimations,
                                      g_bluecherSulphurBottomSceneMouthAnimations);
            HoldEyes(self, data, 0);
            HoldMouth(self, data, 0);
            self->parts[4].display &= ~PART_HIDDEN;
            *(signed char *)&self->parts[16].display |= PART_HIDDEN;
            self->parts[7].display &= ~PART_HIDDEN;
            *(signed char *)&self->parts[15].display |= PART_HIDDEN;
        case 1:
            if (scene->cueTime == 351) {
                self->animation = 10;
                data->motionCueIndicesData.animation.animationFrame = 0;
            }
            break;
    }
}

/* 0x800E7A8C */
void Bluecher_OpeningPart2_Variant1(Actor *self, EventScene *scene)
{
    int attached;
    SceneActorData *data = SCENE_ACTOR_DATA(self);
    switch (self->state) {
        case 0:
            attached = AttachEntityModelDefault(self);
            if (attached == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_bluecherOpeningPart2CollisionShape;
            ZeroWordRange(data, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 9;
            self->previousAnimation = ANIMATION_NONE;
            data->motionCueIndicesData.animation.animationFrame = 0;
            data->motionCueIndicesData.animation.animationFlags |= SCENE_ACTOR_HOLD_FRAME;
            InitializeDualMotionTrack(data, g_bluecherOpeningPart2EyeAnimations, g_bluecherOpeningPart2MouthAnimations);
            SetEyeAnimation(data, 0, 0);
            SetMouthAnimation(data, 0, 0);
            self->parts[4].display &= ~PART_HIDDEN;
            *(signed char *)&self->parts[16].display |= PART_HIDDEN;
            self->parts[7].display &= ~PART_HIDDEN;
            *(signed char *)&self->parts[15].display |= PART_HIDDEN;
            break;
        case 1:
            if (scene->cue == 6) {
                switch (scene->cueTime) {
                    case 21:
                        self->animation = 9;
                        self->previousAnimation = ANIMATION_NONE;
                        data->motionCueIndicesData.animation.animationFrame = 0;
                        data->motionCueIndicesData.animation.animationFlags &= ~SCENE_ACTOR_HOLD_FRAME;
                        self->parts[4].display |= PART_HIDDEN;
                        self->parts[16].display &= ~PART_HIDDEN;
                        SetEyeAnimation(data, 4, 0);
                        return;
                    case 41:
                        SetMouthAnimation(data, 2, 0);
                        return;
                    case 71:
                        SetMouthAnimation(data, 0, 0);
                        return;
                }
            } else if (scene->cue == 7) {
                ENTITY_START_STATE(self, 1);
            }
            break;
        case 2:
            if (scene->cue == 8) {
                switch (scene->cueTime) {
                    case 1:
                        self->rotation.heading = -384;
                        break;
                }
            }
            break;
    }
}

/* 0x800E76A0 */
void Bluecher_OpeningPart2_Variant0(Actor *self, EventScene *scene)
{
    SceneActorData *data = SCENE_ACTOR_DATA(self);
    int attached;
    switch (self->state) {
        case 0:
            attached = AttachEntityModelDefault(self);
            if (attached == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_bluecherOpeningPart2CollisionShape;
            ZeroWordRange(data, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 0;
            self->previousAnimation = ANIMATION_NONE;
            data->motionCueIndicesData.animation.animationFrame = 0;
            InitializeDualMotionTrack(data, g_bluecherOpeningPart2EyeAnimations, g_bluecherOpeningPart2MouthAnimations);
            SetEyeAnimation(data, 0, 0);
            SetMouthAnimation(data, 0, 0);
            self->parts[4].display &= ~PART_HIDDEN;
            *(signed char *)&self->parts[16].display |= PART_HIDDEN;
            self->parts[7].display &= ~PART_HIDDEN;
            *(signed char *)&self->parts[15].display |= PART_HIDDEN;
            break;
        case 1:
            switch (scene->cueTime) {
                case 2:
                    self->animation = 1;
                    data->motionCueIndicesData.animation.animationFrame = 0;
                    SetMouthAnimation(data, 2, 0);
                    break;
                case 71:
                    SetMouthAnimation(data, 0, 0);
                    break;
                case 101:
                    self->animation = 2;
                    data->motionCueIndicesData.animation.animationFrame = 0;
                    SetMouthAnimation(data, 2, 0);
                    break;
                case 221:
                    SetMouthAnimation(data, 0, 0);
                    break;
                case 231:
                    self->animation = 3;
                    data->motionCueIndicesData.animation.animationFrame = 0;
                    SetMouthAnimation(data, 2, 0);
                    break;
                case 311:
                    SetMouthAnimation(data, 0, 0);
                    break;
                case 471:
                    self->animation = 4;
                    data->motionCueIndicesData.animation.animationFrame = 0;
                    SetEyeAnimation(data, 1, 0);
                    SetMouthAnimation(data, 1, 0);
                    break;
                case 516:
                    self->animation = 5;
                    data->motionCueIndicesData.animation.animationFrame = 0;
                    self->parts[7].display |= PART_HIDDEN;
                    self->parts[15].display &= ~PART_HIDDEN;
                    break;
                case 531:
                    SetMouthAnimation(data, 2, 0);
                    break;
                case 532:
                    SetEyeAnimation(data, 7, 0);
                    self->parts[4].display |= PART_HIDDEN;
                    self->parts[16].display &= ~PART_HIDDEN;
                    break;
                case 591:
                    SetMouthAnimation(data, 0, 0);
                    break;
                case 621:
                    SetMouthAnimation(data, 2, 0);
                    break;
                case 701:
                    SetMouthAnimation(data, 0, 0);
                    self->state = 2;
                    break;
            }
            break;
        case 2:
            if (scene->cue == 1) {
                switch (scene->cueTime) {
                    case 1:
                        self->animation = 6;
                        data->motionCueIndicesData.animation.animationFrame = 0;
                        data->motionCueIndicesData.animation.animationFlags |= SCENE_ACTOR_HOLD_FRAME;
                        self->parts[4].display &= ~PART_HIDDEN;
                        self->parts[16].display |= PART_HIDDEN;
                        self->state = 3;
                        break;
                }
            }
            break;
        case 3:
            if (scene->cue == 2) {
                switch (scene->cueTime) {
                    case 191:
                        self->animation = 6;
                        self->previousAnimation = ANIMATION_NONE;
                        data->motionCueIndicesData.animation.animationFrame = 0;
                        data->motionCueIndicesData.animation.animationFlags &= ~SCENE_ACTOR_HOLD_FRAME;
                        break;
                    case 581:
                        self->animation = 7;
                        data->motionCueIndicesData.animation.animationFrame = 0;
                        break;
                    case 661:
                        self->animation = 8;
                        data->motionCueIndicesData.animation.animationFrame = 0;
                        break;
                }
            }
            break;
    }
}

/* 0x800E7AC4 */
void Bluecher_SulphurBottomScene_Variant1(Actor *self, EventScene *scene)
{
    SceneActorData *data = SCENE_ACTOR_DATA(self);
    int attached;
    switch (self->state) {
        case 0:
            attached = AttachEntityModelDefault(self);
            if (attached == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_bluecherSulphurBottomSceneCollisionShape;
            ZeroWordRange(data, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 5;
            self->previousAnimation = ANIMATION_NONE;
            data->motionCueIndicesData.animation.animationFrame = 0;
            self->velocity.z = 0;
            self->velocity.y = 0;
            self->velocity.x = 0;
            self->acceleration.z = 0;
            self->acceleration.y = 0;
            self->acceleration.x = 0;
            InitializeDualMotionTrack(data, g_bluecherSulphurBottomSceneEyeAnimations,
                                      g_bluecherSulphurBottomSceneMouthAnimations);
            HoldEyes(self, data, 0);
            HoldMouth(self, data, 0);
            self->parts[4].display &= ~PART_HIDDEN;
            *(signed char *)&self->parts[16].display |= PART_HIDDEN;
            self->parts[7].display &= ~PART_HIDDEN;
            *(signed char *)&self->parts[15].display |= PART_HIDDEN;
            break;
        case 1:
            switch (scene->cue) {
                case 8:
                    break;
                case 9:
                    ENTITY_START_STATE(self, 2);
                    break;
            }
            break;
        case 2:
            switch (scene->cue) {
                case 9:
                    break;
                case 10:
                    ENTITY_START_STATE(self, 3);
                    break;
            }
            break;
        case 3:
            if (scene->cue == 10) {
                switch (scene->cueTime) {
                    case 91:
                        SetMouthAnimation(data, 0, 0);
                        break;
                    case 141:
                        self->animation = 6;
                        data->motionCueIndicesData.animation.animationFrame = 0;
                        SetMouthAnimation(data, 0, 0);
                        break;
                    case 121:
                        HoldMouth(self, data, 0);
                        break;
                    case 181:
                        HoldMouth(self, data, 0);
                        break;
                }
            }
            break;
    }
}

/* 0x800E7CEC */
void Bluecher_SulphurBottomScene_Variant2(Actor *self, EventScene *scene)
{
    SceneActorData *data;
    int attached;
    data = SCENE_ACTOR_DATA(self);
    switch (self->state) {
        case 0:
            attached = AttachEntityModelDefault(self);
            if (attached == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_bluecherSulphurBottomSceneCollisionShape;
            ZeroWordRange(data, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 7;
            self->previousAnimation = ANIMATION_NONE;
            self->velocity.z = 0;
            self->velocity.y = 0;
            self->velocity.x = 0;
            self->acceleration.z = 0;
            self->acceleration.y = 0;
            self->acceleration.x = 0;
            data->motionCueIndicesData.animation.animationFrame = 0;
            InitializeDualMotionTrack(data, g_bluecherSulphurBottomSceneEyeAnimations,
                                      g_bluecherSulphurBottomSceneMouthAnimations);
            HoldEyes(self, data, 0);
            HoldMouth(self, data, 0);
            self->parts[4].display &= ~PART_HIDDEN;
            *(signed char *)&self->parts[16].display |= PART_HIDDEN;
            self->parts[7].display &= ~PART_HIDDEN;
            *(signed char *)&self->parts[15].display |= PART_HIDDEN;
        case 1:
            if (scene->cue == 3) {
                switch (scene->cueTime) {
                    case 1:
                        HoldMouth(self, data, 3);
                        break;
                    case 61:
                        self->animation = 8;
                        data->motionCueIndicesData.animation.animationFrame = 0;
                        SetMouthAnimation(data, 0, 0);
                        break;
                    case 91:
                        HoldMouth(self, data, 0);
                        break;
                }
            }
            break;
    }
}

/* 0x800F5340 */
CollisionShape g_bluecherSulphurBottomSceneCollisionShape = { -32, 32, -160, 0, -32, 32 };

/* 0x800F57A4 */
CollisionShape g_bluecherOpeningPart2CollisionShape = { -32, 32, -160, 0, -32, 32 };

/* 0x800E7764 */
void Bluecher_SulphurBottomScene_Variant0(Actor *self, EventScene *scene)
{
    SceneActorData *data = SCENE_ACTOR_DATA(self);
    switch (self->state) {
        case 0:
            if (AttachEntityModelDefault(self) == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_bluecherSulphurBottomSceneCollisionShape;
            ZeroWordRange(data, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 0;
            self->previousAnimation = ANIMATION_NONE;
            self->velocity.z = 0;
            self->velocity.y = 0;
            self->velocity.x = 0;
            self->acceleration.z = 0;
            self->acceleration.y = 0;
            self->acceleration.x = 0;
            data->motionCueIndicesData.animation.animationFrame = 0;
            InitializeDualMotionTrack(data, g_bluecherSulphurBottomSceneEyeAnimations,
                                      g_bluecherSulphurBottomSceneMouthAnimations);
            HoldEyes(self, data, 0);
            HoldMouth(self, data, 0);
            self->parts[4].display &= ~PART_HIDDEN;
            ACTOR_PART_DATA(self->parts[16])->signedFlags.display |= PART_HIDDEN;
            self->parts[7].display &= ~PART_HIDDEN;
            ACTOR_PART_DATA(self->parts[15])->signedFlags.display |= PART_HIDDEN;
            return;
        case 1:
            if (scene->cue == 1) {
                switch (scene->cueTime) {
                    case 41:
                        self->rotation.heading = 0;
                        return;
                    case 181:
                        self->animation = 1;
                        data->motionCueIndicesData.animation.animationFrame = 0;
                        return;
                    case 161:
                        break;
                    /* Only 161 is certain. The four below need one value from 163 to 180 and three above 181;
                       these are evenly spaced picks that compile the same here. */
                    case 176:
                        break;
                    case 192:
                        break;
                    case 208:
                        break;
                    case 224:
                        break;
                }
            } else {
                ENTITY_START_STATE(self, 2);
            }
            return;
        case 2:
            if (scene->cue == 2) {
                switch (scene->cueTime) {
                    case 1:
                        self->animation = 2;
                        data->motionCueIndicesData.animation.animationFrame = 0;
                        self->rotation.heading = ANGLE_180;
                        return;
                    case 101:
                        HoldMouth(self, data, 2);
                        return;
                    case 121:
                        HoldMouth(self, data, 0);
                        return;
                    case 131:
                        SetMouthAnimation(data, 0, 0);
                        return;
                    case 139:
                        HoldMouth(self, data, 0);
                        return;
                    case 181:
                        SetMouthAnimation(data, 0, 0);
                        return;
                    case 211:
                        HoldMouth(self, data, 0);
                        return;
                    case 401:
                        self->animation = 3;
                        data->motionCueIndicesData.animation.animationFrame = 0;
                        SetEyeAnimation(data, 1, 0);
                        SetMouthAnimation(data, 0, 0);
                        return;
                    case 421:
                        HoldMouth(self, data, 0);
                        return;
                }
            } else {
                ENTITY_START_STATE(self, 3);
            }
            return;
        case 3:
            if (scene->cue == 3) {
                switch (scene->cueTime) {
                    case 1:
                        self->animation = 4;
                        data->motionCueIndicesData.animation.animationFrame = 0;
                        SetMouthAnimation(data, 0, 0);
                        return;
                    case 21:
                        HoldMouth(self, data, 0);
                        return;
                    case 51:
                        SetEyeAnimation(data, 2, 0);
                        SetMouthAnimation(data, 0, 0);
                        return;
                    case 91:
                        HoldMouth(self, data, 0);
                        return;
                    case 181:
                        SetMouthAnimation(data, 0, 0);
                        return;
                    case 232:
                        HoldMouth(self, data, 0);
                        return;
                }
            }
            return;
    }
}

extern ActorFunc g_bluecherAfterForbiddenIslandStates[];

/* 0x800E72F0 */
void UpdateBluecher_AfterForbiddenIsland(Actor *self)
{
    g_bluecherMotion = SCENE_ACTOR_DATA(self);
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_bluecherAfterForbiddenIslandStates[self->state](self);
}

extern ActorSceneFunc g_bluecherSulphurBottomSceneVariants[];

/* 0x800E75C0 */
void UpdateBluecher_SulphurBottomScene(Actor *self)
{
    uint16_t entityFloorHeight;
    ShortVector shadowCenter;

    SceneActorData *motion = SCENE_ACTOR_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_bluecherSulphurBottomSceneVariants[(uint32_t)self->variant](self, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if ((motion->motionCueIndicesData.animation.animationFlags & 4) != 0) {
            entityFloorHeight = GetEntityFloorHeight(self);
            self->position.components.y.parts.units = entityFloorHeight;
        }
        AdvanceFaceAnimation(self, &motion->faceData.face);
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation,
                                              motion->motionCueIndicesData.animation.animationFrame);
        } else {
            if ((motion->motionCueIndicesData.animation.animationFlags &
                 (SCENE_ACTOR_HOLD_ANIMATION | SCENE_ACTOR_HOLD_FRAME)) != 0) {
                ProcessPrimaryAnimationFrame(self);
                UpdateAnimationRootTransform(self);
            } else {
                StepPrimaryAnimation(self);
            }
        }
        if ((motion->motionCueIndicesData.animation.animationFlags & 2) != 0) {
            shadowCenter.x =
                self->position.components.x.parts.units + (short)(signed char)motion->shadowXData.shadow.shadowX;
            shadowCenter.y =
                self->position.components.y.parts.units + (short)(signed char)motion->shadowXData.shadow.shadowY;
            shadowCenter.z =
                self->position.components.z.parts.units + (short)(signed char)motion->shadowXData.shadow.shadowZ;
            AddShadowAt((struct EntityBody *)self, &shadowCenter.x, motion->shadowWidth, motion->shadowDepth,
                        (short)(signed char)(motion->shadowXData.shadow.shadowSize));
        }
    }
}
