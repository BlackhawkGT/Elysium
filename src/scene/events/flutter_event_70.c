#include "event_scene.h"
#include "flag_names.h"
#include "game_functions.h"
#include "scalar_types.h"
#include "player_struct.h"
#include "area_transition.h"
#include "game_globals.h"
#include "player.h"
#include "flutter_event_70.h"
#include "main_disc.h"
#include "player_views.h"
#include "world_units.h"
#include "entity.h"
#include "fixed_point.h"
#include "scene_script.h"
#include "game_bin_functions.h"
#include "main_video_task.h"

/* 0x800E772C */
void FlutterEvent70_MarkSeenAndFinish(EventScene *scene)
{
    switch (scene->phase) {
        case 0:
            scene->phase++;
        case 1:
            scene->phase++;
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            break;
        case 2:
            AdjustUpgradeCostMeter(-500);
            SetGameFlag(FLAG_FLUTTER_BATHROOM_SCENE_SEEN);
            RestoreSceneControlLock();
            FinishEventScene();
            break;
    }
}

/* 0x800E77C8 */
void FlutterEvent70_PlayVoiceClip(EventScene *scene)
{
    int isCurrentStreamPlaying;
    switch (scene->cuePhase) {
        case 0:
            PlayVoiceClip(0xff03);
            scene->cuePhase++;
            break;
        case 1:
            isCurrentStreamPlaying = IsCurrentStreamPlaying();
            if (isCurrentStreamPlaying != 0) {
                scene->cuePhase = 0;
                scene->flags &= ~EVENT_SKIP_LOCKED;
                AdvanceEventSceneCue(1);
                return;
            }
            break;
    }
}

/* 0x800E7848 */
void FlutterEvent70_ChangeAreaAfterVoice(void)
{
    AreaTransition *transition = &g_areaTransition;
    uint32_t isCurrentStreamStopped;
    isCurrentStreamStopped = IsCurrentStreamStopped();
    if ((isCurrentStreamStopped != 0) && (g_screenFadeDirection == 0)) {
        g_areaTransition.state = 2;
        transition->placement = 0;
        transition->doorId = 0;
        transition->doorParam = 0;
        transition->stage = 6;
        transition->area = 3;
        transition->posX = 288;
        transition->posZ = -320;
        transition->fadeIn = 0xff;
        transition->fadeOut = 2;
        AdvanceEventSceneCue(1);
    }
}

/* 0x800E7648 */
void FlutterEvent70_StartAndPlacePlayer(EventScene *scene)
{
    Player *player = &g_player;
    uint8_t flags;
    ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
    BeginEventSceneTimeline(g_flutterEvent70CameraScript, g_flutterEvent70Timeline);
    ResetSceneViewState();
    FIObjectPlaced(&g_player); /* frame interpolation */
    player->position.components.x.value = WORLD_UNITS(256);
    player->position.components.y.value = 0;
    player->position.components.z.value = WORLD_UNITS(128);
    player->rotation.heading = 0;
    flags = scene->flags;
    EVENT_START_STEP(scene, 1);
    scene->flags = flags | EVENT_SKIP_LOCKED;
    AdvanceEventSceneTimeline();
}

/* 0x800E78D4 */
void FlutterEvent70_WaitForAreaChange(void)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    if ((g_areaTransition.state == 0) && (g_screenFadeDirection == 0)) {
        AdvanceEventSceneCue(1);
    }
}

/* clang-format off */
/* 0x800E9008 */
SceneWord g_flutterEvent70CameraScript[20] = {
    SCENE_AT_FRAME(0),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),

    SCENE_AT_FRAME(1),

    SCENE_AT_FRAME(2),
    SCENE_FOCUS_AT(288, -192, -320),
    SCENE_CAMERA_ANGLE(2048, 480, 672),
    SCENE_END,
};
/* clang-format on */

/* 0x800E9058 */
EventStep g_flutterEvent70Timeline[4] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, FlutterEvent70_PlayVoiceClip),
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, FlutterEvent70_ChangeAreaAfterVoice),
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, FlutterEvent70_WaitForAreaChange),
    EVENT_END,
};
