#include "angles.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "camera.h"
#include "colors.h"
#include "controller.h"
#include "dialogue_event.h"
#include "draw_env.h"
#include "effect_sprite.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_spawn.h"
#include "entity_views.h"
#include "event_scene.h"
#include "event_scene_render.h"
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_bin_functions.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "game_player_status.h"
#include "gameplay_state.h"
#include "gpu_primitives.h"
#include "item_ids.h"
#include "items.h"
#include "load_game_screen.h"
#include "main_disc.h"
#include "main_resource_updates.h"
#include "main_state_words.h"
#include "main_video_task.h"
#include "map_piece.h"
#include "menu_data.h"
#include "menu_functions.h"
#include "message_data.h"
#include "message_functions.h"
#include "minimap_runtime_state.h"
#include "models_misc.h"
#include "packet_tags.h"
#include "player.h"
#include "player_functions.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_turn.h"
#include "player_views.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "screen_fade_state.h"
#include "shop_menu.h"
#include "ps1_libc.h"
#include "sound_names.h"
#include "stage54_scene_render.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "sulphur_bottom_deck_event_59_steps.h"
#include "townsperson.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"
#include "yosyonke_gallery.h"
#include "zimmerman_glyde_gun.h"

/* 0x800EDF2C */
void Stage54Event6F_Part1Cue0(EventScene *scene)
{
    switch (scene->phase) {
        case 0:
            /* Stage54Event6F_Part0Cue2 loaded this clip during the area change. */
            QueueDiscVoiceClip(4);
            scene->phase++;
            break;
        case 1:
            if (IsCurrentStreamPlaying() != 0) {
                AdvanceEventSceneCue(1);
                scene->phase = 0;
                scene->entitiesData.headers[1]->phase = 1;
                scene->flags &= ~EVENT_SKIP_LOCKED;
                return;
            }
            break;
    }
}

/* 0x800EE048 */
void Stage54Event6F_Part1Cue2(EventScene *scene)
{
    if (scene->cueTime == 40) {
        PlaySoundAlways(MUSIC_KITO_VILLAGE);
    }
    if (scene->cueTime == 190) {
        scene->entitiesData.headers[5]->step = 1;
        return;
    }
    if (scene->cueTime == 220) {
        scene->entitiesData.headers[4]->phase = 2;
        return;
    }
    if (scene->cueTime == 300) {
        scene->entitiesData.headers[1]->step = 1;
        scene->entitiesData.headers[1]->phase = 0;
        scene->entitiesData.headers[5]->state = 2;
        scene->entitiesData.headers[4]->state = 2;
        return;
    }
    if (scene->cueTime >= 334) {
        scene->phase = 0;
        AdvanceEventSceneCue(1);
        scene->entitiesData.bodies[1]->position.components.x.value = WORLD_UNITS(634);
        scene->entitiesData.bodies[1]->position.components.y.value = 0;
        scene->entitiesData.bodies[1]->position.components.z.value = WORLD_UNITS(-448);
        scene->entitiesData.bodies[2]->position.components.x.value = WORLD_UNITS(528);
        scene->entitiesData.bodies[2]->position.components.y.value = WORLD_UNITS(-6);
        scene->entitiesData.bodies[2]->position.components.z.value = WORLD_UNITS(-448);
        scene->entitiesData.bodies[3]->position.components.x.value = WORLD_UNITS(426);
        scene->entitiesData.bodies[3]->position.components.y.value = WORLD_UNITS(2);
        scene->entitiesData.bodies[3]->position.components.z.value = WORLD_UNITS(-432);
    }
}

/* 0x800EE16C */
void Stage54Event6F_Part1Cue3(EventScene *scene)
{
    switch (scene->phase) {
        case 0:
            if (scene->cueTime == 256) {
                scene->entitiesData.headers[1]->step = 2;
                scene->entitiesData.headers[1]->phase = 0;
                scene->phase++;
            }
            break;
        case 1:
            if (scene->cueTime == 420) {
                scene->phase = 0;
                AdvanceEventSceneCue(1);
                return;
            }
            break;
    }
}

