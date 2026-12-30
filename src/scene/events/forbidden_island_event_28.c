#include "angles.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "camera.h"
#include "controller.h"
#include "dialogue_event.h"
#include "effect_sprite.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_spawn.h"
#include "event_scene.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "flat_triangle_drawing.h"
#include "game_bin_functions.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "game_player_animation.h"
#include "game_player_status.h"
#include "item_ids.h"
#include "items.h"
#include "long_vector_views.h"
#include "main_disc.h"
#include "main_resource_updates.h"
#include "main_video_task.h"
#include "menu_data.h"
#include "menu_functions.h"
#include "message_data.h"
#include "message_functions.h"
#include "message_ids.h"
#include "minimap_runtime_state.h"
#include "packet_tags.h"
#include "player.h"
#include "player_functions.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "position_spot.h"
#include "random.h"
#include "render_functions.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "scene_script.h"
#include "sound_names.h"
#include "staff_roll.h"
#include "staff_roll_steps.h"
#include "stage57_scene.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "townsperson.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"

/* 0x800FA028 */
void ForbiddenIslandEvent28_QuakeAndShowMessage(EventScene *scene)
{
    int result;
    switch (scene->phase) {
        case 0:
            result = IsCurrentStreamStopped();
            if (result != 0) {
                StartCameraShake(CAMERA_SHAKE_FORCE, 16384, 0);
                QueueDiscFile(0xa8);
                PlaySoundPanned(SOUND_QUAKE_RUMBLE, 0, 0);
                scene->phase++;
                return;
            }
            break;
        case 1:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
                scene->flags &= ~EVENT_SKIP_LOCKED;
                OpenMessageBox(4, DIALOGUE_TEXT_TABLE, MESSAGE_ICEFIELD_C_GIANT_REAVERBOT);
                scene->phase++;
                return;
            }
            break;
        case 2:
            result = GetMessageBoxStatus(4);
            if (result == 0) {
                scene->counter = 0;
                scene->phase++;
                return;
            }
            break;
        case 3:
            if (++scene->counter > 30) {
                StartCameraShake(CAMERA_SHAKE_FORCE, 4096, 0);
                AdvanceEventSceneCue(1);
            }
    }
}

/* 0x800F9DC8 */
void ForbiddenIslandEvent28_RunSkippableTimeline(EventScene *scene)
{
    if (scene->timeline->part != 0xff) {
        scene->timeline->run(scene);
        if (TrySkipEventScene() != 0 && g_drawBufferIndex != 0) {
            if (scene->cueSubPhase == 0) {
                PlaySoundPanned(SOUND_QUAKE_RUMBLE_END, 0, 0);
                PlaySoundAlways(MUSIC_FORBIDDEN_ISLAND_BOSS_2);
            }
            StartScreenFade(FADE_DIM_TO_BLACK, 0);
            EVENT_START_STEP(scene, 2);
        }
    } else {
        EVENT_START_STEP(scene, 2);
    }
    AdvanceEventSceneTimeline();
}

/* 0x800F9C98 */
void ForbiddenIslandEvent28_StartAndFadeOutAudio(EventScene *scene)
{
    Player *player = &g_player;
    int result;
    switch (scene->phase) {
        case 0:
            ResetSceneViewState();
            ResetAllMessageBoxes(1);
            scene->flags |= EVENT_SKIP_LOCKED;
            scene->phase++;
            break;
        case 1:
            result = TryEnterPlayerEventState();
            if (result == 0) {
                ControlEntityPools(0xefe, POOLS_REMOVE);
                PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
                PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
                PLAYER_DATA(player)->scene.eyesHeld = 0;
                PLAYER_DATA(player)->scene.mouthHeld = 0;
                PLAYER_DATA(player)->velocity.vector.words.zAndPad = 0;
                PLAYER_DATA(player)->velocity.vector.words.xy = 0;
                PLAYER_DATA(player)->acceleration.vector.words.zAndPad = 0;
                PLAYER_DATA(player)->acceleration.vector.words.xy = 0;
                BeginEventSceneTimeline(g_forbiddenIslandEvent28CameraScript, g_forbiddenIslandEvent28Timeline);
                AdvanceEventSceneTimeline();
                FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 1092, 0);
                scene->phase++;
                return;
            }
            break;
        case 2:
            result = AreAudioChannelFadesDone(AUDIO_CHANNELS_ALL_STREAMS);
            if (result != 0) {
                EVENT_START_STEP(scene, 1);
                return;
            }
            break;
    }
}

