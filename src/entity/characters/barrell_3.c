#include "entity.h"
#include "face_animation.h"
#include "barrell_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "scalar_types.h"
#include "scene_actors.h"
#include "scene_entity_functions.h"
#include "tanks.h"
#include "wrapped_weapon_updates.h"

/* 0x800E8260 */
void Barrell_AdvanceMotionScript(FaceCue *primaryCues, FaceCue *secondaryCues)
{
    FaceCue *primaryCue;
    FaceCue *cue;
    int i;
    FaceCue *cues[2];
    primaryCue = primaryCues + g_barrellMotion->cues.indices[0];
    cues[0] = primaryCue;
    cues[1] = secondaryCues + g_barrellMotion->cues.indices[1];
    i = 0;
    do {
        cue = cues[i];
        if (cue->frame != FACE_CUES_END && cue->frame == g_eventSceneFrame) {
            if (i != 0) {
                SetMouthAnimation(&g_barrellMotion->face, cue->animation, cue->step);
            } else {
                SetEyeAnimation(&g_barrellMotion->face, cues[0]->animation, cues[0]->step);
            }
            g_barrellMotion->cues.indices[i]++;
        }
        i++;
    } while (i < 2);
}
