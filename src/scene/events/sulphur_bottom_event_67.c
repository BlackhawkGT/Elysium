#include "angles.h"
#include "area_transition.h"
#include "camera.h"
#include "controller.h"
#include "dialogue_event.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_bin_functions.h"
#include "game_bin_gameplay.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "game_player_animation.h"
#include "game_player_status.h"
#include "item_ids.h"
#include "items.h"
#include "main_disc.h"
#include "main_video_task.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "message_ids.h"
#include "player.h"
#include "player_functions.h"
#include "player_scene_state.h"
#include "player_struct.h"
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

/* 0x800EBEFC */
void SulphurBottomEvent67_WalkInAndHearThreeKeysDown(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            RequestPlayerAnimation(2, 0, PLAYER_ANIMATION_RESTART);
            scene->cuePhase++;
        case 1:
            if (scene->cueTime < 32) {
                MoveEntityLocal((struct EntityBody *)&g_player, 0, 0, -80);
            } else {
                RequestPlayerAnimation(0x50, 0, PLAYER_ANIMATION_RESTART);
                scene->cuePhase++;
            }
            return;
        case 2:
            OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_SULPHUR_BOTTOM_B_THIRD_KEY_BACK);
            scene->cuePhase++;
            return;
        case 3:
            scene->entitiesData.bodies[0]->spawn.settings.spawnSetting = 3;
            scene->cuePhase++;
            return;
        case 4:
            if (GetMessageBoxStatus(0) == 0) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
            }
        default:
            return;
    }
}

/* 0x800EBDA4 */
void SulphurBottomEvent67_ChangeAreaAndFinish(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    switch (scene->phase) {
        case 0:
            if (scene->cuePhase == 0) {
                RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
                ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
                ResetAllMessageBoxes(0);
                scene->cuePhase++;
            }
            if (g_screenFadeDirection == 0) {
                if (GetMessageBoxStatus(0) == 0) {
                    transition->state = 2;
                    transition->placement = 0;
                    transition->doorId = 0;
                    transition->doorParam = 0;
                    transition->stage = 0x3e;
                    transition->area = 1;
                    transition->posX = 0;
                    transition->posY = 0;
                    transition->posZ = -128;
                    transition->angle = 2048;
                    transition->fadeIn = 0xff;
                    transition->fadeOut = 2;
                    scene->phase++;
                }
            }
            break;
        case 1:
            if (transition->state == 0) {
                RestoreSceneControlLock();
                ReleasePlayerFromEvent();
                ClearGameFlag(ITEM_FLAG_BASE + ITEM_THIRD_KEY);
                IncrementSceneCommandCounter();
                SetPendingVoiceClipSeek(-1);
                FinishEventScene();
                return;
            }
            break;
    }
}

/* 0x800EC00C */
void SulphurBottomEvent67_TalkAboutLastKey(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_SULPHUR_BOTTOM_B_LAST_KEY_IN_YOSYONKE);
            scene->cuePhase++;
            break;
        case 1:
            scene->entitiesData.bodies[1]->spawn.settings.spawnSetting = 3;
            scene->cuePhase++;
            break;
        case 2:
            if (GetMessageBoxStatus(0) == 0) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
                return;
            }
            break;
    }
}

/* 0x800EC0BC */
void SulphurBottomEvent67_TalkAboutAttackersManpower(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_SULPHUR_BOTTOM_B_PIRATE_TRAIN);
            scene->cuePhase++;
            break;
        case 1:
            scene->entitiesData.bodies[0]->spawn.settings.spawnSetting = 3;
            scene->cuePhase++;
            break;
        case 2:
            if (GetMessageBoxStatus(0) == 0) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
                return;
            }
            break;
    }
}

extern SceneWord g_sulphurBottomEvent67CameraScript[];
extern EventStep g_sulphurBottomEvent67Timeline[];

/* 0x800EBC60 */
void SulphurBottomEvent67_StartTimeline(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->phase) {
        case 0:
            BeginEventSceneTimeline(g_sulphurBottomEvent67CameraScript, g_sulphurBottomEvent67Timeline);
            ResetSceneViewState();
            scene->phase++;
        case 1:
            if (TryEnterPlayerEventState() == 0) {
                RequestPlayerAnimation(0x50, 0, PLAYER_ANIMATION_RESTART);
                PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
                PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
                player->eyeFrame = 0;
                player->mouthFrame = 0;
                EVENT_START_STEP(scene, 1);
            }
            break;
    }
    AdvanceEventSceneTimeline();
}

/* 0x800EC16C */
void SulphurBottomEvent67_ProtectCityFirstAndFade(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            OpenMessageBox(0, g_loadedMessages, MESSAGE_SULPHUR_BOTTOM_B_PROTECT_YOSYONKE);
            scene->cuePhase++;
            return;
        case 1:
            scene->entitiesData.bodies[1]->spawn.settings.spawnSetting = 3;
            scene->cuePhase++;
            return;
        case 2:
            if (GetMessageBoxStatus(0) == 0) {
                StartScreenFade(0x12, 0);
                scene->cuePhase++;
                return;
            }
            break;
        case 3:
            if (g_screenFadeDirection == 0) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
            }
    }
}