/* 0x800FA850 */
void ForbiddenIslandEvent28_SpawnFallingDebrisChunk(void)
{
    uint32_t random;
    Model *model;
    model = CreateStageModel();
    if (model != 0) {
        model->flags = ENTITY_ACTIVE;
        model->type = 0x20;
        model->spawnFlags |= 2;
        model->variant = NEXT_RANDOM2() & 1;
        model->position.components.x.value = ((int)(g_randomSeed >> 1 & 0x7ff) - 512) * 65536;
        model->position.components.y.value = ((uint16_t)-830 - (g_randomSeed >> 12 & 0x1ff)) * 65536u;
        model->position.components.z.value = ((g_randomSeed >> 21) + 3285) * 0x10000;
        random = NEXT_RANDOM2();
        model->velocity.y = (uint16_t)-2048 - (random & 0x3ff);
        model->velocity.z = (uint16_t)-256 - (random >> 10 & 0x1ff);
        random >>= 19;
        model->scale.x = model->scale.y = model->scale.z = (random & 0x3ff) + 16384;
        model->acceleration.y = 192;
        model->rotation.heading = NEXT_RANDOM2() & ANGLE_MASK;
    }
}

/* 0x800F9E74 */
void ForbiddenIslandEvent28_ChangeAreaAndFinish(EventScene *scene)
{
    Player *player = &g_player;
    AreaTransition *transition = &g_areaTransition;
    switch (scene->phase) {
        case 0:
            if (IsCurrentStreamPlaying() != 0) {
                BeginCurrentStreamFade(8);
            }
            ResetAllMessageBoxes(1);
            transition->state = -1;
            transition->placement = 0;
            transition->doorId = 0;
            transition->doorParam = 0;
            transition->stage = 0x1d;
            transition->area = 2;
            transition->posX = 512;
            transition->posY = -530;
            transition->posZ = 1338;
            transition->angle = ANGLE_180;
            transition->fadeOut = 0xff;
            transition->fadeIn = 0xff;
            scene->phase++;
            return;
        case 1:
            if (g_screenFadeDirection != 0) {
                return;
            }
            if ((scene->flags & EVENT_SKIPPED) != 0) {
                StartScreenFade(FADE_IN_FROM_BLACK_FAST, 0);
            }
            scene->phase++;
            return;
        case 2:
            ControlEntityPools(0xefe, POOLS_REMOVE);
            SpawnEventEntity(&g_forbiddenIslandEvent28ChangeAreaSpawns[0]);
            SpawnEventEntity(&g_forbiddenIslandEvent28ChangeAreaSpawns[1]);
            SpawnStageEntities(g_forbiddenIslandEvent28StageEntities, 1);
            ReleasePlayerFromEvent();
            RestoreSceneControlLock();
            player->airborne = 0;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = WORLD_UNITS(512);
            player->position.components.y.value = WORLD_UNITS(-530);
            player->position.components.z.value = WORLD_UNITS(1338);
            player->rotation.heading = 2048;
            PLAYER_DATA(player)->velocity.vector.words.zAndPad = 0;
            PLAYER_DATA(player)->velocity.vector.words.xy = 0;
            PLAYER_DATA(player)->acceleration.vector.words.zAndPad = 0;
            PLAYER_DATA(player)->acceleration.vector.words.xy = 0;
            FinishEventScene();
            return;
        default:
            return;
    }
}

