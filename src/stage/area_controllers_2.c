#include "calbania_base_front_stage.h"
#include "counted_spawn_views.h"
#include "entity_allocation_views.h"
#include "angles.h"
#include "camera.h"
#include "controller.h"
#include "drache_ships.h"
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
#include "map_piece.h"
#include "menu_functions.h"
#include "message_functions.h"
#include "minimap_runtime_state.h"
#include "player.h"
#include "player_functions.h"
#include "player_position_words.h"
#include "player_views.h"
#include "render_functions.h"
#include "scalar_types.h"
#include "scene_data.h"
#include "scene_functions.h"
#include "sera.h"
#include "stage_data.h"
#include "stage_event_state.h"
#include "stage_functions.h"
#include "stage_spawner_data.h"
#include "state_tables.h"
#include "units.h"
#include "weapon_functions.h"
#include "world_units.h"
#include "random.h"
#include "stage_spawn_spots.h"
#include "entity_allocators.h"

/* 0x800F9940 */
uint8_t *SpawnCountedGlydeDrache(short *placement, int variant, int setting, int setting2, int setting3,
                                 short *targetSpot, int countingGroup)
{
    Model *model;
    model = CreateStageModel();
    if (model != 0) {
        model->spawnFlags |= 2;
        model->flags = 3;
        model->type = 0x1b;
        model->subtype = 0;
        model->variant = variant;
        model->spawn.settings.spawnSetting = setting;
        model->spawn.settings.spawnSetting2 = setting2;
        model->spawn.settings.spawnSetting3 = setting3;
        model->position.components.x.parts.units = *placement;
        model->position.components.y.parts.units = placement[1];
        model->position.components.z.parts.units = placement[2];
        model->rotation.heading = placement[3];
        model->travelHeadingData.targetX = *targetSpot;
        model->targetZData.targetZ = targetSpot[2];
        TrackCountingSpawn(model, countingGroup);
    }
    return (uint8_t *)model;
}

/* 0x800FED0C */
uint8_t *SpawnCountedFrongel(short *placement, uint8_t variant, int setting, int countingGroup)
{
    Actor *actor;
    actor = CreateActor();
    if (actor != 0) {
        actor->flags = 3;
        actor->type = 0x31;
        actor->subtype = 1;
        actor->variant = variant;
        actor->spawnFlags |= 2;
        actor->position.components.x.parts.units = *placement;
        actor->position.components.y.parts.units = placement[1];
        actor->position.components.z.parts.units = placement[2];
        actor->rotation.heading = placement[3];
        *(uint16_t *)&actor->spawn.settings.spawnSetting = setting;
        TrackCountingSpawn(actor, countingGroup);
    }
    return (uint8_t *)actor;
}

/* 0x800F9C08 */
uint8_t *SpawnCountedGlydeDracheAtPoint(int variant, int setting, struct SpawnSpot *point, int countingGroup)
{
    Model *model;
    model = CreateStageModel();
    if (model != 0) {
        model->flags = 3;
        model->type = 0x1b;
        model->subtype = 0;
        model->variant = (uint8_t)variant;
        model->spawnFlags |= 2;
        model->spawn.settings.spawnSetting = (uint8_t)setting;
        model->spawn.settings.spawnSetting2 = 0;
        model->position.components.x.value = point->x << 16;
        model->position.components.y.value = point->y << 16;
        model->position.components.z.value = point->z << 16;
        TrackCountingSpawn(model, countingGroup);
    }
    return (uint8_t *)model;
}

/* 0x800EEBD4 */
uint32_t PlaceActorAtYosyonkeEntrance(EntityBody *actor)
{
    uint32_t entrance;
    if (g_player.position.components.x.parts.units == 0 && g_player.position.components.z.parts.units == 2560) {
        entrance = 1;
        actor->position.components.x.parts.units = 0;
        actor->position.components.z.parts.units = 2432;
        actor->rotation.heading = 2048;
    } else if (g_player.position.components.x.parts.units == 2080 &&
               g_player.position.components.z.parts.units == 1536) {
        entrance = 2;
        actor->position.components.x.parts.units = 2224;
        actor->position.components.z.parts.units = 1536;
        actor->rotation.heading = 1024;
    } else if (g_player.position.components.x.parts.units == -1408 &&
               g_player.position.components.z.parts.units == 16) {
        entrance = 3;
        actor->position.components.x.parts.units = -1280;
        actor->position.components.z.parts.units = 16;
        actor->rotation.heading = 1024;
    } else if (g_player.position.components.x.parts.units == 1536 &&
               g_player.position.components.z.parts.units == -2736) {
        entrance = 4;
        actor->position.components.x.parts.units = 1536;
        actor->position.components.z.parts.units = -2560;
        actor->rotation.heading = 0;
    } else {
        entrance = 5;
        actor->position.components.x.parts.units = 144;
        actor->position.components.z.parts.units = -112;
        actor->rotation.heading = 1744;
    }
    return entrance;
}

/* 0x800F9D48 */
void PickNextSpawnSpots(SmallSpawnerData *spots)
{
    uint32_t random;
    random = NEXT_RANDOM_SEED2(g_randomSeed);
    g_randomSeed = random;
    spots->extra.actors.actorA = ((uint8_t)random & 1) + 1 + spots->extra.actors.actorA & 3;
    spots->extra.actors.actorB = spots->extra.actors.actorB + 1 & 3;
}

/* 0x800FFE8C */
void SpawnInmiiAt(SpawnSpot *placement)
{
    Actor *actor;
    actor = CreateActor();
    if (actor != 0) {
        actor->flags = 3;
        actor->type = 0x1b;
        actor->subtype = 0;
        actor->variant = 0;
        actor->spawnFlags |= 2;
        actor->position.components.x.value = placement->x << 16;
        actor->position.components.y.value = placement->y << 16;
        actor->position.components.z.value = placement->z << 16;
        actor->rotation.heading = placement->a;
    }
}

/* 0x800FB9C4 */
void SpawnCountedListedActor(SmallEntity *self)
{
    SmallSpawnerData *data = SMALL_SPAWNER_DATA(self);
    Actor *actor;
    int i;
    i = 1;
    do {
        i--;
        actor = CreateActor();
        if (actor != 0) {
            actor->flags = g_calbaniaBaseFrontActorSpawns[i].spawn.flags;
            actor->spawnFlags |= g_calbaniaBaseFrontActorSpawns[i].spawn.spawnFlags;
            ((ActorAllocationData *)actor)->initialization.typeWord =
                COUNTED_SPAWN_TYPE_WORD(g_calbaniaBaseFrontActorSpawns, i);
            actor->spawn.spawnSettings = COUNTED_SPAWN_SETTINGS_WORD(g_calbaniaBaseFrontActorSpawns, i);
            actor->position.components.x.parts.units = g_calbaniaBaseFrontActorSpawns[i].spawn.x;
            actor->position.components.y.parts.units = g_calbaniaBaseFrontActorSpawns[i].spawn.y;
            actor->position.components.z.parts.units = g_calbaniaBaseFrontActorSpawns[i].spawn.z;
            actor->rotation.heading = g_calbaniaBaseFrontActorSpawns[i].spawn.heading;
            actor->spawn.settings.spawnSetting = 0;
            actor->spawn.settings.spawnSetting3 = data->extra.actors.actorA;
            actor->spawn.settings.spawnSetting4 = data->extra.actors.actorB;
            TrackCountingSpawn(actor, g_calbaniaBaseFrontActorSpawns[i].stageFlag);
        }
    } while (i != 0);
}
