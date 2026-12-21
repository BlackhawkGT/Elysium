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
