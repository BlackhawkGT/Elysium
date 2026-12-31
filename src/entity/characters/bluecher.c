#include "angles.h"
#include "barrell_scene.h"
#include "bluecher_scenes.h"
#include "callbacks_entity.h"
#include "character_functions.h"
#include "common_unit_work.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_animation_functions.h"
#include "entity_shadows.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "face_animation.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "jagd_krabbe.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "object_functions.h"
#include "player.h"
#include "player_position_words.h"
#include "player_record.h"
#include "player_views.h"
#include "render_data.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "scene_entity_functions.h"
#include "scene_objects.h"
#include "scene_spawn_helpers.h"
#include "sera.h"
#include "stage_data.h"
#include "stage_spawn_record_views.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "tanks.h"
#include "townsperson.h"
#include "tron_opening_scenes.h"
#include "tron_story.h"
#include "unit_spatial_views.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "wrapped_weapon_updates.h"

/* 0x800E77D0 */
void Bluecher_SceneWalkAnimation15To16(Actor *self)
{
    if (g_eventSceneFrame == 0) {
        g_bluecherMotion->motionCueIndicesData.motionCueIndicesPair = 0;
        self->phase = 0;
        self->velocity.z = -51;
        self->animation = 15;
        g_bluecherMotion->motionCueIndicesData.animation.sceneTimerData.steps.sceneStep = 20;
    }
    if (self->phase == 0 && g_eventSceneFrame >= 121 && self->animationFrame == 20) {
        self->velocity.z = 0;
        self->animation = 16;
        self->phase = 1;
    }
    MoveEntityLocal((EntityBody *)self, 0, 0, self->velocity.z);
    Bluecher_AdvanceMotionScript(g_bluecherSceneWalkAnimation15To16EyeCues,
                                 g_bluecherSceneWalkAnimation15To16MouthCues);
}

/* 0x800E8ACC */
void Bluecher_SulphurBottom_StepInAndTalk(Actor *self, EventScene *scene)
{
    SceneActorData *motion = SCENE_ACTOR_DATA(self);
    switch (self->step) {
        case 0:
            if (scene->cueTime == 20) {
                motion->shadowXData.key.cuePlayed = 1;
                SetEyeAnimation(motion, 4, 0);
                self->step = 1;
            }
            break;
        case 1:
            if ((scene->cue == 2) && (scene->cueTime == 1)) {
                FIObjectPlaced(self); /* frame interpolation */
                self->position.components.x.parts.units = 512;
                self->position.components.z.parts.units = 224;
                self->rotation.heading = 768;
                self->step = 2;
                return;
            }
            break;
        case 2:
            if (scene->cue == 3) {
                switch (scene->cueTime) {
                    case 1:
                        self->animation = 9;
                        SetEyeAnimation(motion, 5, 0);
                        SetMouthAnimation(motion, 4, 0);
                        motion->shadowXData.key.cuePlayed = 1;
                        return;
                    case 5:
                        SetMouthAnimation(motion, 5, 0);
                        return;
                    case 36:
                        SetMouthAnimation(motion, 6, 0);
                        return;
                }
            }
            break;
    }
}

/* 0x800E766C */
void Bluecher_SceneAnimation8To9(Actor *self)
{
    switch (g_eventSceneFrame) {
        case 0:
            g_bluecherMotion->motionCueIndicesData.motionCueIndicesPair = 0;
            self->animation = 8;
            break;
        case 310:
            self->animation = 9;
            break;
    }
    Bluecher_AdvanceMotionScript(g_bluecherSceneAnimation8To9EyeCues, g_bluecherSceneAnimation8To9MouthCues);
}

/* 0x800E76D0 */
void Bluecher_SceneAnimation10To11(Actor *self)
{
    switch (g_eventSceneFrame) {
        case 0:
            g_bluecherMotion->motionCueIndicesData.motionCueIndicesPair = 0;
            self->animation = 10;
            break;
        case 75:
            self->animation = 11;
            break;
    }
    Bluecher_AdvanceMotionScript(g_bluecherSceneAnimation10To11EyeCues, g_bluecherSceneAnimation10To11MouthCues);
}

/* 0x800E8A88 */
void Bluecher_SulphurBottom_TalkOnCues(Actor *self, EventScene *scene)
{
    SceneActorData *data = SCENE_ACTOR_DATA(self);
    if (scene->cueTime == 82) {
        data->shadowXData.key.cuePlayed = 1;
    }
    AdvanceMotionTrackCues(self, g_bluecherSulphurBottomTalkEyeCues, g_bluecherSulphurBottomTalkMouthCues);
}

