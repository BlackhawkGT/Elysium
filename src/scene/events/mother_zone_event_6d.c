#include "angles.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "callbacks.h"
#include "camera.h"
#include "controller.h"
#include "effect_functions.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_allocators.h"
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
#include "main_resource_updates.h"
#include "main_state_words.h"
#include "main_video_task.h"
#include "menu_functions.h"
#include "menus.h"
#include "message_functions.h"
#include "mother_zone_scene_steps.h"
#include "player.h"
#include "player_functions.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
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
#include "struct_copies.h"
#include "units.h"
#include "world_units.h"

/* 0x800F7D08 */
void MotherZoneEvent6D_HideSera(EventScene *scene)
{
    switch (scene->cueTime) {
        case 0:
            EVENT_RESET_CUE_PHASES(scene);
            *scene->entitiesData.entities[0] &= ~ENTITY_VISIBLE;
            HoldPlayerMouth(&scene->playerFace, 0x1a);
            break;
        case 170:
            RequestPlayerAnimation(0x88, 0, PLAYER_ANIMATION_RESTART);
            return;
    }
}

/* 0x800F7D7C */
void MotherZoneEvent6D_ShowSera(EventScene *scene)
{
    if (scene->cueTime == 0) {
        EVENT_RESET_CUE_PHASES(scene);
        *scene->entitiesData.entities[0] |= ENTITY_VISIBLE;
        RequestPlayerAnimation(0x89, 0, PLAYER_ANIMATION_RESTART);
    }
}

/* 0x800F74E8 */
void MotherZoneEvent6D_RunTimelineSkipToWhite(EventScene *scene)
{
    void (*playCue)(void *scene);
    if (scene->timeline->part != 0xff) {
        playCue = scene->timeline->run;
        if (playCue != 0) {
            (*playCue)(scene);
        }
        if (TrySkipEventScene() != 0 && g_drawBufferIndex != 0) {
            StartScreenFade(FADE_BRIGHTEN_TO_WHITE_SLOW, 0);
            EVENT_START_STEP(scene, 2);
        }
    } else {
        EVENT_START_STEP(scene, 2);
    }
    AdvanceEventSceneTimeline();
    AdvanceMotionTrack(&scene->playerFace);
}

/* 0x800F7DC4 */
void MotherZoneEvent6D_PlacePlayerAndYuna(EventScene *scene)
{
    Player *player = &g_player;
    EntityBody *actor;
    switch (scene->cueTime) {
        case 0:
            EVENT_RESET_CUE_PHASES(scene);
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = 0x200000;
            player->position.components.y.value = 0;
            player->position.components.z.value = 0xff300000;
            player->rotation.heading = 0;
            actor = scene->entitiesData.bodies[1];
            FIObjectPlaced(actor); /* frame interpolation */
            actor->position.components.x.value = 0xffc80000;
            actor->position.components.y.value = 0;
            actor->position.components.z.value = 0xffa00000;
            actor->rotation.heading = 0;
            actor = scene->entitiesData.bodies[2];
            FIObjectPlaced(actor); /* frame interpolation */
            actor->position.components.x.value = 0xffc80000;
            actor->position.components.y.value = 0;
            actor->position.components.z.value = 0xffa00000;
            actor->rotation.heading = 0;
            break;
        case 690:
            RequestPlayerAnimation(0x8a, 0, PLAYER_ANIMATION_RESTART);
            SetEyeAnimation(&scene->playerFace, 2, 0);
            SetMouthAnimation(&scene->playerFace, 1, 0);
            break;
        case 780:
            actor = scene->entitiesData.bodies[1];
            FIObjectPlaced(actor); /* frame interpolation */
            actor->position.components.x.value = 0xff900000;
            actor->position.components.y.value = 0;
            actor->position.components.z.value = 0xffa00000;
            actor->rotation.heading = 0;
            actor = scene->entitiesData.bodies[2];
            FIObjectPlaced(actor); /* frame interpolation */
            actor->position.components.x.value = 0xff900000;
            actor->position.components.y.value = 0;
            actor->position.components.z.value = 0xffa00000;
            actor->rotation.heading = 0;
            break;
        case 980:
            RequestPlayerAnimation(0x8b, 0, PLAYER_ANIMATION_RESTART);
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = 0xfff00000;
            player->position.components.y.value = 0;
            player->position.components.z.value = 0xfef00000;
            player->rotation.heading = 2048;
            actor = scene->entitiesData.bodies[1];
            FIObjectPlaced(actor); /* frame interpolation */
            actor->position.components.x.value = 0xffc80000;
            actor->position.components.y.value = 0;
            actor->position.components.z.value = 0xffa00000;
            actor->rotation.heading = 0;
            actor = scene->entitiesData.bodies[2];
            FIObjectPlaced(actor); /* frame interpolation */
            actor->position.components.x.value = 0xffc80000;
            actor->position.components.y.value = 0;
            actor->position.components.z.value = 0xffa00000;
            actor->rotation.heading = 0;
            break;
    }
}

