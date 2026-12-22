#include "angles.h"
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
#include "main_disc.h"
#include "main_state_words.h"
#include "main_video_task.h"
#include "nino_sulphur_scene_steps.h"
#include "player.h"
#include "player_struct.h"
#include "player_views.h"
#include "scalar_types.h"
#include "stage_event_state.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"

/* 0x800F749C */
void NinoRuinsEvent17_PlayPlayerAnimation85(EventScene *scene)
{
    switch (scene->cueTime) {
        case 35:
            RequestPlayerAnimation(0x85, 0, PLAYER_ANIMATION_RESTART);
            break;
        case 50:
            AdvanceEventSceneCue(1);
            break;
    }
}

/* 0x800F7054 */
void NinoRuinsEvent17_StartAndHoldPlayer(EventScene *scene)
{
    Player *player = &g_player;
    uint8_t *track;
    uint8_t flags;
    switch (scene->phase) {
        case 0:
            BeginEventSceneTimeline(g_ninoRuinsEvent17CameraScript, g_ninoRuinsEvent17Timeline);
            ResetSceneViewState();
            scene->phase++;
        case 1:
            if (TryEnterPlayerEventState() == 0) {
                RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
                track = (uint8_t *)&scene->playerFace;
                PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
                PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
                InitializeDualMotionTrack(track, g_ninoRuinsEvent17PlayerEyeAnimations,
                                          g_ninoRuinsEvent17PlayerMouthAnimations);
                SetEyeAnimation(track, 0, 0);
                SetMouthAnimation(track, 0, 0);
                AdvanceEventSceneTimeline();
                flags = scene->flags;
                EVENT_START_STEP(scene, 1);
                scene->flags = flags | EVENT_SKIP_LOCKED;
            }
    }
}

/* 0x800F71E8 */
void NinoRuinsEvent17_PlacePlayerAndFinish(EventScene *scene)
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
                FIObjectPlaced(&g_player); /* frame interpolation */
                player->position.components.x.value = 0;
                player->flags |= ENTITY_VISIBLE;
                FIObjectPlaced(&g_player); /* frame interpolation */
                player->position.components.y.value = 0;
                player->position.components.z.value = 0x4800000;
                player->rotation.heading = 0;
                /* -1 clears the pending voice clip seek. */
                SetPendingVoiceClipSeek(-1);
                FinishEventScene();
            }
    }
}

/* JP 0x800FA8DC; US 0x800FA900 */
EventStep g_ninoRuinsEvent17Timeline[5] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, NinoRuinsEvent17_PlayVoiceAndRunIn),
    EVENT_STEP(0, 1, EVENT_UNTIL_TOLD, NinoRuinsEvent17_PlacePlayerAndStop),
    EVENT_STEP(0, 2, EVENT_UNTIL_TOLD, NinoRuinsEvent17_PlayPlayerAnimation85),
    EVENT_STEP(0, 3, EVENT_UNTIL_TOLD, NinoRuinsEvent17_HidePlayerAndAnimateKlaymoor),
    EVENT_END,
};

/* 0x800F74F4 */
void NinoRuinsEvent17_HidePlayerAndAnimateKlaymoor(EventScene *scene)
{
    Player *player = &g_player;
    EntityHeader *actor = scene->entitiesData.headers[0];
    switch (scene->cueTime) {
        case 0:
            player->flags &= ~ENTITY_VISIBLE;
            actor->step = 1;
            break;
        case 315:
            AdvanceEventSceneCue(1);
            break;
    }
}