/* 0x800E88FC */
void Bluecher_SulphurBottom_WalkInAndTalk(Actor *self, EventScene *scene)
{
    SceneActorData *data = SCENE_ACTOR_DATA(self);
    switch (self->step) {
        case 0:
            if (scene->cueTime == 148) {
                data->shadowXData.key.cuePlayed = 1;
                self->step = 1;
            }
            break;
        case 1:
            if (scene->cue != 1) {
                return;
            }
            if (scene->cueTime == 1) {
                FIObjectPlaced(self); /* frame interpolation */
                self->position.components.x.parts.units = 544;
                self->position.components.z.parts.units = 128;
                self->rotation.heading = ANGLE_90;
                self->animation = 2;
                self->step = 2;
            }
            break;
        case 2:
            MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, 0, -80);
            if (scene->cueTime == 40) {
                self->animation = 3;
                self->step = 3;
            }
            break;
        case 3:
            MovePositionAtHeading(&self->position.coordinates, self->rotation.heading, 0, 0, -40);
            if (scene->cueTime == 56) {
                self->step = 4;
            }
            break;
        case 4:
            switch (scene->cueTime) {
                case 448:
                    self->animation = 4;
                    break;
                case 573:
                    self->animation = 5;
                    break;
                case 1088:
                    self->animation = 6;
                    break;
            }
    }
    if (scene->cue == 1) {
        AdvanceMotionTrackCues(self, g_bluecherSulphurBottomWalkInEyeCues, g_bluecherSulphurBottomWalkInMouthCues);
    }
}

/* 0x800E788C */
void Bluecher_SceneAnimation0To2(Actor *self)
{
    switch (g_eventSceneFrame) {
        case 0:
            g_bluecherMotion->motionCueIndicesData.motionCueIndicesPair = 0;
            self->animation = 0;
            break;
        case 286:
            self->animation = 1;
            break;
        case 470:
            self->animation = 2;
            break;
    }
    Bluecher_AdvanceMotionScript(g_bluecherSceneAnimation0To2EyeCues, g_bluecherSceneAnimation0To2MouthCues);
}

/* 0x800E7CB0 */
void Bluecher_OpeningPart2_Variant2(Actor *self, EventScene *scene)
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
            self->animation = 10;
            self->previousAnimation = ANIMATION_NONE;
            data->motionCueIndicesData.animation.animationFrame = 0;
            data->motionCueIndicesData.animation.animationFlags |= SCENE_ACTOR_HOLD_FRAME;
            InitializeDualMotionTrack(data, g_bluecherOpeningPart2EyeAnimations, g_bluecherOpeningPart2MouthAnimations);
            SetEyeAnimation(data, 5, 0);
            SetMouthAnimation(data, 0, 0);
            self->parts[4].display &= ~PART_HIDDEN;
            *(signed char *)&self->parts[16].display |= PART_HIDDEN;
            self->parts[7].display &= ~PART_HIDDEN;
            *(signed char *)&self->parts[15].display |= PART_HIDDEN;
            break;
        case 1:
            if (scene->cue == 16 && scene->cueTime == 61) {
                data->motionCueIndicesData.animation.animationFlags &= ~SCENE_ACTOR_HOLD_FRAME;
                return;
            }
            break;
    }
}

/* 0x800E7AD4 */
void Bluecher_InitWithDualMotion(Actor *self, EventScene *scene)
{
    SceneActorData *motion;
    int attached;
    motion = SCENE_ACTOR_DATA(self);
    if (self->state == 0) {
        attached = AttachEntityModelDefault(self);
        if (attached == 0) {
            RemoveActor(self);
            return;
        }
        self->collisionShape = &g_bluecherAfterGeetzBattleCollisionShape;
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
        InitializeDualMotionTrack(motion, g_bluecherInitWithDualMotionEyeAnimations,
                                  g_bluecherInitWithDualMotionMouthAnimations);
        HoldEyes(self, motion, 8);
        HoldMouth(self, motion, 8);
    }
    switch (scene->cueTime) {
        /* No action on the first frame of the cue. */
        case 1:
            break;
        case 113:
            self->animation = 1;
            motion->motionCueIndicesData.animation.animationFrame = 0;
            return;
        case 1201:
        case 1501:
            SetEyeAnimation(motion, 0, 0);
            return;
        case 1671:
            self->animation = 2;
            motion->motionCueIndicesData.animation.animationFrame = 0;
            SetMouthAnimation(motion, 0, 0);
            return;
        case 1761:
            SetEyeAnimation(motion, 0, 0);
            return;
        case 1791:
            SetMouthAnimation(motion, 0, 0);
            return;
        case 1771:
        case 1831:
            HoldMouth(self, motion, 8);
            return;
        case 1861:
            self->animation = 3;
            motion->motionCueIndicesData.animation.animationFrame = 0;
            HoldEyes(self, motion, 12);
            return;
        case 1981:
        case 2221:
            SetEyeAnimation(motion, 1, 0);
            return;
    }
}

/* 0x800E73F4 */
void UpdateBluecher_OpeningPart1(Actor *self)
{
    SceneActorData *motion;
    int floorHeight;
    int attached;
    motion = SCENE_ACTOR_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    motion->motionCueIndicesData.animation.animationFrame = self->animationPose;
    if (self->state == 0) {
        attached = AttachEntityModelDefault(self);
        if (attached == 0) {
            RemoveActor(self);
            return;
        }
        ZeroWordRange(motion, &self->data.words[7]);
        self->collisionShape = &g_bluecherOpeningPart1CollisionShape;
        self->animation = 0;
        self->previousAnimation = ANIMATION_NONE;
        self->airborne = 0;
        motion->motionCueIndicesData.animation.animationFlags = 0;
        motion->motionCueIndicesData.animation.animationFrame = 0;
        motion->motionCueIndicesData.animation.sceneTimerData.steps.sceneStep = 0;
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
        InitializeDualMotionTrack(motion, g_bluecherOpeningPart1EyeAnimations, g_bluecherOpeningPart1MouthAnimations);
        SetEyeAnimation(motion, 0, 0);
        SetMouthAnimation(motion, 0, 0);
        ENTITY_START_STATE(self, 1);
    }
    g_bluecherOpeningPart1Scenes[(signed char)self->spawn.settings.spawnSetting](self, motion, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        AdvanceFaceAnimation(self, &motion->faceData.face);
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation,
                                              motion->motionCueIndicesData.animation.sceneTimerData.steps.sceneStep);
        } else {
            if ((motion->motionCueIndicesData.animation.animationFlags & SCENE_ACTOR_HOLD_ANIMATION) != 0) {
                SetPrimaryAnimationFrameAndUpdate(self, self->animation,
                                                  (signed char)motion->motionCueIndicesData.animation.animationFrame);
            } else {
                StepPrimaryAnimation(self);
            }
        }
        AddShadow((EntityBody *)self, 48, 352, 0);
    }
}

