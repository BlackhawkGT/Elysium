#include "angles.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "background_layers.h"
#include "calbania_event_69_spawns.h"
#include "camera.h"
#include "controller.h"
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
#include "late_scene_entry_steps.h"
#include "main_disc.h"
#include "main_resource_updates.h"
#include "main_state_words.h"
#include "main_video_task.h"
#include "map_piece.h"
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
#include "scene_script.h"
#include "screen_fade_state.h"
#include "ps1_libc.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "townsperson.h"
#include "units.h"
#include "world_functions.h"
#include "world_units.h"

/* 0x800FF9EC */
void CalbaniaEvent69_ShowShuttleFlyingAway(EventScene *scene)
{
    Actor *actor;
    switch (scene->cuePhase) {
        case 0:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            SpawnEventEntity(g_calbaniaEvent69ShuttleFlyingAway);
            scene->cuePhase++;
            return;
        case 1:
            if (scene->cueTime == 60) {
                StartScreenFade(FADE_IN_FROM_BLACK_SLOW, 0);
                g_backgroundLayers[0].cur.x.value = 0;
                g_backgroundLayers[0].cur.y.value = 0xd00000;
                scene->flags &= ~EVENT_SKIP_LOCKED;
                scene->cuePhase++;
                return;
            }
            break;
        case 2:
            actor = scene->entitiesData.actors[2];
            actor->position.components.z.parts.units++;
            if (scene->cueTime == 660) {
                scene->cuePhase++;
            }
            if (scene->cueTime >= 628) {
                g_backgroundLayers[0].cur.x.value += 0x8000;
                g_backgroundLayers[0].cur.y.value += 0x8000;
            } else {
                g_backgroundLayers[0].cur.x.value += 0x58bf;
                g_backgroundLayers[0].cur.y.value += 0x58bf;
            }
            return;
        case 3:
            actor = scene->entitiesData.actors[2];
            if ((scene->cueTime & 1) != 0 && actor->scale.x > 32) {
                actor->scale.x--;
                actor->scale.y--;
                actor->scale.z--;
            }
            if (scene->cueTime > 750) {
                actor->position.components.z.parts.units += 6;
                actor->rotation.heading -= 10;
            } else {
                actor->position.components.z.parts.units += 16;
            }
            if (scene->cueTime <= 756) {
                g_backgroundLayers[0].cur.x.value += 0x4000;
                g_backgroundLayers[0].cur.y.value += 0x4000;
            }
            if (scene->cueTime == 788) {
                StartScreenFade(FADE_OUT_TO_BLACK_SLOW, 0);
                scene->flags |= EVENT_SKIP_LOCKED;
                scene->cueSubPhase++;
            }
            if (scene->cueSubPhase != 0 && g_screenFadeDirection == 0) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
            }
    }
}

/* 0x800FF838 */
void CalbaniaEvent69_LaunchShuttle(EventScene *scene)
{
    AreaTransition *transition;
    int cueTime;
    Actor *actor;
    cueTime = scene->cueTime;
    actor = scene->entitiesData.actors[1];
    if (cueTime == 0) {
        EVENT_RESET_CUE_PHASES(scene);
    }
    switch (scene->cuePhase) {
        case 0:
            g_playerFlags &= ~ENTITY_VISIBLE;
            RemoveEventEntity(&g_calbaniaEvent69Entities.yuna);
            scene->entitiesData.headers[1]->spawn.settings.spawnSetting2 = 1;
            scene->cuePhase++;
            return;
        case 1:
            if (scene->cueTime == 30) {
                scene->cuePhase++;
                return;
            }
            break;
        case 2:
            actor->position.components.y.parts.units -= 4;
            if (scene->cueTime == 170) {
                actor->position.components.y.value = 0xf8500000;
                scene->cuePhase++;
                return;
            }
            break;
        case 3:
            actor->position.components.y.parts.units -= 192;
            if (actor->scale.x > 32) {
                actor->scale.x -= 32;
                actor->scale.y -= 32;
                actor->scale.z -= 32;
            }
            if (scene->cueTime == 234) {
                StartScreenFade(FADE_OUT_TO_BLACK_SLOW, 0);
                scene->flags |= EVENT_SKIP_LOCKED;
                scene->cuePhase++;
                return;
            }
            break;
        case 4:
            if (g_screenFadeDirection == 0) {
                transition = &g_areaTransition;
                transition->state = -1;
                transition->placement = 0;
                transition->doorId = 0;
                transition->doorParam = 0;
                transition->stage = 0x1f;
                transition->area = 1;
                transition->posX = 0;
                transition->posY = 0;
                transition->posZ = 0;
                transition->angle = 0;
                transition->fadeOut = 0xff;
                transition->fadeIn = 0xff;
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
            }
    }
}

