#include "angles.h"
#include "area_transition.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_bin_functions.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "game_player_animation.h"
#include "game_player_status.h"
#include "main_disc.h"
#include "main_state_words.h"
#include "main_video_task.h"
#include "player.h"
#include "player_struct.h"
#include "player_views.h"
#include "scalar_types.h"
#include "scene_departure_tables.h"
#include "scene_functions.h"
#include "screen_fade_state.h"
#include "sine_cosine_table.h"
#include "townsperson.h"
#include "world_functions.h"
#include "world_units.h"

/* 0x800F40D0 */
void NinoEvent32_FadeOut(EventScene *scene)
{
    if (scene->cueTime == 594) {
        StartScreenFade(FADE_OUT_TO_BLACK, 0);
    }
}

/* 0x800F4060 */
void NinoEvent32_UnlockSkip(EventScene *scene)
{
    scene->flags &= ~EVENT_SKIP_LOCKED;
}

/* 0x800F3F5C */
void NinoEvent32_SwapModelsAndStartVoice(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            if (IsCurrentStreamStopped() != 0) {
                QueueDiscFile(0x96);
                scene->cuePhase++;
                return;
            }
            break;
        case 1:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0 && scene->cueTime > 60) {
                g_modelBufferIndex ^= 1;
                SelectActorRenderBuffer();
                scene->cuePhase++;
                return;
            }
            break;
        case 2:
            PlayVoiceClip(0x10);
            scene->cuePhase++;
            return;
        case 3:
            if (IsCurrentStreamPlaying() != 0) {
                AdvanceEventSceneCue(1);
            }
    }
}

/* 0x800F3E00 */
void NinoEvent32_ChangeAreaAndFinish(EventScene *scene)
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
            transition->stage = 0x1b;
            transition->area = 2;
            transition->posX = -256;
            transition->posY = -1;
            transition->posZ = 0;
            transition->angle = ANGLE_270;
            transition->fadeIn = 0xff;
            transition->fadeOut = 2;
            scene->phase++;
            return;
        case 3:
            if ((transition->state == 0) && (g_screenFadeDirection == 0)) {
                ReleasePlayerFromEvent();
                RestoreSceneControlLock();
                {
                    Player *player = &g_player;
                    player->airborne = 0;
                    player->flags |= ENTITY_VISIBLE;
                    /* -1 clears the pending voice clip seek. */
                    SetPendingVoiceClipSeek(-1);
                    FinishEventScene();
                }
            }
    }
}

/* 0x800F4074 */
void NinoEvent32_ChangeArea(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    if (scene->cueTime == 74) {
        transition->state = -1;
        transition->placement = 0;
        transition->doorId = 0;
        transition->doorParam = 0;
        transition->posX = 0;
        transition->posY = 0;
        transition->posZ = 0;
        transition->angle = 0;
        transition->stage = 0x19;
        transition->area = 2;
        transition->fadeIn = 0xff;
        transition->fadeOut = 0xff;
    }
}

/* JP 0x80101B50; US 0x80102310 */
EventStep g_ninoEvent32Timeline[5] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, NinoEvent32_SwapModelsAndStartVoice),
    EVENT_STEP(0, 1, 90, NinoEvent32_UnlockSkip),
    EVENT_STEP(0, 2, 75, NinoEvent32_ChangeArea),
    EVENT_STEP(0, 3, 595, NinoEvent32_FadeOut),
    EVENT_END,
};

/* 0x800F3C80 */
void NinoEvent32_StartAndHidePlayer(EventScene *scene)
{
    Player *player = &g_player;
    int result;
    switch (scene->phase) {
        case 0:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            BeginEventSceneTimeline(g_ninoEvent32CameraScript, g_ninoEvent32Timeline);
            ResetSceneViewState();
            scene->flags |= EVENT_SKIP_LOCKED;
            PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
            PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
            PLAYER_DATA(player)->scene.eyesHeld = 0;
            PLAYER_DATA(player)->scene.mouthHeld = 0;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = 0;
            player->position.components.y.value = WORLD_UNITS(-1);
            player->position.components.z.value = 0;
            player->rotation.heading = 0;
            player->flags &= ~ENTITY_VISIBLE;
            scene->phase++;
            break;
        case 1:
            break;
        default:
            return;
    }
    result = TryEnterPlayerEventState();
    if (result == 0) {
        EVENT_START_STEP(scene, 1);
        RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
    }
}
