#include "angles.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "controller.h"
#include "dialogue_event.h"
#include "effect_sprite.h"
#include "entity.h"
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
#include "long_vector_views.h"
#include "main_video_task.h"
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
#include "player_views.h"
#include "save_state_views.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_departure_tables.h"
#include "scene_functions.h"
#include "scene_script.h"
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

/* 0x800FC928 */
void NinoEvent3D_RespawnEntitiesAndFinish(EventScene *scene)
{
    Player *player;
    switch (scene->phase) {
        case 0:
            scene->phase++;
        case 1:
            if (g_screenFadeDirection == 0) {
                if (scene->flags & EVENT_SKIPPED) {
                    StartScreenFade(FADE_IN_FROM_BLACK_FAST, 0);
                }
                scene->phase++;
            }
            break;
        case 2:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            SpawnStageEntities(g_ninoEvent3DStageEntities, 9);
            ReleasePlayerFromEvent();
            RestoreSceneControlLock();
            player = &g_player;
            player->airborne = 0;
            player->flags |= ENTITY_VISIBLE;
            FinishEventScene();
            break;
    }
}

/* 0x800FC7B8 */
void NinoEvent3D_StartAndHidePlayer(EventScene *scene)
{
    Player *player = &g_player;
    int result;
    switch (scene->phase) {
        case 0:
            ControlEntityPools(POOLS_ALL_BUT_PLAYER, POOLS_REMOVE);
            BeginEventSceneTimeline(g_ninoEvent3DCameraScript, g_ninoEvent3DTimeline);
            ResetSceneViewState();
            PLAYER_DATA(player)->scene.rotationOffset[0] = 0;
            PLAYER_DATA(player)->scene.rotationOffset[1] = 0;
            PLAYER_DATA(player)->scene.eyesHeld = 0;
            PLAYER_DATA(player)->scene.mouthHeld = 0;
            FIObjectPlaced(&g_player); /* frame interpolation */
            player->position.components.x.value = WORLD_UNITS(-2448);
            player->position.components.y.value = WORLD_UNITS(-2049);
            player->position.components.z.value = WORLD_UNITS(2752);
            player->rotation.heading = 0;
            player->flags &= ~ENTITY_VISIBLE;
            scene->phase = 1;
        case 1:
            result = TryEnterPlayerEventState();
            if (result == 0) {
                EVENT_START_STEP(scene, 1);
                RequestPlayerAnimation(PLAYER_ANIMATION_STAND, 0, PLAYER_ANIMATION_RESTART);
            }
            break;
    }
}

/* clang-format off */
/* 0x8010810C */
EntitySpawn g_ninoEvent3DStageEntities[9] = {
    { ENTITY_ACTIVE                 , 1, SPAWN_SMALL, SPAWN_LATE_UPDATE      , 0x01, 0, 0, 0, { 0, 0, 0, 0 },     0, -14336,  8192,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_MODEL, SPAWN_STAGE_TYPE | 0x02, 0x2F, 0, 0, 0, { 0, 0, 0, 0 }, -1024,  -2048,  2048,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 3, SPAWN_MODEL, SPAWN_STAGE_TYPE | 0x02, 0x1E, 0, 0, 0, { 0, 0, 0, 0 },  -768,  -2048,  -768, 1024 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 4, SPAWN_ACTOR, 0x02                   , 0x30, 1, 0, 0, { 0, 0, 0, 0 }, -3840,  -1792, -2560, 2048 },
    { ENTITY_ACTIVE                 , 5, SPAWN_MODEL, SPAWN_STAGE_TYPE | 0x02, 0x2D, 0, 2, 0, { 0, 0, 0, 0 }, -2448,  -2192,  3072,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 6, SPAWN_MODEL, SPAWN_STAGE_TYPE | 0x02, 0x21, 0, 0, 0, { 0, 0, 0, 0 },   256,  -2368, -3584, 2048 },
    { ENTITY_ACTIVE                 , 7, SPAWN_SMALL, 0x02                   , 0x0A, 0, 2, 0, { 0, 0, 0, 0 }, -2448,  -2192,  3072,    0 },
    { ENTITY_ACTIVE                 , 8, SPAWN_SMALL, 0x02                   , 0x0A, 0, 3, 0, { 0, 0, 0, 0 }, -2448,  -2192,  3072,    0 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 9, SPAWN_MODEL, SPAWN_STAGE_TYPE | 0x02, 0x01, 0, 0, 0, { 0, 0, 0, 0 },     0,  -3072,  2624,    0 },
};
/* clang-format on */
