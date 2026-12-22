#include "state_tables.h"

void GeetzWingShot_Init(SceneObject *self);
void GeetzWingShot_Fly(SceneObject *self);
void GeetzWingShot_BurstAndRemove(SceneObject *self);

/* 0x800F9A38 in DAT/ST4BT.BIN */
SceneObjectFunc g_geetzWingShotStates[] = {
    GeetzWingShot_Init,
    GeetzWingShot_Fly,
    GeetzWingShot_BurstAndRemove,
};
