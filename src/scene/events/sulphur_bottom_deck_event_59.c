#include "angles.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "camera.h"
#include "controller.h"
#include "dialogue_event.h"
#include "drache_ships.h"
#include "effect_sprite.h"
#include "effects_small.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_spawn.h"
#include "entity_views.h"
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
#include "gameplay_state.h"
#include "item_ids.h"
#include "items.h"
#include "main_disc.h"
#include "main_functions.h"
#include "main_resource_updates.h"
#include "main_state_words.h"
#include "main_tables.h"
#include "main_video_task.h"
#include "map_piece.h"
#include "menu_data.h"
#include "menu_functions.h"
#include "message_data.h"
#include "message_functions.h"
#include "minimap_runtime_state.h"
#include "opening_event_cues.h"
#include "player.h"
#include "player_functions.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_turn.h"
#include "player_views.h"
#include "position_spot.h"
#include "race_state.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_event_helpers.h"
#include "scene_functions.h"
#include "scene_objects.h"
#include "sera.h"
#include "shop_menu.h"
#include "shop_tables.h"
#include "sine_cosine_table.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "sulphur_bottom_deck_event_59_cues.h"
#include "sulphur_bottom_deck_event_59_spawns.h"
#include "sulphur_bottom_deck_event_59_steps.h"
#include "sulphur_bottom_deck_scene.h"
#include "townsperson.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "world_units.h"

/* 0x800F5800 */
void SulphurBottomDeckEvent59_Part3_ChangeToArea0(EventScene *scene)
{
    if (scene->phase == 0 && scene->cueTime == 1040) {
        AdvanceEventSceneCue(1);
        GoToSulphurBottomDeckArea(0);
        scene->phase = 0;
    }
}

/* 0x800F59E4 */
void SulphurBottomDeckEvent59_Part4_ShakeUntilCueTime120(EventScene *scene)
{
    switch (scene->phase) {
        case 0:
            StartCameraShake(CAMERA_SHAKE_FORCE, 256, 0);
            scene->phase = 1;
            break;
        case 1:
            if (scene->cueTime == 120) {
                StartCameraShake(CAMERA_SHAKE_FORCE, 0, 0);
                AdvanceEventSceneCue(1);
                scene->phase = 0;
                return;
            }
            break;
    }
}

/* 0x800F6288 */
void SulphurBottomDeckEvent59_Part7_WaitForCueTime280(EventScene *scene)
{
    if (scene->phase == 0 && scene->cueTime == 280) {
        AdvanceEventSceneCue(1);
        scene->phase = 0;
    }
}

/* 0x800F6414 */
void SulphurBottomDeckEvent59_Part7_SetPlayerFaceAtCueTime510(EventScene *scene)
{
    if (scene->phase == 0 && scene->cueTime == 510) {
        SetEyeAnimation(&scene->playerFace, 10, 0);
        SetMouthAnimation(&scene->playerFace, 7, 0);
        AdvanceEventSceneCue(1);
        scene->phase = 0;
    }
}

/* 0x800F6488 */
void SulphurBottomDeckEvent59_Part7_WaitForCueTime807(EventScene *scene)
{
    if (scene->phase == 0 && scene->cueTime == 807) {
        AdvanceEventSceneCue(1);
        scene->phase = 0;
    }
}

/* 0x800F6D3C */
void SulphurBottomDeckEvent59_Part9_ClearFadeAndRemoveModels(EventScene *scene)
{
    switch (scene->phase) {
        case 0:
            StartScreenFade(FADE_CLEAR, 0);
            StartCameraShake(CAMERA_SHAKE_FORCE, 1024, 0);
            scene->phase = 1;
            scene->flags &= ~EVENT_SKIP_LOCKED;
            break;
        case 1:
            switch (scene->cueTime) {
                case 30:
                    StartCameraShake(CAMERA_SHAKE_FORCE, 0, 0);
                    return;
                case 60:
                    ControlEntityPools(POOLS_SPAWNED_MODELS | POOLS_GROUP1_MODELS | POOLS_AREA_MODELS, POOLS_REMOVE);
                    AdvanceEventSceneCue(1);
                    scene->phase = 0;
                    return;
            }
            break;
    }
}

/* 0x800F6F30 */
void SulphurBottomDeckEvent59_SpawnSpriteRowsFacingBack(PositionSpot *placement)
{
    uint8_t setting;
    Unit *unit;
    unit = CreateStageUnit();
    if (unit != 0) {
        unit->flags = 1;
        unit->type = 0x20;
        unit->variant = 1;
        unit->position.x = placement->x;
        unit->position.y = placement->y;
        unit->position.z = placement->z;
        unit->extra.heading = ANGLE_180;
        setting = placement->extraData.extraLow;
        unit->spawn.settings.spawnSetting2 = 8;
        unit->spawn.settings.spawnSetting = setting;
        unit->spawn.settings.spawnSetting3 = 0;
        unit->spawn.settings.spawnSetting4 = 0;
    }
}

/* 0x800F157C */
void SpawnWhiteFlash(void)
{
    SmallEntity *entity;
    entity = CreateSmallEntity();
    if (entity != 0) {
        entity->flags = 1;
        entity->type = 0xe;
        entity->variant = 1;
        entity->spawnFlags |= SPAWN_LATE_UPDATE;
    }
}

/* 0x800F5E0C */
void SulphurBottomDeckEvent59_Part6_FadeInThenOutToArea2(EventScene *scene)
{
    switch (scene->phase) {
        case 0:
            StartScreenFade(FADE_IN_FROM_BLACK_FAST, 0);
            scene->phase = 1;
            return;
        case 1:
            if (g_screenFadeDirection == 0) {
                scene->phase = 2;
                scene->flags &= ~EVENT_SKIP_LOCKED;
                return;
            }
            break;
        case 2:
            if (scene->cueTime == 890) {
                StartScreenFade(FADE_OUT_TO_BLACK_SLOWER, 0);
                scene->phase = 3;
                scene->flags |= EVENT_SKIP_LOCKED;
                return;
            }
            break;
        case 3:
            if (g_screenFadeDirection == 0) {
                AdvanceEventSceneCue(1);
                GoToSulphurBottomDeckArea(2);
                scene->phase = 0;
            }
    }
}