/* 0x800E7D18 */
void Bluecher_ApplySecondSceneCues(Actor *self, SceneActorData *motion, EventScene *scene)
{
    motion->motionCueIndicesData.animation.animationFlags &= ~SCENE_ACTOR_HOLD_ANIMATION;
    switch (scene->actorTimeData.actor.actorCue) {
        case 1:
            switch (scene->actorTimeData.actor.actorTime) {
                case 0:
                    self->animation = 16;
                    self->velocity.z = 78;
                    break;
                case 80:
                    SetEyeAnimation(motion, 0, 0);
                    SetMouthAnimation(motion, 3, 0);
                    break;
                case 89:
                    SetMouthAnimation(motion, 0, 0);
                    break;
                case 98:
                    SetMouthAnimation(motion, 3, 0);
                    break;
                case 123:
                    SetMouthAnimation(motion, 0, 0);
                    break;
                case 137:
                    SetMouthAnimation(motion, 3, 0);
                    break;
                case 217:
                    SetMouthAnimation(motion, 0, 0);
                    break;
            }
            break;
        case 2:
            if (scene->actorTimeData.actor.actorTime == 0)
                self->animation = 17;
            motion->motionCueIndicesData.animation.animationFlags |= SCENE_ACTOR_HOLD_ANIMATION;
            break;
        case 3:
            switch (scene->actorTimeData.actor.actorTime) {
                case 0:
                    SetEyeAnimation(motion, 0, 0);
                    break;
                case 70:
                    SetEyeAnimation(motion, 0xe, 0);
                    break;
                case 80:
                    self->animation = 17;
                    SetMouthAnimation(motion, 5, 0);
                    break;
                case 134:
                    SetMouthAnimation(motion, 2, 0);
                    break;
                case 144:
                    SetMouthAnimation(motion, 5, 0);
                    break;
                case 189:
                    SetMouthAnimation(motion, 2, 0);
                    break;
                case 330:
                    self->animation = 18;
                    SetEyeAnimation(motion, 9, 0);
                    SetMouthAnimation(motion, 4, 0);
                    break;
            }
            if (scene->actorTimeData.actor.actorTime >= 0 && scene->actorTimeData.actor.actorTime < 80)
                motion->motionCueIndicesData.animation.animationFlags |= SCENE_ACTOR_HOLD_ANIMATION;
            break;
        case 4:
            switch (scene->actorTimeData.actor.actorTime) {
                case 10:
                    self->animation = 19;
                    self->velocity.z = 32;
                    break;
                case 31:
                    self->velocity.z = 0;
                    break;
            }
            break;
        case 5:
            switch (scene->actorTimeData.actor.actorTime) {
                case 15:
                    HoldEyes(self, motion, 1);
                    break;
                case 25:
                    SetEyeAnimation(motion, 0x10, 0);
                    break;
                case 80:
                    SetEyeAnimation(motion, 0, 0);
                    SetMouthAnimation(motion, 1, 0);
                    break;
                case 95:
                    SetMouthAnimation(motion, 0, 0);
                    break;
                case 109:
                    SetEyeAnimation(motion, 0, 0);
                    SetMouthAnimation(motion, 1, 0);
                    break;
                case 139:
                    SetMouthAnimation(motion, 0, 0);
                    break;
                case 160:
                    SetEyeAnimation(motion, 0, 0);
                    SetMouthAnimation(motion, 1, 0);
                    break;
                case 187:
                    SetMouthAnimation(motion, 0, 0);
                    break;
                case 202:
                    SetMouthAnimation(motion, 1, 0);
                    break;
                case 277:
                    SetMouthAnimation(motion, 0, 0);
                    break;
                case 283:
                    SetMouthAnimation(motion, 1, 0);
                    self->animation = 20;
                    break;
                case 318:
                    SetMouthAnimation(motion, 0, 0);
                    break;
            }
            break;
        case 12:
            switch (scene->actorTimeData.actor.actorTime) {
                case 5:
                    self->animation = 21;
                    SetEyeAnimation(motion, 0, 0);
                    SetMouthAnimation(motion, 1, 0);
                    break;
                case 21:
                    SetMouthAnimation(motion, 0, 0);
                    break;
                case 32:
                    SetMouthAnimation(motion, 1, 0);
                    break;
                case 94:
                    SetEyeAnimation(motion, 1, 0);
                    SetMouthAnimation(motion, 0, 0);
                    break;
                case 111:
                    SetMouthAnimation(motion, 1, 0);
                    break;
                case 159:
                    SetMouthAnimation(motion, 0, 0);
                    break;
                case 168:
                    SetMouthAnimation(motion, 1, 0);
                    break;
                case 214:
                    SetMouthAnimation(motion, 0, 0);
                    break;
                case 240:
                    SetEyeAnimation(motion, 3, 0);
                    SetMouthAnimation(motion, 1, 0);
                    break;
                case 250:
                    self->animation = 22;
                    break;
                case 258:
                    SetEyeAnimation(motion, 1, 0);
                    SetMouthAnimation(motion, 0, 0);
                    break;
                case 278:
                    SetMouthAnimation(motion, 1, 0);
                    break;
                case 321:
                    SetMouthAnimation(motion, 0, 0);
                    break;
                case 326:
                    self->animation = 27;
                    break;
            }
            break;
        case 13:
            switch (scene->actorTimeData.actor.actorTime) {
                case 5:
                    SetMouthAnimation(motion, 3, 0);
                    break;
                case 25:
                    SetMouthAnimation(motion, 0, 0);
                    break;
                case 37:
                    SetMouthAnimation(motion, 3, 0);
                    break;
                case 108:
                    SetMouthAnimation(motion, 0, 0);
                    break;
                case 131:
                    SetMouthAnimation(motion, 3, 0);
                    break;
                case 155:
                    SetMouthAnimation(motion, 0, 0);
                    break;
                case 173:
                    SetMouthAnimation(motion, 3, 0);
                    break;
                case 225:
                    SetMouthAnimation(motion, 0, 0);
                    break;
                case 135:
                    self->animation = 23;
                    break;
                case 156:
                    SetEyeAnimation(motion, 0xa, 0);
                    break;
                case 153:
                    self->velocity.x = 18;
                    break;
                case 175:
                    self->velocity.x = 34;
                    break;
                case 230:
                    self->animation = 24;
                    self->velocity.x = 14;
                    break;
                case 263:
                    self->velocity.x = 0;
                    break;
                case 290:
                    SetEyeAnimation(motion, 8, 0);
                    SetMouthAnimation(motion, 1, 0);
                    break;
            }
            break;
        case 14:
            switch (scene->actorTimeData.actor.actorTime) {
                case 2:
                    SetMouthAnimation(motion, 4, 0);
                    break;
                case 10:
                    SetMouthAnimation(motion, 6, 0);
                    self->animation = 25;
                    break;
                case 30:
                    SetMouthAnimation(motion, 4, 0);
                    break;
                case 41:
                    SetMouthAnimation(motion, 6, 0);
                    break;
                case 64:
                    SetMouthAnimation(motion, 4, 0);
                    break;
                case 78:
                    SetMouthAnimation(motion, 6, 0);
                    break;
                case 117:
                    SetMouthAnimation(motion, 4, 0);
                    break;
                case 97:
                    self->animation = 26;
                    break;
            }
            break;
        default:
            motion->motionCueIndicesData.animation.animationFlags |= SCENE_ACTOR_HOLD_ANIMATION;
            break;
    }
    if (self->velocity.x != 0 || self->velocity.z != 0) {
        MoveEntityLocal((EntityBody *)self, -self->velocity.x, 0, -self->velocity.z);
    }
}

