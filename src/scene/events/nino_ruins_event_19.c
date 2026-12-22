#include "angles.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "camera.h"
#include "controller.h"
#include "dialogue_event.h"
#include "effect_sprite.h"
#include "effects_small.h"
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
#include "main_disc.h"
#include "main_state_words.h"
#include "main_video_task.h"
#include "menu_functions.h"
#include "message_data.h"
#include "message_functions.h"
#include "player.h"
#include "player_functions.h"
#include "player_struct.h"
#include "player_turn.h"
#include "player_views.h"
#include "render_functions.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "townsperson.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"

/* 0x800F7854 */
void NinoRuinsEvent19_StartVoice(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            PlayVoiceClip(0xe);
            scene->cuePhase++;
            break;
        case 1:
            if (IsCurrentStreamPlaying() != 0) {
                scene->cuePhase = 0;
                scene->flags &= ~EVENT_SKIP_LOCKED;
                AdvanceEventSceneCue(1);
                return;
            }
            break;
    }
}

/* 0x800F78D4 */
void NinoRuinsEvent19_ClearActorsAndPlacePlayer(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->cueTime) {
        case 0:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = 0;
            player->position.components.y.value = 0;
            player->position.components.z.value = 0xf9c00000;
            player->rotation.heading = 0;
            player->velocity.x = 0;
            player->velocity.y = 0;
            player->velocity.z = 0;
            break;
        case 315:
            AdvanceEventSceneCue(1);
            break;
    }
}

/* 0x800F7A28 */
void NinoRuinsEvent19_RevealBola(EventScene *scene)
{
    EntityHeader *actor = scene->entitiesData.headers[1];
    switch (scene->cueTime) {
        case 30:
            RequestPlayerAnimation(0x86, 0, PLAYER_ANIMATION_RESTART);
            break;
        case 180:
            actor->step = 1;
            break;
        case 270:
            AdvanceEventSceneCue(1);
            break;
    }
}

/* 0x800F7750 */
void NinoRuinsEvent19_PlacePlayerAndFinish(EventScene *scene)
{
    Player *player = &g_player;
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
            if (musicState != 0 && g_screenFadeDirection == 0) {
                if (scene->flags & EVENT_SKIPPED) {
                    StartScreenFade(FADE_IN_FROM_BLACK_FAST, 0);
                }
                ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
                RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
                ReleasePlayerFromEvent();
                RestoreSceneControlLock();
                {
                    uint8_t flags = player->flags;
                    FIObjectPlaced(&g_player); /* frame interpolation */
                    player->position.components.x.value = 0;
                    player->position.components.y.value = 0;
                    player->position.components.z.value = 0xf8500000;
                    player->rotation.heading = 0;
                    player->flags = flags | ENTITY_VISIBLE;
                }
                FinishEventScene();
            }
    }
}

extern SceneWord g_ninoRuinsEvent19CameraScript[];
extern FaceAnimation g_ninoRuinsEvent19PlayerEyeAnimations[];
extern FaceAnimation g_ninoRuinsEvent19PlayerMouthAnimations[];
extern EventStep g_ninoRuinsEvent19Timeline[];

/* 0x800F7590 */
void NinoRuinsEvent19_StartTimeline(EventScene *scene)
{
    Player *player = &g_player;
    uint8_t *track;
    uint8_t flags;
    switch (scene->phase) {
        case 0:
            ResetSceneViewState();
            scene->phase++;
        case 1:
            if (TryStartPlayerEvent() != 0) {
                return;
            }
            BeginEventSceneTimeline(g_ninoRuinsEvent19CameraScript, g_ninoRuinsEvent19Timeline);
            scene->phase++;
        case 2:
            RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
            track = (uint8_t *)&scene->playerFace;
            PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
            PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
            InitializeDualMotionTrack(track, g_ninoRuinsEvent19PlayerEyeAnimations,
                                      g_ninoRuinsEvent19PlayerMouthAnimations);
            SetEyeAnimation(track, 0, 0);
            SetMouthAnimation(track, 0, 0);
            AdvanceEventSceneTimeline();
            flags = scene->flags;
            EVENT_START_STEP(scene, 1);
            scene->flags = flags | EVENT_SKIP_LOCKED;
            break;
    }
}

/* 0x800F7AA8 */
void NinoRuinsEvent19_FadeOutKlaymoorAndRunForward(EventScene *scene)
{
    Player *player = &g_player;
    EntityHeader *firstActor;
    EntityHeader *secondActor = scene->entitiesData.headers[1];
    firstActor = scene->entitiesData.headers[0];
    switch (scene->cueTime) {
        case 30:
            secondActor->step = 3;
            break;
        case 60:
            secondActor->step = 4;
            break;
        case 90:
            firstActor->step = 5;
            break;
        case 110:
            RequestPlayerAnimation(0x88, 0, PLAYER_ANIMATION_RESTART);
            player->velocity.x = 0;
            player->velocity.y = 0;
            player->velocity.z = -320;
            break;
        case 132:
            player->velocity.x = 0;
            player->velocity.y = 0;
            player->velocity.z = 0;
            break;
        case 345:
            AdvanceEventSceneCue(1);
            break;
    }
    MoveEntityLocalWithoutExtraTurn(player, player->velocity.x, player->velocity.y, player->velocity.z);
}

/* 0x800F7950 */
void NinoRuinsEvent19_AnimateKlaymoorAndStepBack(EventScene *scene)
{
    Player *player = &g_player;
    EntityHeader *firstActor = scene->entitiesData.headers[0];
    switch (scene->cueTime) {
        case 135:
            firstActor->step = 1;
            break;
        case 150:
            RequestPlayerAnimation(0x87, 0, PLAYER_ANIMATION_RESTART);
            player->velocity.x = 0;
            player->velocity.y = 0;
            player->velocity.z = 48;
            break;
        case 165:
            player->velocity.x = 0;
            player->velocity.y = 0;
            player->velocity.z = 0;
            break;
        case 180:
            firstActor->step = 3;
            break;
        case 510:
            AdvanceEventSceneCue(1);
            break;
    }
    MoveEntityLocalWithoutExtraTurn(player, player->velocity.x, player->velocity.y, player->velocity.z);
}
