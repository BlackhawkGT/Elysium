#include "angles.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "camera.h"
#include "controller.h"
#include "dialogue_event.h"
#include "effect_sprite.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "flat_triangle_drawing.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "gameplay_state.h"
#include "item_ids.h"
#include "items.h"
#include "long_vector_views.h"
#include "main_disc.h"
#include "main_functions.h"
#include "map_piece.h"
#include "menu_data.h"
#include "menu_functions.h"
#include "message_data.h"
#include "message_functions.h"
#include "minimap_runtime_state.h"
#include "model_animation.h"
#include "player.h"
#include "player_functions.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_turn.h"
#include "player_views.h"
#include "random.h"
#include "render_functions.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "scene_timeline_blocks.h"
#include "sera.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "townsperson.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"
#include "scene_departure_tables.h"
#include "runtime_startup.h"
#include "calbania_event_spawns.h"
#include "drache_ships.h"
#include "stage52_event_spawns.h"
#include "weapon_shot_states.h"
#include "zimmerman_glyde_gun.h"
#include "sound_names.h"
#include "game_player_animation.h"
#include "game_player_status.h"
#include "main_resource_updates.h"
#include "main_state_words.h"
#include "main_video_task.h"
#include "nino_zimmerman_scene.h"
void NinoEvent3B_SpawnNinoRoofEffect();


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

/* 0x800F8BAC */
void CalbaniaEvent24_StartAndPlayVoice(EventScene *scene)
{
    Player *player = &g_player;
    uint8_t sceneFlags;
    unsigned result;
    FaceMotion *track;
    switch (scene->phase) {
        case 0:
            scene->phase = 1;
            scene->flags |= EVENT_SKIP_LOCKED;
        case 1:
            scene->phase++;
            ControlEntityPools(0xefe, POOLS_REMOVE);
            ResetSceneViewState();
            BeginEventSceneTimeline(g_calbaniaEvent24CameraScript, g_calbaniaEvent24Timeline);
            AdvanceEventSceneTimeline();
            PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
            PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
            PLAYER_DATA(player)->scene.eyesHeld = 0;
            PLAYER_DATA(player)->scene.mouthHeld = 0;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = WORLD_UNITS(-316);
            player->position.components.y.value = 0;
            player->position.components.z.value = 0;
            player->rotation.heading = 3072;
        case 2:
            result = TryEnterPlayerEventState();
            if (result == 0) {
                scene->phase++;
                track = &scene->playerFace;
                InitializeDualMotionTrack(track, g_calbaniaEvent24PlayerEyeAnimations,
                                          g_calbaniaEvent24PlayerMouthAnimations);
                SetEyeAnimation(track, 0, 0);
                SetMouthAnimation(track, 0, 0);
                RequestPlayerAnimation(0x83, 0, PLAYER_ANIMATION_RESTART);
                return;
            }
            break;
        case 3:
            PlayVoiceClip(0xc);
            scene->phase++;
            return;
        case 4:
            result = IsCurrentStreamPlaying();
            if (result != 0) {
                sceneFlags = scene->flags;
                scene->flags = sceneFlags & ~EVENT_SKIP_LOCKED;
                EVENT_START_STEP(scene, 1);
            }
    }
}

/* 0x800F80CC */
void MandaEvent1C_PlaceActorAndTurnPlayer(EventScene *scene)
{
    Player *player = &g_player;
    EntityBody *actor;
    switch (scene->cueTime) {
        case 0:
            actor = scene->entitiesData.bodies[2];
            FIObjectPlaced(actor); /* frame interpolation */
            actor->position.components.x.value = WORLD_UNITS(-724);
            actor->position.components.y.value = WORLD_UNITS(-1554);
            actor->position.components.z.value = WORLD_UNITS(1101);
            actor->rotation.heading = 1040;
            RequestPlayerAnimation(0x83, 0, PLAYER_ANIMATION_RESTART);
            player->holdAnimation = 0;
            player->acceleration.y = 128;
            break;
        case 30:
            player->acceleration.y = -12;
            break;
    }
    player->rotation.heading += player->acceleration.y;
    if (player->acceleration.y > 0) {
        if (player->rotation.heading > 2448) {
            player->rotation.heading = 2448;
            player->acceleration.y = 0;
            return;
        }
    } else {
        if (player->rotation.heading < 1728) {
            player->rotation.heading = 1728;
            player->acceleration.y = 0;
        }
    }
}

