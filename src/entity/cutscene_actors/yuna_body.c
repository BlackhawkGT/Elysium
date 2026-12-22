#include "angles.h"
#include "barrell_scene.h"
#include "callbacks_entity.h"
#include "character_functions.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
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
#include "jagd_krabbe.h"
#include "jakko.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "opening_character_calls.h"
#include "player.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "scene_entity_functions.h"
#include "sera.h"
#include "stage_data.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "tanks.h"
#include "townsperson.h"
#include "unit_spatial_views.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "yuna_body.h"
#include "yuna_body_mother_zone.h"
#include "yuna_stage1c_scene.h"
#include "yuna_sulphur_bottom.h"

extern ActorFunc g_yunaBodyStage1CStates[];

extern ActorSceneFunc g_yunaBodyStage52Variants[];

extern Handler g_yunaBodySulphurBottomDeckStates[];

/* 0x800EA91C */
void YunaBody_SpawnStage52Effect(Actor *self)
{
    uint8_t ownerIndex;
    Unit *effect;
    effect = CreateStageUnit();
    if (effect != 0) {
        effect->flags = 3;
        effect->type = 0x21;
        effect->spawnFlags |= 6;
        effect->variant = 1;
        ownerIndex = self->index;
        effect->spawn.settings.spawnSetting = ownerIndex;
        effect->spawn.settings.spawnSetting2 = 0x10;
        effect->spawn.settings.spawnSetting3 = 8;
        effect->spawn.settings.spawnSetting4 = 0;
    }
}

/* 0x800ECC3C */
void StepYunaBodyMotionScript(FaceCue *primaryCues, FaceCue *secondaryCues)
{
    FaceCue *primaryCue;
    FaceCue *cue;
    int i;
    FaceCue *cues[2];
    primaryCue = primaryCues + g_yunaBodyMotionTrack->motionCueIndicesData.animation.animationFlags;
    cues[0] = primaryCue;
    cues[1] = secondaryCues + g_yunaBodyMotionTrack->motionCueIndicesData.animation.animationFrame;
    i = 0;
    do {
        cue = cues[i];
        if (cue->frame != FACE_CUES_END && cue->frame == g_eventSceneFrame) {
            if (i != 0) {
                SetMouthAnimation(g_yunaBodyMotionTrack, cue->animation, cue->step);
            } else {
                SetEyeAnimation(g_yunaBodyMotionTrack, cues[0]->animation, cues[0]->step);
            }
            g_yunaBodyMotionTrack->motionCueIndicesData.motionCueIndices[i]++;
        }
        i++;
    } while (i < 2);
}

/* 0x800E8670 */
void YunaBody_MotherZoneF_TalkOnCue6(Actor *self, EventScene *scene)
{
    SceneActorData *track;
    track = SCENE_ACTOR_DATA(self);
    if (scene->cue == 6) {
        switch (scene->cueTime) {
            case 1:
                self->animation = 9;
                track->motionCueIndicesData.animation.animationFrame = 0;
                SetMouthAnimation(track, 1, 0);
                return;
            case 53:
                HoldMouth(self, track, 1);
                return;
            case 91:
                SetEyeAnimation(track, 2, 0);
                return;
            case 211:
                self->animation = 10;
                track->motionCueIndicesData.animation.animationFrame = 0;
                SetMouthAnimation(track, 1, 0);
                return;
            case 227:
                HoldMouth(self, track, 1);
                return;
            case 241:
                SetMouthAnimation(track, 1, 0);
                return;
            case 289:
                HoldMouth(self, track, 1);
                return;
            case 301:
                SetEyeAnimation(track, 2, 0);
                return;
            case 311:
                SetMouthAnimation(track, 1, 0);
                return;
            case 347:
                HoldMouth(self, track, 1);
                return;
            case 431:
                SetEyeAnimation(track, 2, 0);
                return;
        }
    } else {
        ENTITY_START_STATE(self, 5);
    }
}

