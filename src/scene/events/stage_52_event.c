#include "angles.h"
#include "area_transition.h"
#include "audio_listener.h"
#include "dialogue_event.h"
#include "drache_ships.h"
#include "draw_env.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_bin_functions.h"
#include "game_bin_gameplay.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "game_player_animation.h"
#include "game_player_status.h"
#include "gpu_primitives.h"
#include "item_ids.h"
#include "items.h"
#include "long_vector_views.h"
#include "main_disc.h"
#include "main_state_words.h"
#include "main_video_task.h"
#include "menu_data.h"
#include "message_functions.h"
#include "message_ids.h"
#include "minimap_runtime_state.h"
#include "packet_tags.h"
#include "player.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "sera.h"
#include "ps1_libgpu.h"
#include "stage52_event_spawns.h"
#include "stage52_scene_steps.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "townsperson.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"

/* 0x800F0D54 */
void Stage52EventCue5(EventScene *scene)
{
    Player *player = &g_player;
    EntityBody *actor;
    switch (scene->cuePhase) {
        case 0:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            g_modelBufferIndex ^= 1;
            SelectActorRenderBuffer();
            player->flags |= ENTITY_VISIBLE;
            RequestPlayerAnimation(0x89, 13, PLAYER_ANIMATION_RESTART);
            HoldPlayerEyes(&scene->playerFace, 29);
            HoldPlayerMouth(&scene->playerFace, 20);
            StartScreenFade(FADE_IN_FROM_BLACK, 0);
            scene->flags &= ~EVENT_SKIP_LOCKED;
            scene->cuePhase++;
        case 1:
            switch (scene->cueTime) {
                case 1860:
                    RequestPlayerAnimation(0x8b, 0, PLAYER_ANIMATION_RESTART);
                    return;
                case 2290:
                    RequestPlayerAnimation(0x8a, 0, PLAYER_ANIMATION_RESTART);
                    HoldPlayerEyes(&scene->playerFace, 29);
                    HoldPlayerMouth(&scene->playerFace, 23);
                    actor = scene->entitiesData.bodies[12];
                    FIObjectPlaced(actor); /* frame interpolation */
                    actor->position.components.x.parts.units = -32;
                    actor->position.components.y.parts.units = 0;
                    actor->position.components.z.parts.units = -16;
                    actor->rotation.heading = ANGLE_270;
                    actor = scene->entitiesData.bodies[13];
                    FIObjectPlaced(actor); /* frame interpolation */
                    actor->position.components.x.parts.units = -24;
                    actor->position.components.y.parts.units = 0;
                    actor->position.components.z.parts.units = 160;
                    actor->rotation.heading = 3712;
                    return;
                case 2300:
                case 2590:
                case 2930:
                    SetEyeAnimation(&scene->playerFace, 2, 0);
                    break;
                case 3220:
                    SetEyeAnimation(&scene->playerFace, 3, 0);
                    HoldPlayerMouth(&scene->playerFace, 24);
                    return;
                case 3280:
                    StartScreenFade(FADE_OUT_TO_BLACK, 0);
                    scene->flags |= EVENT_SKIP_LOCKED;
                    scene->cuePhase++;
                    return;
            }
            break;
        case 2:
            if (g_screenFadeDirection != 0) {
                return;
            }
            EVENT_RESET_CUE_PHASES(scene);
            AdvanceEventSceneCue(1);
            return;
    }
}

