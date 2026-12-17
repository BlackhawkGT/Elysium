#include "game_functions.h"
#include "state_tables.h"

void BonBonne_StartAnimatingAtCueTime1339(Actor *self, EventScene *scene);

/* 0x800F9530 */
ActorSceneFunc g_bonBonneVariantScenes[] = {
    DoNothing,
    BonBonne_StartAnimatingAtCueTime1339,
};
