#include "player_struct.h"
#include "area_transition.h"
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
#include "stage_event_state.h"
#include "state_tables.h"
#include "townsperson.h"
#include "units.h"
#include "world_functions.h"
#include "world_units.h"
#include "calinca_ruins_scene_tables.h"
#include "runtime_startup.h"
#include "player_views.h"
#include "game_bin_functions.h"
#include "game_player_animation.h"
#include "game_player_status.h"
#include "main_resource_updates.h"
#include "main_video_task.h"
#include "scene_functions.h"


/* 0x801013FC */
void CalincaRuinsEvent4B_RunTimelineThenDim(EventScene *scene)
{
    void (*playCue)(void *scene);
    int skipped;
    if (scene->timeline->part != 0xff) {
        playCue = scene->timeline->run;
        if (playCue != 0) {
            (*playCue)(scene);
        }
        skipped = TrySkipEventScene();
        if ((skipped != 0) && (g_drawBufferIndex != 0)) {
            StartScreenFade(FADE_DIM_TO_BLACK, 0);
            scene->step = 2;
            scene->phase = 0;
            AdvanceEventSceneTimeline();
            return;
        }
    } else {
        if (g_drawBufferIndex != 0) {
            StartScreenFade(FADE_DIM_TO_BLACK, 0);
            scene->step = 2;
            scene->phase = 1;
        }
    }
    AdvanceEventSceneTimeline();
}

/* 0x801014BC */
void CalincaRuinsEvent4B_ChangeAreaAndFinish(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    Player *player = &g_player;
    switch (scene->phase) {
        case 0:
            if (g_screenFadeDirection == 0) {
                scene->phase++;
            }
            break;
        case 1:
            scene->phase++;
            g_areaTransition.state = 2;
            transition->placement = 0;
            transition->doorId = 0;
            transition->doorParam = 0;
            transition->stage = 0xb;
            transition->area = 1;
            transition->posX = 192;
            transition->posY = -32;
            transition->posZ = 384;
            transition->angle = 2048;
            transition->fadeIn = 0xff;
            transition->fadeOut = 2;
            ControlEntityPools(POOLS_SPAWNED_UNITS | POOLS_SPAWNED_MODELS | POOLS_OBJECTS | POOLS_SPAWNED_ACTORS,
                               POOLS_REMOVE);
            break;
        case 2:
            if (g_areaTransition.state == 0) {
                ReleasePlayerFromEvent();
                RestoreSceneControlLock();
                player->flags |= ENTITY_VISIBLE;
                FinishEventScene();
                return;
            }
            break;
    }
}

/* 0x801015D4 */
void CalincaRuinsEvent4B_FadeIn(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            StartScreenFade(FADE_IN_FROM_BLACK, 0);
            scene->cuePhase++;
            break;
        case 1:
            if (g_screenFadeDirection == 0) {
                scene->flags &= ~EVENT_SKIP_LOCKED;
                scene->cuePhase++;
                return;
            }
            break;
    }
}

/* 0x801012A0 */
void CalincaRuinsEvent4B_FadeOutAndStart(EventScene *scene)
{
    Player *player = &g_player;
    int playerBusy;
    switch (scene->phase) {
        case 0:
            StartScreenFade(FADE_OUT_TO_BLACK, 0);
            scene->flags |= EVENT_SKIP_LOCKED;
            ResetSceneViewState();
            scene->phase++;
            return;
        case 1:
            if (g_screenFadeDirection == 0) {
                scene->phase++;
                return;
            }
            break;
        case 2:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            ResetMessageBox(4, 1);
            BeginEventSceneTimeline(g_calincaRuinsEvent4BCameraScript, g_calincaRuinsEvent4BTimeline);
            PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
            PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
            PLAYER_DATA(player)->scene.eyesHeld = 0;
            PLAYER_DATA(player)->scene.mouthHeld = 0;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = 0;
            player->position.components.y.value = WORLD_UNITS(-512);
            player->position.components.z.value = WORLD_UNITS(-2048);
            player->rotation.heading = 2048;
            scene->phase++;
        case 3:
            playerBusy = TryEnterPlayerEventState();
            if (playerBusy == 0) {
                FadeOutAudioChannels(AUDIO_CHANNEL_MUSIC, 1638, 0);
                EVENT_START_STEP(scene, 1);
                RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
            }
    }
}

/* JP 0x80104264; US 0x80104288 */
EventStep g_calincaRuinsEvent4BTimeline[2] = {
    EVENT_STEP(0, 0, 500, CalincaRuinsEvent4B_FadeIn),
    EVENT_END,
};
