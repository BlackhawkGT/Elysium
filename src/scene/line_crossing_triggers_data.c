#include "game_functions.h"
#include "pokte_caverns.h"
#include "ripple_spark_drawing.h"
#include "saul_kada_group_triggers.h"
#include "spawner_initializers.h"
#include "state_tables.h"

void DespawnSmallEntity2(SmallEntity *self);
void AdvanceToStateOne(SmallEntity *self);
void SaulKadaRuinsC_SpawnFlameJetPair(SmallEntity *self);
void DespawnSmallEntity(SmallEntity *self);

/* 0x801072A0 */
SmallEntityFunc g_saulKadaRuinsFlameJetPairSaulKadaRuinsCStates[] = {
    AdvanceToStateOne,
    SaulKadaRuinsC_SpawnFlameJetPair,
    DespawnSmallEntity,
};

void SaulKadaRuinsC_SpawnMotherZoneKey(SmallEntity *self);
void SaulKadaRuinsC_PickSpotAwayFromPlayer(SmallEntity *spawner);

/* 0x801072AC */
SmallEntityFunc g_saulKadaRuinsKeyMoverSaulKadaRuinsCStates[] = {
    SaulKadaRuinsC_SpawnMotherZoneKey,
    SaulKadaRuinsC_PickSpotAwayFromPlayer,
    DespawnSmallEntity2,
};
