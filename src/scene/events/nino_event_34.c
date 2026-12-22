#include "area_transition.h"
#include "entity.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "flag_names.h"
#include "game_bin_functions.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_player_animation.h"
#include "game_player_status.h"
#include "main_disc.h"
#include "main_resource_bits.h"
#include "main_state_words.h"
#include "main_video_task.h"
#include "map_piece.h"
#include "nino_defense_events.h"
#include "player.h"
#include "player_struct.h"
#include "player_views.h"
#include "scene_data.h"

/* 0x800FBE40 */
void NinoEvent34_SpawnRemainingDefenseGuns(EventScene *scene)
{
    if (scene->cuePhase == 0) {
        if (IsStageFlagSet(STAGE_FLAG_DEFENSE_PLATFORM_B_GUN_1_DESTROYED) == 0) {
            SpawnStageEntity(g_ninoDefenseGun1);
        }
        if (IsStageFlagSet(STAGE_FLAG_DEFENSE_PLATFORM_B_GUN_2_DESTROYED) == 0) {
            SpawnStageEntity(g_ninoDefenseGun2);
        }
        scene->cuePhase++;
    }
    RequestPlayerAnimation(0x83, 0, PLAYER_ANIMATION_RESTART);
}

/* 0x800FBEFC */
void NinoEvent34_SpawnTurretSmokeAndFadeOut(EventScene *scene)
{
    SmallEntity *effect;
    ShortVector *end;
    switch (scene->cueTime) {
        case 6:
            effect = CreateSmallEntity();
            if (effect != 0) {
                effect->flags = 1;
                effect->type = 0x1c;
                effect->position.x = -824;
                effect->position.y = -2201;
                effect->position.z = 456;
                end = (ShortVector *)effect->data.halves;
                end->x = -1680;
                end->y = -3328;
                end->z = -1433;
                effect->spawn.values.spawnValue = 0xc;
                effect->spawn.values.spawnValue2 = 0x690;
            }
            break;
        case 50:
            SetMouthAnimation(&scene->playerFace, 1, 0);
            break;
        case 100:
            SetMouthAnimation(&scene->playerFace, 0, 0);
            break;
        case 120:
            SetEyeAnimation(&scene->playerFace, 2, 0);
            SetMouthAnimation(&scene->playerFace, 2, 0);
            break;
        case 210:
            SetEyeAnimation(&scene->playerFace, 4, 0);
            break;
        case 310:
            SetEyeAnimation(&scene->playerFace, 3, 0);
            SetMouthAnimation(&scene->playerFace, 3, 0);
            break;
        case 338:
            SetMouthAnimation(&scene->playerFace, 2, 0);
            break;
        case 359:
            StartScreenFade(FADE_OUT_TO_BLACK, 0);
            break;
    }
    if (scene->cueTime < 120) {
        RequestPlayerAnimation(0x83, 0, PLAYER_ANIMATION_RESTART);
    }
}

/* 0x800FBCE0 */
void NinoEvent34_ChangeStageAndFinish(EventScene *scene)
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
            transition->posX = -1664;
            transition->posY = -2048;
            transition->posZ = -1408;
            transition->angle = 3072;
            if (scene->flags & EVENT_SKIPPED) {
                transition->fadeIn = 0xff;
                transition->fadeOut = 2;
            } else {
                transition->fadeIn = 0x12;
                transition->fadeOut = 2;
            }
            scene->phase++;
            return;
        case 3:
            if ((transition->state == 0) && (g_screenFadeDirection == 0)) {
                ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
                ReleasePlayerFromEvent();
                RestoreSceneControlLock();
                g_player.airborne = 0;
                FinishEventScene();
            }
    }
}

/* 0x800FBA58 */
void NinoEvent34_StartAndPlayVoice(EventScene *scene)
{
    Player *player = &g_player;
    uint8_t *track;
    uint32_t piece;
    switch (scene->phase) {
        case 0:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            ResetMessageBox(4, 1);
            BeginEventSceneTimeline(g_ninoEvent34CameraScript, g_ninoEvent34Timeline);
            ResetSceneViewState();
            scene->flags |= EVENT_SKIP_LOCKED;
            player->eyeFrame = 0;
            player->mouthFrame = 0;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = 0x4800000;
            player->position.components.y.value = 0xf7ff0000;
            player->position.components.z.value = 0xff400000;
            player->rotation.heading = 3840;
            piece = g_mapCells[g_mapCellCountX * (64 - g_mapCellMinZ) + (67 - g_mapCellMinX)].attribute;
            PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
            PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
            SetMapPieceFlagBit(piece, 1);
            AdvanceEventSceneTimeline();
            scene->phase++;
        case 1:
            if (TryEnterPlayerEventState() == 0) {
                RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
                track = (uint8_t *)&scene->playerFace;
                InitializeDualMotionTrack(track, g_ninoEvent34PlayerEyeAnimations, g_ninoEvent34PlayerMouthAnimations);
                SetEyeAnimation(track, 0, 0);
                SetMouthAnimation(track, 0, 0);
                scene->phase++;
                return;
            }
            break;
        case 2:
            PlayVoiceClip(0);
            scene->phase++;
            return;
        case 3:
            if (IsCurrentStreamPlaying() != 0) {
                EVENT_START_STEP(scene, 1);
                scene->flags &= ~EVENT_SKIP_LOCKED;
            }
    }
}

/* 0x800FBEC0 */
void NinoEvent34_HoldPlayerPose(void)
{
    PlayerValues *player = PLAYER_DATA(&g_player);
    RequestPlayerAnimation(0x83, 0, PLAYER_ANIMATION_RESTART);
    player->scene.eyesHeld = 0x14;
}

/* 0x80106304 */
EventStep g_ninoEvent34Timeline[4] = {
    EVENT_STEP(0, 0, 240, NinoEvent34_SpawnRemainingDefenseGuns),
    EVENT_STEP(0, 1, 210, NinoEvent34_HoldPlayerPose),
    EVENT_STEP(0, 2, 360, NinoEvent34_SpawnTurretSmokeAndFadeOut),
    EVENT_END,
};
