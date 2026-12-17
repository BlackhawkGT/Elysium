#include "state_tables.h"
#include "collision_shape.h"

void MegaManKitchenOutfit_RunSceneWithProp(Actor *self, EventScene *scene);
void MegaManKitchenOutfit_RunScene(Actor *self, EventScene *scene);

/* 0x800F5860 */
ActorSceneFunc g_megaManKitchenOutfitVariants[] = {
    MegaManKitchenOutfit_RunSceneWithProp,
    MegaManKitchenOutfit_RunScene,
};

/* 0x800F5868 */
CollisionShape g_megaManKitchenOutfitCollisionShape = { -32, 32, -160, 0, -32, 32 };
