#include "frame_counter.h"
#include "blitzkrieg.h"
#include "boss_functions.h"
#include "callbacks_entity.h"
#include "collision_shape.h"
#include "drache_ships.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_helpers.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "jagd_krabbe.h"
#include "models_misc.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "scene_entity_functions.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "townsperson.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"
#include "wrapped_weapon_updates.h"
#include "menu_data.h"
#include "tanks.h"
#include "minimap_runtime_state.h"
#include "stage_spawn_record_views.h"
#include "teisel_kimotoma.h"
#include "player_position_words.h"
#include "scene_spawn_helpers.h"
#include "sera.h"
#include "shop_menu.h"
#include "player_record.h"
#include "teisel_train_scenes.h"
#include "teisel_sulphur_bottom.h"
#include "teisel_ending.h"
#include "libgte.h"
#include "player.h"
#include "character_functions.h"
#include "face_animation.h"
#include "flag_names.h"
#include "tron_story.h"
#include "reaverbot_functions.h"
#include "roll_ending.h"
#include "drill_bon.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_model_parts.h"
#include "model_part_transform_views.h"

/* 0x800EE970 */
void Teisel_Kimotoma_Init(Actor *self)
{
    void *track;
    int attached;
    track = &self->data;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->maxLife = 1;
    self->life = 1;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    self->collisionShape = &g_teiselKimotomaCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 0;
    self->onEntity = 0;
    ZeroWordRange(track, &self->data.words[7]);
    InitializeDualMotionTrack(track, g_teiselKimotomaEyeAnimations, g_teiselKimotomaMouthAnimations);
    switch (self->variant) {
        case 0:
            self->animation = 0;
            SetEyeAnimation(track, 0, 0);
            SetMouthAnimation(track, 0, 0);
            break;
        case 1:
            self->animation = 25;
            SetEyeAnimation(track, 1, 0);
            SetMouthAnimation(track, 4, 0);
            break;
    }
    self->previousAnimation = ANIMATION_NONE;
    ENTITY_START_STATE(self, 1);
}

/* 0x800EE430 */
void Teisel_SulphurBottom_ApplyCues(Actor *self, EventScene *scene)
{
    SceneActorData *data = SCENE_ACTOR_DATA(self);
    switch (scene->cueTime) {
        case 10:
            data->shadowXData.key.cuePlayed = 1;
            self->step = 1;
            break;
        case 437:
            self->animation = 2;
            break;
    }
    AdvanceMotionTrackCues(self, g_teiselSulphurBottomApplyCuesEyeCues, g_teiselSulphurBottomApplyCuesMouthCues);
}

/* 0x800EE498 */
void Teisel_ApplyMotionCues(Actor *self, EventScene *scene)
{
    SceneActorData *data = SCENE_ACTOR_DATA(self);
    int cueTime;
    cueTime = scene->cueTime;
    switch (cueTime) {
        case 260:
            data->shadowXData.key.cuePlayed = 1;
            break;
        case 447:
            self->animation = 4;
            break;
        case 494:
            self->animation = 5;
            break;
        case 947:
            self->animation = 6;
            break;
        case 1007:
            self->animation = 7;
            break;
        case 1077:
            self->animation = 8;
            break;
        case 1239:
            self->animation = 9;
            break;
        case 1339:
            self->animation = 10;
            break;
    }
    AdvanceMotionTrackCues(self, g_teiselApplyMotionCuesEyeCues, g_teiselApplyMotionCuesMouthCues);
}

/* 0x800F298C */
void Blitzkrieg_ChargeUnderground(Actor *self)
{
    self->position.components.y.value = WORLD_UNITS(155);
    switch (self->phase) {
        case 0:
            g_blitzkriegData->soundTimer = 0;
            g_blitzkriegData->extra.timer = (NEXT_RANDOM2() & 0x1f) + 48;
            g_blitzkriegData->statusData.status &= ~BLITZKRIEG_HIT;
            self->headPitchData.speedLimit = -640;
            self->acceleration.z = -72;
            self->velocity.y = 0;
            self->acceleration.y = 0;
            self->turnSpeed = 128;
            self->phase++;
        case 1:
            TurnEntityToward((EntityBody *)self, (uint32_t)g_blitzkriegData->headingToPlayer, (int)self->turnSpeed);
            MoveEntityLocal((EntityBody *)self, 0, 0, (int)self->velocity.z);
            if (g_blitzkriegData->playerDistance < 1024) {
                self->phase++;
            }
            break;
        case 2:
            MoveEntityLocal((EntityBody *)self, 0, 0, (int)self->velocity.z);
            if (0x400000 < self->position.components.x.parts.units * self->position.components.x.parts.units +
                               self->position.components.z.parts.units * self->position.components.z.parts.units) {
                Blitzkrieg_SetupSharedMotion(self, 3);
                self->step = 6;
                ENTITY_RESET_PHASE(self);
                break;
            }
            break;
    }
    Blitzkrieg_MoveWithSharedLevel(self);
}

