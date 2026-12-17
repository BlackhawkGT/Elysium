#include "angles.h"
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
#include "game_player_animation.h"
#include "main_video_task.h"

/* 0x800F7C44 */
void SulphurBottomDeckEvent5B_FadeInAndStartVoice(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
            StartScreenFade(FADE_IN_FROM_BLACK, 0);
            QueueVoiceClipSeek(0x1c);
            scene->cuePhase++;
            return;
        case 1:
            if (g_screenFadeDirection == 0) {
                QueueDiscVoiceClip(0x1c);
                scene->cuePhase++;
                return;
            }
            break;
        case 2:
            if (IsCurrentStreamPlaying() != 0) {
                scene->flags &= ~EVENT_SKIP_LOCKED;
                scene->cuePhase++;
                scene->cueSubPhase = 90;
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
