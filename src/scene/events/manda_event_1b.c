#include "angles.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "camera.h"
#include "controller.h"
#include "dialogue_event.h"
#include "effect_sprite.h"
#include "effects_small.h"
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
#include "gameplay_state.h"
#include "item_ids.h"
#include "items.h"
#include "main_disc.h"
#include "main_functions.h"
#include "main_state_words.h"
#include "main_video_task.h"
#include "map_piece.h"
#include "menu_data.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "minimap_runtime_state.h"
#include "model_animation.h"
#include "player.h"
#include "player_functions.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "townsperson.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"

/* 0x800F62C4 */
void MandaEvent1B_RunTimelineAndAnimatePlayerFace(EventScene *scene)
{
    void (*playCue)(void *scene);
    scene->actorTimeData.actor.actorPart = scene->part;
    scene->actorTimeData.actor.actorCue = scene->cue;
    scene->actorTimeData.actor.actorTime = scene->cueTime;
    if (scene->timeline->part != 0xff) {
        playCue = scene->timeline->run;
        if (playCue != 0) {
            (*playCue)(scene);
        }
        if (TrySkipEventScene() != 0 && g_drawBufferIndex != 0) {
            StartScreenFade(FADE_DIM_TO_BLACK, 0);
            EVENT_START_STEP(scene, 2);
        }
    } else {
        EVENT_START_STEP(scene, 2);
    }
    AdvanceEventSceneTimeline();
    AdvanceMotionTrack(&scene->playerFace);
}

/* 0x800F732C */
void MandaEvent1B_HidePlayerAndDim(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->cueTime) {
        case 0:
            player->flags &= ~ENTITY_VISIBLE;
            break;
        case 90:
            StartScreenFade(FADE_DIM_TO_BLACK, 0);
            AdvanceEventSceneCue(1);
            return;
    }
}

/* 0x800F7054 */
void MandaEvent1B_ListenThenPlayerSpeaks(EventScene *scene)
{
    switch (scene->cueTime) {
        case 5:
        case 75:
            scene->actorTimeData.actor.speaker = 2;
            break;
        case 246:
            RequestPlayerAnimation(0x87, 0, PLAYER_ANIMATION_RESTART);
            scene->actorTimeData.actor.speaker = 4;
            break;
        case 65:
        case 236:
        case 281:
            scene->actorTimeData.actor.speaker = 0;
            break;
    }
}

/* 0x800F6134 */
void MandaEvent1B_StartAndPlayVoice(EventScene *scene)
{
    Player *player = &g_player;
    FaceMotion *track;
    uint8_t flags;
    int result;
    switch (scene->phase) {
        case 0:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            BeginEventSceneTimeline(g_mandaEvent1BCameraScript, g_mandaEvent1BTimeline);
            ResetSceneViewState();
            PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
            PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
            PLAYER_DATA(player)->scene.eyesHeld = 0;
            PLAYER_DATA(player)->scene.mouthHeld = 0;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = WORLD_UNITS(-256);
            player->position.components.y.value = WORLD_UNITS(-256);
            player->position.components.z.value = WORLD_UNITS(-4608);
            player->rotation.heading = 2048;
            RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
            track = &scene->playerFace;
            InitializeDualMotionTrack(track, g_mandaEvent1BPlayerEyeAnimations, g_mandaEvent1BPlayerMouthAnimations);
            HoldPlayerEyes(track, 20);
            HoldPlayerMouth(track, 20);
            player->flags &= ~ENTITY_VISIBLE;
            scene->actorTimeData.actor.speaker = 0;
            scene->flags |= EVENT_SKIP_LOCKED;
            AdvanceEventSceneTimeline();
            scene->phase++;
        case 1:
            result = TryEnterPlayerEventState();
            if (result == 0) {
                PlayVoiceClip(6);
                scene->phase++;
            }
            break;
        case 2:
            result = IsCurrentStreamPlaying();
            if (result == 0) {
                return;
            }
            flags = scene->flags;
            EVENT_START_STEP(scene, 1);
            scene->flags = flags & ~EVENT_SKIP_LOCKED;
            return;
    }
}

