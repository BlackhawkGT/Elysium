#include "callbacks_entity.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_model_parts.h"
#include "face_animation.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "model_animation.h"
#include "player.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "sera_after_forbidden_island.h"
#include "sera_scene.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "work_point.h"

/* 0x800EC514 */
void Sera_AfterForbiddenIsland_Variant0_PlayAnimations3To5(Actor *self)
{
    switch (g_eventSceneFrame) {
        case 0:
            *(uint16_t *)&g_seraAfterForbiddenIslandMotionTrack->faceCues[0] = 0;
            self->animation = 3;
            g_seraAfterForbiddenIslandMotionTrack->animationFrame = 115;
            break;
        case 40:
            self->animation = 4;
            break;
        case 77:
            self->animation = 5;
            break;
    }
    Sera_AfterForbiddenIsland_AdvanceMotionScript(g_seraAfterForbiddenIslandVariant0Cue7EyeCues,
                                                  g_seraAfterForbiddenIslandVariant0Cue7MouthCues);
}

/* 0x800EBEF0 */
void UpdateSera_AfterForbiddenIsland(Actor *self)
{
    g_seraAfterForbiddenIslandMotionTrack = SERA_AFTER_ISLAND_DATA(&self->data);
    self->previousAnimation = self->animation;
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->tint = ENTITY_TINT_NORMAL;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_seraAfterForbiddenIslandStates[self->state](self);
}

/* 0x800EC07C */
void Sera_AfterForbiddenIsland_RunVariantSceneStep(Actor *self)
{
    g_seraAfterForbiddenIslandSceneSteps[self->variant][g_eventSceneStep](self);
    if (self->animation == self->previousAnimation) {
        StepPrimaryAnimation(self);
    } else {
        SetPrimaryAnimationFrameAndUpdate(self, self->animation, g_seraAfterForbiddenIslandMotionTrack->animationFrame);
        g_seraAfterForbiddenIslandMotionTrack->animationFrame = 0;
    }
    AdvanceFaceAnimation(self, &g_seraAfterForbiddenIslandMotionTrack->face);
}

/* 0x800EC5A4 */
void Sera_AfterForbiddenIsland_Variant1_PlayAnimations6To8(Actor *self)
{
    switch (g_eventSceneFrame) {
        case 0:
            *(uint16_t *)&g_seraAfterForbiddenIslandMotionTrack->faceCues[0] = 0;
            self->position.components.y.value = GetEntityFloorHeight((EntityBody *)self) << 16;
            self->animation = 6;
            break;
        case 20:
            self->animation = 7;
            break;
        case 248:
            self->animation = 8;
            break;
    }
    Sera_AfterForbiddenIsland_AdvanceMotionScript(g_seraAfterForbiddenIslandVariant1Cue0EyeCues,
                                                  g_seraAfterForbiddenIslandVariant1Cue0MouthCues);
}

/* 0x800F4750 */
FaceCue g_seraAfterForbiddenIslandVariant1Cue0EyeCues[5] = {
    /* 0 */ { 0, 7, 0 },
    /* 1 */ { 20, 8, 0 },
    /* 2 */ { 248, 4, 0 },
    /* 3 */ { 425, 5, 0 },
    /* 4 */ { FACE_CUES_END },
};

/* 0x800F4764 */
FaceCue g_seraAfterForbiddenIslandVariant1Cue0MouthCues[10] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { 248, 1, 0 },
    /* 2 */ { 310, 0, 0 },
    /* 3 */ { 331, 1, 0 },
    /* 4 */ { 373, 0, 0 },
    /* 5 */ { 425, 1, 0 },
    /* 6 */ { 437, 0, 0 },
    /* 7 */ { 450, 1, 0 },
    /* 8 */ { 474, 0, 0 },
    /* 9 */ { FACE_CUES_END },
};

/* 0x800F473C */
FaceCue g_seraAfterForbiddenIslandVariant0Cue7EyeCues[3] = {
    /* 0 */ { 0, 2, 0 },
    /* 1 */ { 107, 3, 0 },
    /* 2 */ { FACE_CUES_END },
};

/* 0x800F4748 */
FaceCue g_seraAfterForbiddenIslandVariant0Cue7MouthCues[2] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { FACE_CUES_END },
};

extern FaceCue g_seraAfterForbiddenIslandVariant0Cue3EyeCues[3];
extern FaceCue g_seraAfterForbiddenIslandVariant0Cue3MouthCues[2];

