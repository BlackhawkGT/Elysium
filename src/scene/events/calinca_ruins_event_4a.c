#include "event_scene.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "scalar_types.h"
#include "calinca_ruins_scene_tables.h"
#include "runtime_startup.h"
#include "player_struct.h"
#include "player_views.h"
#include "game_macros.h"
#include "sound_names.h"
#include "world_units.h"
#include "game_bin_functions.h"
#include "game_player_animation.h"
#include "game_player_status.h"
#include "main_resource_updates.h"
#include "main_tables.h"
#include "main_video_task.h"
#include "scene_functions.h"

/* 0x80100F10 */
void CalincaRuinsEvent4A_StartAndFadeMusic(EventScene *scene)
{
    int playerBusy;
    switch (scene->phase) {
        case 0:
            BeginEventSceneTimeline(g_calincaRuinsEvent4ACameraScript, g_calincaRuinsEvent4ATimeline);
            ResetSceneViewState();
            scene->phase = 1;
            scene->flags |= EVENT_SKIP_LOCKED;
        case 1:
            playerBusy = TryEnterPlayerEventState();
            if (playerBusy == 0) {
                FadeOutAudioChannels(AUDIO_CHANNEL_MUSIC, 1638, 0);
                EVENT_START_STEP(scene, 1);
                RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
            }
    }
}

/* 0x80101144 */
void CalincaRuinsEvent4A_SpawnRimblemenjiAndStartMusic(EventScene *scene)
{
    Player *player = &g_player;
    int soundState;
    switch (scene->cuePhase) {
        case 0:
            PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
            PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
            PLAYER_DATA(player)->scene.eyesHeld = 0;
            PLAYER_DATA(player)->scene.mouthHeld = 0;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = 0;
            player->position.components.y.value = WORLD_UNITS(-512);
            player->position.components.z.value = WORLD_UNITS(-2048);
            player->rotation.heading = 2048;
            SpawnEventEntity(&g_calincaRuinsEvent4ARimblemenji);
            scene->cuePhase++;
            break;
        case 1:
            soundState = AreAudioChannelFadesDone(AUDIO_CHANNELS_ALL_STREAMS);
            if (soundState != 0) {
                soundState = IsCurrentStreamStopped();
                if (soundState != 0) {
                    QueueDiscFile(0xdc);
                    scene->cuePhase++;
                    return;
                }
            }
            break;
        case 2:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0 && g_drawBufferIndex == 1) {
                PlaySoundAlways(MUSIC_RIMBLEMENJI_BATTLE);
                scene->flags &= ~EVENT_SKIP_LOCKED;
                scene->cuePhase++;
                return;
            }
            break;
    }
}

/* 0x80101054 */
void CalincaRuinsEvent4A_RespawnEntitiesAndFinish(EventScene *scene)
{
    Player *player = &g_player;
    int fadesDone;
    switch (scene->phase) {
        case 0:
            if (g_screenFadeDirection == 0) {
                if ((scene->flags & EVENT_SKIPPED) != 0) {
                    fadesDone = AreAudioChannelFadesDone(AUDIO_CHANNELS_ALL_STREAMS);
                    if (fadesDone == 0) {
                        return;
                    }
                    StartScreenFade(FADE_IN_FROM_BLACK_FAST, 0);
                }
                scene->phase++;
            }
            break;
        case 1:
            ControlEntityPools(POOLS_SPAWNED_UNITS | POOLS_SPAWNED_MODELS | POOLS_OBJECTS | POOLS_SPAWNED_ACTORS,
                               POOLS_REMOVE);
            SpawnStageEntities(g_calincaRuinsEvent4AStageEntities, 1);
            ReleasePlayerFromEvent();
            RestoreSceneControlLock();
            player->airborne = 0;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = 0;
            player->position.components.y.value = WORLD_UNITS(-512);
            player->position.components.z.value = WORLD_UNITS(-2048);
            player->rotation.heading = 2048;
            FinishEventScene();
            return;
    }
}