/* 0x800F6734 */
void SulphurBottomDeckEvent59_Part8_FadeInThenChangeToArea5(EventScene *scene)
{
    switch (scene->phase) {
        case 0:
            StartScreenFade(FADE_IN_FROM_BLACK_FAST, 0);
            scene->phase = 1;
            break;
        case 1:
            if (g_screenFadeDirection == 0) {
                scene->phase = 2;
                scene->flags &= ~EVENT_SKIP_LOCKED;
                return;
            }
            break;
        case 2:
            if (scene->cueTime == 1369) {
                AdvanceEventSceneCue(1);
                GoToSulphurBottomDeckArea(5);
                scene->phase = 0;
                return;
            }
            break;
    }
}

/* 0x800F71C4 */
void SulphurBottomDeckEvent59_SpawnSmoke(PositionSpot *position)
{
    Model *model;
    model = CreateStageModel();
    if (model != 0) {
        model->flags = 1;
        model->type = 3;
        model->variant = 0x18;
        model->position.components.x.parts.units = position->x;
        model->position.components.y.parts.units = position->y;
        model->position.components.z.parts.units = position->z;
        model->rotation.heading = ANGLE_180;
        model->spawn.settings.spawnSetting = 0;
        model->spawn.settings.spawnSetting2 = 0x40;
        *(uint16_t *)&model->spawn.values.spawnValue2 = 0xffff;
    }
}

/* 0x800F62D4 */
void SulphurBottomDeckEvent59_Part7_PlayerTalksThroughQuake(EventScene *scene)
{
    SulphurBottomDeck59SceneData *data = &scene->actorTimeData.data.sulphurBottomDeck59;
    switch (scene->phase) {
        case 0:
            data->faceCuesData.resetFaceCues = 0;
            scene->phase = 1;
            break;
        case 1:
            switch (scene->cueTime) {
                case 10:
                    RequestPlayerAnimation(0x86, 0, PLAYER_ANIMATION_RESTART);
                    break;
                case 453:
                    StartCameraShake(CAMERA_SHAKE_FORCE, 256, 0);
                    break;
                case 513:
                    StartCameraShake(CAMERA_SHAKE_FORCE, 0, 0);
                    PlaySoundAlways(MUSIC_SULPHUR_BOTTOM_DECK_CUTSCENE);
                    break;
                case 543:
                    RequestPlayerAnimation(0x87, 0, PLAYER_ANIMATION_RESTART);
                    break;
                case 764:
                    RequestPlayerAnimation(0x88, 0, PLAYER_ANIMATION_RESTART);
                    break;
                case 852:
                    AdvanceEventSceneCue(1);
                    scene->phase = 0;
                    break;
            }
            break;
    }
    AdvanceEventActorMotion(scene, g_sulphurBottomDeckEvent59Part7Cue4EyeCues,
                            g_sulphurBottomDeckEvent59Part7Cue4MouthCues);
}

/* 0x800F54E8 */
void SulphurBottomDeckEvent59_Part0_WalkPlayerInAndTalk(EventScene *scene)
{
    Player *player = &g_player;
    SulphurBottomDeck59SceneData *data = &scene->actorTimeData.data.sulphurBottomDeck59;
    switch (scene->phase) {
        case 0:
            RequestPlayerAnimation(0x81, 0, PLAYER_ANIMATION_RESTART);
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = WORLD_UNITS(-160);
            player->position.components.z.value = WORLD_UNITS(128);
            player->rotation.heading = ANGLE_270;
            data->faceCuesData.resetFaceCues = 0;
            scene->phase = 1;
            break;
        case 1:
            MovePositionAtHeading(&player->position.coordinates, player->rotation.heading, 0, 0, -80);
            if (scene->cueTime == 47) {
                RequestPlayerAnimation(0x82, 0, PLAYER_ANIMATION_RESTART);
                scene->phase = 2;
            }
            break;
        case 2:
            MovePositionAtHeading(&player->position.coordinates, player->rotation.heading, 0, 0, -80);
            if (scene->cueTime == 55) {
                scene->phase = 3;
            }
            break;
        case 3:
            if (scene->cueTime == 438) {
                RequestPlayerAnimation(0x83, 0, PLAYER_ANIMATION_RESTART);
                scene->phase = 4;
            }
            break;
        case 4:
            if (scene->cueTime == 1088) {
                RequestPlayerAnimation(0x84, 0, PLAYER_ANIMATION_RESTART);
                scene->phase = 5;
            }
            break;
        case 5:
            if (scene->cueTime == 1118) {
                AdvanceEventSceneCue(1);
                GoToSulphurBottomDeckArea(1);
                scene->phase = 0;
            }
    }
    AdvanceEventActorMotion(scene, g_sulphurBottomDeckEvent59Part0Cue1EyeCues,
                            g_sulphurBottomDeckEvent59Part0Cue1MouthCues);
}

/* 0x800F67F4 */
void SulphurBottomDeckEvent59_Part9_PlayerRunsInAndStops(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->phase) {
        case 0:
            SetEyeAnimation(&scene->playerFace, 0xd, 0);
            SetMouthAnimation(&scene->playerFace, 8, 0);
            RequestPlayerAnimation(0x8a, 0, PLAYER_ANIMATION_RESTART);
            player->flags |= ENTITY_VISIBLE;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = 0;
            player->position.components.z.value = WORLD_UNITS(3552);
            player->rotation.heading = 0;
            scene->phase = 1;
            return;
        case 1:
            MovePositionAtHeading(&player->position.coordinates, player->rotation.heading, 0, 0, -338);
            if (*(signed char *)&player->animationPose == 3) {
                scene->phase = 2;
                return;
            }
            break;
        case 2:
            MovePositionAtHeading(&player->position.coordinates, player->rotation.heading, 0, 0, -124);
            if (*(signed char *)&player->animationPose == 9) {
                scene->phase = 3;
                return;
            }
            break;
        case 3:
            if (scene->cueTime == 60) {
                AdvanceEventSceneCue(1);
                scene->phase = 0;
            }
    }
}

