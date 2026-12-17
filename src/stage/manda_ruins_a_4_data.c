#include "state_tables.h"

void MandaRuinsASpawner_Variant0(SmallEntity *self);
void SpawnInmiiFromAlternatingSpots(SmallEntity *spawner);
void MandaRuinsA_DoNothing4(SmallEntity *self);
void MandaRuinsASpawner_Variant3(SmallEntity *self);
void DoNothingForSmallEntity(SmallEntity *self);
void MandaRuinsA_DoNothing3(SmallEntity *self);

/* 0x80108238 */
SmallEntityFunc g_mandaRuinsASpawnerVariants[] = {
    MandaRuinsASpawner_Variant0, SpawnInmiiFromAlternatingSpots, MandaRuinsA_DoNothing4,
    MandaRuinsASpawner_Variant3, DoNothingForSmallEntity,        MandaRuinsA_DoNothing3,
};