/* 0x800EEAC0 */
void Teisel_Kimotoma_RunRuinGateSceneSteps(Actor *self)
{
    g_teiselKimotomaRuinGateSceneSteps[self->step](self, &g_eventScene);
}

/* 0x800E9C00 */
void Teisel_Ending_StartAnimationWhenSignaled(Actor *self)
{
    switch (self->phase) {
        case 1:
            self->animation = 1;
            self->phase++;
            break;
    }
}

/* 0x800EEB00 */
void Teisel_Kimotoma_WaitForCue1(Actor *self, EventScene *scene)
{
    if (scene->cue == 1) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EF560 */
void Teisel_Kimotoma_TalkAfterCue1(Actor *self, EventScene *scene)
{
    void *track;
    track = &self->data;
    switch (scene->cueTime) {
        case 29:
            self->animation = 27;
            SetEyeAnimation(track, 5, 0);
            SetMouthAnimation(track, 5, 0);
            return;
        case 110:
            SetMouthAnimation(track, 5, 0);
            return;
        case 70:
        case 174:
            SetMouthAnimation(track, 4, 0);
            return;
    }
}

/* 0x800EF20C */
void Teisel_Kimotoma_TalkUntilCue4(Actor *self, EventScene *scene)
{
    SceneActorData *track = SCENE_ACTOR_DATA(self);
    switch (scene->cueTime) {
        case 10:
            self->animation = 23;
            track->motionCueIndicesData.animation.animationFlags = 0;
            break;
        case 25:
            SetMouthAnimation(track, 1, 0);
            break;
        case 105:
            self->animation = 24;
            break;
        case 80:
            SetMouthAnimation(track, 1, 0);
            break;
        case 65:
        case 185:
            SetMouthAnimation(track, 0, 0);
            break;
    }
    if (scene->cue == 4) {
        SetMouthAnimation(track, 4, 0);
        self->step = 4;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EA630 */
void Teisel_TrainScenes_Variant1_TalkOnCue2(Actor *self, void *track, EventScene *scene)
{
    switch (scene->actorTimeData.actor.actorTime) {
        case 0:
            self->animation = 12;
            return;
        case 82:
            HoldEyes(self, track, 7);
            SetMouthAnimation(track, 1, 0);
            self->animation = 13;
            scene->actorTimeData.actor.speaker = 3;
            return;
        case 146:
            self->animation = 12;
            return;
        case 151:
            SetMouthAnimation(track, 2, 0);
            return;
        case 202:
            HoldMouth(self, track, 7);
            scene->actorTimeData.actor.speaker = 0;
    }
}

/* 0x800EEB20 */
void Teisel_Kimotoma_TalkUntilCue2(Actor *self, EventScene *scene)
{
    void *track;
    track = self->data.bytes;
    switch (scene->cueTime) {
        case 110:
            self->animation = 1;
            SetMouthAnimation(track, 1, 0);
            break;
        case 145:
            SetMouthAnimation(track, 0, 0);
            break;
        case 160:
            SetMouthAnimation(track, 1, 0);
            break;
        case 250:
            SetMouthAnimation(track, 0, 0);
            break;
        case 265:
            self->animation = 2;
            SetMouthAnimation(track, 1, 0);
            break;
        case 330:
            SetMouthAnimation(track, 0, 0);
            break;
        case 349:
            self->animation = 3;
            SetMouthAnimation(track, 1, 0);
            break;
        case 397:
            SetMouthAnimation(track, 0, 0);
            break;
        case 412:
            self->animation = 4;
            break;
        case 557:
            self->animation = 5;
            break;
        case 635:
            SetEyeAnimation(track, 1, 0);
            SetMouthAnimation(track, 6, 0);
            break;
        case 670:
            SetMouthAnimation(track, 5, 0);
            break;
        case 680:
            SetMouthAnimation(track, 6, 0);
            break;
        case 737:
            SetMouthAnimation(track, 0, 0);
            break;
        case 807:
            self->animation = 6;
            SetEyeAnimation(track, 3, 0);
            break;
        case 852:
            SetMouthAnimation(track, 1, 0);
            break;
        case 930:
            SetMouthAnimation(track, 0, 0);
            break;
        case 940:
            SetMouthAnimation(track, 1, 0);
            break;
        case 992:
            SetMouthAnimation(track, 0, 0);
            break;
        case 1007:
            SetEyeAnimation(track, 3, 0);
            SetMouthAnimation(track, 1, 0);
            break;
        case 1090:
            SetMouthAnimation(track, 0, 0);
            break;
        case 1107:
            self->animation = 7;
            SetMouthAnimation(track, 1, 0);
            break;
        case 1207:
            SetMouthAnimation(track, 0, 0);
            break;
        case 1237:
            SetEyeAnimation(track, 1, 0);
            SetMouthAnimation(track, 1, 0);
            self->animation = 8;
            break;
        case 1320:
            SetMouthAnimation(track, 0, 0);
            break;
        case 1330:
            self->animation = 9;
            SetMouthAnimation(track, 1, 0);
            break;
        case 1471:
            SetMouthAnimation(track, 0, 0);
            break;
        case 1546:
            SetEyeAnimation(track, 2, 0);
            self->animation = 10;
            break;
        case 1600:
            self->animation = 11;
            SetMouthAnimation(track, 3, 0);
            break;
        case 1630:
            SetMouthAnimation(track, 2, 0);
            break;
        case 1640:
            self->animation = 12;
            SetMouthAnimation(track, 3, 0);
            break;
        case 1680:
            SetMouthAnimation(track, 2, 0);
            break;
        case 1729:
            self->animation = 13;
            SetEyeAnimation(track, 1, 0);
            SetMouthAnimation(track, 1, 0);
            break;
        case 1780:
            SetMouthAnimation(track, 0, 0);
            break;
        case 1790:
            SetMouthAnimation(track, 1, 0);
            break;
        case 1789:
            self->animation = 14;
            break;
        case 1881:
            SetMouthAnimation(track, 0, 0);
            break;
    }
    if (scene->cue == 2) {
        self->step = 2;
        ENTITY_RESET_PHASE(self);
    }
}

/* 0x800EEF88 */
void Teisel_Kimotoma_TalkUntilCue3(Actor *self, EventScene *scene)
{
    SceneActorData *track = SCENE_ACTOR_DATA(self);
    switch (scene->cueTime) {
        case 30:
            self->animation = 15;
            SetMouthAnimation(track, 0, 0);
            break;
        case 60:
            self->animation = 16;
            SetEyeAnimation(track, 4, 0);
            SetMouthAnimation(track, 5, 0);
            break;
        case 150:
            SetMouthAnimation(track, 4, 0);
            break;
        case 158:
            SetMouthAnimation(track, 5, 0);
            break;
        case 200:
            SetMouthAnimation(track, 4, 0);
            break;
        case 220:
            self->animation = 17;
            break;
        case 510:
            self->animation = 18;
            SetEyeAnimation(track, 2, 0);
            SetMouthAnimation(track, 5, 0);
            break;
        case 550:
            SetMouthAnimation(track, 4, 0);
            break;
        case 560:
            SetMouthAnimation(track, 5, 0);
            break;
        case 627:
            SetMouthAnimation(track, 4, 0);
            break;
        case 731:
            self->animation = 19;
            SetEyeAnimation(track, 4, 0);
            SetMouthAnimation(track, 5, 0);
            break;
        case 838:
            SetMouthAnimation(track, 4, 0);
            break;
        case 845:
            SetMouthAnimation(track, 5, 0);
            break;
        case 821:
            self->animation = 20;
            break;
        case 913:
            SetMouthAnimation(track, 4, 0);
            break;
        case 933:
            self->animation = 21;
            break;
        case 1010:
            self->animation = 22;
            SetEyeAnimation(track, 5, 0);
            SetMouthAnimation(track, 5, 0);
            break;
        case 1015:
            SetMouthAnimation(track, 4, 0);
            break;
        case 1028:
            SetMouthAnimation(track, 5, 0);
            break;
        case 1064:
            SetMouthAnimation(track, 4, 0);
            break;
    }
    if (scene->cue == 3) {
        self->step = 3;
        ENTITY_RESET_PHASE(self);
        self->animation = 23;
        track->motionCueIndicesData.animation.animationFlags = 1;
    }
}

/* 0x800EF354 */
void Teisel_Kimotoma_TalkAfterVoiceStarts(Actor *self, EventScene *scene)
{
    void *track;
    track = &self->data;
    if (self->phase == 0) {
        if (scene->actorTimeData.data.voiceScene.voiceStarted == 0) {
            return;
        }
        self->phase++;
    }
    switch (scene->cueTime) {
        case 30:
            SetMouthAnimation(track, 5, 0);
            self->animation = 26;
            break;
        case 50:
            SetMouthAnimation(track, 4, 0);
            break;
        case 80:
            SetMouthAnimation(track, 5, 0);
            break;
        case 170:
            SetMouthAnimation(track, 4, 0);
            break;
        case 185:
            SetMouthAnimation(track, 5, 0);
            break;
        case 260:
            SetMouthAnimation(track, 4, 0);
            break;
        case 290:
            SetMouthAnimation(track, 5, 0);
            break;
        case 385:
            SetMouthAnimation(track, 4, 0);
            break;
        case 745:
            self->animation = 26;
            self->previousAnimation = ANIMATION_NONE;
            SetEyeAnimation(track, 2, 0);
            SetMouthAnimation(track, 5, 0);
            break;
        case 840:
            SetMouthAnimation(track, 4, 0);
            break;
        case 865:
            SetMouthAnimation(track, 5, 0);
            break;
        case 940:
            SetMouthAnimation(track, 4, 0);
            break;
        case 955:
            SetMouthAnimation(track, 5, 0);
            break;
        case 1025:
            SetMouthAnimation(track, 4, 0);
            break;
    }
    if (scene->cue == 1) {
        self->step = 1;
        ENTITY_RESET_PHASE(self);
    }
    Teisel_SpawnRandomPartEffect(self, 3);
    Teisel_SpawnRandomPartEffect(self, 6);
}

/* 0x800EF600 */
void Teisel_SpawnRandomPartEffect(Actor *self, uint32_t part)
{
    Model *effect;
    PartPosition *partPosition;
    if ((g_frameCounter & 0xf) == 0 && (int)(0x15a200u << (NEXT_RANDOM2() & 0x1f)) < 0) {
        effect = CreateStageModel();
        if (effect != 0) {
            effect->flags = ENTITY_ACTIVE;
            effect->type = 3;
            effect->variant = 7;
            effect->spawnFlags |= 2;
            partPosition = GetModelPartPosition(self, part);
            effect->position.components.x.value = (uint32_t)(int)partPosition->x << 16;
            effect->position.components.y.parts.units = partPosition->y - 8;
            effect->position.components.z.value = (uint32_t)(int)partPosition->z << 16;
            effect->spawn.settings.spawnSetting = 0;
            effect->spawn.settings.spawnSetting2 = 0;
            effect->spawn.values.spawnValue2 = 1;
        }
    }
}

/* 0x800EE2D8 */
void Teisel_SulphurBottom_Init(Actor *self, EventScene *scene)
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
    } else {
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
    InitializeDualMotionTrack(track, g_teiselSulphurBottomEyeAnimations, g_teiselSulphurBottomMouthAnimations);
    SetEyeAnimation(track, 0, 0);
    SetMouthAnimation(track, 0, 0);
    self->state = 1;
    self->step = 0;
    ENTITY_RESET_PHASE(self);
    Teisel_SulphurBottom_RunVariant(self, scene);
}

/* 0x800EA3DC */
void Teisel_TrainScenes_Variant1_TalkOnCue0(Actor *self, void *track, EventScene *scene)
{
    switch (scene->actorTimeData.actor.actorTime) {
        case 0:
            self->animation = 0;
            return;
        case 30:
            self->animation = 9;
            HoldEyes(self, track, 1);
            SetMouthAnimation(track, 0, 0);
            scene->actorTimeData.actor.speaker = 3;
            return;
        case 162:
            HoldMouth(self, track, 0);
            scene->actorTimeData.actor.speaker = 0;
            return;
        case 191:
            scene->actorTimeData.actor.speaker = 2;
            return;
        case 305:
            HoldEyes(self, track, 1);
            SetMouthAnimation(track, 0, 0);
            self->animation = 10;
            scene->actorTimeData.actor.speaker = 3;
            return;
        case 84:
        case 340:
            HoldMouth(self, track, 0);
            return;
        case 130:
        case 354:
            SetMouthAnimation(track, 0, 0);
            return;
        case 400:
            HoldMouth(self, track, 0);
            scene->actorTimeData.actor.speaker = 0;
            return;
        case 408:
        case 498:
            scene->actorTimeData.actor.speaker = 4;
            return;
        case 584:
            HoldEyes(self, track, 1);
            SetMouthAnimation(track, 0, 0);
            self->animation = 11;
            scene->actorTimeData.actor.speaker = 3;
            return;
        case 596:
            HoldMouth(self, track, 0);
            return;
        case 612:
            SetMouthAnimation(track, 0, 0);
            return;
        case 636:
            HoldMouth(self, track, 0);
        case 285:
        case 478:
        case 564:
            scene->actorTimeData.actor.speaker = 0;
            return;
    }
}

/* 0x800EA94C */
void Teisel_TrainScenes_Variant2_TalkOnCue0(Actor *self, void *track, EventScene *scene)
{
    switch (scene->actorTimeData.actor.actorTime) {
        case 0:
            self->animation = 14;
            break;
        default:
            break;
        case 30:
            HoldEyes(self, track, 6);
            SetMouthAnimation(track, 0, 0);
            scene->actorTimeData.actor.speaker = 3;
            break;
        case 45:
            HoldMouth(self, track, 10);
            break;
        case 70:
            HoldEyes(self, track, 6);
            SetMouthAnimation(track, 1, 0);
            break;
        case 130:
            HoldMouth(self, track, 6);
            scene->actorTimeData.actor.speaker = 0;
            break;
        case 145:
            scene->actorTimeData.actor.speaker = 4;
            break;
        case 244:
            scene->actorTimeData.actor.speaker = 0;
            break;
    }
}

/* 0x800EAA80 */
void Teisel_TrainScenes_Variant2_TalkOnCue1(Actor *self, void *track, EventScene *scene)
{
    switch (scene->actorTimeData.actor.actorTime) {
        /* Any number below 10 compiles the same here. */
        case 0:
            break;
        case 10:
            self->animation = 15;
            HoldEyes(self, track, 2);
            SetMouthAnimation(track, 1, 0);
            scene->actorTimeData.actor.speaker = 3;
            return;
        case 30:
        case 93:
        case 148:
            HoldMouth(self, track, 6);
            return;
        case 46:
        case 106:
        case 156:
            SetMouthAnimation(track, 1, 0);
            return;
        case 204:
            HoldMouth(self, track, 6);
            scene->actorTimeData.actor.speaker = 0;
    }
}

/* 0x800E9A24 */
void UpdateTeisel_TrainScenes(Actor *self)
{
    SceneActorData *track = SCENE_ACTOR_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_teiselTrainScenesStates[self->state](self, track, &g_eventScene);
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
        AddShadow((EntityBody *)self, 48, 256, 0);
    }
}

/* 0x800EA060 */
void Teisel_TrainScenes_TalkOnCue8(Actor *self, void *track, EventScene *scene)
{
    switch (scene->actorTimeData.actor.actorTime) {
        case 0:
            self->animation = 0;
            break;
        case 10:
            HoldEyes(self, track, 6);
            SetMouthAnimation(track, 3, 0);
            scene->actorTimeData.actor.speaker = 3;
            break;
        case 132:
            HoldMouth(self, track, 6);
            break;
        case 107:
            SetMouthAnimation(track, 3, 0);
            scene->actorTimeData.actor.speaker = 3;
            break;
        case 30:
            HoldMouth(self, track, 6);
            break;
        case 43:
        case 149:
            SetMouthAnimation(track, 3, 0);
            break;
        case 78:
        case 193:
            HoldMouth(self, track, 6);
            scene->actorTimeData.actor.speaker = 0;
            break;
        case 173:
            self->animation = 8;
            break;
    }
}

/* 0x800EA2BC */
void Teisel_TrainScenes_Variant1_Init(Actor *self, void *track, EventScene *scene)
{
    int attached;
    attached = AttachEntityModelVariant(self, &self->variant);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    ZeroWordRange(&self->data, &self->data.words[7]);
    self->collisionShape = &g_teiselTrainScenesVariant1CollisionShape;
    self->extraCollisionShapeCount = 0;
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->airborne = 0;
    InitializeDualMotionTrack(track, g_teiselTrainScenesVariant1EyeAnimations,
                              g_teiselTrainScenesVariant1MouthAnimations);
    HoldEyes(self, track, 0);
    HoldMouth(self, track, 0);
    ENTITY_START_STATE(self, 1);
    Teisel_TrainScenes_Variant1_RunAction(self, track, scene);
}

/* 0x800E9C0C */
void Teisel_TrainScenes_RunAction(Actor *self, void *track, EventScene *scene)
{
    if ((scene->actorTimeData.actor.actorPart != 0xff) &&
        (g_teiselTrainScenesActions[scene->actorTimeData.actor.actorCue] != 0)) {
        g_teiselTrainScenesActions[scene->actorTimeData.actor.actorCue](self, track, scene);
    }
}

/* 0x800E9B40 */
void Teisel_TrainScenes_Init(Actor *self, void *track, EventScene *scene)
{
    int attached;
    attached = AttachEntityModelVariant(self, &self->variant);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    ZeroWordRange(&self->data, &self->data.words[7]);
    self->collisionShape = &g_teiselTrainScenesCollisionShape;
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->airborne = 0;
    InitializeDualMotionTrack(track, g_teiselTrainScenesEyeAnimations, g_teiselTrainScenesMouthAnimations);
    HoldEyes(self, track, 0);
    HoldMouth(self, track, 0);
    ENTITY_START_STATE(self, 1);
    Teisel_TrainScenes_RunAction(self, track, scene);
}

/* 0x800E9924 */
void UpdateTeisel_Ending(Actor *self)
{
    SceneActorData *track = SCENE_ACTOR_DATA(self);
    Unit *effect;
    struct {
        SVECTOR localPoint;
        SVECTOR worldPoint;
    } points;

    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_teiselEndingStates[self->state](self, &g_eventScene);
    if (self->animation == self->previousAnimation) {
        AdvancePrimaryAnimationFrame(self);
    } else {
        SetPrimaryAnimationFrame(self, (uint32_t)self->animation, 0);
    }
    UpdateAnimationRootTransform(self);
    if ((g_frameCounter & 7) == 0) {
        effect = CreateCommonUnit();
        if (effect != 0) {
            effect->flags = ENTITY_ACTIVE;
            effect->type = 3;
            effect->subtype = 0;
            effect->variant = 0x20;
            effect->statsRow = 0;
            points.localPoint.x = -16;
            points.localPoint.y = 16;
            points.localPoint.z = -16;
            TransformPointByModelPart(self, 8, &points.localPoint, &points.worldPoint);
            effect->position.x = (uint16_t)points.worldPoint.x;
            effect->position.y = (uint16_t)points.worldPoint.y;
            effect->position.z = (uint16_t)points.worldPoint.z;
            effect->spawn.values.spawnValue = 0;
        }
    }
    if ((self->flags & ENTITY_VISIBLE) != 0) {
        AddShadow((EntityBody *)self, 48, 352, 0);
    }
    AdvanceFaceAnimation(self, &track->faceData.face);
}

/* 0x800EE748 */
CollisionShape g_teiselTrainScenesCollisionShape = { -32, 32, -192, 0, -32, 32 };

/* 0x800EEB30 */
CollisionShape g_teiselTrainScenesVariant1CollisionShape = { -32, 32, -192, 0, -32, 32 };

/* 0x800F9630 */
FaceCue g_teiselSulphurBottomApplyCuesEyeCues[3] = {
    /* 0 */ { 0, 1, 0 },
    /* 1 */ { 437, 1, 0 },
    /* 2 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F963C */
FaceCue g_teiselSulphurBottomApplyCuesMouthCues[8] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { 10, 1, 0 },
    /* 2 */ { 84, 0, 0 },
    /* 3 */ { 123, 1, 0 },
    /* 4 */ { 275, 0, 0 },
    /* 5 */ { 437, 2, 0 },
    /* 6 */ { 650, 0, 0 },
    /* 7 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F965C */
FaceCue g_teiselApplyMotionCuesEyeCues[7] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { 260, 2, 0 },
    /* 2 */ { 494, 4, 0 },
    /* 3 */ { 715, 6, 0 },
    /* 4 */ { 1007, 7, 0 },
    /* 5 */ { 1077, 6, 0 },
    /* 6 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F9678 */
FaceCue g_teiselApplyMotionCuesMouthCues[21] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { 10, 1, 0 },
    /* 2 */ { 117, 0, 0 },
    /* 3 */ { 129, 1, 0 },
    /* 4 */ { 191, 0, 0 },
    /* 5 */ { 260, 2, 0 },
    /* 6 */ { 387, 0, 0 },
    /* 7 */ { 447, 2, 0 },
    /* 8 */ { 485, 0, 0 },
    /* 9 */ { 494, 4, 0 },
    /* 10 */ { 710, 5, 0 },
    /* 11 */ { 715, 0, 0 },
    /* 12 */ { 1007, 6, 0 },
    /* 13 */ { 1027, 1, 0 },
    /* 14 */ { 1053, 0, 0 },
    /* 15 */ { 1077, 2, 0 },
    /* 16 */ { 1215, 0, 0 },
    /* 17 */ { 1239, 2, 0 },
    /* 18 */ { 1319, 3, 0 },
    /* 19 */ { 1339, 7, 0 },
    /* 20 */ { FACE_CUES_END, 0, 0 },
};

extern ActorFunc g_teiselKimotomaStates[2];

/* 0x800EE83C */
void UpdateTeisel_Kimotoma(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[32];
    SceneActorData *track = SCENE_ACTOR_DATA(self);

    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_teiselKimotomaStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        AdvanceFaceAnimation(self, &track->faceData.face);
        if (self->animation == self->previousAnimation) {
            if (track->motionCueIndicesData.animation.animationFlags == 0) {
                StepPrimaryAnimation(self);
            } else {
                ProcessPrimaryAnimationFrame(self);
            }
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
        }
        if ((self->flags & ENTITY_VISIBLE) != 0) {
            AddShadow((struct EntityBody *)self, 96, 352, 0);
        }
    }
}