/* 0x800F5854 */
void SulphurBottomDeckEvent59_Part4_PlacePlayerInFadingQuake(EventScene *scene)
{
    Player *player = &g_player;
    uint8_t *phase = &scene->phase;
    SulphurBottomDeck59SceneData *data = &scene->actorTimeData.data.sulphurBottomDeck59;
    switch (*phase) {
        case 0:
            RequestPlayerAnimation(0x85, 0, PLAYER_ANIMATION_RESTART);
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = WORLD_UNITS(167);
            player->position.components.z.value = WORLD_UNITS(132);
            player->holdAnimation = 1;
            data->cameraShake = 1024;
            *phase = 1;
            break;
        case 1:
            if (scene->cueTime == 20) {
                player->holdAnimation = 0;
                SetEyeAnimation(&scene->playerFace, 0, 0);
                SetMouthAnimation(&scene->playerFace, 3, 0);
            }
            if (data->cameraShake > 64) {
                if ((scene->cueTime & 3) == 0) {
                    StartCameraShake(CAMERA_SHAKE_FORCE, data->cameraShake, 0);
                    data->cameraShake -= 64;
                }
            } else {
                StartCameraShake(CAMERA_SHAKE_FORCE, 0, 0);
                *phase = 2;
            }
            break;
        case 2:
            if (scene->cueTime == 120) {
                AdvanceEventSceneCue(1);
                *phase = 0;
            }
            break;
    }
}

/* 0x800F64D4 */
void SulphurBottomDeckEvent59_Part7_PlacePlayerAndStartAnimation89(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->phase) {
        case 0:
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = WORLD_UNITS(-80);
            player->position.components.z.value = WORLD_UNITS(-96);
            scene->phase = 1;
            break;
        case 1:
            if (scene->cueTime == 5) {
                RequestPlayerAnimation(0x89, 0, PLAYER_ANIMATION_RESTART);
                scene->phase = 2;
                return;
            }
            break;
        case 2:
            if (scene->cueTime == 507) {
                AdvanceEventSceneCue(1);
                scene->phase = 0;
                return;
            }
            break;
    }
}

/* 0x800F5778 */
void SulphurBottomDeckEvent59_Part2_PlacePlayerThenChangeToArea2(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->phase) {
        case 0:
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.coordinates.x.value = WORLD_UNITS(115);
            player->position.coordinates.z.value = WORLD_UNITS(128);
            scene->phase = 1;
            break;
        case 1:
            if (scene->cueTime == 151) {
                AdvanceEventSceneCue(1);
                GoToSulphurBottomDeckArea(2);
                scene->phase = 0;
                return;
            }
            break;
    }
}

/* 0x800F6040 */
void SulphurBottomDeckEvent59_Part7_PlayerTalks(EventScene *scene)
{
    Player *player = &g_player;
    SulphurBottomDeck59SceneData *data = &scene->actorTimeData.data.sulphurBottomDeck59;
    switch (scene->phase) {
        case 0:
            /* Clears only the low byte; the upper hold-animation byte is left as it was. */
            player->holdAnimation = 0;
            data->faceCuesData.resetFaceCues = 0;
            scene->phase = 1;
            break;
        case 1:
            if (scene->cueTime == 90) {
                RequestPlayerAnimation(0x82, 0, PLAYER_ANIMATION_RESTART);
                scene->phase = 2;
            }
            break;
        case 2:
            if (scene->cueTime == 325) {
                AdvanceEventSceneCue(1);
                scene->phase = 0;
            }
            break;
    }
    AdvanceEventActorMotion(scene, g_sulphurBottomDeckEvent59Part7Cue1EyeCues,
                            g_sulphurBottomDeckEvent59Part7Cue1MouthCues);
}

/* 0x800F6DFC */
void SulphurBottomDeckEvent59_Part9_SpawnSideSpritesAndFadeAudio(EventScene *scene)
{
    int i;
    PositionSpot *spot;
    if (scene->phase == 0) {
        i = 0;
        spot = g_sulphurBottomDeckEvent59SideUnitSpots;
        do {
            SulphurBottomDeckEvent59_SpawnSpriteRowsFacingSide(spot);
            spot++;
        } while (++i < 8);
        scene->phase++;
        FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 546, 0);
    }
}

/* 0x800F5F08 */
void SulphurBottomDeckEvent59_Part7_PlacePlayerAndFadeIn(EventScene *scene)
{
    Player *player = &g_player;
    uint8_t phase;
    switch (scene->cueTime) {
        case 68:
        case 76:
        case 84:
        case 92:
        case 100:
            scene->entitiesData.headers[2]->spawn.settings.spawnSetting4--;
    }
    phase = scene->phase;
    switch (phase) {
        case 0:
            RequestPlayerAnimation(0x81, 0, PLAYER_ANIMATION_RESTART);
            player->flags |= ENTITY_VISIBLE;
            player->holdAnimation = 1;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = 0;
            player->position.components.z.value = 0;
            StartScreenFade(FADE_IN_FROM_BLACK_SLOWER, 0);
            scene->phase = 1;
            break;
        case 1:
            if (g_screenFadeDirection == 0) {
                scene->phase = 2;
                scene->flags &= ~EVENT_SKIP_LOCKED;
                return;
            }
            break;
        case 2:
            if (scene->cueTime == 234) {
                AdvanceEventSceneCue(1);
                scene->phase = 0;
                return;
            }
            break;
    }
}

/* 0x800F53A4 */
void SulphurBottomDeckEvent59_Part0_WalkPlayerForward(EventScene *scene)
{
    Player *player = &g_player;
    SulphurBottomDeck59SceneData *data = &scene->actorTimeData.data.sulphurBottomDeck59;
    switch (scene->phase) {
        case 0:
            if (data->modelPresent != 0) {
                data->model->rotation.heading += -16;
            }
            if (scene->cueTime == 68) {
                scene->phase = 1;
                return;
            }
            break;
        case 1:
            MovePositionAtHeading(&player->position.coordinates, player->rotation.heading, 0, 0, -80);
            if (scene->cueTime == 131) {
                RequestPlayerAnimation(0x82, 0, PLAYER_ANIMATION_RESTART);
                scene->phase = 2;
                return;
            }
            break;
        case 2:
            MovePositionAtHeading(&player->position.coordinates, player->rotation.heading, 0, 0, -80);
            if (scene->cueTime == 139) {
                scene->phase = 3;
                return;
            }
            break;
        case 3:
            if (scene->cueTime == 318) {
                AdvanceEventSceneCue(1);
                scene->phase = 0;
            }
    }
}