/* 0x80100D6C */
void CalbaniaEvent25_ShowPlayerAndPlaceShu(EventScene *scene)
{
    LongVector rotated;
    Player *player;
    if (scene->cueTime == 0) {
        player = &g_player;
        scene->cuePhase = 0;
        player->flags ^= ENTITY_VISIBLE;
        RequestPlayerAnimation(0x90, 0, PLAYER_ANIMATION_RESTART);
        SpawnEventEntity(&g_calbaniaEvent25Shu);
        SpawnEventEntity(&g_calbaniaEvent25GlydeDracheAceHovering);
        RotateVectorY(&rotated, player->rotation.heading, 2032, 0, 560);
        ((CalbaniaEvent25EntityFacing *)scene->entitiesData.entities[2])->object.position.components.x.value =
            player->position.components.x.value + rotated.x;
        ((CalbaniaEvent25EntityFacing *)scene->entitiesData.entities[2])->object.position.components.y.value =
            player->position.components.y.value;
        ((CalbaniaEvent25EntityFacing *)scene->entitiesData.entities[2])->object.position.components.z.value =
            player->position.components.z.value + rotated.z;
        ((CalbaniaEvent25EntityFacing *)scene->entitiesData.entities[2])->facing.current =
            ((CalbaniaEvent25PlayerFacing *)player)->facing.current;
    }
}

