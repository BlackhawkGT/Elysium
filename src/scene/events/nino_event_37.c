#include "angles.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "controller.h"
#include "dialogue_event.h"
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
#include "long_vector_views.h"
#include "main_disc.h"
#include "main_video_task.h"
#include "menu_data.h"
#include "menu_functions.h"
#include "message_data.h"
#include "message_functions.h"
#include "minimap_runtime_state.h"
#include "nino_event_37.h"
#include "packet_tags.h"
#include "player.h"
#include "player_functions.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "runtime_startup.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "scene_script.h"
#include "sound_names.h"
#include "staff_roll.h"
#include "staff_roll_steps.h"
#include "stage57_scene.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "townsperson.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"

/* 0x800FB4CC */
void NinoEvent37_HidePlayerAndSetTransition(EventScene *scene)
{
    Player *player = &g_player;
    AreaTransition *transition = &g_areaTransition;
    switch (scene->phase) {
        case 0:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            BeginEventSceneTimeline(g_ninoEvent37CameraScript, g_ninoEvent37Timeline);
            ResetSceneViewState();
            scene->flags |= EVENT_SKIP_LOCKED;
            PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
            PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
            PLAYER_DATA(player)->scene.eyesHeld = 0;
            PLAYER_DATA(player)->scene.mouthHeld = 0;
            player->flags &= ~ENTITY_VISIBLE;
            scene->phase = 1;
        case 2:
            transition->state = -1;
            transition->placement = 0;
            transition->doorId = 0;
            transition->doorParam = 0;
            transition->stage = 0x18;
            transition->area = 3;
            transition->posX = 0;
            transition->posY = 0;
            transition->posZ = 0;
            transition->angle = 0;
            transition->fadeIn = 0xff;
            transition->fadeOut = 0xff;
            scene->phase = 3;
            break;
        case 3:
            break;
        default:
            return;
    }
    if (TryEnterPlayerEventState() == 0) {
        EVENT_START_STEP(scene, 1);
        RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
    }
}

/* 0x800FB69C */
void NinoEvent37_ChangeAreaAndFinish(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    Player *player = &g_player;
    switch (scene->phase) {
        case 0:
            if (IsCurrentStreamPlaying() != 0) {
                BeginCurrentStreamFade(8);
            }
            scene->phase++;
        case 1:
            if (IsCurrentStreamStopped() != 0 && g_screenFadeDirection == 0) {
                scene->phase++;
                return;
            }
            break;
        case 2:
            if ((scene->flags & EVENT_SKIPPED) != 0) {
                QueueDiscFile(0x8d);
            }
            scene->phase++;
            return;
        case 3:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
                transition->state = -1;
                transition->placement = 0;
                transition->doorId = 0;
                transition->doorParam = 0;
                transition->stage = 0x18;
                transition->area = 0;
                transition->posX = 0;
                transition->posY = -2657;
                transition->posZ = 0;
                transition->angle = 0;
                transition->fadeIn = 0xff;
                transition->fadeOut = 0xff;
                scene->phase++;
                if ((scene->flags & EVENT_SKIPPED) != 0) {
                    StartScreenFade(FADE_IN_FROM_BLACK_FAST, 0);
                    return;
                }
            }
            break;
        case 4:
            if (transition->state == 0) {
                ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
                g_modelBufferIndex ^= 1;
                SelectActorRenderBuffer();
                SpawnStageEntities(g_ninoEvent37StageEntities, 1);
                SpawnStageEntities(&g_ninoEvent37StageModels, 2);
                ReleasePlayerFromEvent();
                RestoreSceneControlLock();
                player->airborne = 0;
                player->flags |= ENTITY_VISIBLE;
                SetPendingVoiceClipSeek(0xa);
                FinishEventScene();
            }
    }
}

/* 0x800FB9C8 */
void NinoEvent37_SpawnBirdbotsAndChangeArea(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    switch (scene->cueTime) {
        case 0:
            RemoveEventEntity(&g_ninoEvent37Drache);
            g_modelBufferIndex ^= 1;
            SelectActorRenderBuffer();
            SpawnEventEntity(&g_ninoEvent37Birdbot1);
            SpawnEventEntity(&g_ninoEvent37Birdbot2);
            SpawnEventEntity(&g_ninoEvent37Birdbot3);
            SpawnEventEntity(&g_ninoEvent37Birdbot4);
            SpawnEventEntity(&g_ninoEvent37Birdbot5);
            scene->flags &= ~EVENT_SKIP_LOCKED;
            break;
        case 509:
            transition->state = -1;
            transition->placement = 0;
            transition->doorId = 0;
            transition->doorParam = 0;
            transition->stage = 0x18;
            transition->area = 0;
            transition->posX = 0;
            transition->posY = -2689;
            transition->posZ = 0;
            transition->angle = 3584;
            transition->fadeIn = 0xff;
            transition->fadeOut = 0xff;
            EVENT_RESET_CUE_PHASES(scene);
            break;
    }
}

/* 0x800FBCB4 */
void NinoEvent37_QueueDatLoadAfterStream(EventScene *scene)
{
    if (scene->cuePhase == 0) {
        if (IsCurrentStreamStopped() != 0 && scene->cueTime > 50) {
            QueueDiscFile(0x8d);
            AdvanceEventSceneCue(1);
        }
    }
}