/* 0x800F6114 */
void SulphurBottomDeckEvent59_Part7_PlayerWalksForwardAndTalks(EventScene *scene)
{
    Player *player = &g_player;
    SulphurBottomDeck59SceneData *data = &scene->actorTimeData.data.sulphurBottomDeck59;
    switch (scene->phase) {
        case 0:
            data->faceCuesData.resetFaceCues = 0;
            scene->phase = 1;
            break;
        case 1:
            if (scene->cueTime == 20) {
                RequestPlayerAnimation(0x83, 0, PLAYER_ANIMATION_RESTART);
                scene->phase = 2;
            }
            break;
        case 2:
            if (scene->cueTime == 70) {
                RequestPlayerAnimation(0x84, 0, PLAYER_ANIMATION_RESTART);
                FIObjectPlaced(&g_player); /* frame interpolation */
                player->position.components.x.value = WORLD_UNITS(-110);
                player->position.components.z.value = WORLD_UNITS(152);
                scene->phase = 3;
            }
            break;
        case 3:
            MovePositionAtHeading(&player->position.coordinates, player->rotation.heading, 0, 0, -80);
            if (scene->cueTime == 110) {
                scene->phase = 4;
            }
            break;
        case 4:
            if (scene->cueTime == 788) {
                RequestPlayerAnimation(0x85, 0, PLAYER_ANIMATION_RESTART);
                scene->phase = 5;
            }
            break;
        case 5:
            if (scene->cueTime == 888) {
                AdvanceEventSceneCue(1);
                scene->phase = 0;
            }
    }
    AdvanceEventActorMotion(scene, g_sulphurBottomDeckEvent59Part7Cue2EyeCues,
                            g_sulphurBottomDeckEvent59Part7Cue2MouthCues);
}

/* 0x800F59B0 */
void SulphurBottomDeckEvent59_Part4_StartLightShake(EventScene *scene)
{
    if (scene->cueTime == 1) {
        StartCameraShake(CAMERA_SHAKE_FORCE, 256, 0);
    }
}

/* 0x800F56A0 */
void SulphurBottomDeckEvent59_Part1_StartDeckEffects(EventScene *scene)
{
    Player *player = &g_player;
    switch (scene->phase) {
        case 0:
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = WORLD_UNITS(-4096);
            player->position.components.z.value = WORLD_UNITS(-4096);
            scene->phase = 1;
            break;
        case 1:
            if (scene->cueTime == 80) {
                scene->entitiesData.headers[3]->subPhase = 1;
                scene->entitiesData.headers[4]->subPhase = 1;
                scene->entitiesData.headers[5]->subPhase = 1;
                scene->phase = 2;
                return;
            }
            break;
        case 2:
            if (scene->cueTime == 120) {
                AdvanceEventSceneCue(1);
                GoToSulphurBottomDeckArea(0);
                scene->phase = 0;
                return;
            }
            break;
    }
}

/* 0x800F6958 */
void SulphurBottomDeckEvent59_Part9_BigHitWithFlash(EventScene *scene)
{
    PositionSpot spot;
    switch (scene->cueTime) {
        case 220:
            StartCameraShake(CAMERA_SHAKE_FORCE, 3840, 0);
            SpawnWhiteFlash();
            return;
        case 221:
            spot.x = 104;
            spot.y = -1736;
            spot.z = 2357;
            SulphurBottomDeckEvent59_SpawnEffectVariant4(&spot);
            SpawnTwoHitSparks(&spot);
            return;
        case 225:
        case 230:
        case 263:
        case 265:
        case 287:
            spot.x = 104;
            spot.y = -1736;
            spot.z = 2357;
            SpawnTwoHitSparks(&spot);
            return;
        case 260:
            StartCameraShake(CAMERA_SHAKE_FORCE, 0, 0);
    }
}

/* 0x800F6A2C */
void SulphurBottomDeckEvent59_Part9_RepeatedHits(EventScene *scene)
{
    PositionSpot spot;
    switch (scene->cueTime) {
        case 10:
        case 22:
        case 29:
        case 43:
        case 50:
        case 58:
        case 62:
        case 69:
        case 78:
        case 93:
        case 102:
        case 115:
        case 123:
        case 136:
        case 142:
            spot.x = 256;
            spot.y = -2240;
            spot.z = 0;
            SpawnTwoHitSparks(&spot);
    }
}

/* 0x800F6A94 */
void SulphurBottomDeckEvent59_Part9_MoveSlot2AndRepeatedHits(EventScene *scene)
{
    PositionSpot spot;
    switch (scene->cueTime) {
        case 1:
            scene->entitiesData.bodies[2]->position.components.x.parts.fraction = 0x100;
            scene->entitiesData.bodies[2]->position.components.x.parts.units = -2224;
            scene->entitiesData.bodies[2]->position.components.y.parts.fraction = 0;
            return;
        case 10:
        case 22:
        case 29:
        case 46:
        case 52:
        case 60:
        case 72:
        case 79:
        case 92:
        case 100:
        case 108:
            spot.x = 256;
            spot.y = -2240;
            spot.z = 0;
            SpawnTwoHitSparks(&spot);
    }
}

