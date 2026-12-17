#include "entity_spawn.h"
#include "player.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "sulphur_bottom_deck_event_59_spawns.h"

/* 0x800F9D54 */
EntitySpawn g_sulphurBottomDeckEvent59BonneDrache[1] = {
    { ENTITY_ACTIVE, 1, SPAWN_MODEL, 0x08, 0x06, 0, 0, 0, { 0, 0, 0, 0 }, 4608, 1536, -9216, 2048 },
};

/* 0x800FAA4C */
PositionSpot g_sulphurBottomDeckEvent59EffectSpots[11] = {
    { 0, 3840, 0, 256 },       { 1536, 3840, -768, 192 }, { -896, 3872, 768, 384 }, { 768, 3840, 2176, 256 },
    { -256, 3840, 2816, 352 }, { 896, 5072, 448, 288 },   { 256, 3856, 256, 0 },    { 1280, 3824, -1024, 448 },
    { 1664, 3680, 2304, 512 }, { 1024, 3872, 2432, 0 },   { 0, 3856, 3072, 256 },
};

/* 0x800FAAA4 */
SulphurBottomDeckEvent59BlastSpots g_sulphurBottomDeckEvent59BlastSpots = { { 1088, 3808, -3136, 512 },
                                                                            { 1536, 3872, -2880, 320 } };