/* 0x800EE584 */
void Stage54Event6F_Part2Cue4(EventScene *scene)
{
    switch (scene->cueTime) {
        case 10:
            scene->entitiesData.headers[0]->step = 2;
            scene->entitiesData.headers[0]->phase = 0;
            break;
        case 95:
            scene->entitiesData.headers[1]->step = 3;
            scene->entitiesData.headers[1]->phase = 0;
            break;
        case 200:
            scene->entitiesData.headers[2]->step = 2;
            scene->entitiesData.headers[2]->phase = 0;
            scene->entitiesData.bodies[2]->position.components.y.value = 0;
            break;
        case 210:
            scene->entitiesData.headers[2]->step = 2;
            scene->entitiesData.headers[2]->phase = 1;
            scene->entitiesData.bodies[2]->position.components.y.value = 0;
            break;
        case 292:
            scene->entitiesData.headers[2]->step = 3;
            scene->entitiesData.headers[2]->phase = 0;
            break;
        case 298:
            scene->entitiesData.headers[0]->step = 3;
            scene->entitiesData.headers[0]->phase = 0;
            scene->entitiesData.headers[1]->step = 4;
            scene->entitiesData.headers[1]->phase = 0;
            break;
        case 485:
            scene->phase = 0;
            AdvanceEventSceneCue(1);
            break;
    }
}

/* 0x800EE6D8 */
void Stage54Event6F_Part2Cue5(EventScene *scene)
{
    switch (scene->cueTime) {
        case 6:
            scene->entitiesData.headers[0]->step = 4;
            scene->entitiesData.headers[0]->phase = 0;
            scene->entitiesData.headers[1]->step = 5;
            scene->entitiesData.headers[1]->phase = 0;
            FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 0xfff, 0);
            break;
        case 25:
            scene->entitiesData.headers[2]->step = 4;
            scene->entitiesData.headers[2]->phase = 0;
            return;
    }
}

/* 0x800EE768 */
void Stage54Event6F_Part2Cue6(EventScene *scene)
{
    switch (scene->cueTime) {
        case 1:
            scene->entitiesData.headers[1]->step = 6;
            scene->entitiesData.headers[1]->phase = 0;
            break;
        case 30:
            scene->entitiesData.headers[0]->step = 5;
            scene->entitiesData.headers[0]->phase = 0;
            scene->entitiesData.headers[2]->step = 5;
            scene->entitiesData.headers[2]->phase = 0;
            break;
        case 120:
            scene->entitiesData.headers[0]->step = 6;
            scene->entitiesData.headers[0]->phase = 0;
            break;
        case 340:
            scene->entitiesData.headers[1]->step = 7;
            scene->entitiesData.headers[1]->phase = 0;
            break;
        case 505:
            scene->entitiesData.headers[0]->step = 7;
            scene->entitiesData.headers[0]->phase = 0;
            break;
        case 655:
            scene->entitiesData.headers[2]->step = 5;
            scene->entitiesData.headers[2]->phase = 6;
            break;
        case 840:
            scene->entitiesData.headers[3]->step = 2;
            scene->entitiesData.headers[3]->phase = 2;
            break;
        case 960:
            AdvanceEventSceneCue(1);
            break;
    }
}

/* 0x800EDA14 */
void Stage54Event6F_RunSkippableTimeline(EventScene *scene)
{
    void (*cueFunction)(void *scene);
    if (scene->timeline->part != 0xff) {
        cueFunction = scene->timeline->run;
        if (cueFunction != 0) {
            cueFunction(scene);
        }
        if (TrySkipEventScene() != 0 && g_drawBufferIndex != 0) {
            FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 0xfff, 0);
            StartScreenFade(FADE_DIM_TO_BLACK, 0);
            EVENT_START_STEP(scene, 2);
        }
    } else {
        EVENT_START_STEP(scene, 2);
    }
    AdvanceEventSceneTimeline();
}

/* 0x800EDB74 */
void Stage54Event6F_Part0Cue1(EventScene *scene)
{
    if (scene->cueTime == 400) {
        (scene->entitiesData.bodies[1] != 0 ? scene->entitiesData.bodies[1] : &g_emptyEntity)->state = 2;
    } else if (scene->cueTime == 520) {
        AdvanceEventSceneCue(1);
        scene->entitiesData.headers[2]->state = 2;
    }
}

