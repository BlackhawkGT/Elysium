#include "entity.h"
#include "entity_allocators.h"
#include "entity_stats.h"
#include "game_globals.h"
#include "libgte.h"
#include "scalar_types.h"

/* Called without a prototype, so it is declared as returning int. */
int TransformPointByModelPart(void *object, int part, void *offset, void *output);

/* 0x800F28C8 */
void HoverGustaff_FireGunShot(Actor *self, int gun)
{
    SceneObject *shot;
    SVECTOR localMuzzle;
    SVECTOR muzzle;
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    SVECTOR gunPoints[3] = { { 32, 208, -32, 0 }, { -32, 208, -32, 0 }, { 0, 208, 0, 0 } };
    shot = CreateStageObject();
    if (shot != 0) {
        shot->flags = 3;
        shot->type = 9;
        shot->variant = 1;
        shot->spawnFlags |= 2;
        shot->spawn.values.spawnValue = 0x40;
        shot->spawn.values.spawnValue2 = g_entityStats[self->type][self->variant].attackDamage;
        localMuzzle.x = gunPoints[gun].x;
        localMuzzle.y = gunPoints[gun].y;
        localMuzzle.z = gunPoints[gun].z;
        TransformPointByModelPart(self, 6, &localMuzzle, &muzzle);
        shot->position.components.x.value = muzzle.x << 16;
        shot->position.components.y.value = muzzle.y << 16;
        shot->position.components.z.value = muzzle.z << 16;
        shot->rotation.pitch = self->rotation.pitch;
        shot->rotation.heading = self->rotation.heading;
        shot->rotation.roll = self->rotation.roll;
    }
}
