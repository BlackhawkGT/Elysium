#include "callbacks_entity.h"
#include "effects_small.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "jagd_krabbe.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "state_tables.h"
#include "tron_story.h"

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

/* 0x800EE8F8 */
void Sera_SulphurBottom_RunVariant(Actor *self, EventScene *scene)
{
    g_seraSulphurBottomVariants[self->variant](self, &g_eventScene);
}
