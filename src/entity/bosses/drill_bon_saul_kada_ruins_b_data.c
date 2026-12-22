#include "drill_bon_saul_kada_scene_steps.h"
#include "game_functions.h"
#include "state_tables.h"

/* 0x8010090C */
ActorSceneFunc g_drillBonSaulKadaRuinsBVariant2Variants[] = {
    DrillBon_SaulKadaRuinsB_Variant2_TurnOnCues,
    DrillBon_SaulKadaRuinsB_Variant2_TurnAndDriveOff,
    DoNothing,
    DrillBon_SaulKadaRuinsB_Variant2_TurnAround,
};
