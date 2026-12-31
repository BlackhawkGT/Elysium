#include "angles.h"
#include "area_transition.h"
#include "camera.h"
#include "controller.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_spawn.h"
#include "entity_stats.h"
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
#include "map_piece.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "nino_zimmerman_scene.h"
#include "player.h"
#include "player_functions.h"
#include "player_struct.h"
#include "player_views.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_event_control.h"
#include "scene_functions.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"

/* 0x800FCB04 */
void NinoEvent3A_ShowPlayerTalkingAndFadeOut(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            if (g_areaTransition.state != 0) {
                break;
            }
            g_player.flags |= ENTITY_VISIBLE;
            g_player.rotation.heading = 3072;
            RequestPlayerAnimation(0x85, 0, PLAYER_ANIMATION_RESTART);
            scene->cuePhase++;
            break;
        case 1:
            RequestPlayerAnimation(0x85, 0, PLAYER_ANIMATION_RESTART);
            if (scene->cueTime >= 15) {
                SetEyeAnimation(&scene->playerFace, 1, 0);
                SetMouthAnimation(&scene->playerFace, 1, 0);
                scene->cuePhase++;
            }
            break;
        case 2:
            if (scene->cueTime != 32) {
                break;
            }
            SetMouthAnimation(&scene->playerFace, 2, 0);
            scene->cuePhase++;
            break;
    }
    if (scene->cueTime == 249) {
        StartScreenFade(FADE_OUT_TO_BLACK, 0);
    }
}

/* 0x800FC0F0 */
void NinoEvent3A_StartAndPlayVoice(EventScene *scene)
{
    Player *player = &g_player;
    uint8_t *track;
    switch (scene->phase) {
        case 0:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            BeginEventSceneTimeline(g_ninoEvent3ACameraScript, g_ninoEvent3ATimeline);
            ResetSceneViewState();
            scene->flags |= EVENT_SKIP_LOCKED;
            PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
            PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
            PLAYER_DATA(player)->scene.eyesHeld = 0;
            PLAYER_DATA(player)->scene.mouthHeld = 0;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = 0x13a0000;
            player->position.components.y.value = 0xffff0000;
            player->position.components.z.value = 0x2680000;
            player->rotation.heading = 512;
            ZeroWordRange(&scene->actorTimeData.actor.actorTime, &scene->actorTimeData.data.words[3]);
            QueueVoiceClipSeek(0xb);
            AdvanceEventSceneTimeline();
            scene->phase++;
        case 1:
            if (TryEnterPlayerEventState() == 0) {
                RequestPlayerAnimation(0x82, 0, PLAYER_ANIMATION_RESTART);
                track = (uint8_t *)&scene->playerFace;
                InitializeDualMotionTrack(track, g_ninoEvent3APlayerEyeAnimations, g_ninoEvent3APlayerMouthAnimations);
                SetEyeAnimation(track, 0, 0);
                SetMouthAnimation(track, 0, 0);
                scene->phase++;
                return;
            }
            break;
        case 2:
            RequestPlayerAnimation(0x82, 0, PLAYER_ANIMATION_RESTART);
            QueueDiscVoiceClip(0xb);
            scene->phase++;
            return;
        case 3:
            RequestPlayerAnimation(0x82, 0, PLAYER_ANIMATION_RESTART);
            if (IsCurrentStreamPlaying() != 0) {
                scene->actorTimeData.data.voiceScene.voiceStarted = 1;
                EVENT_START_STEP(scene, 1);
                scene->flags &= ~EVENT_SKIP_LOCKED;
            }
    }
}

/* 0x800FC348 */
void NinoEvent3A_ChangeAreaAndFinish(EventScene *scene)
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
            scene->phase++;
            return;
        case 2:
            if (g_screenFadeDirection == 0) {
                QueueDiscFile(0x8d);
                scene->phase++;
                return;
            }
            break;
        case 3:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
                transition->state = 2;
                transition->placement = 0;
                transition->doorId = 0;
                transition->doorParam = 0;
                transition->stage = 0x18;
                transition->area = 1;
                transition->posX = 96;
                transition->posY = -3457;
                transition->posZ = 320;
                transition->angle = 3072;
                transition->fadeIn = 0xff;
                transition->fadeOut = 1;
                scene->phase++;
                return;
            }
            break;
        case 4:
            if ((transition->state == 0) && (g_screenFadeDirection == 0)) {
                g_modelBufferIndex ^= 1;
                SelectActorRenderBuffer();
                player->rotation.heading = 3072;
                player->flags |= ENTITY_VISIBLE;
                ReleasePlayerFromEvent();
                RestoreSceneControlLock();
                player->airborne = 0;
                SetPendingVoiceClipSeek(-1);
                FinishEventScene();
            }
    }
}