/* 0x800FA160 */
void ForbiddenIslandEvent28_BlowPlayerBack(EventScene *scene)
{
    Player *player = &g_player;
    short *data = scene->actorTimeData.data.halves;
    switch (scene->cuePhase) {
        case 0:
            if (scene->cueTime == 30) {
                player->acceleration.y = 48;
                player->velocity.z = 1536;
                player->velocity.y = -512;
                player->rotation.heading = 2048;
                player->airborne = 1;
                RequestPlayerAnimation(0x22, 0, PLAYER_ANIMATION_RESTART);
                PlaySoundPanned(0x174, 0, 0);
                StartScreenFade(FADE_OUT_TO_WHITE, 0);
                scene->flags |= EVENT_SKIP_LOCKED;
                scene->cuePhase++;
            }
            break;
        case 1:
            player->velocity.y = player->velocity.y + player->acceleration.y;
            MoveEntityLocal((struct EntityBody *)player, 0, (int)player->velocity.y, (int)player->velocity.z);
            if (scene->cueTime == 40) {
                data[0] = player->position.components.x.parts.units;
                data[1] = player->position.components.y.parts.units;
                data[2] = player->position.components.z.parts.units;
                scene->cuePhase++;
            }
            break;
        case 2:
            if ((signed char)g_screenFadeDirection == 0) {
                PlaySoundPanned(SOUND_QUAKE_RUMBLE_END, 0, 0);
                PlaySoundAlways(0x1f);
                scene->cueSubPhase = 1;
                StartCameraShake(CAMERA_SHAKE_FORCE, 0, 0);
                scene->cuePhase = 0;
                AdvanceEventSceneCue(1);
            }
            break;
    }
    if ((scene->cueTime < 30) && ((scene->time & 1) != 0)) {
        PaddedShortVector *workPoint = &g_workPoint.point;
        uint32_t seed = NEXT_RANDOM2();
        workPoint->x = 768 - (seed & 0x1ff);
        workPoint->y = ((seed >> 9) & 0xff) + (uint16_t)-1260;
        workPoint->z = ((seed >> 17) & 0x3f) + 4309;
        ForbiddenIsland_SpawnSmokePuff(workPoint, ((seed >> 23) & 0x1f) + 128);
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

/* 0x800FD8BC */
void CalbaniaEvent1E_PlacePlayer(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            RequestPlayerAnimation(0x80, 0, PLAYER_ANIMATION_RESTART);
            PLAYER_DATA(&g_player)->rotation.words.pitchAndHeading = 0;
            FIObjectPlaced(&g_player); /* frame interpolation */
            g_player.position.components.x.parts.units = 5200;
            g_player.position.components.y.parts.units = -430;
            g_player.position.components.z.parts.units = 1600;
            PLAYER_DATA(&g_player)->rotation.words.rollAndMoveHeading = 0;
            g_player.rotation.heading = 3976;
            scene->cuePhase = 1;
            break;
        case 1:
            break;
        default:
            return;
    }
    if (scene->cueTime == 15) {
        EVENT_RESET_CUE_PHASES(scene);
        AdvanceEventSceneCue(1);
    }
}

/* 0x800FB910 */
void NinoEvent33_BouncePlayerUp(EventScene *scene)
{
    Player *player = &g_player;
    Actor *actor;
    actor = scene->actorTimeData.data.nino33.actor;
    switch (scene->cuePhase) {
        case 0:
            RequestPlayerAnimation((signed char)actor->spawn.settings.spawnSetting3 + 0x80, 0,
                                   PLAYER_ANIMATION_RESTART);
            scene->cuePhase++;
        case 1:
            if ((ZIMMERMAN_DATA(actor)->status & 8) == 0) {
                player->velocity.y = -512;
                RequestPlayerAnimation(0x22, 0, PLAYER_ANIMATION_RESTART);
                scene->cuePhase++;
            }
            break;
        case 2:
            MovePositionAtHeading(&player->position.coordinates, (int)player->rotation.heading, 0,
                                  (int)player->velocity.y, 0);
            player->velocity.y += 64;
            if (player->velocity.y <= 0) {
                return;
            }
            AdvanceEventSceneCue(1);
            break;
    }
}

/* 0x800FB0C4 */
void NinoEvent35_PlayerTalks(EventScene *scene)
{
    switch (scene->cueTime) {
        case 0:
        case 1:
            scene->flags &= ~EVENT_SKIP_LOCKED;
            RequestPlayerAnimation(0x80, 0, PLAYER_ANIMATION_RESTART);
            return;
        case 110:
            SetEyeAnimation(&scene->playerFace, 2, 0);
            SetMouthAnimation(&scene->playerFace, 2, 0);
            return;
        case 240:
            SetEyeAnimation(&scene->playerFace, 3, 0);
            SetMouthAnimation(&scene->playerFace, 1, 0);
            return;
        case 260:
            SetMouthAnimation(&scene->playerFace, 1, 0);
            break;
        case 145:
        case 252:
        case 310:
            SetMouthAnimation(&scene->playerFace, 3, 0);
            return;
        case 330:
            RequestPlayerAnimation(0x81, 0, PLAYER_ANIMATION_RESTART);
            SetEyeAnimation(&scene->playerFace, 1, 0);
            return;
    }
}

/* 0x800E8060 */
void CalincaEvent27_SkatePlayerForward(EventScene *scene)
{
    Player *player = &g_player;
    int frame;
    frame = scene->cueTime;
    if (frame == 0) {
        g_sceneHeldButtons = player->forwardButton | player->skateButton;
        RequestPlayerAnimation(2, 8, PLAYER_ANIMATION_RESTART);
    } else {
        if (frame == 1) {
            ReleasePlayerFromEvent();
            MoveEntityLocalWithoutExtraTurn(player, 0, 0, -8);
            return;
        }
        if (frame >= 20) {
            MoveEntityLocalWithoutExtraTurn(player, 0, 0, -30);
        }
    }
    MoveEntityLocalWithoutExtraTurn(player, 0, 0, -8);
}

/* 0x800FCFA0 */
void CalbaniaEvent1D_PosePlayerAndTalk(EventScene *scene)
{
    switch (scene->phase) {
        case 0:
            if (scene->cueTime == 66) {
                RequestPlayerAnimation(0x83, 0, PLAYER_ANIMATION_RESTART);
                scene->phase = 1;
            }
            break;
        case 1:
            if (scene->cueTime == 271) {
                scene->phase = 0;
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
                return;
            }
            break;
    }
    switch (scene->cueSubPhase) {
        case 0:
            SetEyeAnimation(&scene->playerFace, 0, 0);
            SetMouthAnimation(&scene->playerFace, 0, 0);
            scene->cueSubPhase++;
        case 1:
            if (scene->cueTime == 100) {
                SetEyeAnimation(&scene->playerFace, 1, 0);
                scene->cueSubPhase++;
            }
            break;
        case 2:
            if (scene->cueTime == 142) {
                SetMouthAnimation(&scene->playerFace, 1, 0);
                scene->cueSubPhase++;
            }
            break;
        case 3:
            if (scene->cueTime == 180) {
                SetMouthAnimation(&scene->playerFace, 0, 0);
                scene->cueSubPhase++;
            }
            break;
        case 4:
            if (scene->cueTime == 190) {
                SetMouthAnimation(&scene->playerFace, 1, 0);
                scene->cueSubPhase++;
            }
            break;
        case 5:
            if (scene->cueTime == 270) {
                SetMouthAnimation(&scene->playerFace, 0, 0);
                scene->cueSubPhase++;
            }
            break;
        case 6:
            if (scene->cueTime == 271) {
                SetEyeAnimation(&scene->playerFace, 0, 0);
                SetMouthAnimation(&scene->playerFace, 0, 0);
            }
            break;
    }
}

/* 0x800F73CC */
/* The US version starts this voice after setting up the player. */
void MandaEvent1C_LoadVoiceAndStart(EventScene *scene)
{
    Player *player = &g_player;
    Actor *jagdKrabbe;
    uint32_t result;
    FaceMotion *track;
    switch (scene->phase) {
        case 0:
            ResetSceneViewState();
            jagdKrabbe = g_stageEntities.actor;
            scene->actorTimeData.data.manda1C.lostArms = 0;
            if ((*(signed char *)&jagdKrabbe->parts[1].display & PART_HIDDEN) != 0) {
                scene->actorTimeData.data.manda1C.lostArms = 1;
            }
            if ((*(signed char *)&jagdKrabbe->parts[5].display & PART_HIDDEN) != 0) {
                scene->actorTimeData.data.manda1C.lostArms |= 2;
            }
            scene->actorTimeData.actor.speaker = 0;
            scene->flags |= EVENT_SKIP_LOCKED;
            FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 546, 0);
            result = IsCurrentStreamPlaying();
            if (result != 0) {
                BeginCurrentStreamFade(4);
            }
            scene->phase++;
        case 1:
            result = IsCurrentStreamStopped();
            if (result != 0) {
                QueueDiscFile(0xbd);
                scene->phase++;
                return;
            }
            break;
        case 2:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
#if MML2_REGION_JP
                PlayVoiceClip(7);
#else
                QueueVoiceClipSeek(7);
#endif
                scene->phase++;
                return;
            }
            break;
        case 3:
#if MML2_REGION_JP
            result = IsCurrentStreamPlaying();
            if (result != 0 && TryStartPlayerEvent() == 0)
#else
            if (TryStartPlayerEvent() == 0)
#endif
            {
#if MML2_REGION_JP
                EVENT_START_STEP(scene, 1);
#else
                scene->phase++;
#endif
                PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
                PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
                player->eyeFrame = 0;
                player->mouthFrame = 0;
                RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
                track = &scene->playerFace;
                InitializeDualMotionTrack(track, g_mandaEvent1CPlayerEyeAnimations,
                                          g_mandaEvent1CPlayerMouthAnimations);
                HoldPlayerEyes(track, 20);
                HoldPlayerMouth(track, 20);
                BeginEventSceneTimeline(g_mandaEvent1CCameraScript, g_mandaEvent1CTimeline);
#if !MML2_REGION_JP
                PlayVoiceClip(7);
#endif
            }
#if !MML2_REGION_JP
            break;
        case 4:
            if (IsCurrentStreamPlaying()) {
                EVENT_START_STEP(scene, 1);
            }
#endif
    }
}

