/* The game's side of the spawn menu (F4) */

#include <stddef.h>
#include <string.h>

#include "game_globals.h"
#include "game_functions.h"
#include "draw_env.h"
#include "effect_functions.h"
#include "entity_allocators.h"
#include "entity_model_parts.h"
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
#include "game_platform/debug/spawning.h"

void *SpawnObject(const EntitySpawn *spawn, int x, int y, int z, int angle)
{
    void *object = NULL;
    switch (spawn->pool) {
    case MAKE_EFFECT:
        object = CreateEffect();
        break;
    case MAKE_ACTOR:
        object = CreateActor();
        break;
    case MAKE_OBJECT:
        object = CreateStageObject();
        break;
    case MAKE_MODEL:
        object = CreateStageModel();
        break;
    case MAKE_COMMON_MODEL:
        object = CreateCommonModel();
        break;
    case MAKE_UNIT:
        object = CreateStageUnit();
        break;
    case MAKE_COMMON_UNIT:
        object = CreateCommonUnit();
        break;
    case MAKE_SMALL_ENTITY:
        object = CreateSmallEntity();
        break;
    }
    if (!object) {
        return NULL;
    }
    if (spawn->pool >= MAKE_UNIT) {
        Unit *unit = (Unit *)object; /* small entities keep the same beginning and place */
        unit->flags |= spawn->flags;
        unit->spawnFlags |= spawn->spawnFlags;
        unit->type = spawn->type;
        unit->subtype = spawn->subtype;
        unit->variant = spawn->variant;
        unit->statsRow = spawn->statsRow;
        memcpy(&unit->spawn.spawnSettings, spawn->settings, sizeof unit->spawn.spawnSettings);
        unit->position.x = (int16_t)x;
        unit->position.y = (int16_t)y;
        unit->position.z = (int16_t)z;
        unit->extra.heading = (int16_t)angle;
    } else {
        EntityBody *body = (EntityBody *)object;
        body->flags |= spawn->flags;
        body->spawnFlags |= spawn->spawnFlags;
        body->type = spawn->type;
        body->subtype = spawn->subtype;
        body->variant = spawn->variant;
        body->statsRow = spawn->statsRow;
        memcpy(&body->spawn.spawnSettings, spawn->settings, sizeof body->spawn.spawnSettings);
        body->position.components.x.value = body->previousPosition.x.value = (uint32_t)x << 16;
        body->position.components.y.value = body->previousPosition.y.value = (uint32_t)y << 16;
        body->position.components.z.value = body->previousPosition.z.value = (uint32_t)z << 16;
        body->rotation.pitch = body->previousRotation.pitch = 0;
        body->rotation.heading = body->previousRotation.heading = (int16_t)angle;
        body->rotation.roll = body->previousRotation.roll = 0;
    }
    return object;
}

void *SpawnObjectCopy(int list, const void *object, int dx, int dy, int dz)
{
    const uint8_t spawnFlags = ((const EntityBody *)object)->spawnFlags;
    uint8_t *copy = NULL;
    size_t size = 0;
    switch (list) {
    case OBJECT_ACTORS:
        copy = (uint8_t *)CreateActor();
        size = sizeof(Actor);
        break;
    case OBJECT_OBJECTS:
        copy = (uint8_t *)CreateObject(spawnFlags);
        size = sizeof(SceneObject);
        break;
    case OBJECT_MODELS:
        copy = (uint8_t *)CreateModel(spawnFlags);
        size = sizeof(Model);
        break;
    case OBJECT_UNITS:
        copy = (uint8_t *)CreateUnit(spawnFlags);
        size = sizeof(Unit);
        break;
    case OBJECT_SMALL_ENTITIES:
        copy = (uint8_t *)CreateSmallEntity();
        size = sizeof(SmallEntity);
        break;
    case OBJECT_EFFECTS:
        copy = (uint8_t *)CreateEffect();
        size = sizeof(Effect);
        break;
    }
    if (!copy) {
        return NULL;
    }
    {
        /* the list's first index + the copy's place, which hit spheres go by */
        const uint8_t index = ((EntityBody *)copy)->index;
        memcpy(copy, object, size);
        ((EntityBody *)copy)->index = index;
    }
    if (list == OBJECT_ACTORS && ((Actor *)copy)->partGroups != 0) {
        Actor *actor = (Actor *)copy;
        uint32_t groups = actor->partGroups;
        int count = 0;
        for (; groups != 0; groups >>= 1) {
            count += (int)(groups & 1);
        }
        actor->partGroups = 0;
        ReserveModelPartGroups(actor, count);
    }
    if (list == OBJECT_UNITS || list == OBJECT_SMALL_ENTITIES) {
        ShortVector *place = &((Unit *)copy)->position;
        place->x = (int16_t)(place->x + dx);
        place->y = (int16_t)(place->y + dy);
        place->z = (int16_t)(place->z + dz);
    } else {
        EntityPositionData *place = &((EntityBody *)copy)->position;
        place->components.x.value = (int32_t)((uint32_t)place->components.x.value + ((uint32_t)dx << 16));
        place->components.y.value = (int32_t)((uint32_t)place->components.y.value + ((uint32_t)dy << 16));
        place->components.z.value = (int32_t)((uint32_t)place->components.z.value + ((uint32_t)dz << 16));
    }
    return copy;
}