/* 0x800FC950 */
void NinoEvent3A_FireStreaksAndChangeArea(EventScene *scene)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    short *point;
    SmallEntity *effect;
    int16_t *endpoint;
    AreaTransition *transition = &g_areaTransition;

    switch (scene->cueTime) {
        case 0:
            scene->cuePhase = 0;
            return;
        case 60:
        case 75:
        case 90:
            point = g_ninoEvent3AStreakStarts[scene->cuePhase];
            effect = CreateSmallEntity();
            if (effect != 0) {
                effect->flags = 1;
                effect->type = 0x1C;
                effect->position.x = point[0] + 1024;
                effect->position.y = point[1] - 3840;
                effect->position.z = point[2] + 1024;
                point = g_ninoEvent3AStreakEnds[scene->cuePhase++];
                endpoint = effect->data.halves;
                endpoint[0] = point[0] + 1024;
                endpoint[1] = point[1] - 3840;
                endpoint[2] = point[2] + 1024;
                effect->spawn.values.spawnValue = 8;
                effect->spawn.values.spawnValue2 = -1;
            }
            StartCameraShake(CAMERA_SHAKE_FORCE, 768, 64);
            return;
        case 114:
            transition->state = -1;
            transition->placement = 0;
            transition->doorId = 0;
            transition->doorParam = 0;
            transition->stage = 0x18;
            transition->area = 1;
            transition->posX = 32;
            transition->posY = -3424;
            transition->posZ = 308;
            transition->angle = ANGLE_270;
            transition->fadeIn = 0xFF;
            transition->fadeOut = 0xFF;
            EVENT_RESET_CUE_PHASES(scene);
    }
}

/* 0x800FC8D0 */
void NinoEvent3A_HidePlayerAndChangeArea(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    switch (scene->cueTime) {
        case 0:
            g_player.flags &= ~ENTITY_VISIBLE;
            break;
        case 189:
            transition->state = -1;
            transition->stage = 0x18;
            transition->area = 3;
            transition->placement = 0;
            transition->doorId = 0;
            transition->doorParam = 0;
            transition->posX = 0;
            transition->posY = 0;
            transition->posZ = 0;
            transition->angle = 0;
            transition->fadeIn = 0xff;
            transition->fadeOut = 0xff;
            break;
    }
}

/* 0x800FC4E0 */
void NinoEvent3A_StepForwardAndChangeArea(EventScene *scene)
{
    Player *player = &g_player;
    AreaTransition *transition = &g_areaTransition;
    switch (scene->cuePhase) {
        case 0:
            RequestPlayerAnimation(0x82, 0, PLAYER_ANIMATION_RESTART);
            scene->cuePhase++;
        case 1:
            MovePositionAtHeading(&player->position.coordinates, player->rotation.heading, 0, 0, -72);
            if ((*(signed char *)&player->animationStatus & ANIMATION_FINISHED) != 0) {
                RequestPlayerAnimation(0x83, 0, PLAYER_ANIMATION_RESTART);
                scene->cuePhase++;
            }
            break;
        case 2:
            if (player->animationFrame < 10) {
                MovePositionAtHeading(&player->position.coordinates, player->rotation.heading, 0, 0, -72);
            }
            if ((*(signed char *)&player->animationStatus & ANIMATION_FINISHED) != 0) {
                scene->cuePhase++;
            }
            break;
        case 3:
            if (scene->cueTime == 295) {
                RequestPlayerAnimation(0x84, 0, PLAYER_ANIMATION_RESTART);
            }
    }
    if (scene->cueTime == 443) {
        transition->state = -1;
        transition->placement = 0;
        transition->doorId = 0;
        transition->doorParam = 0;
        transition->stage = 0x18;
        transition->area = 1;
        transition->posX = 96;
        transition->posY = -2816;
        transition->posZ = 192;
        transition->angle = 3072;
        transition->fadeIn = 0xff;
        transition->fadeOut = 0xff;
        EVENT_RESET_CUE_PHASES(scene);
    }
}

/* 0x800FC694 */
void NinoEvent3A_RaisePlayerAndChangeArea(EventScene *scene)
{
    Player *player = &g_player;
    AreaTransition *transition = &g_areaTransition;
    if ((scene->cuePhase == 0) && (transition->state == 0)) {
        SetMapPieceState(g_mapCells[g_mapCellCountX * (64 - g_mapCellMinZ) + (64 - g_mapCellMinX)].attribute, 1);
        SetMapPieceState(g_mapCells[g_mapCellCountX * (64 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute, 1);
        SetMapPieceState(g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (64 - g_mapCellMinX)].attribute, 1);
        SetMapPieceState(g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute, 1);
        scene->cuePhase = 1;
    }
    switch (scene->cueTime) {
        case 199:
            transition->state = -1;
            transition->placement = 0;
            transition->doorId = 0;
            transition->doorParam = 0;
            transition->stage = 0x18;
            transition->area = 5;
            transition->posX = 32;
            transition->posY = -3424;
            transition->posZ = 308;
            transition->angle = 3072;
            transition->fadeIn = 0xff;
            transition->fadeOut = 0xff;
            break;
    }
    player->position.components.y.value -= WORLD_UNITS(4);
    if (player->position.components.y.value < WORLD_UNITS(-3424)) {
        player->position.components.y.value = WORLD_UNITS(-3424);
    }
    RequestPlayerAnimation(0x85, 0, PLAYER_ANIMATION_RESTART);
}