/* 0x800FBAC4 */
void NinoEvent37_FireBusterAndChangeArea(EventScene *scene)
{
    Player *player = &g_player;
    AreaTransition *transition = &g_areaTransition;
    Unit *unit;
    short armToHand[3];
    switch (scene->cuePhase) {
        case 0:
            player->flags |= ENTITY_VISIBLE;
            player->rotation.heading = 3584;
            RequestPlayerAnimation(0x81, 0, PLAYER_ANIMATION_RESTART);
            scene->cuePhase++;
        case 1:
            if (player->animationFrame == 0 && (unit = CreateStageUnit()) != 0) {
                unit->flags = 3;
                unit->type = 5;
                unit->variant = 0;
                armToHand[0] = ((player->partPositions[7].x - player->partPositions[6].x) * 5) >> (g_mapScaleShift + 1);
                armToHand[1] = ((player->partPositions[7].y - player->partPositions[6].y) * 5) >> (g_mapScaleShift + 1);
                armToHand[2] = ((player->partPositions[7].z - player->partPositions[6].z) * 5) >> (g_mapScaleShift + 1);
                unit->position.x = (player->partPositions[6].x >> g_mapScaleShift) + armToHand[0];
                unit->position.y = (player->partPositions[6].y >> g_mapScaleShift) + armToHand[1];
                unit->position.z = (player->partPositions[6].z >> g_mapScaleShift) + armToHand[2];
                unit->spawn.values.spawnValue = 0x80;
                PlaySoundAtShortPosition(SOUND_BUSTER_SHOT, &unit->position.x);
            }
            break;
    }
    if (scene->cueTime == 349) {
        transition->state = -1;
        transition->placement = 0;
        transition->doorId = 0;
        transition->doorParam = 0;
        transition->stage = 0x18;
        transition->area = 3;
        transition->posX = 0;
        transition->posY = 0;
        transition->posZ = 0;
        transition->angle = 0;
        transition->fadeIn = 0xff;
        transition->fadeOut = 0xff;
        EVENT_RESET_CUE_PHASES(scene);
        scene->flags |= EVENT_SKIP_LOCKED;
    }
}

/* 0x80107FE4 */
SceneWord g_ninoEvent37CameraScript[76] = {
    SCENE_AT_FRAME(0),
    SCENE_SPAWN(&g_ninoEvent37Spawns[0]),
    SCENE_SPAWN(&g_ninoEvent37Spawns[1]),
    SCENE_FOCUS_ON_ENTITY(1, 454, -32, -826),
    SCENE_CAMERA_ANGLE(3814, 32, 704),
    SCENE_FOCUS_DRIFT(0, 0, 0),
    SCENE_ANGLE_DRIFT(0, 0, 0),

    SCENE_AT_CUE(1, 0),
    SCENE_FOCUS_AT(0, -64, 168),
    SCENE_CAMERA_ANGLE(0, 182, 560),

    SCENE_AT_CUE(2, 0),
    SCENE_SPAWN(&g_ninoEvent37Spawns[8]),
    SCENE_SPAWN(&g_ninoEvent37Spawns[9]),
    SCENE_SPAWN(&g_ninoEvent37Spawns[10]),
    SCENE_SPAWN(&g_ninoEvent37Spawns[11]),
    SCENE_FOCUS_ON_PLAYER(917, -1266, -675),
    SCENE_CAMERA_ANGLE(3504, 486, 560),
    SCENE_GLIDE_FOCUS(GLIDE_STEADY, 350, 348, -528, -268),
    SCENE_GLIDE_ANGLE(GLIDE_STEADY, 350, 3504, 486, 560),

    SCENE_AT_CUE(3, 0),
    SCENE_SPAWN(&g_ninoEvent37Spawns[7]),
    SCENE_FOCUS_AT(622, -5712, -1536),
    SCENE_CAMERA_ANGLE(3814, -48, 704),

    SCENE_AT_CUE(3, 50),
    SCENE_GLIDE_FOCUS(GLIDE_STEADY, 180, 622, -5712, -1536),
    SCENE_GLIDE_ANGLE(GLIDE_STEADY, 180, 3814, 288, 704),
    SCENE_END,
};

/* 0x80108114 */
EventStep g_ninoEvent37Timeline[5] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, NinoEvent37_PlayVoiceAndChangeArea),
    EVENT_STEP(0, 1, 510, NinoEvent37_SpawnBirdbotsAndChangeArea),
    EVENT_STEP(0, 2, 350, NinoEvent37_FireBusterAndChangeArea),
    EVENT_STEP(0, 3, EVENT_UNTIL_TOLD, NinoEvent37_QueueDatLoadAfterStream),
    EVENT_END,
};

/* 0x800FB884 */
void NinoEvent37_PlayVoiceAndChangeArea(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    switch (scene->cuePhase) {
        case 0:
            if (IsCurrentStreamStopped() != 0) {
                QueueDiscFile(0x8e);
                scene->cuePhase++;
                return;
            }
            break;
        case 1:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0 && scene->cueTime > 60) {
                scene->cuePhase++;
                return;
            }
            break;
        case 2:
            PlayVoiceClip(9);
            scene->cuePhase++;
            return;
        case 3:
            if (IsCurrentStreamPlaying() != 0) {
                transition->state = -1;
                transition->placement = 0;
                transition->doorId = 0;
                transition->doorParam = 0;
                transition->stage = 0x18;
                transition->area = 4;
                transition->posX = 0;
                transition->posY = 0;
                transition->posZ = 0;
                transition->angle = 0;
                transition->fadeIn = 0xff;
                transition->fadeOut = 0xff;
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
            }
    }
}