/* 0x800F6F48 */
void MandaEvent1B_ShowJagdKrabbeAndPlayerReplies(EventScene *scene)
{
    Player *player = &g_player;
    int overlapping;
    switch (scene->cueTime) {
        case 0:
            player->flags |= ENTITY_VISIBLE;
            RequestPlayerAnimation(0x85, 19, PLAYER_ANIMATION_RESTART);
            overlapping = TestEntityMapCollision(player);
            if (overlapping != 0) {
                MoveEntityWithMapCollision((EntityBody *)player);
            }
            player->position.components.y.parts.units = GetEntityFloorHeight(player);
            return;
        default:
            return;
        case 10:
            scene->actorTimeData.actor.speaker = 2;
            return;
        case 110:
            break;
        case 120:
            RequestPlayerAnimation(0x86, 0, PLAYER_ANIMATION_RESTART);
            HoldPlayerEyes(&scene->playerFace, 0x1c);
            SetMouthAnimation(&scene->playerFace, 0, 0);
            scene->actorTimeData.actor.speaker = 4;
            return;
        case 156:
            HoldPlayerMouth(&scene->playerFace, 0x14);
    }
    scene->actorTimeData.actor.speaker = 0;
}

/* 0x800F6C8C */
void MandaEvent1B_PlayerAndTronTalk(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    switch (scene->cueTime) {
        case 0:
            HoldPlayerMouth(&scene->playerFace, 0x14);
            return;
        case 10:
            RequestPlayerAnimation(0x84, 0, PLAYER_ANIMATION_RESTART);
            SetEyeAnimation(&scene->playerFace, 2, 0);
            SetMouthAnimation(&scene->playerFace, 2, 0);
            scene->actorTimeData.actor.speaker = 4;
            return;
        case 16:
            HoldPlayerMouth(&scene->playerFace, 0x1a);
            return;
        case 25:
            SetMouthAnimation(&scene->playerFace, 0, 0);
            return;
        case 49:
            HoldPlayerMouth(&scene->playerFace, 0x14);
            scene->actorTimeData.actor.speaker = 0;
            return;
        case 69:
        case 291:
            scene->actorTimeData.actor.speaker = 5;
            return;
        case 504:
            RequestPlayerAnimation(0x85, 0, PLAYER_ANIMATION_RESTART);
            SetEyeAnimation(&scene->playerFace, 3, 0);
            SetMouthAnimation(&scene->playerFace, 1, 0);
            scene->actorTimeData.actor.speaker = 4;
            return;
        case 567:
            HoldPlayerMouth(&scene->playerFace, 0x17);
        case 272:
        case 494:
            scene->actorTimeData.actor.speaker = 0;
            return;
        case 569:
            g_areaTransition.state = -1;
            transition->placement = 0;
            transition->doorId = 0;
            transition->doorParam = 0;
            transition->stage = 0x25;
            transition->area = 5;
            transition->posX = -32;
            transition->posY = -224;
            transition->posZ = -993;
            transition->angle = 2048;
            transition->fadeIn = 0xff;
            transition->fadeOut = 0xff;
            AdvanceEventSceneCue(1);
            return;
    }
}

/* 0x800F65A0 */
void MandaEvent1B_OpenOnTronAndSwitchArea(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    switch (scene->cueTime) {
        case 0:
            break;
        case 867:
            g_areaTransition.state = -1;
            transition->stage = 0x25;
            transition->area = 6;
            transition->posX = -256;
            transition->posY = -256;
            transition->posZ = -4608;
            transition->angle = 2048;
            transition->placement = 0;
            transition->doorId = 0;
            transition->doorParam = 0;
            transition->fadeIn = 0xff;
            transition->fadeOut = 0xff;
            AdvanceEventSceneCue(1);
            break;
    }
}

