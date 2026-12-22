#include "angles.h"
#include "area_transition.h"
#include "camera.h"
#include "controller.h"
#include "draw_env.h"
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
#include "gameplay_state.h"
#include "gpu_primitives.h"
#include "item_ids.h"
#include "items.h"
#include "libgpu.h"
#include "linked_entity_watcher.h"
#include "long_vector_views.h"
#include "main_disc.h"
#include "main_state_words.h"
#include "main_video_task.h"
#include "menu_data.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "minimap_runtime_state.h"
#include "minimap_tiles.h"
#include "packet_tags.h"
#include "player.h"
#include "player_functions.h"
#include "player_struct.h"
#include "player_views.h"
#include "position_spot.h"
#include "random.h"
#include "render_functions.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_event_effects.h"
#include "scene_functions.h"
#include "ps1_libgpu.h"
#include "stage3a_battle_scene.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "townsperson.h"
#include "units.h"
#include "weapon_development_weapon_list.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"

/* 0x800F67F8 */
/* The 4th value holds effect flags, even though this table uses the vector type. */
PaddedShortVector g_stage3AEventSpotOffsets[4] = {
    /* 0 */ { -64, -64, 32, 2 },
    /* 1 */ { -100, -128, -512, 129 },
    /* 2 */ { 96, -64, -512, 138 },
    /* 3 */ { -80, 96, -512, 136 },
};

/* 0x800F67D8 */
/* The fourth halfword carries effect flags. */
PositionSpot g_stage3AEventPart1Cue5SpotOffsets[4] = {
    /* 0 */ { -128, -64, 0, 2 },
    /* 1 */ { -160, -64, -1024, 129 },
    /* 2 */ { 64, -192, -1024, 130 },
    /* 3 */ { -144, 40, -1024, 138 },
};

/* 0x800F30D8 */
void Stage3AEvent_EndSound(EventScene *scene)
{
    if (scene->cuePhase == 0) {
        PlaySound(0x2a3);
        scene->actorTimeData.data.stage3A.soundPlaying = 0;
        scene->flags &= ~EVENT_SKIP_LOCKED;
        scene->cuePhase++;
    }
}

/* 0x800F3FC0 */
void Stage3AEvent_RemoveEntities(EventScene *scene)
{
    if (scene->cueTime == 260) {
        ControlEntityPools(POOLS_SPAWNED_UNITS | POOLS_GROUP1_UNITS | POOLS_AREA_UNITS | POOLS_OBJECTS | POOLS_EFFECTS,
                           POOLS_REMOVE);
    }
}

/* 0x800F47E4 */
void Stage3A_SpawnCannonShell(short *position)
{
    SceneObject *object;
    object = CreateStageObject();
    if (object != 0) {
        object->flags = ENTITY_ACTIVE | ENTITY_VISIBLE;
        object->type = 0x21;
        object->subtype = 0;
        object->variant = 1;
        object->spawn.settings.spawnSetting = 0;
        object->spawn.settings.spawnSetting2 = 0;
        object->spawn.settings.spawnSetting3 = 0;
        object->spawn.settings.spawnSetting4 = 0;
        object->position.components.x.value = position[0] << 16;
        object->position.components.y.value = position[1] << 16;
        object->position.components.z.value = position[2] << 16;
        object->rotation.heading = ANGLE_180;
        object->rotation.roll = 0;
        object->rotation.pitch = 0;
    }
}

/* 0x800F4724 */
void SpawnCutsceneBattleEffectAt(uint16_t *spot, uint8_t setting)
{
    Unit *unit;
    unit = CreateStageUnit();
    if (unit != 0) {
        unit->flags = ENTITY_ACTIVE | ENTITY_VISIBLE;
        unit->type = 0xF;
        unit->position.x = spot[0];
        unit->position.y = spot[1];
        unit->position.z = spot[2];
        if ((((PositionSpot *)spot)->extraData.extra & 0x40) != 0) {
            unit->variant = 6;
        } else {
            unit->variant = 5;
        }
        unit->extra.heading = 2048;
        unit->spawn.settings.spawnSetting = setting;
        unit->spawn.settings.spawnSetting2 = 0x20;
        unit->spawn.settings.spawnSetting3 = (uint8_t)((uint32_t)((PositionSpot *)spot)->extraData.extra >> 7) & 1;
        unit->spawn.settings.spawnSetting4 = ((PositionSpot *)spot)->extraData.extraLow & 0xf;
    }
}

