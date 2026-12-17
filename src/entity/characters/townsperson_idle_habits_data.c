#include "state_tables.h"
#include "townsperson_idle.h"
#include "scalar_types.h"

void Townsperson_LookAtPlayerWhenNear(Actor *self);
void Townsperson_IdleAndTurnRandomly(Actor *self);
void Townsperson_StandStill(Actor *self);

/* 0x800EE270 in DAT/ST1AT.BIN */
ActorFunc g_townspersonIdleKinds[] = {
    Townsperson_LookAtPlayerWhenNear,
    Townsperson_IdleAndTurnRandomly,
    Townsperson_StandStill,
};

/* 0x800EF664 in DAT/ST00T.BIN */
uint16_t g_townspersonWatchTimes[16] = {
    180, 120, 180, 240, 180, 300, 180, 240, 180, 300, 180, 240, 180, 120, 180, 240,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_characters_townsperson_idle_habits_data[] = {
    {"DAT/ST00T.BIN", (void *)&g_townspersonIdleKinds, sizeof(g_townspersonIdleKinds)},
    {"DAT/ST00T.BIN", (void *)&g_townspersonWatchTimes, sizeof(g_townspersonWatchTimes)},
    {"DAT/ST08T.BIN", (void *)&g_townspersonIdleKinds, sizeof(g_townspersonIdleKinds)},
    {"DAT/ST08T.BIN", (void *)&g_townspersonWatchTimes, sizeof(g_townspersonWatchTimes)},
    {"DAT/ST09T.BIN", (void *)&g_townspersonIdleKinds, sizeof(g_townspersonIdleKinds)},
    {"DAT/ST09T.BIN", (void *)&g_townspersonWatchTimes, sizeof(g_townspersonWatchTimes)},
    {"DAT/ST0AT.BIN", (void *)&g_townspersonIdleKinds, sizeof(g_townspersonIdleKinds)},
    {"DAT/ST0AT.BIN", (void *)&g_townspersonWatchTimes, sizeof(g_townspersonWatchTimes)},
    {"DAT/ST0BT.BIN", (void *)&g_townspersonIdleKinds, sizeof(g_townspersonIdleKinds)},
    {"DAT/ST0BT.BIN", (void *)&g_townspersonWatchTimes, sizeof(g_townspersonWatchTimes)},
    {"DAT/ST0CT.BIN", (void *)&g_townspersonIdleKinds, sizeof(g_townspersonIdleKinds)},
    {"DAT/ST0CT.BIN", (void *)&g_townspersonWatchTimes, sizeof(g_townspersonWatchTimes)},
    {"DAT/ST0DT.BIN", (void *)&g_townspersonIdleKinds, sizeof(g_townspersonIdleKinds)},
    {"DAT/ST0DT.BIN", (void *)&g_townspersonWatchTimes, sizeof(g_townspersonWatchTimes)},
    {"DAT/ST1703T.BIN", (void *)&g_townspersonIdleKinds, sizeof(g_townspersonIdleKinds)},
    {"DAT/ST1703T.BIN", (void *)&g_townspersonWatchTimes, sizeof(g_townspersonWatchTimes)},
    {"DAT/ST1704T.BIN", (void *)&g_townspersonIdleKinds, sizeof(g_townspersonIdleKinds)},
    {"DAT/ST1704T.BIN", (void *)&g_townspersonWatchTimes, sizeof(g_townspersonWatchTimes)},
    {"DAT/ST1706T.BIN", (void *)&g_townspersonIdleKinds, sizeof(g_townspersonIdleKinds)},
    {"DAT/ST1706T.BIN", (void *)&g_townspersonWatchTimes, sizeof(g_townspersonWatchTimes)},
    {"DAT/ST17T.BIN", (void *)&g_townspersonIdleKinds, sizeof(g_townspersonIdleKinds)},
    {"DAT/ST17T.BIN", (void *)&g_townspersonWatchTimes, sizeof(g_townspersonWatchTimes)},
    {"DAT/ST1902T.BIN", (void *)&g_townspersonIdleKinds, sizeof(g_townspersonIdleKinds)},
    {"DAT/ST1902T.BIN", (void *)&g_townspersonWatchTimes, sizeof(g_townspersonWatchTimes)},
    {"DAT/ST19T.BIN", (void *)&g_townspersonIdleKinds, sizeof(g_townspersonIdleKinds)},
    {"DAT/ST19T.BIN", (void *)&g_townspersonWatchTimes, sizeof(g_townspersonWatchTimes)},
    {"DAT/ST1A01T.BIN", (void *)&g_townspersonIdleKinds, sizeof(g_townspersonIdleKinds)},
    {"DAT/ST1A01T.BIN", (void *)&g_townspersonWatchTimes, sizeof(g_townspersonWatchTimes)},
    {"DAT/ST1AT.BIN", (void *)&g_townspersonIdleKinds, sizeof(g_townspersonIdleKinds)},
    {"DAT/ST1AT.BIN", (void *)&g_townspersonWatchTimes, sizeof(g_townspersonWatchTimes)},
    {"DAT/ST1B01T.BIN", (void *)&g_townspersonIdleKinds, sizeof(g_townspersonIdleKinds)},
    {"DAT/ST1B01T.BIN", (void *)&g_townspersonWatchTimes, sizeof(g_townspersonWatchTimes)},
    {"DAT/ST1BT.BIN", (void *)&g_townspersonIdleKinds, sizeof(g_townspersonIdleKinds)},
    {"DAT/ST1BT.BIN", (void *)&g_townspersonWatchTimes, sizeof(g_townspersonWatchTimes)},
    {"DAT/ST1F01T.BIN", (void *)&g_townspersonIdleKinds, sizeof(g_townspersonIdleKinds)},
    {"DAT/ST1F01T.BIN", (void *)&g_townspersonWatchTimes, sizeof(g_townspersonWatchTimes)},
    {"DAT/ST1F02T.BIN", (void *)&g_townspersonIdleKinds, sizeof(g_townspersonIdleKinds)},
    {"DAT/ST1F02T.BIN", (void *)&g_townspersonWatchTimes, sizeof(g_townspersonWatchTimes)},
    {"DAT/ST1FT.BIN", (void *)&g_townspersonIdleKinds, sizeof(g_townspersonIdleKinds)},
    {"DAT/ST1FT.BIN", (void *)&g_townspersonWatchTimes, sizeof(g_townspersonWatchTimes)},
    {"DAT/ST20T.BIN", (void *)&g_townspersonIdleKinds, sizeof(g_townspersonIdleKinds)},
    {"DAT/ST20T.BIN", (void *)&g_townspersonWatchTimes, sizeof(g_townspersonWatchTimes)},
    {"DAT/ST24T.BIN", (void *)&g_townspersonIdleKinds, sizeof(g_townspersonIdleKinds)},
    {"DAT/ST24T.BIN", (void *)&g_townspersonWatchTimes, sizeof(g_townspersonWatchTimes)},
    {"DAT/ST2502T.BIN", (void *)&g_townspersonIdleKinds, sizeof(g_townspersonIdleKinds)},
    {"DAT/ST2502T.BIN", (void *)&g_townspersonWatchTimes, sizeof(g_townspersonWatchTimes)},
    {"DAT/ST25T.BIN", (void *)&g_townspersonIdleKinds, sizeof(g_townspersonIdleKinds)},
    {"DAT/ST25T.BIN", (void *)&g_townspersonWatchTimes, sizeof(g_townspersonWatchTimes)},
    {"DAT/ST2901T.BIN", (void *)&g_townspersonIdleKinds, sizeof(g_townspersonIdleKinds)},
    {"DAT/ST2901T.BIN", (void *)&g_townspersonWatchTimes, sizeof(g_townspersonWatchTimes)},
    {"DAT/ST29T.BIN", (void *)&g_townspersonIdleKinds, sizeof(g_townspersonIdleKinds)},
    {"DAT/ST29T.BIN", (void *)&g_townspersonWatchTimes, sizeof(g_townspersonWatchTimes)},
    {"DAT/ST2AT.BIN", (void *)&g_townspersonIdleKinds, sizeof(g_townspersonIdleKinds)},
    {"DAT/ST2AT.BIN", (void *)&g_townspersonWatchTimes, sizeof(g_townspersonWatchTimes)},
    {"DAT/ST2CT.BIN", (void *)&g_townspersonIdleKinds, sizeof(g_townspersonIdleKinds)},
    {"DAT/ST2CT.BIN", (void *)&g_townspersonWatchTimes, sizeof(g_townspersonWatchTimes)},
    {"DAT/ST3BT.BIN", (void *)&g_townspersonIdleKinds, sizeof(g_townspersonIdleKinds)},
    {"DAT/ST3BT.BIN", (void *)&g_townspersonWatchTimes, sizeof(g_townspersonWatchTimes)},
    {"DAT/ST3C01T.BIN", (void *)&g_townspersonIdleKinds, sizeof(g_townspersonIdleKinds)},
    {"DAT/ST3C01T.BIN", (void *)&g_townspersonWatchTimes, sizeof(g_townspersonWatchTimes)},
    {"DAT/ST3CT.BIN", (void *)&g_townspersonIdleKinds, sizeof(g_townspersonIdleKinds)},
    {"DAT/ST3CT.BIN", (void *)&g_townspersonWatchTimes, sizeof(g_townspersonWatchTimes)},
    {"DAT/ST3DT.BIN", (void *)&g_townspersonIdleKinds, sizeof(g_townspersonIdleKinds)},
    {"DAT/ST3DT.BIN", (void *)&g_townspersonWatchTimes, sizeof(g_townspersonWatchTimes)},
    {"DAT/ST3ET.BIN", (void *)&g_townspersonIdleKinds, sizeof(g_townspersonIdleKinds)},
    {"DAT/ST3ET.BIN", (void *)&g_townspersonWatchTimes, sizeof(g_townspersonWatchTimes)},
    {"DAT/ST3FT.BIN", (void *)&g_townspersonIdleKinds, sizeof(g_townspersonIdleKinds)},
    {"DAT/ST3FT.BIN", (void *)&g_townspersonWatchTimes, sizeof(g_townspersonWatchTimes)},
    {"DAT/ST40T.BIN", (void *)&g_townspersonIdleKinds, sizeof(g_townspersonIdleKinds)},
    {"DAT/ST40T.BIN", (void *)&g_townspersonWatchTimes, sizeof(g_townspersonWatchTimes)},
    {"DAT/ST47T.BIN", (void *)&g_townspersonIdleKinds, sizeof(g_townspersonIdleKinds)},
    {"DAT/ST47T.BIN", (void *)&g_townspersonWatchTimes, sizeof(g_townspersonWatchTimes)},
    {"DAT/ST4AT.BIN", (void *)&g_townspersonIdleKinds, sizeof(g_townspersonIdleKinds)},
    {"DAT/ST4AT.BIN", (void *)&g_townspersonWatchTimes, sizeof(g_townspersonWatchTimes)},
    {0},
};