/* 0x800ED8AC */
void Stage54Event6F_LoadVoiceAndStart(EventScene *scene)
{
    Player *player = &g_player;
    uint8_t *data = scene->actorTimeData.data.bytes;
    switch (scene->phase) {
        case 0:
            ResetSceneRuntimeState();
            FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 0xfff, 0);
            ResetAllMessageBoxes(1);
            scene->phase = 1;
            return;
        case 1:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
            PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
            player->flags &= ~ENTITY_VISIBLE;
            BeginEventSceneTimeline(g_stage54Event6FCameraScript, g_stage54Event6FTimeline);
            AdvanceEventSceneTimeline();
            scene->phase = 2;
            return;
        case 2:
            if (AreAudioChannelFadesDone(AUDIO_CHANNELS_ALL_STREAMS) != 0 &&
                (g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
                QueueVoiceClipSeek(3);
                scene->phase = 3;
                return;
            }
            break;
        case 3:
            if ((g_discRequestFlags & DISC_SEEKING) == 0) {
                QueueDiscVoiceClip(3);
                scene->phase = 4;
                return;
            }
            break;
        case 4:
            if (IsCurrentStreamPlaying() != 0) {
                scene->step = 1;
                scene->phase = 0;
                data[4] = 0;
                data[5] = 0x80;
            }
    }
}

