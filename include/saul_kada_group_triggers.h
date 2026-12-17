#ifndef MML2_SAUL_KADA_GROUP_TRIGGERS_H
#define MML2_SAUL_KADA_GROUP_TRIGGERS_H

#include "entity.h"

typedef struct SaulKadaGroupTriggerData {
    /* Whether the trigger's game flag was already set when it started, which makes it spawn its other groups. */
    uint8_t startFlagSet;
    uint8_t secondGroup;
    uint8_t _02[6];
} SaulKadaGroupTriggerData;

#define SAUL_KADA_GROUP_TRIGGER_DATA(e) ((SaulKadaGroupTriggerData *)&(e)->data)

void SaulKadaRuinsB_StartGroup0(SmallEntity *trigger);
void SaulKadaRuinsA_StartGroup8Or9ByX(SmallEntity *trigger);
void SaulKadaRuinsE_StartGroupsByX(SmallEntity *trigger);
void SaulKadaRuinsE_SpawnGroup4Once(SmallEntity *trigger);
void SpawnTriggerGroup5Once(SmallEntity *trigger);
void SaulKadaRuinsE_StartGroup6Or7(SmallEntity *trigger);
void SaulKadaRuinsE_StartGroup0Or1ByX(SmallEntity *trigger);
void SpawnTriggerGroup6Once(SmallEntity *trigger);
void SaulKadaRuinsLavaSmoke_Init(SmallEntity *self);
void SpawnTriggerGroup0Once(SmallEntity *trigger);
void SaulKadaRuins_SpawnGroup3Once(SmallEntity *trigger);
void SaulKadaRuinsB_SpawnGroup1Once(SmallEntity *trigger);
void SaulKadaRuinsA_StartGroup6Or7ByX(SmallEntity *trigger);
void PokteCavernsA_SpawnGroup8Once(SmallEntity *trigger);
void KimotomaC_InitSpawner(SmallEntity *spawner);
void KimotomaC_RunSpawnerKind(SmallEntity *self);
void SaulKadaRuinsA_StartGroup1Or2ByZ(SmallEntity *trigger);
void SaulKadaRuinsA_StartGroup3Or4(SmallEntity *trigger);
void SaulKadaRuinsA_StartGroup5ByFlags(SmallEntity *trigger);
void SaulKadaRuinsA_RunSpawnStep(SmallEntity *self);
void SaulKadaRuinsB_StartGroup2(SmallEntity *trigger);
void SaulKadaRuinsB_StartGroup3Or4(SmallEntity *spawner);
void RunSaulKadaRuinsCGroupTrigger(SmallEntity *self);

#endif
