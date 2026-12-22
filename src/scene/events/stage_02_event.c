#include "angles.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "draw_env.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "face_animation.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_bin_functions.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "game_player_animation.h"
#include "game_player_status.h"
#include "gpu_primitives.h"
#include "item_ids.h"
#include "items.h"
#include "main_disc.h"
#include "main_state_words.h"
#include "main_tables.h"
#include "main_task_switch.h"
#include "main_video_task.h"
#include "map_piece.h"
#include "minimap_runtime_state.h"
#include "opening_event_cues.h"
#include "packet_tags.h"
#include "player.h"
#include "player_functions.h"
#include "player_struct.h"
#include "player_views.h"
#include "position_spot.h"
#include "random.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_event_helpers.h"
#include "scene_functions.h"
#include "scene_spawn_helpers.h"
#include "screen_fade_state.h"
#include "shop_menu.h"
#include "ps1_libc.h"
#include "ps1_libgpu.h"
#include "stage_event_state.h"
#include "state_tables.h"
#include "townsperson.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"

/* 0x800EFC94 */
void Stage02Event_FadeScreenQuad(EventScene *scene)
{
    switch (scene->cueTime) {
        case 0:
            break;
        case 125:
            scene->actorTimeData.data.stage02.quadFade = 4;
            break;
    }
    Stage02_DrawFadingQuad(scene);
}

/* 0x800EF704 */
void Stage02Event_PlaceAndSignalActors(EventScene *scene)
{
    EntityBody *actor;
    if (scene->cueTime == 0) {
        actor = scene->entitiesData.bodies[3];
        if (*(signed char *)&actor->flags != 0) {
            actor->spawn.settings.spawnSetting = 1;
            actor->position.components.x.parts.units = -24;
            actor->position.components.y.parts.units = 3928;
            actor->position.components.z.parts.units = 5900;
        }
        actor = scene->entitiesData.bodies[5];
        if (*(signed char *)&actor->flags != 0) {
            actor->spawn.settings.spawnSetting = 1;
        }
    }
}

/* 0x800EF1E4 */
void Stage02Event_FixRandomSeedAndStart(EventScene *scene)
{
    switch (scene->phase) {
        case 0:
            g_randomSeed = 0x873ca9e6;
            BeginEventSceneTimeline(g_stage02EventCameraScript, g_stage02EventTimeline);
            ResetSceneViewState();
            scene->flags |= EVENT_SKIP_LOCKED;
            scene->phase++;
            AdvanceEventSceneTimeline();
            break;
        case 1:
            if (TryEnterPlayerEventState() == 0) {
                g_playerFlags &= ~(ENTITY_ACTIVE | ENTITY_VISIBLE);
                RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
                EVENT_START_STEP(scene, 1);
                return;
            }
            break;
    }
}

/* 0x800F0064 */
void Stage02_UpdateProjectedDepth(EventScene *scene)
{
    EntityHeader *actor;
    struct {
        short point[4];
        short depth;
    } projection;
    projection.depth = 0;
    memset(projection.point, 0, sizeof(projection.point));
    projection.point[2] = 3300;
    actor = scene->entitiesData.headers[12];
    if (*(signed char *)&actor->flags != 0) {
        ProjectRenderVector(projection.point, 0, &projection.depth);
        if (projection.depth > 0) {
            actor->spawn.values.spawnValue = projection.depth - 1;
        } else {
            actor->spawn.values.spawnValue = projection.depth;
        }
    }
}

/* 0x800EF628 */
void Stage02Event_FadeIn(EventScene *scene)
{
    if (scene->cueTime == 0) {
        StartScreenFade(FADE_IN_FROM_BLACK, 0);
    }
}

/* 0x800EF944 */
void Stage02Event_SpawnPart2Cue0Crowd(EventScene *scene)
{
    if (scene->cueTime == 0) {
        SpawnOpeningCrowdFromList(scene, g_stage02EventPart2Cue0Crowd);
    }
}

/* 0x800EF978 */
void Stage02Event_RemoveSpawnedModels(EventScene *scene)
{
    if (scene->cueTime == 0) {
        ControlEntityPools(POOLS_SPAWNED_MODELS, POOLS_REMOVE);
    }
}

/* 0x800EFCD0 */
void Stage02Event_BlinkQuadBriefly(EventScene *scene)
{
    if (scene->cueTime >= 13 && scene->cueTime < 43) {
        Stage02_DrawBlinkingQuad(scene);
    }
}