/* 0x800E9C80 */
void Teisel_Ending_TalkUntilAnimationEnds(Actor *self)
{
    SceneActorData *track;
    track = SCENE_ACTOR_DATA(self);
    switch (self->phase) {
        case 0:
            self->animation = 3;
            self->phase++;
            SetEyeAnimation(track, 0, 0);
            SetMouthAnimation(track, 2, 0);
            track->motionCueIndicesData.animation.animationFlags = 0;
            track->motionCueIndicesData.animation.animationFrame = 0;
            break;
        case 1:
            if ((signed char)self->animationStatus < 0) {
                self->phase++;
            } else if (self->animationFrame == 74) {
                SetMouthAnimation(track, 0, 0);
            }
            break;
        case 2:
            break;
    }
    AdvanceMotionScript(self, g_teiselEndingEyeCues, g_teiselEndingTalkMouthCues);
}

/* 0x800E9C5C */
void Teisel_TrainScenes_TalkOnCue6(Actor *self, void *track, EventScene *scene)
{
    switch (scene->actorTimeData.actor.actorTime) {
        case 0:
            self->animation = 0;
            break;
        case 20:
            self->animation = 1;
            break;
        case 10:
        case 110:
        case 172:
            scene->actorTimeData.actor.speaker = 1;
            break;
        case 241:
            HoldEyes(self, track, 0);
            SetMouthAnimation(track, 0, 0);
            self->animation = 2;
            scene->actorTimeData.actor.speaker = 3;
            break;
        case 256:
            SetMouthAnimation(track, 0, 0);
            break;
        case 299:
            SetMouthAnimation(track, 0, 0);
            break;
        case 250:
        case 278:
        case 305:
            HoldMouth(self, track, 0);
            break;
        case 316:
            SetMouthAnimation(track, 0, 0);
            break;
        case 343:
            HoldMouth(self, track, 0);
            scene->actorTimeData.actor.speaker = 0;
            break;
        case 365:
            self->animation = 3;
            scene->actorTimeData.actor.speaker = 2;
            break;
        case 461:
            HoldEyes(self, track, 3);
            SetMouthAnimation(track, 1, 0);
            self->animation = 4;
            scene->actorTimeData.actor.speaker = 3;
            break;
        case 467:
            HoldMouth(self, track, 3);
            break;
        case 480:
            SetMouthAnimation(track, 1, 0);
            break;
        case 516:
            HoldMouth(self, track, 3);
            scene->actorTimeData.actor.speaker = 0;
            break;
        case 534:
            scene->actorTimeData.actor.speaker = 2;
            break;
        case 633:
            HoldEyes(self, track, 3);
            SetMouthAnimation(track, 2, 0);
            self->animation = 5;
            scene->actorTimeData.actor.speaker = 3;
            break;
        case 672:
            HoldMouth(self, track, 6);
            break;
        case 696:
            SetMouthAnimation(track, 2, 0);
            break;
        case 658:
            self->animation = 6;
            break;
        case 798:
            HoldMouth(self, track, 6);
            scene->actorTimeData.actor.speaker = 0;
            break;
        case 1242:
            scene->actorTimeData.actor.speaker = 3;
            break;
        case 1276:
            self->animation = 7;
            break;
        case 90:
        case 152:
        case 221:
        case 441:
        case 613:
        case 1391:
            scene->actorTimeData.actor.speaker = 0;
            break;
        case 830:
        case 832: /* Any number from 832 to 1241 compiles the same here. */
            break;
    }
}

