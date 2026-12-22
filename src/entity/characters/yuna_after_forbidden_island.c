#include "entity.h"
#include "event_scene_views.h"
#include "face_animation.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "player.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "yuna_after_forbidden_island_scene.h"
#include "yuna_scene_motion.h"

/* 0x800F4128 */
FaceCue g_yunaAfterForbiddenIslandVariant0EyeCues[2] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F4130 */
FaceCue g_yunaAfterForbiddenIslandVariant0MouthCues[2] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800EA8B0 */
void StepYunaMotionScript(FaceCue *eyeCues, FaceCue *mouthCues)
{
    FaceCue *cue;
    int i;
    FaceCue *cues[2];
    cues[0] = eyeCues + g_yunaMotionTrack->motionCueIndicesData.motionCueIndices[0];
    cues[1] = mouthCues + g_yunaMotionTrack->motionCueIndicesData.motionCueIndices[1];
    i = 0;
    do {
        cue = cues[i];
        if (cue->frame != FACE_CUES_END && cue->frame == g_eventSceneFrame) {
            if (i != 0) {
                SetMouthAnimation(g_yunaMotionTrack, cue->animation, cue->step);
            } else {
                SetEyeAnimation(g_yunaMotionTrack, cues[0]->animation, cues[0]->step);
            }
            g_yunaMotionTrack->motionCueIndicesData.motionCueIndices[i]++;
        }
        i++;
    } while (i < 2);
}

/* 0x800EA514 */
void Yuna_AfterForbiddenIsland_Variant0_TalkOnCue0(Actor *self)
{
    int entityFloorHeight;
    if (g_eventSceneFrame == 0) {
        g_yunaMotionTrack->motionCueIndicesData.motionCueIndicesPair = 0;
        self->animation = 0;
    }
    entityFloorHeight = GetEntityFloorHeight(self);
    self->position.components.y.value = entityFloorHeight << 16;
    StepYunaMotionScript(g_yunaAfterForbiddenIslandVariant0EyeCues, g_yunaAfterForbiddenIslandVariant0MouthCues);
}

/* 0x800EA7B8 */
void Yuna_AfterForbiddenIsland_Variant0_FlyAwayOnCue3(Actor *self)
{
    switch (g_eventScene.actorTimeData.actor.actorTime) {
        case 0:
            g_yunaMotionTrack->motionCueIndicesData.motionCueIndicesPair = 0;
            self->animation = 9;
            self->rotation.roll = -256;
            self->velocity.z = -2048;
            self->acceleration.x = 0;
            self->acceleration.z = 0;
            break;
        case 30:
            self->acceleration.x = -12;
            break;
        case 50:
            self->acceleration.z = -32;
            break;
        case 70:
            self->acceleration.x = 0;
            break;
        case 85:
            self->acceleration.z = 0;
    }
    self->rotation.pitch += self->acceleration.x;
    self->rotation.roll += self->acceleration.z;
    MoveEntityByRotation((EntityBody *)self, self->velocity.x, self->velocity.y, self->velocity.z);
    StepYunaMotionScript(g_yunaAfterForbiddenIslandVariant0EyeCues, g_yunaAfterForbiddenIslandVariant0MouthCues);
}

/* 0x800EA664 */
void Yuna_AfterForbiddenIsland_Variant0_LeapOffOnCue2(Actor *self)
{
    uint8_t oldFlags;
    int entityFloorHeight;
    switch (g_eventSceneFrame) {
        case 0:
            g_yunaMotionTrack->motionCueIndicesData.motionCueIndicesPair = 0;
            self->velocity.z = 0;
            self->velocity.y = 0;
            self->acceleration.y = 0;
            self->phase = 0;
            break;
        case 60:
            oldFlags = self->flags;
            self->velocity.z = 0;
            self->velocity.y = 0;
            self->acceleration.y = 0;
            self->airborne = 0;
            self->flags = oldFlags & ~ENTITY_VISIBLE;
            break;
    }
    switch (self->phase) {
        case 0:
            self->animation = 7;
            self->velocity.z = -256;
            self->phase++;
            break;
        case 1:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) == 0) {
                break;
            }
            self->animation = 8;
            self->velocity.y = -1024;
            self->acceleration.y = 192;
            self->airborne = 1;
            self->phase++;
            break;
    }
    self->velocity.y += self->acceleration.y;
    MoveEntityLocal((EntityBody *)self, self->velocity.x, self->velocity.y, self->velocity.z);
    if (self->phase != 2) {
        entityFloorHeight = GetEntityFloorHeight(self);
        self->position.components.y.value = entityFloorHeight << 16;
    }
    StepYunaMotionScript(g_yunaAfterForbiddenIslandVariant0EyeCues, g_yunaAfterForbiddenIslandVariant0MouthCues);
}

