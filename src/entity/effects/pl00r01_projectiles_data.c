#include "pl00r01.h"
#include "state_tables.h"
#include "scalar_types.h"

void UnusedThrownShot_Launch(UnusedThrownShot *self);
void UnusedThrownShot_BounceUntilLifted(UnusedThrownShot *self);
void UnusedThrownShot_Carried(UnusedThrownShot *self);
void UnusedThrownShot_FlyUntilHit(UnusedThrownShot *self);
void UnusedThrownShot_ReplaceWithStageObject(UnusedThrownShot *self);

/* 0x8010D558 */
void (*g_unusedThrownShotStates[])(UnusedThrownShot *self) = {
    UnusedThrownShot_Launch,      UnusedThrownShot_BounceUntilLifted,      UnusedThrownShot_Carried,
    UnusedThrownShot_FlyUntilHit, UnusedThrownShot_ReplaceWithStageObject,
};

/* 0x8010D540 */
CollisionShape g_unusedThrownShotCollisionShape = { -32, 32, -32, 32, -32, 32 };

/* 0x8010D54C */
CollisionCylinder g_unusedThrownShotExtraCollisionShapes[1] = {
    { -32, 32, -64, 64, -32, 32 },
};
