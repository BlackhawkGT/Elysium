#include "galgalfummi_arena_controller.h"
#include "shoebafun_sparkle.h"
#include "state_tables.h"

void GalgalfummiArenaController_SpawnBossAndOtomarns(SmallEntity *self);
void GalgalfummiArenaController_SpawnEnemiesUntilCleared(SmallEntity *self);

/* 0x80106F28 in DAT/ST14T.BIN and DAT/ST43T.BIN */
SmallEntityFunc g_galgalfummiArenaControllerStates[] = {
    GalgalfummiArenaController_SpawnBossAndOtomarns,
    GalgalfummiArenaController_SpawnEnemiesUntilCleared,
    GalgalfummiArenaController_RemoveWhenIdle,
};
