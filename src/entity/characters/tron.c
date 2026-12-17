#include "angles.h"
#include "callbacks_entity.h"
#include "collision_shape.h"
#include "common_unit_work.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "event_scene.h"
#include "face_animation.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "jagd_krabbe.h"
#include "main_tables.h"
#include "menu_data.h"
#include "models_misc.h"
#include "player_struct.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "scene_entity_functions.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "tanks.h"
#include "townsperson.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "tron_story.h"
#include "minimap_runtime_state.h"
#include "player.h"
#include "player_position_words.h"
#include "player_record.h"
#include "stage_spawn_record_views.h"
#include "wrapped_weapon_updates.h"
#include "servbot_helpers.h"
#include "entity_animation_functions.h"
#include "entity_model_parts.h"

/* 0x800EA80C */
void Tron_Pokte_Variant1_Init(Actor *self, SceneActorData *track, EventScene *scene)
{
    int attached;
    attached = AttachEntityModelVariant(self, &self->variant);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    ZeroWordRange(&self->data, &self->data.words[7]);
    self->collisionShape = &g_tronPokteVariant1CollisionShape;
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->airborne = 0;
    InitializeDualMotionTrack(track, g_tronPokteVariant1EyeAnimations, g_tronPokteVariant1MouthAnimations);
    HoldEyes(self, track, 15);
    HoldMouth(self, track, 15);
    ENTITY_START_STATE(self, 1);
    Tron_Pokte_Variant1_RunAction(self, track, scene);
}

/* 0x800EADAC */
void Tron_Pokte_Variant1_SetPoseOnCue2(Actor *self, SceneActorData *track, EventScene *scene)
{
    if (scene->actorTimeData.actor.actorTime == 0) {
        self->animation = 2;
        self->rotation.pitch = 0;
        self->rotation.heading = 2384;
        self->rotation.roll = 0;
    }
}

/* 0x800EB0D4 */
void Tron_Pokte_Variant1_WalkAndStopOnCue6(Actor *self, SceneActorData *track, EventScene *scene)
{
    int time;
    uint16_t floorHeight;
    time = scene->actorTimeData.actor.actorTime;
    switch (time) {
        case 0:
            self->velocity.z = 278;
            break;
        case 47:
            self->animation = 5;
            self->velocity.z = 262;
            break;
        case 55:
            self->velocity.z = 0;
            break;
    }
    MoveEntityLocal((EntityBody *)self, 0, 0, -self->velocity.z);
    floorHeight = GetEntityFloorHeight((EntityBody *)self);
    self->position.components.y.parts.units = floorHeight;
}

/* 0x800E7F2C */
void Tron_Ending_PlayMotion2(Actor *self, EventScene *scene)
{
    SceneActorData *track = SCENE_ACTOR_DATA(self);
    switch (self->phase) {
        case 0:
            self->animation = 2;
            self->phase++;
            SetEyeAnimation(track, 4, 0);
            SetMouthAnimation(track, 2, 0);
            track->motionCueIndicesData.animation.animationFlags = 0;
            track->motionCueIndicesData.animation.animationFrame = 0;
            break;
        case 1:
            if (self->animationFrame == 10) {
                self->parts[4].display &= ~PART_HIDDEN;
                self->parts[17].display |= PART_HIDDEN;
            }
            break;
    }
    AdvanceMotionScript(self, g_tronEndingMotion2EyeCues, g_tronEndingMotion2MouthCues);
}

/* 0x800EB008 */
void Tron_Pokte_Variant1_WalkOnCue5(Actor *self, SceneActorData *track, EventScene *scene)
{
    uint16_t floorHeight;
    switch (scene->actorTimeData.actor.actorTime) {
        case 0:
            self->position.components.x.value = -0x6660000;
            self->position.components.y.value = -0x1260000;
            self->position.components.z.value = -0x2a60000;
            self->rotation.heading = 2384;
            break;
        case 120:
            self->animation = 3;
            self->velocity.z = 0;
            track->shadowXData.keys = 32;
            break;
        case 141:
            self->velocity.z = 278;
            break;
        case 151:
            self->animation = 4;
    }
    MoveEntityLocal((EntityBody *)self, 0, 0, -self->velocity.z);
    floorHeight = GetEntityFloorHeight((EntityBody *)self);
    self->position.components.y.parts.units = floorHeight;
}

/* 0x800E8260 */
void Tron_SulphurBottom_Variant0_PlayCueMotions(Actor *self, EventScene *scene)
{
    SceneActorData *data = SCENE_ACTOR_DATA(self);
    switch (scene->cueTime) {
        case 285:
            data->shadowXData.key.cuePlayed = 1;
            self->step = 1;
            break;
        case 800:
            self->animation = 2;
            break;
    }
    AdvanceMotionTrackCues(self, g_tronSulphurBottomVariant0EyeCues, g_tronSulphurBottomVariant0MouthCues);
}

/* 0x800E82C8 */
void Tron_SulphurBottom_Variant1_PlayCueMotions(Actor *self, EventScene *scene)
{
    SceneActorData *data = SCENE_ACTOR_DATA(self);
    int cueTime;
    cueTime = scene->cueTime;
    switch (cueTime) {
        case 216:
            data->shadowXData.key.cuePlayed = 1;
            break;
        case 447:
            self->animation = 4;
            break;
        case 715:
            self->animation = 5;
            break;
        case 1053:
            self->animation = 6;
            break;
        case 1339:
            self->animation = 7;
            break;
    }
    AdvanceMotionTrackCues(self, g_tronSulphurBottomVariant1EyeCues, g_tronSulphurBottomVariant1MouthCues);
}