/* 0x800F2F64 */
void Stage3AEvent_StartSoundAndPlayVoice(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            PlaySound(0x2a2);
            scene->actorTimeData.data.stage3A.soundPlaying = 1;
            BeginCurrentStreamFade(8);
            scene->flags |= EVENT_SKIP_LOCKED;
            scene->counter = 0;
            scene->cuePhase++;
            break;
        case 1:
            if (IsCurrentStreamStopped() != 0) {
                QueueDiscFile(0xfc);
                scene->cuePhase++;
            }
            break;
        case 2:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
                QueueVoiceClipSeek(10);
                scene->cuePhase++;
            }
            break;
        case 3:
            if ((g_discRequestFlags & DISC_SEEKING) == 0 && g_drawBufferIndex == 0 && scene->counter >= 120) {
                QueueDiscVoiceClip(10);
                scene->cuePhase++;
            }
            break;
        case 4:
            if (g_drawBufferIndex == 0 && IsCurrentStreamPlaying() != 0) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
                return;
            }
    }
    scene->counter++;
}

/* 0x800F41BC */
void Stage3AEvent_WalkPlayerInAndTalk(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->cuePhase) {
        case 0:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            g_modelBufferIndex ^= 1;
            SelectActorRenderBuffer();
            player->flags |= ENTITY_VISIBLE;
            RequestPlayerAnimation(0x80, 0, PLAYER_ANIMATION_RESTART);
            scene->actorTimeData.data.stage3A.playerSpeed = 0;
            StartScreenFade(FADE_IN_FROM_BLACK_FAST, 0);
            scene->cuePhase++;
            return;
        case 1:
            if (g_screenFadeDirection == 0) {
                scene->flags &= ~EVENT_SKIP_LOCKED;
                scene->cuePhase++;
            }
            return;
        case 2:
            switch (scene->cueTime) {
                case 20:
                    RequestPlayerAnimation(0x81, 0, PLAYER_ANIMATION_RESTART);
                    scene->actorTimeData.data.stage3A.playerSpeed = -40;
                    break;
                case 60:
                    RequestPlayerAnimation(0x82, 0, PLAYER_ANIMATION_RESTART);
                    SetEyeAnimation(&scene->playerFace, 0, 0);
                    scene->actorTimeData.data.stage3A.playerSpeed = 0;
                    break;
                case 90:
                    SetEyeAnimation(&scene->playerFace, 1, 0);
                    RequestPlayerAnimation(0x83, 0, PLAYER_ANIMATION_RESTART);
                    break;
                case 110:
                    SetMouthAnimation(&scene->playerFace, 1, 0);
                    break;
                case 120:
                    HoldPlayerMouth(&scene->playerFace, 23);
                    break;
                case 140:
                    SetMouthAnimation(&scene->playerFace, 1, 0);
                    break;
                case 160:
                    HoldPlayerMouth(&scene->playerFace, 23);
                    break;
                case 170:
                    SetMouthAnimation(&scene->playerFace, 1, 0);
                    break;
                case 210:
                    HoldPlayerMouth(&scene->playerFace, 23);
                    break;
                case 290:
                    SetEyeAnimation(&scene->playerFace, 2, 0);
                    SetMouthAnimation(&scene->playerFace, 1, 0);
                    break;
                case 320:
                    HoldPlayerMouth(&scene->playerFace, 23);
                    break;
                case 450:
                    SetEyeAnimation(&scene->playerFace, 3, 0);
                    break;
                case 550:
                    RequestPlayerAnimation(0x84, 0, PLAYER_ANIMATION_RESTART);
                    break;
                case 560:
                    HoldPlayerEyes(&scene->playerFace, 20);
                    break;
                case 580:
                    StartScreenFade(FADE_OUT_TO_BLACK, 0);
                    scene->flags |= EVENT_SKIP_LOCKED;
                    scene->cuePhase++;
                    break;
            }
            MoveEntityLocal((EntityBody *)player, 0, 0, scene->actorTimeData.data.stage3A.playerSpeed);
            return;
        case 3:
            if (g_screenFadeDirection == 0) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
            }
            return;
    }
}

