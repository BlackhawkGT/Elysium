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
#include "main_video_task.h"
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
#include "sound_names.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "units.h"
#include "world_units.h"

/* 0x800ECA24 */
void Stage53Event61_StartAndPlayVoice(EventScene *scene)
{
    Player *player = &g_player;
    uint8_t sceneFlags;
    switch (scene->phase) {
        case 0:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            BeginEventSceneTimeline(g_stage53Event61CameraScript, g_stage53Event61Timeline);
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
                PlayVoiceClip(0xb);
                scene->phase++;
            }
            break;
        case 2:
            if (IsCurrentStreamPlaying() == 0) {
                return;
            }
            sceneFlags = scene->flags;
            EVENT_START_STEP(scene, 1);
            scene->flags = sceneFlags & ~EVENT_SKIP_LOCKED;
            return;
    }
}

/* 0x800ECC14 */
void Stage53Event61_ChangeStageAndFinish(EventScene *scene)
{
    Player *player;
    AreaTransition *transition = &g_areaTransition;
    switch (scene->phase) {
        case 0:
            StartVibration(0, VIBRATION_STOP);
            if (IsCurrentStreamPlaying() != 0) {
                BeginCurrentStreamFade(8);
            }
            scene->phase++;
        case 1:
            if (IsCurrentStreamStopped() != 0 && g_screenFadeDirection == 0) {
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
            }
            break;
        case 2:
            if (transition->state != 0) {
                return;
            }
            ReleasePlayerFromEvent();
            RestoreSceneControlLock();
            player = &g_player;
            player->airborne = 0;
            player->flags |= ENTITY_VISIBLE;
            player->holdAnimation = 0;
            FinishEventScene();
            return;
    }
}

/* 0x800ECD60 */
void Stage53Event61_ChangeToArea2(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    if (scene->cueTime == 785) {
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

/* 0x800ECF28 */
void Stage53Event61_PlayExplosionSounds(EventScene *scene)
{
    switch (scene->cueTime) {
        case 0:
            scene->phase = 0;
            scene->counter = 0;
            return;
        case 5:
            PlaySoundPanned(SOUND_SMALL_EXPLOSION, 0, scene->cueTime / 2 + 20);
            return;
        case 9:
            PlaySoundPanned(SOUND_SMALL_EXPLOSION, 0, scene->cueTime / 2 + 20);
            return;
        case 12:
            PlaySoundPanned(SOUND_SMALL_EXPLOSION, 0, scene->cueTime / 2 + 20);
            return;
        case 16:
            PlaySoundPanned(SOUND_SMALL_EXPLOSION, 0, scene->cueTime / 2 + 20);
            return;
        case 20:
            PlaySoundPanned(SOUND_SMALL_EXPLOSION, 0, scene->cueTime / 2 + 20);
            return;
        case 25:
            PlaySoundPanned(SOUND_SMALL_EXPLOSION, 0, scene->cueTime / 2 + 20);
            return;
        case 30:
            PlaySoundPanned(SOUND_SMALL_EXPLOSION, 0, scene->cueTime / 2 + 20);
            return;
        case 35:
            PlaySoundPanned(SOUND_SMALL_EXPLOSION, 0, scene->cueTime / 2 + 20);
            return;
        case 42:
            PlaySoundPanned(SOUND_SMALL_EXPLOSION, 0, scene->cueTime / 2 + 20);
            return;
        case 48:
            PlaySoundPanned(SOUND_LARGE_EXPLOSION, 0, scene->cueTime / 2 + 20);
            return;
    }
}

/* JP 0x800EF290; US 0x800EF2A4 */
EventStep g_stage53Event61Timeline[4] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, Stage53Event61_ChangeToArea2),
    EVENT_STEP(0, 1, EVENT_UNTIL_TOLD, Stage53Event61_FadeOutThenChangeToArea1),
    EVENT_STEP(0, 2, 589, Stage53Event61_PlayExplosionSounds),
    EVENT_END,
};

/* 0x800ECDD8 */
void Stage53Event61_FadeOutThenChangeToArea1(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    switch (scene->cueTime) {
        case 0:
            scene->phase = 0;
            scene->counter = 0;
            break;
        case 187:
            StartScreenFade(FADE_OUT_TO_BLACK, 0);
            scene->phase++;
            break;
    }
    switch (scene->phase) {
        case 0:
            break;
        case 1:
            if (g_screenFadeDirection != 0) {
                return;
            }
            scene->phase++;
        case 2:
            if (scene->counter++ <= 30) {
                return;
            }
            scene->phase++;
        case 3:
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
            StartScreenFade(FADE_IN_FROM_BLACK, 0);
            AdvanceEventSceneCue(1);
            scene->phase++;
            break;
    }
}