/* 0x800F7AD8 */
void MandaEvent1C_WalkInAndTalk(EventScene *scene)
{
    Player *player = &g_player;
    EntityBody *sceneEntity;
    switch (scene->cueTime) {
        case 0:
            EVENT_RESET_CUE_PHASES(scene);
            RequestPlayerAnimation(1, 13, PLAYER_ANIMATION_RESTART);
            scene->actorTimeData.data.manda1C.playerForwardSpeed = 327;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = WORLD_UNITS(-414);
            player->position.components.y.value = WORLD_UNITS(-224);
            player->position.components.z.value = WORLD_UNITS(-1328);
            player->rotation.heading = 1328;
            sceneEntity = scene->entitiesData.bodies[1];
            FIObjectPlaced(sceneEntity); /* frame interpolation */
            sceneEntity->position.components.x.value = WORLD_UNITS(-1638);
            sceneEntity->position.components.y.value = WORLD_UNITS(-294);
            sceneEntity->position.components.z.value = WORLD_UNITS(-678);
            sceneEntity->rotation.heading = 2384;
            break;
        case 19:
            RequestPlayerAnimation(0x81, 0, PLAYER_ANIMATION_RESTART);
            SetEyeAnimation(&scene->playerFace, 0, 0);
            HoldPlayerMouth(&scene->playerFace, 0x15);
            break;
        case 23:
            scene->actorTimeData.data.manda1C.playerForwardSpeed = 70;
            break;
        case 37:
            scene->actorTimeData.data.manda1C.playerForwardSpeed = 0;
            break;
        case 47:
            SetMouthAnimation(&scene->playerFace, 0, 0);
            scene->actorTimeData.actor.speaker = 4;
            break;
        case 53:
        case 87:
            HoldPlayerMouth(&scene->playerFace, 0x15);
            break;
        case 75:
        case 110:
            SetMouthAnimation(&scene->playerFace, 0, 0);
            break;
        case 125:
            HoldPlayerMouth(&scene->playerFace, 0x15);
            scene->actorTimeData.actor.speaker = 0;
            break;
        case 15:
        case 140:
        case 310:
            scene->actorTimeData.actor.speaker = 2;
            break;
        case 36:
        case 295:
        case 363:
            scene->actorTimeData.actor.speaker = 0;
            break;
    }
    MoveEntityLocalWithoutExtraTurn(player, 0, 0, -scene->actorTimeData.data.manda1C.playerForwardSpeed);
}