/* 0x800F2A4C */
void Stage3AEvent_RunSkippableTimeline(EventScene *scene)
{
    void (*cueFunction)(void *scene);
    if (scene->timeline->part != 0xff) {
        cueFunction = scene->timeline->run;
        if (cueFunction != 0) {
            cueFunction(scene);
        }
        if (TrySkipEventScene() != 0 && g_drawBufferIndex != 0) {
            StartScreenFade(FADE_DIM_TO_BLACK, 0);
            EVENT_START_STEP(scene, 2);
        }
    } else {
        EVENT_START_STEP(scene, 2);
    }
    AdvanceEventSceneTimeline();
    AdvanceMotionTrack(&scene->playerFace);
    if (scene->actorTimeData.data.stage3A.layerShown != 0) {
        DrawScrollingTileLayer(scene);
    }
}

/* 0x800F3908 */
void Stage3AEvent_SpawnBattleEffectsAndCannonShells(EventScene *scene)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    int unitSpot;
    int objectSpot;
    objectSpot = 0;
    unitSpot = 0;
    switch (scene->cuePhase) {
        case 0:
            ControlEntityPools(POOLS_OBJECTS, POOLS_REMOVE);
            scene->actorTimeData.data.stage3A.layerShown = 0;
            SpawnCutsceneBattleEffectAt(&g_stage3ACue7CutsceneBattleEffectSpots[0].x, 1);
            Stage3A_SpawnCannonShell((short *)&g_stage3ACue7SulphurBottomCannonShellSpots[0]);
            scene->cuePhase++;
            break;
        case 1:
            switch (scene->cueTime) {
                case 9:
                    unitSpot = 1;
                    break;
                case 15:
                    unitSpot = 2;
                    break;
                case 25:
                    unitSpot = 3;
                    break;
                case 47:
                    unitSpot = 4;
                    break;
                case 53:
                    unitSpot = 5;
                    break;
                case 71:
                    unitSpot = 6;
                    break;
                case 97:
                    unitSpot = 7;
                    break;
                case 8:
                    objectSpot = 1;
                    break;
                case 16:
                    objectSpot = 2;
                    break;
                case 20:
                    objectSpot = 3;
                    break;
                case 28:
                    objectSpot = 4;
                    break;
                case 36:
                    objectSpot = 5;
                    break;
                case 42:
                    objectSpot = 6;
                    break;
                case 54:
                    objectSpot = 7;
                    break;
            }
            break;
    }
    if (unitSpot != 0) {
        SpawnCutsceneBattleEffectAt(&g_stage3ACue7CutsceneBattleEffectSpots[unitSpot].x, 1);
    }
    if (objectSpot != 0) {
        Stage3A_SpawnCannonShell((short *)&g_stage3ACue7SulphurBottomCannonShellSpots[objectSpot]);
    }
}

