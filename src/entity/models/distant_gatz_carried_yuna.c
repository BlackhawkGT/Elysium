#include "ps1_libgte.h"
#include "entity.h"
#include "entity_views.h"
#include "game_functions.h"
#include "game_macros.h"
#include "libgte.h"
#include "model_part_group.h"
#include "distant_gatz_carried_yuna.h"
#include "entity_model_parts.h"

/* 0x800EF3D4 */
void UpdateDistantGatz_CarriedYuna(Model *self)
{
    EntityHeader *owner;
    ModelPartGroup *partMatrix;
    VECTOR scale;

    *(WorldPoint *)&self->previousPosition = *(WorldPoint *)&self->position;
    MODEL_DATA(self)->facing.previous = MODEL_DATA(self)->facing.current;
    if (self->state == 0) {
        if (AttachEntityModelDefault(self) == 0) {
            RemoveModel(self);
            return;
        }
        self->collisionShape = &g_distantGatzCarriedYunaCollisionShape;
        self->airborne = 0;
        self->rotation.roll = 0;
        self->rotation.pitch = 0;
        self->velocity.z = 0;
        self->velocity.y = 0;
        self->velocity.x = 0;
        ENTITY_START_STATE(self, 1);
    }
    owner = GetEntityByHandle((signed char)self->spawn.settings.spawnSetting);
    if ((owner->flags & 1) == 0) {
        RemoveModel(self);
        return;
    }
    partMatrix = GetModelPartGroup(owner, 0);
    self->matrix = partMatrix->matrices[0];
    scale.x = 4096 << (3 - g_mapScaleShift);
    scale.y = 4096 << (3 - g_mapScaleShift);
    scale.z = 4096 << (3 - g_mapScaleShift);
    ScaleMatrix(&self->matrix, &scale);
    FIObjectCarried(self, owner); /* frame interpolation */
    self->position.components.x.parts.units = partMatrix->positions[0].x >> g_mapScaleShift;
    self->position.components.y.parts.units = partMatrix->positions[0].y >> g_mapScaleShift;
    self->position.components.z.parts.units = partMatrix->positions[0].z >> g_mapScaleShift;
}