/* 0x800E75F4 */
void Bluecher_ApplySceneCues(Actor *self, SceneActorData *motion, EventScene *ev)
{
    motion->motionCueIndicesData.animation.animationFlags &= ~1;
    switch (ev->actorTimeData.actor.actorCue) {
        case 1:
            switch (ev->actorTimeData.actor.actorTime) {
                case 1:
                    self->animation = 1;
                    self->velocity.z = 80;
                    break;
                case 71:
                    self->animation = 2;
                    self->velocity.z = 32;
                    break;
                case 93:
                    self->velocity.z = 0;
                    break;
            }
            break;
        case 2:
            switch (ev->actorTimeData.actor.actorTime) {
                case 0:
                    SetEyeAnimation(motion, 0, 0);
                    SetMouthAnimation(motion, 0, 0);
                    break;
                case 15:
                    SetEyeAnimation(motion, 1, 0);
                    break;
                case 40:
                    self->animation = 3;
                    break;
                case 44:
                    SetEyeAnimation(motion, 1, 0);
                    break;
                case 64:
                    SetMouthAnimation(motion, 1, 0);
                    break;
                case 84:
                    SetMouthAnimation(motion, 0, 0);
                    break;
                case 94:
                    SetMouthAnimation(motion, 1, 0);
                    break;
                case 135:
                    SetMouthAnimation(motion, 0, 0);
                    break;
                case 144:
                    SetEyeAnimation(motion, 3, 0);
                    self->animation = 4;
                    break;
            }
            break;
        case 4:
            switch (ev->actorTimeData.actor.actorTime) {
                case 5:
                    self->animation = 5;
                    break;
                case 10:
                    SetEyeAnimation(motion, 4, 0);
                    break;
                case 40:
                    SetMouthAnimation(motion, 3, 0);
                    break;
                case 81:
                    SetMouthAnimation(motion, 0, 0);
                    break;
                case 101:
                    SetMouthAnimation(motion, 3, 0);
                    break;
                case 141:
                    self->animation = 6;
                    break;
                case 177:
                    SetMouthAnimation(motion, 0, 0);
                    break;
            }
            break;
        case 5:
            break;
        case 7:
            switch (ev->actorTimeData.actor.actorTime) {
                case 200:
                    SetEyeAnimation(motion, 5, 0);
                    SetMouthAnimation(motion, 3, 0);
                    self->animation = 7;
                    break;
                case 239:
                    SetMouthAnimation(motion, 0, 0);
                    break;
                case 274:
                    SetMouthAnimation(motion, 3, 0);
                    break;
                case 339:
                    SetMouthAnimation(motion, 0, 0);
                    break;
                case 367:
                    SetMouthAnimation(motion, 3, 0);
                    break;
                case 386:
                    SetEyeAnimation(motion, 6, 0);
                    self->animation = 8;
                    break;
                case 405:
                    SetMouthAnimation(motion, 0, 0);
                    break;
                case 479:
                    SetEyeAnimation(motion, 3, 0);
                    SetMouthAnimation(motion, 2, 0);
                    self->animation = 9;
                    break;
            }
            break;
        case 8:
            switch (ev->actorTimeData.actor.actorTime) {
                case 5:
                    self->animation = 10;
                    self->velocity.z = 0;
                    break;
                case 12:
                    HoldMouth(self, motion, 2);
                    break;
                case 18:
                    SetMouthAnimation(motion, 1, 0);
                    break;
                case 40:
                    SetEyeAnimation(motion, 7, 0);
                    SetMouthAnimation(motion, 1, 0);
                    break;
                case 47:
                    SetMouthAnimation(motion, 0, 0);
                    break;
                case 54:
                    SetMouthAnimation(motion, 1, 0);
                    break;
                case 78:
                    SetMouthAnimation(motion, 0, 0);
                    self->animation = 11;
                    break;
                case 90:
                    self->velocity.z = -72;
                    break;
                case 103:
                    self->animation = 12;
                    self->rotation.heading = (self->rotation.heading + ANGLE_180) & ANGLE_MASK;
                    self->velocity.z = 76;
                    break;
                case 175:
                    self->animation = 13;
                    self->velocity.z = 29;
                    break;
                case 199:
                    self->velocity.z = 0;
                    break;
                case 255:
                    SetMouthAnimation(motion, 3, 0);
                    break;
                case 275:
                    SetMouthAnimation(motion, 0, 0);
                    break;
                case 284:
                    SetMouthAnimation(motion, 3, 0);
                    break;
                case 324:
                    SetMouthAnimation(motion, 0, 0);
                    break;
            }
            break;
        case 9:
            switch (ev->actorTimeData.actor.actorTime) {
                case 5:
                    SetEyeAnimation(motion, 8, 0);
                    SetMouthAnimation(motion, 1, 0);
                    self->animation = 14;
                    break;
                case 65:
                    SetMouthAnimation(motion, 0, 0);
                    break;
                case 75:
                    SetMouthAnimation(motion, 1, 0);
                    break;
                case 122:
                    SetMouthAnimation(motion, 0, 0);
                    break;
                case 126:
                    SetEyeAnimation(motion, 10, 0);
                    break;
                case 133:
                    SetEyeAnimation(motion, 13, 0);
                    SetMouthAnimation(motion, 4, 0);
                    break;
                case 150:
                    self->animation = 15;
                    self->velocity.z = 32;
                    break;
                case 160:
                    SetEyeAnimation(motion, 1, 0);
                    break;
                case 165:
                    self->velocity.z = 76;
                    break;
                case 179:
                    self->animation = 12;
                    break;
            }
            break;
        default:
            motion->motionCueIndicesData.animation.animationFlags |= SCENE_ACTOR_HOLD_ANIMATION;
            break;
    }
    if (self->velocity.z != 0) {
        MoveEntityLocal((struct EntityBody *)self, 0, 0, -self->velocity.z);
    }
}

