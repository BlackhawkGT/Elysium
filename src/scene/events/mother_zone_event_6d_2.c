#include "event_scene.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "player.h"
#include "player_struct.h"
#include "player_views.h"
#include "event_scene_views.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "player_functions.h"
#include "flag_names.h"
#include "main_disc.h"
#include "screen_fade_state.h"
#include "entity.h"
#include "fixed_point.h"
#include "scene_functions.h"
#include "message_functions.h"
#include "effect_functions.h"
#include "entity_allocators.h"
#include "random.h"
#include "units.h"
#include "scene_event_control.h"
#include "struct_copies.h"
#include "mother_zone_scene_steps.h"
#include "scalar_types.h"
#include "world_units.h"
#include "game_bin_functions.h"
#include "game_player_animation.h"
#include "game_player_status.h"
#include "main_state_words.h"

/* 0x800F757C */
void MotherZoneEvent6D_ChangeToStaffRollAndFinish(EventScene *scene)
{
    Player *player = &g_player;
    AreaTransition *transition = &g_areaTransition;
    switch (scene->phase) {
        case 0:
            StartVibration(0, VIBRATION_STOP);
            RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            ResetAllMessageBoxes(0);
            if (IsCurrentStreamPlaying() != 0) {
                BeginCurrentStreamFade(8);
            }
            scene->phase++;
        case 1:
            if (IsCurrentStreamStopped() != 0 && g_screenFadeState.direction == 0) {
                scene->phase++;
                transition->state = 2;
                transition->placement = 0;
                transition->doorId = 0;
                transition->doorParam = 0;
                transition->stage = 0x57;
                transition->area = 0;
                transition->posX = 0;
                transition->posY = -1;
                transition->posZ = 0;
                transition->angle = 0;
                transition->fadeIn = 0xff;
                transition->fadeOut = 0xc;
            }
            break;
        case 2:
            if (transition->state != 0) {
                return;
            }
            ReleasePlayerFromEvent();
            RestoreSceneControlLock();
            player->airborne = 0;
            player->flags |= ENTITY_VISIBLE;
            player->handMesh = 0;
            player->otherHandMesh = 0;
            g_randomSeed = NEXT_RANDOM_SEED2(scene->actorTimeData.data.motherZone6D.savedSeed);
            SetPendingVoiceClipSeek(-1);
            FinishEventScene();
            return;
    }
}

/* 0x800F7B58 */
void MotherZoneEvent6D_WalkPlayerInAndPose(EventScene *scene)
{
    Player *player = &g_player;
    short speed;
    if (scene->cueTime == 0) {
        EVENT_RESET_CUE_PHASES(scene);
        FIObjectPlaced(&g_player); /* frame interpolation */
        player->position.components.x.value = WORLD_UNITS(128);
        player->position.components.y.value = 0;
        player->position.components.z.value = WORLD_UNITS(151);
        player->rotation.heading = 0;
    }
    switch (scene->cueTime) {
        case 0:
            RequestPlayerAnimation(0x83, 0, PLAYER_ANIMATION_RESTART);
            scene->actorTimeData.data.motherZone6D.playerSpeed = -81;
            break;
        case 66:
            scene->actorTimeData.data.motherZone6D.playerSpeed = -98;
            break;
        case 71:
            scene->actorTimeData.data.motherZone6D.playerSpeed = -32;
            break;
        case 77:
            scene->actorTimeData.data.motherZone6D.playerSpeed = 0;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.z.value = -0xe00000;
            break;
        case 120:
            RequestPlayerAnimation(0x85, 0, PLAYER_ANIMATION_RESTART);
            break;
        case 65:
            RequestPlayerAnimation(0x84, 0, PLAYER_ANIMATION_RESTART);
            break;
        case 1540:
            RequestPlayerAnimation(0x86, 0, PLAYER_ANIMATION_RESTART);
            HoldPlayerEyes(&scene->playerFace, 0x17);
            HoldPlayerMouth(&scene->playerFace, 0x16);
            break;
        /* Any two numbers from 0x79 to 0x603 compile the same here. */
        case 256:
        case 512:
        case 1550:
            break;
        case 1680:
            RequestPlayerAnimation(0x87, 0, PLAYER_ANIMATION_RESTART);
            HoldPlayerEyes(&scene->playerFace, 0x17);
            HoldPlayerMouth(&scene->playerFace, 0x14);
            break;
    }
    speed = scene->actorTimeData.data.motherZone6D.playerSpeed;
    if (speed != 0) {
        MoveEntityLocal((EntityBody *)player, 0, 0, speed);
    }
}