/* 0x800F67D0 */
void MandaEvent1B_PlacePlayerAndSwitchArea(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    Player *player = &g_player;
    switch (scene->cueTime) {
        case 0:
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = WORLD_UNITS(-32);
            player->position.components.y.value = WORLD_UNITS(-224);
            player->position.components.z.value = WORLD_UNITS(-993);
            player->rotation.heading = 2048;
            break;
        case 120:
            g_areaTransition.state = -1;
            transition->placement = 0;
            transition->doorId = 0;
            transition->doorParam = 0;
            transition->stage = 0x25;
            transition->area = 5;
            transition->posX = -32;
            transition->posY = -224;
            transition->posZ = -993;
            transition->angle = 2048;
            transition->fadeIn = 0xff;
            transition->fadeOut = 0xff;
            AdvanceEventSceneCue(1);
            break;
    }
}

/* 0x800F6890 */
void MandaEvent1B_HidePlayerForTronShot(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    Player *player = &g_player;
    switch (scene->cueTime) {
        case 0:
            player->flags &= ~ENTITY_VISIBLE;
            break;
        case 200:
            g_areaTransition.state = -1;
            transition->placement = 0;
            transition->doorId = 0;
            transition->doorParam = 0;
            transition->stage = 0x25;
            transition->area = 6;
            transition->posX = -32;
            transition->posY = -224;
            transition->posZ = -993;
            transition->angle = 2048;
            transition->fadeIn = 0xff;
            transition->fadeOut = 0xff;
            AdvanceEventSceneCue(1);
            break;
    }
}

/* 0x800F693C */
void MandaEvent1B_TronThenPlayerSpeak(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    Player *player = &g_player;
    int overlapping;
    switch (scene->cueTime) {
        case 0:
            player->flags |= ENTITY_VISIBLE;
            overlapping = TestEntityMapCollision(player);
            if (overlapping != 0) {
                MoveEntityWithMapCollision((EntityBody *)player);
            }
            player->position.components.y.parts.units = GetEntityFloorHeight(player);
            RequestPlayerAnimation(0x82, 0, PLAYER_ANIMATION_RESTART);
            player->holdAnimation = 1;
            break;
        case 5:
            player->holdAnimation = 0;
            SetEyeAnimation(&scene->playerFace, 0, 0);
            break;
        case 29:
            scene->actorTimeData.actor.speaker = 5;
            break;
        case 245:
            scene->actorTimeData.actor.speaker = 0;
            break;
        case 259:
            SetEyeAnimation(&scene->playerFace, 1, 0);
            SetMouthAnimation(&scene->playerFace, 0, 0);
            scene->actorTimeData.actor.speaker = 4;
            break;
        case 276:
            HoldPlayerMouth(&scene->playerFace, 0x14);
            scene->actorTimeData.actor.speaker = 0;
            break;
        case 288:
            g_areaTransition.state = -1;
            transition->placement = 0;
            transition->doorId = 0;
            transition->doorParam = 0;
            transition->stage = 0x25;
            transition->area = 5;
            transition->posX = -32;
            transition->posY = -224;
            transition->posZ = -993;
            transition->angle = 2048;
            transition->fadeIn = 0xff;
            transition->fadeOut = 0xff;
            AdvanceEventSceneCue(1);
            break;
    }
}

/* 0x800F6AFC */
void MandaEvent1B_HidePlayerForSecondTronShot(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    Player *player = &g_player;
    switch (scene->cueTime) {
        case 0:
            player->flags &= ~ENTITY_VISIBLE;
            break;
        case 460:
            g_areaTransition.state = -1;
            transition->placement = 0;
            transition->doorId = 0;
            transition->doorParam = 0;
            transition->stage = 0x25;
            transition->area = 6;
            transition->posX = -32;
            transition->posY = -224;
            transition->posZ = -993;
            transition->angle = 2048;
            transition->fadeIn = 0xff;
            transition->fadeOut = 0xff;
            AdvanceEventSceneCue(1);
            break;
    }
}

