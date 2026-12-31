#include "angles.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "camera.h"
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
#include "event_scene_views.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "frame_counter.h"
#include "game_bin_functions.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "game_player_animation.h"
#include "game_player_status.h"
#include "gameplay_state.h"
#include "item_ids.h"
#include "items.h"
#include "long_vector_views.h"
#include "main_disc.h"
#include "main_state_words.h"
#include "map_piece.h"
#include "menu_data.h"
#include "menu_functions.h"
#include "message_data.h"
#include "message_functions.h"
#include "minimap_runtime_state.h"
#include "packet_tags.h"
#include "player.h"
#include "player_functions.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_turn.h"
#include "player_views.h"
#include "render_functions.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_departure_tables.h"
#include "scene_functions.h"
#include "scene_script.h"
#include "ps1_libc.h"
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
#include "yosyonke_gallery.h"

/* 0x800E7A14 */
void Stage46Event31_DefenseGunsFireAndFadeOut(EventScene *scene)
{
    if (scene->cueTime < 60) {
        if ((g_frameCounter & 3) == 0) {
            Stage46Event31_FireCannonShell(g_stage46Event31NinoDefenseGunShellSpot1,
                                           &g_stage46Event31NinoDefenseGunShellRotation1);
        }
        if (((g_frameCounter + 1) & 3) == 0) {
            Stage46Event31_FireCannonShell(g_stage46Event31NinoDefenseGunShellSpot2,
                                           &g_stage46Event31NinoDefenseGunShellRotation2);
        }
    } else if (scene->cueTime < 90) {
        if ((g_frameCounter & 7) == 0) {
            Stage46Event31_FireCannonShell(g_stage46Event31NinoDefenseGunShellSpot1,
                                           &g_stage46Event31NinoDefenseGunShellRotation1);
        }
        if ((g_frameCounter & 0xf) == 0) {
            Stage46Event31_FireCannonShell(g_stage46Event31NinoDefenseGunShellSpot2,
                                           &g_stage46Event31NinoDefenseGunShellRotation2);
        }
    }
    if (scene->cueTime == 249) {
        StartScreenFade(FADE_OUT_TO_BLACK, 0);
    }
}

/* 0x800E7850 */
void Stage46Event31_StandThenChangeToArea1(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    if (scene->cuePhase == 0) {
        RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
        scene->cuePhase++;
    }
    if (scene->cueTime == 149) {
        transition->state = -1;
        transition->placement = 0;
        transition->doorId = 0;
        transition->doorParam = 0;
        transition->stage = 0x46;
        transition->area = 1;
        transition->posX = 0;
        transition->posY = 0;
        transition->posZ = 0;
        transition->angle = 3072;
        transition->fadeIn = 0xff;
        transition->fadeOut = 0xff;
    }
}

/* 0x800E7AF8 */
void Stage46Event31_FireCannonShell(short *position, const EntityFacing *rotation)
{
    SceneObject *object;
    object = CreateStageObject();
    if (object != 0) {
        object->spawnFlags |= 2;
        object->flags = ENTITY_ACTIVE;
        object->type = 0x11;
        object->variant = 0;
        object->position.components.x.parts.units = position[0] << g_mapScaleShift;
        object->position.components.y.parts.units = position[1] << g_mapScaleShift;
        object->position.components.z.parts.units = position[2] << g_mapScaleShift;
        SCENE_OBJECT_DATA(object)->facing.current = *rotation;
        object->spawn.values.spawnValue = 0x2d;
        object->spawn.values.spawnValue2 = 0;
    }
}

/* 0x800E7960 */
void Stage46Event31_LaunchMissilesThenChangeToArea1(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    switch (scene->cueTime) {
        case 114:
        case 116:
        case 118:
        case 120:
        case 122:
        case 123:
        case 124:
        case 126:
        case 128:
            PlaySound(SOUND_MISSILE_LAUNCH);
            return;
        case 158:
            PlaySound(SOUND_LARGE_EXPLOSION);
            return;
        case 179:
            transition->state = -1;
            transition->placement = 0;
            transition->doorId = 0;
            transition->doorParam = 0;
            transition->posX = 0;
            transition->posY = 0;
            transition->posZ = 0;
            transition->stage = 0x46;
            transition->area = 1;
            transition->angle = 3072;
            transition->fadeIn = 0xff;
            transition->fadeOut = 0xff;
    }
}

/* 0x800E7904 */
void Stage46Event31_ChangeToArea2(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    if (scene->cueTime == 277) {
        transition->state = -1;
        transition->placement = 0;
        transition->doorId = 0;
        transition->doorParam = 0;
        transition->posX = 0;
        transition->posY = 0;
        transition->posZ = 0;
        transition->angle = 0;
        transition->stage = 0x46;
        transition->area = 2;
        transition->fadeIn = 0xff;
        transition->fadeOut = 0xff;
    }
}

/* 0x800F2484 */
/* The last value is the movement heading. */
EntityFacing g_stage46Event31NinoDefenseGunShellRotation1 = { { 3584, 1024, 0 }, 0 };

/* 0x800F248C */
/* The last value is the movement heading. */
EntityFacing g_stage46Event31NinoDefenseGunShellRotation2 = { { 2560, 512, 0 }, 0 };

/* 0x800E76F0 */
void Stage46Event31_ChangeStageAndFinish(EventScene *scene)
{
    AreaTransition *transition = &g_areaTransition;
    Player *player;
    switch (scene->phase) {
        case 0:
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
            transition->state = 2;
            transition->placement = 0;
            transition->doorId = 0;
            transition->doorParam = 0;
            transition->stage = 0x17;
            transition->area = 0;
            transition->posX = 1344;
            transition->posY = -2048;
            transition->posZ = 0;
            transition->angle = 112;
            if (scene->flags & EVENT_SKIPPED) {
                transition->fadeIn = 0xff;
                transition->fadeOut = 0xff;
                scene->phase++;
                return;
            }
            transition->fadeIn = 0x12;
            transition->fadeOut = 0xff;
            scene->phase++;
            return;
        case 3:
            if (transition->state == 0) {
                ReleasePlayerFromEvent();
                RestoreSceneControlLock();
                player = &g_player;
                player->airborne = 0;
                player->flags |= ENTITY_VISIBLE;
                FinishEventScene();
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
