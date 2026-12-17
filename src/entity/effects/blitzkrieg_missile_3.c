#include "blitzkrieg_linked_missile.h"
#include "entity.h"
#include "game_functions.h"
#include "game_globals.h"
#include "scene_objects.h"

/* 0x800F995C */
void BlitzkriegMissile_UpdateLinkedAndCheckWalls(SceneObject *self)
{
    int collision;
    g_blitzkriegMissileLinkedData = (BlitzkriegMissileData *)&self->data;
    g_blitzkriegMissileLinkedSteps[(uint32_t)self->step](self);
    BlitzkriegMissile_SyncLinkedModel(self);
    if (g_blitzkriegMissileLinkedData->hitData.linked.hit.flags != 0) {
        ENTITY_START_STATE(self, 2);
        return;
    }
    collision = TestEntityMapCollision((EntityBody *)self);
    if (collision != 0) {
        ENTITY_START_STATE(self, 2);
        return;
    }
    if (self->state != 2) {
        BlitzkriegMissile_AddLinkedHitSphere(self);
        return;
    }
    g_blitzkriegMissileLinkedData->hitData.linked.hit.flags = 0;
}

void (*g_blitzkriegMissileLinkedSteps[2])(SceneObject *self) = {
    BlitzkriegMissile_AimFromParentPart,
    BlitzkriegMissile_HomeInOnPlayer,
};