/* 0x800EFE68 */
void Stage02Event_Part2Cue13(EventScene *scene)
{
    if (scene->cueTime == 0) {
        SetSpawnSchedule(g_stage02EventPart2Cue13Schedule);
    }
    SpawnScheduledEntities(scene);
}

/* 0x800EF9A8 */
void Stage02Event_SpawnPart2Cue2Crowd(EventScene *scene)
{
    if (scene->cueTime == 0) {
        SpawnOpeningCrowdFromList(scene, g_stage02EventPart2Cue2Crowd);
        SetSpawnSchedule(g_stage02EventPart2Cue2Schedule);
    }
    SpawnScheduledEntities(scene);
}

/* 0x800EF9F4 */
void Stage02Event_Part2Cue3(EventScene *scene)
{
    if (scene->cueTime == 0) {
        ControlEntityPools(POOLS_SPAWNED_MODELS, POOLS_REMOVE);
        SetSpawnSchedule(g_stage02EventPart2Cue3Schedule);
    }
    SpawnScheduledEntities(scene);
}

/* 0x800EFA40 */
void Stage02Event_SpawnPart2Cue4Crowd(EventScene *scene)
{
    if (scene->cueTime == 0) {
        SpawnOpeningCrowdFromList(scene, g_stage02EventOpeningCrowdPlacements);
        SetSpawnSchedule(g_stage02EventPart2Cue4Schedule);
    }
    SpawnScheduledEntities(scene);
}

/* 0x800EFA8C */
void Stage02Event_Part2Cue5(EventScene *scene)
{
    if (scene->cueTime == 0) {
        ControlEntityPools(POOLS_SPAWNED_MODELS, POOLS_REMOVE);
        SetSpawnSchedule(g_stage02EventPart2Cue5Schedule);
    }
    SpawnScheduledEntities(scene);
}

/* 0x800EFBF8 */
void Stage02Event_SwapModelsAndSpawnBonnes(EventScene *scene)
{
    if (scene->cueTime == 0) {
        ControlEntityPools(POOLS_SPAWNED_MODELS, POOLS_REMOVE);
        g_modelBufferIndex ^= 1;
        SelectActorRenderBuffer();
        scene->flags &= ~EVENT_SKIP_LOCKED;
        SpawnEventEntity(&g_stage02BonneSpawns[0]);
        SpawnEventEntity(&g_stage02BonneSpawns[1]);
        SpawnEventEntity(&g_stage02BonneSpawns[2]);
        SpawnEventEntity(&g_stage02BonneSpawns[3]);
    }
}

/* 0x800EFAD8 */
void Stage02Event_FadeMusicAndPlayVoice(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            SpawnOpeningCrowdFromList(scene, g_stage02EventOpeningCrowdPlacements);
            SetSpawnSchedule(g_stage02EventFadeOutSchedule);
            scene->cuePhase++;
            break;
        case 1:
            if (scene->cueTime == 40) {
                BeginCurrentStreamFade(8);
                scene->flags |= EVENT_SKIP_LOCKED;
                scene->cuePhase++;
            }
            break;
        case 2:
            if (IsCurrentStreamStopped() != 0) {
                QueueDiscFile(0x40);
                scene->cuePhase++;
            }
            break;
        case 3:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
                PlayVoiceClip(4);
                scene->cuePhase++;
            }
            break;
        case 4:
            if (IsCurrentStreamPlaying() != 0) {
                scene->cuePhase = 0;
                AdvanceEventSceneCue(1);
            }
    }
    SpawnScheduledEntities(scene);
}

/* 0x800EF34C */
void Stage02Event_ChangeStageOrReturnToTitle(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    switch (scene->phase) {
        case 0:
            g_ticksPerFrame = 2;
            StartVibration(0, VIBRATION_STOP);
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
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
            if ((scene->flags & EVENT_SKIPPED) != 0) {
                if (g_screenFadeDirection == 0) {
                    FinishEventScene();
                    StopAllSound();
                    g_mainFlowStateAll = 2;
                    RestartCurrentTask(MainFlowTaskLoop);
                    return;
                }
            } else {
                transition->state = 2;
                transition->placement = 0;
                transition->doorId = 0;
                transition->doorParam = 0;
                transition->stage = 3;
                transition->area = 0;
                transition->posX = 0;
                transition->posY = -832;
                transition->posZ = 0;
                transition->angle = 0;
                transition->fadeIn = 0xff;
                transition->fadeOut = 2;
                scene->phase++;
                return;
            }
            break;
        case 3:
            if (transition->state == 0) {
                ReleasePlayerFromEvent();
                RestoreSceneControlLock();
                g_playerFlags |= ENTITY_ACTIVE | ENTITY_VISIBLE;
                FinishEventScene();
            }
    }
}