/* 0x800F6B20 */
void SulphurBottomDeckEvent59_Part9_HitsThenFadeToWhite(EventScene *scene)
{
    PositionSpot spot;
    switch (scene->cueTime) {
        case 10:
        case 15:
        case 60:
        case 64:
        case 90:
        case 98:
        case 140:
        case 145:
        case 200:
        case 230:
        case 280:
        case 290:
        case 340:
            spot.x = 256;
            spot.y = -2496;
            spot.z = -256;
            SpawnTwoHitSparks(&spot);
    }
    if (scene->cueTime > 330) {
        scene->entitiesData.headers[3]->spawn.settings.spawnSetting += 2;
        scene->entitiesData.headers[3]->spawn.settings.spawnSetting2 += 2;
    }
    switch (scene->phase) {
        case 0:
            if (scene->cueTime == 360) {
                StartScreenFade(FADE_OUT_TO_WHITE, 0);
                scene->phase = 1;
                scene->flags |= EVENT_SKIP_LOCKED;
            }
            break;
        case 1:
            if (g_screenFadeDirection == 0) {
                scene->phase = 2;
                return;
            }
            break;
        case 2:
            if (scene->cueTime == 390) {
                scene->entitiesData.bodies[1]->position.components.x.parts.units = -8456;
                scene->entitiesData.bodies[1]->position.components.y.parts.units = -2560;
                scene->entitiesData.bodies[1]->position.components.z.parts.units = -4864;
                AdvanceEventSceneCue(1);
                scene->phase = 0;
                return;
            }
            break;
    }
}

/* 0x800F7030 */
void SulphurBottomDeckEvent59_SpawnEffectVariant4(PositionSpot *position)
{
    Unit *unit;
    unit = CreateStageUnit();
    if (unit != 0) {
        unit->flags = 1;
        unit->type = 0x20;
        unit->variant = 4;
        unit->position.x = position->x;
        unit->position.y = position->y;
        unit->position.z = position->z;
    }
}

/* 0x800F6EC0 */
void SulphurBottomDeckEvent59_SpawnSulphurBottomDeckEffect(PositionSpot *placement)
{
    Unit *unit;
    unit = CreateStageUnit();
    if (unit != 0) {
        unit->flags = 1;
        unit->type = 0x20;
        unit->variant = 0;
        unit->position.x = placement->x;
        unit->position.y = placement->y;
        unit->position.z = placement->z;
        unit->extra.heading = placement->extraData.extra;
    }
}

/* 0x800F7128 */
void SpawnTwoHitSparks(PositionSpot *position)
{
    Model *model;
    int count;
    count = 0;
    do {
        model = CreateCommonModel();
        if (model != 0) {
            model->flags = 1;
            model->type = 0xd;
            model->variant = 0;
            model->position.components.x.parts.units = position->x;
            model->position.components.y.parts.units = position->y;
            model->position.components.z.parts.units = position->z;
            model->spawn.values.spawnValue = 0;
            model->spawn.values.spawnValue2 = 0;
        }
        count++;
    } while (count < 2);
}

/* 0x800F728C */
void AdvanceEventActorMotion(EventScene *scene, FaceCue *primaryKeys, FaceCue *secondaryKeys)
{
    SulphurBottomDeck59SceneData *data = &scene->actorTimeData.data.sulphurBottomDeck59;
    FaceCue *key;
    FaceCue *nextKeys[2];
    int track;
    nextKeys[0] = primaryKeys + data->faceCuesData.faceCues[0];
    nextKeys[1] = secondaryKeys + data->faceCuesData.faceCues[1];
    track = 0;
    do {
        key = nextKeys[track];
        if (key->frame != FACE_CUES_END && key->frame <= data->frame) {
            if (track != 0) {
                SetMouthAnimation(&scene->playerFace, key->animation, key->step);
            } else {
                SetEyeAnimation(&scene->playerFace, nextKeys[0]->animation, nextKeys[0]->step);
            }
            data->faceCuesData.faceCues[track]++;
        }
        track++;
    } while (track < 2);
}

/* 0x800F4CF0 */
void PlaySulphurBottomDeckEvent59(EventScene *scene)
{
    scene->actorTimeData.actor.actorTime = scene->cueTime;
    g_sulphurBottomDeckEvent59Steps[scene->step](scene);
}

/* 0x800F4FD4 */
void SulphurBottomDeckEvent59_RunSkippableTimeline(EventScene *scene)
{
    if (scene->timeline->part != 0xff) {
        scene->timeline->run(scene);
        if (TrySkipEventScene() != 0) {
            EVENT_START_STEP(scene, 2);
        }
    } else {
        EVENT_START_STEP(scene, 2);
    }
    AdvanceEventSceneTimeline();
    AdvanceMotionTrack(&scene->playerFace);
}

/* 0x800F6E78 */
void GoToSulphurBottomDeckArea(uint8_t area)
{
    AreaTransition *transition = &g_areaTransition;
    transition->state = -1;
    transition->placement = 0;
    transition->doorId = 0;
    transition->doorParam = 0;
    transition->stage = 0x4b;
    transition->area = area;
    transition->posX = 0;
    transition->posY = 0;
    transition->posZ = 0;
    transition->angle = 0;
    transition->fadeOut = 0xff;
    transition->fadeIn = 0xff;
}

/* 0x800F7098 */
void SpawnSulphurBottomDeckScreenTint(uint32_t red, uint32_t green, uint32_t blue, uint32_t colorCode)
{
    Unit *unit;
    unit = CreateStageUnit();
    if (unit != 0) {
        unit->flags = 1;
        unit->type = 0x20;
        unit->variant = 5;
        unit->spawn.spawnSettings = (colorCode << 24) | ((blue & 0xff) << 16) | ((green & 0xff) << 8) | (red & 0xff);
    }
}

