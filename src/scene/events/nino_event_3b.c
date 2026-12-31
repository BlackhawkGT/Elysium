#include "angles.h"
#include "area_transition.h"
#include "camera.h"
#include "controller.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_spawn.h"
#include "entity_stats.h"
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
#include "main_resource_updates.h"
#include "main_state_words.h"
#include "main_video_task.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "minimap_runtime_state.h"
#include "nino_event_3b_steps.h"
#include "nino_zimmerman_scene.h"
#include "player.h"
#include "player_functions.h"
#include "player_struct.h"
#include "player_views.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_event_control.h"
#include "scene_functions.h"
#include "screen_fade_state.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "townsperson.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"

/* 0x800FD520 */
void NinoEvent3B_SpawnNinoRoofEffect(int setting)
{
    Unit *unit;
    unit = CreateStageUnit();
    if (unit != 0) {
        unit->flags = ENTITY_ACTIVE;
        unit->type = 0x16;
        unit->variant = 0;
        unit->position.x = 107;
        unit->position.y = 68;
        unit->extra.size = 256;
        unit->spawn.settings.spawnSetting = setting;
        unit->spawn.settings.spawnSetting2 = 6;
        unit->spawn.settings.spawnSetting3 = 2;
    }
}

/* 0x800FCF40 */
void NinoEvent3B_ChangeAreaAndFinish(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    int musicState;
    Player *player;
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
            g_areaTransition.state = 2;
            transition->placement = 0;
            transition->doorId = 0;
            transition->doorParam = 0;
            transition->stage = 0x19;
            transition->area = 0;
            transition->posX = 768;
            transition->posY = -2048;
            transition->posZ = 1664;
            transition->angle = 0;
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
            if (transition->state == 0 && g_screenFadeDirection == 0) {
                CancelAutoNav();
                ClearGameFlag(FLAG_AREA_VISITED_BASE + 0x43);
                ClearGameFlag(FLAG_AREA_VISITED_BASE + 0x3f);
                ReleasePlayerFromEvent();
                RestoreSceneControlLock();
                player = &g_player;
                player->airborne = 0;
                player->flags |= ENTITY_VISIBLE;
                /* -1 clears the pending voice clip seek. */
                SetPendingVoiceClipSeek(-1);
                FinishEventScene();
            }
    }
}

/* 0x800FD290 */
void NinoEvent3B_ClearCuePhase(EventScene *scene)
{
    scene->cuePhase = 0;
}

/* 0x800FD178 */
void NinoEvent3B_ChangeAreaAndShowPlayer(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    if (scene->cueTime == 179) {
        g_areaTransition.state = -1;
        transition->placement = 0;
        transition->doorId = 0;
        transition->doorParam = 0;
        transition->stage = 0x18;
        transition->area = 1;
        transition->posX = -32;
        transition->posY = -3424;
        transition->posZ = 328;
        transition->angle = 3072;
        transition->fadeIn = 0xff;
        transition->fadeOut = 0xff;
        g_playerFlags |= ENTITY_VISIBLE;
    }
}