/* 0x800F287C */
void Stage3AEvent_FixRandomSeedAndStart(EventScene *scene)
{
    Player *player = &g_player;
    void *track;
    switch (scene->phase) {
        case 0:
            BeginEventSceneTimeline(g_stage3AEventCameraScript, g_stage3AEventTimeline);
            ResetSceneViewState();
            player->flags &= ~ENTITY_VISIBLE;
            scene->actorTimeData.data.stage3A.layerStepX = -1;
            *(uint16_t *)&scene->actorTimeData.data.stage3A.layerY = 0;
            *(uint16_t *)&scene->actorTimeData.data.stage3A.layerX = 0;
            scene->actorTimeData.data.stage3A.layerStepY = 1;
            scene->actorTimeData.data.stage3A.layerShown = 1;
            scene->actorTimeData.data.stage3A.voiceFileLoaded = 0;
            scene->actorTimeData.data.stage3A.savedSeed = NEXT_RANDOM2();
            g_randomSeed = 0x873ca9e6;
            AdvanceEventSceneTimeline();
            scene->phase++;
        case 1:
            if (TryEnterPlayerEventState() == 0) {
                track = &scene->playerFace;
                FIObjectPlaced(&g_player); /* frame interpolation */
                player->position.components.x.value = 0;
                player->position.components.y.value = 0;
                player->position.components.z.value = 0;
                PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
                PLAYER_DATA(player)->scene.eyesHeld = 0;
                PLAYER_DATA(player)->scene.mouthHeld = 0;
                InitializeDualMotionTrack(track, g_stage3AEventPlayerEyeAnimations,
                                          g_stage3AEventPlayerMouthAnimations);
                HoldPlayerEyes(track, 20);
                HoldPlayerMouth(track, 20);
                scene->phase++;
            }
            break;
        case 2:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
                QueueVoiceClipSeek(8);
                scene->phase++;
            }
            break;
        case 3:
            if ((g_discRequestFlags & DISC_SEEKING) == 0) {
                QueueDiscVoiceClip(8);
                scene->phase++;
            }
            break;
        case 4:
            if (IsCurrentStreamPlaying() != 0) {
                EVENT_START_STEP(scene, 1);
            }
    }
    DrawScrollingTileLayer(scene);
}

/* 0x800F4530 */
void DrawScrollingTileLayer(EventScene *scene)
{
    uint32_t *orderingTable;
    uint32_t *packet;
    uint32_t *firstTile;
    int i;
    int j;
    short y;

    g_mapOriginX = (scene->actorTimeData.data.stage3A.layerX >> 4 & 0x7f) - 352;
    g_mapOriginY = (*(uint16_t *)&scene->actorTimeData.data.stage3A.layerY >> 4 & 0xff) - 392;
    *(uint16_t *)&scene->actorTimeData.data.stage3A.layerX += scene->actorTimeData.data.stage3A.layerStepX;
    *(uint16_t *)&scene->actorTimeData.data.stage3A.layerY += scene->actorTimeData.data.stage3A.layerStepY;
    orderingTable = &g_currentDrawBuffer->orderingTable[6];
    packet = g_nextPacket;
    SetDrawMode((DR_MODE *)packet, 1, 1, 0x1b, 0);
    firstTile = packet + 3;
    packet[0] = PACKET_TAG(firstTile, 2);
    packet = firstTile;
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 8; j++) {
            g_mapSpriteX = (i << 7) + g_mapOriginX;
            g_mapSpriteY = y = (j << 7) + g_mapOriginY;
            if (g_mapSpriteX >= -128 - g_screenExtraWidth && g_mapSpriteX <= 320 + g_screenExtraWidth && y >= -128 && y <= 240) { /* widescreen */
                packet[1] = GPU_SPRITE_COLOR | 0x808080;
                packet[2] = *(uint32_t *)&g_mapSpriteX;
                packet[3] = ((j & 1) << 7) | 0x7c808000;
                packet[4] = GPU_WH(0x80, 0x80);
                packet[0] = PACKET_TAG(packet + 5, 4);
                packet += 5;
            }
        }
    }
    packet -= 5;
    *packet = PACKET_TAG(PACKET_AT(*orderingTable & 0xffffff), 4);
    *orderingTable = PACKET_ADDRESS(g_nextPacket);
    packet += 5;
    g_nextPacket = packet;
}

