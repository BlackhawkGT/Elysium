#include "angles.h"
#include "callbacks_entity.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "roll_flutter_scenes.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "player.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_views.h"
#include "stage_spawn_record_views.h"
#include "tanks.h"
#include "townsperson.h"
#include "wrapped_weapon_updates.h"
#include "entity_shadows.h"
#include "character_functions.h"
#include "effects_small.h"
#include "scene_entity_functions.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "event_scene_views.h"
#include "barrell_scene.h"
#include "entity_animation_functions.h"

/* 0x800E9EE4 */
void Roll_OpeningFlutterScene_RunSceneFromAnimation0(Actor *self, EventScene *scene)
{
    uint8_t *motion = self->data.bytes;
    switch (self->state) {
        case 0:
            if (AttachEntityModelDefault(self) == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_rollOpeningFlutterSceneCollisionShape;
            ZeroWordRange(&self->data, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 0;
            self->previousAnimation = ANIMATION_NONE;
            InitializeDualMotionTrack(motion, g_rollOpeningFlutterSceneEyeAnimations,
                                      g_rollOpeningFlutterSceneMouthAnimations);
            SetEyeAnimation(motion, 0, 0);
            SetMouthAnimation(motion, 0, 0);
            break;
        case 1:
            if (scene->cue == 1) {
            } else if (scene->cue == 2) {
                self->state = 2;
                self->step = 0;
            }
            break;
        case 2:
            if (scene->cue == 3) {
                if (scene->cueTime == 1) {
                    self->animation = 1;
                }
            } else if (scene->cue == 4) {
                self->state = 3;
                self->step = 0;
            }
            break;
        case 3:
            if (scene->cue == 5) {
                switch (scene->cueTime) {
                    case 1:
                        SetEyeAnimation(motion, 1, 0);
                        SetMouthAnimation(motion, 1, 0);
                        break;
                    case 31:
                        self->animation = 2;
                        break;
                    case 81:
                        self->animation = 3;
                        break;
                    case 91:
                        SetEyeAnimation(motion, 2, 0);
                        SetMouthAnimation(motion, 1, 0);
                        break;
                    case 151:
                        self->animation = 4;
                        SetMouthAnimation(motion, 2, 0);
                        break;
                    case 191:
                        SetMouthAnimation(motion, 1, 0);
                        break;
                    case 211:
                        SetEyeAnimation(motion, 3, 0);
                        break;
                }
            } else if (scene->cue == 6) {
                self->state = 4;
                self->step = 0;
            }
            break;
        case 4:
            switch (scene->cueTime) {
                case 61:
                    self->animation = 5;
                    FIObjectPlaced(self); /* frame interpolation */
                    self->position.components.x.parts.units = -152;
                    self->position.components.y.parts.units = 0;
                    self->position.components.z.parts.units = -112;
                    self->rotation.heading = ANGLE_90;
                    self->parts[6].display |= PART_HIDDEN;
                    self->parts[19].display &= ~PART_HIDDEN;
                    SetEyeAnimation(motion, 4, 0);
                    SetMouthAnimation(motion, 1, 0);
                    break;
                case 111:
                    SetEyeAnimation(motion, 5, 0);
                    break;
            }
            break;
    }
}

/* 0x800EA1A0 */
void Roll_OpeningFlutterScene_RunSceneFromAnimation6(Actor *self, EventScene *scene)
{
    SceneActorData *track;

    track = SCENE_ACTOR_DATA(self);
    switch (self->state) {
        case 0:
            if (AttachEntityModelDefault(self) == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_rollOpeningFlutterSceneCollisionShape;
            ZeroWordRange(track, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 6;
            self->previousAnimation = ANIMATION_NONE;
            track->motionCueIndicesData.animation.animationFrame = 0;
            self->velocity.z = 0;
            InitializeDualMotionTrack(track, g_rollOpeningFlutterSceneEyeAnimations,
                                      g_rollOpeningFlutterSceneMouthAnimations);
            SetEyeAnimation(track, 0, 0);
            SetMouthAnimation(track, 2, 0);
            break;
        case 1:
            if (scene->cue == 0) {
                switch (scene->cueTime) {
                    case 81:
                        self->animation = 7;
                        track->motionCueIndicesData.animation.animationFrame = 0;
                        SetMouthAnimation(track, 3, 0);
                        break;
                    case 121:
                        SetMouthAnimation(track, 2, 0);
                        break;
                    case 167:
                        SetEyeAnimation(track, 6, 0);
                        break;
                    case 171:
                        self->animation = 8;
                        track->motionCueIndicesData.animation.animationFrame = 0;
                        break;
                    case 179:
                        SetMouthAnimation(track, 5, 0);
                        break;
                    case 221:
                        SetMouthAnimation(track, 6, 0);
                        break;
                    case 241:
                        SetMouthAnimation(track, 5, 0);
                        break;
                    case 331:
                        SetMouthAnimation(track, 6, 0);
                        break;
                    case 391:
                        self->animation = 9;
                        track->motionCueIndicesData.animation.animationFrame = 0;
                        SetEyeAnimation(track, 8, 0);
                        SetMouthAnimation(track, 6, 0);
                        break;
                    case 551:
                        self->animation = 10;
                        track->motionCueIndicesData.animation.animationFrame = 0;
                        SetEyeAnimation(track, 9, 0);
                        SetMouthAnimation(track, 7, 0);
                        break;
                    case 741:
                        SetEyeAnimation(track, 10, 0);
                        SetMouthAnimation(track, 7, 0);
                        break;
                    case 831:
                        self->animation = 11;
                        track->motionCueIndicesData.animation.animationFrame = 0;
                        SetEyeAnimation(track, 11, 0);
                        SetMouthAnimation(track, 8, 0);
                        break;
                    case 851:
                        SetMouthAnimation(track, 13, 0);
                        break;
                }
            } else if (scene->cue == 1) {
                ENTITY_START_STATE(self, 2);
            }
            break;
        case 2:
            if (scene->cue == 1) {
                switch (scene->cueTime) {
                    case 1:
                        self->animation = 12;
                        track->motionCueIndicesData.animation.animationFrame = 0;
                        SetEyeAnimation(track, 10, 0);
                        SetMouthAnimation(track, 12, 0);
                        break;
                    case 31:
                        SetMouthAnimation(track, 11, 0);
                        break;
                    case 61:
                        self->animation = 13;
                        track->motionCueIndicesData.animation.animationFrame = 0;
                        SetEyeAnimation(track, 13, 0);
                        SetMouthAnimation(track, 9, 0);
                        break;
                    case 71:
                        self->animation = 14;
                        track->motionCueIndicesData.animation.animationFrame = 0;
                        self->velocity.z = -128;
                        SetEyeAnimation(track, 13, 0);
                        SetMouthAnimation(track, 10, 0);
                        break;
                    case 201:
                        self->velocity.z = 0;
                        break;
                }
            }
            break;
    }
    if (self->velocity.z != 0) {
        MovePositionAtHeading(&self->position.coordinates, 0, 0, 0, self->velocity.z);
    }
}

/* 0x800E87E4 */
void UpdateRoll_FlutterRooms(Actor *self)
{
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_rollFlutterRoomsStates[self->state](self);
    if ((self->flags & ENTITY_VISIBLE) != 0) {
        if (self->animation == self->previousAnimation) {
            AdvancePrimaryAnimationFrame(self);
        } else {
            SetPrimaryAnimationFrame(self, self->animation, 0);
        }
        UpdateAnimationRootTransform(self);
    }
}

/* 0x800E88D0 */
void Roll_FlutterRooms_Init(Actor *self)
{
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->previousAnimation = ANIMATION_NONE;
    self->flags |= ENTITY_VISIBLE;
    self->animation = 0;
    self->collisionShape = &g_rollFlutterRoomsCollisionShape;
    self->extraCollisionShapes = g_rollFlutterRoomsExtraCollisionShapes;
    self->extraCollisionShapeCount = 1;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    self->state = 1;
}

extern ActorSceneFunc g_rollOpeningPart2Variants[];

/* 0x800E9D38 */
void UpdateRoll_OpeningPart2(Actor *self)
{
    unsigned int animation;
    int frame;
    ShortVector shadowCenter;
    SceneActorData *motion = SCENE_ACTOR_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_rollOpeningPart2Variants[self->variant](self, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if ((motion->motionCueIndicesData.animation.animationFlags & SCENE_ACTOR_ON_FLOOR) != 0) {
            self->position.components.y.parts.units = GetEntityFloorHeight(self);
        }
        AdvanceFaceAnimation(self, &motion->faceData.face);
        if ((self->animation != self->previousAnimation) ||
            ((motion->motionCueIndicesData.animation.animationFlags &
              (SCENE_ACTOR_HOLD_ANIMATION | SCENE_ACTOR_HOLD_FRAME)) != 0)) {
            animation = self->animation;
            if ((motion->motionCueIndicesData.animation.animationFlags & SCENE_ACTOR_HOLD_ANIMATION) != 0) {
                frame = motion->heldFrame;
            } else {
                frame = motion->motionCueIndicesData.animation.animationFrame;
            }
            SetPrimaryAnimationFrameAndUpdate(self, animation, frame);
        } else {
            StepPrimaryAnimation(self);
        }
        if ((motion->motionCueIndicesData.animation.animationFlags & SCENE_ACTOR_DRAW_SHADOW) != 0) {
            shadowCenter.x =
                self->position.components.x.parts.units + (short)(signed char)motion->shadowXData.shadow.shadowX;
            shadowCenter.y =
                self->position.components.y.parts.units + (short)(signed char)motion->shadowXData.shadow.shadowY;
            shadowCenter.z =
                self->position.components.z.parts.units + (short)(signed char)motion->shadowXData.shadow.shadowZ;
            AddShadowAt((struct EntityBody *)self, &shadowCenter.x, motion->shadowWidth, motion->shadowDepth,
                        motion->shadowXData.shadow.shadowSize);
        }
    }
}
