#include "game_functions.h"
#include "object_effect_records.h"
#include "scene_objects.h"

/* 0x800F242C */
void SeraDashOrb_CountDownAndRemove(SceneObject *self, SeraDashOrbData *data)
{
    EntityPosition *position;
    data->glow = (short)data->glow - 1;
    if ((short)data->glow != 0) {
        position = &self->position.coordinates;
        self->previousPosition = *position;
        *position = GetSeraDashOrbPartPosition(self, data);
        self->rotation.heading = data->owner->rotation.heading;
        self->rotation.roll += 128;
        self->airborne = 1;
        self->onEntity = 0;
        self->groundEntity = 0;
        DrawSeraDashOrbGlow(self, data);
        return;
    }
    RemoveObject(self);
}
