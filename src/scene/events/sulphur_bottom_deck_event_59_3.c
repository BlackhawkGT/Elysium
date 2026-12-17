#include "entity.h"
#include "event_scene.h"
#include "face_animation.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "menu_data.h"
#include "minimap_runtime_state.h"
#include "player.h"
#include "scalar_types.h"
#include "scene_functions.h"
#include "townsperson.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "game_player_animation.h"
#include "main_state_words.h"
#include "main_tables.h"
#include "main_video_task.h"
#include "sulphur_bottom_deck_event_59_steps.h"

/* 0x800F6590 */
void SulphurBottomDeckEvent59_Part7_TalkThenFadeToVoice(EventScene *scene)
{
    SulphurBottomDeck59SceneData *data = &scene->actorTimeData.data.sulphurBottomDeck59;
    switch (scene->phase) {
        case 0:
            data->faceCuesData.resetFaceCues = 0;
            scene->phase = 1;
            return;
        case 1:
            AdvanceEventActorMotion(scene, g_sulphurBottomDeckEvent59Part7Cue8EyeCues,
                                    g_sulphurBottomDeckEvent59Part7Cue8MouthCues);
            if (scene->cueTime == 1035) {
                StartScreenFade(FADE_OUT_TO_BLACK_FAST, 0);
                BeginCurrentStreamFade(8);
                scene->phase = 2;
                scene->flags |= EVENT_SKIP_LOCKED;
                return;
            }
            break;
        case 2:
            if (IsCurrentStreamStopped() != 0 && g_screenFadeDirection == 0) {
                ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
                QueueDiscFile(0x125);
                scene->phase = 3;
                return;
            }
            break;
        case 3:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0 && g_drawBufferIndex == 1) {
                g_modelBufferIndex ^= 1;
                SelectActorRenderBuffer();
                PlayVoiceClip(6);
                scene->phase = 4;
                return;
            }
            break;
        case 4:
            if (IsCurrentStreamPlaying() != 0) {
                RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
                g_playerFlags &= ~ENTITY_VISIBLE;
                data->sceneResumed = 1;
                AdvanceEventSceneCue(1);
                GoToSulphurBottomDeckArea(4);
                scene->phase = 0;
            }
    }
}
