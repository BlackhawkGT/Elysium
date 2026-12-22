#include "missile_object_functions.h"
#include "state_tables.h"

void MissileObject_LaunchAtPlayer(SceneObject *missile, struct LinkedMissileData *missileData);
void MissileObject_FlyAndExplode(SceneObject *missile, struct LinkedMissileData *missileData);
void FadeOutScreenFlash(SceneObject *self, struct LinkedMissileData *data);

/* 0x801014AC */
MissileObjectFunc g_missileObjectStates[] = {
    MissileObject_LaunchAtPlayer,
    MissileObject_FlyAndExplode,
    FadeOutScreenFlash,
};
