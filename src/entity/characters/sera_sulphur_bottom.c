#include "angles.h"
#include "callbacks_entity.h"
#include "character_functions.h"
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
#include "jagd_krabbe.h"
#include "player.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "scene_entity_functions.h"
#include "sera_sulphur_scene.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "tron_story.h"
#include "weapon_functions.h"
#include "world_functions.h"

extern ActorSceneFunc g_seraAfterGeetzBattleVariants[1];

extern Handler g_seraSulphurBottomStates[];

/* 0x800F9750 */
FaceCue g_seraSulphurBottomEyeCues[3] = {
    { 0, 0, 0 },
    { 670, 1, 0 },
    { FACE_CUES_END },
};

/* 0x800F975C */
FaceCue g_seraSulphurBottomMouthCues[9] = {
    { 0, 0, 0 },   { 130, 1, 0 }, { 228, 3, 0 }, { 280, 0, 0 },     { 300, 2, 0 },
    { 323, 0, 0 }, { 670, 2, 0 }, { 915, 0, 0 }, { FACE_CUES_END },
};

extern ActorSceneFunc g_seraSulphurBottomVariants[];

/* 0x800E8390 */
void AdvanceMotionTrackCues(Actor *self, FaceCue *eyeCues, FaceCue *mouthCues)
{
    SceneActorData *track = SCENE_ACTOR_DATA(self);
    FaceCue *cue;
    int i;
    FaceCue *nextCues[2];
    nextCues[0] = eyeCues + track->shadowXData.key.primaryKey;
    nextCues[1] = mouthCues + track->shadowXData.key.secondaryKey;
    for (i = 0; i < 2; i++) {
        cue = nextCues[i];
        if (cue->frame != FACE_CUES_END && cue->frame == g_eventSceneFrame) {
            if (i != 0) {
                SetMouthAnimation(track, cue->animation, cue->step);
            } else {
                SetEyeAnimation(track, nextCues[0]->animation, nextCues[0]->step);
            }
            track->shadowXData.keyIndices[i]++;
        }
    }
}

/* 0x800EE7C4 */
void Sera_SulphurBottom_Init(Actor *self, EventScene *scene)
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
    track->shadowXData.key.cuePlayed = 0;
    track->shadowXData.keys = 0;
    InitializeDualMotionTrack(track, g_seraSulphurBottomEyeAnimations, g_seraSulphurBottomMouthAnimations);
    SetEyeAnimation(track, 0, 0);
    SetMouthAnimation(track, 0, 0);
    self->state = 1;
    self->step = 0;
    ENTITY_RESET_PHASE(self);
    Sera_SulphurBottom_RunVariant(self, scene);
}

/* 0x800EE694 */
void UpdateSera_SulphurBottom(Actor *self)
{
    SceneActorData *motion = SCENE_ACTOR_DATA(self);
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    self->tint = ENTITY_TINT_NORMAL;
    g_seraSulphurBottomStates[self->state](self, &g_eventScene);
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
        AddShadow((struct EntityBody *)self, 48, 352, 0);
    }
    AdvanceFaceAnimation(self, &motion->faceData.face);
}

/* 0x800EE938 */
void Sera_SulphurBottom_ApplyMotionCues(Actor *self, EventScene *scene)
{
    SceneActorData *data = SCENE_ACTOR_DATA(self);
    if ((self->step == 0) && (scene->cueTime == 660)) {
        data->shadowXData.key.cuePlayed = 1;
        self->step = 1;
    }
    AdvanceMotionTrackCues(self, g_seraSulphurBottomEyeCues, g_seraSulphurBottomMouthCues);
}

/* 0x800EE8F8 */
void Sera_SulphurBottom_RunVariant(Actor *self, EventScene *scene)
{
    g_seraSulphurBottomVariants[self->variant](self, &g_eventScene);
}

/* 0x800EA988 */
void UpdateSera_AfterGeetzBattle(Actor *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    SceneActorData *track = SCENE_ACTOR_DATA(self);

    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->previousAnimation = self->animation;
    g_seraAfterGeetzBattleVariants[self->variant](self, &g_eventScene);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        self->velocity.z += self->acceleration.z;
        if (self->velocity.z != 0) {
            MoveEntityLocal((EntityBody *)self, 0, 0, self->velocity.z);
        }
        self->position.components.y.parts.units = GetEntityFloorHeight(self);
        FIObjectOnFloor(self, self->position.components.y.parts.units); /* frame interpolation */
        AdvanceFaceAnimation(self, &track->faceData.face);
        if (self->animation != self->previousAnimation) {
            SetPrimaryAnimationFrameAndUpdate(self, self->animation,
                                              track->motionCueIndicesData.animation.animationFrame);
        } else {
            if ((track->motionCueIndicesData.animation.animationFlags &
                 (SCENE_ACTOR_HOLD_ANIMATION | SCENE_ACTOR_DRAW_SHADOW)) != 0) {
                ProcessPrimaryAnimationFrame(self);
                UpdateAnimationRootTransform(self);
            } else {
                StepPrimaryAnimation(self);
            }
        }
        AddShadow((EntityBody *)self, 48, 256, 0);
    }
}

/* 0x800EAAE8 */
void Sera_AfterGeetzBattle_TalkThenWalkAway(Actor *self, EventScene *scene)
{
    SceneActorData *track;
    track = SCENE_ACTOR_DATA(self);
    if (self->state == 0) {
        if (AttachEntityModelDefault(self) == 0) {
            RemoveActor(self);
            return;
        }
        self->collisionShape = &g_seraAfterGeetzBattleCollisionShape;
        ZeroWordRange(track, &track->heldFrame);
        ENTITY_START_STATE(self, 1);
        self->animation = 0;
        self->previousAnimation = ANIMATION_NONE;
        self->velocity.z = 0;
        self->velocity.y = 0;
        self->velocity.x = 0;
        self->acceleration.z = 0;
        self->acceleration.y = 0;
        self->acceleration.x = 0;
        track->motionCueIndicesData.animation.animationFrame = 0;
        InitializeDualMotionTrack(track, g_seraAfterGeetzBattleEyeAnimations, g_seraAfterGeetzBattleMouthAnimations);
        HoldEyes(self, track, 0);
        HoldMouth(self, track, 0);
        SetModelPartTransparency(self, 5, 1, 0);
        SetModelPartTransparency(self, 8, 1, 0);
    }
    switch (scene->cueTime) {
        case 171:
            SetEyeAnimation(track, 0, 0);
            break;
        case 1:
            SetMouthAnimation(track, 0, 0);
            break;
        case 71:
            SetMouthAnimation(track, 0, 0);
            break;
        case 189:
            SetMouthAnimation(track, 0, 0);
            break;
        case 301:
            SetMouthAnimation(track, 0, 0);
            break;
        case 33:
            HoldMouth(self, track, 0);
            break;
        case 156:
            HoldMouth(self, track, 0);
            break;
        case 281:
            HoldMouth(self, track, 0);
            break;
        case 381:
            SetEyeAnimation(track, 0, 0);
            HoldMouth(self, track, 0);
            break;
        case 512: /* Any number from 382 to 600 compiles the same here. */
        case 601:
        case 640: /* Any number from 602 to 680 compiles the same here. */
            break;
        case 681:
            self->animation = 1;
            track->motionCueIndicesData.animation.animationFrame = 0;
            break;
        case 716:
            self->animation = 2;
            track->motionCueIndicesData.animation.animationFrame = 0;
            self->rotation.heading += ANGLE_180;
            self->velocity.z = -48;
            break;
    }
}