/* 0x800E7E2C */
void Tron_Ending_PlayMotion1(Actor *self, EventScene *scene)
{
    SceneActorData *track = SCENE_ACTOR_DATA(self);
    switch (self->phase) {
        case 0:
            break;
        case 1:
            self->animation = 1;
            self->phase++;
            track->motionCueIndicesData.animation.animationFlags = 0;
            track->motionCueIndicesData.animation.animationFrame = 0;
            SetEyeAnimation(track, 0, 0);
            SetMouthAnimation(track, 0, 0);
            break;
        case 2:
            if ((scene->cue == 3) && (255 < scene->cueTime)) {
                track->motionCueIndicesData.animation.sceneTimerData.steps.sceneStep &= 0xfe;
            } else if (self->animationFrame == 43) {
                track->motionCueIndicesData.animation.sceneTimerData.steps.sceneStep |= 1;
            }
            break;
    }
    AdvanceMotionScript(self, g_tronEndingMotion1EyeCues, g_tronEndingMotion1MouthCues);
}

/* 0x800EA3B0 */
void Tron_Pokte_TalkOnCue9(Actor *self, SceneActorData *track, EventScene *scene)
{
    switch (scene->actorTimeData.actor.actorTime) {
        case 0:
            self->animation = 7;
            track->motionCueIndicesData.animation.animationFrame = 27;
            HoldMouth(self, track, 6);
            break;
        case 10:
            self->animation = 8;
            track->motionCueIndicesData.animation.animationFrame = 0;
            self->parts[4].display |= PART_HIDDEN;
            self->parts[17].display &= ~PART_HIDDEN;
            SetEyeAnimation(track, 4, 0);
            SetMouthAnimation(track, 3, 0);
            scene->actorTimeData.actor.speaker = 5;
            break;
        case 75:
            HoldMouth(self, track, 9);
            break;
        case 85:
            SetMouthAnimation(track, 3, 0);
            break;
        case 160:
            HoldMouth(self, track, 9);
            break;
        case 165:
            SetMouthAnimation(track, 3, 0);
            break;
        case 256:
            HoldMouth(self, track, 9);
            scene->actorTimeData.actor.speaker = 0;
            break;
        case 265:
            self->animation = 9;
            scene->actorTimeData.actor.speaker = 5;
            break;
        case 274:
            self->parts[17].display |= PART_HIDDEN;
            self->parts[18].display &= ~PART_HIDDEN;
            SetEyeAnimation(track, 2, 0);
            HoldMouth(self, track, 12);
            break;
        case 308:
            SetMouthAnimation(track, 4, 0);
            break;
        case 355:
            SetEyeAnimation(track, 3, 0);
            break;
        case 360:
            HoldMouth(self, track, 12);
            break;
        case 378:
            SetMouthAnimation(track, 4, 0);
            break;
        case 397:
            HoldMouth(self, track, 12);
            scene->actorTimeData.actor.speaker = 0;
            break;
    }
}

/* 0x800E9B1C */
void UpdateTron_Pokte(Actor *self)
{
    SceneActorData *track = SCENE_ACTOR_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_tronPokteStates[self->state](self, track, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        AdvanceFaceAnimation(self, &track->faceData.face);
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation,
                                              (uint32_t)track->motionCueIndicesData.animation.animationFrame);
            return;
        }
        if ((track->motionCueIndicesData.animation.animationFlags & SCENE_ACTOR_HOLD_ANIMATION) != 0) {
            ProcessPrimaryAnimationFrame(self);
            return;
        }
        StepPrimaryAnimation(self);
    }
}

/* 0x800E9C28 */
void Tron_Pokte_Init(Actor *self, SceneActorData *track, EventScene *scene)
{
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    ZeroWordRange(&self->data, &self->data.words[7]);
    self->collisionShape = &g_tronPokteCollisionShape;
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->airborne = 0;
    InitializeDualMotionTrack(track, g_tronPokteEyeAnimations, g_tronPokteMouthAnimations);
    HoldEyes(self, track, 0);
    HoldMouth(self, track, 0);
    ENTITY_START_STATE(self, 1);
    Tron_Pokte_RunAction(self, track, scene);
}

/* 0x800E9CF0 */
void Tron_Pokte_RunAction(Actor *self, SceneActorData *track, EventScene *scene)
{
    SceneActorFunc action;
    if (scene->actorTimeData.actor.actorPart != 0xff) {
        action = g_tronPokteActions[scene->actorTimeData.actor.actorCue];
        if (action)
            action(self, track, scene);
    }
}

