#include "angles.h"
#include "camera.h"
#include "controller.h"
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
#include "player.h"
#include "player_functions.h"
#include "player_views.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "state_tables.h"
#include "units.h"
#include "world_units.h"

/* 0x800FCC78 */
void PokteCavernsA_AmbushAtBombSchematicChest(SmallEntity *self)
{
    FlaggedEntitySpawn *record;
    signed char count;
    switch (self->step) {
        case 0:
            SpawnTriggerGroup(3);
            if (IsGameFlagSet(FLAG_RUIN_ENEMY_LAYOUT_3)) {
                if (IsGameFlagSet(FLAG_POKTE_CAVERNS_A_BOMB_SCHEMATIC_CHEST_OPENED))
                    return;
                self->step = 1;
                return;
            }
            self->step = 2;
            return;
        case 1:
            if (IsGameFlagSet(FLAG_POKTE_CAVERNS_A_BOMB_SCHEMATIC_CHEST_OPENED)) {
                record = g_pokteCavernsABombSchematicChestAmbush;
                count = 0;
                do {
                    SpawnPlacedActor(&record[count], 1);
                    count++;
                } while (count < 4);
                self->step = 2;
            }
            return;
        case 2:
            return;
    }
}

/* 0x800FCFE4 */
void PokteCavernsA_AmbushAtZennyChest(SmallEntity *self)
{
    FlaggedEntitySpawn *record;
    signed char count;
    switch (self->step) {
        case 0:
            SpawnTriggerGroup(7);
            if (IsGameFlagSet(FLAG_RUIN_ENEMY_LAYOUT_2)) {
                if (IsGameFlagSet(FLAG_POKTE_CAVERNS_A_4000_ZENNY_CHEST_OPENED))
                    return;
                self->step = 1;
                return;
            }
            self->step = 2;
            return;
        case 1:
            if (IsGameFlagSet(FLAG_POKTE_CAVERNS_A_4000_ZENNY_CHEST_OPENED)) {
                record = g_pokteCavernsAZennyChestAmbush;
                count = 0;
                do {
                    SpawnPlacedActor(&record[count], 1);
                    count++;
                } while (count < 5);
                self->step = 2;
            }
            return;
        case 2:
            return;
    }
}
