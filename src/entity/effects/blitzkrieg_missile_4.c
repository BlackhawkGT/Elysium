#include "blitzkrieg_missile_steps.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "scene_objects.h"
#include "entity_allocators.h"

/* 0x800F9538 */
void BlitzkriegMissile_UpdateAndCheckWalls(SceneObject *self)
{
    g_blitzkriegMissileData = (BlitzkriegMissileData *)self->data.bytes;
    if (*(signed char *)&self->spawn.settings.spawnSetting4) {
        if (g_blitzkriegMissileData->hitData.hit.flags || TestEntityMapCollision(self) != 0) {
            ENTITY_START_STATE(self, 2);
            return;
        }
    }
    g_blitzkriegMissileSteps[self->step](self);
    BlitzkriegMissile_AddHitSphere(self);
}

/* 0x800F95C8 */
void BlitzkriegMissile_ExplodeAndRemove(SceneObject *self)
{
    Model *explosion;
    g_blitzkriegMissileData = (BlitzkriegMissileData *)self->data.bytes;
    explosion = CreateCommonModel();
    if (explosion) {
        explosion->flags = 1;
        explosion->type = 7;
        explosion->subtype = 0;
        explosion->variant = 1;
        explosion->statsRow = 0;
        explosion->spawnFlags |= 2;
        explosion->position.coordinates = self->position.coordinates;
        explosion->spawn.values.spawnValue = 256;
        explosion->spawn.values.spawnValue2 = *(signed char *)&self->spawn.settings.spawnSetting2;
    }
    RemoveObject(self);
}

SceneObjectFunc g_blitzkriegMissileSteps[1] = {
    BlitzkriegMissile_FlyAtPlayer,
};
