#include "angles.h"
#include "audio_functions.h"
#include "camera.h"
#include "controller.h"
#include "drache_ships.h"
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
#include "menu_functions.h"
#include "message_functions.h"
#include "minimap_runtime_state.h"
#include "player.h"
#include "player_functions.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "random.h"
#include "render_functions.h"
#include "saul_kada_model_row_spots.h"
#include "saul_kada_ruins_endings.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "screen_fade_state.h"
#include "sera.h"
#include "shop_menu.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "townsperson.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"

/* 0x80102900 */
void SaulKadaRuinsEvent43_ChangePlayerFace(EventScene *scene)
{
    if (scene->cueTime == 20) {
        SetEyeAnimation(&scene->playerFace, 1, 0);
        SetMouthAnimation(&scene->playerFace, 1, 0);
    }
}

/* 0x8010294C */
void SaulKadaRuinsEvent43_PlaceServbots(EventScene *scene)
{
    if (scene->phase == 0) {
        scene->entitiesData.bodies[1]->position.components.x.parts.units = 352;
        scene->entitiesData.bodies[1]->position.components.z.parts.units = 432;
        scene->entitiesData.bodies[1]->rotation.heading = 2304;
        scene->entitiesData.bodies[2]->position.components.x.parts.units = 288;
        scene->entitiesData.bodies[2]->position.components.z.parts.units = 608;
        scene->entitiesData.bodies[2]->rotation.heading = 3072;
        scene->phase++;
    }
    if (scene->cueTime == 1120) {
        AdvanceEventSceneCue(1);
        scene->phase = 0;
    }
}

/* 0x80102364 */
void SaulKadaRuinsEvent43_RunSkippableTimeline(EventScene *scene)
{
    if (scene->timeline->part != 0xff) {
        scene->timeline->run(scene);
        if (TrySkipEventScene() != 0 && g_drawBufferIndex != 0) {
            StartScreenFade(FADE_OUT_TO_BLACK_FAST, 0);
            scene->step = 2;
            scene->phase = 0;
            scene->cuePhase = 0;
            scene->cueSubPhase = 0;
        }
    } else {
        scene->step = 2;
        scene->phase = 0;
        scene->cuePhase = 0;
        scene->cueSubPhase = 0;
    }
    AdvanceEventSceneTimeline();
    AdvanceMotionTrack(&scene->playerFace);
}

/* 0x801026F8 */
void SaulKadaRuinsEvent43_RunPlayerFromExplosions(EventScene *scene)
{
    Player *player = &g_player;
    Model *model;
    if (player->animation == 0x83 &&
        (*(signed char *)&player->animationPose == 2 || *(signed char *)&player->animationPose == 13 ||
         *(signed char *)&player->animationPose == 22)) {
        PlaySoundAtPlayer(SOUND_PLAYER_RUNNING_STEP);
    }
    if ((scene->cueTime == 20 || scene->cueTime == 50) && (model = CreateCommonModel()) != 0) {
        model->flags = ENTITY_ACTIVE;
        model->type = 7;
        model->variant = 1;
        model->spawnFlags |= 2;
        model->position.components.x.parts.units = 1024;
        model->position.components.y.parts.units = -64;
        model->position.components.z.parts.units = 512;
        model->spawn.values.spawnValue = 0xc0;
        model->spawn.values.spawnValue2 = 4;
    }
    switch (scene->phase) {
        case 0:
            RequestPlayerAnimation(1, 0, PLAYER_ANIMATION_RESTART);
            scene->phase++;
            return;
        case 1:
            MovePositionAtHeading(&player->position.coordinates, player->rotation.heading, 0, 0, -512);
            if (scene->cueTime != 33) {
                return;
            }
            RequestPlayerAnimation(0x83, 0, PLAYER_ANIMATION_RESTART);
            scene->phase++;
            return;
        case 2:
            MovePositionAtHeading(&player->position.coordinates, player->rotation.heading, 0, 0, -512);
            if (*(signed char *)&player->animationPose == 3) {
                scene->phase++;
                return;
            }
            break;
        case 3:
            MovePositionAtHeading(&player->position.coordinates, player->rotation.heading, 0, 0, -118);
            if (*(signed char *)&player->animationPose == 17) {
                scene->phase++;
                return;
            }
            break;
        case 4:
            if (scene->cueTime > 100 && scene->cueTime < 140) {
                player->rotation.heading -= 16;
            }
            if (scene->cueTime == 150) {
                AdvanceEventSceneCue(1);
                scene->phase = 0;
            }
    }
}

