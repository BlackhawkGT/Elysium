#include "amistal_states.h"
#include "state_tables.h"
#include "scalar_types.h"

void Amistal_Init(Actor *self);
void Amistal_RunStep(Actor *self);
void Amistal_Die(Actor *self);
void Mirumijee_Despawn(Actor *self);

/* 0x800FE7CC in DAT/ST2DT.BIN */
ActorFunc g_amistalStates[] = {
    Amistal_Init,
    Amistal_RunStep,
    Amistal_Die,
    Mirumijee_Despawn,
};

/* 0x801038C0 in DAT/ST2ET.BIN */
int16_t g_smallAmistalCount = 0;

/* 0x801038C2 in DAT/ST2ET.BIN - unused bytes */
int16_t g_smallAmistalCountPadding = 0;

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_reaverbots_amistal_data[] = {
    {"DAT/ST2DT.BIN", (void *)&g_amistalStates, sizeof(g_amistalStates)},
    {"DAT/ST2DT.BIN", (void *)&g_smallAmistalCount, sizeof(g_smallAmistalCount)},
    {"DAT/ST2DT.BIN", (void *)&g_smallAmistalCountPadding, sizeof(g_smallAmistalCountPadding)},
    {"DAT/ST2ET.BIN", (void *)&g_amistalStates, sizeof(g_amistalStates)},
    {"DAT/ST2ET.BIN", (void *)&g_smallAmistalCount, sizeof(g_smallAmistalCount)},
    {"DAT/ST2ET.BIN", (void *)&g_smallAmistalCountPadding, sizeof(g_smallAmistalCountPadding)},
    {"DAT/ST4FT.BIN", (void *)&g_amistalStates, sizeof(g_amistalStates)},
    {"DAT/ST4FT.BIN", (void *)&g_smallAmistalCount, sizeof(g_smallAmistalCount)},
    {"DAT/ST4FT.BIN", (void *)&g_smallAmistalCountPadding, sizeof(g_smallAmistalCountPadding)},
    {"DAT/ST55T.BIN", (void *)&g_amistalStates, sizeof(g_amistalStates)},
    {"DAT/ST55T.BIN", (void *)&g_smallAmistalCount, sizeof(g_smallAmistalCount)},
    {"DAT/ST55T.BIN", (void *)&g_smallAmistalCountPadding, sizeof(g_smallAmistalCountPadding)},
    {0},
};
