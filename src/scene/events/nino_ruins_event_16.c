#include "scene_data.h"
#include "angles.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "item_ids.h"
#include "items.h"
#include "player.h"
#include "scalar_types.h"
#include "scene_functions.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"
#include "player_struct.h"
#include "player_views.h"
#include "main_disc.h"
#include "nino_ruins_event_16_steps.h"
#include "game_bin_functions.h"
#include "game_player_animation.h"
#include "game_player_status.h"
#include "main_state_words.h"
#include "main_video_task.h"
#include "player_functions.h"


/* 0x800F6F58 */
void NinoRuinsEvent16_StartKlaymoorAnimation26(EventScene *scene)
{
    EntityHeader *actor = scene->entitiesData.headers[0];
    switch (scene->cueTime) {
        case 0:
            actor->step = 1;
            break;
        case 135:
            AdvanceEventSceneCue(1);
            break;
    }
}

/* 0x800F6ED4 */
void NinoRuinsEvent16_PlacePlayer(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->cueTime) {
        case 0:
            ControlEntityPools(0x6fe, POOLS_REMOVE);
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = 0;
            player->position.components.y.value = 0;
            player->position.components.z.value = 0xfb000000;
            player->rotation.heading = 0;
            RequestPlayerAnimation(0x81, 0, PLAYER_ANIMATION_RESTART);
            break;
        case 165:
            AdvanceEventSceneCue(1);
            break;
    }
}

/* 0x800F6E54 */
void NinoRuinsEvent16_PlayVoiceClip(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            PlayVoiceClip(4);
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

/* 0x800F6FA4 */
void NinoRuinsEvent16_AnimateAndSlideKlaymoor(EventScene *scene)
{
    EntityHeader *actor = scene->entitiesData.headers[0];
    switch (scene->cueTime) {
        case 0:
            actor->step = 2;
            break;
        case 60:
            actor->step = 3;
            break;
        case 150:
            AdvanceEventSceneCue(1);
            break;
    }
}

/* 0x800F6B90 */
void NinoRuinsEvent16_StartTimeline(EventScene *scene)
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
            BeginEventSceneTimeline(g_ninoRuinsEvent16CameraScript, g_ninoRuinsEvent16Timeline);
            scene->phase++;
        case 2:
            RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
            track = (uint8_t *)&scene->playerFace;
            PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
            PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
            InitializeDualMotionTrack(track, g_ninoRuinsEvent16PlayerEyeAnimations,
                                      g_ninoRuinsEvent16PlayerMouthAnimations);
            SetEyeAnimation(track, 0, 0);
            SetMouthAnimation(track, 0, 0);
            AdvanceEventSceneTimeline();
            flags = scene->flags;
            EVENT_START_STEP(scene, 1);
            scene->flags = flags | EVENT_SKIP_LOCKED;
            break;
    }
}

/* 0x800F6D50 */
void NinoRuinsEvent16_PlacePlayerAndFinish(EventScene *scene)
{
    int musicState;
    Player *player = &g_player;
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
                ControlEntityPools(0x6fe, POOLS_REMOVE);
                RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
                ReleasePlayerFromEvent();
                RestoreSceneControlLock();
                {
                    uint8_t flags = player->flags;
                    FIObjectPlaced(&g_player); /* frame interpolation */
                    player->position.components.x.value = 0;
                    player->position.components.y.value = 0;
                    player->position.components.z.value = 0xFB000000;
                    player->rotation.heading = 0;
                    player->flags = flags | ENTITY_VISIBLE;
                }
                FinishEventScene();
            }
    }
}