/* 0x80102598 */
void SaulKadaRuinsEvent43_SpawnExplosions(EventScene *scene)
{
    uint32_t random;
    Model *model;
    if (scene->cueTime < 130 && (scene->cueTime & 3) == 0) {
        model = CreateCommonModel();
        if (model != 0) {
            model->flags = ENTITY_ACTIVE;
            model->type = 7;
            model->variant = 0;
            model->spawnFlags |= 2;
            random = NEXT_RANDOM2();
            model->position.components.x.parts.units = (random & 0xff) + 768;
            model->position.components.y.parts.units = -64;
            random = g_randomSeed = NEXT_RANDOM_SEED2(random);
            model->position.components.z.parts.units = (random & 0xff) + 384;
            random = g_randomSeed = NEXT_RANDOM_SEED2(random);
            model->spawn.values.spawnValue = ((random & 3) << 4) + 0x80;
            *(uint16_t *)&model->spawn.values.spawnValue2 = 0;
        }
    }
    if (scene->cueTime == 70) {
        model = CreateCommonModel();
        if (model != 0) {
            model->flags = ENTITY_ACTIVE;
            model->type = 7;
            model->variant = 1;
            model->spawnFlags |= 2;
            model->position.components.x.parts.units = 1024;
            model->position.components.y.parts.units = -64;
            model->position.components.z.parts.units = 512;
            model->spawn.values.spawnValue = 0x180;
            model->spawn.values.spawnValue2 = 4;
        }
    }
}

/* 0x8010215C */
void SaulKadaRuinsEvent43_LoadVoiceAndStart(EventScene *scene)
{
    Player *player = &g_player;
    void *track;
    int result;
    switch (scene->phase) {
        case 0:
            ResetSceneViewState();
            FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 0xfff, 0);
            StartScreenFade(FADE_OUT_TO_BLACK_FAST, 0);
            ResetAllMessageBoxes(1);
            scene->phase = 1;
        case 1:
            result = IsCurrentStreamStopped();
            if (result != 0 && g_screenFadeState.direction == 0) {
                scene->phase = 2;
                return;
            }
            break;
        case 2:
            result = TryEnterPlayerEventState();
            if (result == 0) {
                ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
                PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
                PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
                PLAYER_DATA(player)->scene.eyesHeld = 0;
                PLAYER_DATA(player)->scene.mouthHeld = 0;
                FIObjectPlaced(&g_player); /* frame interpolation */
                player->position.components.x.value = 0xfc270000;
                player->position.components.y.value = 0x100000;
                player->position.components.z.value = 0x2000000;
                player->rotation.heading = 3072;
                RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
                track = &scene->playerFace;
                InitializeDualMotionTrack(track, g_saulKadaRuinsEvent43PlayerEyeAnimations,
                                          g_saulKadaRuinsEvent43PlayerMouthAnimations);
                SetEyeAnimation(track, 0, 0);
                SetMouthAnimation(track, 0, 0);
                scene->phase = 3;
                return;
            }
            break;
        case 3:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
                QueueVoiceClipSeek(10);
                scene->phase = 4;
                return;
            }
            break;
        case 4:
            if ((g_discRequestFlags & DISC_SEEKING) == 0) {
                QueueDiscVoiceClip(10);
                scene->phase = 5;
                return;
            }
            break;
        case 5:
            result = IsCurrentStreamPlaying();
            if (result != 0) {
                BeginEventSceneTimeline(g_saulKadaRuinsEvent43CameraScript, g_saulKadaRuinsEvent43Timeline);
                AdvanceEventSceneTimeline();
                StartScreenFade(FADE_IN_FROM_BLACK_FAST, 0);
                RequestPlayerAnimation(1, 0, PLAYER_ANIMATION_RESTART);
                SaulKadaRuinsEvent43_SpawnStageModelRow();
                scene->step = 1;
                scene->phase = 0;
            }
    }
}

