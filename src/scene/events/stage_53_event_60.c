#include "angles.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "callbacks.h"
#include "camera.h"
#include "controller.h"
#include "effect_functions.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_bin_functions.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "game_player_animation.h"
#include "game_player_status.h"
#include "item_ids.h"
#include "items.h"
#include "main_disc.h"
#include "main_state_words.h"
#include "main_tables.h"
#include "menu_functions.h"
#include "menus.h"
#include "message_functions.h"
#include "player.h"
#include "player_functions.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_event_control.h"
#include "scene_functions.h"
#include "screen_fade_state.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "units.h"
#include "world_units.h"

/* 0x800EC3CC */
void Stage53Event60_StartAndPlayVoice(EventScene *scene)
{
    Player *player = &g_player;
    uint8_t sceneFlags;
    switch (scene->phase) {
        case 0:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            BeginEventSceneTimeline(g_stage53Event60CameraScript, g_stage53Event60Timeline);
            ResetSceneViewState();
            player->flags &= ~ENTITY_VISIBLE;
            scene->flags |= EVENT_SKIP_LOCKED;
            AdvanceEventSceneTimeline();
            scene->phase++;
        case 1:
            if (TryEnterPlayerEventState() == 0) {
                PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
                PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
                PLAYER_DATA(player)->scene.eyesHeld = 0;
                PLAYER_DATA(player)->scene.mouthHeld = 0;
                FIObjectPlaced(&g_player); /* frame interpolation */
                player->position.components.x.value = 0;
                player->position.components.y.value = 0;
                player->position.components.z.value = 0;
                player->rotation.heading = ANGLE_270;
                RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
                PlayVoiceClip(9);
                scene->phase++;
            }
            break;
        case 2:
            if (IsCurrentStreamPlaying() == 0) {
                return;
            }
            sceneFlags = scene->flags;
            scene->actorTimeData.data.stage53Event60.voiceFileLoaded = 0;
            EVENT_START_STEP(scene, 1);
            scene->flags = sceneFlags & ~EVENT_SKIP_LOCKED;
            return;
    }
}

/* 0x800EC968 */
void Stage53Event60_ChangeToArea1(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    if (scene->cueTime == 218) {
        transition->state = -1;
        transition->stage = 0x53;
        transition->area = 1;
        transition->angle = ANGLE_270;
        transition->placement = 0;
        transition->doorId = 0;
        transition->doorParam = 0;
        transition->posX = 0;
        transition->posY = 0;
        transition->posZ = 0;
        transition->fadeIn = 0xff;
        transition->fadeOut = 0xff;
        AdvanceEventSceneCue(1);
    }
}

/* 0x800EC5C0 */
void Stage53Event60_ChangeStageAndFinish(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    Player *player;
    switch (scene->phase) {
        case 0:
            StartVibration(0, VIBRATION_STOP);
            if (IsCurrentStreamPlaying() != 0) {
                BeginCurrentStreamFade(8);
            }
            scene->phase++;
            return;
        case 1:
            if (IsCurrentStreamStopped() != 0) {
                if (scene->actorTimeData.data.stage53Event60.voiceFileLoaded == 0) {
                    QueueDiscFile(0x13b);
                    scene->phase = 2;
                } else {
                    scene->phase = 3;
                }
                return;
            }
            break;
        case 2:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
                scene->actorTimeData.data.stage53Event60.voiceFileLoaded = 1;
                scene->phase++;
                return;
            }
            break;
        case 3:
            if (g_screenFadeState.direction == 0) {
                transition->state = 2;
                transition->placement = 0;
                transition->doorId = 0;
                transition->doorParam = 0;
                transition->stage = 0xe;
                transition->area = 2;
                transition->posX = 0;
                transition->posY = 0;
                transition->posZ = 0;
                transition->angle = ANGLE_270;
                transition->fadeIn = 0x12;
                transition->fadeOut = 2;
                scene->phase++;
                return;
            }
            break;
        case 4:
            if (transition->state == 0) {
                ReleasePlayerFromEvent();
                RestoreSceneControlLock();
                player = &g_player;
                player->airborne = 0;
                player->flags |= ENTITY_VISIBLE;
                player->holdAnimation = 0;
                FinishEventScene();
            }
    }
}

