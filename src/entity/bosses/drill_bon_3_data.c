#include "state_tables.h"

void DrillBon_SaulKadaRuinsB_Variant1_WaitUntilHelpingTron(Actor *self);
void DrillBon_FlyAtTarget(Actor *self);
void DrillBon_SaulKadaRuinsB_Variant1_FlinchAndRecoverHeight(Actor *self);
void DrillBon_SaulKadaRuinsB_Variant1_CarryAndThrowTarget(Actor *self);

/* 0x801008E8 */
ActorFunc g_drillBonSaulKadaRuinsBVariant1Steps[] = {
    DrillBon_SaulKadaRuinsB_Variant1_WaitUntilHelpingTron,
    DrillBon_FlyAtTarget,
    DrillBon_SaulKadaRuinsB_Variant1_FlinchAndRecoverHeight,
    DrillBon_SaulKadaRuinsB_Variant1_CarryAndThrowTarget,
};

/* 0x801008F8 */
int16_t g_unusedDrillBonHalfwords[4] = {
    -1024,
    -256,
    -1536,
    0,
};
