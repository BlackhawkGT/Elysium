#include "bola_calls.h"
#include "state_tables.h"

void Bola_InitBossWithLifeGauge(Actor *self);
void Bola_Variant0_RunVariant(Actor *self);

/* 0x80107BF0 in DAT/ST12T.BIN */
ActorFunc g_bolaVariant0States[] = {
    Bola_InitBossWithLifeGauge,
    Bola_Variant0_RunVariant,
    BolaShared_RunDefeatUpdate,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_entity_bosses_bola_5_data[] = {
    {"DAT/ST12T.BIN", (void *)&g_bolaVariant0States, sizeof(g_bolaVariant0States)},
    {"DAT/ST13T.BIN", (void *)&g_bolaVariant0States, sizeof(g_bolaVariant0States)},
    {0},
};
