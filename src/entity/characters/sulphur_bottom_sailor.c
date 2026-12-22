#include "barrell_scene.h"
#include "callbacks_entity.h"
#include "collision_shape.h"
#include "common_unit_work.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_shadows.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "jagd_krabbe.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "opening_character_calls.h"
#include "player.h"
#include "player_position_words.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "scene_data.h"
#include "scene_entity_functions.h"
#include "scene_objects.h"
#include "sera.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "sukaritt.h"
#include "sulphur_bottom_sailor_motion.h"
#include "sulphur_bottom_sailor_scene.h"
#include "sulphur_bottom_sailor_states.h"
#include "tanks.h"
#include "townsperson.h"
#include "unit_spatial_views.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "zimmerman_glyde_gun.h"

/* 0x800E9410 */
void SulphurBottomSailor_InitWithAnimationFromVariant(Actor *self)
{
    int attached;
    SceneActorData *motion = SCENE_ACTOR_DATA(self);
    if (self->state == 0) {
        attached = AttachEntityModelDefault(self);
        if (attached == 0) {
            RemoveActor(self);
            return;
        }
        self->collisionShape = &g_sulphurBottomSailorOpeningPart2CollisionShape;
        ZeroWordRange(&self->data, &self->data.words[7]);
        ENTITY_START_STATE(self, 1);
        self->animation = self->spawn.settings.spawnSetting;
        self->previousAnimation = ANIMATION_NONE;
        motion->motionCueIndicesData.animation.animationFrame = 0;
    }
}

/* 0x800E91EC */
void SulphurBottomSailor_SceneWalkAnimation3(Actor *self, SceneActorAnimationData *motion, EventScene *scene)
{
    motion->animationFlags &= ~SCENE_ACTOR_HOLD_ANIMATION;
    switch (scene->actorTimeData.actor.actorCue) {
        case 1:
            if (scene->actorTimeData.actor.actorTime == 0) {
                self->animation = 3;
                self->velocity.z = 78;
            }
            break;
        default:
            motion->animationFlags |= SCENE_ACTOR_HOLD_ANIMATION;
            break;
    }
    if (self->velocity.z != 0) {
        MoveEntityLocal((EntityBody *)self, 0, 0, -(int)self->velocity.z);
    }
}

/* 0x800E9264 */
void SulphurBottomSailor_SceneAnimation4(Actor *self, SceneActorAnimationData *motion, EventScene *unusedScene)
{
    motion->animationFlags &= ~SCENE_ACTOR_HOLD_ANIMATION;
    if (self->step == 0) {
        self->animation = 4;
        self->step++;
    }
}

/* 0x800E8F70 */
void UpdateSulphurBottomSailor_OpeningPart1(Actor *self)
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
        self->collisionShape = &g_sulphurBottomSailorOpeningPart1CollisionShape;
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
        self->position.components.y.parts.units = GetEntityFloorHeight((EntityBody *)self);
        ENTITY_START_STATE(self, 1);
    }
    g_sulphurBottomSailorOpeningPart1States[(signed char)self->spawn.settings.spawnSetting](self, motion,
                                                                                            &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, motion->animationFrame);
        } else if ((motion->animationFlags & SCENE_ACTOR_HOLD_ANIMATION) != 0) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, (signed char)motion->heldFrame);
        } else {
            StepPrimaryAnimation(self);
        }
        AddShadow((EntityBody *)self, 48, 352, 0);
    }
}