/* 0x800F7EF4 */
void MotherZoneEvent6D_MoveYunaBody(EventScene *scene)
{
    EntityBody *actor;
    switch (scene->cueTime) {
        case 0:
            EVENT_RESET_CUE_PHASES(scene);
            actor = scene->entitiesData.bodies[2];
            FIObjectPlaced(actor); /* frame interpolation */
            actor->position.components.x.value = 0xffd00000;
            actor->position.components.y.value = 0;
            actor->position.components.z.value = 0xff720000;
            actor->rotation.heading = 0;
            break;
        case 630:
            actor = scene->entitiesData.bodies[2];
            FIObjectPlaced(actor); /* frame interpolation */
            actor->position.components.x.value = 0xffd00000;
            actor->position.components.y.value = 0;
            actor->position.components.z.value = 0xff500000;
            actor->rotation.heading = 0;
            return;
    }
}

/* 0x800F7304 */
void MotherZoneEvent6D_LoadVoiceAndStart(EventScene *scene)
{
    Player *player = &g_player;
    FaceMotion *track;
    uint8_t flags;
    uint8_t phase;
    switch (scene->phase) {
        case 0:
            ResetSceneViewState();
            FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 546, 0);
            scene->actorTimeData.data.motherZone6D.savedSeed = NEXT_RANDOM2();
            g_randomSeed = 0x873CA9E6;
            flags = scene->flags;
            phase = scene->phase;
            *(uint16_t *)&scene->actorTimeData.data.motherZone6D.playerSpeed = 0;
            scene->flags = flags | EVENT_NEVER_SKIP;
            scene->phase = phase + 1;
        case 1:
            if (TryStartPlayerEvent() == 0) {
                PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
                PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
                RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
                track = &scene->playerFace;
                InitializeDualMotionTrack(track, g_motherZoneEvent6DPlayerEyeAnimations,
                                          g_motherZoneEvent6DPlayerMouthAnimations);
                HoldPlayerEyes(track, 20);
                HoldPlayerMouth(track, 20);
                scene->phase++;
                return;
            }
            break;
        case 2:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
                QueueDiscFile(0x14e);
                scene->phase++;
                return;
            }
            break;
        case 3:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
                QueueVoiceClipSeek(7);
                scene->phase++;
                return;
            }
            break;
        case 4:
            if ((g_discRequestFlags & DISC_SEEKING) == 0 && AreAudioChannelFadesDone(AUDIO_CHANNELS_ALL_STREAMS) != 0) {
                QueueDiscVoiceClip(7);
                scene->phase++;
                return;
            }
            break;
        case 5:
            if (IsCurrentStreamPlaying() != 0) {
                BeginEventSceneTimeline(g_motherZoneEvent6DCameraScript, g_motherZoneEvent6DTimeline);
                EVENT_START_STEP(scene, 1);
            }
    }
}