/* 0x800F0FC4 */
void Stage52EventCopyVramRect(EventScene *scene)
{
    DrawBuffer *drawBuffer;
    uint32_t *packet;
    ScreenRect rect;
    drawBuffer = g_currentDrawBuffer;
    switch (scene->actorTimeData.data.stage52.vramCopyState) {
        case 0:
            scene->actorTimeData.data.stage52.vramCopyState = 1;
            scene->actorTimeData.data.stage52.vramCopyRow = 64;
            packet = g_nextPacket;
            rect.x = 1792;
            rect.y = scene->actorTimeData.data.stage52.vramCopyRow + 256;
            rect.w = 64;
            rect.h = 128;
            g_nextPacket = packet + 6;
            SetDrawMove((DR_MOVE *)packet, (RECT *)&rect, 1600, 256);
            *packet = PACKET_TAG(PACKET_AT(drawBuffer->orderingTable[7] & 0xffffff), 5);
            drawBuffer->orderingTable[7] = PACKET_ADDRESS(packet);
            break;
        case 1:
            break;
        case 2:
            if (scene->actorTimeData.data.stage52.vramCopyRow <= 128) {
                FIScrolledCopy(scene, 0x700, 0x100, 0x640, 0x100, 0x40, 0x80, scene->actorTimeData.data.bytes[7], 0, 0x100); /* frame interpolation */
                packet = g_nextPacket;
                rect.x = 1792;
                rect.y = scene->actorTimeData.data.stage52.vramCopyRow + 256;
                rect.w = 64;
                rect.h = 128;
                g_nextPacket = packet + 6;
                SetDrawMove((DR_MOVE *)packet, (RECT *)&rect, 1600, 256);
                *packet = PACKET_TAG(PACKET_AT(drawBuffer->orderingTable[7] & 0xffffff), 5);
                drawBuffer->orderingTable[7] = PACKET_ADDRESS(packet);
                scene->actorTimeData.data.stage52.vramCopyRow++;
                return;
            }
            scene->actorTimeData.data.stage52.vramCopyState = 3;
            break;
    }
}

/* 0x800EFB90 */
void Stage52Event_RestoreRandomSeedAndFinish(EventScene *scene)
{
    Player *player = &g_player;
    AreaTransition *transition = &g_areaTransition;
    uint32_t random;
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
            if (IsCurrentStreamStopped() != 0) {
                scene->phase++;
                transition->state = 2;
                transition->placement = 0;
                transition->doorId = 0;
                transition->doorParam = 0;
                transition->stage = 4;
                transition->area = 0;
                transition->posX = 264;
                transition->posY = -1;
                transition->posZ = 320;
                transition->angle = 0;
                transition->fadeIn = 0xff;
                transition->fadeOut = 2;
            }
            break;
        case 2:
            if (g_areaTransition.state != 0) {
                return;
            }
            ReleasePlayerFromEvent();
            RestoreSceneControlLock();
            player->airborne = 0;
            player->flags |= ENTITY_VISIBLE;
            player->handMesh = 0;
            player->otherHandMesh = 0;
            random = scene->actorTimeData.data.stage52.savedSeed;
            g_randomSeed = NEXT_RANDOM_SEED2(random);
            IncrementSceneCommandCounter();
            /* -1 clears the pending voice clip seek. */
            SetPendingVoiceClipSeek(-1);
            FinishEventScene();
            return;
    }
}

/* 0x800EF938 */
void Stage52Event_FixRandomSeedAndStart(EventScene *scene)
{
    Player *player = &g_player;
    void *track;
    switch (scene->phase) {
        case 0:
            ResetSceneViewState();
            player->flags &= ~ENTITY_VISIBLE;
            scene->phase++;
        case 1:
            if (TryEnterPlayerEventState() == 0) {
                track = &scene->playerFace;
                FIObjectPlaced(&g_player); /* frame interpolation */
                player->position.components.x.value = 0;
                player->position.components.y.value = 0;
                player->position.components.z.value = 0;
                player->rotation.heading = 0;
                PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
                PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
                InitializeDualMotionTrack(track, g_stage52EventPlayerEyeAnimations,
                                          g_stage52EventPlayerMouthAnimations);
                HoldPlayerEyes(track, 20);
                HoldPlayerMouth(track, 20);
                RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
                player->handMesh = 1;
                player->otherHandMesh = 2;
                scene->phase++;
                return;
            }
            break;
        case 2:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
                QueueVoiceClipSeek(5);
                scene->phase++;
                return;
            }
            break;
        case 3:
            if ((g_discRequestFlags & DISC_SEEKING) == 0) {
                QueueDiscVoiceClip(5);
                scene->phase++;
                return;
            }
            break;
        case 4:
            if (IsCurrentStreamPlaying() != 0) {
                BeginEventSceneTimeline(g_stage52EventCameraScript, g_stage52EventTimeline);
                NEXT_RANDOM2();
                scene->actorTimeData.data.stage52.savedSeed = g_randomSeed;
                /* A fixed seed makes the scene play the same every time. */
                g_randomSeed = 0x873ca9e6;
                EVENT_START_STEP(scene, 1);
            }
    }
}

