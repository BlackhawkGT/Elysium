#include "scene_spawn_helpers.h"
#include "event_scene.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "event_scene_views.h"
#include "scene_data.h"
#include "player_functions.h"
#include "face_animation.h"

/* 0x800F24F0 */
void AdvanceEventMotionTracks(EventScene *scene, FaceCue *primaryKeys, FaceCue *secondaryKeys)
{
    FaceCue *primaryKey;
    FaceCue *key;
    int i;
    FaceCue *nextKeys[2];
    primaryKey = primaryKeys + g_stage1CEventProgress->eyeKeyData.eye.eyeKey;
    nextKeys[0] = primaryKey;
    nextKeys[1] = secondaryKeys + g_stage1CEventProgress->eyeKeyData.eye.mouthKey;
    for (i = 0; i < 2; i++) {
        key = nextKeys[i];
        if (key->frame != FACE_CUES_END && (int)key->frame <= g_stage1CEventProgress->actorTime) {
            if (i != 0) {
                SetMouthAnimation(&scene->playerFace, key->animation, key->step);
            } else {
                SetEyeAnimation(&scene->playerFace, nextKeys[0]->animation, nextKeys[0]->step);
            }
            g_stage1CEventProgress->eyeKeyData.keys[i]++;
        }
    }
}