/* 0x800E74F4 */
void UpdateBluecher_OpeningPart2(Actor *self)
{
    unsigned int animation;
    int frame;
    int floorHeight;
    ShortVector shadowCenter;
    SceneActorData *motion = SCENE_ACTOR_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_bluecherOpeningPart2Variants[self->variant](self, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if ((motion->motionCueIndicesData.animation.animationFlags & SCENE_ACTOR_ON_FLOOR) != 0) {
            floorHeight = GetEntityFloorHeight(self);
            self->position.components.y.parts.units = floorHeight;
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
            shadowCenter.x = self->position.components.x.parts.units + (short)motion->shadowXData.shadow.shadowX;
            shadowCenter.y = self->position.components.y.parts.units + (short)motion->shadowXData.shadow.shadowY;
            shadowCenter.z = self->position.components.z.parts.units + (short)motion->shadowXData.shadow.shadowZ;
            AddShadowAt((EntityBody *)self, &shadowCenter.x, motion->shadowWidth, motion->shadowDepth,
                        motion->shadowXData.shadow.shadowSize);
        }
    }
}

/* 0x800E747C */
void Bluecher_RunSceneStepAndAnimate(Actor *self)
{
    g_bluecherSceneSteps[self->variant][g_eventSceneStep](self);
    if (self->animation == self->previousAnimation) {
        StepPrimaryAnimation(self);
    } else {
        SetPrimaryAnimationFrameAndUpdate(
            self, self->animation, g_bluecherMotion->motionCueIndicesData.animation.sceneTimerData.steps.sceneStep);
        g_bluecherMotion->motionCueIndicesData.animation.sceneTimerData.steps.sceneStep = 0;
    }
    AdvanceFaceAnimation(self, &g_bluecherMotion->faceData.face);
}

