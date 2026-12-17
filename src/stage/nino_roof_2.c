#include "angles.h"
#include "callbacks.h"
#include "camera.h"
#include "controller.h"
#include "dialogue_event.h"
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
#include "main_disc.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "message_ids.h"
#include "player.h"
#include "player_functions.h"
#include "player_views.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "sound_names.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"
#include "nino_stage_updates.h"
#include "calinca_tundra_stage.h"
#include "game_bin_gameplay.h"

/* 0x800E7934 */
void UpdateNinoRoofArea1(StageEventState *state)
{
    if (g_eventSceneFlags != 0) {
        return;
    }
    switch (state->step) {
        case 0:
            SetGameFlag(FLAG_ALL_DOORS_LOCKED);
            if (IsGameFlagSet(FLAG_NINO_ROOF_HANGAR_SCENE_SEEN)) {
                SetNinoRoofCenterPieces(2);
                SpawnStageEntities(g_ninoRoofArea1Entities, 2);
                PlaySoundAlways(MUSIC_PARABOLA_GUN_MISSION);
                PlayMissionStart(state, MESSAGE_NINO_ROOF_PARABOLA_GUN_MISSION);
                STAGE_EVENT_DATA(state)->pairs.stepAndSubStep = 1;
                return;
            }
            state->step = 3;
            break;
        case 1:
            if (!PlayMissionStart(state, MESSAGE_NINO_ROOF_PARABOLA_GUN_MISSION)) {
                return;
            }
            state->step = 2;
            break;
        case 2:
            if (IsGameFlagSet(FLAG_NINO_ROOF_COUNTER_FULL) && g_dialogueEvent.active == 0) {
                IncrementSceneCommandCounter();
                StartEventScene(EVENT_SCENE_NINO_3B);
                ClearGameFlag(FLAG_PARABOLA_GUN_DESTROYED);
                state->step = 3;
                break;
            }
            if (!IsGameFlagSet(FLAG_PARABOLA_GUN_DESTROYED)) {
                return;
            }
            if (g_playerLife < 0) {
                return;
            }
            BeginDialogueAtPosition(0, 0, 11, 0, MESSAGE_NINO_ROOF_WARP_TO_STAGE_46);
            state->step = 3;
            break;
    }
}

/* 0x800E760C */
void UpdateNinoRoof(void)
{
    StageEventState *state = &g_stageEventState;
    StageAreaUpdate **areaUpdates = g_ninoRoofAreaUpdates;
    areaUpdates[g_gameplayState.storyProgress][g_gameplayState.location.bytes.area](state);
    if (IsGameFlagSet(FLAG_STAGE_SCENE_REQUESTED))
        StartEventScene(EVENT_SCENE_STAGE_SCENE);
}

/* clang-format off */
/* 0x800FF884 */
EntitySpawn g_ninoRoofArea1Entities[2] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00            , 0x5E, 0, 0, 0, { 0, 0, 0, 0 }, -128, -3393, 0, 3072 }, /* parabola gun */
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_MODEL, SPAWN_STAGE_TYPE, 0x38, 0, 0, 0, { 0, 0, 0, 0 }, 9728, -3328, 0,  128 }, /* Glyde's missile launcher */
};
/* clang-format on */