/* 0x800FF51C */
void CalbaniaEvent69_FadeOutAndChangeStage(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    Player *player = &g_player;
    int soundState;
    switch (scene->phase) {
        case 0:
            StartVibration(0, VIBRATION_STOP);
            RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            ResetAllMessageBoxes(0);
            if (scene->actorTimeData.data.calbania69.musicFadeStarted == 0) {
                FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 2047, 0);
            }
            soundState = IsCurrentStreamPlaying();
            if (soundState != 0) {
                BeginCurrentStreamFade(8);
            }
            scene->phase++;
        case 1:
            soundState = IsCurrentStreamStopped();
            if (soundState != 0 && AreAudioChannelFadesDone(AUDIO_CHANNELS_ALL_STREAMS) != 0) {
                scene->phase++;
                transition->state = 2;
                transition->placement = 0;
                transition->doorId = 0;
                transition->doorParam = 0;
                transition->stage = 0x40;
                transition->area = 1;
                transition->posX = 128;
                transition->posY = -65;
                transition->posZ = 0;
                transition->angle = ANGLE_90;
                transition->fadeIn = 0xff;
                transition->fadeOut = 2;
            }
            break;
        case 2:
            if (transition->state != 0) {
                return;
            }
            ReleasePlayerFromEvent();
            RestoreSceneControlLock();
            player->flags |= ENTITY_VISIBLE;
            IncrementSceneCommandCounter();
            SetPendingVoiceClipSeek(-1);
            FinishEventScene();
            return;
    }
}

/* 0x800FF790 */
void CalbaniaEvent69_PlacePlayerAndYuna(EventScene *scene)
{
    EntityBody *actor;
    if (scene->cueTime == 0) {
        Player *player;
        uint16_t cue = 0;
        player = &g_player;
        memcpy((uint8_t *)scene + offsetof(EventScene, cuePhase), &cue, sizeof(cue));
        g_mapVisibilityHeightScale = 24;
        FIObjectPlaced(&g_player); /* frame interpolation */
        player->position.components.x.value = 0xfa400000;
        player->position.components.y.value = 0xfd930000;
        player->position.components.z.value = 0xfc800000;
        player->rotation.heading = ANGLE_135;
        actor = scene->entitiesData.bodies[0];
        FIObjectPlaced(actor); /* frame interpolation */
        actor->position.components.x.value = 0xf9000000;
        actor->position.components.y.value = 0xfd6f0000;
        actor->position.components.z.value = 0xfc000000;
        actor->rotation.heading = ANGLE_135;
        return;
    }
    if (scene->cueTime == 450) {
        FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 546, 0);
        scene->actorTimeData.data.calbania69.musicFadeStarted = 1;
    }
}

/* 0x800FF6C4 */
void CalbaniaEvent69_SpawnYunaAndShuttle(EventScene *scene)
{
    Player *player;
    switch (scene->cuePhase) {
        case 0:
            ControlEntityPools(POOLS_ALL_SPAWNED, POOLS_REMOVE);
            SpawnEventEntity(&g_calbaniaEvent69Entities.yuna);
            SpawnEventEntity(&g_calbaniaEvent69Entities.shuttle);
            player = &g_player;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = 0xf9c00000;
            player->position.components.y.value = 0xfdaf0000;
            player->position.components.z.value = 0xfa400000;
            player->rotation.heading = ANGLE_135;
            RequestPlayerAnimation(0x80, 0, PLAYER_ANIMATION_RESTART);
            scene->cuePhase++;
            break;
        case 1:
            return;
    }
}

