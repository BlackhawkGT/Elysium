#include "angles.h"
#include "area_transition.h"
#include "camera.h"
#include "controller.h"
#include "controller_views.h"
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
#include "game_bin_gameplay.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "game_player_animation.h"
#include "game_player_status.h"
#include "item_ids.h"
#include "items.h"
#include "main_disc.h"
#include "main_state_words.h"
#include "main_video_task.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "player.h"
#include "player_functions.h"
#include "player_views.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_event_effects.h"
#include "scene_functions.h"
#include "scene_spawn_helpers.h"
#include "ps1_libc.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "townsperson.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"

/* 0x800EF2AC */
void RunEventTimelineWithActorCues(EventScene *scene)
{
    void (*cueFunction)(void *scene);
    scene->actorTimeData.actor.actorPart = scene->part;
    scene->actorTimeData.actor.actorCue = scene->cue;
    scene->actorTimeData.actor.actorTime = scene->cueTime;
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
}

/* 0x800ED918 */
void Stage53Event62_SpawnModelBurst(short *position)
{
    Model *model;
    unsigned int i;
    short *spot;
    spot = g_stage53Event62BurstSpots[0];
    i = 2;
    do {
        model = CreateCommonModel();
        if (model != 0) {
            model->flags = 1;
            model->type = 7;
            model->subtype = 0;
            model->variant = 0x10;
            model->spawnFlags |= 2;
            model->position.components.x.value = WORLD_UNITS(position[0] + spot[0]);
            model->position.components.y.value = WORLD_UNITS(position[1] + spot[1]);
            model->position.components.z.value = WORLD_UNITS(position[2] + spot[2]);
            model->spawn.values.spawnValue = spot[3];
            model->spawn.values.spawnValue2 = 0;
        }
        spot += 4;
    } while (i-- > 0);
    spot = (short *)g_stage53Event62BurstVelocities;
    i = 3;
    do {
        model = CreateStageModel();
        if (model != 0) {
            model->flags = 1;
            model->type = 0x26;
            model->subtype = 0;
            model->variant = 2;
            model->spawnFlags |= 2;
            model->position.components.x.value = WORLD_UNITS(position[0]);
            model->position.components.y.value = WORLD_UNITS(position[1]);
            model->position.components.z.value = WORLD_UNITS(position[2]);
            model->rotation.heading = spot[3];
            memcpy(&model->velocity, spot, sizeof(g_stage53Event62BurstVelocities[0]));
            model->travelHeadingData.timer = 240;
        }
        model = CreateStageModel();
        if (model != 0) {
            model->flags = 1;
            model->type = 0x26;
            model->subtype = 0;
            model->variant = 1;
            model->spawnFlags |= 2;
            model->position.components.x.value = WORLD_UNITS(position[0]);
            model->position.components.y.value = WORLD_UNITS(position[1]);
            model->position.components.z.value = WORLD_UNITS(position[2]);
            model->rotation.heading = spot[3];
            memcpy(&model->velocity, spot, sizeof(g_stage53Event62BurstVelocities[0]));
        }
        spot += 4;
    } while (i-- > 0);
}

/* 0x800ED024 */
void Stage53Event62_StartAndSpawnSmoke(EventScene *scene)
{
    Player *player = &g_player;
    uint8_t sceneFlags;
    switch (scene->phase) {
        case 0:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            BeginEventSceneTimeline(g_stage53Event62CameraScript, g_stage53Event62Timeline);
            StartCameraShake(CAMERA_SHAKE_IF_STRONGER, 64, 0);
            ResetSceneViewState();
            player->flags &= ~ENTITY_VISIBLE;
            scene->flags |= EVENT_SKIP_LOCKED;
            SetPendingDiscFileSeek(-1);
            Stage53_SpawnRisingSmoke(g_stage53Event62SmokeSpot1, 0x1c, 0);
            Stage53_SpawnRisingSmoke(g_stage53Event62SmokeSpot2, 0x1c, 0);
            Stage53_SpawnRisingSmoke(g_stage53Event62SmokeSpot3, 0x1c, 0);
            AdvanceEventSceneTimeline();
            scene->phase++;
        case 1:
            if (TryEnterPlayerEventState() == 0) {
                PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
                PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
                PLAYER_DATA(player)->scene.eyesHeld = 0;
                PLAYER_DATA(player)->scene.mouthHeld = 0;
                FIObjectPlaced(&g_player); /* frame interpolation */
                player->position.components.x.value = 0;
                player->position.components.y.value = 0;
                player->position.components.z.value = 0;
                player->rotation.heading = 0;
                RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
                PlayVoiceClip(0xc);
                scene->phase++;
            }
            break;
        case 2:
            if (IsCurrentStreamPlaying() == 0) {
                return;
            }
            sceneFlags = scene->flags;
            EVENT_START_STEP(scene, 1);
            scene->flags = sceneFlags & ~EVENT_SKIP_LOCKED;
            return;
    }
}

