#include "angles.h"
#include "area_transition.h"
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
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "game_player_animation.h"
#include "game_player_status.h"
#include "item_ids.h"
#include "items.h"
#include "long_vector_views.h"
#include "main_disc.h"
#include "main_state_words.h"
#include "main_video_task.h"
#include "map_piece.h"
#include "menu_data.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "minimap_runtime_state.h"
#include "nino_defense_events.h"
#include "player.h"
#include "player_functions.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "shop_menu.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "townsperson.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"

/* 0x800FAF38 */
void NinoEvent35_ChangeAreaAndFinish(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    switch (scene->phase) {
        case 0:
            if (IsCurrentStreamPlaying() != 0) {
                BeginCurrentStreamFade(8);
            }
            scene->phase++;
        case 1:
            if (IsCurrentStreamStopped() != 0) {
                scene->phase++;
                return;
            }
            break;
        case 2:
            transition->state = 2;
            transition->placement = 0;
            transition->doorId = 0;
            transition->doorParam = 0;
            transition->stage = 0x19;
            transition->area = 0;
            transition->posX = 1664;
            transition->posY = -2048;
            transition->posZ = 384;
            transition->angle = 1024;
            if ((scene->flags & EVENT_SKIPPED) == 0) {
                RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
                transition->fadeIn = 0x12;
                transition->fadeOut = 2;
                scene->phase++;
                return;
            }
            transition->fadeIn = 0xff;
            transition->fadeOut = 2;
            scene->phase++;
            return;
        case 3:
            if ((transition->state == 0) && (g_screenFadeDirection == 0)) {
                ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
                ReleasePlayerFromEvent();
                RestoreSceneControlLock();
                g_playerAirborne = 0;
                SetPendingVoiceClipSeek(-1);
                FinishEventScene();
            }
    }
}

/* 0x800FB2D8 */
void NinoEvent35_SpawnTrailAndWalkOff(EventScene *scene)
{
    SmallEntity *effect;
    ShortVector *end;
    Player *player = &g_player;
    switch (scene->cuePhase) {
        case 0:
            if (scene->cueTime == 17 && (effect = CreateSmallEntity()) != 0) {
                effect->flags = ENTITY_ACTIVE;
                effect->type = 0x1c;
                effect->position.x = -1024;
                effect->position.y = -2329;
                effect->position.z = -2481;
                end = (ShortVector *)effect->data.halves;
                end->x = -1246;
                end->y = -3456;
                end->z = -1409;
                effect->spawn.values.spawnValue = 0x11;
                effect->spawn.values.spawnValue2 = 0x690;
                EVENT_START_CUE_PHASE(scene, 1);
            }
            RequestPlayerAnimation(0x82, 0, PLAYER_ANIMATION_RESTART);
            break;
        case 1:
            switch (scene->cueSubPhase) {
                case 0:
                    RequestPlayerAnimation(0x82, 0, PLAYER_ANIMATION_RESTART);
                    if (scene->cueTime == 230) {
                        RequestPlayerAnimation(0x82, 0, PLAYER_ANIMATION_RESTART);
                        SetMouthAnimation(&scene->playerFace, 1, 0);
                        scene->cueSubPhase = 1;
                    }
                    break;
                case 1:
                    if (player->animationFrame == 8) {
                        scene->cueSubPhase = 2;
                    }
                    break;
                case 2:
                    if ((*(signed char *)&player->animationStatus & ANIMATION_FINISHED) != 0) {
                        RequestPlayerAnimation(1, 0, PLAYER_ANIMATION_RESTART);
                        scene->cueSubPhase = 3;
                    }
                case 3:
                    MovePositionAtHeading(&player->position.coordinates, player->rotation.heading, 0, 0, -320);
            }
            break;
    }
    if (scene->cueTime == 269) {
        scene->flags |= EVENT_SKIP_LOCKED;
        StartScreenFade(FADE_OUT_TO_BLACK, 0);
    }
}

/* 0x800FAD20 */
void NinoEvent35_StartAndPlayVoice(EventScene *scene)
{
    Player *player = &g_player;
    uint8_t *track;
    switch (scene->phase) {
        case 0:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            ResetMessageBox(4, 1);
            BeginEventSceneTimeline(g_ninoEvent35CameraScript, g_ninoEvent35Timeline);
            ResetSceneViewState();
            scene->flags |= EVENT_SKIP_LOCKED;
            PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
            PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
            player->eyeFrame = 0;
            player->mouthFrame = 0;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = 0xfcd00000;
            player->position.components.y.value = 0xf7ff0000;
            player->position.components.z.value = 0xd00000;
            player->rotation.heading = 0;
            scene->phase = 1;
        case 1:
            if (TryEnterPlayerEventState() == 0) {
                RequestPlayerAnimation(0x80, 0, PLAYER_ANIMATION_RESTART);
                track = (uint8_t *)&scene->playerFace;
                InitializeDualMotionTrack(track, g_ninoEvent35PlayerEyeAnimations, g_ninoEvent35PlayerMouthAnimations);
                SetEyeAnimation(track, 0, 0);
                SetMouthAnimation(track, 0, 0);
                AdvanceEventSceneTimeline();
                scene->phase++;
                return;
            }
            break;
        case 2:
            PlayVoiceClip(3);
            scene->phase++;
            return;
        case 3:
            if (IsCurrentStreamPlaying() != 0) {
                EVENT_START_STEP(scene, 1);
            }
    }
}

/* 0x800FB0C4 */
void NinoEvent35_PlayerTalks(EventScene *scene)
{
    switch (scene->cueTime) {
        case 0:
        case 1:
            scene->flags &= ~EVENT_SKIP_LOCKED;
            RequestPlayerAnimation(0x80, 0, PLAYER_ANIMATION_RESTART);
            return;
        case 110:
            SetEyeAnimation(&scene->playerFace, 2, 0);
            SetMouthAnimation(&scene->playerFace, 2, 0);
            return;
        case 240:
            SetEyeAnimation(&scene->playerFace, 3, 0);
            SetMouthAnimation(&scene->playerFace, 1, 0);
            return;
        case 260:
            SetMouthAnimation(&scene->playerFace, 1, 0);
            break;
        case 145:
        case 252:
        case 310:
            SetMouthAnimation(&scene->playerFace, 3, 0);
            return;
        case 330:
            RequestPlayerAnimation(0x81, 0, PLAYER_ANIMATION_RESTART);
            SetEyeAnimation(&scene->playerFace, 1, 0);
            return;
    }
}

/* 0x801055E0 */
EventStep g_ninoEvent35Timeline[4] = {
    EVENT_STEP(0, 0, 385, NinoEvent35_PlayerTalks),
    EVENT_STEP(0, 1, 160, NinoEvent35_SetMapPieceAndTurnPlayer),
    EVENT_STEP(0, 2, 270, NinoEvent35_SpawnTrailAndWalkOff),
    EVENT_END,
};

/* 0x800FB214 */
void NinoEvent35_SetMapPieceAndTurnPlayer(EventScene *scene)
{
    if (scene->cueTime == 0) {
        Player *player;
        int index = g_mapCellCountX * (58 - g_mapCellMinZ) + (61 - g_mapCellMinX);
        SetMapPieceState(g_mapCells[index].attribute, 1);
        player = &g_player;
        EVENT_RESET_CUE_PHASES(scene);
        player->rotation.heading += 2048;
        SetEyeAnimation(&scene->playerFace, 0, 0);
        SetMouthAnimation(&scene->playerFace, 0, 0);
    }
}
