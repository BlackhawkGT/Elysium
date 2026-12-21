#include "game_functions.h"
#include "pokte_caverns.h"
#include "saul_kada_group_triggers.h"
#include "state_tables.h"
#include "ripple_spark_drawing.h"
#include "spawner_initializers.h"

void DespawnSmallEntity2(SmallEntity *self);
void PokteCavernsA_AmbushAtMimic(SmallEntity *trigger);
void PokteCavernsA_AmbushAtBombSchematicChest(SmallEntity *trigger);
void PokteCavernsA_SpawnGroup4AndMirumijeeAmbushSpawner(SmallEntity *spawner);
void PokteCavernsA_AmbushAtZennyChest(SmallEntity *trigger);
void AdvanceToStateOne(SmallEntity *self);
void SaulKadaRuinsC_SpawnFlameJetPair(SmallEntity *self);
void DespawnSmallEntity(SmallEntity *self);

/* 0x8010165C */
SmallEntityFunc g_pokteCavernsASpawnerVariants[] = {
    SpawnTriggerGroup0Once,
    PokteCavernsA_AmbushAtMimic,
    PokteCavernsA_SpawnMirumijeeAmbushByPlayerZ,
    PokteCavernsA_AmbushAtBombSchematicChest,
    PokteCavernsA_SpawnGroup4AndMirumijeeAmbushSpawner,
    SpawnTriggerGroup5Once,
    SpawnTriggerGroup6Once,
    PokteCavernsA_AmbushAtZennyChest,
    PokteCavernsA_SpawnGroup8Once,
    DoNothing,
};

/* 0x801072A0 */
SmallEntityFunc g_saulKadaRuinsFlameJetPairSaulKadaRuinsCStates[] = {
    AdvanceToStateOne,
    SaulKadaRuinsC_SpawnFlameJetPair,
    DespawnSmallEntity,
};

void PokteCavernsA_RunSpawnerKind(SmallEntity *self);
void SaulKadaRuinsC_SpawnMotherZoneKey(SmallEntity *self);
void SaulKadaRuinsC_PickSpotAwayFromPlayer(SmallEntity *spawner);

/* 0x80101654 */
SmallEntityFunc g_pokteCavernsASpawnerStates[] = {
    ResetSpawnerAndStart,
    PokteCavernsA_RunSpawnerKind,
};

/* 0x801072AC */
SmallEntityFunc g_saulKadaRuinsKeyMoverSaulKadaRuinsCStates[] = {
    SaulKadaRuinsC_SpawnMotherZoneKey,
    SaulKadaRuinsC_PickSpotAwayFromPlayer,
    DespawnSmallEntity2,
};
