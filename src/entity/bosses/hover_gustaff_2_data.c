#include "hover_gustaff_steps.h"
#include "state_tables.h"

void HoverGustaff_SaulKadaRuinsB_Variant1_FlyIn(Actor *self);
void HoverGustaff_SaulKadaRuinsB_Variant1_HeadForTarget(Actor *self);
void HoverGustaff_SaulKadaRuinsB_Variant1_Flinch(Actor *self);
void HoverGustaff_SaulKadaRuinsB_Variant1_CarryTargetAndDrop(Actor *self);

/* 0x80100940 */
ActorFunc g_hoverGustaffSaulKadaRuinsBVariant1Steps[] = {
    HoverGustaff_SaulKadaRuinsB_Variant1_FlyIn,
    HoverGustaff_SaulKadaRuinsB_Variant1_HeadForTarget,
    HoverGustaff_SaulKadaRuinsB_Variant1_Flinch,
    HoverGustaff_SaulKadaRuinsB_Variant1_CarryTargetAndDrop,
};
