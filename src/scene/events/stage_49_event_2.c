#include "flag_names.h"
#include "entity.h"
#include "player.h"
#include "stage_49_scene_steps.h"
#include "area_transition.h"
#include "event_scene.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "player_struct.h"
#include "player_views.h"
#include "event_scene_views.h"
#include "audio_functions.h"
#include "player_functions.h"
#include "game_bin_functions.h"
#include "game_player_animation.h"
#include "game_player_status.h"
#include "main_state_words.h"
#include "main_tables.h"

/* 0x800E7500 */
void Stage49Event_ReturnPlayerAndFinish(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    Stage49SceneData *returnPose = &scene->actorTimeData.data.stage49;
    switch (scene->phase) {
        case 0:
            RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            if (IsCurrentStreamPlaying() != 0) {
                BeginCurrentStreamFade(8);
            }
            scene->phase++;
        case 1:
            if (IsCurrentStreamStopped() != 0) {
                transition->state = 2;
                transition->placement = 0;
                transition->doorId = 0;
                transition->doorParam = 0;
                transition->stage = returnPose->stage;
                transition->area = returnPose->area;
                transition->posX = returnPose->x;
                transition->posY = returnPose->y;
                transition->posZ = returnPose->z;
                transition->angle = returnPose->heading;
                transition->fadeIn = 0xff;
                transition->fadeOut = 2;
                scene->phase++;
            }
            break;
        case 2:
            if (transition->state != 0) {
                return;
            }
            ReleasePlayerFromEvent();
            RestoreSceneControlLock();
            g_playerFlags |= ENTITY_VISIBLE;
            FinishEventScene();
            return;
    }
}
