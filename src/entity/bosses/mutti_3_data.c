#include "state_tables.h"
#include "scalar_types.h"

void Mutti_WaitForNextPhase(Model *self);
void Mutti_FlyToSecondPosition(Model *self);
void Mutti_FlyToThirdPosition(Model *self);
void Mutti_SurgeThenBackAway(Model *self);
void Mutti_RockFromHit(Model *self);

/* 0x80107784 in DAT/ST1703T.BIN */
ModelFunc g_muttiActions[] = {
    Mutti_WaitForNextPhase,  Mutti_FlyToSecondPosition, Mutti_FlyToThirdPosition,
    Mutti_SurgeThenBackAway, Mutti_RockFromHit,
};

/* 0x80107798 */
uint8_t g_muttiBirdbotDropDelays[4] = {
    30,
    20,
    30,
    0,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_bosses_mutti_3_data[] = {
    {"DAT/ST1703T.BIN", (void *)&g_muttiActions, sizeof(g_muttiActions)},
    {"DAT/ST1703T.BIN", (void *)&g_muttiBirdbotDropDelays, sizeof(g_muttiBirdbotDropDelays)},
    {"DAT/ST1704T.BIN", (void *)&g_muttiActions, sizeof(g_muttiActions)},
    {"DAT/ST1704T.BIN", (void *)&g_muttiBirdbotDropDelays, sizeof(g_muttiBirdbotDropDelays)},
    {"DAT/ST1706T.BIN", (void *)&g_muttiActions, sizeof(g_muttiActions)},
    {"DAT/ST1706T.BIN", (void *)&g_muttiBirdbotDropDelays, sizeof(g_muttiBirdbotDropDelays)},
    {"DAT/ST17T.BIN", (void *)&g_muttiActions, sizeof(g_muttiActions)},
    {"DAT/ST17T.BIN", (void *)&g_muttiBirdbotDropDelays, sizeof(g_muttiBirdbotDropDelays)},
    {0},
};
