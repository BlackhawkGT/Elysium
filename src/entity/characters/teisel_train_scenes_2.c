#include "callbacks_entity.h"
#include "entity.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "state_tables.h"
#include "wrapped_weapon_updates.h"
#include "character_functions.h"
#include "teisel_ending.h"
#include "teisel_kimotoma.h"
#include "teisel_sulphur_bottom.h"
#include "tron_story.h"
#include "effects_small.h"

/* 0x800EEA80 */
void Teisel_Kimotoma_RunVariant(Actor *self)
{
    if (self->variant == 0) {
        Teisel_Kimotoma_RunRuinGateSceneSteps(self);
        return;
    }
    Teisel_Kimotoma_RunBlitzkriegDefeatedSceneSteps(self);
}

/* 0x800E9C28 */
void Teisel_Ending_TalkFromFrame40(Actor *self)
{
    SceneActorData *data = SCENE_ACTOR_DATA(self);

    if (self->phase == 0) {
        self->animation = 2;
        self->phase++;
        data->motionCueIndicesData.animation.animationFlags = 0;
        data->motionCueIndicesData.animation.animationFrame = 0;
    }
    AdvanceMotionScript(self, g_teiselEndingEyeCues, g_teiselEndingTalkFromFrame40MouthCues);
}

/* 0x800F20F8 */
FaceCue g_teiselEndingEyeCues[2] = {
    { 0, 0, 0 },
    { FACE_CUES_END },
};

/* 0x800F2100 */
FaceCue g_teiselEndingTalkFromFrame40MouthCues[4] = {
    { 0, 0, 0 },
    { 40, 1, 0 },
    { 243, 0, 0 },
    { FACE_CUES_END },
};

extern ActorSceneFunc g_teiselEndingSteps[];

/* 0x800E9BC0 */
void Teisel_Ending_RunStep(Actor *self, void *scene)
{
    g_teiselEndingSteps[self->step](self, &g_eventScene);
}

extern ActorSceneFunc g_teiselSulphurBottomVariants[];

/* 0x800EE3F0 */
void Teisel_SulphurBottom_RunVariant(Actor *self, EventScene *scene)
{
    g_teiselSulphurBottomVariants[self->variant](self, &g_eventScene);
}
