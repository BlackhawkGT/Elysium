#include "angles.h"
#include "barrell_scene.h"
#include "callbacks_entity.h"
#include "effects_small.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "scene_entity_functions.h"
#include "state_tables.h"
#include "wrapped_weapon_updates.h"
#include "boss_functions.h"
#include "entity_helpers.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "character_functions.h"

/* 0x800E7DAC */
void Barrell_SceneAnimation6(Actor *self)
{
    if (g_eventSceneFrame == 0) {
        g_barrellMotion->cues.pair = 0;
        self->animation = 6;
    }
    Barrell_AdvanceMotionScript(g_barrellSceneAnimation6EyeCues, g_barrellSceneAnimation6MouthCues);
}

/* 0x800E7F04 */
void Barrell_SceneAnimation11To16(Actor *self)
{
    switch (g_eventSceneFrame) {
        case 0:
            g_barrellMotion->cues.pair = 0;
            self->velocity.z = -40;
            self->animation = 11;
            break;
        case 90:
            self->velocity.z = 0;
            self->animation = 15;
            break;
        case 226:
            self->animation = 16;
            break;
        case 243:
            self->rotation.heading += ANGLE_90;
            self->velocity.z = -40;
            self->animation = 11;
            MoveEntityLocal((EntityBody *)self, 0, 0, -183);
    }
    MoveEntityLocal((EntityBody *)self, 0, 0, (int)self->velocity.z);
    Barrell_AdvanceMotionScript(g_barrellSceneAnimation11To16EyeCues, g_barrellSceneAnimation11To16MouthCues);
}

/* 0x800E8F34 */
void Barrell_RunVariant(Actor *self, EventScene *scene)
{
    g_barrellVariants[self->variant](self, &g_eventScene);
}

void Barrell_SulphurBottomDeck_RunVariant(Actor *self, EventScene *scene)
{
    g_sulphurBottomDeckBarrellVariants[self->variant](self, &g_eventScene);
}

/* 0x800F37F4 */
FaceCue g_barrellSceneAnimation11To16EyeCues[2] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F37FC */
FaceCue g_barrellSceneAnimation11To16MouthCues[4] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { 150, 1, 0 },
    /* 2 */ { 233, 0, 0 },
    /* 3 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F37C4 */
FaceCue g_barrellSceneAnimation6EyeCues[2] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { FACE_CUES_END, 0, 0 },
};

/* 0x800F37CC */
FaceCue g_barrellSceneAnimation6MouthCues[2] = {
    /* 0 */ { 0, 0, 0 },
    /* 1 */ { FACE_CUES_END, 0, 0 },
};

extern ActorSceneFunc g_barrellEndingSteps[];

/* 0x800E8E50 */
void Barrell_Ending_RunStep(Actor *self)
{
    g_barrellEndingSteps[self->step](self, &g_eventScene);
}