/* 0x800E823C */
void YunaBody_MotherZoneF_InitAndWalkOnCue2(Actor *self, EventScene *scene)
{
    SceneActorData *data = (SceneActorData *)&self->data;
    void *motion;
    int attached;
    motion = &self->data;
    if (self->step == 0) {
        attached = AttachEntityModelDefault(self);
        if (attached == 0) {
            RemoveActor(self);
            return;
        }
        self->collisionShape = &g_yunaBodyMotherZoneFCollisionShape;
        ZeroWordRange(motion, &self->data.words[7]);
        self->step = 1;
        self->phase = 0;
        self->subPhase = 0;
        self->animation = 0;
        self->previousAnimation = ANIMATION_NONE;
        self->velocity.z = 0;
        self->velocity.y = 0;
        self->velocity.x = 0;
        self->acceleration.z = 0;
        self->acceleration.y = 0;
        self->acceleration.x = 0;
        data->motionCueIndicesData.animation.animationFrame = 0;
        InitializeDualMotionTrack(motion, g_yunaBodyMotherZoneFEyeAnimations, g_yunaBodyMotherZoneFMouthAnimations);
        HoldEyes(self, motion, 0);
        HoldMouth(self, motion, 0);
        SetModelPartTransparency(self, 5, 1, 0);
        SetModelPartTransparency(self, 8, 1, 0);
        self->parts[20].display &= ~PART_HIDDEN;
        *(signed char *)&self->parts[6].display |= PART_HIDDEN;
        self->parts[9].display &= ~PART_HIDDEN;
        *(signed char *)&self->parts[19].display |= PART_HIDDEN;
        data->motionCueIndicesData.animation.sceneTimerData.sceneTimer = 0;
    }
    if (scene->cue == 2) {
        switch (scene->cueTime) {
            case 1:
                return;
            case 121:
                self->animation = 1;
                data->motionCueIndicesData.animation.animationFrame = 0;
                self->velocity.z = -65;
                return;
            case 134:
                self->animation = 2;
                data->motionCueIndicesData.animation.animationFrame = 0;
                return;
            case 210:
                self->animation = 3;
                data->motionCueIndicesData.animation.animationFrame = 0;
                return;
            case 216:
                self->velocity.z = 0;
                return;
        }
    } else {
        ENTITY_START_STATE(self, 1);
    }
}

/* 0x800E8434 */
void YunaBody_MotherZoneF_TalkOnCue4(Actor *self, EventScene *scene)
{
    SceneActorData *data = SCENE_ACTOR_DATA(self);
    if (scene->cue == 4) {
        switch (scene->cueTime) {
            /* Any number below 681 compiles the same here. */
            case 1:
                break;
            case 681:
                SetMouthAnimation(data, 0, 0);
                break;
            case 733:
                HoldMouth(self, data, 4);
                break;
            case 801:
                SetMouthAnimation(data, 1, 0);
                break;
            case 861:
                HoldMouth(self, data, 1);
                break;
            case 906:
                self->animation = 4;
                data->motionCueIndicesData.animation.animationFrame = 0;
                break;
            case 915:
                SetEyeAnimation(data, 0, 0);
                break;
            case 991:
                self->animation = 5;
                data->motionCueIndicesData.animation.animationFrame = 0;
                break;
        }
    } else {
        ENTITY_START_STATE(self, 3);
    }
}

/* 0x800E8550 */
void YunaBody_MotherZoneF_PoseOnCue5(Actor *self, EventScene *scene)
{
    void *track;
    int cueTime;
    SceneActorData *data = SCENE_ACTOR_DATA(self);
    track = data;
    if (scene->cue == 5) {
        cueTime = scene->cueTime;
        switch (cueTime) {
            case 1:
                self->animation = 6;
                data->motionCueIndicesData.animation.animationFrame = 0;
                HoldEyes(self, track, 4);
                HoldMouth(self, track, 7);
                break;
            case 151:
                SetEyeAnimation(track, 1, 0);
                break;
            case 361:
                self->animation = 7;
                data->motionCueIndicesData.animation.animationFrame = 0;
                SetEyeAnimation(track, 1, 0);
                break;
            case 631:
                self->animation = 8;
                data->motionCueIndicesData.animation.animationFrame = 0;
                HoldEyes(self, track, 7);
                HoldMouth(self, track, 1);
                break;
        }
        return;
    } else {
        ENTITY_START_STATE(self, 4);
    }
}