/* 0x800E7394 */
void Bluecher_InitSceneActor(Actor *self)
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
    InitializeDualMotionTrack(g_bluecherMotion, g_bluecherInitSceneActorEyeAnimations,
                              g_bluecherInitSceneActorMouthAnimations);
    SetEyeAnimation(g_bluecherMotion, 0, 0);
    SetMouthAnimation(g_bluecherMotion, 0, 0);
    ENTITY_START_STATE(self, 1);
    Bluecher_RunSceneStepAndAnimate(self);
}

/* 0x800E7550 */
void Bluecher_SceneAnimation18To19(Actor *self)
{
    switch (g_eventSceneFrame) {
        case 0:
            g_bluecherMotion->motionCueIndicesData.motionCueIndicesPair = 0;
            self->parts[4].display |= PART_HIDDEN;
            self->parts[15].display &= ~PART_HIDDEN;
            self->animation = 18;
            break;
        case 305:
            self->animation = 19;
            *(signed char *)&self->parts[4].display |= PART_HIDDEN;
            self->parts[15].display &= ~PART_HIDDEN;
            *(signed char *)&self->parts[7].display |= PART_HIDDEN;
            self->parts[16].display &= ~PART_HIDDEN;
            break;
        case 760:
            self->animation = 20;
            *(signed char *)&self->parts[15].display |= PART_HIDDEN;
            self->parts[4].display &= ~PART_HIDDEN;
            *(signed char *)&self->parts[16].display |= PART_HIDDEN;
            self->parts[7].display &= ~PART_HIDDEN;
            break;
    }
    Bluecher_AdvanceMotionScript(g_bluecherSceneAnimation18To19EyeCues, g_bluecherSceneAnimation18To19MouthCues);
}

/* 0x800E7910 */
void Bluecher_SceneAnimation3To4(Actor *self)
{
    switch (g_eventSceneFrame) {
        case 0:
            g_bluecherMotion->motionCueIndicesData.motionCueIndicesPair = 0;
            self->animation = 3;
            break;
        case 20:
            self->animation = 4;
            break;
    }
    Bluecher_AdvanceMotionScript(g_bluecherSceneAnimation3To4EyeCues, g_bluecherSceneAnimation3To4MouthCues);
}

/* 0x800E7974 */
void Bluecher_SceneAnimation5To7(Actor *self)
{
    switch (g_eventSceneFrame) {
        case 0:
            g_bluecherMotion->motionCueIndicesData.motionCueIndicesPair = 0;
            self->animation = 5;
            break;
        case 110:
            self->animation = 6;
            break;
        case 192:
            self->animation = 7;
            break;
    }
    Bluecher_AdvanceMotionScript(g_bluecherSceneAnimation5To7EyeCues, g_bluecherSceneAnimation5To7MouthCues);
}

/* 0x800E78E4 */
void UpdateBluecher_AfterGeetzBattle(Actor *self)
{
    uint16_t floorHeight;
    ShortVector shadowCenter;
    SceneActorData *motion = SCENE_ACTOR_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_bluecherAfterGeetzBattleVariants[self->variant](self, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        self->velocity.x += self->acceleration.x;
        self->velocity.z += self->acceleration.z;
        if ((self->velocity.x != 0) || (self->velocity.z != 0)) {
            MoveEntityLocal((EntityBody *)self, self->velocity.x, 0, self->velocity.z);
        }
        if ((motion->motionCueIndicesData.animation.animationFlags & SCENE_ACTOR_ON_FLOOR) != 0) {
            floorHeight = GetEntityFloorHeight(self);
            self->position.components.y.parts.units = floorHeight;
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
        if ((motion->motionCueIndicesData.animation.animationFlags & SCENE_ACTOR_DRAW_SHADOW) != 0) {
            shadowCenter.x = self->position.components.x.parts.units + (short)motion->shadowXData.shadow.shadowX;
            shadowCenter.y = self->position.components.y.parts.units + (short)motion->shadowXData.shadow.shadowY;
            shadowCenter.z = self->position.components.z.parts.units + (short)motion->shadowXData.shadow.shadowZ;
            AddShadowAt((EntityBody *)self, &shadowCenter.x, motion->shadowWidth, motion->shadowDepth,
                        motion->shadowXData.shadow.shadowSize);
        }
    }
}

/* 0x800E8654 */
void UpdateBluecher_SulphurBottom(Actor *self)
{
    SceneActorData *motion = SCENE_ACTOR_DATA(self);
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_bluecherSulphurBottomStates[self->state](self, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            if (motion->shadowXData.key.cuePlayed != 0) {
                StepPrimaryAnimation(self);
            }
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
        }
    }
    if ((self->flags & ENTITY_VISIBLE) != 0) {
        AddShadow((EntityBody *)self, 48, 352, 0);
    }
    AdvanceFaceAnimation(self, &motion->faceData.face);
}

