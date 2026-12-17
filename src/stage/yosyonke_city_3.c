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
#include "stage_functions.h"
#include "gameplay_state.h"
#include "stage_event_state.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"

/* 0x800EF554 */
void SpawnRollInYosyonkeCity(SmallEntity *spawner)
{
    ZeroWordRange(&spawner->data, &spawner->data.words[1]);
    if (g_gameplayState.location.bytes.area == 0 && g_gameplayState.storyProgress == 0 &&
        !IsGameFlagSet(FLAG_YOSYONKE_B_SCENE_4D_SEEN)) {
        Actor *roll;
        if (SpawnAndPlaceActor(&g_yosyonkeRollSettings, &g_yosyonkeRollSettings.x, &roll))
            PlaceRollAtYosyonkeEntrance((struct EntityBody *)roll);
    }
    ENTITY_START_STATE(spawner, 1);
    DoNothingForSmallEntity(spawner);
}