/* 0x800EC2AC */
void Sera_AfterForbiddenIsland_Variant0_PlayAnimations0And1(Actor *self)
{
    switch (g_eventSceneFrame) {
        case 0:
            *(uint16_t *)&g_seraAfterForbiddenIslandMotionTrack->faceCues[0] = 0;
            self->animation = 0;
            *g_packedPose = 0;
            g_workPoint.result.x = 0;
            Sera_AfterForbiddenIsland_SpawnCutsceneLightAtPart(self, &g_workPoint);
            break;
        case 30:
            self->animation = 1;
            break;
    }
    Sera_AfterForbiddenIsland_AdvanceMotionScript(g_seraAfterForbiddenIslandVariant0Cue3EyeCues,
                                                  g_seraAfterForbiddenIslandVariant0Cue3MouthCues);
}

/* 0x800EC150 */
void Sera_AfterForbiddenIsland_Variant0_TalkWithLightOnCue0(Actor *self)
{
    if (g_eventSceneFrame == 0) {
        *(uint16_t *)&g_seraAfterForbiddenIslandMotionTrack->faceCues[0] = 0;
        self->animation = 0;
        *g_packedPose = 0;
        g_workPoint.result.x = 0;
        Sera_AfterForbiddenIsland_SpawnCutsceneLightAtPart(self, &g_workPoint);
    }
    Sera_AfterForbiddenIsland_AdvanceMotionScript(g_seraAfterForbiddenIslandVariant0EyeCues,
                                                  g_seraAfterForbiddenIslandVariant0MouthCues);
}

/* 0x800EC1B8 */
void Sera_AfterForbiddenIsland_Variant0_TalkWithLightOnCue1(Actor *self)
{
    if (g_eventSceneFrame == 0) {
        *(uint16_t *)&g_seraAfterForbiddenIslandMotionTrack->faceCues[0] = 0;
        self->animation = 0;
        *g_packedPose = 0;
        g_workPoint.result.x = 0;
        Sera_AfterForbiddenIsland_SpawnCutsceneLightAtPart(self, &g_workPoint);
    }
    Sera_AfterForbiddenIsland_AdvanceMotionScript(g_seraAfterForbiddenIslandVariant0EyeCues,
                                                  g_seraAfterForbiddenIslandVariant0MouthCues);
}

/* 0x800EC220 */
void Sera_AfterForbiddenIsland_Variant0_RiseWithLight(Actor *self)
{
    self->position.components.y.value += self->velocity.y << 12;
    if (g_eventSceneFrame == 0) {
        *(uint16_t *)&g_seraAfterForbiddenIslandMotionTrack->faceCues[0] = 0;
        self->animation = 0;
        self->velocity.y = 8;
        *g_packedPose = 0;
        g_workPoint.result.x = 0;
        Sera_AfterForbiddenIsland_SpawnCutsceneLightAtPart(self, &g_workPoint);
    }
    Sera_AfterForbiddenIsland_AdvanceMotionScript(g_seraAfterForbiddenIslandVariant0EyeCues,
                                                  g_seraAfterForbiddenIslandVariant0MouthCues);
}

/* 0x800EC334 */
void Sera_AfterForbiddenIsland_Variant0_PlayAnimations1And2(Actor *self)
{
    switch (g_eventSceneFrame) {
        case 0:
            *(uint16_t *)&g_seraAfterForbiddenIslandMotionTrack->faceCues[0] = 0;
            self->animation = 1;
            g_seraAfterForbiddenIslandMotionTrack->animationFrame = 19;
            *g_packedPose = 0;
            g_workPoint.result.x = 0;
            Sera_AfterForbiddenIsland_SpawnCutsceneLightAtPart(self, &g_workPoint);
            break;
        case 40:
            self->animation = 2;
            break;
    }
    Sera_AfterForbiddenIsland_AdvanceMotionScript(g_seraAfterForbiddenIslandVariant0Cue4EyeCues,
                                                  g_seraAfterForbiddenIslandVariant0Cue4MouthCues);
}

/* 0x800EC3CC */
void Sera_AfterForbiddenIsland_Variant0_StandOnFloor(Actor *self)
{
    if (g_eventSceneFrame == 0) {
        *(uint16_t *)&g_seraAfterForbiddenIslandMotionTrack->faceCues[0] = 0;
        self->animation = 2;
        g_seraAfterForbiddenIslandMotionTrack->animationFrame = 10;
        self->position.components.y.value = GetEntityFloorHeight((EntityBody *)self) << 16;
        *g_packedPose = 0;
        g_workPoint.result.x = 0;
        Sera_AfterForbiddenIsland_SpawnCutsceneLightAtPart(self, &g_workPoint);
    }
    Sera_AfterForbiddenIsland_AdvanceMotionScript(g_seraAfterForbiddenIslandVariant0EyeCues,
                                                  g_seraAfterForbiddenIslandVariant0MouthCues);
    AddShadow((EntityBody *)self, 32, 256, 0);
}