/* 0x800F6EA0 */
void MandaEvent1B_HidePlayerForThirdTronShot(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    Player *player = &g_player;
    switch (scene->cueTime) {
        case 0:
            player->flags &= ~ENTITY_VISIBLE;
            break;
        case 405:
            g_areaTransition.state = -1;
            transition->placement = 0;
            transition->doorId = 0;
            transition->doorParam = 0;
            transition->stage = 0x25;
            transition->area = 6;
            transition->posX = 0;
            transition->posY = -224;
            transition->posZ = -993;
            transition->angle = 2048;
            transition->fadeIn = 0xff;
            transition->fadeOut = 0xff;
            AdvanceEventSceneCue(1);
            break;
    }
}

/* 0x800F7108 */
void MandaEvent1B_HidePlayerWhileTronSpeaks(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->cueTime) {
        case 0:
            player->flags &= ~ENTITY_VISIBLE;
            return;
        case 5:
            scene->actorTimeData.actor.speaker = 5;
            return;
        case 125:
            scene->actorTimeData.actor.speaker = 5;
            return;
        case 115:
        case 341:
            scene->actorTimeData.actor.speaker = 0;
            return;
    }
}

/* 0x800F7184 */
void MandaEvent1B_PlayerAnswersAndSwitchArea(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    Player *player = &g_player;
    switch (scene->cueTime) {
        case 0:
            player->flags |= ENTITY_VISIBLE;
            RequestPlayerAnimation(0x88, 0, PLAYER_ANIMATION_RESTART);
            HoldPlayerMouth(&scene->playerFace, 0x1d);
            player->holdAnimation = 1;
            return;
        default:
            return;
        case 5:
            scene->actorTimeData.actor.speaker = 2;
            return;
        case 125:
            player->holdAnimation = 0;
            HoldPlayerEyes(&scene->playerFace, 0x1c);
            SetMouthAnimation(&scene->playerFace, 3, 0);
            scene->actorTimeData.actor.speaker = 4;
            return;
        case 145:
            HoldPlayerMouth(&scene->playerFace, 0x1f);
            return;
        case 158:
            HoldPlayerMouth(&scene->playerFace, 0x1d);
        case 115:
            scene->actorTimeData.actor.speaker = 0;
            return;
        case 170:
            g_areaTransition.state = -1;
            transition->placement = 0;
            transition->doorId = 0;
            transition->doorParam = 0;
            transition->stage = 0x25;
            transition->area = 5;
            transition->posX = -32;
            transition->posY = -224;
            transition->posZ = -993;
            transition->angle = 2048;
            transition->fadeIn = 0xff;
            transition->fadeOut = 0xff;
            AdvanceEventSceneCue(1);
            return;
    }
}

/* 0x800F6BA8 */
void MandaEvent1B_PlayerThenTronSpeak(EventScene *scene)
{
    Player *player = &g_player;
    int overlapping;
    switch (scene->cueTime) {
        case 0:
            player->flags |= ENTITY_VISIBLE;
            RequestPlayerAnimation(0x82, 10, PLAYER_ANIMATION_RESTART);
            overlapping = TestEntityMapCollision((EntityBody *)player);
            if (overlapping != 0) {
                MoveEntityWithMapCollision((EntityBody *)player);
            }
            player->position.components.y.parts.units = GetEntityFloorHeight((EntityBody *)player);
            break;
        case 10:
            RequestPlayerAnimation(0x83, 0, PLAYER_ANIMATION_RESTART);
            scene->actorTimeData.actor.speaker = 4;
            break;
        case 47:
            scene->actorTimeData.actor.speaker = 0;
            break;
        case 62:
            scene->actorTimeData.actor.speaker = 5;
            break;
        case 367:
            scene->actorTimeData.actor.speaker = 0;
            break;
    }
}