/* 0x800FF374 */
void CalbaniaEvent69_LoadVoiceAndStart(EventScene *scene)
{
    Player *player = &g_player;
    int result;
    switch (scene->phase) {
        case 0:
            ResetSceneViewState();
            scene->actorTimeData.data.calbania69.musicFadeStarted = 0;
            scene->phase++;
        case 1:
            result = TryEnterPlayerEventState();
            if (result == 0) {
                PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
                PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
                PLAYER_DATA(player)->scene.eyesHeld = 0;
                PLAYER_DATA(player)->scene.mouthHeld = 0;
                scene->phase++;
                return;
            }
            break;
        case 2:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
                QueueVoiceClipSeek(0x15);
                scene->phase++;
                return;
            }
            break;
        case 3:
            if ((g_discRequestFlags & DISC_SEEKING) == 0) {
                QueueDiscVoiceClip(0x15);
                scene->phase++;
                return;
            }
            break;
        case 4:
            result = IsCurrentStreamPlaying();
            if (result != 0) {
                BeginEventSceneTimeline(g_calbaniaEvent69CameraScript, g_calbaniaEvent69Timeline);
                EVENT_START_STEP(scene, 1);
            }
    }
}

/* 0x80108DBC */
SceneWord g_calbaniaEvent69CameraScript[79] = {
    SCENE_AT_FRAME(0),
    SCENE_MAP_SCALE(0),
    SCENE_FOCUS_AT(-1704, -708, -1376),
    SCENE_CAMERA_ANGLE(2560, 68, 508),

    SCENE_AT_CUE(1, 0),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_ON_ENTITY(0, 0, -148, -16),
    SCENE_CAMERA_ANGLE(3272, 0, 148),

    SCENE_AT_CUE(2, 0),
    SCENE_MAP_SCALE(1),
    SCENE_FOCUS_ON_PLAYER(-16, -140, 20),
    SCENE_CAMERA_ANGLE(2416, 92, 160),

    SCENE_AT_CUE(3, 0),
    SCENE_MAP_SCALE(0),
    SCENE_FOCUS_AT(-2688, -1724, -1056),
    SCENE_CAMERA_ANGLE(528, 44, 1664),

    SCENE_AT_CUE(3, 30),
    SCENE_GLIDE_FOCUS(GLIDE_STEADY, 120, -2688, -1100, -1056),

    SCENE_AT_CUE(4, 0),
    SCENE_MAP_SCALE(0),
    SCENE_CAMERA_PLACED,
    SCENE_FOCUS_ON_ENTITY(1, 0, 128, 0),
    SCENE_CAMERA_AT(256, -1024, -3072),

    SCENE_AT_CUE(4, 170),
    SCENE_FOCUS_STAYS,
    SCENE_FOCUS_AT(-2304, -3700, -256),
    SCENE_CAMERA_AT(-512, 0, -2048),

    SCENE_AT_CUE(5, 0),
    SCENE_MAP_SCALE(0),
    SCENE_FOCUS_STAYS,
    SCENE_CAMERA_ORBITS,
    SCENE_FOCUS_AT(0, 0, 0),
    SCENE_CAMERA_ANGLE(-512, -512, 3072),
    SCENE_END,
};

/* 0x80108EF8 (US 0x80109478) */
EventStep g_calbaniaEvent69Timeline[7] = {
    EVENT_STEP(0, 0, 180, CalbaniaEvent69_SpawnYunaAndShuttle),
    EVENT_STEP(0, 1, 400, DoNothing),
    EVENT_STEP(0, 2, 220, CalbaniaEvent69_TurnPlayerAround),
    EVENT_STEP(0, 3, 480, CalbaniaEvent69_PlacePlayerAndYuna),
    EVENT_STEP(0, 4, EVENT_UNTIL_TOLD, CalbaniaEvent69_LaunchShuttle),
    EVENT_STEP(0, 5, EVENT_UNTIL_TOLD, CalbaniaEvent69_ShowShuttleFlyingAway),
    EVENT_END,
};

/* 0x800FF76C */
void CalbaniaEvent69_TurnPlayerAround(EventScene *scene)
{
    if (scene->cueTime == 0) {
        EVENT_RESET_CUE_PHASES(scene);
        g_playerRotY = ANGLE_180;
    }
}