/* 0x800F7740 */
void MotherZoneEvent6D_SpawnSeraAndExplosions(EventScene *scene)
{
    Model *model;
    Unit *unit;
    short x;
    short y;
    short z;
    short t;
    short count;
    short i;
    short burst;
    Player *player = &g_player;
    if (scene->cuePhase == 0) {
        ControlEntityPools(POOLS_ALL_SPAWNED, POOLS_REMOVE);
        g_modelBufferIndex ^= 1;
        SelectActorRenderBuffer();
        SpawnEventEntity(g_motherZoneEvent6DSera);
        FIObjectPlaced(&g_player); /* frame interpolation */
        player->position.components.x.value = WORLD_UNITS(128);
        player->position.components.y.value = 0;
        player->position.components.z.value = 0x2080000;
        player->rotation.heading = 0;
        scene->actorTimeData.data.motherZone6D.playerSpeed = 0;
        scene->flags &= ~EVENT_NEVER_SKIP;
        scene->cuePhase++;
    }
    burst = x = y = z = 0;
    t = 64;
    switch (scene->cueTime) {
        case 25:
        case 30:
            burst = 1;
            x = -192;
            y = 384;
            z = 280;
            t = 60;
            break;
        case 80:
        case 85:
            burst = 1;
            x = 128;
            y = 192;
            z = 176;
            t = 70;
            break;
        case 125:
        case 130:
            burst = 1;
            x = -96;
            y = 48;
            z = 176;
            t = 80;
            break;
        case 160:
        case 165:
            burst = 1;
            x = 88;
            y = -32;
            z = 48;
            t = 100;
            break;
        case 180:
        case 185:
            burst = 1;
            x = 48;
            y = -80;
            z = 80;
            t = 40;
            break;
        case 200:
        case 205:
            burst = 1;
            x = -64;
            y = -176;
            z = 48;
            t = 60;
            break;
        case 420:
            RequestPlayerAnimation(0x81, 0, PLAYER_ANIMATION_RESTART);
            scene->actorTimeData.data.motherZone6D.playerSpeed = -311;
            break;
        case 437:
            RequestPlayerAnimation(0x82, 0, PLAYER_ANIMATION_RESTART);
            break;
        case 438:
            scene->actorTimeData.data.motherZone6D.playerSpeed = -81;
            break;
        case 444:
            scene->actorTimeData.data.motherZone6D.playerSpeed = 0;
            break;
    }
    if (burst) {
        model = CreateCommonModel();
        if (model != 0) {
            model->flags = ENTITY_ACTIVE;
            model->type = 7;
            model->variant = 3;
            model->spawnFlags |= 2;
            model->position.coordinates = scene->entitiesData.bodies[0]->position.coordinates;
            model->spawn.values.spawnValue = t;
            model->spawn.values.spawnValue2 = 0;
            model->position.components.x.parts.units += x;
            model->position.components.y.parts.units += y;
            model->position.components.z.parts.units += z;
        }
    }
    if (scene->cueTime > 60 && (scene->cueTime & 1) == 0) {
        i = 0;
        count = scene->cueTime == 0 ? 8 : 1;
        while (i < count) {
            unit = CreateStageUnit();
            if (unit != 0) {
                unit->flags = ENTITY_ACTIVE | ENTITY_VISIBLE;
                unit->type = 0x24;
                unit->variant = 2;
                unit->spawnFlags |= 2;
                unit->position.x = 128;
                unit->position.y = -288;
                unit->position.z = -1408;
            }
            i++;
        }
    }
    if (scene->actorTimeData.data.motherZone6D.playerSpeed != 0) {
        MoveEntityLocal((EntityBody *)player, 0, 0, scene->actorTimeData.data.motherZone6D.playerSpeed);
    }
}

/* 0x800F757C */
void MotherZoneEvent6D_ChangeToStaffRollAndFinish(EventScene *scene)
{
    Player *player = &g_player;
    AreaTransition *transition = &g_areaTransition;
    switch (scene->phase) {
        case 0:
            StartVibration(0, VIBRATION_STOP);
            RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            ResetAllMessageBoxes(0);
            if (IsCurrentStreamPlaying() != 0) {
                BeginCurrentStreamFade(8);
            }
            scene->phase++;
        case 1:
            if (IsCurrentStreamStopped() != 0 && g_screenFadeState.direction == 0) {
                scene->phase++;
                transition->state = 2;
                transition->placement = 0;
                transition->doorId = 0;
                transition->doorParam = 0;
                transition->stage = 0x57;
                transition->area = 0;
                transition->posX = 0;
                transition->posY = -1;
                transition->posZ = 0;
                transition->angle = 0;
                transition->fadeIn = 0xff;
                transition->fadeOut = 0xc;
            }
            break;
        case 2:
            if (transition->state != 0) {
                return;
            }
            ReleasePlayerFromEvent();
            RestoreSceneControlLock();
            player->airborne = 0;
            player->flags |= ENTITY_VISIBLE;
            player->handMesh = 0;
            player->otherHandMesh = 0;
            g_randomSeed = NEXT_RANDOM_SEED2(scene->actorTimeData.data.motherZone6D.savedSeed);
            SetPendingVoiceClipSeek(-1);
            FinishEventScene();
            return;
    }
}

