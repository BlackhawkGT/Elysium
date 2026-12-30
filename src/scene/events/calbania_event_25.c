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
#include "message_functions.h"
#include "player.h"
#include "player_functions.h"
#include "player_struct.h"
#include "player_views.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"

/* 0x80100740 */
void CalbaniaEvent25_PlayVoiceAndStart(EventScene *scene)
{
    Player *player = &g_player;
    FaceMotion *track;
    uint8_t flags;
    int result;
    switch (scene->phase) {
        case 0:
            if (g_screenFadeDirection == 0) {
                scene->phase++;
                scene->flags |= EVENT_SKIP_LOCKED;
                PlayVoiceClip(0xf);
                ControlEntityPools(0xefe, POOLS_REMOVE);
                ResetSceneViewState();
                return;
            }
            break;
        case 1:
            result = IsCurrentStreamPlaying();
            if (result != 0) {
                StartScreenFade(FADE_IN_FROM_BLACK, 0);
                scene->phase++;
                BeginEventSceneTimeline(g_calbaniaEvent25Commands, g_calbaniaEvent25Timeline);
                AdvanceEventSceneTimeline();
                PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
                PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
                PLAYER_DATA(player)->scene.eyesHeld = 0;
                PLAYER_DATA(player)->scene.mouthHeld = 0;
                FIObjectPlaced(&g_player); /* frame interpolation */
                player->position.components.y.value = 0;
                player->position.components.x.value = 0x1e00000;
                player->position.components.z.value = 0xac00000;
                player->rotation.heading = 608;
                return;
            }
            break;
        case 2:
            result = TryEnterPlayerEventState();
            if (result != 0) {
                return;
            }
            scene->phase++;
            RequestPlayerAnimation(0x8e, 0, PLAYER_ANIMATION_RESTART);
            track = &scene->playerFace;
            InitializeDualMotionTrack(track, g_calbaniaEvent25PlayerEyeAnimations,
                                      g_calbaniaEvent25PlayerMouthAnimations);
            SetEyeAnimation(track, 0, 0);
            SetMouthAnimation(track, 0, 0);
        case 3:
            flags = scene->flags;
            EVENT_START_STEP(scene, 1);
            scene->flags = flags & ~EVENT_SKIP_LOCKED;
    }
}

/* 0x80100968 */
void CalbaniaEvent25_ChangeAreaAndFinish(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    Player *player = &g_player;
    int streamStatus;
    switch (scene->phase) {
        case 0:
            if ((scene->flags & EVENT_SKIPPED) == 0) {
                StartScreenFade(FADE_OUT_TO_BLACK_AT_ONCE, 0);
            }
            streamStatus = IsCurrentStreamPlaying();
            if (streamStatus != 0) {
                BeginCurrentStreamFade(8);
            }
            scene->phase++;
            break;
        case 1:
            streamStatus = IsCurrentStreamStopped();
            if (streamStatus != 0 && g_screenFadeDirection == 0) {
                scene->phase++;
                return;
            }
            break;
        case 2:
            transition->state = 2;
            transition->placement = 0;
            transition->doorId = 0;
            transition->doorParam = 0;
            transition->stage = 0x30;
            transition->area = 2;
            transition->posX = 480;
            transition->posY = 0;
            transition->posZ = 2752;
            transition->angle = 608;
            transition->fadeIn = 0xff;
            transition->fadeOut = 0;
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            ReleasePlayerFromEvent();
            RestoreSceneControlLock();
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = 0x1e00000;
            player->flags |= ENTITY_VISIBLE;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.y.value = 0;
            player->position.components.z.value = 0xac00000;
            player->rotation.heading = 608;
            FinishEventScene();
            return;
    }
}

/* 0x80100AD8 */
void CalbaniaEvent25_MovePlayerForward(EventScene *scene)
{
    if (scene->cueTime == 0) {
        scene->cuePhase = 0;
    }
    if (scene->cuePhase == 0) {
        MoveEntityLocal((struct EntityBody *)&g_player, 0, 0, -240);
    }
}

