#include "angles.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "item_ids.h"
#include "items.h"
#include "player.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"
#include "area_transition.h"
#include "player_struct.h"
#include "player_functions.h"
#include "map_piece.h"
#include "sound_names.h"
#include "game_bin_functions.h"
#include "game_bin_gameplay.h"
#include "game_player_animation.h"
#include "game_player_status.h"
#include "main_state_words.h"
#include "main_tables.h"
#include "main_video_task.h"

/* 0x800F81A0 */
void MandaEvent1C_HoldPlayerFace(EventScene *scene)
{
    HoldPlayerEyes(&scene->playerFace, 0x1b);
    HoldPlayerMouth(&scene->playerFace, 0x15);
}

/* 0x800F7908 */
void MandaEvent1C_PlacePlayerAndSpawnJagdKrabbe(EventScene *scene)
{
    if (scene->cueTime == 0) {
        Player *player;
        ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
        g_modelBufferIndex ^= 1;
        SelectActorRenderBuffer();
        player = &g_player;
        FIObjectPlaced(&g_player); /* frame interpolation */
        player->position.components.x.value = 0;
        player->position.components.y.value = WORLD_UNITS(-224);
        player->position.components.z.value = WORLD_UNITS(-1536);
        player->rotation.heading = 2048;
        SpawnEventEntity(g_mandaEvent1CJagdKrabbe);
        scene->entitiesData.actors[0]->spawn.settings.spawnSetting = scene->actorTimeData.data.manda1C.lostArms;
        scene->flags &= ~EVENT_SKIP_LOCKED;
    }
}

/* 0x800F7D4C */
void MandaEvent1C_PlayerSpeaksThenListens(EventScene *scene)
{
    switch (scene->cueTime) {
        case 5:
            RequestPlayerAnimation(0x82, 0, PLAYER_ANIMATION_RESTART);
            SetEyeAnimation(&scene->playerFace, 1, 0);
            SetMouthAnimation(&scene->playerFace, 1, 0);
            scene->actorTimeData.actor.speaker = 4;
            return;
        case 17:
            HoldPlayerMouth(&scene->playerFace, 0x18);
            return;
        case 29:
            SetMouthAnimation(&scene->playerFace, 1, 0);
            return;
        case 48:
            HoldPlayerMouth(&scene->playerFace, 0x18);
            scene->actorTimeData.actor.speaker = 0;
            return;
        case 64:
            SetMouthAnimation(&scene->playerFace, 1, 0);
            scene->actorTimeData.actor.speaker = 4;
            return;
        case 140:
            HoldPlayerMouth(&scene->playerFace, 0x18);
            scene->actorTimeData.actor.speaker = 0;
            return;
        case 155:
            scene->actorTimeData.actor.speaker = 2;
            return;
        case 197:
            scene->actorTimeData.actor.speaker = 2;
            return;
        case 187:
        case 341:
            scene->actorTimeData.actor.speaker = 0;
            return;
    }
}

/* 0x800F7FE4 */
void MandaEvent1C_TronAndTeiselSpeak(EventScene *scene)
{
    switch (scene->cueTime) {
        case 10:
            scene->actorTimeData.actor.speaker = 5;
            return;
        case 128:
            scene->actorTimeData.actor.speaker = 5;
            return;
        case 58:
        case 190:
            scene->actorTimeData.actor.speaker = 3;
            return;
        case 48:
        case 118:
        case 170:
        case 221:
            scene->actorTimeData.actor.speaker = 0;
            return;
        case 110:
            scene->entitiesData.models[2]->spawn.settings.spawnSetting = 1;
            return;
        case 280:
            AdvanceEventSceneCue(1);
            return;
    }
}

/* 0x800F7660 */
void MandaEvent1C_ChangeAreaAndResetMapPieces(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    switch (scene->phase) {
        case 0:
            StartVibration(0, VIBRATION_STOP);
            if (IsCurrentStreamPlaying() != 0) {
                BeginCurrentStreamFade(8);
            }
            if ((scene->flags & EVENT_SKIPPED) == 0) {
                StartScreenFade(FADE_OUT_TO_BLACK, 0);
            } else {
                ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            }
            scene->phase++;
        case 1:
            if (IsCurrentStreamStopped() == 0 || AreAudioChannelFadesDone(AUDIO_CHANNELS_ALL_STREAMS) == 0 ||
                g_screenFadeDirection != 0) {
                break;
            }
            QueueDiscFile(0xc0);
            scene->flags |= EVENT_SKIP_LOCKED;
            scene->phase++;
        case 2:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) != 0) {
                break;
            }
            transition->state = 2;
            transition->placement = 0;
            transition->doorId = 0;
            transition->doorParam = 0;
            transition->stage = 0x25;
            transition->area = 0;
            transition->posX = -256;
            transition->posY = -224;
            transition->posZ = -993;
            transition->angle = ANGLE_180;
            transition->fadeIn = 0xff;
            transition->fadeOut = 2;
            scene->phase++;
        case 3:
            if (transition->state != 0) {
                break;
            }
            scene->flags &= ~EVENT_SKIP_LOCKED;
            ReleasePlayerFromEvent();
            RestoreSceneControlLock();
            g_player.airborne = 0;
            g_player.holdAnimation = 0;
            g_player.flags |= ENTITY_ACTIVE | ENTITY_VISIBLE;
            SetMapPieceState(g_mapCells[g_mapCellCountX * (55 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute, 0);
            SetMapPieceState(g_mapCells[g_mapCellCountX * (73 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute, 0);
            PlaySoundAlways(MUSIC_POKTE_VILLAGE);
            IncrementSceneCommandCounter();
            FinishEventScene();
            break;
    }
}
