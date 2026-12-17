#include "game_functions.h"
#include "state_tables.h"

void Bluecher_Ending_AnimateFaceOnCues(struct Actor *self, EventScene *scene);
void Bluecher_Ending_PlayMotion1(Actor *self, EventScene *scene);

/* 0x800F1FD0 */
ActorSceneFunc g_bluecherEndingSteps[] = {
    DoNothing,
    Bluecher_Ending_AnimateFaceOnCues,
    Bluecher_Ending_PlayMotion1,
};
