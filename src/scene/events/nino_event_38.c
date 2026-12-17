#include "angles.h"
#include "area_transition.h"
#include "camera.h"
#include "controller.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "item_ids.h"
#include "items.h"
#include "main_disc.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "player.h"
#include "player_functions.h"
#include "player_views.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"
#include "nino_saul_departure_scenes.h"
#include "player_struct.h"
#include "event_scene_views.h"
#include "audio_functions.h"
#include "dialogue_event.h"
#include "long_vector_views.h"
#include "menu_data.h"
#include "message_data.h"
#include "minimap_runtime_state.h"
#include "packet_tags.h"
#include "player_position_words.h"
#include "save_state_views.h"
#include "stage57_scene.h"
#include "townsperson.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "staff_roll.h"
#include "staff_roll_steps.h"
#include "scene_script.h"
#include "game_bin_functions.h"
#include "game_player_animation.h"
#include "game_player_status.h"
#include "main_video_task.h"

/* 0x800FC084 */
void NinoEvent38_FadeOut(EventScene *scene)
{
    if (scene->cueTime == 179) {
        StartScreenFade(FADE_OUT_TO_BLACK, 0);
    }
}

/* 0x800FBF1C */
void NinoEvent38_ChangeAreaAndFinish(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    switch (scene->phase) {
        case 0:
            if (IsCurrentStreamPlaying() != 0) {
                BeginCurrentStreamFade(8);
            }
            scene->phase++;
        case 1:
            if (IsCurrentStreamStopped() != 0) {
                scene->phase++;
                return;
            }
            break;
        case 2:
            transition->state = 2;
            transition->placement = 0;
            transition->doorId = 0;
            transition->doorParam = 0;
            transition->stage = 0x19;
            transition->area = 0;
            transition->posX = 768;
            transition->posY = -2048;
            transition->posZ = 1664;
            transition->angle = 0;
            if (scene->flags & EVENT_SKIPPED) {
                transition->fadeIn = 0xff;
                transition->fadeOut = 2;
            } else {
                transition->fadeIn = 0x12;
                transition->fadeOut = 2;
            }
            scene->phase++;
            return;
        case 3:
            if ((transition->state == 0) && (g_screenFadeDirection == 0)) {
                SetGameFlag(FLAG_AREA_VISITED_BASE + 0x38);
                ReleasePlayerFromEvent();
                RestoreSceneControlLock();
                g_playerAirborne = 0;
                SetPendingVoiceClipSeek(-1);
                FinishEventScene();
            }
    }
}

/* 0x800FBD54 */
void NinoEvent38_StartAndPlayVoice(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->phase) {
        case 0:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            BeginEventSceneTimeline(g_ninoEvent38CameraScript, g_ninoEvent38Timeline);
            ResetSceneViewState();
            scene->flags |= EVENT_SKIP_LOCKED;
            PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
            PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
            player->eyeFrame = 0;
            player->mouthFrame = 0;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = 0;
            player->position.components.y.value = 0xf8000000;
            player->position.components.z.value = 0;
            player->rotation.heading = 0;
            AdvanceEventSceneTimeline();
            scene->phase = 1;
        case 1:
            if (TryEnterPlayerEventState() == 0) {
                RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
                scene->phase++;
                return;
            }
            break;
        case 2:
            PlayVoiceClip(0xa);
            scene->phase++;
            return;
        case 3:
            if (IsCurrentStreamPlaying() != 0) {
                EVENT_START_STEP(scene, 1);
                scene->flags &= ~EVENT_SKIP_LOCKED;
            }
    }
}

/* 0x801081C4 */
EventStep g_ninoEvent38Timeline[2] = {
    EVENT_STEP(0, 0, 180, NinoEvent38_FadeOut),
    EVENT_END,
};
