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