/* 0x800EA578 */
void Yuna_AfterForbiddenIsland_Variant0_TalkOnCue1(Actor *self)
{
    int entityFloorHeight;
    switch (g_eventSceneFrame) {
        case 0:
            g_yunaMotionTrack->motionCueIndicesData.motionCueIndicesPair = 0;
            break;
        case 30:
            self->animation = 1;
            break;
        case 520:
            self->animation = 2;
            break;
        case 1123:
            self->animation = 3;
            break;
        case 1620:
            self->animation = 4;
            break;
        case 1725:
            self->animation = 5;
            break;
        case 1826:
            self->animation = 6;
            break;
    }
    entityFloorHeight = GetEntityFloorHeight(self);
    self->position.components.y.value = entityFloorHeight << 16;
    StepYunaMotionScript(g_yunaAfterForbiddenIslandVariant0Cue1EyeCues,
                         g_yunaAfterForbiddenIslandVariant0Cue1MouthCues);
}

/* 0x800F4138 */
FaceCue g_yunaAfterForbiddenIslandVariant0Cue1EyeCues[9] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { 120, 1, 0 },
    /* 2 */ { 520, 2, 0 },
    /* 3 */ { 620, 3, 0 },
    /* 4 */ { 1228, 4, 0 },
    /* 5 */ { 1268, 5, 0 },
    /* 6 */ { 1410, 6, 0 },
    /* 7 */ { 1725, 7, 0 },
    /* 8 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F415C */
FaceCue g_yunaAfterForbiddenIslandVariant0Cue1MouthCues[33] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { 30, 0, 0 },
    /* 2 */ { 62, 1, 0 },
    /* 3 */ { 128, 0, 0 },
    /* 4 */ { 520, 3, 0 },
    /* 5 */ { 570, 0, 0 },
    /* 6 */ { 620, 3, 0 },
    /* 7 */ { 710, 0, 0 },
    /* 8 */ { 750, 3, 0 },
    /* 9 */ { 795, 0, 0 },
    /* 10 */ { 810, 3, 0 },
    /* 11 */ { 880, 0, 0 },
    /* 12 */ { 890, 3, 0 },
    /* 13 */ { 940, 0, 0 },
    /* 14 */ { 965, 3, 0 },
    /* 15 */ { 1020, 0, 0 },
    /* 16 */ { 1228, 4, 0 },
    /* 17 */ { 1240, 0, 0 },
    /* 18 */ { 1268, 5, 0 },
    /* 19 */ { 1320, 0, 0 },
    /* 20 */ { 1338, 5, 0 },
    /* 21 */ { 1400, 0, 0 },
    /* 22 */ { 1410, 4, 0 },
    /* 23 */ { 1425, 0, 0 },
    /* 24 */ { 1620, 1, 0 },
    /* 25 */ { 1640, 0, 0 },
    /* 26 */ { 1650, 1, 0 },
    /* 27 */ { 1685, 0, 0 },
    /* 28 */ { 1725, 6, 0 },
    /* 29 */ { 1735, 7, 0 },
    /* 30 */ { 1748, 6, 0 },
    /* 31 */ { 1770, 7, 0 },
    /* 32 */ { FACE_CUES_END, 0, 0 },
};
