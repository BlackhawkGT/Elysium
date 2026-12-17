#include "game_functions.h"
#include "game_task_loop.h"
#include "game_globals.h"
#include "player_struct.h"
#include "entity_lifetime_functions.h"
#include "background_layers.h"

#define ASSIGN_IDS(base, stride, count, first)                       \
    for (i = 0, entry = (EntityHeader *)(base); i < (count);         \
         ++i, entry = (EntityHeader *)((uint8_t *)entry + (stride))) \
    entry->index = (uint8_t)(i + (first))

/* 0x8003D1E8 */
void ResetEntityPools(int resetSingleton)
{
    unsigned i;
    uint8_t *record;
    EntityHeader *entry;
    if (resetSingleton) {
        record = (uint8_t *)&g_player;
        ZeroWordRange(record, record + sizeof(Player) - sizeof(uint32_t));
        ((EntityHeader *)record)->index = 0;
    }
    record = (uint8_t *)g_actors;
    ZeroWordRange(record, record + 32 * sizeof(Actor) - sizeof(uint32_t));
    g_actorLiveMask = 0;
    g_actorReleaseMask = 0;
    ASSIGN_IDS(record, sizeof(Actor), 32, 0x20);

    record = (uint8_t *)g_effects;
    ZeroWordRange(record, record + 16 * sizeof(Effect) - sizeof(uint32_t));
    g_effectLiveMask = 0;
    g_effectReleaseMask = 0;
    ASSIGN_IDS(record, sizeof(Effect), 16, 0x10);

    record = (uint8_t *)g_objects;
    ZeroWordRange(record, record + 32 * sizeof(SceneObject) - sizeof(uint32_t));
    g_objectLiveMask = 0;
    g_objectReleaseMask = 0;
    ASSIGN_IDS(record, sizeof(SceneObject), 32, 0x40);

    record = (uint8_t *)g_models;
    ZeroWordRange(record, record + 64 * sizeof(Model) - sizeof(uint32_t));
    g_modelLiveMask = 0;
    g_modelLiveMaskHigh = 0;
    g_modelReleaseMask = 0;
    g_modelReleaseMaskHigh = 0;
    ASSIGN_IDS(record, sizeof(Model), 64, 0x60);

    record = (uint8_t *)g_units;
    ZeroWordRange(record, record + 64 * sizeof(Unit) - sizeof(uint32_t));
    g_unitLiveMask[0] = 0;
    g_unitLiveMask[1] = 0;
    g_unitReleaseMask = 0;
    g_unitReleaseMaskHigh = 0;
    ASSIGN_IDS(record, sizeof(Unit), 64, 0xA0);

    record = (uint8_t *)g_smallEntities;
    ZeroWordRange(record, record + 32 * sizeof(SmallEntity) - sizeof(uint32_t));
    g_smallEntityLiveMask = 0;
    g_smallEntityReleaseMask = 0;
    ASSIGN_IDS(record, sizeof(SmallEntity), 32, 0xE0);

    record = (uint8_t *)g_backgroundLayers;
    ZeroWordRange(record, record + sizeof(g_backgroundLayers) - sizeof(uint32_t));
    g_usedModelPartGroups = 0;
    ForgetStaleValues(); /* stale values */
}