/* 0x800F025C */
void SpawnOpeningCrowdFromList(void *scene, OpeningCrowdPlacement *list)
{
    uint16_t heading;
    int variant;
    Model *model;
    variant = list->variant;
    while (variant >= 0) {
        model = CreateStageModel();
        if (model != 0) {
            model->flags = ENTITY_ACTIVE | ENTITY_VISIBLE;
            model->type = 0x16;
            model->variant = (char)list->variant;
            model->spawnFlags |= 2;
            model->position.components.x.value = (int)list->x << 16;
            model->position.components.y.value = (int)list->y << 16;
            model->position.components.z.value = (int)list->z << 16;
            model->rotation.pitch = 0;
            heading = list->heading;
            model->rotation.roll = 0;
            model->rotation.heading = heading;
            model->spawn.spawnSettings = 0;
        }
        list++;
        variant = list->variant;
    }
}

/* 0x800F031C */
void SetSpawnSchedule(ScheduledSpawn *schedule)
{
    g_eventSpawnSchedule = schedule;
}

/* 0x800F041C */
void Stage02_ClearFixedScreenRect(EventScene *scene)
{
    int i;

    /* The rectangle list holds only one rectangle. */
    for (i = 0; i < 1; i++) {
        MoveImage2(&g_stage02FixedScreenRect[i], g_stage02FixedScreenRect[i].x,
                   g_stage02FixedScreenRect[i].y + g_stage02FixedScreenRect[i].h);
    }
}

/* 0x800F0474 */
void Stage02_ClearShrinkingScreenRect(EventScene *scene)
{
    Stage02ScreenRects rect = g_stage02ShrinkingScreenRects;

    scene->actorTimeData.data.stage02.rectShrink++;
    if (scene->actorTimeData.data.stage02.rectShrink <= 128) {
        rect.rectangles[0].h -= scene->actorTimeData.data.stage02.rectShrink;
        MoveImage(&rect.rectangles[0], rect.rectangles[0].x, rect.rectangles[0].y - rect.rectangles[0].h);
        FI_SCROLLED_RECT(scene, rect.rectangles[0], g_stage02ShrinkingScreenRects.rectangles[0].h); /* frame interpolation */
    }
}

/* 0x800EFE14 */
void Stage02Event_StartSpawnSchedule(EventScene *scene)
{
    if (scene->cueTime == 0) {
        SetSpawnSchedule(g_stage02EventStartSchedule);
        scene->flags &= ~EVENT_SKIP_LOCKED;
        Stage02_ClearFixedScreenRect(scene);
    }
    SpawnScheduledEntities(scene);
}

/* 0x800EF4F8 */
void Stage02Event_BlackOutAndPlayVoice(EventScene *scene)
{
    uint32_t *packet;
    uint32_t *orderingTable;
    uint32_t oldLink;
    switch (scene->cuePhase) {
        case 0:
            if (g_screenFadeDirection == 0) {
                StartScreenFade(FADE_OUT_TO_BLACK_AT_ONCE, 0);
                PlayVoiceClip(0);
                scene->cuePhase++;
            }
            break;
        case 1:
            if (g_screenFadeDirection != 0) {
                break;
            }
            scene->cuePhase = 2;
        case 2:
            if (IsCurrentStreamPlaying() != 0) {
                scene->cuePhase = 0;
                scene->flags &= ~EVENT_SKIP_LOCKED;
                AdvanceEventSceneCue(1);
            }
            break;
    }
    orderingTable = &g_currentDrawBuffer->orderingTable[3];
    packet = g_nextPacket;
    oldLink = *orderingTable & 0xffffff;
    PRIM_RGBC((TILE *)packet) = 0x60000000;
    PRIM_XY((TILE *)packet, 0) = 0;
    PRIM_WH((TILE *)packet) = GPU_WH(320, 240);
    GPU_PACKET_FIELD(packet, TILE, tag) = oldLink | (3 << 24);
    *orderingTable = PACKET_ADDRESS(g_nextPacket);
    packet += 4;
    g_nextPacket = packet;
}