/* 0x800E9D40 */
void Tron_Pokte_TalkOnCue0(Actor *self, SceneActorData *track, EventScene *scene)
{
    switch (scene->actorTimeData.actor.actorTime) {
        case 20:
            scene->actorTimeData.actor.speaker = 3;
            break;
        case 97:
            scene->actorTimeData.actor.speaker = 0;
            break;
        case 107:
            self->animation = 1;
            SetMouthAnimation(track, 0, 0);
            scene->actorTimeData.actor.speaker = 5;
            break;
        case 179:
            HoldMouth(self, track, 0);
            scene->actorTimeData.actor.speaker = 0;
            break;
        case 189:
            scene->actorTimeData.actor.speaker = 3;
            break;
        case 233:
            scene->actorTimeData.actor.speaker = 0;
            break;
        case 243:
            self->animation = 2;
            SetMouthAnimation(track, 0, 0);
            scene->actorTimeData.actor.speaker = 5;
            break;
        case 285:
            HoldMouth(self, track, 0);
            break;
        case 305:
            SetMouthAnimation(track, 0, 0);
            break;
        case 395:
            HoldMouth(self, track, 0);
            break;
        case 401:
            SetMouthAnimation(track, 0, 0);
            break;
        case 427:
            HoldMouth(self, track, 0);
            scene->actorTimeData.actor.speaker = 0;
            break;
        case 437:
            scene->actorTimeData.actor.speaker = 3;
            break;
        case 496:
            scene->actorTimeData.actor.speaker = 0;
            break;
        case 506:
            self->animation = 3;
            SetEyeAnimation(track, 0, 0);
            SetMouthAnimation(track, 0, 0);
            scene->actorTimeData.actor.speaker = 5;
            break;
        case 533:
            HoldMouth(self, track, 0);
            break;
        case 550:
            SetMouthAnimation(track, 0, 0);
            break;
        case 630:
            HoldMouth(self, track, 0);
            scene->actorTimeData.actor.speaker = 0;
            break;
        case 640:
            scene->actorTimeData.actor.speaker = 3;
            break;
        case 699:
            scene->actorTimeData.actor.speaker = 0;
            break;
        case 709:
            self->animation = 4;
            HoldEyes(self, track, 4);
            HoldMouth(self, track, 3);
            scene->actorTimeData.actor.speaker = 5;
            break;
        case 770:
            self->animation = 5;
            SetMouthAnimation(track, 1, 0);
            break;
        case 780:
            HoldMouth(self, track, 4);
            break;
        case 790:
            SetMouthAnimation(track, 1, 0);
            break;
        case 847:
            HoldMouth(self, track, 3);
            scene->actorTimeData.actor.speaker = 0;
            break;
    }
}

/* 0x800EA05C */
void Tron_Pokte_TalkOnCue4(Actor *self, SceneActorData *track, EventScene *scene)
{
    switch (scene->actorTimeData.actor.actorTime) {
        case 0:
            self->animation = 11;
            track->motionCueIndicesData.animation.animationFrame = 0;
            track->motionCueIndicesData.animation.animationFlags |= SCENE_ACTOR_HOLD_ANIMATION;
            HoldEyes(self, track, 5);
            HoldMouth(self, track, 3);
            return;
        default:
            return;
        case 10:
            track->motionCueIndicesData.animation.animationFlags &= ~SCENE_ACTOR_HOLD_ANIMATION;
            SetMouthAnimation(track, 1, 0);
            scene->actorTimeData.actor.speaker = 5;
            return;
        case 35:
            HoldMouth(self, track, 4);
            break;
        case 40:
            SetMouthAnimation(track, 1, 0);
            break;
        case 75:
            HoldMouth(self, track, 3);
            break;
        case 85:
            SetMouthAnimation(track, 1, 0);
            break;
        case 140:
            HoldMouth(self, track, 4);
            break;
        case 145:
            SetMouthAnimation(track, 1, 0);
            break;
        case 192:
            HoldMouth(self, track, 3);
            scene->actorTimeData.actor.speaker = 0;
            return;
    }
}

/* 0x800EA1D4 */
void Tron_Pokte_TalkOnCue6(Actor *self, SceneActorData *track, EventScene *scene)
{
    switch (scene->actorTimeData.actor.actorTime) {
        case 0:
            HoldEyes(self, track, 5);
            HoldMouth(self, track, 3);
            break;
        case 10:
            self->animation = 6;
            track->motionCueIndicesData.animation.animationFrame = 0;
            SetMouthAnimation(track, 1, 0);
            scene->actorTimeData.actor.speaker = 5;
            break;
        case 97:
            HoldMouth(self, track, 3);
            break;
        case 105:
            SetMouthAnimation(track, 1, 0);
            break;
        case 150:
            HoldMouth(self, track, 3);
            break;
        case 155:
            SetMouthAnimation(track, 1, 0);
            break;
        case 205:
            HoldMouth(self, track, 5);
            break;
        case 215:
            HoldMouth(self, track, 3);
            break;
        case 244:
            SetMouthAnimation(track, 1, 0);
            break;
        case 366:
            HoldMouth(self, track, 3);
            break;
        case 365:
            self->animation = 7;
            SetEyeAnimation(track, 1, 0);
            break;
        case 380:
            SetMouthAnimation(track, 2, 0);
            break;
        case 442:
            HoldMouth(self, track, 6);
            scene->actorTimeData.actor.speaker = 0;
            break;
    }
}

/* 0x800EA61C */
void Tron_Pokte_TalkOnCue14(Actor *self, SceneActorData *track, EventScene *scene)
{
    switch (scene->actorTimeData.actor.actorTime) {
        case 0:
            HoldEyes(self, track, 12);
            HoldMouth(self, track, 12);
            break;
        case 10:
            self->animation = 10;
            track->motionCueIndicesData.animation.animationFrame = 0;
            SetMouthAnimation(track, 1, 0);
            scene->actorTimeData.actor.speaker = 5;
            break;
        case 72:
            HoldMouth(self, track, 12);
            scene->actorTimeData.actor.speaker = 0;
            break;
    }
}

/* 0x800EA6E0 */
void UpdateTron_Pokte_Variant1(Actor *self)
{
    SceneActorData *track = SCENE_ACTOR_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_tronPokteVariant1States[self->state](self, track, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        AdvanceFaceAnimation(self, &track->faceData.face);
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation,
                                              (uint32_t)track->motionCueIndicesData.animation.animationFrame);
        } else {
            if ((track->motionCueIndicesData.animation.animationFlags & SCENE_ACTOR_HOLD_ANIMATION) != 0) {
                ProcessPrimaryAnimationFrame(self);
            } else {
                StepPrimaryAnimation(self);
            }
        }
        if ((track->motionCueIndicesData.animation.animationFlags & SCENE_ACTOR_DRAW_SHADOW) != 0) {
            AddShadow((EntityBody *)self, track->shadowXData.keys, 256, 0);
        }
    }
}

