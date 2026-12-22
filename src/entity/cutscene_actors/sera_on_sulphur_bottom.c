#include "entity.h"
#include "entity_animation_functions.h"
#include "face_animation.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "player.h"
#include "scene_actors.h"
#include "scene_entity_functions.h"
#include "sera_on_sulphur_bottom_scene.h"
#include "sera_scene.h"
#include "struct_copies.h"

/* 0x800ECD28 */
void UpdateSeraOnSulphurBottom(Actor *self)
{
    g_seraOnSulphurBottomMotionTrack = (SceneActorData *)&self->data;
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_seraOnSulphurBottomStates[self->state](self);
}

/* 0x800ECDCC */
void SeraOnSulphurBottom_Init(Actor *self)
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
    ZeroWordRange(&self->data, &SCENE_ACTOR_DATA(self)->heldFrame);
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
    InitializeDualMotionTrack(g_seraOnSulphurBottomMotionTrack, g_seraOnSulphurBottomEyeAnimations,
                              g_seraOnSulphurBottomMouthAnimations);
    SetEyeAnimation(g_seraOnSulphurBottomMotionTrack, 0, 0);
    ENTITY_START_STATE(self, 1);
    SeraOnSulphurBottom_RunVariantSceneStep(self);
}

/* 0x800ED088 */
void SeraOnSulphurBottom_AdvanceMotionScript(FaceCue *primaryKeys, FaceCue *secondaryKeys)
{
    FaceCue *key;
    int i;
    FaceCue *nextKeys[2];
    nextKeys[0] = primaryKeys + (uint32_t)g_seraOnSulphurBottomMotionTrack->motionCueIndicesData.motionCueIndices[0];
    nextKeys[1] = secondaryKeys + (uint32_t)g_seraOnSulphurBottomMotionTrack->motionCueIndicesData.motionCueIndices[1];
    i = 0;
    do {
        key = nextKeys[i];
        if (key->frame != FACE_CUES_END && key->frame == g_eventSceneFrame) {
            if (i == 0) {
                SetEyeAnimation(g_seraOnSulphurBottomMotionTrack, nextKeys[0]->animation, nextKeys[0]->step);
            }
            g_seraOnSulphurBottomMotionTrack->motionCueIndicesData.motionCueIndices[i]++;
        }
        i++;
    } while (i < 2);
}

/* 0x800ECEA4 */
void SeraOnSulphurBottom_RunVariantSceneStep(Actor *self)
{
    g_seraOnSulphurBottomSceneSteps[self->variant][g_eventSceneStep](self);
    if (self->animation == self->previousAnimation) {
        StepPrimaryAnimation(self);
    } else {
        SetPrimaryAnimationFrameAndUpdate(self, self->animation, 0);
    }
    AdvanceFaceAnimation(self, &g_seraOnSulphurBottomMotionTrack->faceData.face);
}

/* 0x800ECF5C */
void SeraOnSulphurBottom_Variant0_TalkOnCue1(Actor *self)
{
    if (g_eventSceneFrame == 0) {
        self->animation = 0;
    }
    SeraOnSulphurBottom_AdvanceMotionScript(g_seraOnSulphurBottomVariant0EyeCues,
                                            g_seraOnSulphurBottomVariant0MouthCues);
}

/* 0x800ECF98 */
void SeraOnSulphurBottom_Variant0_TalkOnCue2(Actor *self)
{
    if (g_eventSceneFrame == 0) {
        self->animation = 0;
    }
    SeraOnSulphurBottom_AdvanceMotionScript(g_seraOnSulphurBottomVariant0EyeCues,
                                            g_seraOnSulphurBottomVariant0MouthCues);
}

/* 0x800ECFD4 */
void SeraOnSulphurBottom_Variant0_TalkOnCue3(Actor *self)
{
    if (g_eventSceneFrame == 0) {
        self->animation = 0;
    }
    SeraOnSulphurBottom_AdvanceMotionScript(g_seraOnSulphurBottomVariant0EyeCues,
                                            g_seraOnSulphurBottomVariant0MouthCues);
}

/* 0x800ED010 */
void SeraOnSulphurBottom_Variant0_TalkOnCue4(Actor *self)
{
    if (g_eventSceneFrame == 0) {
        self->animation = 0;
    }
    SeraOnSulphurBottom_AdvanceMotionScript(g_seraOnSulphurBottomVariant0EyeCues,
                                            g_seraOnSulphurBottomVariant0MouthCues);
}

/* 0x800ED04C */
void SeraOnSulphurBottom_Variant0_TalkOnCue5(Actor *self)
{
    if (g_eventSceneFrame == 0) {
        self->animation = 0;
    }
    SeraOnSulphurBottom_AdvanceMotionScript(g_seraOnSulphurBottomVariant0EyeCues,
                                            g_seraOnSulphurBottomVariant0MouthCues);
}