/* 0x800E87C8 */
void YunaBody_MotherZoneF_TalkOnCue7(Actor *self, EventScene *scene)
{
    SceneActorData *track = SCENE_ACTOR_DATA(self);
    if (scene->cue == 7) {
        switch (scene->cueTime) {
            case 1:
                self->animation = 11;
                track->motionCueIndicesData.animation.animationFrame = 0;
                HoldEyes(self, track, 1);
                HoldMouth(self, track, 1);
                break;
            case 31:
            case 181:
                SetEyeAnimation(track, 0, 0);
                break;
            case 231:
                SetMouthAnimation(track, 1, 0);
                break;
            case 311:
                HoldMouth(self, track, 1);
                break;
        }
    }
}

/* 0x800E80BC */
void UpdateYunaBody_MotherZoneF(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    SceneActorData *motion = SCENE_ACTOR_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_yunaBodyMotherZoneFStates[self->state](self, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        self->velocity.x += self->acceleration.x;
        self->velocity.z += self->acceleration.z;
        if (self->velocity.x != 0 || self->velocity.z != 0) {
            MoveEntityLocal((struct EntityBody *)self, self->velocity.x, 0, self->velocity.z);
        }
        AdvanceFaceAnimation(self, &motion->faceData.face);
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation,
                                              motion->motionCueIndicesData.animation.animationFrame);
        } else {
            if ((motion->motionCueIndicesData.animation.animationFlags & 3) != 0) {
                ProcessPrimaryAnimationFrame(self);
                UpdateAnimationRootTransform(self);
            } else {
                StepPrimaryAnimation(self);
            }
        }
        if ((motion->motionCueIndicesData.animation.animationFlags & 4) != 0) {
            AddShadow((struct EntityBody *)self, 48, 256, 0);
        }
    }
}

/* 0x800EA0C4 */
void YunaBody_Stage52_Variant0_Talk(Actor *self, EventScene *scene)
{
    SceneActorData *data = SCENE_ACTOR_DATA(self);
    if (self->state == 0) {
        if (AttachEntityModelDefault(self) == 0) {
            RemoveActor(self);
            return;
        }
        self->collisionShape = &g_yunaBodyCollisionShape;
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
        InitializeDualMotionTrack(data, g_yunaBodyStage52EyeAnimations, g_yunaBodyStage52MouthAnimations);
        HoldEyes(self, data, 0);
        HoldMouth(self, data, 0);
        SetModelPartTransparency(self, 5, 1, 0);
        SetModelPartTransparency(self, 8, 1, 0);
        YunaBody_SpawnStage52Effect(self);
        self->parts[20].display &= ~PART_HIDDEN;
        *(signed char *)&self->parts[6].display |= PART_HIDDEN;
        self->parts[9].display &= ~PART_HIDDEN;
        *(signed char *)&self->parts[19].display |= PART_HIDDEN;
    }
    switch (scene->cueTime) {
        case 10:
            SetEyeAnimation(data, 0, 0);
            break;
        case 41:
            SetMouthAnimation(data, 0, 0);
            break;
        case 81:
            HoldMouth(self, data, 0);
            break;
        case 90:
            SetEyeAnimation(data, 0, 0);
            break;
        case 101:
            SetMouthAnimation(data, 0, 0);
            break;
        case 141:
            HoldMouth(self, data, 0);
            break;
        case 181:
            self->animation = 1;
            data->motionCueIndicesData.animation.animationFrame = 0;
            SetEyeAnimation(data, 1, 0);
            SetMouthAnimation(data, 0, 0);
            break;
        case 211:
            HoldMouth(self, data, 0);
            break;
        case 221:
            HoldEyes(self, data, 3);
            HoldMouth(self, data, 0);
            break;
        case 331:
            SetMouthAnimation(data, 0, 0);
            break;
        case 379:
            HoldMouth(self, data, 0);
            break;
        case 401:
            SetEyeAnimation(data, 1, 0);
            SetMouthAnimation(data, 0, 0);
            break;
        case 481:
            HoldMouth(self, data, 0);
            break;
        case 571:
            self->animation = 2;
            data->motionCueIndicesData.animation.animationFrame = 0;
            self->velocity.z = -48;
            SetMouthAnimation(data, 0, 0);
            self->parts[6].display &= ~PART_HIDDEN;
            *(signed char *)&self->parts[20].display |= PART_HIDDEN;
            self->parts[19].display &= ~PART_HIDDEN;
            *(signed char *)&self->parts[9].display |= PART_HIDDEN;
            break;
        case 651:
            self->animation = 3;
            data->motionCueIndicesData.animation.animationFrame = 0;
            self->velocity.z = 0;
            break;
        case 771:
            HoldMouth(self, data, 0);
            break;
        case 811:
            SetMouthAnimation(data, 0, 0);
            break;
        case 891:
            self->animation = 4;
            data->motionCueIndicesData.animation.animationFrame = 0;
            SetEyeAnimation(data, 4, 0);
            HoldMouth(self, data, 0);
            break;
        case 901:
            SetMouthAnimation(data, 1, 0);
            break;
        case 950:
            self->animation = 5;
            data->motionCueIndicesData.animation.animationFrame = 0;
            self->rotation.heading += ANGLE_180;
            self->velocity.z = -48;
            HoldMouth(self, data, 3);
            break;
        case 1114:
            self->velocity.z = 0;
            break;
    }
}

