#include "angles.h"
#include "area_transition.h"
#include "camera.h"
#include "controller.h"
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
#include "main_disc.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "player.h"
#include "player_functions.h"
#include "player_views.h"
#include "random.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"
#include "stage3a_battle_scene.h"
#include "scene_event_effects.h"
#include "event_scene_views.h"
#include "game_bin_functions.h"
#include "game_player_animation.h"
#include "game_player_status.h"
#include "main_state_words.h"
#include "main_video_task.h"

/* 0x800F2D08 */
void Stage3AEvent_HideLayerAndGoToArea1(EventScene *scene)
{
    AreaTransition *transition;
    switch (scene->cuePhase) {
        case 0:
            if (scene->cueTime == 385) {
                scene->actorTimeData.data.stage3A.layerShown = 0;
                scene->cuePhase++;
            }
            break;
        case 1:
            if (scene->cueTime == 905) {
                transition = &g_areaTransition;
                transition->state = -1;
                transition->placement = 0;
                transition->doorId = 0;
                transition->doorParam = 0;
                transition->stage = 0x3a;
                transition->area = 1;
                transition->posX = 0;
                transition->posY = 0;
                transition->posZ = 0;
                transition->angle = 0;
                transition->fadeOut = 0xff;
                transition->fadeIn = 0xff;
                EVENT_RESET_CUE_PHASES(scene);
                scene->counter = 0;
                AdvanceEventSceneCue(1);
                return;
            }
            break;
    }
}

/* 0x800F2AF8 */
void Stage3AEvent_RestoreRandomSeedAndFinish(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    Player *player = &g_player;
    switch (scene->phase) {
        case 0:
            StartVibration(0, VIBRATION_STOP);
            RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            ResetAllMessageBoxes(0);
            if (scene->actorTimeData.data.stage3A.soundPlaying != 0) {
                PlaySound(0x2a3);
                scene->actorTimeData.data.stage3A.soundPlaying = 0;
            }
            if (IsCurrentStreamPlaying() != 0) {
                BeginCurrentStreamFade(8);
            }
            scene->phase++;
        case 1:
            if (IsCurrentStreamStopped() != 0) {
                scene->phase = scene->actorTimeData.data.stage3A.voiceFileLoaded ? 3 : 2;
                return;
            }
            break;
        case 2:
            if (scene->cuePhase == 0) {
                QueueDiscFile(0xfd);
                scene->cuePhase++;
                return;
            }
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
                scene->phase = 3;
                scene->cuePhase = 0;
                return;
            }
            break;
        case 3:
            scene->phase = 4;
            transition->placement = 0;
            transition->doorId = 0;
            transition->doorParam = 0;
            transition->area = 0;
            transition->state = 2;
            transition->stage = 8;
            transition->posX = -1408;
            transition->posY = -1024;
            transition->posZ = 16;
            transition->angle = 3072;
            transition->fadeIn = 0xff;
            transition->fadeOut = 0xff;
            return;
        case 4:
            if (transition->state == 0) {
                ReleasePlayerFromEvent();
                RestoreSceneControlLock();
                player->flags |= ENTITY_VISIBLE;
                g_randomSeed = NEXT_RANDOM_SEED2(scene->actorTimeData.data.stage3A.savedSeed);
                SetPendingVoiceClipSeek(-1);
                FinishEventScene();
            }
    }
}

/* 0x800F312C */
void Stage3AEvent_SpawnBattleEffectsAndGoToArea1(EventScene *scene)
{
    AreaTransition *transition;
    int spotIndex;
    if (scene->cueTime == 0) {
        EVENT_RESET_CUE_PHASES(scene);
    }
    spotIndex = 0;
    switch (scene->cuePhase) {
        case 0:
            ControlEntityPools(POOLS_SPAWNED_UNITS | POOLS_GROUP1_UNITS | POOLS_AREA_UNITS, POOLS_REMOVE);
            scene->actorTimeData.data.stage3A.layerY = 0;
            scene->actorTimeData.data.stage3A.layerX = 0;
            scene->actorTimeData.data.stage3A.layerStepX = -2;
            scene->actorTimeData.data.stage3A.layerStepY = 2;
            scene->actorTimeData.data.stage3A.layerShown = 1;
            scene->cuePhase++;
            break;
        case 1:
            if (scene->cueTime == 16) {
                scene->actorTimeData.data.stage3A.layerShown = 0;
                SpawnCutsceneBattleEffectAt(&g_stage3ACutsceneBattleEffectSpots[0].x, 0);
                SpawnCutsceneBattleEffectAt(&g_stage3ACutsceneBattleEffectSpots[1].x, 0);
                scene->cuePhase++;
            }
            break;
        case 2:
            switch (scene->cueTime) {
                case 24:
                    spotIndex = 2;
                    break;
                case 36:
                    spotIndex = 3;
                    break;
                case 45:
                    spotIndex = 4;
                    break;
                case 64:
                    spotIndex = 5;
                    break;
            }
            if (scene->cueTime == 68) {
                transition = &g_areaTransition;
                transition->state = -1;
                transition->placement = 0;
                transition->doorId = 0;
                transition->doorParam = 0;
                transition->stage = 0x3a;
                transition->area = 1;
                transition->posX = 0;
                transition->posY = 0;
                transition->posZ = 0;
                transition->angle = 0;
                transition->fadeOut = 0xff;
                transition->fadeIn = 0xff;
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
            }
            break;
    }
    if (spotIndex != 0) {
        SpawnCutsceneBattleEffectAt(&g_stage3ACutsceneBattleEffectSpots[spotIndex].x, 0);
    }
}

/* 0x800F3FF0 */
void Stage3AEvent_PlayVoiceAndGoToArea3(EventScene *scene)
{
    AreaTransition *transition;
    if (scene->cueTime == 0) {
        EVENT_RESET_CUE_PHASES(scene);
    }
    switch (scene->cuePhase) {
        case 0:
            if (scene->cueTime == 112) {
                BeginCurrentStreamFade(8);
                StartScreenFade(FADE_OUT_TO_BLACK, 0);
                scene->flags |= EVENT_SKIP_LOCKED;
                scene->cuePhase++;
                return;
            }
            break;
        case 1:
            if (g_screenFadeDirection == 0 && IsCurrentStreamStopped() != 0) {
                /* Loads the voice file, then prepares the clip. */
                QueueDiscFile(0xfd);
                scene->actorTimeData.data.stage3A.voiceFileLoaded = 1;
                scene->cuePhase++;
                return;
            }
            break;
        case 2:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
                QueueVoiceClipSeek(0xc);
                scene->cuePhase++;
                return;
            }
            break;
        case 3:
            if ((g_discRequestFlags & DISC_SEEKING) == 0 && g_drawBufferIndex == 0) {
                QueueDiscVoiceClip(0xc);
                scene->cuePhase++;
                return;
            }
            break;
        case 4:
            if (g_drawBufferIndex == 0 && IsCurrentStreamPlaying() != 0) {
                transition = &g_areaTransition;
                transition->state = -1;
                transition->placement = 0;
                transition->doorId = 0;
                transition->doorParam = 0;
                transition->stage = 0x3a;
                transition->area = 3;
                transition->posX = -240;
                transition->posY = 0;
                transition->posZ = -154;
                transition->angle = 0;
                transition->fadeOut = 0xff;
                transition->fadeIn = 0xff;
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
            }
    }
}
