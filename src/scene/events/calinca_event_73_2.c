#include "angles.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "controller.h"
#include "dialogue_event.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_spawn.h"
#include "entity_views.h"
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
#include "map_piece.h"
#include "menu_functions.h"
#include "message_ids.h"
#include "player.h"
#include "player_animation_weapon_tables.h"
#include "player_functions.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "render_data.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "scene_objects.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "world_functions.h"
#include "world_units.h"
#include "game_bin_functions.h"
#include "game_player_animation.h"
#include "main_video_task.h"
#include "message_functions.h"


/* 0x800E8264 */
void CalincaEvent73_Part1Cue0(EventScene *scene)
{
    Player *player;
    int messageBoxStatus;
    switch (scene->phase) {
        case 0:
            g_sceneHeldButtons = 0;
            RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
            player = &g_player;
            player->flags &= ~ENTITY_VISIBLE;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.parts.units = 0;
            player->position.components.y.parts.units = 0;
            player->position.components.z.parts.units = 0;
            scene->actorTimeData.data.calinca73.wait = 20;
            scene->phase = 1;
        case 1:
            scene->actorTimeData.data.calinca73.wait--;
            if (scene->actorTimeData.data.calinca73.wait == 0) {
                OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_YOSYONKE_D_ERRANDS);
                scene->phase = 2;
            }
            break;
        case 2:
            messageBoxStatus = GetMessageBoxStatus(0);
            if (messageBoxStatus != 0) {
                return;
            }
            scene->phase = 0;
            EVENT_RESET_CUE_PHASES(scene);
            AdvanceEventSceneCue(1);
            scene->entitiesData.bodies[1]->spawn.settings.spawnSetting2 = 1;
            return;
    }
}

/* 0x800E7F7C */
void CalincaEvent73_ChangeStageAndUnlockDoors(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    switch (scene->phase) {
        case 0:
            StartVibration(0, VIBRATION_STOP);
            scene->phase++;
            if ((scene->flags & EVENT_SKIPPED) == 0) {
                StartScreenFade(FADE_OUT_TO_BLACK, 0);
            }
        case 1:
            if (g_screenFadeDirection == 0) {
                ResetAllMessageBoxes(1);
                scene->phase = 2;
                transition->state = 2;
                transition->placement = 0;
                transition->doorId = 0;
                transition->doorParam = 0;
                transition->stage = 0x47;
                transition->area = 0;
                transition->posX = -288;
                transition->posY = 0;
                transition->posZ = -128;
                transition->angle = 3072;
                transition->fadeIn = 0xff;
                transition->fadeOut = 2;
            }
            break;
        case 2:
            if (transition->state != 0) {
                return;
            }
            g_sceneHeldButtons = 0;
            SetMapPieceFlagBit(scene->actorTimeData.data.calinca73.doorPiece, 0);
            RestoreSceneControlLock();
            g_playerFlags |= ENTITY_VISIBLE;
            FinishEventScene();
            ClearGameFlag(FLAG_ALL_DOORS_LOCKED);
            PlaySoundAlways(0x16);
            break;
    }
}