/* 0x801023FC */
void SaulKadaRuinsEvent43_LoadDataAndFinish(EventScene *scene)
{
    Player *player = &g_player;
    int result;
    switch (scene->phase) {
        case 0:
            RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
            result = IsCurrentStreamPlaying();
            if (result != 0) {
                BeginCurrentStreamFade(8);
            }
            StartScreenFade(FADE_OUT_TO_BLACK_FAST, 0);
            scene->phase = 1;
            return;
        case 1:
            result = IsCurrentStreamStopped();
            if (result != 0 && g_screenFadeState.direction == 0 &&
                AreAudioChannelFadesDone(AUDIO_CHANNELS_ALL_STREAMS) != 0) {
                ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
                scene->phase = 2;
                return;
            }
            break;
        case 2:
            QueueDiscFile(0xca);
            scene->phase = 3;
            return;
        case 3:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
                StartScreenFade(FADE_IN_FROM_BLACK_FAST, 0);
                g_modelBufferIndex ^= 1;
                SelectActorRenderBuffer();
                SpawnStageEntities(g_saulKadaRuinsEvent43Entities, 2);
                ReleasePlayerFromEvent();
                RestoreSceneControlLock();
                player->airborne = 0;
                FIObjectPlaced(&g_player); /* frame interpolation */
                player->position.components.x.value = 0;
                player->position.components.y.value = 0x100000;
                player->position.components.z.value = 0x2000000;
                player->rotation.heading = 3072;
                FICameraCut(); /* frame interpolation */
                g_playerLookPitch = 0;
                PlaySoundAlways(MUSIC_SAUL_KADA_RUINS);
                FinishEventScene();
            }
    }
}

/* 0x801077AC */
EventStep g_saulKadaRuinsEvent43Timeline[6] = {
    EVENT_STEP(0, 0, 80, SaulKadaRuinsEvent43_SpawnExplosions),
    EVENT_STEP(0, 1, EVENT_UNTIL_TOLD, SaulKadaRuinsEvent43_RunPlayerFromExplosions),
    EVENT_STEP(0, 2, 60, SaulKadaRuinsEvent43_ChangePlayerFace),
    EVENT_STEP(0, 3, EVENT_UNTIL_TOLD, SaulKadaRuinsEvent43_PlaceServbots),
    EVENT_STEP(0, 4, 630, SaulKadaRuinsEvent43_PlacePlayer),
    EVENT_END,
};

/* clang-format off */
/* 0x80107680 */
EntitySpawn g_saulKadaRuinsEvent43Entities[2] = {
    { ENTITY_ACTIVE, 3, SPAWN_COMMON_UNIT, 0x00, 0x02, 0, 0, 0, { 7, 0, 0, 0 }, 0, 0, 0, 0 },
    { ENTITY_ACTIVE, 4, SPAWN_SMALL   , 0x00, 0x15, 0, 0, 0, { 0, 0, 0, 0 }, 0, 0, 0, 0 },
};
/* clang-format on */

/* 0x80107850 */
SaulKadaModelRowSpot g_saulKadaRuinsEvent43ModelRowSpots[3] = {
    { 1376, -736, 1152, 0 },
    { 1296, -704, 720, 0 },
    { 1616, -224, 864, 0 },
};

/* 0x80102A90 */
void SaulKadaRuinsEvent43_SpawnStageModelRow(void)
{
    Model *model;
    int i = 0;
    do {
        model = CreateStageModel();
        if (model != 0) {
            model->flags = ENTITY_ACTIVE;
            model->type = 3;
            model->variant = 0x20;
            model->position.coordinates.x.parts.units = g_saulKadaRuinsEvent43ModelRowSpots[i].x;
            model->position.coordinates.y.parts.units = g_saulKadaRuinsEvent43ModelRowSpots[i].y;
            model->position.coordinates.z.parts.units = g_saulKadaRuinsEvent43ModelRowSpots[i].z;
            model->rotation.heading = ANGLE_180;
            model->spawn.settings.spawnSetting = 0;
            model->spawn.settings.spawnSetting2 = 0;
            model->spawn.values.spawnValue2 = 0x50;
        }
        i++;
    } while (i < 3);
}

/* 0x801029F0 */
void SaulKadaRuinsEvent43_PlacePlayer(EventScene *scene)
{
    Player *player = &g_player;
    if (scene->phase == 0) {
        FIObjectPlaced(&g_player); /* frame interpolation */
        player->position.components.x.value = 0xfc000000;
        player->position.components.y.value = 0x100000;
        player->position.components.z.value = 0x2000000;
        player->rotation.heading = 3072;
        scene->phase++;
    }
    if (scene->cueTime == 5) {
        RequestPlayerAnimation(0x85, 0, PLAYER_ANIMATION_RESTART);
    }
    if (scene->cueTime == 35) {
        RequestPlayerAnimation(0x86, 0, PLAYER_ANIMATION_RESTART);
    }
}
