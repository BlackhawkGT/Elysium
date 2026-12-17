#include "game_globals.h"
#include "handler_tables.h"
#include "state_tables.h"
#include "collision_shape.h"

void BarrellPhoto_PlaceAndScaleOnCues(Model *self, void *data, EventScene *scene);

/* 0x800F14D8 */
ModelDataSceneFunc g_barrellPhotoStates[] = {
    BarrellPhoto_PlaceAndScaleOnCues,
};

/* 0x800F14CC */
CollisionShape g_barrellPhotoCollisionShape = { -8, 8, -8, 8, -8, 8 };