/* 0x800FC4E0 */
void NinoEvent3A_StepForwardAndChangeArea(EventScene *scene)
{
    Player *player = &g_player;
    AreaTransition *transition = &g_areaTransition;
    switch (scene->cuePhase) {
        case 0:
            RequestPlayerAnimation(0x82, 0, PLAYER_ANIMATION_RESTART);
            scene->cuePhase++;
        case 1:
            MovePositionAtHeading(&player->position.coordinates, player->rotation.heading, 0, 0, -72);
            if ((*(signed char *)&player->animationStatus & ANIMATION_FINISHED) != 0) {
                RequestPlayerAnimation(0x83, 0, PLAYER_ANIMATION_RESTART);
                scene->cuePhase++;
            }
            break;
        case 2:
            if (player->animationFrame < 10) {
                MovePositionAtHeading(&player->position.coordinates, player->rotation.heading, 0, 0, -72);
            }
            if ((*(signed char *)&player->animationStatus & ANIMATION_FINISHED) != 0) {
                scene->cuePhase++;
            }
            break;
        case 3:
            if (scene->cueTime == 295) {
                RequestPlayerAnimation(0x84, 0, PLAYER_ANIMATION_RESTART);
            }
    }
    if (scene->cueTime == 443) {
        transition->state = -1;
        transition->placement = 0;
        transition->doorId = 0;
        transition->doorParam = 0;
        transition->stage = 0x18;
        transition->area = 1;
        transition->posX = 96;
        transition->posY = -2816;
        transition->posZ = 192;
        transition->angle = 3072;
        transition->fadeIn = 0xff;
        transition->fadeOut = 0xff;
        EVENT_RESET_CUE_PHASES(scene);
    }
}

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

/* 0x800FC7B8 */
void NinoEvent3D_StartAndHidePlayer(EventScene *scene)
{
    Player *player = &g_player;
    int result;
    switch (scene->phase) {
        case 0:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            BeginEventSceneTimeline(g_ninoEvent3DCameraScript, g_ninoEvent3DTimeline);
            ResetSceneViewState();
            PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
            PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
            PLAYER_DATA(player)->scene.eyesHeld = 0;
            PLAYER_DATA(player)->scene.mouthHeld = 0;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = WORLD_UNITS(-2448);
            player->position.components.y.value = WORLD_UNITS(-2049);
            player->position.components.z.value = WORLD_UNITS(2752);
            player->rotation.heading = 0;
            player->flags &= ~ENTITY_VISIBLE;
            scene->phase = 1;
        case 1:
            result = TryEnterPlayerEventState();
            if (result == 0) {
                EVENT_START_STEP(scene, 1);
                RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
            }
            break;
    }
}

/* 0x800E74F4 */
void Stage46Event31_StartAndPlayVoice(EventScene *scene)
{
    Player *player = &g_player;
    int result;
    switch (scene->phase) {
        case 0:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            BeginEventSceneTimeline(g_stage46Event31CameraScript, g_stage46Event31Timeline);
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
            ZeroWordRange(&scene->actorTimeData.data.words[0], &scene->actorTimeData.data.words[3]);
            QueueVoiceClipSeek(0xd);
            AdvanceEventSceneTimeline();
            scene->phase = 1;
        case 1:
            result = TryEnterPlayerEventState();
            if (result == 0) {
                RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
                scene->phase++;
                return;
            }
            break;
        case 2:
            QueueDiscVoiceClip(0xd);
            scene->phase++;
            return;
        case 3:
            result = IsCurrentStreamPlaying();
            if (result != 0) {
                scene->actorTimeData.data.voiceScene.voiceStarted = 1;
                scene->flags &= ~EVENT_SKIP_LOCKED;
                EVENT_START_STEP(scene, 1);
                StartScreenFade(FADE_IN_FROM_BLACK, 0);
            }
    }
}

