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

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_saul_kada_ruins_group_triggers_2_data[] = {
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsAGroupTriggerStates, sizeof(g_saulKadaRuinsAGroupTriggerStates)},
    {"DAT/ST34T.BIN", (void *)&g_saulKadaRuinsESpawnerVariants, sizeof(g_saulKadaRuinsESpawnerVariants)},
    {0},
};