/* 0x800EA4CC */
void YunaBody_Stage52_Variant1_Talk(Actor *self, EventScene *scene)
{
    SceneActorData *data = SCENE_ACTOR_DATA(self);
    if (self->state == 0) {
        if (AttachEntityModelDefault(self) == 0) {
            RemoveActor(self);
            return;
        }
        self->collisionShape = &g_yunaBodyCollisionShape;
        ZeroWordRange(data, &self->data.words[7]);
        ENTITY_START_STATE(self, 1);
        self->animation = 6;
        self->previousAnimation = ANIMATION_NONE;
        self->velocity.z = 0;
        self->velocity.y = 0;
        self->velocity.x = 0;
        self->acceleration.z = 0;
        self->acceleration.y = 0;
        self->acceleration.x = 0;
        data->motionCueIndicesData.animation.animationFrame = 0;
        InitializeDualMotionTrack(data, g_yunaBodyStage52EyeAnimations, g_yunaBodyStage52MouthAnimations);
        HoldEyes(self, data, 7);
        HoldMouth(self, data, 0);
        SetModelPartTransparency(self, 5, 1, 0);
        SetModelPartTransparency(self, 8, 1, 0);
        YunaBody_SpawnStage52Effect(self);
        self->parts[20].display &= ~PART_HIDDEN;
        *(signed char *)&self->parts[6].display |= PART_HIDDEN;
        self->parts[9].display &= ~PART_HIDDEN;
        *(signed char *)&self->parts[19].display |= PART_HIDDEN;
    }
    switch (scene->cueTime) {
        /* Any three numbers below 1951, no two of them in a row, compile the same here. */
        case 0:
        case 10:
        case 20:
            break;
        case 1951:
            self->animation = 7;
            SetMouthAnimation(data, 2, 0);
            self->parts[6].display &= ~PART_HIDDEN;
            *(signed char *)&self->parts[20].display |= PART_HIDDEN;
            self->parts[19].display &= ~PART_HIDDEN;
            *(signed char *)&self->parts[9].display |= PART_HIDDEN;
            break;
        case 2011:
            HoldMouth(self, data, 0);
            break;
        case 2101:
            SetEyeAnimation(data, 2, 0);
            SetMouthAnimation(data, 2, 0);
            break;
        case 2151:
            HoldMouth(self, data, 0);
            break;
        case 2171:
            SetMouthAnimation(data, 2, 0);
            break;
        case 2221:
            HoldMouth(self, data, 0);
            break;
        case 2261:
            SetMouthAnimation(data, 2, 0);
            break;
        case 2271:
            HoldMouth(self, data, 0);
            break;
        case 2291:
            SetMouthAnimation(data, 2, 0);
            break;
        case 2351:
            HoldMouth(self, data, 0);
            break;
        case 2401:
            SetMouthAnimation(data, 2, 0);
            break;
        case 2451:
            HoldMouth(self, data, 0);
            break;
        case 2471:
            SetMouthAnimation(data, 2, 0);
            break;
        case 2561:
            HoldMouth(self, data, 0);
            break;
        case 2571:
            SetEyeAnimation(data, 2, 0);
            break;
        case 2591:
            SetMouthAnimation(data, 2, 0);
            break;
        case 2661:
            HoldMouth(self, data, 0);
            break;
        case 2691:
            SetMouthAnimation(data, 2, 0);
            break;
        case 2751:
            HoldMouth(self, data, 0);
            break;
        case 2761:
            SetEyeAnimation(data, 2, 0);
            break;
        case 2771:
            SetMouthAnimation(data, 2, 0);
            break;
        case 2811:
            HoldMouth(self, data, 0);
            break;
        case 2851:
            self->animation = 8;
            data->motionCueIndicesData.animation.animationFlags |= SCENE_ACTOR_HOLD_FRAME;
            SetEyeAnimation(data, 3, 0);
            break;
        case 2861:
            data->motionCueIndicesData.animation.animationFlags &= ~SCENE_ACTOR_HOLD_FRAME;
            break;
        case 2961:
            self->animation = 9;
            SetEyeAnimation(data, 2, 0);
            SetMouthAnimation(data, 2, 0);
            break;
        case 3121:
            HoldMouth(self, data, 0);
            break;
        case 3151:
            SetMouthAnimation(data, 2, 0);
            break;
        case 3391:
            HoldMouth(self, data, 0);
            break;
        case 3421:
            SetMouthAnimation(data, 2, 0);
            break;
        case 3611:
            HoldMouth(self, data, 0);
            break;
        case 3641:
            SetMouthAnimation(data, 2, 0);
            break;
        case 3781:
            HoldMouth(self, data, 0);
            break;
    }
}