/* 0x800F636C */
void MandaEvent1B_ChangeAreaAndSetMapPieces(EventScene *scene)
{
    int streamState;
    AreaTransition *transition = &g_areaTransition;
    switch (scene->phase) {
        case 0:
            streamState = IsCurrentStreamPlaying();
            if (streamState != 0) {
                BeginCurrentStreamFade(8);
            }
            scene->phase++;
        case 1:
            streamState = IsCurrentStreamStopped();
            if ((streamState != 0) && (g_screenFadeDirection == 0)) {
                PlaySoundAlways(MUSIC_POKTE_VILLAGE_BOSS);
                StartVibration(0, VIBRATION_STOP);
                ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
                transition->state = -1;
                transition->placement = 0;
                transition->doorId = 0;
                transition->doorParam = 0;
                transition->stage = 0x25;
                transition->area = 6;
                transition->posX = 0;
                transition->posY = -224;
                transition->posZ = -993;
                transition->angle = 2048;
                transition->fadeIn = 0xff;
                transition->fadeOut = 0xff;
                StartScreenFade(FADE_IN_FROM_BLACK, 0);
                scene->phase++;
            }
            break;
        case 2:
            if (transition->state != 0) {
                return;
            }
            ReleasePlayerFromEvent();
            RestoreSceneControlLock();
            g_player.airborne = 0;
            g_player.holdAnimation = 0;
            g_player.flags |= ENTITY_VISIBLE;
            SetMapPieceState(g_mapCells[g_mapCellCountX * (55 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute, 1);
            SetMapPieceState(g_mapCells[g_mapCellCountX * (73 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute, 1);
            FinishEventScene();
            break;
    }
}

/* 0x800F66C4 */
void MandaEvent1B_PlacePlayerAndWalkIn(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->cueTime) {
        case 0:
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = WORLD_UNITS(-64);
            player->position.components.y.value = WORLD_UNITS(-224);
            player->position.components.z.value = WORLD_UNITS(-1428);
            player->rotation.heading = 2048;
            RequestPlayerAnimation(1, 0, PLAYER_ANIMATION_RESTART);
            scene->actorTimeData.data.manda1B.playerForwardSpeed = 320;
            break;
        case 16:
            RequestPlayerAnimation(0x81, 0, PLAYER_ANIMATION_RESTART);
            break;
        case 20:
            scene->actorTimeData.data.manda1B.playerForwardSpeed = 80;
            break;
        case 27:
            scene->actorTimeData.data.manda1B.playerForwardSpeed = 0;
            break;
    }
    MoveEntityLocalWithoutExtraTurn(player, 0, 0, -scene->actorTimeData.data.manda1B.playerForwardSpeed);
    if (TestEntityMapCollision((EntityBody *)player) != 0) {
        MoveEntityWithMapCollision((EntityBody *)player);
    }
    player->position.components.y.parts.units = GetEntityFloorHeight((EntityBody *)player);
}

/* 0x800F6628 */
void MandaEvent1B_PlayerRunsIn(EventScene *scene)
{
    Player *player = &g_player;
    int hitWall;
    if (scene->cueTime == 0) {
        player->flags |= ENTITY_VISIBLE;
        RequestPlayerAnimation(1, 0, PLAYER_ANIMATION_RESTART);
        scene->actorTimeData.data.manda1B.playerForwardSpeed = 320;
    }
    MoveEntityLocalWithoutExtraTurn(player, 0, 0, -scene->actorTimeData.data.manda1B.playerForwardSpeed);
    hitWall = TestEntityMapCollision((EntityBody *)player);
    if (hitWall != 0) {
        MoveEntityWithMapCollision((EntityBody *)player);
    }
    player->position.components.y.parts.units = GetEntityFloorHeight((EntityBody *)player);
}
