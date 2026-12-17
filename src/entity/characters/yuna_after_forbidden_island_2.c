#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "scene_actors.h"
#include "yuna_after_forbidden_island_scene.h"
#include "yuna_scene_motion.h"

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
