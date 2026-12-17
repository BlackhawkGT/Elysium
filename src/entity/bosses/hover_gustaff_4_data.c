#include "state_tables.h"

void HoverGustaff_Variant1_MoveForwardOnCue(Actor *self, EventScene *scene);
void HoverGustaff_Variant1_FlashUntilCue(Actor *self, EventScene *scene);

/* 0x80106C48 */
ActorSceneFunc g_hoverGustaffVariant1SceneVariants[] = {
    HoverGustaff_Variant1_MoveForwardOnCue,
    HoverGustaff_Variant1_FlashUntilCue,
};
