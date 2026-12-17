#include "player_struct.h"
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
#include "player_position_words.h"
#include "player_record.h"
#include "player_views.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "townsperson.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"
#include "stage_shared_values.h"
#include "game_bin_functions.h"
#include "game_player_status.h"
#include "main_video_task.h"

/* 0x800FD6C4 */
void AbandonedMineEvent50_ChangeAreaAndFinish(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    Player *player = &g_player;
    switch (scene->phase) {
        case 0:
            StartVibration(0, VIBRATION_STOP);
            scene->phase++;
        case 1:
            if (g_screenFadeDirection == 0) {
                scene->phase++;
                return;
            }
            break;
        case 2:
            ResetAllMessageBoxes(1);
            transition->state = 2;
            transition->placement = 0;
            transition->doorId = 0;
            transition->doorParam = 0;
            transition->stage = 0xf;
            transition->area = 5;
            transition->posX = 7168;
            transition->posY = -1;
            transition->posZ = 0;
            transition->angle = ANGLE_90;
            transition->fadeIn = 0xff;
            transition->fadeOut = 2;
            scene->phase++;
        case 3:
            if (transition->state == 0) {
                player->flags |= ENTITY_ACTIVE | ENTITY_VISIBLE;
                ReleasePlayerFromEvent();
                RestoreSceneControlLock();
                FinishEventScene();
            }
    }
}

/* 0x800FDCA8 */
void AbandonedMineEvent50_WalkOntoElevator(EventScene *scene)
{
    Player *player = &g_player;
    EntityBody *actor;
    int playerBusy;
    uint32_t heading;
    switch (scene->phase) {
        case 0:
            scene->phase++;
        case 1:
            if (scene->cueTime == 10) {
                g_sceneHeldButtons = player->forwardButton;
                scene->phase++;
            }
            break;
        case 2:
            if (scene->cueTime == 24) {
                g_sceneHeldButtons = 0;
                scene->phase++;
            }
            break;
        case 3:
            playerBusy = TryEnterPlayerEventState();
            if (playerBusy == 0) {
                scene->phase = 0;
                AdvanceEventSceneCue(1);
            }
    }
    if (scene->cueTime > 10) {
        actor = g_stageSharedValues.abandonedMine.area1Character;
        if (actor != 0) {
            heading = GetHeadingTo(&actor->position.coordinates, &player->position.coordinates);
            TurnEntityToward(actor, (int32_t)((heading + ANGLE_180) << 20) >> 20, 64);
        }
    }
}
