#include "saul_kada_group_triggers.h"
#include "state_tables.h"

/* 0x800FB468 */
SmallEntityFunc g_saulKadaRuinsESpawnerVariants[] = {
    SaulKadaRuinsE_StartGroup0Or1ByX,
    SaulKadaRuinsE_SpawnGroup4Once,
    SpawnTriggerGroup5Once,
    SpawnTriggerGroup6Once,
};

void InitializeSaulKadaRuinsAGroupTrigger(SmallEntity *trigger);
void RunSaulKadaRuinsAGroupTrigger(SmallEntity *self);
void SaulKadaRuinsA_RunSpawnerKind(SmallEntity *self);

/* 0x800FB5FC */
SmallEntityFunc g_saulKadaRuinsAGroupTriggerStates[] = {
    InitializeSaulKadaRuinsAGroupTrigger,
    RunSaulKadaRuinsAGroupTrigger,
    SaulKadaRuinsA_RunSpawnerKind,
};