/* 0x800F7B58 */
void MotherZoneEvent6D_WalkPlayerInAndPose(EventScene *scene)
{
    Player *player = &g_player;
    short speed;
    if (scene->cueTime == 0) {
        EVENT_RESET_CUE_PHASES(scene);
        FIObjectPlaced(&g_player); /* frame interpolation */
        player->position.components.x.value = WORLD_UNITS(128);
        player->position.components.y.value = 0;
        player->position.components.z.value = WORLD_UNITS(151);
        player->rotation.heading = 0;
    }
    switch (scene->cueTime) {
        case 0:
            RequestPlayerAnimation(0x83, 0, PLAYER_ANIMATION_RESTART);
            scene->actorTimeData.data.motherZone6D.playerSpeed = -81;
            break;
        case 66:
            scene->actorTimeData.data.motherZone6D.playerSpeed = -98;
            break;
        case 71:
            scene->actorTimeData.data.motherZone6D.playerSpeed = -32;
            break;
        case 77:
            scene->actorTimeData.data.motherZone6D.playerSpeed = 0;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.z.value = -0xe00000;
            break;
        case 120:
            RequestPlayerAnimation(0x85, 0, PLAYER_ANIMATION_RESTART);
            break;
        case 65:
            RequestPlayerAnimation(0x84, 0, PLAYER_ANIMATION_RESTART);
            break;
        case 1540:
            RequestPlayerAnimation(0x86, 0, PLAYER_ANIMATION_RESTART);
            HoldPlayerEyes(&scene->playerFace, 0x17);
            HoldPlayerMouth(&scene->playerFace, 0x16);
            break;
        /* Any two numbers from 0x79 to 0x603 compile the same here. */
        case 256:
        case 512:
        case 1550:
            break;
        case 1680:
            RequestPlayerAnimation(0x87, 0, PLAYER_ANIMATION_RESTART);
            HoldPlayerEyes(&scene->playerFace, 0x17);
            HoldPlayerMouth(&scene->playerFace, 0x14);
            break;
    }
    speed = scene->actorTimeData.data.motherZone6D.playerSpeed;
    if (speed != 0) {
        MoveEntityLocal((EntityBody *)player, 0, 0, speed);
    }
}

/* 0x800F7F78 */
void MotherZoneEvent6D_ShowPlayerAndPlaceYuna(EventScene *scene)
{
    EntityBody *actor;
    if (scene->cueTime == 0) {
        EVENT_RESET_CUE_PHASES(scene);
        g_player.flags |= ENTITY_VISIBLE;
        actor = scene->entitiesData.bodies[1];
        FIObjectPlaced(actor); /* frame interpolation */
        actor->position.components.x.value = 0xffd00000;
        actor->position.components.y.value = 0;
        actor->position.components.z.value = 0xff680000;
        actor->rotation.heading = 3072;
        actor = scene->entitiesData.bodies[2];
        FIObjectPlaced(actor); /* frame interpolation */
        actor->position.components.x.value = 0x200000;
        actor->position.components.y.value = 0;
        actor->position.components.z.value = 0xff700000;
        actor->rotation.heading = 3072;
    }
}

/* 0x800F7F4C */
void MotherZoneEvent6D_HidePlayer(EventScene *scene)
{
    if (scene->cueTime == 0) {
        EVENT_RESET_CUE_PHASES(scene);
        g_playerFlags &= ~ENTITY_VISIBLE;
    }
}

/* 0x800F7FE0 */
void MotherZoneEvent6D_PlayerTalksAndFadeToWhite(EventScene *scene)
{
    if (scene->cueTime == 0) {
        EVENT_RESET_CUE_PHASES(scene);
    }
    switch (scene->cuePhase) {
        case 0:
            switch (scene->cueTime) {
                case 0:
                    RequestPlayerAnimation(0x8c, 0, PLAYER_ANIMATION_RESTART);
                    HoldPlayerEyes(&scene->playerFace, 0x21);
                    HoldPlayerMouth(&scene->playerFace, 0x1e);
                    return;
                case 40:
                    SetMouthAnimation(&scene->playerFace, 2, 0);
                    return;
                case 130:
                    SetEyeAnimation(&scene->playerFace, 5, 0);
                    SetMouthAnimation(&scene->playerFace, 2, 0);
                    return;
                case 200:
                    RequestPlayerAnimation(0x8d, 0, PLAYER_ANIMATION_RESTART);
                    SetEyeAnimation(&scene->playerFace, 4, 0);
                    SetMouthAnimation(&scene->playerFace, 3, 0);
                    return;
                case 260:
                    SetMouthAnimation(&scene->playerFace, 3, 0);
                    return;
                case 67:
                case 142:
                case 240:
                case 290:
                    HoldPlayerMouth(&scene->playerFace, 0x1e);
                    return;
                case 320:
                    HoldPlayerEyes(&scene->playerFace, 0x1e);
                    HoldPlayerMouth(&scene->playerFace, 0x21);
                    return;
                case 350:
                    StartScreenFade(FADE_OUT_TO_WHITE_SLOWER, 0);
                    scene->flags |= EVENT_SKIP_LOCKED;
                    scene->cuePhase++;
                    break;
            }
            break;
        case 1:
            if (g_screenFadeDirection == 0) {
                EVENT_START_STEP(scene, 2);
            }
            break;
    }
}