/* 0x800ED260 */
void Stage53Event62_ChangeStageAndFinish(EventScene *scene)
{
    Player *player;
    AreaTransition *transition = &g_areaTransition;
    switch (scene->phase) {
        case 0:
            HideMissionBanner();
            StartCameraShake(CAMERA_SHAKE_FORCE, 0, 0);
            StartVibration(0, VIBRATION_STOP);
            if (IsCurrentStreamPlaying() != 0) {
                BeginCurrentStreamFade(8);
            }
            if ((scene->flags & EVENT_SKIPPED) == 0) {
                StartScreenFade(FADE_OUT_TO_BLACK, 0);
            }
            scene->phase++;
        case 1:
            if (IsCurrentStreamStopped() != 0 && g_screenFadeDirection == 0) {
                transition->state = 2;
                transition->placement = 0;
                transition->doorId = 0;
                transition->doorParam = 0;
                transition->stage = 9;
                transition->area = 0;
                transition->posX = 0;
                transition->posY = 0;
                transition->posZ = 0;
                transition->angle = 0;
                transition->fadeIn = 0x12;
                transition->fadeOut = 2;
                scene->phase++;
            }
            break;
        case 2:
            if (transition->state != 0) {
                return;
            }
            ReleasePlayerFromEvent();
            RestoreSceneControlLock();
            player = &g_player;
            player->airborne = 0;
            player->holdAnimation = 0;
            player->flags |= ENTITY_VISIBLE;
            IncrementSceneCommandCounter();
            FinishEventScene();
            return;
    }
}

/* 0x800EDB5C */
void Stage53_SpawnRisingSmoke(short *position, uint8_t variant, uint16_t spawnValue2)
{
    int z;
    Model *model;
    model = CreateStageModel();
    if (model != 0) {
        model->flags = 1;
        model->spawnFlags |= 2;
        model->type = 3;
        model->subtype = 0;
        model->variant = variant;
        model->position.components.x.value = (uint32_t)(int32_t)*position << 16;
        model->position.components.y.value = (uint32_t)(int32_t)position[1] << 16;
        z = position[2];
        model->spawn.settings.spawnSetting = 0;
        model->spawn.settings.spawnSetting2 = 0;
        model->position.components.z.value = (uint32_t)z << 16;
        model->spawn.values.spawnValue2 = spawnValue2;
    }
}

