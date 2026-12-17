#include "angles.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "controller.h"
#include "dialogue_event.h"
#include "effect_sprite.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "item_ids.h"
#include "items.h"
#include "main_disc.h"
#include "main_functions.h"
#include "map_piece.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "model_animation.h"
#include "player.h"
#include "player_functions.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "world_functions.h"
#include "world_units.h"
#include "game_player_animation.h"
#include "main_video_task.h"

/* 0x800F773C */
void SulphurBottomDeckEvent5A_FadeInAndStartVoice(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            RequestPlayerAnimation(0x8b, 0, PLAYER_ANIMATION_RESTART);
            StartScreenFade(FADE_IN_FROM_BLACK, 0);
            QueueVoiceClipSeek(0x1b);
            scene->cuePhase++;
            return;
        case 1:
            if (g_screenFadeDirection == 0) {
                QueueDiscVoiceClip(0x1b);
                scene->cuePhase++;
                return;
            }
            break;
        case 2:
            if (IsCurrentStreamPlaying() != 0) {
                scene->flags &= ~EVENT_SKIP_LOCKED;
                scene->cuePhase++;
                scene->cueSubPhase = 15;
                return;
            }
            break;
        case 3:
            scene->cueSubPhase--;
            if (scene->cueSubPhase == 0) {
                AdvanceEventSceneCue(1);
            }
    }
}