/* 0x800F3A74 */
void Stage3AEvent_ExplodeAndGoToArea1(EventScene *scene)
{
    int spotIndex;
    Model *entityModel;
    Unit *entityUnit;
    AreaTransition *transition;
    if (scene->cueTime == 0) {
        EVENT_RESET_CUE_PHASES(scene);
    }
    switch (scene->cuePhase) {
        case 0:
            ControlEntityPools(POOLS_OBJECTS | POOLS_EFFECTS, POOLS_REMOVE);
            scene->cuePhase++;
            break;
        case 1:
            spotIndex = 0;
            switch (scene->cueTime) {
                case 20:
                    scene->flags |= EVENT_SKIP_LOCKED;
                    break;
                case 25:
                    spotIndex = 0x80;
                    break;
                case 30:
                    spotIndex = 0x81;
                    break;
                case 35:
                    spotIndex = 0x82;
                    break;
                case 45:
                    StartScreenFade(FADE_OUT_TO_WHITE_FAST, 0);
                    scene->counter = 0;
                    scene->cuePhase++;
                    break;
            }
            if (spotIndex & 0x80) {
                spotIndex &= ~0x80;
                entityModel = CreateCommonModel();
                if (entityModel != 0) {
                    entityModel->flags = ENTITY_ACTIVE;
                    entityModel->type = 7;
                    entityModel->variant = (g_stage3AExplosionSpots[spotIndex].angle & 0x8000) != 0;
                    entityModel->spawnFlags |= 2;
                    entityModel->position.components.x.parts.units = g_stage3AExplosionSpots[spotIndex].x;
                    entityModel->position.components.y.parts.units = g_stage3AExplosionSpots[spotIndex].y;
                    entityModel->position.components.z.parts.units = g_stage3AExplosionSpots[spotIndex].z;
                    entityModel->spawn.values.spawnValue = g_stage3AExplosionSpots[spotIndex].angle & 0xfff;
                    entityModel->spawn.values.spawnValue2 = 0;
                }
            }
            break;
        case 2:
            switch (scene->cueTime) {
                case 70:
                    StartScreenFade(FADE_IN_FROM_WHITE, 0);
                    break;
                case 90:
                    scene->flags &= ~EVENT_SKIP_LOCKED;
                    break;
                case 220:
                    g_areaTransition.state = -1;
                    transition = &g_areaTransition;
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
                    return;
            }
            if ((scene->counter & 3) == 0 && (entityUnit = CreateStageUnit()) != 0) {
                entityUnit->flags = ENTITY_ACTIVE;
                entityUnit->type = 0xF;
                entityUnit->variant = 10;
                entityUnit->position.x = 320 - (NEXT_RANDOM2() & 0x3f);
                entityUnit->position.y = 64;
                entityUnit->position.z = -3288 - (NEXT_RANDOM2() & 0x3f);
                if (scene->counter & 1) {
                    entityUnit->extra.heading = (scene->counter << 5) & 0x1ff;
                } else {
                    entityUnit->extra.heading = -((scene->counter << 5) & 0x1ff) & 0xfff;
                }
                entityUnit->spawn.settings.spawnSetting = 0;
                entityUnit->spawn.settings.spawnSetting2 = 4;
                entityUnit->spawn.settings.spawnSetting3 = 0;
                entityUnit->spawn.settings.spawnSetting4 = 0;
            }
            if ((rcossin_tbl[(scene->counter << 2) & 0x1ffc] & 0x1f) == 2 && (entityModel = CreateCommonModel()) != 0) {
                entityModel->flags = ENTITY_ACTIVE;
                entityModel->type = 8;
                entityModel->variant = 0;
                entityModel->spawnFlags |= 2;
                entityModel->position.components.x.parts.units = 64 - (NEXT_RANDOM2() & 0x7f);
                entityModel->position.components.y.parts.units = (NEXT_RANDOM2() & 0x7f) + 16;
                entityModel->position.components.z.parts.units = -3536 - (NEXT_RANDOM2() & 0x7f);
                *(uint16_t *)&entityModel->spawn.values.spawnValue =
                    (*(rcossin_tbl + (scene->counter & 0xfff) * 2 + 1) >> 7) + 0x200;
                entityModel->spawn.values.spawnValue2 = (rcossin_tbl[(scene->counter & 0xfff) * 2] >> 10) + 12;
            }
            scene->counter++;
            break;
    }
}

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