extern ActorSceneFunc g_teiselKimotomaBlitzkriegDefeatedSceneSteps[];

/* 0x800EF314 */
void Teisel_Kimotoma_RunBlitzkriegDefeatedSceneSteps(Actor *self)
{
    g_teiselKimotomaBlitzkriegDefeatedSceneSteps[self->step](self, &g_eventScene);
}

extern ActorSceneFunc g_teiselSulphurBottomStates[];

/* 0x800EE1CC */
void UpdateTeisel_SulphurBottom(Actor *self)
{
    SceneActorData *track = SCENE_ACTOR_DATA(self);
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_teiselSulphurBottomStates[self->state](self, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            if (track->shadowXData.key.cuePlayed != 0) {
                StepPrimaryAnimation(self);
            }
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
        }
    }
    AdvanceFaceAnimation(self, &track->faceData.face);
}

extern ActorDataSceneFunc g_teiselTrainScenesVariant2Actions[];

/* 0x800EA8FC */
void Teisel_RunQueuedAction(Actor *self, void *track, EventScene *scene)
{
    if ((scene->actorTimeData.actor.actorPart != 0xff) &&
        (g_teiselTrainScenesVariant2Actions[scene->actorTimeData.actor.actorCue] != 0)) {
        g_teiselTrainScenesVariant2Actions[scene->actorTimeData.actor.actorCue](self, track, scene);
    }
}

