#include "angles.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "controller.h"
#include "dialogue_event.h"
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
#include "gameplay_state.h"
#include "item_ids.h"
#include "items.h"
#include "map_piece.h"
#include "menu_functions.h"
#include "player.h"
#include "player_functions.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "title_screen.h"
#include "units.h"
#include "world_functions.h"
#include "world_units.h"
#include "main_disc.h"
#include "nino_event_3e_steps.h"
#include "screen_fade_state.h"
#include "game_bin_functions.h"
#include "game_player_animation.h"
#include "game_player_status.h"
#include "main_state_words.h"

/* 0x800FCF18 */
void NinoEvent3E_HidePlayerAndFadeOut(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->cueTime) {
        case 0:
            player->flags &= ~ENTITY_VISIBLE;
            break;
        case 399:
            scene->flags |= EVENT_SKIP_LOCKED;
            StartScreenFade(FADE_OUT_TO_BLACK, 0);
            break;
    }
}

/* 0x800FCE20 */
void NinoEvent3E_PlayerStepsForwardAndPoses(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->cuePhase) {
        case 0:
            RequestPlayerAnimation(0x81, 0, PLAYER_ANIMATION_RESTART);
            scene->cuePhase++;
        case 1:
            if (player->animationFrame < 25) {
                MovePositionAtHeading(&player->position.coordinates, player->rotation.heading, -14, 0, -34);
            }
            if (scene->cueTime == 440) {
                RequestPlayerAnimation(0x82, 0, PLAYER_ANIMATION_RESTART);
                scene->cuePhase++;
            }
            break;
        case 2:
            if (scene->cueTime != 678) {
                return;
            }
            RequestPlayerAnimation(0x83, 0, PLAYER_ANIMATION_RESTART);
            scene->cuePhase++;
            return;
    }
}

/* 0x800FCDEC */
void NinoEvent3E_KeepPlayerAnimation81(EventScene *scene)
{
    RequestPlayerAnimation(0x81, 0, PLAYER_ANIMATION_RESTART);
    EVENT_RESET_CUE_PHASES(scene);
}

/* 0x800FCC94 */
void NinoEvent3E_ChangeStageAndFinish(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    int musicState;
    switch (scene->phase) {
        case 0:
            musicState = IsCurrentStreamPlaying();
            if (musicState != 0) {
                BeginCurrentStreamFade(8);
            }
            scene->phase++;
        case 1:
            musicState = IsCurrentStreamStopped();
            if (musicState != 0) {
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
            transition->posX = -640;
            transition->posY = -2049;
            transition->posZ = -1664;
            transition->angle = 2048;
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
            if (transition->state == 0) {
                ReleasePlayerFromEvent();
                RestoreSceneControlLock();
                {
                    Player *player = &g_player;
                    player->airborne = 0;
                    player->flags |= ENTITY_VISIBLE;
                    FinishEventScene();
                }
            }
    }
}

/* 0x800FCAA0 */
void NinoEvent3E_StartAndPlayVoice(EventScene *scene)
{
    PlayerValues *player = PLAYER_DATA(&g_player);
    int result;
    switch (scene->phase) {
        case 0:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            BeginEventSceneTimeline(g_ninoEvent3ECameraScript, g_ninoEvent3ETimeline);
            ResetSceneViewState();
            scene->flags |= EVENT_SKIP_LOCKED;
            player->scene.rotationOffset[0] = 0;
            player->scene.rotationOffset[1] = 0;
            player->scene.eyesHeld = 0;
            player->scene.mouthHeld = 0;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->player.position.components.x.value = 0xf5360000;
            player->player.position.components.y.value = 0xf7ff0000;
            player->player.position.components.z.value = 0xf8100000;
            player->player.rotation.heading = 2048;
            ZeroWordRange(&scene->actorTimeData.actor.actorTime, &scene->actorTimeData.data.words[3]);
            QueueVoiceClipSeek(0x0d);
            AdvanceEventSceneTimeline();
            scene->phase = 1;
        case 1:
            result = TryEnterPlayerEventState();
            if (result == 0) {
                RequestPlayerAnimation(0x80, 0, PLAYER_ANIMATION_RESTART);
                scene->phase++;
                return;
            }
            break;
        case 2:
            QueueDiscVoiceClip(0xf);
            scene->phase++;
            return;
        case 3:
            result = IsCurrentStreamPlaying();
            if (result != 0) {
                scene->actorTimeData.data.voiceScene.voiceStarted = 1;
                scene->flags &= ~EVENT_SKIP_LOCKED;
                StartScreenFade(FADE_IN_FROM_BLACK, 0);
                EVENT_START_STEP(scene, 1);
            }
    }
}

/* JP 0x801083DC; US 0x80108400 */
EventStep g_ninoEvent3ETimeline[4] = {
    EVENT_STEP(0, 0, 120, NinoEvent3E_KeepPlayerAnimation81),
    EVENT_STEP(0, 1, 760, NinoEvent3E_PlayerStepsForwardAndPoses),
    EVENT_STEP(0, 2, 400, NinoEvent3E_HidePlayerAndFadeOut),
    EVENT_END,
};