/* 0x800ED544 */
void Stage53Event62_ExplodeThenShowMissionBanner(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->cueTime) {
        case 0:
            StartCameraShake(CAMERA_SHAKE_FORCE, 0, 0);
            g_playerFlags |= ENTITY_VISIBLE;
            ReleasePlayerFromEvent();
            scene->phase = 0;
            scene->counter = 0;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = 0;
            player->position.components.y.value = WORLD_UNITS(-1664);
            player->position.components.z.value = WORLD_UNITS(768);
            player->rotation.heading = ANGLE_90;
            break;
        case 5:
            scene->actorTimeData.actor.speaker = 3;
            Stage53Event62_SpawnModelBurst(g_stage53Event62BurstSpot1);
            break;
        case 18:
            Stage53Event62_SpawnModelBurst(g_stage53Event62BurstSpot2);
            break;
        case 12:
        case 28:
            Stage53Event62_SpawnModelBurst(g_stage53Event62BurstSpot1);
            break;
        case 32:
            Stage53_SpawnRisingSmoke(g_stage53Event62BurstSpot1, 0x13, 0);
            break;
        case 69:
            scene->actorTimeData.actor.speaker = 0;
            break;
        case 200:
            scene->phase = 1;
    }
    if ((g_controller1Pressed & PAD_R1) != 0) {
        scene->phase = 10;
    }
    switch (scene->phase) {
        case 0:
            return;
        case 1:
            if (IsCurrentStreamPlaying() != 0) {
                BeginCurrentStreamFade(4);
            }
            scene->phase++;
        case 2:
            if (IsCurrentStreamStopped() != 0) {
                scene->phase++;
                return;
            }
            break;
        case 3:
            if (TryEnterPlayerEventState() == 0) {
                PlayVoiceClip(0xff01);
                /* The mission banner uses a different text index in each version. */
                ShowMissionBanner(g_englishVersion ? 68 : 64, 48, 2);
                RequestPlayerAnimation(0x56, 0, PLAYER_ANIMATION_RESTART);
                scene->flags |= EVENT_SKIP_LOCKED;
                scene->phase++;
                return;
            }
            break;
        case 4:
            if (IsCurrentStreamPlaying() == 0) {
                return;
            }
            scene->flags &= ~EVENT_SKIP_LOCKED;
            scene->phase++;
        case 5:
            if (IsCurrentStreamStopped() != 0) {
                RequestPlayerAnimation(0x57, 0, PLAYER_ANIMATION_RESTART);
                scene->phase++;
                return;
            }
            break;
        case 6:
            if (scene->counter++ > 30) {
                HideMissionBanner();
                scene->counter = 0;
                scene->phase++;
                return;
            }
            break;
        case 7:
            PlayVoiceClip(0x12);
            scene->flags |= EVENT_SKIP_LOCKED;
            scene->phase++;
        case 8:
            if (IsCurrentStreamPlaying() == 0) {
                return;
            }
            scene->flags &= ~EVENT_SKIP_LOCKED;
            scene->phase++;
        case 9:
            switch (scene->counter) {
                case 20:
                    scene->actorTimeData.actor.speaker = 2;
                    break;
                case 65:
                    scene->actorTimeData.actor.speaker = 0;
                    break;
                case 85:
                    scene->actorTimeData.actor.speaker = 2;
                    break;
                case 199:
                    scene->actorTimeData.actor.speaker = 0;
                    break;
                case 219:
                    scene->actorTimeData.actor.speaker = 2;
                    break;
                case 281:
                    scene->actorTimeData.actor.speaker = 0;
                    break;
                case 301:
                    scene->phase = 10;
                    break;
            }
            scene->counter++;
            return;
        case 10:
            AdvanceEventSceneCue(1);
    }
}

/* 0x800EF400 */
/* Each row holds the x, y and z offsets and the spawn value. */
int16_t g_stage53Event62BurstSpots[3][4] = {
    /* 0 */ { 0, 0, 0, 480 },
    /* 1 */ { 384, -480, 0, 256 },
    /* 2 */ { -512, 384, 0, 192 },
};

/* 0x800EF418 */
/* Each row holds a velocity and a heading. */
Stage53BurstVelocity g_stage53Event62BurstVelocities[4] = {
    /* 0 */ { 0, -768, -256, 1024 },
    /* 1 */ { 0, -1024, -64, 0 },
    /* 2 */ { 0, -256, -512, 2048 },
    /* 3 */ { 0, 0, -384, 0 },
};

/* JP 0x800EF3AC; US 0x800EF3C0 */
EventStep g_stage53Event62Timeline[4] = {
    EVENT_STEP(0, 0, 355, DoNothing),
    EVENT_STEP(0, 1, EVENT_UNTIL_TOLD, Stage53Event62_WhiteOutAndChangeArea),
    EVENT_STEP(0, 2, EVENT_UNTIL_TOLD, Stage53Event62_ExplodeThenShowMissionBanner),
    EVENT_END,
};

/* 0x800ED3F0 */
void Stage53Event62_WhiteOutAndChangeArea(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    switch (scene->cueTime) {
        case 0:
            scene->phase = 0;
            scene->counter = 0;
            break;
        case 50:
            break;
        case 203:
            StartScreenFade(FADE_OUT_TO_WHITE, 0);
            scene->phase = 1;
            break;
    }
    switch (scene->phase) {
        case 0:
            break;
        case 1:
            if (g_screenFadeDirection != 0) {
                return;
            }
            scene->phase++;
        case 2:
            if (scene->counter++ <= 38) {
                return;
            }
            scene->phase++;
        case 3:
            transition->state = -1;
            transition->placement = 0;
            transition->doorId = 0;
            transition->doorParam = 0;
            transition->stage = 0x53;
            transition->area = 0;
            transition->posX = 0;
            transition->posY = -1664;
            transition->posZ = 768;
            transition->angle = ANGLE_90;
            transition->fadeIn = 0xff;
            transition->fadeOut = 0xff;
            StartScreenFade(FADE_IN_FROM_WHITE, 0);
            AdvanceEventSceneCue(1);
            break;
    }
}
