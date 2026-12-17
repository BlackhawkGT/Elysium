/* Which of the game's lists an object is in, its place, and the function its update runs */

#include <stddef.h>

#include "entity_pool_updates.h"
#include "game_globals.h"
#include "state_tables.h"
#include "game_functions.h"
#include "draw_env.h"
#include "area_door.h"
#include "callbacks_entity.h"
#include "flag_names.h"
#include "message_window.h"
#include "area_transition.h"
#include "audio_state.h"
#include "camera.h"
#include "collision_test.h"
#include "dialogue_event.h"
#include "event_scene.h"
#include "gameplay_state.h"
#include "map_drawing.h"
#include "player_record.h"
#include "player_struct.h"
#include "stage_tables.h"

#include "game_platform/objects.h"

const ObjectListLayout g_objectLists[OBJECT_LISTS] = {
    {(uint8_t *)g_actors, 32, sizeof(Actor), offsetof(Actor, data), sizeof(g_actors[0].data), 0x8007A150u, 364,
     0x14C, 32},
    {(uint8_t *)g_objects, 32, sizeof(SceneObject), offsetof(SceneObject, data), sizeof(g_objects[0].data),
     0x80085230u, 220, 0xBC, 32},
    {(uint8_t *)g_models, 64, sizeof(Model), offsetof(Model, data), sizeof(g_models[0].data), 0x80098B18u, 204,
     0xBC, 16},
    {(uint8_t *)g_units, 64, sizeof(Unit), offsetof(Unit, data), sizeof(g_units[0].data), 0x80097B48u, 40, 0x18,
     16},
    {(uint8_t *)g_smallEntities, 32, sizeof(SmallEntity), offsetof(SmallEntity, data),
     sizeof(g_smallEntities[0].data), 0x8009E5C8u, 32, 0x18, 8},
    {(uint8_t *)g_effects, 16, sizeof(Effect), offsetof(Effect, data), sizeof(g_effects[0].data), 0x80086DB0u,
     256, 0xBC, 32},
};


/* Every list's objects begin alike, with flags, engine flags, index, spawn flags, type, subtype and so on */
uintptr_t ObjectUpdateFunction(const void *object, const char **list, int *index)
{
    const uint8_t *o = (const uint8_t *)object;
    const EntityBody *body = (const EntityBody *)object;
    const uint8_t *actors = (const uint8_t *)g_actors, *objects = (const uint8_t *)g_objects;
    const uint8_t *models = (const uint8_t *)g_models, *smalls = (const uint8_t *)g_smallEntities;
    const uint8_t *units = (const uint8_t *)g_units, *effects = (const uint8_t *)g_effects;
    if (o >= actors && o < actors + 24 * sizeof(Actor)) {
        *list = "actor";
        *index = (int)((o - actors) / sizeof(Actor));
        /* While the pause or the sub-screen runs, the table has only the menu's type */
        return g_actorTypes[body->type] ? (uintptr_t)g_actorTypes[body->type][body->subtype] : 0;
    }
    if (o >= objects && o < objects + 32 * sizeof(SceneObject)) {
        *list = "object";
        *index = (int)((o - objects) / sizeof(SceneObject));
        return (body->spawnFlags & SPAWN_STAGE_TYPE) ? (uintptr_t)g_objectTypes[body->type]
                                                     : (uintptr_t)g_effectTypes[body->type];
    }
    if (o >= models && o < models + 64 * sizeof(Model)) {
        *list = "model";
        *index = (int)((o - models) / sizeof(Model));
        return (body->spawnFlags & SPAWN_STAGE_TYPE)
                   ? (uintptr_t)g_modelTypes[body->type][body->subtype]
                   : (uintptr_t)g_commonModelTypes[body->type];
    }
    if (o >= units && o < units + 64 * sizeof(Unit)) {
        *list = "unit";
        *index = (int)((o - units) / sizeof(Unit));
        return (body->spawnFlags & SPAWN_STAGE_TYPE) ? (uintptr_t)g_unitTypes[body->type]
                                                     : (uintptr_t)g_commonUnitTypes[body->type];
    }
    if (o >= smalls && o < smalls + 32 * sizeof(SmallEntity)) {
        *list = "small entity";
        *index = (int)((o - smalls) / sizeof(SmallEntity));
        return (uintptr_t)g_smallTypes[body->type];
    }
    if (o >= effects && o < effects + 16 * sizeof(Effect)) {
        *list = "effect";
        *index = (int)((o - effects) / sizeof(Effect));
        return (uintptr_t)g_effectTypes[body->type];
    }
    if (o == &g_player.lockOnIndex) {
        *list = "the lock-on";
    } else if (o == (const uint8_t *)&g_player) {
        *list = "MegaMan";
    } else {
        *list = "something outside the lists";
    }
    *index = -1;
    return 0;
}

int ObjectList(const void *object, int *size)
{
    const uint8_t *o = (const uint8_t *)object;
    const uint8_t *actors = (const uint8_t *)g_actors, *objects = (const uint8_t *)g_objects;
    const uint8_t *models = (const uint8_t *)g_models, *smalls = (const uint8_t *)g_smallEntities;
    const uint8_t *units = (const uint8_t *)g_units, *effects = (const uint8_t *)g_effects;
    if (o >= actors && o < actors + 24 * sizeof(Actor)) {
        *size = (int)sizeof(Actor);
        return OBJECT_ACTORS;
    }
    if (o >= objects && o < objects + 32 * sizeof(SceneObject)) {
        *size = (int)sizeof(SceneObject);
        return OBJECT_OBJECTS;
    }
    if (o >= models && o < models + 64 * sizeof(Model)) {
        *size = (int)sizeof(Model);
        return OBJECT_MODELS;
    }
    if (o >= units && o < units + 64 * sizeof(Unit)) {
        *size = (int)sizeof(Unit);
        return OBJECT_UNITS;
    }
    if (o >= smalls && o < smalls + 32 * sizeof(SmallEntity)) {
        *size = (int)sizeof(SmallEntity);
        return OBJECT_SMALL_ENTITIES;
    }
    if (o >= effects && o < effects + 16 * sizeof(Effect)) {
        *size = (int)sizeof(Effect);
        return OBJECT_EFFECTS;
    }
    *size = 0;
    return -1;
}

int ObjectListPlace(const void *object, int *place)
{
    const uint8_t *o = object;
    for (int i = 0; i < OBJECT_LISTS; ++i) {
        const ObjectListLayout *list = &g_objectLists[i];
        if (o >= list->first && o < list->first + list->count * list->size &&
            (size_t)(o - list->first) % list->size == 0) {
            *place = (int)((size_t)(o - list->first) / list->size);
            return i;
        }
    }
    return -1;
}

/* Units and small entities keep their place in whole units, the other lists in 16.16 fixed point */
void ObjectPlace(const void *object, int list, int *place)
{
    if (list == OBJECT_UNITS || list == OBJECT_SMALL_ENTITIES) {
        const Unit *unit = (const Unit *)object;
        place[0] = unit->position.x;
        place[1] = unit->position.y;
        place[2] = unit->position.z;
    } else {
        const EntityBody *body = (const EntityBody *)object;
        place[0] = body->position.components.x.parts.units;
        place[1] = body->position.components.y.parts.units;
        place[2] = body->position.components.z.parts.units;
    }
}
