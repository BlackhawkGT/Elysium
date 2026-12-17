#include "ps1_libgpu.h"
#include "game_bin_functions.h"
#include "game_player_animation.h"
#include "game_player_status.h"
#include "main_state_words.h"
#include "main_task_switch.h"
#include "main_video_task.h"

#include "ps1_libc.h"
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
#include "gpu_primitives.h"
#include "item_ids.h"
#include "items.h"
#include "minimap_runtime_state.h"
#include "player.h"
#include "random.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "shop_menu.h"
#include "stage_event_state.h"
#include "state_tables.h"
#include "townsperson.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"
#include "opening_event_cues.h"
#include "player_struct.h"
#include "area_transition.h"
#include "main_disc.h"
#include "player_views.h"
#include "screen_fade_state.h"
#include "scene_event_helpers.h"
#include "render_functions.h"
#include "entity_allocators.h"
#include "position_spot.h"
#include "draw_env.h"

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
