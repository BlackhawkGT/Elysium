#include "callbacks_entity.h"
#include "effects_small.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "scene_entity_functions.h"
#include "scene_objects.h"
#include "state_tables.h"

/* 0x800E8108 */
void Barrell_AfterForbiddenIsland_StepPartSwap(Actor *self)
{
    FaceStep *swapStep;
    signed char command;
    if ((g_barrellMotion->face.mouth.held == 0) && (g_barrellMotion->face.mouth.motions != 0)) {
        swapStep =
            g_barrellMotion->face.mouth.motions[g_barrellMotion->face.mouth.motion] + g_barrellMotion->face.mouth.step;
        if (swapStep->frame != 0) {
            self->parts[1].display |= PART_HIDDEN;
            self->parts[11].display &= ~PART_HIDDEN;
        } else {
            self->parts[11].display |= PART_HIDDEN;
            self->parts[1].display &= ~PART_HIDDEN;
        }
        g_barrellMotion->face.mouth.timer++;
        if (g_barrellMotion->face.mouth.timer >= swapStep->frames) {
            command = swapStep->command;
            switch (command) {
                case 1:
                    g_barrellMotion->face.mouth.held = 1;
                    break;
                case 2:
                    g_barrellMotion->face.mouth.step = 0;
                    break;
                case 4:
                    g_barrellMotion->face.mouth.step += swapStep->argument;
                    break;
                default:
                    g_barrellMotion->face.mouth.step++;
            }
            g_barrellMotion->face.mouth.timer = 0;
            return;
        }
    }
}

/* 0x800E7D24 */
void Barrell_SceneAnimation12To14(Actor *self)
{
    switch (g_eventSceneFrame) {
        case 0:
            g_barrellMotion->cues.pair = 0;
            self->animation = 12;
            break;
        case 470:
            self->animation = 13;
            break;
        case 700:
            self->animation = 14;
            break;
    }
    Barrell_AdvanceMotionScript(g_barrellSceneAnimation12To14EyeCues, g_barrellSceneAnimation12To14MouthCues);
}

/* 0x800F3770 */
FaceCue g_barrellSceneAnimation12To14EyeCues[2] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F3778 */
FaceCue g_barrellSceneAnimation12To14MouthCues[19] = {
    /* 0 */ { 32, 2, 0 },
    /* 1 */ { 68, 1, 0 },
    /* 2 */ { 106, 0, 0 },
    /* 3 */ { 146, 3, 0 },
    /* 4 */ { 175, 1, 0 },
    /* 5 */ { 210, 0, 0 },
    /* 6 */ { 238, 1, 0 },
    /* 7 */ { 275, 0, 0 },
    /* 8 */ { 470, 4, 0 },
    /* 9 */ { 480, 0, 0 },
    /* 10 */ { 500, 1, 0 },
    /* 11 */ { 540, 0, 0 },
    /* 12 */ { 580, 1, 0 },
    /* 13 */ { 610, 0, 0 },
    /* 14 */ { 630, 1, 0 },
    /* 15 */ { 680, 0, 0 },
    /* 16 */ { 700, 1, 0 },
    /* 17 */ { 750, 0, 0 },
    /* 18 */ { FACE_CUES_END, 0, 0 },
};