/* 0x800FA3A8 */
void ForbiddenIslandEvent28_LandPlayerAmidDebris(EventScene *scene)
{
    short i;
    Player *player = &g_player;
    AreaTransition *transition = &g_areaTransition;
    Unit *unit;
    int16_t *position = scene->actorTimeData.data.halves;
    switch (scene->cuePhase) {
        case 0:
            transition->state = -1;
            transition->placement = 0;
            transition->doorId = 0;
            transition->doorParam = 0;
            transition->stage = 0x1d;
            transition->area = 2;
            transition->posX = position[0];
            transition->posY = position[1];
            transition->posZ = position[2];
            transition->angle = ANGLE_135;
            transition->fadeOut = 0xff;
            transition->fadeIn = 0xff;
            StartScreenFade(FADE_IN_FROM_WHITE, 0);
            scene->cuePhase++;
        case 1:
            if ((scene->time & 1) != 0) {
                ForbiddenIslandEvent28_SpawnFallingDebrisChunk();
                g_workPoint.point.x = 1024 - (NEXT_RANDOM2() & 0x3ff);
                g_workPoint.point.y = -1406 - ((g_randomSeed >> 10) & 0xff);
                g_workPoint.point.z = ((g_randomSeed >> 18) & 0x3ff) + 4457;
                ForbiddenIsland_SpawnSmokePuff(&g_workPoint.point, (NEXT_RANDOM2() & 0x3f) + 0x300);
            }
            if ((signed char)player->airborne == 0) {
                player->velocity.z = 0;
                player->velocity.y = 0;
                player->acceleration.y = 0;
                scene->cuePhase++;
                RequestPlayerAnimation(0x23, 0, PLAYER_ANIMATION_RESTART);
                for (i = 0; i < 3; i++) {
                    g_workPoint.point.x = player->partPositions[1].x - ((NEXT_RANDOM2() & 0x7f) - 64);
                    g_workPoint.point.y = GetEntityFloorHeight((EntityBody *)player);
                    g_workPoint.point.z = player->partPositions[1].z + (((g_randomSeed >> 7) & 0x7f) + 64);
                    ForbiddenIsland_SpawnSmokePuff(&g_workPoint.point, ((g_randomSeed >> 14) & 0x1f) + 0x80);
                }
                unit = CreateCommonUnit();
                if (unit != 0) {
                    unit->flags = ENTITY_ACTIVE;
                    unit->type = 7;
                    unit->spawnFlags |= 5;
                    unit->position.x = player->partPositions[1].x;
                    unit->position.z = player->partPositions[1].z;
                    unit->position.y = g_workPoint.point.y;
                    unit->spawn.values.spawnValue = 0x100;
                    unit->spawn.settings.spawnSetting3 = 0x10;
                    unit->spawn.settings.spawnSetting4 = player->onEntity;
                }
            }
            break;
        case 2:
            if (g_screenFadeDirection == 0 && ((signed char)player->animationStatus & ANIMATION_FINISHED) != 0) {
                scene->counter = 0;
                scene->cuePhase++;
            }
            break;
        case 3:
            if (++scene->counter == 50) {
                RequestPlayerAnimation(0x25, 0, PLAYER_ANIMATION_RESTART);
                scene->cuePhase++;
            }
            break;
        case 4:
            if (((signed char)player->animationStatus & ANIMATION_FINISHED) != 0) {
                RequestPlayerAnimation(0x2a, 0, PLAYER_ANIMATION_RESTART);
                scene->cuePhase++;
            }
            break;
        case 5:
            if (((signed char)player->animationStatus & ANIMATION_FINISHED) != 0) {
                RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
                scene->cuePhase = 0;
                AdvanceEventSceneCue(1);
            }
            break;
    }
    player->velocity.y += player->acceleration.y;
    MoveEntityLocal((EntityBody *)player, 0, player->velocity.y, player->velocity.z);
    if ((MoveEntityWithMapCollision((EntityBody *)player) & COLLISION_FLOOR) != 0) {
        player->airborne = 0;
    }
}

/* 0x800FA784 */
void ForbiddenIslandEvent28_SignalActorAndWait(EventScene *scene)
{
    switch (scene->cueTime) {
        case 60:
            scene->entitiesData.bodies[2]->spawn.settings.spawnSetting = 1;
            break;
        case 140:
            AdvanceEventSceneCue(1);
            return;
    }
}

/* clang-format off */
/* 0x800FD014 */
EntitySpawn g_forbiddenIslandEvent28StageEntities[1] = {
    { ENTITY_ACTIVE, 0, SPAWN_MODEL, SPAWN_LATE_UPDATE | SPAWN_STAGE_TYPE, 0x28, 0, 0, 0, { 128, 0, 0, 0 }, 768, -1104, -1792, 0 }, /* flickering barrier */
};
/* clang-format on */

typedef union UnitPlacementData {
    Unit object;
    struct {
        uint8_t _00[offsetof(Unit, position.x)];
        PaddedShortVector position;
    } spawn;
} UnitPlacementData;

/* 0x800FA7D4 */
void ForbiddenIsland_SpawnSmokePuff(PaddedShortVector *position, int16_t settings)
{
    Unit *unit;
    unit = CreateCommonUnit();
    if (unit != 0) {
        unit->flags = ENTITY_ACTIVE;
        unit->type = 0;
        unit->spawnFlags |= 5;
        unit->variant = 3;
        ((UnitPlacementData *)unit)->spawn.position = *position;
        unit->spawn.values.spawnValue = settings;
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
                PlaySoundAlways(MUSIC_FORBIDDEN_ISLAND_BOSS_2);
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