/* 0x800F5040 */
void SulphurBottomDeckEvent59_StartGeetzBattle(EventScene *scene)
{
    Player *player = &g_player;
    SulphurBottomDeck59SceneData *data = &scene->actorTimeData.data.sulphurBottomDeck59;
    switch (scene->phase) {
        case 0:
            if (g_drawBufferIndex != 0) {
                StartScreenFade(FADE_DIM_TO_BLACK, 0);
                scene->phase = 1;
            }
            break;
        case 1:
            if (IsCurrentStreamPlaying() != 0)
                BeginCurrentStreamFade(8);
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            FadeOutAudioChannels(AUDIO_CHANNELS_ALL_STREAMS, 0xfff, 0);
            scene->phase = 2;
            break;
        case 2:
            if (IsCurrentStreamStopped() != 0 && g_screenFadeDirection == 0 &&
                AreAudioChannelFadesDone(AUDIO_CHANNELS_ALL_STREAMS) != 0) {
                if (data->sceneResumed == 0) {
                    scene->phase = 3;
                } else {
                    scene->phase = 5;
                }
            }
            break;
        case 3:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            QueueDiscFile(0x125);
            scene->phase = 4;
            break;
        case 4:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0 && g_drawBufferIndex == 1) {
                g_modelBufferIndex ^= 1;
                SelectActorRenderBuffer();
                scene->phase = 5;
            }
            break;
        case 5:
            if (g_currentArea != 5)
                GoToSulphurBottomDeckArea(5);
            scene->phase = 6;
            break;
        case 6:
            StartScreenFade(FADE_IN_FROM_BLACK_FAST, 0);
            SetMapPieceState(g_mapCells[g_mapCellCountX * (71 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute, 1);
            SetMapPieceState(g_mapCells[g_mapCellCountX * (72 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute, 1);
            SetMapPieceState(g_mapCells[g_mapCellCountX * (71 - g_mapCellMinZ) + (64 - g_mapCellMinX)].attribute, 1);
            SetMapPieceState(g_mapCells[g_mapCellCountX * (72 - g_mapCellMinZ) + (64 - g_mapCellMinX)].attribute, 1);
            SpawnStageEntities(g_sulphurBottomDeckEvent59GeetzAndDrache, 2);
            PlaySoundAlways(MUSIC_GEETZ_BATTLE);
            ReleasePlayerFromEvent();
            RestoreSceneControlLock();
            player->airborne = 0;
            player->flags |= ENTITY_VISIBLE;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = 0;
            player->position.components.y.value = WORLD_UNITS(-720);
            player->position.components.z.value = WORLD_UNITS(2560);
            player->rotation.heading = 0;
            player->holdAnimation = 0;
            FinishEventScene();
            break;
    }
}

/* clang-format off */
/* 0x800F9E80 */
EntitySpawn g_sulphurBottomDeckEvent59GeetzAndDrache[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x02                   , 0x3F, 1, 1, 0, { 0, 0, 0, 0 },     0, -1024, -2048, 2048 }, /* Geetz */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_MODEL, SPAWN_STAGE_TYPE | 0x02, 0x06, 1, 0, 0, { 0, 0, 0, 0 }, -4096, -2048,     0, 2048 },
};
/* clang-format on */

/* 0x800F4D34 */
void SulphurBottomDeckEvent59_ClearFourthKeyAndStart(EventScene *scene)
{
    Player *player = &g_player;
    SulphurBottomDeck59SceneData *data = &scene->actorTimeData.data.sulphurBottomDeck59;
    void *track;
    Model *model;
    switch (scene->phase) {
        case 0:
            ResetSceneViewState();
            ClearGameFlag(ITEM_FLAG_BASE + ITEM_FOURTH_KEY);
            scene->phase = 1;
            scene->flags |= EVENT_SKIP_LOCKED;
        case 1:
            if (TryEnterPlayerEventState() == 0) {
                track = &scene->playerFace;
                PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
                PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
                PLAYER_DATA(player)->scene.eyesHeld = 0;
                PLAYER_DATA(player)->scene.mouthHeld = 0;
                FIObjectPlaced(&g_player); /* frame interpolation */
                player->position.components.x.value = WORLD_UNITS(-480);
                player->position.components.y.value = 0;
                player->position.components.z.value = WORLD_UNITS(-1056);
                player->rotation.heading = ANGLE_180;
                InitializeDualMotionTrack(track, g_sulphurBottomDeckEvent59PlayerEyeAnimations,
                                          g_sulphurBottomDeckEvent59PlayerMouthAnimations);
                SetEyeAnimation(track, 0, 0);
                SetMouthAnimation(track, 0, 0);
                ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
                SetMapPieceFlagBit(g_mapCells[g_mapCellCountX * (62 - g_mapCellMinZ) + (63 - g_mapCellMinX)].attribute,
                                   1);
                model = CreateCommonModel();
                if (model != 0) {
                    model->flags = 3;
                    model->type = 1;
                    model->variant = 2;
                    model->spawnFlags |= SPAWN_LATE_UPDATE;
                    model->position.components.x.parts.units = -592;
                    model->position.components.y.parts.units = 0;
                    model->position.components.z.parts.units = -896;
                    model->rotation.heading = ANGLE_180;
                    model->spawn.settings.spawnSetting = 1;
                    model->step = 0;
                    data->model = (EntityBody *)model;
                    data->modelPresent = 1;
                } else {
                    data->modelPresent = 0;
                }
                data->sceneResumed = 0;
                data->cameraShake = 0;
                BeginEventSceneTimeline(g_sulphurBottomDeckEvent59CameraScript, g_sulphurBottomDeckEvent59Timeline);
                AdvanceEventSceneTimeline();
                scene->phase = 2;
                return;
            }
            break;
        case 2:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0) {
                QueueVoiceClipSeek(1);
                scene->phase = 3;
                return;
            }
            break;
        case 3:
            if ((g_discRequestFlags & DISC_SEEKING) == 0) {
                QueueDiscVoiceClip(1);
                scene->phase = 4;
                return;
            }
            break;
        case 4:
            if (IsCurrentStreamPlaying() != 0) {
                scene->flags &= ~EVENT_SKIP_LOCKED;
                RequestPlayerAnimation(0x81, 0, PLAYER_ANIMATION_RESTART);
                SpawnEventEntity(g_sulphurBottomDeckEvent59Jakko);
                scene->step = 1;
                scene->phase = 0;
            }
    }
}

/* 0x800F5A68 */
void SulphurBottomDeckEvent59_Part4_HidePlayerAndChangeToArea3(EventScene *scene)
{
    if (scene->phase == 0 && scene->cueTime == 60) {
        AdvanceEventSceneCue(1);
        g_playerFlags &= ~ENTITY_VISIBLE;
        scene->flags |= EVENT_SKIP_LOCKED;
        GoToSulphurBottomDeckArea(3);
        scene->phase = 0;
    }
}

