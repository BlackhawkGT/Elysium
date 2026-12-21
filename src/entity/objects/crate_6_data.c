#include "entity_pool_updates.h"
#include "game_globals.h"
#include "state_tables.h"

void Crate_RestOnGround(Model *self);
void Crate_Fall(Model *self);
void Crate_KnockedFlying(Model *self);

/* 0x80105C0C in DAT/ST16T.BIN */
ModelFunc g_crateGroundSteps[] = {
    Crate_RestOnGround,
    Crate_Fall,
    Crate_KnockedFlying,
};
