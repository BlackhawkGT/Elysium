#include "game_functions.h"
#include "saul_kada_group_triggers.h"
#include "spawner_initializers.h"
#include "state_tables.h"

/* 0x800F41B4 */
SmallEntityFunc g_kimotomaCSpawnerStates[] = {
    KimotomaC_InitSpawner,
    KimotomaC_RunSpawnerKind,
};

/* 0x800FB458 */
SmallEntityFunc g_saulKadaRuinsEGroupTriggerVariants[] = {
    SaulKadaRuinsE_StartGroupsByX,
    SaulKadaRuinsE_SpawnGroup4Once,
    SpawnTriggerGroup5Once,
    SaulKadaRuinsE_StartGroup6Or7,
};

/* 0x800FB608 */
SmallEntityFunc g_saulKadaRuinsAGroupTriggerVariants[] = {
    SaulKadaRuinsA_StartGroup1Or2ByZ,
    SaulKadaRuinsA_StartGroup3Or4,
    SaulKadaRuinsA_StartGroup5ByFlags,
    SaulKadaRuinsA_RunSpawnStep,
};

/* 0x80100F84 */
SmallEntityFunc g_saulKadaRuinsBGroupTriggerVariants[] = {
    SaulKadaRuinsB_StartGroup0,
    SaulKadaRuinsB_StartGroup2,
    SaulKadaRuinsB_StartGroup3Or4,
};

/* 0x801071DC */
SmallEntityFunc g_saulKadaRuinsCGroupTriggerVariants[] = {
    SpawnTriggerGroup0Once,
    DoNothing,
};

/* 0x801071D4 */
SmallEntityFunc g_saulKadaRuinsCGroupTriggerStates[] = {
    ResetSpawnerAndStart,
    RunSaulKadaRuinsCGroupTrigger,
};

/* The tables a load of their file puts back */
const FileTable g_fileTables_stage_saul_kada_ruins_group_triggers_data[] = {
    {"DAT/ST26T.BIN", (void *)&g_saulKadaRuinsAGroupTriggerVariants, sizeof(g_saulKadaRuinsAGroupTriggerVariants)},
    {"DAT/ST27T.BIN", (void *)&g_saulKadaRuinsBGroupTriggerVariants, sizeof(g_saulKadaRuinsBGroupTriggerVariants)},
    {"DAT/ST28T.BIN", (void *)&g_saulKadaRuinsCGroupTriggerStates, sizeof(g_saulKadaRuinsCGroupTriggerStates)},
    {"DAT/ST28T.BIN", (void *)&g_saulKadaRuinsCGroupTriggerVariants, sizeof(g_saulKadaRuinsCGroupTriggerVariants)},
    {"DAT/ST2BT.BIN", (void *)&g_kimotomaCSpawnerStates, sizeof(g_kimotomaCSpawnerStates)},
    {"DAT/ST34T.BIN", (void *)&g_saulKadaRuinsEGroupTriggerVariants, sizeof(g_saulKadaRuinsEGroupTriggerVariants)},
    {0},
};
