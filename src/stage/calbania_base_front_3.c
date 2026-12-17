#include "angles.h"
#include "camera.h"
#include "controller.h"
#include "effect_sprite.h"
#include "effects_small.h"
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
#include "random.h"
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
#include "calbania_base_front_stage.h"

/* 0x800FB1A8 */
void CheckPlayerAtSpotAndSetStoryFlags(SmallEntity *self)
{
    int setFlags;
    SmallSpawnerData *data = SMALL_SPAWNER_DATA(self);
    switch (self->phase) {
        case 0:
            if (((uint32_t)(uint16_t)g_player.position.components.x.parts.units - 4983) <= 768 &&
                (uint16_t)(g_player.position.components.z.parts.units + 768) <= 1024 &&
                *(signed char *)&g_player.airborne == 0) {
                if (data->extra.actors.actorA != 0 &&
                    g_actors[data->extra.actors.actorA - ACTOR_FIRST_INDEX].moveHeading != 0) {
                    SetGameFlag(FLAG_CALBANIA_BASE_FRONT_APPO_ARRIVED);
                }
                if (data->extra.actors.actorB != 0 &&
                    g_actors[data->extra.actors.actorB - ACTOR_FIRST_INDEX].moveHeading != 0) {
                    SetGameFlag(FLAG_CALBANIA_BASE_FRONT_DAH_ARRIVED);
                }
                setFlags = 0;
                if (IsGameFlagSet(FLAG_CALBANIA_BASE_FRONT_APPO_ARRIVED) != 0) {
                    setFlags = 1;
                }
                if (IsGameFlagSet(FLAG_CALBANIA_BASE_FRONT_DAH_ARRIVED) != 0) {
                    setFlags += 2;
                }
                switch (setFlags) {
                    case 0:
                        return;
                    case 2:
                        SetGameFlag(FLAG_CALBANIA_BASE_FRONT_DAH_ARRIVED_FIRST);
                    case 1:
                        SetGameFlag(FLAG_CALBANIA_BASE_FRONT_ONE_ARRIVED);
                        break;
                    case 3:
                        SetGameFlag(FLAG_CALBANIA_BASE_FRONT_BOTH_ARRIVED);
                        self->step = 2;
                        break;
                }
                self->phase = 1;
                g_player.interactTarget = 0;
                g_player.carryFlags = 0;
            }
            break;
        case 1:
            if (IsGameFlagSet(FLAG_CALBANIA_BASE_FRONT_APPO_ARRIVED) != 0) {
                *(uint32_t *)&g_actors[data->extra.actors.actorA - ACTOR_FIRST_INDEX].state = 3;
            }
            if (IsGameFlagSet(FLAG_CALBANIA_BASE_FRONT_DAH_ARRIVED) != 0) {
                *(uint32_t *)&g_actors[data->extra.actors.actorB - ACTOR_FIRST_INDEX].state = 3;
            }
            self->phase = 2;
        case 2:
            if (g_eventSceneFlags == 0) {
                SpawnActorsByAliveCount(self);
                self->step = 2;
                ENTITY_RESET_PHASE(self);
            }
            return;
    }
}

/* 0x800FAEA8 */
void SpawnActorGroupsByStoryFlags(SmallEntity *self)
{
    int flagSet;
    SmallSpawnerData *data = SMALL_SPAWNER_DATA(self);
    switch (self->phase) {
        case 0:
            flagSet = IsGameFlagSet(FLAG_KITO_VILLAGE_SCENE_10_SEEN);
            if (flagSet != 0) {
                SetGameFlag(0x599);
            }
            self->phase = 1;
            flagSet = IsGameFlagSet(FLAG_CALBANIA_BASE_FRONT_FIRST_GROUP_SPAWNED);
            if (flagSet != 0) {
                self->phase = 3;
            }
            flagSet = IsGameFlagSet(FLAG_CALBANIA_BASE_FRONT_ONE_ARRIVED);
            if (flagSet != 0) {
                self->phase = 4;
            }
            flagSet = IsGameFlagSet(FLAG_CALBANIA_BASE_FRONT_BOTH_ARRIVED);
            if (flagSet != 0) {
                self->phase = 5;
            }
            flagSet = IsGameFlagSet(FLAG_CALBANIA_BASE_FRONT_SCENE_20_REQUESTED);
            if (flagSet != 0) {
                self->phase = 6;
            }
            if (g_storyProgress != 8) {
                self->phase = 6;
                return;
            }
            break;
        case 1:
            SpawnFixedActorGroup(self);
            SetGameFlag(FLAG_CALBANIA_BASE_FRONT_FIRST_GROUP_SPAWNED);
            self->phase = 2;
            return;
        case 2:
            if (g_eventSceneFlags == 0) {
                SpawnTwoListedActors(self);
                SpawnCountedListedActor(self);
                SpawnSixListedActors(self);
                if (data->extra.actors.actorA != 0) {
                    g_actors[data->extra.actors.actorA - ACTOR_FIRST_INDEX].position.components.x.parts.units = -3698;
                    g_actors[data->extra.actors.actorA - ACTOR_FIRST_INDEX].position.components.y.parts.units = -700;
                    g_actors[data->extra.actors.actorA - ACTOR_FIRST_INDEX].position.components.z.parts.units = -2122;
                }
                if (data->extra.actors.actorB != 0) {
                    g_actors[data->extra.actors.actorB - ACTOR_FIRST_INDEX].position.components.x.parts.units = -4334;
                    g_actors[data->extra.actors.actorB - ACTOR_FIRST_INDEX].position.components.y.parts.units = -726;
                    g_actors[data->extra.actors.actorB - ACTOR_FIRST_INDEX].position.components.z.parts.units = -1695;
                }
                self->step = 1;
                ENTITY_RESET_PHASE(self);
                return;
            }
            break;
        case 3:
            SpawnTwoListedActors(self);
            SpawnCountedListedActor(self);
            SpawnSixListedActors(self);
            self->step = 1;
            ENTITY_RESET_PHASE(self);
            return;
        case 4:
            SpawnTwoListedActors(self);
            SpawnCountedListedActor(self);
            SpawnSixListedActors(self);
            self->step = 2;
            ENTITY_RESET_PHASE(self);
            return;
        case 5:
            SpawnTwoListedActors(self);
            SpawnCountedListedActor(self);
            SpawnSixListedActors(self);
            self->step = 3;
            ENTITY_RESET_PHASE(self);
            return;
        case 6:
            RemoveSmallEntity(self);
    }
}
