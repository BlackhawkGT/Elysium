#include "barrell_scene.h"
#include "entity_helpers.h"
#include "game_functions.h"
#include "state_tables.h"

void BonBonne_Init(Actor *self);
void BonBonne_RunVariantScene(Actor *self, EventScene *scene);

/* 0x800F9524 */
Handler g_bonBonneStates[] = {
    BonBonne_Init,
    BonBonne_RunVariantScene,
    RemoveActorState,
};

void BonBonne_StartAnimatingAtCueTime1339(Actor *self, EventScene *scene);

/* 0x800F9530 */
ActorSceneFunc g_bonBonneVariantScenes[] = {
    DoNothing,
    BonBonne_StartAnimatingAtCueTime1339,
};