/* 0x800E9ED4 */
void UpdateYunaBody_Stage52(Actor *self)
{
    uint16_t floorHeight;
    ShortVector shadowCenter;

    SceneActorData *motion = (SceneActorData *)&self->data;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_yunaBodyStage52Variants[self->variant](self, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        self->velocity.x += self->acceleration.x;
        self->velocity.z += self->acceleration.z;
        if (self->velocity.x != 0 || self->velocity.z != 0) {
            MoveEntityLocal((struct EntityBody *)self, self->velocity.x, 0, self->velocity.z);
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

/* 0x800EE0E8 */
void YunaBody_SulphurBottomDeck_AnimateOnCues(Actor *self, EventScene *scene)
{
    uint8_t step;
    SceneActorData *data = SCENE_ACTOR_DATA(self);
    step = self->step;
    switch (step) {
        case 0:
            if (scene->cue == 0 && scene->cueTime == 133) {
                data->shadowXData.key.primaryKey = 1;
                self->step = 1;
            }
            break;
        case 1:
            if (scene->cue == 1 && scene->cueTime == 235) {
                self->animation = 2;
                self->step = 2;
                return;
            }
            break;
        case 2:
            if (scene->cue == 2 && scene->cueTime == 788) {
                self->animation = 3;
                self->step = 3;
                return;
            }
            break;
    }
}

/* 0x800EDFD0 */
void YunaBody_SulphurBottomDeck_Init(Actor *self, struct EventScene *scene)
{
    SceneActorData *track;
    int attached;
    attached = AttachEntityModelDefault(self);
    if (attached == 0) {
        RemoveActor(self);
        return;
    }
    self->flags |= ENTITY_VISIBLE;
    self->animation = 1;
    self->previousAnimation = ANIMATION_NONE;
    SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
    SetModelPartTransparency(self, 5, 1, 0);
    SetModelPartTransparency(self, 8, 1, 0);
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
    track->shadowXData.key.primaryKey = 0;
    InitializeDualMotionTrack(track, g_yunaBodySulphurBottomDeckEyeAnimations,
                              g_yunaBodySulphurBottomDeckMouthAnimations);
    SetEyeAnimation(track, 0, 0);
    SetMouthAnimation(track, 0, 0);
    self->state = 1;
    self->step = 0;
    ENTITY_RESET_PHASE(self);
}

/* 0x800EDEA0 */
void UpdateYunaBody_SulphurBottomDeck(Actor *self)
{
    JakkoSceneData *motion = JAKKO_SCENE_DATA(self);
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_yunaBodySulphurBottomDeckStates[self->state](self, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        if (self->animation == self->previousAnimation) {
            if (motion->shadowXData.scene.sceneFlag != 0) {
                StepPrimaryAnimation(self);
            }
        } else {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
        }
    }
    if ((self->flags & ENTITY_VISIBLE) != 0) {
        AddShadow((struct EntityBody *)self, 48, 352, 0);
    }
    AdvanceFaceAnimation(self, &motion->face);
}

/* 0x800EC9EC */
void YunaBody_Stage1C_RunSceneStepAndAnimate(Actor *self)
{
    g_yunaBodyStage1CSceneSteps[self->variant][g_eventSceneStep](self);
    if (self->animation == self->previousAnimation) {
        StepPrimaryAnimation(self);
        return;
    }
    SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
}

/* 0x800ECAE0 */
void YunaBody_Stage1C_Variant0_TalkOnCue1(Actor *self)
{
    switch ((uint32_t)g_eventSceneFrame) {
        case 0:
            *(uint16_t *)&g_yunaBodyMotionTrack->motionCueIndicesData.motionCueIndices[0] = 0;
            break;
        case 1826:
            self->animation = 1;
            break;
    }
    StepYunaBodyMotionScript(g_yunaBodyStage1CVariant0EyeCues, g_yunaBodyStage1CVariant0MouthCues);
}

/* 0x800EC838 */
void UpdateYunaBody_Stage1C(Actor *self)
{
    g_yunaBodyMotionTrack = (SceneActorData *)&self->data;
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_yunaBodyStage1CStates[self->state](self);
}

/* 0x800EC8DC */
void YunaBody_Stage1C_Init(Actor *self)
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
    InitializeDualMotionTrack(g_yunaBodyMotionTrack, g_yunaBodyStage1CEyeAnimations, g_yunaBodyStage1CMouthAnimations);
    SetEyeAnimation(g_yunaBodyMotionTrack, 0, 0);
    SetMouthAnimation(g_yunaBodyMotionTrack, 0, 0);
    SetModelPartTransparency(self, 5, 1, 0);
    SetModelPartTransparency(self, 8, 1, 0);
    YunaBody_Stage1C_RunSceneStepAndAnimate(self);
    ENTITY_START_STATE(self, 1);
}

/* 0x800ECB40 */
void YunaBody_Stage1C_Variant0_HopForwardOnCue2(Actor *self)
{
    uint8_t oldFlags;
    switch (g_eventSceneFrame) {
        case 0:
            *(uint16_t *)&g_yunaBodyMotionTrack->motionCueIndicesData.animationStart = 0;
            self->animation = 2;
            self->velocity.z = -256;
            self->velocity.y = 0;
            self->acceleration.y = 0;
            self->phase = 0;
            break;
        case 5:
            self->velocity.y = -1024;
            self->acceleration.y = 192;
            self->airborne = 1;
            self->phase++;
            break;
        case 30:
            oldFlags = self->flags;
            self->velocity.z = 0;
            self->velocity.y = 0;
            self->acceleration.y = 0;
            self->airborne = 0;
            self->flags = oldFlags & ~ENTITY_VISIBLE;
            break;
    }
    self->velocity.y += self->acceleration.y;
    MoveEntityLocal((struct EntityBody *)self, self->velocity.x, self->velocity.y, self->velocity.z);
    StepYunaBodyMotionScript(g_yunaBodyStage1CVariant0EyeCues, g_yunaBodyStage1CVariant0MouthCues);
}

/* 0x800ECA94 */
void YunaBody_Stage1C_Variant0_TalkOnCue0(Actor *self)
{
    if (g_eventSceneFrame == 0) {
        *(uint16_t *)&g_yunaBodyMotionTrack->motionCueIndicesData.motionCueIndices[0] = 0;
        self->animation = 0;
    }
    StepYunaBodyMotionScript(g_yunaBodyStage1CVariant0EyeCues, g_yunaBodyStage1CVariant0MouthCues);
}

/* 0x800E8418 */
void YunaBody_MotherZoneF_WaitForCue3ToEnd(Actor *self, EventScene *scene)
{
    if (scene->cue != 3) {
        ENTITY_START_STATE(self, 2);
    }
}
