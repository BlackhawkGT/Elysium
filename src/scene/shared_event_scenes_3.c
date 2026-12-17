#include "area_transition.h"
#include "angles.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "event_scene_10.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "player_views.h"
#include "scene_event_control.h"
#include "game_bin_functions.h"
#include "game_player_animation.h"
#include "game_player_status.h"
#include "message_functions.h"


/* 0x800FB268 */
void RunEventScene10(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    SceneCamera *camera = &g_sceneCamera;
    PlayerValues *player = (PlayerValues *)&g_player;
    switch (EVENT_SCENE_DATA(scene)->object.step) {
        case 0:
            ResetSceneViewState();
            EVENT_SCENE_DATA(scene)->object.step++;
        case 1:
            if (TryEnterPlayerEventState() != 0) {
                return;
            }
            ControlEntityPools(POOLS_ALL_SPAWNED, POOLS_REMOVE);
            ResetAllMessageBoxes(1);
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->player.position.components.x.value = (uint32_t)transition->doorX << 16;
            player->player.position.components.y.value = (uint32_t)transition->doorY << 16;
            player->player.position.components.z.value = (uint32_t)transition->doorZ << 16;
            MoveEntityLocal((struct EntityBody *)player, 0, 0, (transition->doorStyle & 0xF) ? 0 : 1280);
            player->scene.rotationOffset[0] = 0;
            player->scene.rotationOffset[1] = 0;
            player->scene.eyesHeld = 0;
            player->scene.mouthHeld = 0;
            RequestPlayerAnimation(0x54, 0, PLAYER_ANIMATION_RESTART);
            BeginEventSceneTimeline(g_eventScene10CameraScript, g_eventScene10Timeline);
            FICameraCut(); /* frame interpolation */
            camera->focus[0] = (uint32_t)transition->doorX << 16;
            camera->pitch = 0xf00000;
            camera->focus[1] = (uint32_t)(transition->doorY - 64) << 16;
            camera->focus[2] = (uint32_t)transition->doorZ << 16;
            camera->heading = (uint32_t)((player->player.rotation.heading - 592) & ANGLE_MASK) << 16;
            camera->distance = 0x1800000;
            EVENT_SCENE_DATA(scene)->object.counter = 16;
            EVENT_SCENE_DATA(scene)->object.step++;
            break;
        case 2:
            if (--EVENT_SCENE_DATA(scene)->object.counter == 0) {
                EVENT_SCENE_DATA(scene)->object.step++;
            }
            break;
        case 3:
            if (transition->state == 2) {
                EVENT_SCENE_DATA(scene)->object.step++;
                transition->state++;
            }
            break;
        case 4:
            if (transition->state == 0) {
                ClearGameFlag(FLAG_STAGE_SCENE_REQUESTED);
                ReleasePlayerFromEvent();
                RestoreSceneControlLock();
                FinishEventScene();
                return;
            }
    }
    AdvanceEventSceneTimeline();
}