/* 0x800F01A4 */
void Stage02_DrawBlinkingQuad(EventScene *scene)
{
    uint8_t blinkTimer;
    uint8_t frameU;
    uint32_t *packet;
    blinkTimer = scene->actorTimeData.data.stage02.blinkTimer;
    frameU = ((blinkTimer & 2) == 0) << 6;
    scene->actorTimeData.data.stage02.blinkTimer = blinkTimer + 1;
    packet = g_nextEffectPacket;
    packet[1] = 0x2c808080;
    packet[2] = ((uint32_t)g_stage02BlinkingQuadCorner0Y << 16) | g_stage02BlinkingQuadCorner0X;
    packet[4] = g_stage02BlinkingQuadCorner1X;
    packet[3] = frameU | 0x3dc0c000;
    packet[5] = (frameU + 0x3f) | 0x25c000;
    packet[7] = frameU | 0xff00;
    packet[9] = (frameU + 0x3f) | 0xff00;
    packet[6] = ((uint32_t)g_stage02BlinkingQuadCorner2Y << 16) | g_stage02BlinkingQuadCorner2X;
    packet[8] = 0;
    g_nextEffectPacket = packet + 10;
}

/* 0x800EF658 */
void Stage02Event_GoToArea1(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    switch (scene->cueTime) {
        case 0:
            break;
        case 350:
            transition->state = -1;
            transition->stage = 2;
            transition->area = 1;
            transition->placement = 0;
            transition->doorId = 0;
            transition->doorParam = 0;
            transition->posX = 0;
            transition->posY = 0;
            transition->posZ = 0;
            transition->angle = 0;
            transition->fadeOut = 0xff;
            transition->fadeIn = 0xff;
            AdvanceEventSceneCue(1);
            break;
    }
}

/* 0x800EFD08 */
void Stage02Event_LoadAndPlayVoice(EventScene *scene)
{
    switch (scene->cuePhase) {
        case 0:
            BeginCurrentStreamFade(8);
            scene->flags |= EVENT_SKIP_LOCKED;
            scene->cuePhase++;
        case 1:
            if (IsCurrentStreamStopped() != 0) {
                QueueDiscFile(0x41);
                scene->cuePhase++;
                return;
            }
            break;
        case 2:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
                g_modelBufferIndex ^= 1;
                SelectActorRenderBuffer();
                PlayVoiceClip(7);
                scene->cuePhase++;
                return;
            }
            break;
        case 3:
            if (IsCurrentStreamPlaying() != 0) {
                scene->cuePhase = 0;
                AdvanceEventSceneCue(1);
            }
    }
}

/* 0x800F00E0 */
void Stage02_DrawFadingQuad(EventScene *scene)
{
    EffectSprite *packet;
    int color;
    signed char level = scene->actorTimeData.data.stage02.quadFade;
    if (level != 0) {
        scene->actorTimeData.data.stage02.quadFade--;
        color = 0xf0f0f0 >> (4 - level);
        packet = (EffectSprite *)g_nextEffectPacket;
        packet->colorCode = color | 0x2e000000;
        packet->xy = ((uint32_t)g_stage02FadingQuadCorner0Y << 16) | g_stage02FadingQuadCorner0X;
        packet->z = g_stage02FadingQuadCorner1X;
        packet->uv0Clut = 0x3dc08000;
        packet->uv1Tpage = 0x25802f;
        packet->uv2 = 0xbf00;
        packet->uv3 = 0xbf2f;
        packet->sizeAngle = ((uint32_t)g_stage02FadingQuadCorner2Y << 16) | g_stage02FadingQuadCorner2X;
        packet->x3y3 = 0;
        g_nextEffectPacket = (uint32_t *)(packet + 1);
    }
}

/* 0x800EF79C */
void Stage02Event_GoToArea2AndPlayVoice(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    switch (scene->cuePhase) {
        case 0:
            scene->cuePhase++;
        case 1:
            if (scene->cueTime == 100) {
                StartScreenFade(FADE_OUT_TO_BLACK, 0);
                BeginCurrentStreamFade(8);
                scene->flags |= EVENT_SKIP_LOCKED;
                scene->cuePhase++;
                return;
            }
            break;
        case 2:
            if (g_screenFadeDirection == 0) {
                ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
                transition->state = -1;
                transition->placement = 0;
                transition->doorId = 0;
                transition->doorParam = 0;
                transition->stage = 2;
                transition->area = 2;
                transition->posX = 0;
                transition->posY = 0;
                transition->posZ = 0;
                transition->angle = 0;
                transition->fadeIn = 0xff;
                transition->fadeOut = 0xff;
                scene->cuePhase++;
                return;
            }
            break;
        case 3:
            if (IsCurrentStreamStopped() != 0) {
                QueueDiscFile(0x3F);
                scene->cuePhase++;
                return;
            }
            break;
        case 4:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
                g_modelBufferIndex ^= 1;
                SelectActorRenderBuffer();
                PlayVoiceClip(3);
                scene->cuePhase++;
                return;
            }
            break;
        case 5:
            if (IsCurrentStreamPlaying() != 0) {
                scene->flags &= ~EVENT_SKIP_LOCKED;
                scene->cuePhase = 0;
                StartScreenFade(FADE_IN_FROM_BLACK, 0);
                AdvanceEventSceneCue(1);
            }
    }
}

