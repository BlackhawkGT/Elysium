#include "collision_shape.h"
#include "townsperson.h"
#include "townsperson_city_scene.h"
#include "townsperson_functions.h"

/* 0x800F49AC */
CollisionShape g_townspersonYosyonkeAVariant2CollisionShape = { -32, 32, -160, 0, -32, 32 };

/* 0x800F49B8 */
CollisionCylinder g_townspersonYosyonkeAVariant2ExtraCollisionShapes = { 0, 0, 0, 64, -64, 64 };

void Townsperson_PlayTalkAnimationUntilFlag(Actor *self);
void Townsperson_YosyonkeAVariant2_FallToFloor(Actor *self);

/* 0x800F49CC in DAT/ST08T.BIN */
ActorFunc g_townspersonYosyonkeAVariant2Steps[] = {
    Townsperson_StandIdleOnce,
    Townsperson_PlayTalkAnimationUntilFlag,
    Townsperson_YosyonkeAVariant2_FallToFloor,
};