/* 0x800FCC68 */
void NinoEvent3B_LoadAreaAndStart(EventScene *scene)
{
    PlayerValues *player = PLAYER_DATA(&g_player);
    AreaTransition *transition = &g_areaTransition;
    uint8_t *track;
    uint8_t flags;
    switch (scene->phase) {
        case 0:
            BeginEventSceneTimeline(g_ninoEvent3BCameraScript, g_ninoEvent3BTimeline);
            ResetSceneViewState();
            scene->flags |= EVENT_SKIP_LOCKED;
            player->scene.rotationOffset[0] = 0;
            player->scene.rotationOffset[1] = 0;
            player->scene.eyesHeld = 0;
            player->scene.mouthHeld = 0;
            StartScreenFade(FADE_OUT_TO_BLACK, 0);
            scene->phase = 1;
        case 1:
            if (g_screenFadeDirection == 0 && TryEnterPlayerEventState() == 0) {
                ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
                transition->state = -1;
                transition->placement = 0;
                transition->doorId = 0;
                transition->doorParam = 0;
                transition->stage = 0x18;
                transition->area = 5;
                transition->posX = 0;
                transition->posY = 0;
                transition->posZ = 0;
                transition->angle = 0;
                transition->fadeIn = 0xff;
                transition->fadeOut = 0xff;
                QueueDiscFile(0x91);
                scene->phase++;
                return;
            }
            break;
        case 2:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0 && g_screenFadeDirection == 0) {
                g_modelBufferIndex ^= 1;
                SelectActorRenderBuffer();
                StartScreenFade(FADE_CLEAR, 0);
                FIObjectPlaced(&g_player); /* frame interpolation */
                player->player.position.components.x.value = 0xf6700000;
                player->player.position.components.y.value = 0xf7ff0000;
                player->player.position.components.z.value = 0xac00000;
                player->player.rotation.heading = 0;
                player->player.flags &= ~ENTITY_VISIBLE;
                scene->phase++;
                return;
            }
            break;
        case 3:
            RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
            track = (uint8_t *)&scene->playerFace;
            InitializeDualMotionTrack(track, g_ninoEvent3BPlayerEyeAnimations, g_ninoEvent3BPlayerMouthAnimations);
            SetEyeAnimation(track, 0, 0);
            SetMouthAnimation(track, 0, 0);
            AdvanceEventSceneTimeline();
            scene->phase++;
            return;
        case 4:
            PlayVoiceClip(0xc);
            scene->phase++;
            return;
        case 5:
            if (IsCurrentStreamPlaying() != 0) {
                flags = scene->flags;
                EVENT_START_STEP(scene, 1);
                scene->flags = flags & ~EVENT_SKIP_LOCKED;
            }
    }
}

/* 0x800FD0C8 */
void NinoEvent3B_StandPlayerAndChangeArea(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    if (scene->cuePhase == 0) {
        RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
        scene->cuePhase++;
    }
    if (scene->cueTime == 573) {
        transition->state = -1;
        transition->placement = 0;
        transition->doorId = 0;
        transition->doorParam = 0;
        transition->stage = 0x18;
        transition->area = 3;
        transition->posX = 0;
        transition->posY = 0;
        transition->posZ = 0;
        transition->angle = 0;
        transition->fadeIn = 0xff;
        transition->fadeOut = 0xff;
    }
}

/* 0x800FD58C */
void NinoEvent3B_ChangeToArea5(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    if (scene->cueTime == 89) {
        transition->state = -1;
        transition->placement = 0;
        transition->doorId = 0;
        transition->doorParam = 0;
        transition->posX = 0;
        transition->posY = 0;
        transition->posZ = 0;
        transition->angle = 0;
        transition->stage = 0x18;
        transition->area = 5;
        transition->fadeIn = 0xff;
        transition->fadeOut = 0xff;
    }
}

/* 0x800FD5E8 */
void NinoEvent3B_ChangeToArea3(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    if (scene->cueTime == 349) {
        transition->state = -1;
        transition->placement = 0;
        transition->doorId = 0;
        transition->doorParam = 0;
        transition->posX = 0;
        transition->posY = 0;
        transition->posZ = 0;
        transition->angle = 0;
        transition->stage = 0x18;
        transition->area = 3;
        transition->fadeIn = 0xff;
        transition->fadeOut = 0xff;
    }
}

/* 0x800FD644 */
void NinoEvent3B_ChangeToArea1(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    if (scene->cueTime == 129) {
        transition->state = -1;
        transition->placement = 0;
        transition->doorId = 0;
        transition->doorParam = 0;
        transition->stage = 0x18;
        transition->area = 1;
        transition->posX = -177;
        transition->posY = -3424;
        transition->posZ = 328;
        transition->angle = 3072;
        transition->fadeIn = 0xff;
        transition->fadeOut = 0xff;
    }
}