extern FaceAnimation g_teiselEndingEyeAnimations[];
extern FaceAnimation g_teiselEndingMouthAnimations[];

extern CollisionShape g_teiselEndingCollisionShape;

/* 0x800E9AD4 */
void Teisel_Ending_Init(Actor *self, void *scene)
{
    uint8_t *track;
    int attached;
    track = self->data.bytes;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= (ENTITY_VISIBLE | ENTITY_DRAWN_OFF_SCREEN);
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->collisionShape = &g_teiselEndingCollisionShape;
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
    InitializeDualMotionTrack(track, g_teiselEndingEyeAnimations, g_teiselEndingMouthAnimations);
    SetEyeAnimation(track, 0, 0);
    SetMouthAnimation(track, 0, 0);
    self->state = 1;
    self->step = 0;
    Teisel_Ending_RunStep(self, scene);
}

extern FaceAnimation g_teiselTrainScenesVariant2EyeAnimations[];
extern FaceAnimation g_teiselTrainScenesVariant2MouthAnimations[];
extern CollisionShape g_teiselTrainScenesVariant2CollisionShape;

/* 0x800EA830 */
void Teisel_TrainScenes_Variant2_Init(Actor *self, void *track, EventScene *scene)
{
    int attached;
    attached = AttachEntityModelVariant(self, &self->variant);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    ZeroWordRange(&self->data, &self->data.words[7]);
    self->collisionShape = &g_teiselTrainScenesVariant2CollisionShape;
    self->animation = 0;
    self->previousAnimation = ANIMATION_NONE;
    self->airborne = 0;
    InitializeDualMotionTrack(track, g_teiselTrainScenesVariant2EyeAnimations,
                              g_teiselTrainScenesVariant2MouthAnimations);
    HoldEyes(self, track, 0);
    HoldMouth(self, track, 0);
    ENTITY_START_STATE(self, 1);
    Teisel_RunQueuedAction(self, track, scene);
}