/* 0x800EADD8 */
void Tron_Pokte_Variant1_KickUpDustOnCue3(Actor *self, SceneActorData *track, EventScene *scene)
{
    ShortVector spot;
    PartPosition *part;
    if (scene->actorTimeData.actor.actorTime == 0) {
        track->shadowXData.dust.dustTimer = 0;
    }
    if ((track->shadowXData.dust.dustTimer & 1) != 0) {
        part = GetModelPartPosition(self, (track->shadowXData.dust.dustTimer >> 1) % 15);
        spot.x = part->x;
        spot.y = part->y;
        spot.z = part->z;
        Servbot_SpawnDustPuffAt((unsigned short *)&spot, (self->rotation.heading + ANGLE_270) & ANGLE_MASK, 5);
    }
    track->shadowXData.dust.dustTimer++;
}

/* 0x800EAEB8 */
void Tron_Pokte_Variant1_TalkKickingUpDustOnCue4(Actor *self, SceneActorData *track, EventScene *scene)
{
    short spot[3];
    PartPosition *part;
    short ticks;
    switch (scene->actorTimeData.actor.actorTime) {
        case 0:
            self->position.components.x.value = -0x5a60000;
            self->position.components.y.value = -0xc60000;
            self->position.components.z.value = -0x2a60000;
            self->rotation.heading = 2272;
            track->shadowXData.dust.dustTimer = 0;
            break;
        case 10:
            scene->actorTimeData.actor.speaker = 3;
            break;
        case 146:
            scene->actorTimeData.actor.speaker = 3;
            break;
        case 136:
        case 258:
            scene->actorTimeData.actor.speaker = 0;
            break;
    }
    ticks = track->shadowXData.dust.dustTimer;
    if ((ticks & 1) != 0) {
        part = GetModelPartPosition(self, (ticks >> 1) % 15);
        spot[0] = part->x;
        spot[1] = part->y;
        spot[2] = part->z;
        Servbot_SpawnDustPuffAt(spot, (self->rotation.heading + ANGLE_270) & ANGLE_MASK, 5);
    }
    track->shadowXData.dust.dustTimer++;
}

/* 0x800EB168 */
void Tron_Pokte_Variant1_TalkOnCue7(Actor *self, SceneActorData *track, EventScene *scene)
{
    switch (scene->actorTimeData.actor.actorTime) {
        case 0:
            self->animation = 6;
            break;
        case 10:
            scene->actorTimeData.actor.speaker = 5;
            break;
        case 91:
            scene->actorTimeData.actor.speaker = 0;
            break;
        case 135:
            scene->actorTimeData.actor.speaker = 5;
            break;
        case 251:
            scene->actorTimeData.actor.speaker = 0;
            break;
        case 303:
            scene->actorTimeData.actor.speaker = 5;
            break;
        case 393:
            scene->actorTimeData.actor.speaker = 0;
            break;
    }
}

/* 0x800E7FEC */
void UpdateTron_SulphurBottom(Actor *self)
{
    SceneActorData *track = SCENE_ACTOR_DATA(self);
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_tronSulphurBottomStates[self->state](self, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            if (track->shadowXData.key.cuePlayed != 0) {
                StepPrimaryAnimation(self);
            }
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation, 0);
        }
    }
    AdvanceFaceAnimation(self, &track->faceData.face);
}

/* 0x800E80F8 */
void Tron_SulphurBottom_Init(Actor *self, EventScene *scene)
{
    SceneActorData *track;
    int attached;
    attached = AttachEntityModelVariant(self, &self->statsRow);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    if (self->variant == 0) {
        self->animation = 1;
    } else if (self->variant == 1) {
        self->animation = 3;
    }
    self->previousAnimation = ANIMATION_NONE;
    SetPrimaryAnimationFrameAndUpdate(self, (uint32_t)self->animation, 0);
    track = SCENE_ACTOR_DATA(self);
    self->velocity.x = 0;
    self->velocity.y = 0;
    self->velocity.z = 0;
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
    InitializeDualMotionTrack(track, g_tronSulphurBottomEyeAnimations, g_tronSulphurBottomMouthAnimations);
    SetEyeAnimation(track, 0, 0);
    SetMouthAnimation(track, 0, 0);
    self->state = 1;
    self->step = 0;
    ENTITY_RESET_PHASE(self);
    Tron_SulphurBottom_RunVariant(self, scene);
}