/* 0x800F6FB0 */
void SulphurBottomDeckEvent59_SpawnSpriteRowsFacingSide(PositionSpot *placement)
{
    uint8_t setting;
    Unit *unit;
    unit = CreateStageUnit();
    if (unit != 0) {
        unit->flags = 1;
        unit->type = 0x20;
        unit->variant = 1;
        unit->position.x = placement->x;
        unit->position.y = placement->y;
        unit->position.z = placement->z;
        unit->extra.heading = ANGLE_90;
        setting = placement->extraData.extraLow;
        unit->spawn.settings.spawnSetting2 = 8;
        unit->spawn.settings.spawnSetting = setting;
        unit->spawn.settings.spawnSetting3 = 1;
        unit->spawn.settings.spawnSetting4 = 0;
    }
}

/* JP 0x800FA744; US 0x800FA7B8 */
/* The last step ends the timeline. A time of -1 waits for a cue to move on. */
EventStep g_sulphurBottomDeckEvent59Timeline[29] = {
    EVENT_STEP(0, 0, EVENT_UNTIL_TOLD, SulphurBottomDeckEvent59_Part0_WalkPlayerForward),
    EVENT_STEP(0, 1, EVENT_UNTIL_TOLD, SulphurBottomDeckEvent59_Part0_WalkPlayerInAndTalk),
    EVENT_STEP(1, 0, EVENT_UNTIL_TOLD, SulphurBottomDeckEvent59_Part1_StartDeckEffects),
    EVENT_STEP(2, 0, EVENT_UNTIL_TOLD, SulphurBottomDeckEvent59_Part2_PlacePlayerThenChangeToArea2),
    EVENT_STEP(3, 0, EVENT_UNTIL_TOLD, SulphurBottomDeckEvent59_Part3_ChangeToArea0),
    EVENT_STEP(4, 0, EVENT_UNTIL_TOLD, SulphurBottomDeckEvent59_Part4_PlacePlayerInFadingQuake),
    EVENT_STEP(4, 1, 130, SulphurBottomDeckEvent59_Part4_StartLightShake),
    EVENT_STEP(4, 2, EVENT_UNTIL_TOLD, SulphurBottomDeckEvent59_Part4_ShakeUntilCueTime120),
    EVENT_STEP(4, 3, EVENT_UNTIL_TOLD, SulphurBottomDeckEvent59_Part4_HidePlayerAndChangeToArea3),
    EVENT_STEP(5, 0, EVENT_UNTIL_TOLD, SulphurBottomDeckEvent59_Part5_BlastDeckAndChangeStage),
    EVENT_STEP(6, 0, EVENT_UNTIL_TOLD, SulphurBottomDeckEvent59_Part6_FadeInThenOutToArea2),
    EVENT_STEP(7, 0, EVENT_UNTIL_TOLD, SulphurBottomDeckEvent59_Part7_PlacePlayerAndFadeIn),
    EVENT_STEP(7, 1, EVENT_UNTIL_TOLD, SulphurBottomDeckEvent59_Part7_PlayerTalks),
    EVENT_STEP(7, 2, EVENT_UNTIL_TOLD, SulphurBottomDeckEvent59_Part7_PlayerWalksForwardAndTalks),
    EVENT_STEP(7, 3, EVENT_UNTIL_TOLD, SulphurBottomDeckEvent59_Part7_WaitForCueTime280),
    EVENT_STEP(7, 4, EVENT_UNTIL_TOLD, SulphurBottomDeckEvent59_Part7_PlayerTalksThroughQuake),
    EVENT_STEP(7, 5, EVENT_UNTIL_TOLD, SulphurBottomDeckEvent59_Part7_SetPlayerFaceAtCueTime510),
    EVENT_STEP(7, 6, EVENT_UNTIL_TOLD, SulphurBottomDeckEvent59_Part7_WaitForCueTime807),
    EVENT_STEP(7, 7, EVENT_UNTIL_TOLD, SulphurBottomDeckEvent59_Part7_PlacePlayerAndStartAnimation89),
    EVENT_STEP(7, 8, EVENT_UNTIL_TOLD, SulphurBottomDeckEvent59_Part7_TalkThenFadeToVoice),
    EVENT_STEP(8, 0, EVENT_UNTIL_TOLD, SulphurBottomDeckEvent59_Part8_FadeInThenChangeToArea5),
    EVENT_STEP(9, 0, EVENT_UNTIL_TOLD, SulphurBottomDeckEvent59_Part9_PlayerRunsInAndStops),
    EVENT_STEP(9, 1, 300, SulphurBottomDeckEvent59_Part9_BigHitWithFlash),
    EVENT_STEP(9, 2, 150, SulphurBottomDeckEvent59_Part9_RepeatedHits),
    EVENT_STEP(9, 3, 105, SulphurBottomDeckEvent59_Part9_MoveSlot2AndRepeatedHits),
    EVENT_STEP(9, 4, EVENT_UNTIL_TOLD, SulphurBottomDeckEvent59_Part9_HitsThenFadeToWhite),
    EVENT_STEP(9, 5, EVENT_UNTIL_TOLD, SulphurBottomDeckEvent59_Part9_ClearFadeAndRemoveModels),
    EVENT_STEP(9, 6, 150, SulphurBottomDeckEvent59_Part9_SpawnSideSpritesAndFadeAudio),
    EVENT_END,
};