/* 0x800EE1FC */
void Stage54Event6F_Part1Cue4(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    if (scene->cueTime == 30) {
        scene->entitiesData.headers[2]->step = 1;
        scene->entitiesData.headers[2]->phase = 0;
    }
    if (scene->cueTime == 224) {
        scene->entitiesData.headers[3]->step = 1;
        scene->entitiesData.headers[3]->phase = 0;
        return;
    }
    if (scene->cueTime == 325) {
        scene->entitiesData.headers[3]->step = 2;
        scene->entitiesData.headers[3]->phase = 0;
        return;
    }
    if (scene->cueTime > 365) {
        switch (scene->phase) {
            case 0:
                if (IsCurrentStreamStopped() != 0) {
                    scene->phase = 1;
                    scene->flags |= EVENT_SKIP_LOCKED;
                    return;
                }
                break;
            case 1:
                if (g_screenFadeDirection == 0) {
                    scene->phase++;
                    StartScreenFade(FADE_OUT_TO_BLACK_FAST, 0);
                    return;
                }
                break;
            case 2:
                if (g_screenFadeDirection == 0) {
                    transition->state = 2;
                    transition->placement = 0;
                    transition->doorId = 0;
                    transition->doorParam = 0;
                    transition->stage = 0x54;
                    transition->area = 2;
                    transition->posX = 0;
                    transition->posY = 0;
                    transition->posZ = 0;
                    transition->angle = 0;
                    transition->fadeIn = 0x12;
                    transition->fadeOut = 0xff;
                    scene->phase++;
                    return;
                }
                break;
            case 3:
                if (transition->state == 0 && (g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0 &&
                    g_screenFadeDirection == 0) {
                    QueueVoiceClipSeek(5);
                    StartScreenFade(FADE_IN_FROM_BLACK, 0);
                    scene->phase = 4;
                    return;
                }
                break;
            case 4:
                if ((g_discRequestFlags & DISC_SEEKING) == 0 && g_screenFadeDirection == 0) {
                    scene->phase = 0;
                    scene->flags &= ~EVENT_SKIP_LOCKED;
                    AdvanceEventSceneCue(1);
                }
        }
    }
}

/* 0x800EE970 */
void Stage54Event6F_Part2Cue8(EventScene *scene)
{
    int brightness;
    uint8_t *data = scene->actorTimeData.data.bytes;
    if (scene->cueTime < 150) {
        if ((signed char)data[4] >= 0) {
            data[4] += 2;
        } else {
            data[4] = 0x80;
        }
    } else if (scene->phase == 0) {
        StartScreenFade(FADE_OUT_TO_BLACK, 0);
        scene->phase++;
    } else if ((signed char)g_screenFadeDirection == 0) {
        scene->phase = 0;
        AdvanceEventSceneCue(1);
    }
    brightness = data[4];
    DrawEventSpriteById(EVENT_SPRITE_THE_END,
                        (uint32_t)brightness << 16 | (uint32_t)brightness << 8 | (uint32_t)brightness, 6,
                        EVENT_SPRITE_OWN_POSITION);
}

/* 0x800EE8C0 */
void Stage54Event6F_Part2Cue7(EventScene *scene)
{
    switch (scene->cueTime) {
        case 70:
            scene->entitiesData.headers[4]->step = 0;
            scene->entitiesData.headers[4]->phase = 1;
            break;
        case 110:
            scene->entitiesData.headers[5]->step = 0;
            scene->entitiesData.headers[5]->phase = 1;
            break;
        case 210:
            scene->entitiesData.headers[4]->state = 2;
            scene->entitiesData.headers[5]->state = 2;
            break;
        case 450:
            AdvanceEventSceneCue(1);
            break;
    }
}

/* 0x800EDBCC */
void Stage54Event6F_Part0Cue2(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    Model *model;
    switch (scene->phase) {
        case 0:
            if (scene->cueTime == 1) {
                scene->entitiesData.headers[0]->phase = 1;
                scene->phase++;
                model = CreateStageModel();
                if (model != 0) {
                    model->flags = 1;
                    model->type = 0x67;
                    model->subtype = 0;
                    model->variant = 0;
                    model->statsRow = 0;
                    model->position.components.x.value = 0;
                    model->position.components.y.value = 0;
                    model->position.components.z.value = 0;
                    model->spawn.settings.spawnSetting = 0;
                    model->spawn.settings.spawnSetting2 = 0;
                    model->spawn.values.spawnValue2 = 0;
                    ROCKET_EXHAUST_DATA(model)->owner = scene->entitiesData.actors[0];
                }
                model = CreateStageModel();
                if (model != 0) {
                    model->flags = 1;
                    model->type = 0x67;
                    model->subtype = 0;
                    model->variant = 1;
                    model->statsRow = 0;
                    model->position.components.x.value = 0;
                    model->position.components.y.value = 0;
                    model->position.components.z.value = 0;
                    model->spawn.settings.spawnSetting = 0;
                    model->spawn.settings.spawnSetting2 = 0;
                    model->spawn.values.spawnValue2 = 0;
                    ROCKET_EXHAUST_DATA(model)->owner = scene->entitiesData.actors[0];
                }
            }
            break;
        case 1:
            if (scene->cueTime == 100) {
                scene->entitiesData.headers[0]->phase = 2;
                scene->phase++;
                model = CreateStageModel();
                if (model != 0) {
                    model->flags = 1;
                    model->type = 0x67;
                    model->subtype = 0;
                    model->variant = 2;
                    model->statsRow = 0;
                    model->position.components.x.value = 0;
                    model->position.components.y.value = 0;
                    model->position.components.z.value = 0;
                    model->spawn.settings.spawnSetting = 0;
                    model->spawn.settings.spawnSetting2 = 0;
                    model->spawn.values.spawnValue2 = 0;
                    ROCKET_EXHAUST_DATA(model)->owner = scene->entitiesData.actors[0];
                }
                model = CreateStageModel();
                if (model != 0) {
                    model->flags = 1;
                    model->type = 0x67;
                    model->subtype = 0;
                    model->variant = 4;
                    model->statsRow = 0;
                    model->position.components.x.value = 0;
                    model->position.components.y.value = 0;
                    model->position.components.z.value = 0;
                    model->spawn.settings.spawnSetting = 0;
                    model->spawn.settings.spawnSetting2 = 0;
                    model->spawn.values.spawnValue2 = 0;
                    ROCKET_EXHAUST_DATA(model)->owner = scene->entitiesData.actors[0];
                }
            }
            break;
        case 2:
            if (scene->cueTime == 120 && (model = CreateStageModel()) != 0) {
                model->flags = 1;
                model->type = 0x67;
                model->subtype = 0;
                model->variant = 3;
                model->statsRow = 0;
                model->position.components.x.value = 0;
                model->position.components.y.value = 0;
                model->position.components.z.value = 0;
                model->spawn.settings.spawnSetting = 0;
                model->spawn.settings.spawnSetting2 = 0;
                model->spawn.values.spawnValue2 = 0;
                ROCKET_EXHAUST_DATA(model)->owner = scene->entitiesData.actors[0];
            }
            if (scene->cueTime > 200 && g_screenFadeDirection == 0) {
                scene->phase++;
                scene->flags |= EVENT_SKIP_LOCKED;
                StartScreenFade(FADE_OUT_TO_BLACK_FAST, 0);
                return;
            }
            break;
        case 3:
            if (g_screenFadeDirection == 0) {
                transition->state = 2;
                transition->placement = 0;
                transition->doorId = 0;
                transition->doorParam = 0;
                transition->stage = 0x54;
                transition->area = 1;
                transition->posX = 0;
                transition->posY = -1;
                transition->posZ = 0;
                transition->angle = 0;
                transition->fadeIn = 0x12;
                transition->fadeOut = 0xff;
                scene->phase++;
                return;
            }
            break;
        case 4:
            if (transition->state == 0 && (g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0 &&
                g_screenFadeDirection == 0) {
                QueueVoiceClipSeek(4);
                StartScreenFade(FADE_IN_FROM_BLACK, 0);
                scene->phase++;
                return;
            }
            break;
        case 5:
            if ((g_discRequestFlags & DISC_SEEKING) == 0 && g_screenFadeDirection == 0) {
                scene->phase = 0;
                AdvanceEventSceneCue(1);
            }
    }
}

/* 0x800EE488 */
void Stage54Event6F_Part2Cue2(EventScene *scene)
{
    switch (scene->cueTime) {
        case 2:
            scene->entitiesData.headers[2]->phase = 1;
            break;
        case 80:
            scene->entitiesData.headers[1]->step = 1;
            scene->entitiesData.headers[1]->phase = 0;
            return;
    }
}

/* 0x800EDAB0 */
void Stage54Event6F_FadeOutAndFinish(EventScene *scene)
{
    uint8_t *playerFlags = &g_playerFlags;
    switch (scene->phase) {
        case 0:
            if (IsCurrentStreamPlaying() != 0) {
                BeginCurrentStreamFade(8);
            }
            scene->phase++;
            break;
        case 1:
            if (g_screenFadeState.direction == 0) {
                if (AreAudioChannelFadesDone(AUDIO_CHANNELS_ALL_STREAMS) != 0) {
                    *playerFlags |= ENTITY_VISIBLE;
                    ReleasePlayerFromEvent();
                    RestoreSceneControlLock();
                    FinishEventScene();
                    return;
                }
            }
            break;
    }
}

/* 0x800EDFC4 */
void Stage54Event6F_Part1Cue1(EventScene *scene)
{
    switch (scene->phase) {
        case 0:
            if (scene->cueTime > 140) {
                scene->phase++;
                scene->entitiesData.headers[0]->phase = 1;
            }
            break;
        case 1:
            if (scene->cueTime > 260) {
                scene->phase = 0;
                scene->entitiesData.headers[0]->phase = 4;
                AdvanceEventSceneCue(1);
                return;
            }
            break;
    }
}

/* 0x800EE408 */
void Stage54Event6F_Part2Cue0(EventScene *scene)
{
    switch (scene->phase) {
        case 0:
            /* Stage54Event6F_Part1Cue4 loaded this clip during the area change. */
            QueueDiscVoiceClip(5);
            scene->phase++;
            break;
        case 1:
            if (IsCurrentStreamPlaying() != 0) {
                AdvanceEventSceneCue(1);
                scene->phase = 0;
                return;
            }
            break;
    }
}

/* 0x800EE4D0 */
void Stage54Event6F_Part2Cue3(EventScene *scene)
{
    switch (scene->cueTime) {
        case 2:
            scene->entitiesData.headers[2]->step = 1;
            scene->entitiesData.headers[2]->phase = 0;
            scene->entitiesData.bodies[2]->position.components.x.value = 0;
            scene->entitiesData.bodies[2]->position.components.y.value = WORLD_UNITS(-16);
            scene->entitiesData.bodies[2]->position.components.z.value = WORLD_UNITS(-664);
            scene->entitiesData.bodies[2]->rotation.heading = 0;
            break;
        case 53:
            scene->entitiesData.headers[0]->step = 1;
            scene->entitiesData.headers[0]->phase = 1;
            return;
        case 75:
            scene->entitiesData.headers[1]->step = 2;
            scene->entitiesData.headers[1]->phase = 0;
            return;
    }
}

/* 0x800EE480 */
void Stage54Event6F_Part2Cue1(void *unused)
{
}

/* JP 0x800F64C4; US 0x800F639C */
/* The last step ends the timeline. A time of -1 waits for a cue to move on. */
EventStep g_stage54Event6FTimeline[18] = {
    EVENT_STEP(0, 0, 150, DoNothing),
    EVENT_STEP(0, 1, EVENT_UNTIL_TOLD, Stage54Event6F_Part0Cue1),
    EVENT_STEP(0, 2, EVENT_UNTIL_TOLD, Stage54Event6F_Part0Cue2),
    EVENT_STEP(1, 0, EVENT_UNTIL_TOLD, Stage54Event6F_Part1Cue0),
    EVENT_STEP(1, 1, EVENT_UNTIL_TOLD, Stage54Event6F_Part1Cue1),
    EVENT_STEP(1, 2, EVENT_UNTIL_TOLD, Stage54Event6F_Part1Cue2),
    EVENT_STEP(1, 3, EVENT_UNTIL_TOLD, Stage54Event6F_Part1Cue3),
    EVENT_STEP(1, 4, EVENT_UNTIL_TOLD, Stage54Event6F_Part1Cue4),
    EVENT_STEP(2, 0, EVENT_UNTIL_TOLD, Stage54Event6F_Part2Cue0),
    EVENT_STEP(2, 1, 30, Stage54Event6F_Part2Cue1),
    EVENT_STEP(2, 2, 240, Stage54Event6F_Part2Cue2),
    EVENT_STEP(2, 3, 280, Stage54Event6F_Part2Cue3),
    EVENT_STEP(2, 4, EVENT_UNTIL_TOLD, Stage54Event6F_Part2Cue4),
    EVENT_STEP(2, 5, 66, Stage54Event6F_Part2Cue5),
    EVENT_STEP(2, 6, EVENT_UNTIL_TOLD, Stage54Event6F_Part2Cue6),
    EVENT_STEP(2, 7, EVENT_UNTIL_TOLD, Stage54Event6F_Part2Cue7),
    EVENT_STEP(2, 8, EVENT_UNTIL_TOLD, Stage54Event6F_Part2Cue8),
    EVENT_END,
};

/* 0x800EEFDC */
void DrawEventSpriteById(uint8_t spriteId, uint32_t color, uint32_t layer, EventSpritePosition *position)
{
    EventSprite *sprite;
    DR_MODE *first;
    uint32_t *prim;
    EventSpritePosition xy;
    sprite = g_eventSprites;
    sprite += spriteId;
    prim = g_nextPacket;
    first = (DR_MODE *)prim;
    if (sprite->flags & EVENT_SPRITE_ADDITIVE) {
        prim[1] = 0xe100023a;
    } else {
        prim[1] = 0xe100021a;
    }
    prim[0] = PACKET_TAG(prim + 2, 2);
    prim += 2;
    prim[3] = 0x3e080000 | (sprite->v << 8) | sprite->u;
    if (position == EVENT_SPRITE_OWN_POSITION) {
        xy.x = sprite->x;
        xy.y = sprite->y;
    } else {
        xy.x = position->x;
        xy.y = position->y;
    }
    prim[2] = *(uint32_t *)&xy;
    prim[4] = sprite->w | (sprite->h << 16);
    if (sprite->flags & EVENT_SPRITE_SEMI_TRANSPARENT) {
        prim[1] = color | 0x66000000;
    } else {
        prim[1] = color | 0x64000000;
    }
    prim[0] = ((uintptr_t)(prim + 5) & 0xffff) | 0x4000000;
    prim += 5;
    addPrims(&g_currentDrawBuffer->orderingTable[layer & 0xff], first, prim - 5);
    g_nextPacket = prim;
}

extern EventSceneStepFunc g_stage54Event6FSteps[];

/* 0x800ED868 */
void PlayStage54Event6F(EventScene *scene)
{
    scene->actorTimeData.actor.actorTime = scene->cueTime;
    g_stage54Event6FSteps[scene->step](scene);
}

/* 0x800EEA40 */
void ShowPlayTimeScreen(EventScene *scene)
{
    EventSpritePosition position;
    uint8_t *data;
    uint32_t seconds;
    uint32_t minutes;
    data = scene->actorTimeData.data.bytes;
    switch (scene->cuePhase) {
        case 0:
            if (g_screenFadeDirection == 0) {
                StartScreenFade(FADE_IN_FROM_BLACK, 0);
                DrawEventSpriteById(EVENT_SPRITE_CAPCOM_LOGO, COLOR_NEUTRAL, 2, EVENT_SPRITE_OWN_POSITION);
                DrawEventSpriteById(EVENT_SPRITE_THANK_YOU_FOR_PLAYING, COLOR_NEUTRAL, 2, EVENT_SPRITE_OWN_POSITION);
                DrawEventSpriteById(EVENT_SPRITE_TOTAL_PLAYTIME, COLOR_NEUTRAL, 2, EVENT_SPRITE_OWN_POSITION);
                seconds = (uint32_t)g_playTime / 60;
                data[8] = seconds % 60;
                minutes = seconds / 60;
                data[7] = minutes % 60;
                data[6] = minutes / 60;
                position.x = 72;
                position.y = 104;
                DrawEventSpriteById(data[6] / 10, COLOR_NEUTRAL, 2, &position);
                position.x = 96;
                DrawEventSpriteById(data[6] % 10, COLOR_NEUTRAL, 2, &position);
                position.x = 120;
                DrawEventSpriteById(EVENT_SPRITE_TIME_SEPARATOR, COLOR_NEUTRAL, 2, &position);
                position.x = 136;
                DrawEventSpriteById(data[7] / 10, COLOR_NEUTRAL, 2, &position);
                position.x = 160;
                DrawEventSpriteById(data[7] % 10, COLOR_NEUTRAL, 2, &position);
                position.x = 184;
                DrawEventSpriteById(EVENT_SPRITE_TIME_SEPARATOR, COLOR_NEUTRAL, 2, &position);
                position.x = 200;
                DrawEventSpriteById(data[8] / 10, COLOR_NEUTRAL, 2, &position);
                position.x = 224;
                DrawEventSpriteById(data[8] % 10, COLOR_NEUTRAL, 2, &position);
                DrawScrollingBackground(1);
                scene->cuePhase++;
                return;
            }
            DrawEventSpriteById(EVENT_SPRITE_THE_END, COLOR_NEUTRAL, 6, EVENT_SPRITE_OWN_POSITION);
            return;
        case 1:
            if (g_screenFadeDirection == 0) {
                scene->flags &= ~EVENT_SKIP_LOCKED;
            }
            DrawEventSpriteById(EVENT_SPRITE_CAPCOM_LOGO, COLOR_NEUTRAL, 2, EVENT_SPRITE_OWN_POSITION);
            DrawEventSpriteById(EVENT_SPRITE_THANK_YOU_FOR_PLAYING, COLOR_NEUTRAL, 2, EVENT_SPRITE_OWN_POSITION);
            DrawEventSpriteById(EVENT_SPRITE_TOTAL_PLAYTIME, COLOR_NEUTRAL, 2, EVENT_SPRITE_OWN_POSITION);
            seconds = (uint32_t)g_playTime / 60;
            data[8] = seconds % 60;
            minutes = seconds / 60;
            data[7] = minutes % 60;
            data[6] = minutes / 60;
            position.x = 72;
            position.y = 104;
            DrawEventSpriteById(data[6] / 10, COLOR_NEUTRAL, 2, &position);
            position.x = 96;
            DrawEventSpriteById(data[6] % 10, COLOR_NEUTRAL, 2, &position);
            position.x = 120;
            DrawEventSpriteById(EVENT_SPRITE_TIME_SEPARATOR, COLOR_NEUTRAL, 2, &position);
            position.x = 136;
            DrawEventSpriteById(data[7] / 10, COLOR_NEUTRAL, 2, &position);
            position.x = 160;
            DrawEventSpriteById(data[7] % 10, COLOR_NEUTRAL, 2, &position);
            position.x = 184;
            DrawEventSpriteById(EVENT_SPRITE_TIME_SEPARATOR, COLOR_NEUTRAL, 2, &position);
            position.x = 200;
            DrawEventSpriteById(data[8] / 10, COLOR_NEUTRAL, 2, &position);
            position.x = 224;
            DrawEventSpriteById(data[8] % 10, COLOR_NEUTRAL, 2, &position);
            DrawScrollingBackground(1);
            return;
    }
}
