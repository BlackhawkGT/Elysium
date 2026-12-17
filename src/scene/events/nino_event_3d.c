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
#include "item_ids.h"
#include "items.h"
#include "player.h"
#include "scalar_types.h"
#include "stage_event_state.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"
#include "area_transition.h"
#include "audio_functions.h"
#include "controller.h"
#include "dialogue_event.h"
#include "event_scene_views.h"
#include "long_vector_views.h"
#include "menu_data.h"
#include "menu_functions.h"
#include "message_data.h"
#include "message_functions.h"
#include "minimap_runtime_state.h"
#include "packet_tags.h"
#include "player_functions.h"
#include "player_position_words.h"
#include "player_struct.h"
#include "player_views.h"
#include "save_state_views.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "stage57_scene.h"
#include "stage_data.h"
#include "stage_functions.h"
#include "townsperson.h"
#include "weapon_functions.h"
#include "world_functions.h"
#include "staff_roll.h"
#include "staff_roll_steps.h"
#include "scene_script.h"
#include "game_bin_functions.h"
#include "game_player_status.h"
#include "main_video_task.h"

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