/* 0x800EC744 */
void Stage53Event60_DoNothing(void *unused)
{
}

/* 0x800EC74C */
void Stage53Event60_DoNothing2(void *unused)
{
}

/* 0x800EC754 */
void Stage53Event60_DoNothing3(void *unused)
{
}

/* 0x800EC75C */
void Stage53Event60_DoNothing4(void *unused)
{
}

/* 0x800EC764 */
void Stage53Event60_DoNothing5(void *unused)
{
}

/* 0x800EC9E0 */
void Stage53Event60_DoNothing6(void *unused)
{
}

/* JP 0x800EF0E4; US 0x800EF0F8 */
EventStep g_stage53Event60Timeline[10] = {
    EVENT_STEP(0, 0, 260, Stage53Event60_DoNothing),
    EVENT_STEP(0, 1, 780, Stage53Event60_DoNothing2),
    EVENT_STEP(0, 2, 361, Stage53Event60_DoNothing3),
    EVENT_STEP(0, 3, 307, Stage53Event60_DoNothing4),
    EVENT_STEP(0, 4, 127, Stage53Event60_DoNothing5),
    EVENT_STEP(0, 5, EVENT_UNTIL_TOLD, Stage53Event60_LoadVoiceAndChangeArea),
    EVENT_STEP(0, 6, EVENT_UNTIL_TOLD, Stage53Event60_ChangeToArea2),
    EVENT_STEP(0, 7, EVENT_UNTIL_TOLD, Stage53Event60_ChangeToArea1),
    EVENT_STEP(0, 8, 280, Stage53Event60_DoNothing6),
    EVENT_END,
};

/* 0x800EC8F0 */
void Stage53Event60_ChangeToArea2(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    if (scene->cueTime == 1401) {
        transition->state = -1;
        transition->stage = 0x53;
        transition->area = 2;
        transition->angle = ANGLE_270;
        transition->placement = 0;
        transition->doorId = 0;
        transition->doorParam = 0;
        transition->posX = 0;
        transition->posY = 0;
        transition->posZ = 0;
        transition->fadeIn = 0xff;
        transition->fadeOut = 0xff;
        AdvanceEventSceneCue(1);
    }
}

/* 0x800EC76C */
void Stage53Event60_LoadVoiceAndChangeArea(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    switch (scene->cueTime) {
        case 0:
            scene->phase = 0;
            break;
        case 10:
            break;
#if MML2_REGION_JP
        case 115:
#else
        case 180:
#endif
            scene->phase = 1;
            break;
    }
    switch (scene->phase) {
        case 0:
            break;
        case 1:
            scene->flags |= EVENT_SKIP_LOCKED;
            if (IsCurrentStreamPlaying() != 0) {
                BeginCurrentStreamFade(8);
            }
            scene->phase++;
        case 2:
            if (IsCurrentStreamStopped() != 0) {
                QueueDiscFile(0x13b);
                scene->phase++;
                return;
            }
            break;
        case 3:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
                scene->actorTimeData.data.stage53Event60.voiceFileLoaded = 1;
                PlayVoiceClip(10);
                scene->phase++;
                return;
            }
            break;
        case 4:
            if (IsCurrentStreamPlaying() != 0) {
                transition->state = -1;
                transition->placement = 0;
                transition->doorId = 0;
                transition->doorParam = 0;
                transition->stage = 0x53;
                transition->area = 1;
                transition->posX = 0;
                transition->posY = 0;
                transition->posZ = 0;
                transition->angle = ANGLE_270;
                transition->fadeIn = 0xff;
                transition->fadeOut = 0xff;
                AdvanceEventSceneCue(1);
                scene->phase = 0;
                scene->flags &= ~EVENT_SKIP_LOCKED;
            }
    }
}
