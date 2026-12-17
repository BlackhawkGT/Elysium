#include "callbacks.h"
#include "callbacks_entity.h"
#include "effects_small.h"
#include "entity.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "map_piece.h"
#include "scalar_types.h"
#include "scene_objects.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "effect_functions.h"
#include "entity_helpers.h"
#include "hit_record.h"
#include "scene_entity_functions.h"
#include "weapon_functions.h"
#include "entity_state_dispatch.h"
#include "world_functions.h"
#include "sound_names.h"

/* 0x800FC288 */
void RimblemenjiGelGlob_Init(SceneObject *self)
{
    SmallEntity *child;
    RimblemenjiGelGlobData *data;
    if (!AttachEntityModelDefault(self)) {
        RemoveObject(self);
        return;
    }
    data = RIMBLEMENJI_GEL_GLOB_DATA(self);
    data->timer = 300;
    data->flags = 0;
    self->onEntity = 0;
    self->airborne = 1;
    self->collisionShape = &g_rimblemenjiGelGlobCollisionShape;
    self->entityCollision = 0;
    child = CreateSmallEntity();
    if (child) {
        child->flags = 1;
        child->spawnFlags |= 6;
        child->type = 0x14;
        child->spawn.settings.spawnSetting = self->index;
        child->spawn.settings.spawnSetting2 = self->type;
        child->spawn.settings.spawnSetting3 = self->spawnFlags;
    }
    self->step = 0;
    ++self->state;
}

/* 0x800FC34C */
void RimblemenjiGelGlob_FallAndLand(SceneObject *self)
{
    RimblemenjiGelGlobData *data;
    EntityPosition *position;
    int floorHeight;
    short center[3];
    data = (RimblemenjiGelGlobData *)&self->data;
    position = &self->position.coordinates;
    *(WorldPoint *)&self->previousPosition = *(WorldPoint *)&self->position;
    *(EntityFacing *)&self->previousRotation = *(EntityFacing *)&self->rotation;
    self->wasOnEntity = self->onEntity;
    self->velocity.y += self->acceleration.y;
    MoveEntityLocal((EntityBody *)self, 0, self->velocity.y, -self->velocity.z);
    if (!(data->flags & 1)) {
        if (self->onEntity != 0) {
            PlaySoundAt(SOUND_RIMBLEMENJI_GEL_GLOB_LAND, position);
            *(WorldPoint *)&self->position = *(WorldPoint *)&self->previousPosition;
            self->velocity.y = 0;
            self->velocity.z = 0;
            self->acceleration.y = 0;
            data->timer = 64;
            data->flags |= 1;
        } else {
            floorHeight = GetEntityFloorHeight(self);
            switch (self->variant) {
                case 0:
                    if (self->position.components.y.parts.units > (short)floorHeight - 32) {
                        PlaySoundAt(SOUND_RIMBLEMENJI_GEL_GLOB_LAND, position);
                        self->position.components.y.parts.units = floorHeight - 32;
                        self->velocity.y = 0;
                        self->velocity.z = 0;
                        self->acceleration.y = 0;
                        data->timer = 64;
                        data->flags |= 1;
                    } else {
                        QueueCollisionBody(self);
                    }
                    break;
                case 1:
                    if (self->position.components.y.parts.units > (short)floorHeight - 128) {
                        PlaySoundAt(SOUND_RIMBLEMENJI_GEL_GLOB_LAND, position);
                        self->position.components.y.parts.units = floorHeight - 128;
                        self->velocity.y = 0;
                        self->velocity.z = 0;
                        self->acceleration.y = 0;
                        data->timer = 64;
                        data->flags |= 1;
                    } else {
                        QueueCollisionBody(self);
                    }
                    break;
            }
        }
    } else {
        self->spawn.values.spawnValue++;
        self->position.components.y.parts.units++;
        self->scale.x += 8;
        self->scale.y -= 8;
        self->scale.z += 8;
    }
    if (--data->timer == 0) {
        self->state++;
    }
    data->hit.flags = 0;
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    center[0] = self->position.components.x.parts.units;
    center[1] = self->position.components.y.parts.units;
    center[2] = self->position.components.z.parts.units;
    AddHitSphere(center, &data->hit,
                 (((uint32_t)self->index << 24) | (HIT_CLASS_ENEMY_ATTACK | HIT_NO_LOCK_ON)) |
                     ((uint16_t)self->spawn.values.spawnValue >> 2),
                 *(uint16_t *)&self->spawn.values.spawnValue2 | HIT_ATTACK);
}

extern SceneObjectFunc g_rimblemenjiGelGlobStates[];

/* 0x800FC24C */
void UpdateRimblemenjiGelGlob(SceneObject *self)
{
    ENTITY_HANDLER(self, g_rimblemenjiGelGlobStates, state)(self);
}