/* 0x800E7BFC */
void Stage46Event3C_StartAndPlayVoice(EventScene *scene)
{
    Player *player = &g_player;
    int result;
    switch (scene->phase) {
        case 0:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            BeginEventSceneTimeline(g_stage46Event3CCameraScript, g_stage46Event3CTimeline);
            ResetSceneViewState();
            scene->flags |= EVENT_SKIP_LOCKED;
            PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
            PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
            PLAYER_DATA(player)->scene.eyesHeld = 0;
            PLAYER_DATA(player)->scene.mouthHeld = 0;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = WORLD_UNITS(256);
            player->position.components.y.value = 0;
            player->position.components.z.value = WORLD_UNITS(-176);
            player->rotation.heading = 0;
            player->flags &= ~ENTITY_VISIBLE;
            ZeroWordRange(&scene->actorTimeData.data.words[0], &scene->actorTimeData.data.words[3]);
            AdvanceEventSceneTimeline();
            PlaySoundAlways(MUSIC_DEFENSE_PLATFORM);
            QueueVoiceClipSeek(1);
            scene->phase++;
        case 1:
            result = TryEnterPlayerEventState();
            if (result == 0) {
                RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
                scene->phase++;
                return;
            }
            break;
        case 2:
            QueueDiscVoiceClip(1);
            scene->phase++;
            return;
        case 3:
            result = IsCurrentStreamPlaying();
            if (result != 0) {
                scene->actorTimeData.data.stage46Event3C.voiceStarted = 1;
                scene->flags &= ~EVENT_SKIP_LOCKED;
                EVENT_START_STEP(scene, 1);
            }
    }
}

/* 0x800FBAC4 */
void NinoEvent37_FireBusterAndChangeArea(EventScene *scene)
{
    Player *player = &g_player;
    AreaTransition *transition = &g_areaTransition;
    Unit *unit;
    short armToHand[3];
    switch (scene->cuePhase) {
        case 0:
            player->flags |= ENTITY_VISIBLE;
            player->rotation.heading = 3584;
            RequestPlayerAnimation(0x81, 0, PLAYER_ANIMATION_RESTART);
            scene->cuePhase++;
        case 1:
            if (player->animationFrame == 0 && (unit = CreateStageUnit()) != 0) {
                unit->flags = 3;
                unit->type = 5;
                unit->variant = 0;
                armToHand[0] = ((player->partPositions[7].x - player->partPositions[6].x) * 5) >> (g_mapScaleShift + 1);
                armToHand[1] = ((player->partPositions[7].y - player->partPositions[6].y) * 5) >> (g_mapScaleShift + 1);
                armToHand[2] = ((player->partPositions[7].z - player->partPositions[6].z) * 5) >> (g_mapScaleShift + 1);
                unit->position.x = (player->partPositions[6].x >> g_mapScaleShift) + armToHand[0];
                unit->position.y = (player->partPositions[6].y >> g_mapScaleShift) + armToHand[1];
                unit->position.z = (player->partPositions[6].z >> g_mapScaleShift) + armToHand[2];
                unit->spawn.values.spawnValue = 0x80;
                PlaySoundAtShortPosition(SOUND_BUSTER_SHOT, &unit->position.x);
            }
            break;
    }
    if (scene->cueTime == 349) {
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
        EVENT_RESET_CUE_PHASES(scene);
        scene->flags |= EVENT_SKIP_LOCKED;
    }
}

/* 0x800F41F0 */
void SaulKadaRuinsEvent2D_HopAsideFromWojigairon(EventScene *scene)
{
    Player *player = &g_player;
    int result;
    switch (scene->cueTime) {
        case 10:
            g_eventController.held = (uint16_t)(player->jumpButton | player->turnLeftButton | player->stepLeftButton);
            player->rotation.heading = 2304;
            g_eventController.pressed = g_eventController.held;
            break;
        case 12:
            g_eventController.held = 0;
            g_eventController.pressed = 0;
            break;
        case 77:
            scene->entitiesData.actors[0]->phase = 2;
            break;
        case 155:
            scene->entitiesData.actors[0]->phase = 4;
    }
    if (scene->cueTime > 29 && scene->cueTime < 34) {
        player->rotation.heading = (player->rotation.heading + 256) & ANGLE_MASK;
    }
    if (scene->cueTime > 38 && scene->cueSubPhase == 0) {
        result = TryEnterPlayerEventState();
        if (result == 0) {
            scene->cueSubPhase = 1;
        }
    } else if (scene->cueSubPhase != 0) {
        if (scene->cueSubPhase == 1) {
            RequestPlayerAnimation(4, 0, PLAYER_ANIMATION_RESTART);
            scene->cueSubPhase = 2;
        } else if ((signed char)player->animationPose == 1) {
            player->holdAnimation = 1;
        }
    }
    if ((signed char)scene->entitiesData.actors[0]->spawn.settings.spawnSetting != 0) {
        AdvanceEventSceneCue(1);
    }
}