/* 0x80100E60 */
void CalbaniaEvent25_PlayerTalksWithShu(EventScene *scene)
{
    switch (scene->cueTime) {
        case 5:
            RequestPlayerAnimation(0x91, 0, PLAYER_ANIMATION_RESTART);
            SetEyeAnimation(&scene->playerFace, 1, 0);
            SetMouthAnimation(&scene->playerFace, 1, 0);
            return;
        case 45:
            SetMouthAnimation(&scene->playerFace, 2, 0);
            return;
        case 102:
            SetMouthAnimation(&scene->playerFace, 2, 0);
            return;
        case 87:
        case 137:
            SetMouthAnimation(&scene->playerFace, 0, 0);
            return;
        case 105:
            scene->entitiesData.headers[2]->spawn.settings.spawnSetting = 1;
            return;
        case 145:
            scene->entitiesData.headers[2]->spawn.settings.spawnSetting = 2;
            return;
        case 271:
            RequestPlayerAnimation(0x92, 0, PLAYER_ANIMATION_RESTART);
            return;
        case 291:
            RequestPlayerAnimation(0x93, 0, PLAYER_ANIMATION_RESTART);
            return;
        case 321:
            RequestPlayerAnimation(0x94, 0, PLAYER_ANIMATION_RESTART);
            scene->entitiesData.headers[2]->spawn.settings.spawnSetting = 3;
            return;
        case 351:
            RequestPlayerAnimation(0x95, 0, PLAYER_ANIMATION_RESTART);
            scene->entitiesData.headers[2]->spawn.settings.spawnSetting = 4;
            return;
        case 411:
            RequestPlayerAnimation(0x96, 0, PLAYER_ANIMATION_RESTART);
            return;
        case 450:
            scene->entitiesData.headers[2]->spawn.settings.spawnSetting = 5;
    }
}

/* 0x80100B28 */
void CalbaniaEvent25_WalkInAndSwitchArea(EventScene *scene)
{
    Player *player;
    AreaTransition *transition = &g_areaTransition;
    switch (scene->cueTime) {
        case 0:
            scene->cuePhase = 0;
            PlaySoundAlways(MUSIC_GLYDES_BASE_5);
            break;
        case 10:
            SpawnEventEntity(&g_calbaniaEvent25GlydeDracheAceDescending);
            break;
        case 20:
            scene->cuePhase = 1;
            RequestPlayerAnimation(0x8f, 0, PLAYER_ANIMATION_RESTART);
            break;
        case 25:
            scene->entitiesData.headers[0]->spawn.settings.spawnSetting = 1;
            break;
        case 75:
            transition->state = -1;
            transition->placement = 0;
            transition->doorId = 0;
            transition->doorParam = 0;
            transition->stage = 0x30;
            transition->area = 4;
            player = &g_player;
            transition->posX = player->position.components.x.parts.units;
            transition->posY = player->position.components.y.parts.units;
            transition->posZ = player->position.components.z.parts.units;
            transition->fadeIn = 0xff;
            transition->fadeOut = 0xff;
            AdvanceEventSceneCue(1);
    }
    if (scene->cuePhase == 0) {
        MoveEntityLocal((struct EntityBody *)&g_player, 0, 0, -240);
    }
}

/* 0x80100C64 */
void CalbaniaEvent25_HidePlayerAndSignalBirdbots(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    Player *player = &g_player; /* Dead code - set but never used. */
    switch (scene->cueTime) {
        case 0:
            g_player.flags ^= ENTITY_VISIBLE;
            return;
        case 10:
            scene->entitiesData.headers[4]->spawn.settings.spawnSetting = 1;
            return;
        case 35:
            scene->entitiesData.headers[4]->spawn.settings.spawnSetting = 2;
            return;
        case 60:
            scene->entitiesData.headers[5]->spawn.settings.spawnSetting = 1;
            return;
        case 120:
            transition->state = -1;
            transition->stage = 0x30;
            transition->area = 2;
            transition->placement = 0;
            transition->doorId = 0;
            transition->doorParam = 0;
            transition->posX = g_player.position.components.x.parts.units;
            transition->posY = g_player.position.components.y.parts.units;
            transition->posZ = g_player.position.components.z.parts.units;
            transition->fadeIn = 0xff;
            transition->fadeOut = 0xff;
            AdvanceEventSceneCue(1);
    }
}

/* 0x80100D6C */
void CalbaniaEvent25_ShowPlayerAndPlaceShu(EventScene *scene)
{
    LongVector rotated;
    Player *player;
    if (scene->cueTime == 0) {
        player = &g_player;
        scene->cuePhase = 0;
        player->flags ^= ENTITY_VISIBLE;
        RequestPlayerAnimation(0x90, 0, PLAYER_ANIMATION_RESTART);
        SpawnEventEntity(&g_calbaniaEvent25Shu);
        SpawnEventEntity(&g_calbaniaEvent25GlydeDracheAceHovering);
        RotateVectorY(&rotated, player->rotation.heading, 2032, 0, 560);
        ((CalbaniaEvent25EntityFacing *)scene->entitiesData.entities[2])->object.position.components.x.value =
            player->position.components.x.value + rotated.x;
        ((CalbaniaEvent25EntityFacing *)scene->entitiesData.entities[2])->object.position.components.y.value =
            player->position.components.y.value;
        ((CalbaniaEvent25EntityFacing *)scene->entitiesData.entities[2])->object.position.components.z.value =
            player->position.components.z.value + rotated.z;
        ((CalbaniaEvent25EntityFacing *)scene->entitiesData.entities[2])->facing.current =
            ((CalbaniaEvent25PlayerFacing *)player)->facing.current;
    }
}