/* 0x800FD1F4 */
void NinoEvent3B_ShowPlayer(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->cueTime) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            RequestPlayerAnimation(0x86, 0, PLAYER_ANIMATION_RESTART);
            break;
        case 6:
            player->flags |= ENTITY_VISIBLE;
            RequestPlayerAnimation(0x86, 0, PLAYER_ANIMATION_RESTART);
            SetEyeAnimation(&scene->playerFace, 2, 0);
            SetMouthAnimation(&scene->playerFace, 2, 0);
            break;
    }
}

/* 0x800FD6B0 */
void NinoEvent3B_ShowPlayerTalkingAndFadeOut(EventScene *scene)
{
    int frame;
    uint32_t motion;
    frame = scene->cueTime;
    switch (frame) {
        case 0:
            g_player.flags |= ENTITY_VISIBLE;
            g_player.rotation.heading = 3072;
            SetEyeAnimation(&scene->playerFace, 1, 0);
            SetMouthAnimation(&scene->playerFace, 1, 0);
            break;
        case 250:
        case 280:
            motion = 3;
            SetMouthAnimation(&scene->playerFace, motion, 0);
            break;
        case 251:
        case 300:
            motion = 1;
            SetMouthAnimation(&scene->playerFace, motion, 0);
            break;
        case 349:
            StartScreenFade(FADE_OUT_TO_BLACK, 0);
            break;
    }
    if (scene->cueTime < 250) {
        RequestPlayerAnimation(0x89, 0, PLAYER_ANIMATION_RESTART);
    }
}

/* 0x800FD298 */
void NinoEvent3B_RunRoofEffectsAndChangeArea(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    NinoEvent3BSpawnTiming *spawnTiming = (NinoEvent3BSpawnTiming *)&scene->actorTimeData.actor.actorTime;
    switch (scene->cueTime) {
        case 0:
            RequestPlayerAnimation(0x87, 0, PLAYER_ANIMATION_RESTART);
            break;
        case 325:
            RequestPlayerAnimation(0x88, 0, PLAYER_ANIMATION_RESTART);
            break;
        case 459:
            transition->state = -1;
            transition->placement = 0;
            transition->doorId = 0;
            transition->doorParam = 0;
            transition->stage = 0x18;
            transition->area = 3;
            transition->posX = 0;
            transition->posY = 0;
            transition->posZ = 0;
            transition->angle = 0;
            g_player.flags &= ~ENTITY_VISIBLE;
            transition->fadeIn = 0xff;
            transition->fadeOut = 0xff;
            break;
    }
    switch (scene->cuePhase) {
        case 0:
            spawnTiming->interval = 30;
            spawnTiming->unit = 4;
            scene->cuePhase++;
        case 1:
            if (scene->cueTime == 40) {
                spawnTiming->countdown = 1;
                scene->cuePhase++;
                FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 819, 0);
                return;
            }
            break;
        case 2:
            spawnTiming->countdown--;
            if (spawnTiming->countdown == 0) {
                NinoEvent3B_SpawnNinoRoofEffect(spawnTiming->unit);
                spawnTiming->unit++;
                spawnTiming->interval -= 6;
                spawnTiming->countdown = spawnTiming->interval;
                if (spawnTiming->interval < 4) {
                    spawnTiming->interval = 4;
                    spawnTiming->countdown = 4;
                    scene->cuePhase++;
                    return;
                }
            }
            break;
        case 3:
            spawnTiming->countdown--;
            if (spawnTiming->countdown == 0) {
                NinoEvent3B_SpawnNinoRoofEffect(spawnTiming->unit);
                spawnTiming->countdown = spawnTiming->interval;
            }
            if (scene->cueTime == 165) {
                scene->cuePhase++;
                return;
            }
            break;
        case 4:
            spawnTiming->countdown--;
            if (spawnTiming->countdown == 0) {
                NinoEvent3B_SpawnNinoRoofEffect(spawnTiming->unit);
                if (--spawnTiming->unit < 4) {
                    spawnTiming->unit = 4;
                }
                spawnTiming->interval += 6;
                spawnTiming->countdown = spawnTiming->interval;
                if (spawnTiming->interval > 18) {
                    scene->cuePhase++;
                }
            }
    }
}