/* 0x800EFD48 */
void Stage52EventCue0(EventScene *scene)
{
    AreaTransition *transition;
    switch (scene->cuePhase) {
        case 0:
            StartScreenFade(FADE_IN_FROM_BLACK, 0);
            SpawnEventEntity(g_stage52EventScreenWave);
            scene->entitiesData.headers[18]->spawn.settings.spawnSetting4 = 7;
            scene->cuePhase++;
        case 1:
            switch (scene->cueTime) {
                case 16:
                case 24:
                case 32:
                case 40:
                case 48:
                case 56:
                    scene->entitiesData.headers[18]->spawn.settings.spawnSetting4--;
                    return;
                case 64:
                    RemoveEventEntity(g_stage52EventScreenWave);
                    return;
                case 440:
                    StartScreenFade(FADE_OUT_TO_BLACK, 0);
                    scene->flags |= EVENT_SKIP_LOCKED;
                    return;
                case 456:
                    OpenMessageBox(0, DIALOGUE_TEXT_TABLE, MESSAGE_STAGE_52_YOU_UNDERSTAND_MOTHER);
                    return;
                case 580:
                    ResetMessageBox(0, 1);
                    StartScreenFade(FADE_IN_FROM_BLACK, 0);
                    return;
                case 596:
                    scene->flags &= ~EVENT_SKIP_LOCKED;
                    return;
                case 860:
                    SpawnEventEntity(g_stage52EventScreenWave);
                    scene->entitiesData.headers[18]->spawn.settings.spawnSetting4 = 1;
                    return;
                case 876:
                case 892:
                case 908:
                case 924:
                case 940:
                case 956:
                    scene->entitiesData.headers[18]->spawn.settings.spawnSetting4++;
                    return;
                case 512: /* Any number from 457 to 579 compiles the same here. */
                case 980:
                    break;
                case 1230:
                    StartScreenFade(FADE_OUT_TO_BLACK, 0);
                    scene->flags |= EVENT_SKIP_LOCKED;
                    scene->cuePhase++;
                    break;
            }
            break;
        case 2:
            if (g_screenFadeDirection == 0) {
                RemoveEventEntity(g_stage52EventScreenWave);
                g_areaTransition.state = -1;
                transition = &g_areaTransition;
                transition->placement = 0;
                transition->doorId = 0;
                transition->doorParam = 0;
                transition->stage = 0x52;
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
}

/* 0x800F0074 */
void Stage52EventCue1(EventScene *scene)
{
    Player *player = &g_player;
    AreaTransition *transition;
    switch (scene->cuePhase) {
        case 0:
            ControlEntityPools(0xefe, POOLS_REMOVE);
            StartScreenFade(FADE_IN_FROM_BLACK, 0);
            SpawnEventEntity(g_stage52EventScreenWave);
            scene->entitiesData.headers[18]->spawn.settings.spawnSetting4 = 7;
            scene->flags &= ~EVENT_SKIP_LOCKED;
            scene->cuePhase++;
        case 1:
            switch (scene->cueTime) {
                case 16:
                case 24:
                case 32:
                case 40:
                case 48:
                case 56:
                    scene->entitiesData.headers[18]->spawn.settings.spawnSetting4--;
                    break;
                case 64:
                    RemoveEventEntity(g_stage52EventScreenWave);
                    break;
                case 500:
                    scene->actorTimeData.data.stage52.vramCopyState = 2;
                    break;
                case 650:
                case 768: /* Any number from 652 to 2699 compiles the same here. */
                    break;
                case 2700:
                    SpawnEventEntity(g_stage52EventScreenWave);
                    scene->entitiesData.headers[18]->spawn.settings.spawnSetting4 = 1;
                    break;
                case 2716:
                case 2732:
                case 2748:
                case 2764:
                case 2780:
                case 2796:
                    scene->entitiesData.headers[18]->spawn.settings.spawnSetting4++;
                    break;
                case 2816:
                    StartScreenFade(FADE_OUT_TO_BLACK_SLOWER, 0);
                    scene->flags |= EVENT_SKIP_LOCKED;
                    scene->cuePhase++;
                    break;
            }
            break;
        case 2:
            if (g_screenFadeDirection == 0) {
                RemoveEventEntity(g_stage52EventScreenWave);
                player->airborne = 2;
                transition = &g_areaTransition;
                transition->state = -1;
                transition->placement = 0;
                transition->doorId = 0;
                transition->doorParam = 0;
                transition->stage = 0x52;
                transition->area = 2;
                transition->posX = 0;
                transition->posY = -120;
                transition->posZ = 0;
                transition->angle = 0;
                transition->fadeOut = 0xff;
                transition->fadeIn = 0xff;
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
                return;
            }
            break;
    }
    Stage52EventCopyVramRect(scene);
}

/* 0x800F0354 */
void Stage52EventCue2(EventScene *scene)
{
    Player *player = &g_player;
    AreaTransition *transition;
    switch (scene->cuePhase) {
        case 0:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            player->airborne = 2;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = 0;
            player->position.components.y.value = -0x780000;
            player->position.components.z.value = 0;
            player->rotation.heading = 0;
            StartScreenFade(FADE_IN_FROM_BLACK, 0);
            scene->flags &= ~EVENT_SKIP_LOCKED;
            scene->cuePhase++;
        case 1:
            switch (scene->cueTime) {
                case 220:
                    SpawnEventEntity(&g_stage52EventPlayerGlows[0]);
                    SpawnEventEntity(&g_stage52EventPlayerGlows[1]);
                    player->flags |= ENTITY_VISIBLE;
                    RequestPlayerAnimation(0x80, 0, PLAYER_ANIMATION_RESTART);
                    HoldPlayerEyes(&scene->playerFace, 20);
                    HoldPlayerMouth(&scene->playerFace, 20);
                    return;
                case 230:
                    RequestPlayerAnimation(0x81, 0, PLAYER_ANIMATION_RESTART);
                    return;
                case 280:
                    RequestPlayerAnimation(0x82, 0, PLAYER_ANIMATION_RESTART);
                    return;
                case 512: /* Any number from 472 to 789 compiles the same here. */
                case 470:
                    break;
                case 790:
                    player->flags &= ~ENTITY_VISIBLE;
                    return;
                case 1050:
                    StartScreenFade(FADE_OUT_TO_BLACK_SLOWER, 0);
                    scene->flags |= EVENT_SKIP_LOCKED;
                    break;
                case 1260:
                    scene->cuePhase++;
                    return;
            }
            break;
        case 2:
            if (g_screenFadeDirection != 0) {
                return;
            }
            transition = &g_areaTransition;
            transition->state = -1;
            transition->placement = 0;
            transition->doorId = 0;
            transition->doorParam = 0;
            transition->stage = 0x52;
            transition->area = 3;
            transition->posX = 0;
            transition->posY = 0;
            transition->posZ = 0;
            transition->angle = 0;
            transition->fadeOut = 0xff;
            transition->fadeIn = 0xff;
            EVENT_RESET_CUE_PHASES(scene);
            AdvanceEventSceneCue(1);
            return;
    }
}

/* 0x800F059C */
void Stage52EventCue3(EventScene *scene)
{
    Player *player = &g_player;
    AreaTransition *transition;
    EntityBody *actor;
    switch (scene->cuePhase) {
        case 0:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            player->flags &= ~ENTITY_VISIBLE;
            StartScreenFade(FADE_IN_FROM_BLACK, 0);
            SpawnEventEntity(g_stage52EventScreenWave);
            scene->entitiesData.headers[18]->spawn.settings.spawnSetting4 = 7;
            scene->flags &= ~EVENT_SKIP_LOCKED;
            scene->cuePhase++;
        case 1:
            switch (scene->cueTime) {
                case 16:
                case 24:
                case 32:
                case 40:
                case 48:
                case 56:
                    scene->entitiesData.headers[18]->spawn.settings.spawnSetting4--;
                    return;
                case 64:
                    RemoveEventEntity(g_stage52EventScreenWave);
                    return;
                case 620:
                    actor = scene->entitiesData.bodies[4];
                    FIObjectPlaced(actor); /* frame interpolation */
                    actor->position.components.x.parts.units = 1280;
                    actor->position.components.y.parts.units = -183;
                    actor->position.components.z.parts.units = 1280;
                    actor->rotation.heading = ANGLE_180;
                    return;
                case 2280:
                    SpawnEventEntity(g_stage52EventScreenWave);
                    scene->entitiesData.headers[18]->spawn.settings.spawnSetting4 = 1;
                    return;
                case 2296:
                case 2312:
                case 2328:
                case 2344:
                case 2360:
                case 2376:
                    scene->entitiesData.headers[18]->spawn.settings.spawnSetting4++;
                    return;
                case 2400:
                    StartScreenFade(FADE_OUT_TO_BLACK_SLOWER, 0);
                    scene->flags |= EVENT_SKIP_LOCKED;
                    scene->cuePhase++;
                    return;
            }
            return;
        case 2:
            if (g_screenFadeDirection == 0) {
                RemoveEventEntity(g_stage52EventScreenWave);
                g_areaTransition.state = -1;
                transition = &g_areaTransition;
                transition->placement = 0;
                transition->doorId = 0;
                transition->doorParam = 0;
                transition->stage = 0x52;
                transition->area = 2;
                transition->posX = 128;
                transition->posY = -120;
                transition->posZ = 220;
                transition->angle = 0;
                transition->fadeOut = 0xff;
                transition->fadeIn = 0xff;
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
            }
            return;
    }
}

/* 0x800F0894 */
void Stage52EventCue4(EventScene *scene)
{
    Player *player = &g_player;
    AreaTransition *transition;
    switch (scene->cuePhase) {
        case 0:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            RequestPlayerAnimation(0x83, 0, PLAYER_ANIMATION_RESTART);
            SpawnEventEntity(&g_stage52EventPlayerGlows[0]);
            SpawnEventEntity(&g_stage52EventPlayerGlows[1]);
            player->flags |= ENTITY_VISIBLE;
            player->airborne = 2;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = WORLD_UNITS(128);
            player->position.components.y.value = WORLD_UNITS(-120);
            player->position.components.z.value = WORLD_UNITS(220);
            player->rotation.heading = 0;
            scene->actorTimeData.data.stage52.playerSpeed = 0;
            StartScreenFade(FADE_IN_FROM_BLACK, 0);
            scene->flags &= ~EVENT_SKIP_LOCKED;
            scene->cuePhase++;
        case 1:
            switch (scene->cueTime) {
                case 120:
                    SetEyeAnimation(&scene->playerFace, 0, 0);
                    SetMouthAnimation(&scene->playerFace, 0, 0);
                    break;
                case 390:
                    SpawnEventEntity(g_stage52EventPulsingGlowDisk);
                    break;
                case 1120:
                    RequestPlayerAnimation(0x84, 0, PLAYER_ANIMATION_RESTART);
                    HoldPlayerEyes(&scene->playerFace, 27);
                    HoldPlayerMouth(&scene->playerFace, 20);
                    player->airborne = 0;
                    FIObjectPlaced(&g_player); /* frame interpolation */
                    player->position.components.x.value = WORLD_UNITS(128);
                    player->position.components.y.value = 0;
                    player->position.components.z.value = WORLD_UNITS(220);
                    player->rotation.heading = 0;
                    scene->entitiesData.headers[14]->subPhase = 1;
                    scene->entitiesData.headers[15]->subPhase = 1;
                    SpawnEventEntity(g_stage52EventGlowOnEntity);
                    scene->entitiesData.headers[7]->subPhase = 1;
                    break;
                case 1220:
                    RequestPlayerAnimation(0x85, 0, PLAYER_ANIMATION_RESTART);
                    scene->actorTimeData.data.stage52.playerSpeed = -24;
                    break;
                case 1227:
                    scene->actorTimeData.data.stage52.playerSpeed = -32;
                    break;
                case 1260:
                    SpawnEventEntity(g_stage52EventTrailingRibbon);
                    break;
                case 1266:
                    FIObjectPlaced(&g_player); /* frame interpolation */
                    player->position.components.z.value = WORLD_UNITS(128);
                    scene->actorTimeData.data.stage52.playerSpeed = 0;
                    break;
                case 1224:
                    scene->entitiesData.headers[7]->subPhase = 1;
                    break;
                case 1275:
                    RequestPlayerAnimation(0x86, 0, PLAYER_ANIMATION_RESTART);
                    break;
                case 1420:
                    RequestPlayerAnimation(0x87, 0, PLAYER_ANIMATION_RESTART);
                    break;
                case 1460:
                    SetMouthAnimation(&scene->playerFace, 1, 0);
                    break;
                case 1500:
                    SetEyeAnimation(&scene->playerFace, 1, 0);
                    break;
                case 1520:
                    scene->entitiesData.headers[8]->subPhase = 1;
                    break;
                case 1600:
                    RequestPlayerAnimation(0x88, 0, PLAYER_ANIMATION_RESTART);
                    break;
                case 1860:
                    RequestPlayerAnimation(0x89, 0, PLAYER_ANIMATION_RESTART);
                    break;
                case 2100:
                case 2380:
                    break;
                case 3820:
                    scene->flags |= EVENT_SKIP_LOCKED;
                    scene->cuePhase++;
                    break;
            }
            break;
        case 2:
            StartScreenFade(FADE_OUT_TO_BLACK, 0);
            if (IsCurrentStreamPlaying() != 0) {
                BeginCurrentStreamFade(8);
            }
            scene->cuePhase++;
            break;
        case 3:
            if (IsCurrentStreamStopped() != 0) {
                QueueDiscFile(0x134);
                scene->cuePhase++;
            }
            break;
        case 4:
            if (!(g_discRequestFlags & DISC_REQUESTS_QUEUED)) {
                QueueVoiceClipSeek(0x1a);
                scene->cuePhase++;
            }
            break;
        case 5:
            if (!(g_discRequestFlags & DISC_SEEKING) && g_screenFadeDirection == 0) {
                QueueDiscVoiceClip(0x1a);
                scene->cuePhase++;
            }
            break;
        case 6:
            if (IsCurrentStreamPlaying() != 0) {
                transition = &g_areaTransition;
                g_areaTransition.state = -1;
                transition->placement = 0;
                transition->doorId = 0;
                transition->doorParam = 0;
                transition->stage = 0x52;
                transition->area = 4;
                transition->posX = 128;
                transition->posY = 0;
                transition->posZ = 128;
                transition->angle = 0;
                transition->fadeOut = 0xff;
                transition->fadeIn = 0xff;
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
            }
            break;
    }
    if (scene->actorTimeData.data.stage52.playerSpeed != 0) {
        MoveEntityLocal((EntityBody *)player, 0, 0, scene->actorTimeData.data.stage52.playerSpeed);
    }
}