extern ActorDataSceneFunc g_teiselTrainScenesVariant2States[];

/* 0x800EA714 */
void UpdateTeisel_TrainScenes_Variant2(Actor *self)
{
    SceneActorData *track = SCENE_ACTOR_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_teiselTrainScenesVariant2States[self->state](self, track, &g_eventScene);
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

extern ActorDataSceneFunc g_teiselTrainScenesVariant1Actions[];

/* 0x800EA38C */
void Teisel_TrainScenes_Variant1_RunAction(Actor *self, void *track, EventScene *scene)
{
    if ((scene->actorTimeData.actor.actorPart != 0xff) &&
        (g_teiselTrainScenesVariant1Actions[scene->actorTimeData.actor.actorCue] != 0)) {
        g_teiselTrainScenesVariant1Actions[scene->actorTimeData.actor.actorCue](self, track, scene);
    }
}

extern ActorDataSceneFunc g_teiselTrainScenesVariant1States[];

/* 0x800EA1A0 */
void UpdateTeisel_TrainScenes_Variant1(Actor *self)
{
    SceneActorData *track = SCENE_ACTOR_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_teiselTrainScenesVariant1States[self->state](self, track, &g_eventScene);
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
        AddShadow((EntityBody *)self, 48, 256, 0);
    }
}
