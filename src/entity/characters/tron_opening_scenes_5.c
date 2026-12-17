#include "callbacks_entity.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "scene_entity_functions.h"
#include "world_functions.h"

/* 0x800E9DA8 */
void Tron_SceneRandomIdle(Actor *self)
{
    int randomValue;
    switch (g_eventSceneFrame) {
        case 0:
            g_tronMotionTrack->motionCueIndicesData.motionCueIndicesPair = 0;
            self->phase = 0;
            *(signed char *)&self->parts[7].display |= PART_HIDDEN;
            *(signed char *)&self->parts[12].display |= PART_HIDDEN;
            *(signed char *)&self->parts[13].display |= PART_HIDDEN;
            self->parts[11].display &= ~PART_HIDDEN;
            randomValue = NEXT_RANDOM2();
            self->subPhase = ((randomValue & 3) + 1) * 5;
            self->animation = 1;
            break;
        case 492:
            self->phase = 2;
            self->animation = 2;
            break;
    }
    switch (self->phase) {
        case 0:
            if ((*(signed char *)&self->animationStatus & ANIMATION_FINISHED) != 0 && --self->subPhase == 0) {
                self->animation = 0;
                randomValue = NEXT_RANDOM2();
                self->subPhase = (randomValue & 0x1f) + 30;
                self->phase = 1;
            }
            break;
        case 1:
            if (--self->subPhase == 0) {
                self->animation = 1;
                randomValue = NEXT_RANDOM2();
                self->subPhase = ((randomValue & 3) + 1) * 5;
                self->phase = 0;
            }
            break;
    }
    Tron_AdvanceMotionScript(g_tronSceneRandomIdleEyeCues, g_tronSceneRandomIdleMouthCues);
}

/* 0x800F3F18 */
FaceCue g_tronSceneRandomIdleEyeCues[3] = {
    /* 0 */ { 0, 3, 0 },
    /* 1 */ { 536, 6, 0 },
    /* 2 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F3F24 */
FaceCue g_tronSceneRandomIdleMouthCues[11] = {
    /* 0 */ { 0, 5, 0 },
    /* 1 */ { 96, 7, 0 },
    /* 2 */ { 145, 5, 0 },
    /* 3 */ { 160, 7, 0 },
    /* 4 */ { 242, 5, 0 },
    /* 5 */ { 500, 4, 0 },
    /* 6 */ { 530, 7, 0 },
    /* 7 */ { 536, 5, 0 },
    /* 8 */ { 546, 7, 0 },
    /* 9 */ { 570, 5, 0 },
    /* 10 */ { FACE_CUES_END, 0, 0 },
};
