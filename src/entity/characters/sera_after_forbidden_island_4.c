#include "entity.h"
#include "face_animation.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "sera_after_forbidden_island.h"
#include "sera_scene.h"
#include "model_animation.h"
#include "work_point.h"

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
