#include "abandoned_mine_event_53.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "dialogue_event.h"
#include "entity.h"
#include "event_scene.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "main_disc.h"
#include "player.h"
#include "player_functions.h"
#include "player_struct.h"
#include "player_views.h"
#include "scene_functions.h"
#include "scalar_types.h"
#include "stage_shared_values.h"
#include "world_units.h"
#include "game_player_animation.h"
#include "main_resource_updates.h"
#include "game_bin_functions.h"
#include "game_player_status.h"
#include "main_video_task.h"
#include "message_functions.h"


/* 0x800FEA1C */
void AbandonedMineEvent53_StartAndLoadSceneData(EventScene *scene)
{
    Player *player = &g_player;
    int result;
    switch (scene->phase) {
        case 0:
            FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 0xfff, 0);
            if (g_dialogueEvent.active != 0) {
                ResetAllMessageBoxes(1);
                player->controlLock = 0;
                player->invincible = 0;
                g_dialogueEvent.active = 0;
            }
            scene->entitiesData.entities[0] = g_stageSharedValues.abandonedMine.area12Opponent;
            BeginEventSceneTimeline(g_abandonedMineEvent53Commands, g_abandonedMineEvent53Timeline);
            ResetSceneViewState();
            SetGameFlag(FLAG_SCENE_COLLIDES_WITH_SHAPE_1C);
            SetGameFlag(FLAG_PICKUPS_NEVER_EXPIRE);
            scene->flags |= EVENT_NEVER_SKIP;
            scene->phase++;
        case 1:
            result = TryStartPlayerEvent();
            if (result == 0) {
                RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
                scene->phase++;
            }
            break;
        case 2:
            result = AreAudioChannelFadesDone(AUDIO_CHANNELS_ALL_STREAMS);
            if (result == 0) {
                return;
            }
            QueueDiscFile(0x66);
            PLAYER_DATA(player)->scene.eyesHeld = 0;
            PLAYER_DATA(player)->scene.mouthHeld = 0;
            /* These word clears include the vectors' padding halfwords. */
            PLAYER_DATA(player)->velocity.vector.words.zAndPad = 0;
            PLAYER_DATA(player)->velocity.vector.words.xy = 0;
            PLAYER_DATA(player)->acceleration.vector.words.zAndPad = 0;
            PLAYER_DATA(player)->acceleration.vector.words.xy = 0;
            EVENT_START_STEP(scene, 1);
            return;
    }
}

/* 0x800FEB7C */
void RunEventTimelineNoFadeOnSkip(EventScene *scene)
{
    void (*cueFunction)(void *scene);
    if (scene->timeline->part != 0xff) {
        cueFunction = scene->timeline->run;
        if (cueFunction != 0) {
            (*cueFunction)(scene);
        }
        if (TrySkipEventScene() != 0) {
            EVENT_START_STEP(scene, 2);
        }
    } else {
        EVENT_START_STEP(scene, 2);
    }
    AdvanceEventSceneTimeline();
}

/* 0x800FED10 */
void AbandonedMineEvent53_WaitUntilGiwanIsGone(EventScene *scene)
{
    if (scene->cuePhase == 0 && g_stageSharedValues.abandonedMine.area12Opponent != 0 &&
        *(signed char *)g_stageSharedValues.abandonedMine.area12Opponent == 0) {
        EVENT_RESET_CUE_PHASES(scene);
        AdvanceEventSceneCue(1);
    }
}

/* 0x80101900 (US 0x80101928) */
EventStep g_abandonedMineEvent53Timeline[3] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, AbandonedMineEvent53_WaitUntilGiwanIsGone),
    EVENT_STEP(0, 1, 80, DoNothing),
    EVENT_END,
};

#include "main_state_words.h"
#include "game_macros.h"

/* 0x800FEBE8 (US 0x800FEC10) */
void AbandonedMineEvent53_SwapModelsAndFinish(EventScene *scene)
{
    switch (scene->phase) {
        case 0:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0 && g_drawBufferIndex == 1) {
                g_modelBufferIndex ^= 1;
                SelectActorRenderBuffer();
                scene->phase++;
            }
            break;
        case 1:
            if (g_screenFadeDirection == 0) {
                if ((scene->flags & EVENT_SKIPPED) != 0) {
                    StartScreenFade(FADE_IN_FROM_BLACK_FAST, 0);
                }
                scene->phase++;
            }
            break;
        case 2:
            ReleasePlayerFromEvent();
            RestoreSceneControlLock();
            ClearGameFlag(FLAG_SCENE_COLLIDES_WITH_SHAPE_1C);
            ClearGameFlag(FLAG_PICKUPS_NEVER_EXPIRE);
            SetPendingDiscFileSeek(-1);
            g_minimapFlags |= MINIMAP_SHOWN;
            FinishEventScene();
            break;
    }
}