/* 0x800F35FC */
void Stage3AEvent_SpawnGeetzAndGoToArea0(EventScene *scene)
{
    AreaTransition *transition;
    EntityBody *actor;
    int spotIndex;
    PaddedShortVector spot;
    switch (scene->cuePhase) {
        case 0:
            switch (scene->cueTime) {
                case 0:
                    ControlEntityPools(POOLS_SPAWNED_UNITS | POOLS_GROUP1_UNITS | POOLS_AREA_UNITS, POOLS_REMOVE);
                    break;
                case 20:
                    SpawnEventEntity(g_stage3AEventGeetz);
                    actor = scene->entitiesData.bodies[8];
                    spot = g_stage3AEventSpotOffsets[0];
                    spot.x += actor != 0 ? actor->position.components.x.parts.units : 0;
                    spot.y += actor != 0 ? actor->position.components.y.parts.units : 0;
                    spot.z += actor != 0 ? actor->position.components.z.parts.units : 0;
                    SpawnCutsceneBattleEffectAt(&spot.x, 3);
                    scene->cuePhase++;
                    break;
            }
            break;
        case 1:
            spotIndex = 0;
            actor = scene->entitiesData.bodies[12];
            switch (scene->cueTime) {
                case 22:
                    spotIndex = 1;
                    break;
                case 26:
                    spotIndex = 2;
                    break;
                case 33:
                    spotIndex = 3;
                    break;
                case 35:
                    RemoveEventEntity(g_stage3AEventGeetz);
                    ControlEntityPools(POOLS_SPAWNED_UNITS | POOLS_GROUP1_UNITS | POOLS_AREA_UNITS, POOLS_REMOVE);
                    scene->actorTimeData.data.stage3A.layerY = 0;
                    scene->actorTimeData.data.stage3A.layerX = 0;
                    scene->actorTimeData.data.stage3A.layerStepY = 0;
                    scene->actorTimeData.data.stage3A.layerStepX = 0;
                    scene->actorTimeData.data.stage3A.layerShown = 1;
                    scene->cuePhase++;
                    return;
            }
            if (spotIndex != 0) {
                spot = g_stage3AEventSpotOffsets[spotIndex];
                spot.x += actor != 0 ? actor->position.components.x.parts.units : 0;
                spot.y += actor != 0 ? actor->position.components.y.parts.units : 0;
                spot.z += actor != 0 ? actor->position.components.z.parts.units : 0;
                SpawnCutsceneBattleEffectAt(&spot.x, 3);
            }
            break;
        case 2:
            switch ((scene->cueTime - 35) & 0xf) {
                case 1:
                    scene->entitiesData.headers[10]->spawn.settings.spawnSetting2 = 1;
                    break;
                case 5:
                    scene->entitiesData.headers[11]->spawn.settings.spawnSetting2 = 2;
                    break;
                case 9:
                    scene->entitiesData.headers[10]->spawn.settings.spawnSetting2 = 2;
                    break;
                case 13:
                    scene->entitiesData.headers[11]->spawn.settings.spawnSetting2 = 1;
                    break;
            }
            if (scene->cueTime == 100) {
                transition = &g_areaTransition;
                transition->state = -1;
                transition->placement = 0;
                transition->doorId = 0;
                transition->doorParam = 0;
                transition->stage = 0x3a;
                transition->area = 0;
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

/* 0x800F3304 */
void Stage3AEvent_ShakeAndGoToArea0(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            ControlEntityPools(POOLS_SPAWNED_UNITS | POOLS_GROUP1_UNITS | POOLS_AREA_UNITS, POOLS_REMOVE);
            StartCameraShake(CAMERA_SHAKE_IF_STRONGER, 1024, 16);
            StartVibration(0x401, 0x10450f8);
            scene->cuePhase++;
            break;
        case 1:
            if (scene->cueTime == 120) {
                AreaTransition *transition = &g_areaTransition;
                transition->state = -1;
                transition->stage = 0x3a;
                transition->placement = 0;
                transition->doorId = 0;
                transition->doorParam = 0;
                transition->area = 0;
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
            break;
    }
}

/* 0x800F2E60 */
void Stage3AEvent_GoToArea1After80(EventScene *scene)
{
    AreaTransition *transition;
    if (scene->cueTime == 80) {
        g_areaTransition.state = -1;
        transition = &g_areaTransition;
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
}

/* 0x800F33E8 */
void Stage3AEvent_MoveActorAndGoToArea2(EventScene *scene)
{
    AreaTransition *transition;
    Actor *actor;
    int spotIndex;
    PositionSpot spot;
    spotIndex = 0;
    actor = scene->entitiesData.actors[8];
    switch (scene->cueTime) {
        case 0:
            scene->actorTimeData.data.stage3A.layerY = 0;
            scene->actorTimeData.data.stage3A.layerX = 0;
            scene->actorTimeData.data.stage3A.layerStepY = 0;
            scene->actorTimeData.data.stage3A.layerStepX = 0;
            scene->actorTimeData.data.stage3A.layerShown = 1;
            break;
        case 64:
            scene->actorTimeData.data.stage3A.layerShown = 0;
            FIObjectPlaced(actor); /* frame interpolation */
            actor->position.components.x.value = WORLD_UNITS(384);
            actor->position.components.y.value = WORLD_UNITS(-256);
            actor->position.components.z.value = WORLD_UNITS(6144);
            actor->velocity.z = -1024;
            spot = g_stage3AEventPart1Cue5SpotOffsets[0];
            spot.x += actor->position.components.x.parts.units;
            spot.y += actor->position.components.y.parts.units;
            spot.z += actor->position.components.z.parts.units;
            SpawnCutsceneBattleEffectAt(&spot.x, 2);
            break;
        case 72:
            spotIndex = 1;
            break;
        case 80:
            spotIndex = 2;
            break;
        case 88:
            spotIndex = 3;
            break;
        case 96:
            transition = &g_areaTransition;
            transition->state = -1;
            transition->placement = 0;
            transition->doorId = 0;
            transition->doorParam = 0;
            transition->stage = 0x3a;
            transition->area = 2;
            transition->posX = 0;
            transition->posY = 0;
            transition->posZ = 0;
            transition->angle = 0;
            transition->fadeOut = 0xff;
            transition->fadeIn = 0xff;
            EVENT_RESET_CUE_PHASES(scene);
            AdvanceEventSceneCue(1);
            break;
    }
    if (spotIndex != 0) {
        spot = g_stage3AEventPart1Cue5SpotOffsets[spotIndex];
        spot.x += actor->position.components.x.parts.units;
        spot.y += actor->position.components.y.parts.units;
        spot.z += actor->position.components.z.parts.units;
        SpawnCutsceneBattleEffectAt(&spot.x, 2);
    }
}

/* 0x800F3F04 */
void Stage3AEvent_GoToArea0After440(EventScene *scene)
{
    AreaTransition *transition;
    switch (scene->cuePhase) {
        case 0:
            ControlEntityPools(POOLS_SPAWNED_UNITS | POOLS_GROUP1_UNITS | POOLS_AREA_UNITS, POOLS_REMOVE);
            scene->cuePhase++;
            break;
        case 1:
            if (scene->cueTime == 440) {
                g_areaTransition.state = -1;
                transition = &g_areaTransition;
                transition->stage = 0x3a;
                transition->placement = 0;
                transition->doorId = 0;
                transition->doorParam = 0;
                transition->area = 0;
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
            break;
    }
}

/* 0x800F2DD4 */
void Stage3AEvent_GoToArea0_2(EventScene *scene)
{
    AreaTransition *transition;
    if (scene->cueTime == 250) {
        g_areaTransition.state = -1;
        transition = &g_areaTransition;
        transition->placement = 0;
        transition->doorId = 0;
        transition->doorParam = 0;
        transition->stage = 0x3a;
        transition->area = 0;
        transition->posX = 0;
        transition->posY = 0;
        transition->posZ = 0;
        transition->angle = 0;
        transition->fadeOut = 0xff;
        transition->fadeIn = 0xff;
        EVENT_RESET_CUE_PHASES(scene);
        AdvanceEventSceneCue(1);
    }
}

/* 0x800F2EF0 */
void Stage3AEvent_GoToArea0_3(EventScene *scene)
{
    AreaTransition *transition;
    if (scene->cueTime == 250) {
        g_areaTransition.state = -1;
        transition = &g_areaTransition;
        transition->placement = 0;
        transition->doorId = 0;
        transition->doorParam = 0;
        transition->stage = 0x3a;
        transition->area = 0;
        transition->posX = 0;
        transition->posY = 0;
        transition->posZ = 0;
        transition->angle = 0;
        transition->fadeOut = 0xff;
        transition->fadeIn = 0xff;
        EVENT_RESET_CUE_PHASES(scene);
        AdvanceEventSceneCue(1);
    }
}