/* 0x800E8784 */
void Bluecher_SulphurBottom_Init(Actor *self, EventScene *scene)
{
    SceneActorData *track;
    unsigned int variant;
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    variant = self->variant;
    self->flags |= ENTITY_VISIBLE;
    if (variant == 0) {
        self->animation = 1;
    } else if (variant == 1) {
        self->animation = 7;
    } else if (variant == 2) {
        self->animation = 8;
    }
    self->previousAnimation = ANIMATION_NONE;
    SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
    track = SCENE_ACTOR_DATA(self);
    self->velocity.x = 0;
    self->velocity.y = 0;
    self->velocity.z = -256;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    self->collisionShape = 0;
    track->motionCueIndicesData.animationStart = 0;
    track->shadowXData.key.cuePlayed = 0;
    track->shadowXData.keys = 0;
    InitializeDualMotionTrack(track, g_bluecherSulphurBottomEyeAnimations, g_bluecherSulphurBottomMouthAnimations);
    SetEyeAnimation(track, 0, 0);
    SetMouthAnimation(track, 0, 0);
    self->state = 1;
    self->step = 0;
    ENTITY_RESET_PHASE(self);
    Bluecher_SulphurBottom_RunVariant(self, scene);
}

/* 0x800E8950 */
void Bluecher_Ending_Init(Actor *self, void *scene)
{
    SceneActorData *track;
    int attached;
    track = SCENE_ACTOR_DATA(self);
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= (ENTITY_VISIBLE | ENTITY_DRAWN_OFF_SCREEN);
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->collisionShape = &g_bluecherEndingCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->entityCollision = 0;
    self->state = 1;
    self->step = 0;
    self->phase = 0;
    track->motionCueIndicesData.animation.animationFlags = 0;
    track->motionCueIndicesData.animation.animationFrame = 0;
    InitializeDualMotionTrack(track, g_bluecherEndingEyeAnimations, g_bluecherEndingMouthAnimations);
    SetEyeAnimation(track, 0, 0);
    SetMouthAnimation(track, 0, 0);
    Bluecher_Ending_RunStep(self, scene);
}

/* 0x800E8ABC */
void Bluecher_Ending_PlayMotion1(Actor *self, EventScene *scene)
{
    SceneActorData *motion = SCENE_ACTOR_DATA(self);
    if (self->phase == 0) {
        self->animation = 1;
        self->phase++;
        SetEyeAnimation(motion, 0, 0);
        SetMouthAnimation(motion, 0, 0);
    }
}

/* 0x800E883C */
void UpdateBluecher_Ending(Actor *self)
{
    SceneActorData *motion = SCENE_ACTOR_DATA(self);
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_bluecherEndingStates[self->state](self, &g_eventScene);
    if (self->animation == self->previousAnimation) {
        AdvancePrimaryAnimationFrame(self);
    } else {
        SetPrimaryAnimationFrame(self, self->animation, 0);
    }
    UpdateAnimationRootTransform(self);
    if ((self->flags & ENTITY_VISIBLE) != 0) {
        AddShadow((EntityBody *)self, 48, 352, 0);
    }
    AdvanceFaceAnimation(self, &motion->faceData.face);
}

/* 0x800F1D90 */
CollisionShape g_bluecherAfterGeetzBattleCollisionShape = { -32, 32, -160, 0, -32, 32 };

/* 0x800F0F10 */
CollisionShape g_bluecherOpeningPart1CollisionShape = { -32, 32, -160, 0, -32, 32 };