/* 0x800F0328 */
void SpawnScheduledEntities(EventScene *scene)
{
    SmallEntityPlacementData *smallEntity;
    int spawnFrame;
    while (scene->cueTime >= g_eventSpawnSchedule->frame) {
        spawnFrame = g_eventSpawnSchedule->frame;
        if (spawnFrame < 0) {
            return;
        }
        if (scene->cueTime == spawnFrame) {
            smallEntity = CreateSmallEntity();
            if (smallEntity != 0) {
                smallEntity->object.flags = ENTITY_ACTIVE;
                smallEntity->object.type = 0xE;
                smallEntity->object.variant = g_eventSpawnSchedule->variant;
                smallEntity->object.spawnFlags |= SPAWN_LATE_UPDATE;
                smallEntity->spawn.position = g_eventSpawnSchedule->placement.position;
                smallEntity->object.spawn.values.spawnValue = g_eventSpawnSchedule->placement.values.value;
            }
        }
        g_eventSpawnSchedule++;
    }
}

/* 0x800EFEA8 */
void Stage02Event_SetMapPiecesAndFadeOut(EventScene *scene)
{
    int i;
    switch (scene->cuePhase) {
        case 0:
            g_ticksPerFrame = 3;
            SetSpawnSchedule(g_stage02EventMapPiecesSchedule);
            scene->cuePhase++;
            scene->actorTimeData.data.stage02.rectShrink = 0;
            scene->cuePhase++;
            break;
        case 1:
            if (scene->cueTime > 0) {
                scene->actorTimeData.data.stage02.rectShrink = 0;
                scene->cuePhase++;
            }
            break;
        case 2:
            if (scene->actorTimeData.data.stage02.rectShrink < 128) {
                Stage02_ClearShrinkingScreenRect(scene);
            } else {
                for (i = 0; i < 10; i++) {
                    SetMapPieceState(
                        g_mapCells[g_mapCellCountX * (66 - g_mapCellMinZ) + (i * 2 + 54 - g_mapCellMinX)].attribute, 1);
                }
                SpawnOpeningCrowdFromList(scene, g_stage02EventOpeningCrowdPlacements);
                scene->cuePhase++;
            }
            break;
        case 3:
            if (scene->cueTime == 300) {
                StartScreenFade(FADE_OUT_TO_BLACK, 0);
                scene->flags |= EVENT_SKIP_LOCKED;
                scene->cuePhase++;
            }
            break;
        case 4:
            if (g_screenFadeDirection == 0) {
                EVENT_RESET_CUE_PHASES(scene);
                AdvanceEventSceneCue(1);
            }
            break;
    }
    Stage02_UpdateProjectedDepth(scene);
    SpawnScheduledEntities(scene);
}

/* 0x800EF6D4 */
void Stage02Event_DoNothing(void *unused)
{
}

/* 0x800EF784 */
void Stage02Event_DoNothing10(void *unused)
{
}

/* 0x800EF78C */
void Stage02Event_DoNothing11(void *unused)
{
}

/* 0x800EF794 */
void Stage02Event_DoNothing12(void *unused)
{
}

/* 0x800EFC8C */
void Stage02Event_DoNothing13(void *unused)
{
}

/* 0x800EF6DC */
void Stage02Event_DoNothing2(void *unused)
{
}

/* 0x800EF6E4 */
void Stage02Event_DoNothing3(void *unused)
{
}

/* 0x800EF6EC */
void Stage02Event_DoNothing4(void *unused)
{
}

/* 0x800EF6F4 */
void Stage02Event_DoNothing5(void *unused)
{
}

/* 0x800EF6FC */
void Stage02Event_DoNothing6(void *unused)
{
}

/* 0x800EF76C */
void Stage02Event_DoNothing7(void *unused)
{
}

/* 0x800EF774 */
void Stage02Event_DoNothing8(void *unused)
{
}

/* 0x800EF77C */
void Stage02Event_DoNothing9(void *unused)
{
}