/* 0x800FC694 */
void NinoEvent3A_RaisePlayerAndChangeArea(EventScene *scene)
{
    Player *player = &g_player;
    AreaTransition *transition = &g_areaTransition;
    if ((scene->cuePhase == 0) && (transition->state == 0)) {
        SetMapPieceState(g_mapCells[g_mapCellCountX * (64 - g_mapCellMinZ) + (64 - g_mapCellMinX)].attribute, 1);
        SetMapPieceState(g_mapCells[g_mapCellCountX * (64 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute, 1);
        SetMapPieceState(g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (64 - g_mapCellMinX)].attribute, 1);
        SetMapPieceState(g_mapCells[g_mapCellCountX * (63 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute, 1);
        scene->cuePhase = 1;
    }
    switch (scene->cueTime) {
        case 199:
            transition->state = -1;
            transition->placement = 0;
            transition->doorId = 0;
            transition->doorParam = 0;
            transition->stage = 0x18;
            transition->area = 5;
            transition->posX = 32;
            transition->posY = -3424;
            transition->posZ = 308;
            transition->angle = 3072;
            transition->fadeIn = 0xff;
            transition->fadeOut = 0xff;
            break;
    }
    player->position.components.y.value -= WORLD_UNITS(4);
    if (player->position.components.y.value < WORLD_UNITS(-3424)) {
        player->position.components.y.value = WORLD_UNITS(-3424);
    }
    RequestPlayerAnimation(0x85, 0, PLAYER_ANIMATION_RESTART);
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

/* 0x800F2430 */
EventStep g_stage46Event31Timeline[5] = {
    EVENT_STEP(0, 0, 150, Stage46Event31_StandThenChangeToArea1),
    EVENT_STEP(0, 1, 278, Stage46Event31_ChangeToArea2),
    EVENT_STEP(0, 2, 180, Stage46Event31_LaunchMissilesThenChangeToArea1),
    EVENT_STEP(0, 3, 250, Stage46Event31_DefenseGunsFireAndFadeOut),
    EVENT_END,
};

/* JP 0x80101B50; US 0x80102310 */
EventStep g_ninoEvent32Timeline[5] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, NinoEvent32_SwapModelsAndStartVoice),
    EVENT_STEP(0, 1, 90, NinoEvent32_UnlockSkip),
    EVENT_STEP(0, 2, 75, NinoEvent32_ChangeArea),
    EVENT_STEP(0, 3, 595, NinoEvent32_FadeOut),
    EVENT_END,
};

/* JP 0x800FC5AC; US 0x800FC8C8 */
EventStep g_mandaEvent1CTimeline[13] = {
    EVENT_STEP(0, 0, 96, MandaEvent1C_PlacePlayerAndSpawnJagdKrabbe),
    EVENT_STEP(0, 1, 180, MandaEvent1C_PlayerTurnsAndRunsOff),
    EVENT_STEP(0, 2, 375, MandaEvent1C_WalkInAndTalk),
    EVENT_STEP(0, 3, 495, MandaEvent1C_PlayerSpeaksThenListens),
    EVENT_STEP(0, 4, 171, MandaEvent1C_DoNothing),
    EVENT_STEP(0, 5, 183, MandaEvent1C_DoNothing2),
    EVENT_STEP(0, 6, 90, MandaEvent1C_DoNothing3),
    EVENT_STEP(0, 7, 562, MandaEvent1C_DoNothing4),
    EVENT_STEP(0, 8, 210, MandaEvent1C_ListenThenPlayerSpeaks),
    EVENT_STEP(0, 9, EVENT_UNTIL_TOLD, MandaEvent1C_TronAndTeiselSpeak),
    EVENT_STEP(0, 10, 225, MandaEvent1C_PlaceActorAndTurnPlayer),
    EVENT_STEP(0, 11, 150, MandaEvent1C_HoldPlayerFace),
    EVENT_END,
};

/* 0x800FE3B4 */
void CalbaniaEvent20_StartAndPlayVoice(EventScene *scene)
{
    Player *player;
    FaceMotion *track;
    uint8_t sceneFlags;
    int result;
    switch (scene->phase) {
        case 0:
            BeginEventSceneTimeline(g_calbaniaEvent20CameraScript, g_calbaniaEvent20Timeline);
            ResetSceneViewState();
            ControlEntityPools(POOLS_SPAWNED_UNITS | POOLS_SPAWNED_MODELS | POOLS_OBJECTS | POOLS_SPAWNED_ACTORS |
                                   POOLS_AREA_ACTORS,
                               POOLS_REMOVE);
            result = IsGameFlagSet(FLAG_CALBANIA_BASE_FRONT_DAH_ARRIVED_FIRST);
            if (result == 0) {
                SpawnEventEntity(&g_calbaniaEvent20FirstPair[0]);
                SpawnEventEntity(&g_calbaniaEvent20FirstPair[1]);
            } else {
                SpawnEventEntity(&g_calbaniaEvent20SecondPair[0]);
                SpawnEventEntity(&g_calbaniaEvent20SecondPair[1]);
            }
            ZeroWordRange(&scene->actorTimeData.actor.actorTime, &scene->actorTimeData.data.words[3]);
            scene->phase = 1;
            scene->actorTimeData.actor.actorPart = 0;
            scene->actorTimeData.data.calbania20.riseStep = 0;
            player = &g_player;
            player->previousTurnQuarter = 0;
            player->turnQuarter = 0;
            PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
            PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.parts.units = 5360;
            player->position.components.y.parts.units = -512;
            player->position.components.z.parts.units = -48;
            PLAYER_DATA(player)->rotation.words.pitchAndHeading = 0;
            PLAYER_DATA(player)->rotation.words.rollAndMoveHeading = 0;
            FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 1638, 0);
            scene->flags |= EVENT_SKIP_LOCKED;
            AdvanceEventSceneTimeline();
        case 1:
            result = TryEnterPlayerEventState();
            if (result == 0) {
                track = &scene->playerFace;
                InitializeDualMotionTrack(track, g_calbaniaEvent20PlayerEyeAnimations,
                                          g_calbaniaEvent20PlayerMouthAnimations);
                SetEyeAnimation(track, 0, 0);
                SetMouthAnimation(track, 0, 0);
                scene->phase++;
            }
            break;
        case 2:
            PlayVoiceClip(7);
            scene->phase++;
            break;
        case 3:
            result = IsCurrentStreamPlaying();
            if (result != 0) {
                sceneFlags = scene->flags;
                EVENT_START_STEP(scene, 1);
                scene->flags = sceneFlags & ~EVENT_SKIP_LOCKED;
            }
    }
    RequestPlayerAnimation(0x89, 0, PLAYER_ANIMATION_RESTART);
}

/* 0x800FDBF0 */
void CalbaniaEvent1F_StartAndPlayVoice(EventScene *scene)
{
    Player *player;
    FaceMotion *track;
    uint8_t sceneFlags;
    int result;
    switch (scene->phase) {
        case 0:
            BeginEventSceneTimeline(g_calbaniaEvent1FCameraScript, g_calbaniaEvent1FTimeline);
            ResetSceneViewState();
            ControlEntityPools(POOLS_SPAWNED_UNITS | POOLS_SPAWNED_MODELS | POOLS_OBJECTS | POOLS_SPAWNED_ACTORS |
                                   POOLS_AREA_ACTORS,
                               POOLS_TOGGLE_DRAW | POOLS_TOGGLE_UPDATE);
            result = IsGameFlagSet(FLAG_CALBANIA_BASE_FRONT_DAH_ARRIVED_FIRST);
            if (result == 0) {
                SpawnEventEntity(&g_calbaniaEvent1FFirstPair[0]);
                SpawnEventEntity(&g_calbaniaEvent1FFirstPair[1]);
            } else {
                SpawnEventEntity(&g_calbaniaEvent1FSecondPair[0]);
                SpawnEventEntity(&g_calbaniaEvent1FSecondPair[1]);
            }
            ZeroWordRange(&scene->actorTimeData.actor.actorTime, &scene->actorTimeData.data.words[3]);
            scene->phase = 1;
            player = &g_player;
            player->previousTurnQuarter = 0;
            player->turnQuarter = 0;
            PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
            PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.parts.units = 5329;
            player->position.components.y.parts.units = -512;
            player->position.components.z.parts.units = 160;
            PLAYER_DATA(player)->rotation.words.pitchAndHeading = 0;
            PLAYER_DATA(player)->rotation.words.rollAndMoveHeading = 0;
            FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 273, 0);
            AdvanceEventSceneTimeline();
            scene->flags |= EVENT_SKIP_LOCKED;
        case 1:
            result = TryEnterPlayerEventState();
            if (result == 0) {
                track = &scene->playerFace;
                InitializeDualMotionTrack(track, g_calbaniaEvent1FPlayerEyeAnimations,
                                          g_calbaniaEvent1FPlayerMouthAnimations);
                SetEyeAnimation(track, 0, 0);
                SetMouthAnimation(track, 0, 0);
                scene->phase++;
            }
            break;
        case 2:
            PlayVoiceClip(6);
            scene->phase++;
            break;
        case 3:
            result = IsCurrentStreamPlaying();
            if (result != 0) {
                sceneFlags = scene->flags;
                EVENT_START_STEP(scene, 1);
                scene->flags = sceneFlags & ~EVENT_SKIP_LOCKED;
            }
    }
    RequestPlayerAnimation(0x86, 0, PLAYER_ANIMATION_RESTART);
}