/* 0x800F6590 */
void SulphurBottomDeckEvent59_Part7_TalkThenFadeToVoice(EventScene *scene)
{
    SulphurBottomDeck59SceneData *data = &scene->actorTimeData.data.sulphurBottomDeck59;
    switch (scene->phase) {
        case 0:
            data->faceCuesData.resetFaceCues = 0;
            scene->phase = 1;
            return;
        case 1:
            AdvanceEventActorMotion(scene, g_sulphurBottomDeckEvent59Part7Cue8EyeCues,
                                    g_sulphurBottomDeckEvent59Part7Cue8MouthCues);
            if (scene->cueTime == 1035) {
                StartScreenFade(FADE_OUT_TO_BLACK_FAST, 0);
                BeginCurrentStreamFade(8);
                scene->phase = 2;
                scene->flags |= EVENT_SKIP_LOCKED;
                return;
            }
            break;
        case 2:
            if (IsCurrentStreamStopped() != 0 && g_screenFadeDirection == 0) {
                ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
                QueueDiscFile(0x125);
                scene->phase = 3;
                return;
            }
            break;
        case 3:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0 && g_drawBufferIndex == 1) {
                g_modelBufferIndex ^= 1;
                SelectActorRenderBuffer();
                PlayVoiceClip(6);
                scene->phase = 4;
                return;
            }
            break;
        case 4:
            if (IsCurrentStreamPlaying() != 0) {
                RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
                g_playerFlags &= ~ENTITY_VISIBLE;
                data->sceneResumed = 1;
                AdvanceEventSceneCue(1);
                GoToSulphurBottomDeckArea(4);
                scene->phase = 0;
            }
    }
}

/* 0x800F5ADC */
void SulphurBottomDeckEvent59_Part5_BlastDeckAndChangeStage(EventScene *scene)
{
    Model *model;
    int count;
    switch (scene->phase) {
        case 0:
            for (count = 0; count < 4; ++count) {
                SulphurBottomDeckEvent59_SpawnSpriteRowsFacingBack(
                    &g_sulphurBottomDeckEvent59SpriteRowsFacingBackSpots[count]);
            }
            for (count = 0; count < 11; ++count) {
                SulphurBottomDeckEvent59_SpawnSulphurBottomDeckEffect(&g_sulphurBottomDeckEvent59EffectSpots[count]);
            }
            for (count = 0; count < 6; ++count) {
                SulphurBottomDeckEvent59_SpawnSmoke(&g_sulphurBottomDeckEvent59EffectSpots[count]);
            }
            scene->phase++;
            return;
        case 1:
            switch (scene->cueTime) {
                case 60:
                    StartCameraShake(CAMERA_SHAKE_FORCE, 2048, 0);
                    model = CreateCommonModel();
                    if (model != 0) {
                        model->flags = 1;
                        model->type = 7;
                        model->variant = 0x10;
                        model->position.components.x.parts.units = 1088;
                        model->position.components.y.parts.units = 3808;
                        model->position.components.z.parts.units = -3136;
                        model->spawn.values.spawnValue = 0x200;
                        model->spawn.values.spawnValue2 = 0;
                    }
                    model = CreateCommonModel();
                    if (model != 0) {
                        model->flags = 1;
                        model->type = 8;
                        model->variant = 0;
                        model->position.components.x.parts.units = 1536;
                        model->position.components.y.parts.units = 3808;
                        model->position.components.z.parts.units = -3648;
                        model->spawn.values.spawnValue = 0x100;
                        model->spawn.values.spawnValue2 = 0x3c;
                    }
                    SulphurBottomDeckEvent59_SpawnSmoke(&g_sulphurBottomDeckEvent59BlastSpots.blastSpot1);
                    SulphurBottomDeckEvent59_SpawnSulphurBottomDeckEffect(
                        &g_sulphurBottomDeckEvent59BlastSpots.blastSpot1);
                    SulphurBottomDeckEvent59_SpawnSulphurBottomDeckEffect(
                        &g_sulphurBottomDeckEvent59BlastSpots.blastSpot2);
                    return;
                case 90:
                    StartCameraShake(CAMERA_SHAKE_FORCE, 0, 0);
                    SulphurBottomDeckEvent59_SpawnSpriteRowsFacingBack(&g_sulphurBottomDeckEvent59LateEffectSpot1);
                    return;
                case 100:
                    SulphurBottomDeckEvent59_SpawnSpriteRowsFacingBack(&g_sulphurBottomDeckEvent59LateEffectSpot2);
                    return;
                case 120:
                    SulphurBottomDeckEvent59_SpawnSpriteRowsFacingBack(&g_sulphurBottomDeckEvent59LateEffectSpot3);
                    return;
                case 150:
                    SpawnEventEntity(g_sulphurBottomDeckEvent59BonneDrache);
                    scene->phase++;
                    return;
            }
            break;
        case 2:
            if (scene->cueTime == 240) {
                StartScreenFade(FADE_OUT_TO_BLACK_FAST, 0);
                BeginCurrentStreamFade(8);
                scene->phase++;
                return;
            }
            break;
        case 3:
            if (IsCurrentStreamStopped() != 0 && g_screenFadeDirection == 0) {
                ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
                QueueDiscFile(0x124);
                scene->phase++;
                return;
            }
            break;
        case 4:
            if ((g_discRequestFlags & DISC_REQUESTS_QUEUED) == 0 && g_drawBufferIndex == 1) {
                g_modelBufferIndex ^= 1;
                SelectActorRenderBuffer();
                PlayVoiceClip(2);
                scene->phase++;
                return;
            }
            break;
        case 5:
            if (IsCurrentStreamPlaying() != 0) {
                GoToSulphurBottomDeckArea(4);
                AdvanceEventSceneCue(1);
                scene->phase = 0;
            }
    }
}

/* 0x800FAAB4 */
/* The low byte of each extra value selects the spawn setting. */
PositionSpot g_sulphurBottomDeckEvent59SpriteRowsFacingBackSpots[4] = {
    { -768, 2816, -4096, 2 },
    { 4352, 2560, -8960, 0 },
    { 4352, 2016, -12288, 0 },
    { 3840, 3232, -5120, 1 },
};

/* 0x800FAAD4 */
/* The low byte of the extra value selects the spawn setting. */
PositionSpot g_sulphurBottomDeckEvent59LateEffectSpot1 = { 3904, 1664, -9216, 2 };

/* 0x800FAADC */
/* The low byte of the extra value selects the spawn setting. */
PositionSpot g_sulphurBottomDeckEvent59LateEffectSpot2 = { 256, 2224, -7168, 0 };

/* 0x800FAAE4 */
/* The low byte of the extra value selects the spawn setting. */
PositionSpot g_sulphurBottomDeckEvent59LateEffectSpot3 = { 976, 5248, -6912, 1 };