/* 0x800E74CC */
void UpdateTron_TrainScenes(Actor *self)
{
    SceneActorData *track = SCENE_ACTOR_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_tronTrainScenesStates[self->state](self, track, &g_eventScene);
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

void UpdateTron_Stage5301_TrainScenes(Actor *self)
{
    SceneActorData *track = SCENE_ACTOR_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_tronTrainScenesStates[self->state](self, track, &g_eventScene);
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

/* 0x800E75E8 */
void Tron_TrainScenes_Init(Actor *self, SceneActorData *track, EventScene *scene)
{
    int attached;
    attached = AttachEntityModelVariant(self, &self->variant);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    ZeroWordRange(&self->data, &self->data.words[7]);
    self->collisionShape = &g_tronTrainScenesCollisionShape;
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->airborne = 0;
    InitializeDualMotionTrack(track, g_tronTrainScenesEyeAnimations, g_tronTrainScenesMouthAnimations);
    HoldEyes(self, track, 0);
    HoldMouth(self, track, 0);
    ENTITY_START_STATE(self, 1);
    Tron_TrainScenes_RunAction(self, track, scene);
}

/* 0x800E7704 */
void Tron_TrainScenes_TalkOnCue6(Actor *self, SceneActorData *track, EventScene *scene)
{
    switch (scene->actorTimeData.actor.actorTime) {
        case 0:
            self->animation = 0;
            break;
        case 246:
            SetEyeAnimation(track, 0, 0);
            self->animation = 1;
            break;
        case 370:
            SetEyeAnimation(track, 0, 0);
            self->animation = 2;
            break;
        case 830:
            self->animation = 3;
            SetEyeAnimation(track, 1, 0);
            SetMouthAnimation(track, 0, 0);
            scene->actorTimeData.actor.speaker = 5;
            break;
        case 870:
            SetEyeAnimation(track, 1, 0);
            SetMouthAnimation(track, 1, 0);
            break;
        case 1130:
            HoldEyes(self, track, 6);
            break;
        case 1222:
            HoldMouth(self, track, 0);
            scene->actorTimeData.actor.speaker = 0;
            break;
        case 1278:
            SetEyeAnimation(track, 2, 0);
            self->animation = 4;
            break;
        case 80:
        case 480:
            SetEyeAnimation(track, 0, 0);
            break;
        case 140:
        case 600:
            SetEyeAnimation(track, 0, 0);
            break;
        case 241:
        case 365:
        case 1242:
            break;
    }
}

/* 0x800E7934 */
void Tron_TrainScenes_TalkOnCue8(Actor *self, SceneActorData *track, EventScene *scene)
{
    switch (scene->actorTimeData.actor.actorTime) {
        case 0:
            self->animation = 0;
            return;
        case 208:
            HoldEyes(self, track, 0);
            SetMouthAnimation(track, 2, 0);
            scene->actorTimeData.actor.speaker = 5;
            return;
        case 243:
            HoldMouth(self, track, 0);
            return;
        case 250:
            SetMouthAnimation(track, 2, 0);
            return;
        case 267:
            HoldMouth(self, track, 0);
            scene->actorTimeData.actor.speaker = 0;
            return;
        case 20:
        case 120:
            SetEyeAnimation(track, 0, 0);
            return;
    }
}

/* 0x800E7B78 */
void Tron_TrainScenes_Variant1_Init(Actor *self, SceneActorData *track, EventScene *scene)
{
    int attached;
    attached = AttachEntityModelVariant(self, &self->variant);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    ZeroWordRange(&self->data, &self->data.words[7]);
    self->collisionShape = &g_tronTrainScenesVariant1CollisionShape;
    self->extraCollisionShapeCount = 0;
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->airborne = 0;
    InitializeDualMotionTrack(track, g_tronTrainScenesVariant1EyeAnimations, g_tronTrainScenesVariant1MouthAnimations);
    HoldEyes(self, track, 0);
    HoldMouth(self, track, 0);
    ENTITY_START_STATE(self, 1);
    Tron_TrainScenes_Variant1_RunAction(self, track, scene);
}

/* 0x800E7C98 */
void Tron_TrainScenes_Variant1_TalkOnCue0(Actor *self, SceneActorData *track, EventScene *scene)
{
    switch (scene->actorTimeData.actor.actorTime) {
        case 0:
            self->animation = 0;
            break;
        case 652:
            SetEyeAnimation(track, 0, 0);
            self->animation = 5;
            break;
        case 662:
            SetMouthAnimation(track, 0, 0);
            scene->actorTimeData.actor.speaker = 5;
            break;
        case 687:
            HoldMouth(self, track, 0);
            break;
        case 695:
            SetMouthAnimation(track, 0, 0);
            break;
        case 717:
            HoldMouth(self, track, 0);
            scene->actorTimeData.actor.speaker = 0;
            break;
        case 722:
            self->animation = 6;
            break;
        case 250:
        case 380:
            SetEyeAnimation(track, 0, 0);
            break;
        case 120:
        case 500:
            SetEyeAnimation(track, 0, 0);
            break;
    }
}

/* 0x800E7DF8 */
void Tron_TrainScenes_Variant1_TalkOnCue2(Actor *self, SceneActorData *track, EventScene *scene)
{
    switch (scene->actorTimeData.actor.actorTime) {
        case 0:
            self->animation = 0;
            break;
        case 226:
            self->animation = 7;
            SetMouthAnimation(track, 1, 0);
            scene->actorTimeData.actor.speaker = 5;
            break;
        case 349:
            SetMouthAnimation(track, 1, 0);
            scene->actorTimeData.actor.speaker = 5;
            break;
        case 241:
        case 360:
        case 411:
        case 450:
            HoldMouth(self, track, 0);
            break;
        case 257:
        case 375:
        case 416:
        case 462:
            SetMouthAnimation(track, 1, 0);
            break;
        case 320:
        case 487:
            HoldMouth(self, track, 0);
            /* fall through */
        case 569:
            scene->actorTimeData.actor.speaker = 0;
            break;
        case 507:
            scene->actorTimeData.actor.speaker = 4;
            break;
        case 100:
        case 330:
        case 500:
            SetEyeAnimation(track, 0, 0);
            break;
    }
}

/* 0x800E8214 */
void Tron_TrainScenes_Variant2_TalkOnCue0(Actor *self, SceneActorData *track, EventScene *scene)
{
    switch (scene->actorTimeData.actor.actorTime) {
        case 0:
            self->animation = 8;
            break;
        case 269:
            self->animation = 9;
            break;
        case 274:
            scene->actorTimeData.actor.speaker = 5;
            HoldEyes(self, track, 3);
            SetMouthAnimation(track, 0, 0);
            break;
        case 297:
            HoldMouth(self, track, 0);
            break;
        case 303:
            SetMouthAnimation(track, 0, 0);
            break;
        case 343:
            HoldMouth(self, track, 0);
            scene->actorTimeData.actor.speaker = 0;
            break;
        case 40:
        case 140:
        case 300:
            SetEyeAnimation(track, 0, 0);
            break;
    }
}

/* 0x800E7CEC */
void Tron_Ending_Init(Actor *self, void *scene)
{
    SceneActorData *track = SCENE_ACTOR_DATA(self);
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= (ENTITY_VISIBLE | ENTITY_DRAWN_OFF_SCREEN);
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->collisionShape = &g_tronEndingCollisionShape;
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
    track->motionCueIndicesData.animation.animationFlags = 0;
    track->motionCueIndicesData.animation.animationFrame = 0;
    InitializeDualMotionTrack(track, g_tronEndingEyeAnimations, g_tronEndingMouthAnimations);
    SetEyeAnimation(track, 0, 0);
    SetMouthAnimation(track, 0, 0);
    self->state = 1;
    self->step = 0;
    track->motionCueIndicesData.animation.sceneTimerData.steps.sceneStep = 0;
    Tron_Ending_RunStep(self, scene);
}

/* 0x800E7FF8 */
void Tron_Ending_PlayMotion3(Actor *self, EventScene *scene)
{
    SceneActorData *track = SCENE_ACTOR_DATA(self);
    if (self->phase == 0) {
        self->animation = 3;
        self->phase++;
        SetEyeAnimation(track, 1, 0);
        SetMouthAnimation(track, 1, 0);
        track->motionCueIndicesData.animation.animationFlags = 0;
        track->motionCueIndicesData.animation.animationFrame = 0;
    }
    AdvanceMotionScript(self, g_tronEndingMotion3EyeCues, g_tronEndingMotion3MouthCues);
}

/* 0x800E8084 */
void Tron_Ending_PlayMotion4(Actor *self, EventScene *scene)
{
    SceneActorData *track = SCENE_ACTOR_DATA(self);
    if (self->phase == 0) {
        self->animation = 4;
        self->phase++;
        SetEyeAnimation(track, 2, 0);
        SetMouthAnimation(track, 1, 0);
        track->motionCueIndicesData.animation.animationFlags = 0;
        track->motionCueIndicesData.animation.animationFrame = 0;
    }
    AdvanceMotionScript(self, g_tronEndingMotion4EyeCues, g_tronEndingMotion4MouthCues);
}

/* 0x800E8110 */
void Tron_Ending_PlayMotion5(Actor *self, EventScene *scene)
{
    SceneActorData *track = SCENE_ACTOR_DATA(self);
    if (self->phase == 0) {
        self->animation = 5;
        self->phase++;
        SetEyeAnimation(track, 3, 0);
        SetMouthAnimation(track, 2, 0);
    }
}

/* 0x800E8174 */
void Tron_Ending_PlayMotion6(Actor *self, EventScene *scene)
{
    SceneActorData *track = SCENE_ACTOR_DATA(self);
    if (self->phase == 0) {
        self->animation = 6;
        self->phase++;
        track->motionCueIndicesData.animation.animationFlags = 0;
        track->motionCueIndicesData.animation.animationFrame = 0;
        SetEyeAnimation(track, 3, 0);
        SetMouthAnimation(track, 2, 0);
    }
    AdvanceMotionScript(self, g_tronEndingMotion6EyeCues, g_tronEndingMotion6MouthCues);
}

/* 0x800E8200 */
void Tron_Ending_PlayMotion7(Actor *self, EventScene *scene)
{
    SceneActorData *track = SCENE_ACTOR_DATA(self);
    if (self->phase == 0) {
        self->animation = 7;
        self->phase++;
        track->motionCueIndicesData.animation.animationFlags = 0;
        track->motionCueIndicesData.animation.animationFrame = 0;
        SetEyeAnimation(track, 3, 0);
        SetMouthAnimation(track, 2, 0);
    }
    AdvanceMotionScript(self, g_tronEndingMotion7EyeCues, g_tronEndingMotion7MouthCues);
}

/* 0x800E7BB4 */
void UpdateTron_Ending(Actor *self)
{
    SceneActorData *track = SCENE_ACTOR_DATA(self);
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_tronEndingStates[self->state](self, &g_eventScene);
    if (self->animation == self->previousAnimation) {
        if ((track->motionCueIndicesData.animation.sceneTimerData.steps.sceneStep & 1) != 0) {
            ProcessPrimaryAnimationFrame(self);
        } else {
            AdvancePrimaryAnimationFrame(self);
        }
    } else {
        SetPrimaryAnimationFrame(self, (uint32_t)self->animation, 0);
    }
    UpdateAnimationRootTransform(self);
    if ((self->flags & ENTITY_VISIBLE) != 0) {
        AddShadow((EntityBody *)self, 48, 192, 0);
    }
    AdvanceFaceAnimation(self, &track->faceData.face);
}

/* 0x800F9FC8 */
CollisionShape g_tronPokteCollisionShape = { -32, 32, -192, 0, -32, 32 };

/* 0x800EE888 */
CollisionShape g_tronTrainScenesCollisionShape = { -32, 32, -192, 0, -32, 32 };

/* 0x800EE80C */
CollisionShape g_tronTrainScenesVariant1CollisionShape = { -32, 32, -192, 0, -32, 32 };

/* 0x800F1E34 */
FaceCue g_tronEndingMotion1EyeCues[2] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F1E64 */
FaceCue g_tronEndingMotion1MouthCues[3] = {
    /* 0 */ { 55, 3, 0 },
    /* 1 */ { 0xFF, 0, 0 },
    /* 2 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F1E44 */
FaceCue g_tronEndingMotion3EyeCues[2] = {
    /* 0 */ { 297, 6, 0 },
    /* 1 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F1E7C */
FaceCue g_tronEndingMotion3MouthCues[2] = {
    /* 0 */ { 292, 1, 0 },
    /* 1 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F1E4C */
FaceCue g_tronEndingMotion4EyeCues[2] = {
    /* 0 */ { 6, 7, 0 },
    /* 1 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F1E84 */
FaceCue g_tronEndingMotion4MouthCues[3] = {
    /* 0 */ { 6, 6, 0 },
    /* 1 */ { 42, 2, 0 },
    /* 2 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F1E54 */
FaceCue g_tronEndingMotion6EyeCues[2] = {
    /* 0 */ { 120, 7, 0 },
    /* 1 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F1E90 */
FaceCue g_tronEndingMotion6MouthCues[3] = {
    /* 0 */ { 120, 6, 0 },
    /* 1 */ { 340, 2, 0 },
    /* 2 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F1E5C */
FaceCue g_tronEndingMotion7EyeCues[2] = {
    /* 0 */ { 505, 7, 0 },
    /* 1 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F1E9C */
FaceCue g_tronEndingMotion7MouthCues[5] = {
    /* 0 */ { 505, 6, 0 },
    /* 1 */ { 655, 2, 0 },
    /* 2 */ { 745, 6, 0 },
    /* 3 */ { 825, 2, 0 },
    /* 4 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F8ED0 */
FaceCue g_tronSulphurBottomVariant0EyeCues[5] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { 285, 7, 0 },
    /* 2 */ { 437, 1, 0 },
    /* 3 */ { 800, 7, 0 },
    /* 4 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F8EE4 */
FaceCue g_tronSulphurBottomVariant0MouthCues[5] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { 285, 1, 0 },
    /* 2 */ { 417, 0, 0 },
    /* 3 */ { 800, 2, 0 },
    /* 4 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F8EF8 */
FaceCue g_tronSulphurBottomVariant1EyeCues[5] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { 447, 1, 0 },
    /* 2 */ { 1053, 3, 0 },
    /* 3 */ { 1339, 4, 0 },
    /* 4 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F8F0C */
FaceCue g_tronSulphurBottomVariant1MouthCues[11] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { 216, 1, 0 },
    /* 2 */ { 0xFF, 0, 0 },
    /* 3 */ { 447, 2, 0 },
    /* 4 */ { 715, 3, 0 },
    /* 5 */ { 850, 2, 0 },
    /* 6 */ { 854, 3, 0 },
    /* 7 */ { 937, 2, 0 },
    /* 8 */ { 1053, 4, 0 },
    /* 9 */ { 1339, 5, 0 },
    /* 10 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800EA928 */
void Tron_Pokte_Variant1_TumbleAndLandOnCue1(Actor *self, SceneActorData *track, EventScene *scene)
{
    short floorHeight;
    PartPosition *part;
    ShortVector spot;
    floorHeight = GetEntityFloorHeight(self);
    switch (self->step) {
        case 0:
            self->animation = 1;
            self->flags &= ~ENTITY_VISIBLE;
            self->position.components.y.parts.units = GetEntityFloorHeight(self) - 64;
            self->step++;
        case 1:
            track->shadowXData.dust.dustTimer = 1;
            if (scene->actorTimeData.actor.actorTime == 31) {
                self->flags |= ENTITY_VISIBLE;
                self->airborne = 1;
                self->rotation.heading = (self->rotation.heading - 256) & ANGLE_MASK;
                self->rotation.roll = ANGLE_180;
                track->motionCueIndicesData.animation.sceneTimerData.sceneTimer = 64;
                track->motionCueIndicesData.animation.animationFlags |= SCENE_ACTOR_DRAW_SHADOW;
                track->shadowXData.keys = 48;
                self->velocity.z = -512;
                self->velocity.y = -960;
                self->position.components.y.parts.units = floorHeight - 96;
                self->step++;
            }
            break;
        case 2:
            track->motionCueIndicesData.animation.sceneTimerData.sceneTimer = 64;
            self->rotation.roll = (self->rotation.roll - 384) & ANGLE_MASK;
            self->velocity.y += 48;
            MovePositionAtHeading(&self->position.coordinates, 768, 0, self->velocity.y, self->velocity.z);
            if (self->position.components.y.parts.units >=
                floorHeight - track->motionCueIndicesData.animation.sceneTimerData.sceneTimer) {
                self->step++;
                self->position.components.y.parts.units =
                    floorHeight - track->motionCueIndicesData.animation.sceneTimerData.sceneTimer;
                self->velocity.z = -272;
                self->velocity.y = -496;
            }
            break;
        case 3:
            if (track->motionCueIndicesData.animation.sceneTimerData.sceneTimer > 16) {
                track->motionCueIndicesData.animation.sceneTimerData.sceneTimer -= 4;
            }
            if (self->rotation.pitch < ANGLE_90) {
                self->rotation.pitch += 32;
            }
            self->rotation.roll = (self->rotation.roll - 384) & ANGLE_MASK;
            self->velocity.y += 48;
            MovePositionAtHeading(&self->position.coordinates, 768, 0, self->velocity.y, self->velocity.z);
            if (self->position.components.y.parts.units >=
                floorHeight - track->motionCueIndicesData.animation.sceneTimerData.sceneTimer) {
                self->step++;
                self->position.components.y.parts.units =
                    floorHeight - track->motionCueIndicesData.animation.sceneTimerData.sceneTimer;
                self->velocity.z = -160;
                self->velocity.y = -272;
            }
            break;
        case 4:
            if (track->motionCueIndicesData.animation.sceneTimerData.sceneTimer > 16) {
                track->motionCueIndicesData.animation.sceneTimerData.sceneTimer -= 4;
            }
            if (self->rotation.pitch < ANGLE_90) {
                self->rotation.pitch += 32;
            }
            self->rotation.roll = (self->rotation.roll - 384) & ANGLE_MASK;
            self->velocity.y += 48;
            MovePositionAtHeading(&self->position.coordinates, 768, 0, self->velocity.y, self->velocity.z);
            if (self->position.components.y.parts.units >=
                floorHeight - track->motionCueIndicesData.animation.sceneTimerData.sceneTimer) {
                self->step++;
                self->position.components.y.parts.units =
                    floorHeight - track->motionCueIndicesData.animation.sceneTimerData.sceneTimer;
                self->velocity.z = -112;
                self->velocity.y = -168;
            }
            break;
        case 5:
            track->motionCueIndicesData.animation.sceneTimerData.sceneTimer = 16;
            self->rotation.roll = (self->rotation.roll - 384) & ANGLE_MASK;
            self->rotation.pitch = ANGLE_90;
            self->velocity.y += 48;
            MovePositionAtHeading(&self->position.coordinates, 768, 0, self->velocity.y, self->velocity.z);
            if (self->position.components.y.parts.units >=
                floorHeight - track->motionCueIndicesData.animation.sceneTimerData.sceneTimer) {
                self->step++;
                self->position.components.y.parts.units =
                    floorHeight - track->motionCueIndicesData.animation.sceneTimerData.sceneTimer;
                self->velocity.z = 0;
                self->velocity.y = 0;
                self->airborne = 0;
            }
            break;
        case 6:
            if (self->rotation.roll > 430 && self->rotation.roll < 1840) {
                self->rotation.roll = 1456;
                self->step++;
            } else {
                self->rotation.roll = (self->rotation.roll - 384) & ANGLE_MASK;
            }
            break;
        case 7:
            break;
    }
    if ((track->shadowXData.dust.dustTimer & 3) == 0) {
        part = GetModelPartPosition(self, (track->shadowXData.dust.dustTimer >> 1) % 15);
        spot.x = part->x;
        spot.y = part->y;
        spot.z = part->z;
        Servbot_SpawnDustPuffAt((short *)&spot, (self->rotation.heading + ANGLE_270) & ANGLE_MASK, 5);
    }
    track->shadowXData.dust.dustTimer++;
}

extern SceneActorFunc g_tronTrainScenesVariant1States[];

/* 0x800E7A5C */
void UpdateTron_TrainScenes_Variant1(Actor *self)
{
    SceneActorData *track = SCENE_ACTOR_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_tronTrainScenesVariant1States[self->state](self, track, &g_eventScene);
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

extern SceneActorFunc g_tronTrainScenesVariant2States[];

/* 0x800E7FDC */
void UpdateTron_TrainScenes_Variant2(Actor *self)
{
    SceneActorData *track = SCENE_ACTOR_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_tronTrainScenesVariant2States[self->state](self, track, &g_eventScene);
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

/* 0x800E76B4 */
void Tron_TrainScenes_RunAction(Actor *self, SceneActorData *track, EventScene *scene)
{
    if ((scene->actorTimeData.actor.actorPart != 0xff) &&
        (g_tronTrainScenesActions[scene->actorTimeData.actor.actorCue] != 0)) {
        g_tronTrainScenesActions[scene->actorTimeData.actor.actorCue](self, track, scene);
    }
}

/* 0x800EA8D8 */
void Tron_Pokte_Variant1_RunAction(Actor *self, SceneActorData *track, EventScene *scene)
{
    SceneActorFunc action;
    if (scene->actorTimeData.actor.actorPart != 0xff) {
        action = g_tronPokteVariant1Actions[scene->actorTimeData.actor.actorCue];
        if (action)
            action(self, track, scene);
    }
}

extern SceneActorFunc g_tronTrainScenesVariant1Actions[];

/* 0x800E7C48 */
void Tron_TrainScenes_Variant1_RunAction(Actor *self, SceneActorData *track, EventScene *scene)
{
    SceneActorFunc action;
    if (scene->actorTimeData.actor.actorPart != 0xff) {
        action = g_tronTrainScenesVariant1Actions[scene->actorTimeData.actor.actorCue];
        if (action)
            action(self, track, scene);
    }
}

extern FaceAnimation g_tronTrainScenesVariant2EyeAnimations[];
extern FaceAnimation g_tronTrainScenesVariant2MouthAnimations[];

/* 0x800E80F8 */
void Tron_TrainScenes_Variant2_Init(Actor *self, SceneActorData *track, EventScene *scene)
{
    int attached;
    attached = AttachEntityModelVariant(self, &self->variant);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    ZeroWordRange(&self->data, &self->data.words[7]);
    self->collisionShape = &g_tronTrainScenesCollisionShape;
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->airborne = 0;
    InitializeDualMotionTrack(track, g_tronTrainScenesVariant2EyeAnimations, g_tronTrainScenesVariant2MouthAnimations);
    HoldEyes(self, track, 0);
    HoldMouth(self, track, 0);
    ENTITY_START_STATE(self, 1);
    Tron_TrainScenes_Variant2_RunAction(self, track, scene);
}

extern SceneActorFunc g_tronTrainScenesVariant2Actions[];

/* 0x800E81C4 */
void Tron_TrainScenes_Variant2_RunAction(Actor *self, SceneActorData *track, EventScene *scene)
{
    SceneActorFunc action;
    if (scene->actorTimeData.actor.actorPart != 0xff) {
        action = g_tronTrainScenesVariant2Actions[scene->actorTimeData.actor.actorCue];
        if (action)
            action(self, track, scene);
    }
}
