#include "calbania_event_69_spawns.h"
#include "entity_spawn.h"
#include "player.h"
#include "state_tables.h"

/* 0x80108D80 */
CalbaniaEvent69Entities g_calbaniaEvent69Entities = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 0, SPAWN_ACTOR, 0x00, 0x2F, 0, 0, 0, { 0, 0, 0, 0 }, -1792, -593, -1280, 3584 },
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 1, SPAWN_ACTOR, 0x00, 0x80, 0, 0, 0, { 1, 0, 0, 0 }, -2304, -1408, -256, 0 }
};

/* 0x80108DA8 */
EntitySpawn g_calbaniaEvent69ShuttleFlyingAway[1] = {
    { ENTITY_ACTIVE | ENTITY_VISIBLE, 2, SPAWN_ACTOR, 0x00, 0x80, 0, 0, 0, { 2, 0, 0, 0 }, 0, 0, -1024, 0 },
};