/* 0x800E9498 */
void SulphurBottomSailor_InitAndWalk(Actor *self, EventScene *scene)
{
    int attached;
    SceneActorData *motion = SCENE_ACTOR_DATA(self);
    switch (self->state) {
        case 0:
            attached = AttachEntityModelDefault(self);
            if (attached == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_sulphurBottomSailorOpeningPart2CollisionShape;
            ZeroWordRange(&self->data, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 1;
            self->previousAnimation = ANIMATION_NONE;
            motion->motionCueIndicesData.animation.animationFrame = 0;
            self->velocity.z = 0;
        case 1:
            if (scene->cue == 6) {
                switch (scene->cueTime) {
                    case 1:
                        self->animation = 1;
                        motion->motionCueIndicesData.animation.animationFrame = 0;
                        motion->motionCueIndicesData.animation.animationFlags |= SCENE_ACTOR_HOLD_FRAME;
                        self->position.components.x.parts.units = -144;
                        self->position.components.y.parts.units = -256;
                        self->position.components.z.parts.units = 1820;
                        self->rotation.heading = 424;
                        break;
                    case 43:
                        motion->motionCueIndicesData.animation.animationFlags &= ~SCENE_ACTOR_HOLD_FRAME;
                        break;
                    case 65:
                        self->velocity.z = -78;
                        break;
                    case 115:
                        self->animation = 2;
                        motion->motionCueIndicesData.animation.animationFrame = 0;
                }
            }
            break;
    }
    if (self->velocity.z != 0) {
        MoveEntityLocal((EntityBody *)self, 0, 0, (int)self->velocity.z);
    }
}

/* 0x800E9938 */
void SulphurBottomSailor_InitAnimation5(Actor *self, EventScene *scene)
{
    int attached;
    SceneActorData *motion = SCENE_ACTOR_DATA(self);
    switch (self->state) {
        case 0:
            attached = AttachEntityModelDefault(self);
            if (attached == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_sulphurBottomSailorOpeningPart2CollisionShape;
            ZeroWordRange(motion, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 5;
            self->previousAnimation = ANIMATION_NONE;
            motion->motionCueIndicesData.animation.animationFrame = 0;
            motion->motionCueIndicesData.animation.animationFlags |= SCENE_ACTOR_HOLD_FRAME;
            break;
        case 1:
            if (scene->cue == 0xe && scene->cueTime == 20) {
                motion->motionCueIndicesData.animation.animationFlags &= ~SCENE_ACTOR_HOLD_FRAME;
                return;
            }
            break;
    }
}

/* 0x800E9A10 */
void SulphurBottomSailor_InitAnimation6(Actor *self, EventScene *scene)
{
    int attached;
    SceneActorData *motion = SCENE_ACTOR_DATA(self);
    switch (self->state) {
        case 0:
            attached = AttachEntityModelDefault(self);
            if (attached == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_sulphurBottomSailorOpeningPart2CollisionShape;
            ZeroWordRange(motion, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 6;
            self->previousAnimation = ANIMATION_NONE;
            motion->motionCueIndicesData.animation.animationFrame = 0;
            motion->motionCueIndicesData.animation.animationFlags |= SCENE_ACTOR_HOLD_FRAME;
            break;
        case 1:
            if (scene->cue == 0xe && scene->cueTime == 50) {
                motion->motionCueIndicesData.animation.animationFlags &= ~SCENE_ACTOR_HOLD_FRAME;
                return;
            }
            break;
    }
}

/* 0x800E86CC */
void SulphurBottomSailor_InitSecondScript(Actor *self, EventScene *scene)
{
    int attached;
    SceneActorData *motion = SCENE_ACTOR_DATA(self);
    switch (self->state) {
        case 0:
            attached = AttachEntityModelDefault(self);
            if (attached == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_sulphurBottomSailorSecondCollisionShape;
            ZeroWordRange(motion, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 0;
            self->previousAnimation = ANIMATION_NONE;
            self->velocity.z = 0;
            self->velocity.y = 0;
            self->velocity.x = 0;
            self->acceleration.z = 0;
            self->acceleration.y = 0;
            self->acceleration.x = 0;
            motion->motionCueIndicesData.animation.animationFrame = 0;
            break;
        case 1:
            if (scene->cue == 1 && scene->cueTime == 61) {
                self->animation = 1;
                motion->motionCueIndicesData.animation.animationFrame = 0;
                return;
            }
            break;
    }
}

/* 0x800E9130 */
void SulphurBottomSailor_SceneAnimation1(Actor *self, SceneActorAnimationData *motion, EventScene *scene)
{
    motion->animationFlags &= ~SCENE_ACTOR_HOLD_ANIMATION;
    if (scene->actorTimeData.actor.actorCue == 0) {
        if (scene->actorTimeData.actor.actorTime == 0) {
            self->animation = 1;
        }
    } else {
        motion->animationFlags |= SCENE_ACTOR_HOLD_ANIMATION;
    }
}

/* 0x800E9610 */
void SulphurBottomSailor_InitAnimation3WithUnit(Actor *self, EventScene *scene)
{
    Unit *unit;
    int attached;
    SceneActorData *motion = SCENE_ACTOR_DATA(self);
    switch (self->state) {
        case 0:
            attached = AttachEntityModelDefault(self);
            if (attached == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_sulphurBottomSailorOpeningPart2CollisionShape;
            ZeroWordRange(motion, &self->data.words[7]);
            ENTITY_START_STATE(self, 1);
            self->animation = 3;
            self->previousAnimation = ANIMATION_NONE;
            motion->motionCueIndicesData.animation.animationFrame = 0;
            motion->motionCueIndicesData.animation.animationFlags |= SCENE_ACTOR_HOLD_FRAME;
            self->velocity.z = 0;
            self->velocity.y = 0;
            self->velocity.x = 0;
            break;
        case 1:
            if (scene->cueTime == 41) {
                self->state = 2;
                motion->motionCueIndicesData.animation.animationFlags &= ~SCENE_ACTOR_HOLD_FRAME;
                return;
            }
            break;
        case 2:
            if ((signed char)self->animationPose == 38) {
                ENTITY_START_STATE(self, 2);
                unit = CreateStageUnit();
                if (unit != 0) {
                    unit->flags = ENTITY_ACTIVE | ENTITY_VISIBLE;
                    unit->type = 0xf;
                    unit->spawnFlags |= SPAWN_LATE_UPDATE;
                    unit->variant = 2;
                    unit->position.x = self->position.components.x.parts.units;
                    unit->position.y = self->position.components.y.parts.units;
                    unit->position.z = self->position.components.z.parts.units;
                    MoveShortPositionAtHeading(&unit->position.x, (int)self->rotation.heading, -741, -2664, -2016);
                    unit->extra.color = 0x18;
                    unit->spawn.settings.spawnSetting = 0;
                    *(signed char *)&unit->spawn.settings.spawnSetting2 = -0x80;
                    *(signed char *)&unit->spawn.settings.spawnSetting3 = -1;
                    unit->spawn.settings.spawnSetting4 = 0;
                    return;
                }
            }
            break;
    }
}

/* 0x800E9174 */
void SulphurBottomSailor_SceneWalkAnimation2(Actor *self, SceneActorAnimationData *motion, EventScene *scene)
{
    motion->animationFlags &= ~SCENE_ACTOR_HOLD_ANIMATION;
    if (scene->actorTimeData.actor.actorCue == 0) {
        if (scene->actorTimeData.actor.actorTime == 0) {
            self->animation = 2;
            self->velocity.z = 78;
        }
    } else {
        motion->animationFlags |= SCENE_ACTOR_HOLD_ANIMATION;
    }
    if (self->velocity.z != 0) {
        MoveEntityLocal((EntityBody *)self, 0, 0, -(int)self->velocity.z);
    }
}

/* 0x800E97AC */
void SulphurBottomSailor_InitAnimation4WithUnit(Actor *self, EventScene *scene)
{
    int attached;
    Unit *unit;
    SceneActorData *motion = SCENE_ACTOR_DATA(self);
    switch (self->state) {
        case 0:
            attached = AttachEntityModelDefault(self);
            if (attached == 0) {
                RemoveActor(self);
                return;
            }
            self->collisionShape = &g_sulphurBottomSailorOpeningPart2CollisionShape;
            ZeroWordRange(motion, &self->data.words[7]);
            self->animation = 4;
            self->previousAnimation = ANIMATION_NONE;
            ENTITY_START_STATE(self, 1);
            motion->motionCueIndicesData.animation.animationFrame = 0;
            self->velocity.x = 0;
            self->velocity.y = 0;
            self->velocity.z = -275;
            unit = CreateStageUnit();
            if (unit != 0) {
                unit->flags = ENTITY_ACTIVE | ENTITY_VISIBLE;
                unit->type = 0xf;
                unit->spawnFlags |= SPAWN_LATE_UPDATE;
                unit->variant = 2;
                unit->position.x = self->position.components.x.parts.units;
                unit->position.y = self->position.components.y.parts.units;
                unit->position.z = self->position.components.z.parts.units;
                MoveShortPositionAtHeading(&unit->position.x, (int)self->rotation.heading, -741, -2664, -2128);
                unit->extra.color = 0x18;
                unit->spawn.settings.spawnSetting = self->index;
                *(signed char *)&unit->spawn.settings.spawnSetting2 = -0x80;
                *(signed char *)&unit->spawn.settings.spawnSetting3 = -1;
                unit->spawn.settings.spawnSetting4 = 0;
            }
            break;
        case 1:
            if (scene->cue == 8 && scene->cueTime == 81) {
                self->animation = 7;
                motion->motionCueIndicesData.animation.animationFrame = 0;
                self->velocity.z = 0;
                ENTITY_START_STATE(self, 2);
            }
            break;
        case 2:
            break;
    }
    if (self->velocity.z != 0) {
        MoveEntityLocal((EntityBody *)self, 0, 0, (int)self->velocity.z);
    }
}

/* 0x800E83F0 */
void SulphurBottomSailor_AfterForbiddenIsland_Init(Actor *self)
{
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    ZeroWordRange(&self->data, &self->data.words[7]);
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
    self->scale.z = 512;
    self->scale.y = 512;
    self->scale.x = 512;
    ENTITY_START_STATE(self, 1);
    SulphurBottomSailor_AfterForbiddenIsland_RunSceneStep(self);
}

/* 0x800E8494 */
void SulphurBottomSailor_AfterForbiddenIsland_RunSceneStep(Actor *self)
{
    g_sulphurBottomSailorAfterForbiddenIslandSceneSteps[self->variant][g_eventSceneStep](self);
    if (self->animation == self->previousAnimation) {
        StepPrimaryAnimation(self);
        return;
    }
    SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation, 0);
}

/* 0x800E857C */
void SulphurBottomSailor_SceneAnimation2To3(Actor *self)
{
    switch (g_eventSceneFrame) {
        case 0:
            self->animation = 2;
            break;
        case 120:
            self->animation = 3;
            break;
    }
    StepSulphurBottomSailorMotionScript(g_sulphurBottomSailorPrimaryCues, g_sulphurBottomSailorSecondaryCues);
}

/* 0x800E85D0 */
void SulphurBottomSailor_SceneAnimation0To1(Actor *self)
{
    switch (g_eventSceneFrame) {
        case 0:
            self->animation = 0;
            break;
        case 90:
            self->animation = 1;
            break;
    }
    StepSulphurBottomSailorMotionScript(g_sulphurBottomSailorPrimaryCues, g_sulphurBottomSailorSecondaryCues);
}

/* 0x800E9270 */
void UpdateSulphurBottomSailor_OpeningPart2_Stage03(Actor *self)
{
    EventScene *scene = &g_eventScene;
    SceneActorData *motion = SCENE_ACTOR_DATA(self);
    int frame;
    int floorHeight;
    short shadowCenter[3];
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_sulphurBottomSailorOpeningPart2Variants[self->variant](self, scene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if ((motion->motionCueIndicesData.animation.animationFlags & SCENE_ACTOR_ON_FLOOR) != 0) {
            floorHeight = GetEntityFloorHeight((EntityBody *)self);
            self->position.components.y.parts.units = floorHeight;
        }
        if ((self->animation != self->previousAnimation) ||
            ((motion->motionCueIndicesData.animation.animationFlags &
              (SCENE_ACTOR_HOLD_ANIMATION | SCENE_ACTOR_HOLD_FRAME)) != 0)) {
            uint32_t animation = self->animation;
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
            shadowCenter[0] =
                self->position.components.x.parts.units + (short)(signed char)motion->shadowXData.key.primaryKey;
            shadowCenter[1] =
                self->position.components.y.parts.units + (short)(signed char)motion->shadowXData.key.secondaryKey;
            shadowCenter[2] =
                self->position.components.z.parts.units + (short)(signed char)motion->shadowXData.key.cuePlayed;
            AddShadowAt((EntityBody *)self, shadowCenter, motion->shadowWidth, motion->shadowDepth,
                        (short)(signed char)motion->shadowXData.shadow.shadowSize);
        }
    }
}

/* 0x800F10E4 */
CollisionShape g_sulphurBottomSailorOpeningPart1CollisionShape = { -32, 32, -160, 0, -32, 32 };

/* 0x800F5AB4 */
CollisionShape g_sulphurBottomSailorOpeningPart2CollisionShape = { -32, 32, -160, 0, -32, 32 };

/* 0x800F38C8 */
FaceCue g_sulphurBottomSailorPrimaryCues[2] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F38D0 */
FaceCue g_sulphurBottomSailorSecondaryCues[2] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { FACE_CUES_END, 0, 0 },
};

extern ActorFunc g_sulphurBottomSailorAfterForbiddenIslandStates[];

/* 0x800E834C */
void UpdateSulphurBottomSailor_AfterForbiddenIsland(Actor *self)
{
    g_sulphurBottomSailorMotionTrack = SCENE_ACTOR_DATA(self);
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_sulphurBottomSailorAfterForbiddenIslandStates[self->state](self);
}

extern ActorSceneFunc g_sulphurBottomSailorSulphurBottomSceneVariants[];

/* 0x800E8534 */
void UpdateSulphurBottomSailor_SulphurBottomScene(Actor *self)
{
    EventScene *scene = &g_eventScene;
    SceneActorData *motion = SCENE_ACTOR_DATA(self);
    int floorHeight;
    short shadowCenter[3];
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_sulphurBottomSailorSulphurBottomSceneVariants[self->variant](self, scene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if ((motion->motionCueIndicesData.animation.animationFlags & SCENE_ACTOR_ON_FLOOR) != 0) {
            floorHeight = GetEntityFloorHeight((EntityBody *)self);
            self->position.components.y.parts.units = floorHeight;
        }
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation,
                                              motion->motionCueIndicesData.animation.animationFrame);
        } else if ((motion->motionCueIndicesData.animation.animationFlags &
                    (SCENE_ACTOR_HOLD_ANIMATION | SCENE_ACTOR_HOLD_FRAME)) != 0) {
            ProcessPrimaryAnimationFrame(self);
            UpdateAnimationRootTransform(self);
        } else {
            StepPrimaryAnimation(self);
        }
        if ((motion->motionCueIndicesData.animation.animationFlags & SCENE_ACTOR_DRAW_SHADOW) != 0) {
            shadowCenter[0] =
                self->position.components.x.parts.units + (short)(signed char)motion->shadowXData.key.primaryKey;
            shadowCenter[1] =
                self->position.components.y.parts.units + (short)(signed char)motion->shadowXData.key.secondaryKey;
            shadowCenter[2] =
                self->position.components.z.parts.units + (short)(signed char)motion->shadowXData.key.cuePlayed;
            AddShadowAt((EntityBody *)self, shadowCenter, motion->shadowWidth, motion->shadowDepth,
                        (short)(signed char)motion->shadowXData.shadow.shadowSize);
        }
    }
}