/* 0x800F365C */
FaceCue g_bluecherSceneAnimation0To2EyeCues[4] = {
    /* 0 */ { 0, 6, 0 },
    /* 1 */ { 278, 7, 0 },
    /* 2 */ { 470, 8, 0 },
    /* 3 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F366C */
FaceCue g_bluecherSceneAnimation0To2MouthCues[11] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { 28, 1, 0 },
    /* 2 */ { 80, 0, 0 },
    /* 3 */ { 115, 1, 0 },
    /* 4 */ { 150, 0, 0 },
    /* 5 */ { 278, 7, 0 },
    /* 6 */ { 288, 0, 0 },
    /* 7 */ { 300, 7, 0 },
    /* 8 */ { 330, 9, 0 },
    /* 9 */ { 470, 4, 0 },
    /* 10 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F3584 */
FaceCue g_bluecherSceneAnimation18To19EyeCues[4] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { 305, 1, 0 },
    /* 2 */ { 780, 2, 0 },
    /* 3 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F3594 */
FaceCue g_bluecherSceneAnimation18To19MouthCues[15] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { 305, 1, 0 },
    /* 2 */ { 345, 2, 0 },
    /* 3 */ { 373, 1, 0 },
    /* 4 */ { 415, 3, 0 },
    /* 5 */ { 430, 1, 0 },
    /* 6 */ { 445, 0, 0 },
    /* 7 */ { 780, 2, 0 },
    /* 8 */ { 818, 5, 0 },
    /* 9 */ { 830, 0, 0 },
    /* 10 */ { 840, 5, 0 },
    /* 11 */ { 890, 0, 0 },
    /* 12 */ { 910, 5, 0 },
    /* 13 */ { 930, 0, 0 },
    /* 14 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F3698 */
FaceCue g_bluecherSceneAnimation3To4EyeCues[3] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { 20, 9, 0 },
    /* 2 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F36A4 */
FaceCue g_bluecherSceneAnimation3To4MouthCues[6] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { 35, 8, 0 },
    /* 2 */ { 40, 0, 0 },
    /* 3 */ { 58, 8, 0 },
    /* 4 */ { 83, 0, 0 },
    /* 5 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F36BC */
FaceCue g_bluecherSceneAnimation5To7EyeCues[3] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { 90, 11, 0 },
    /* 2 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F36C8 */
FaceCue g_bluecherSceneAnimation5To7MouthCues[8] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { 110, 1, 0 },
    /* 2 */ { 160, 0, 0 },
    /* 3 */ { 192, 1, 0 },
    /* 4 */ { 200, 0, 0 },
    /* 5 */ { 210, 1, 0 },
    /* 6 */ { 250, 0, 0 },
    /* 7 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F903C */
FaceCue g_bluecherSulphurBottomWalkInEyeCues[6] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { 183, 1, 0 },
    /* 2 */ { 448, 2, 0 },
    /* 3 */ { 573, 1, 0 },
    /* 4 */ { 1088, 3, 0 },
    /* 5 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F9054 */
FaceCue g_bluecherSulphurBottomWalkInMouthCues[7] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { 183, 1, 0 },
    /* 2 */ { 343, 0, 0 },
    /* 3 */ { 573, 1, 0 },
    /* 4 */ { 933, 0, 0 },
    /* 5 */ { 1088, 2, 0 },
    /* 6 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F9070 */
FaceCue g_bluecherSulphurBottomTalkEyeCues[3] = {
    /* 0 */ { 0, 6, 0 },
    /* 1 */ { 82, 3, 0 },
    /* 2 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F907C */
FaceCue g_bluecherSulphurBottomTalkMouthCues[4] = {
    /* 0 */ { 0, 2, 0 },
    /* 1 */ { 82, 3, 0 },
    /* 2 */ { 121, 2, 0 },
    /* 3 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800E79FC */
void Bluecher_AdvanceMotionScript(FaceCue *primaryCues, FaceCue *secondaryCues)
{
    FaceCue *cue;
    int i;
    FaceCue *cues[2];
    cues[0] = primaryCues + g_bluecherMotion->motionCueIndicesData.motionCueIndices[0];
    cues[1] = secondaryCues + g_bluecherMotion->motionCueIndicesData.motionCueIndices[1];
    i = 0;
    do {
        cue = cues[i];
        if (cue->frame != FACE_CUES_END && cue->frame == g_eventSceneFrame) {
            if (i != 0) {
                SetMouthAnimation(g_bluecherMotion, cue->animation, cue->step);
            } else {
                SetEyeAnimation(g_bluecherMotion, cues[0]->animation, cues[0]->step);
            }
            g_bluecherMotion->motionCueIndicesData.motionCueIndices[i]++;
        }
        i++;
    } while (i < 2);
}

/* 0x800E8A90 */
void Bluecher_Ending_AnimateFaceOnCues(struct Actor *self, EventScene *scene)
{
    AdvanceMotionScript(self, g_bluecherEndingFaceEyeCues, g_bluecherEndingFaceMouthCues);
}

/* 0x800F1FAC */
FaceCue g_bluecherEndingFaceEyeCues[3] = {
    /* 0 */ { 224, 1, 0 },
    /* 1 */ { 303, 0, 0 },
    /* 2 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F1FB8 */
FaceCue g_bluecherEndingFaceMouthCues[3] = {
    /* 0 */ { 224, 1, 0 },
    /* 1 */ { 303, 0, 0 },
    /* 2 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800E7734 */
void Bluecher_SceneAnimation12To14(Actor *self)
{
    switch (g_eventSceneFrame) {
        case 0:
            g_bluecherMotion->motionCueIndicesData.motionCueIndicesPair = 0;
            self->animation = 12;
            break;
        case 170:
            self->animation = 13;
            break;
        case 370:
            self->animation = 14;
            self->rotation.heading -= 933;
            break;
    }
    Bluecher_AdvanceMotionScript(g_bluecherSceneAnimation12To14EyeCues, g_bluecherSceneAnimation12To14MouthCues);
}

/* 0x800F3614 */
FaceCue g_bluecherSceneAnimation12To14EyeCues[3] = {
    /* 0 */ { 0, 4, 0 },
    /* 1 */ { 20, 5, 0 },
    /* 2 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F3620 */
FaceCue g_bluecherSceneAnimation12To14MouthCues[11] = {
    /* 0 */ { 0, 6, 0 },
    /* 1 */ { 30, 0, 0 },
    /* 2 */ { 50, 6, 0 },
    /* 3 */ { 70, 0, 0 },
    /* 4 */ { 80, 6, 0 },
    /* 5 */ { 122, 0, 0 },
    /* 6 */ { 170, 6, 0 },
    /* 7 */ { 230, 0, 0 },
    /* 8 */ { 255, 6, 0 },
    /* 9 */ { 350, 0, 0 },
    /* 10 */ { FACE_CUES_END, 0, 0 },
};

extern ActorSceneFunc g_bluecherSulphurBottomVariants[];

/* 0x800E88BC */
void Bluecher_SulphurBottom_RunVariant(Actor *self, EventScene *scene)
{
    g_bluecherSulphurBottomVariants[self->variant](self, &g_eventScene);
}

extern ActorSceneFunc g_bluecherEndingSteps[];

/* 0x800E8A48 */
void Bluecher_Ending_RunStep(Actor *self, void *scene)
{
    g_bluecherEndingSteps[self->step](self, &g_eventScene);
}
