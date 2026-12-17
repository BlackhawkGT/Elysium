#include "angles.h"
#include "audio_state.h"
#include "barrell_scene.h"
#include "callbacks_entity.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "jagd_krabbe.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "player.h"
#include "player_position_words.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "scene_data.h"
#include "scene_objects.h"
#include "sera.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "tanks.h"
#include "townsperson.h"
#include "unit_spatial_views.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "entity_shadows.h"
#include "character_functions.h"
#include "scene_entity_functions.h"
#include "event_scene_views.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"

/* 0x800E8660 */
void MegaManKitchenOutfit_RunSceneWithProp(Actor *self, EventScene *scene)
{
    SceneActorData *motion;
    Model *prop;

    motion = SCENE_ACTOR_DATA(self);
    switch (self->state) {
        case 0:
            if (AttachEntityModelDefault(self) == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_megaManKitchenOutfitCollisionShape;
            ZeroWordRange(motion, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 1;
            self->previousAnimation = ANIMATION_NONE;
            self->velocity.z = -40;
            self->acceleration.z = 0;
            motion->motionCueIndicesData.animation.animationFrame = 0;
            InitializeDualMotionTrack(motion, g_megaManKitchenOutfitEyeAnimations,
                                      g_megaManKitchenOutfitMouthAnimations);
            SetEyeAnimation(motion, 0, 0);
            SetMouthAnimation(motion, 0, 0);
            motion->shadowWidth = 48;
            motion->motionCueIndicesData.animation.animationFlags |= SCENE_ACTOR_DRAW_SHADOW;
            motion->shadowDepth = 352;
            motion->shadowXData.shadow.shadowSize = 0;
            *(signed char *)&self->parts[4].display |= PART_HIDDEN;
            self->parts[17].display &= ~PART_HIDDEN;
            *(signed char *)&self->parts[7].display |= PART_HIDDEN;
            self->parts[18].display &= ~PART_HIDDEN;
            break;
        case 1:
            switch (self->step) {
                case 0:
                    switch (scene->cueTime) {
                        case 71:
                            self->animation = 9;
                            self->velocity.z = 0;
                            motion->motionCueIndicesData.animation.animationFrame = 0;
                            SetEyeAnimation(motion, 1, 0);
                            SetMouthAnimation(motion, 1, 0);
                            break;
                        case 91:
                            SetEyeAnimation(motion, 2, 0);
                            break;
                        case 101:
                            SetEyeAnimation(motion, 3, 0);
                            SetMouthAnimation(motion, 0, 0);
                            break;
                        case 121:
                            self->animation = 10;
                            motion->motionCueIndicesData.animation.animationFrame = 0;
                            break;
                        case 151:
                            self->animation = 13;
                            motion->motionCueIndicesData.animation.animationFrame = 0;
                            self->acceleration.z = -8;
                            break;
                        case 155:
                            self->acceleration.z = 0;
                            break;
                        case 161:
                            SetEyeAnimation(motion, 4, 0);
                            SetMouthAnimation(motion, 2, 0);
                            self->step++;
                            break;
                    }
                    break;
                case 1:
                    if ((signed char)self->animationStatus & ANIMATION_FINISHED) {
                        self->animation = 1;
                        self->step++;
                        motion->motionCueIndicesData.animation.animationFrame = 0;
                    }
                    break;
                case 2:
                    if (scene->cueTime == 181) {
                        self->animation = 15;
                        self->step++;
                        self->velocity.z = 0;
                        motion->motionCueIndicesData.animation.animationFrame = 0;
                    }
                    break;
                case 3:
                    if ((signed char)self->animationStatus & ANIMATION_FINISHED) {
                        self->animation = 2;
                        self->step++;
                        motion->motionCueIndicesData.animation.animationFrame = 0;
                    }
                    break;
                case 4:
                    if ((signed char)self->animationPose == 32) {
                        self->parts[4].display &= ~PART_HIDDEN;
                        self->parts[17].display |= PART_HIDDEN;
                        prop = CreateStageModel();
                        if (prop != 0) {
                            prop->type = 1;
                            prop->variant = 2;
                            prop->flags |= (ENTITY_ACTIVE | ENTITY_VISIBLE);
                            prop->spawnFlags |= SPAWN_STAGE_TYPE;
                            prop->position.components.x.parts.units = -208;
                            prop->position.components.y.parts.units = -48;
                            prop->position.components.z.parts.units = -112;
                            prop->subtype = 0;
                            prop->statsRow = 0;
                            prop->spawn.spawnSettings = 0;
                            prop->rotation.pitch = 0;
                            prop->rotation.heading = 0;
                            prop->rotation.roll = 0;
                            prop->previousPosition = prop->position.coordinates;
                            SAVE_PREVIOUS_FACING(prop);
                        }
                    }
                    if ((signed char)self->animationPose == 43) {
                        self->parts[7].display &= ~PART_HIDDEN;
                        self->parts[18].display |= PART_HIDDEN;
                        prop = CreateStageModel();
                        if (prop != 0) {
                            prop->type = 1;
                            prop->variant = 3;
                            prop->flags |= (ENTITY_ACTIVE | ENTITY_VISIBLE);
                            prop->spawnFlags |= SPAWN_STAGE_TYPE;
                            prop->position.components.x.parts.units = -235;
                            prop->position.components.y.parts.units = -48;
                            prop->position.components.z.parts.units = -148;
                            prop->subtype = 0;
                            prop->statsRow = 0;
                            prop->spawn.spawnSettings = 0;
                            prop->rotation.pitch = 0;
                            prop->rotation.heading = ANGLE_90;
                            prop->rotation.roll = 0;
                            prop->previousPosition = prop->position.coordinates;
                            SAVE_PREVIOUS_FACING(prop);
                        }
                    }
                    if ((signed char)self->animationStatus & ANIMATION_FINISHED) {
                        self->animation = 14;
                        self->step++;
                        motion->motionCueIndicesData.animation.animationFrame = 0;
                    }
                    break;
                case 5:
                    if ((signed char)self->animationStatus & ANIMATION_FINISHED) {
                        self->animation = 16;
                        self->step++;
                        self->velocity.z = -40;
                        motion->motionCueIndicesData.animation.animationFrame = 0;
                        motion->motionCueIndicesData.animation.sceneTimerData.sceneTimer = 0;
                    }
                    break;
                case 6:
                    if (motion->motionCueIndicesData.animation.sceneTimerData.sceneTimer < 20) {
                        self->rotation.heading += 14;
                    } else if (motion->motionCueIndicesData.animation.sceneTimerData.sceneTimer >= 71) {
                        self->rotation.heading -= 14;
                    }
                    motion->motionCueIndicesData.animation.sceneTimerData.sceneTimer++;
                    if (scene->cueTime == 301) {
                        FIObjectPlaced(self); /* frame interpolation */
                        self->position.components.x.parts.units = -72;
                        self->position.components.z.parts.units = -43;
                        self->step++;
                        self->rotation.heading = ANGLE_180;
                        self->previousAnimation = ANIMATION_NONE;
                        motion->motionCueIndicesData.animation.animationFrame = 19;
                        motion->motionCueIndicesData.animation.sceneTimerData.sceneTimer = 0;
                    }
                    break;
                case 7:
                    if (scene->cue == 2) {
                        switch (scene->cueTime) {
                            case 322:
                                self->animation = 23;
                                motion->motionCueIndicesData.animation.animationFrame = 0;
                                break;
                            case 331:
                                self->animation = 3;
                                motion->motionCueIndicesData.animation.animationFrame = 0;
                                self->velocity.z = 0;
                                break;
                            case 371:
                                self->animation = 11;
                                motion->motionCueIndicesData.animation.animationFrame = 0;
                                SetMouthAnimation(motion, 3, 0);
                                FIObjectPlaced(self); /* frame interpolation */
                                self->position.components.z.parts.units = 16;
                                break;
                            case 487:
                                SetMouthAnimation(motion, 2, 0);
                                break;
                            case 511:
                                self->animation = 4;
                                motion->motionCueIndicesData.animation.animationFrame = 0;
                                FIObjectPlaced(self); /* frame interpolation */
                                self->position.components.z.parts.units = 40;
                                break;
                            case 531:
                                self->animation = 5;
                                motion->motionCueIndicesData.animation.animationFrame = 0;
                                break;
                            case 551:
                                self->animation = 6;
                                motion->motionCueIndicesData.animation.animationFrame = 0;
                                SetEyeAnimation(motion, 5, 0);
                                SetMouthAnimation(motion, 4, 0);
                                break;
                            case 591:
                                SetMouthAnimation(motion, 2, 0);
                                break;
                        }
                    } else {
                        self->state = 2;
                        self->step = 0;
                    }
                    break;
            }
            break;
        case 2:
            if (scene->cue == 4) {
                switch (scene->cueTime) {
                    case 1:
                        self->animation = 7;
                        motion->motionCueIndicesData.animation.animationFrame = 0;
                        SetEyeAnimation(motion, 4, 0);
                        SetMouthAnimation(motion, 2, 0);
                        break;
                    case 41:
                        SetEyeAnimation(motion, 6, 0);
                        break;
                    case 51:
                        SetMouthAnimation(motion, 5, 0);
                        break;
                    case 181:
                        SetMouthAnimation(motion, 2, 0);
                        break;
                }
            } else if (scene->cue == 6) {
                SetMouthAnimation(motion, 2, 0);
                self->state = 3;
                self->step = 0;
            }
            break;
        case 3:
            switch (scene->cueTime) {
                case 61:
                    self->animation = 8;
                    motion->motionCueIndicesData.animation.animationFrame = 0;
                    self->position.components.z.parts.units += 16;
                    FIObjectPlaced(self); /* frame interpolation */
                    self->position.components.x.parts.units = -320;
                    self->rotation.heading = 3712;
                    SetEyeAnimation(motion, 7, 0);
                    SetMouthAnimation(motion, 0, 0);
                    break;
                case 191:
                    SetEyeAnimation(motion, 8, 0);
                    break;
            }
            break;
    }
    if (self->acceleration.z != 0) {
        self->velocity.z += self->acceleration.z;
    }
    if (self->velocity.z != 0) {
        MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
    }
}

/* 0x800E8EA4 */
void MegaManKitchenOutfit_RunScene(Actor *self, EventScene *scene)
{
    SceneActorData *motion;

    motion = SCENE_ACTOR_DATA(self);
    switch (self->state) {
        case 0:
            if (AttachEntityModelDefault(self) == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_megaManKitchenOutfitCollisionShape;
            ZeroWordRange(motion, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 19;
            self->previousAnimation = ANIMATION_NONE;
            motion->motionCueIndicesData.animation.animationFrame = 0;
            self->velocity.z = 0;
            InitializeDualMotionTrack(motion, g_megaManKitchenOutfitEyeAnimations,
                                      g_megaManKitchenOutfitMouthAnimations);
            SetEyeAnimation(motion, 0, 0);
            SetMouthAnimation(motion, 0, 0);
            self->parts[4].display &= ~PART_HIDDEN;
            *(signed char *)&self->parts[17].display |= PART_HIDDEN;
            self->parts[7].display &= ~PART_HIDDEN;
            *(signed char *)&self->parts[18].display |= PART_HIDDEN;
            break;
        case 1:
            if (scene->cue == 0) {
                switch (scene->cueTime) {
                    case 121:
                        self->animation = 20;
                        motion->motionCueIndicesData.animation.animationFrame = 0;
                        SetEyeAnimation(motion, 9, 0);
                        SetMouthAnimation(motion, 1, 0);
                        break;
                    case 181:
                        self->animation = 21;
                        motion->motionCueIndicesData.animation.animationFrame = 0;
                        SetEyeAnimation(motion, 10, 0);
                        SetMouthAnimation(motion, 16, 0);
                        break;
                    case 351:
                        self->animation = 17;
                        motion->motionCueIndicesData.animation.animationFrame = 0;
                        SetEyeAnimation(motion, 11, 0);
                        SetMouthAnimation(motion, 17, 0);
                        break;
                    case 421:
                        self->animation = 18;
                        motion->motionCueIndicesData.animation.animationFrame = 0;
                        SetEyeAnimation(motion, 4, 0);
                        SetMouthAnimation(motion, 18, 0);
                        break;
                    case 521:
                        SetMouthAnimation(motion, 19, 0);
                        break;
                    case 591:
                        SetEyeAnimation(motion, 4, 0);
                        SetMouthAnimation(motion, 18, 0);
                        break;
                    case 671:
                        SetMouthAnimation(motion, 19, 0);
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
                        self->animation = 24;
                        motion->motionCueIndicesData.animation.animationFrame = 0;
                        SetEyeAnimation(motion, 0, 0);
                        SetMouthAnimation(motion, 20, 0);
                        break;
                    case 30:
                        SetEyeAnimation(motion, 12, 0);
                        break;
                    case 61:
                        self->animation = 25;
                        motion->motionCueIndicesData.animation.animationFrame = 0;
                        self->velocity.z = 0;
                        SetEyeAnimation(motion, 0, 0);
                        SetMouthAnimation(motion, 20, 0);
                        break;
                    case 171:
                        self->animation = 22;
                        motion->motionCueIndicesData.animation.animationFrame = 0;
                        SetEyeAnimation(motion, 5, 0);
                        SetMouthAnimation(motion, 21, 0);
                        break;
                    case 181:
                        SetEyeAnimation(motion, 13, 0);
                        SetMouthAnimation(motion, 22, 0);
                        break;
                }
            } else if (scene->cue == 2) {
                ENTITY_START_STATE(self, 3);
            }
            break;
        case 3:
            break;
    }
    if (self->velocity.z != 0) {
        MoveEntityLocal((struct EntityBody *)self, 0, 0, self->velocity.z);
    }
}

extern ActorSceneFunc g_megaManKitchenOutfitVariants[];

/* 0x800E84B4 */
void UpdateMegaManKitchenOutfit(Actor *self)
{
    unsigned int animation;
    int frame;
    int floorHeight;
    ShortVector shadowCenter;
    SceneActorData *motion = (SceneActorData *)&self->data;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_megaManKitchenOutfitVariants[self->variant](self, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if ((motion->motionCueIndicesData.animation.animationFlags & SCENE_ACTOR_ON_FLOOR) != 0) {
            floorHeight = GetEntityFloorHeight(self);
            self->position.components.y.parts.units = floorHeight;
        }
        AdvanceFaceAnimation(self, &motion->faceData.face);
        if (self->animation != self->previousAnimation ||
            (motion->motionCueIndicesData.animation.animationFlags &
             (SCENE_ACTOR_HOLD_ANIMATION | SCENE_ACTOR_HOLD_FRAME)) != 0) {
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