/* 0x800EC64C */
void Sera_AfterForbiddenIsland_Variant1_PlayAnimations6And7(Actor *self)
{
    switch (g_eventSceneFrame) {
        case 0:
            *(uint16_t *)&g_seraAfterForbiddenIslandMotionTrack->faceCues[0] = 0;
            self->position.components.y.value = GetEntityFloorHeight((EntityBody *)self) << 16;
            self->animation = 6;
            break;
        case 189:
            self->animation = 7;
            break;
        /* Any number above 189 compiles the same here. */
        case 190:
            break;
    }
    Sera_AfterForbiddenIsland_AdvanceMotionScript(g_seraAfterForbiddenIslandVariant1Cue1EyeCues,
                                                  g_seraAfterForbiddenIslandVariant1Cue1MouthCues);
}

extern FaceAnimation g_seraAfterForbiddenIslandEyeAnimations[];
extern FaceAnimation g_seraAfterForbiddenIslandMouthAnimations[];

/* 0x800EBF94 */
void Sera_AfterForbiddenIsland_Init(Actor *self)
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
    InitializeDualMotionTrack(g_seraAfterForbiddenIslandMotionTrack, g_seraAfterForbiddenIslandEyeAnimations,
                              g_seraAfterForbiddenIslandMouthAnimations);
    SetEyeAnimation(g_seraAfterForbiddenIslandMotionTrack, 0, 0);
    SetMouthAnimation(g_seraAfterForbiddenIslandMotionTrack, 0, 0);
    Sera_AfterForbiddenIsland_RunVariantSceneStep(self);
    ENTITY_START_STATE(self, 1);
}

/* 0x800EC6C8 */
void Sera_AfterForbiddenIsland_AdvanceMotionScript(FaceCue *eyeCues, FaceCue *mouthCues)
{
    FaceCue *cue;
    int i;
    FaceCue *nextCues[2];
    nextCues[0] = eyeCues + g_seraAfterForbiddenIslandMotionTrack->faceCues[0];
    nextCues[1] = mouthCues + g_seraAfterForbiddenIslandMotionTrack->faceCues[1];
    for (i = 0; i < 2; i++) {
        cue = nextCues[i];
        if (cue->frame != FACE_CUES_END && cue->frame == g_eventSceneFrame) {
            if (i != 0) {
                SetMouthAnimation(g_seraAfterForbiddenIslandMotionTrack, cue->animation, cue->step);
            } else {
                SetEyeAnimation(g_seraAfterForbiddenIslandMotionTrack, nextCues[0]->animation, nextCues[0]->step);
            }
            g_seraAfterForbiddenIslandMotionTrack->faceCues[i]++;
        }
    }
}

extern FaceCue g_seraAfterForbiddenIslandVariant0Cue6EyeCues[2];
extern FaceCue g_seraAfterForbiddenIslandVariant0Cue6MouthCues[2];

/* 0x800EC470 */
void Sera_AfterForbiddenIsland_Variant0_PlayAnimation3WithLight(Actor *self)
{
    if (g_eventSceneFrame == 0) {
        *(uint16_t *)&g_seraAfterForbiddenIslandMotionTrack->faceCues[0] = 0;
        self->animation = 3;
        *g_packedPose = 0;
        g_workPoint.result.x = 0;
        Sera_AfterForbiddenIsland_SpawnCutsceneLightAtPart(self, &g_workPoint);
        g_seraAfterForbiddenIslandMotionTrack->light->variant = 1;
    }
    Sera_AfterForbiddenIsland_AdvanceMotionScript(g_seraAfterForbiddenIslandVariant0Cue6EyeCues,
                                                  g_seraAfterForbiddenIslandVariant0Cue6MouthCues);
    AddShadow((EntityBody *)self, 32, 256, 0);
}

/* 0x800EC7B4 */
void Sera_AfterForbiddenIsland_SpawnCutsceneLightAtPart(Actor *self, HeadingVector *unusedPoint)
{
    Unit *effect;
    PartPosition *modelPartPosition;
    effect = CreateStageUnit();
    if (effect != 0) {
        effect->flags = ENTITY_ACTIVE;
        effect->type = 0x19;
        effect->subtype = 3;
        effect->variant = 0;
        effect->spawnFlags |= SPAWN_LATE_UPDATE;
        modelPartPosition = GetModelPartPosition(self, 10);
        *(PartPosition **)&effect->spawn.spawnerPartPosition = modelPartPosition;
        effect->position.x = 0;
        effect->position.y = 0;
        effect->position.z = 0;
        g_seraAfterForbiddenIslandMotionTrack->light = effect;
    }
}
