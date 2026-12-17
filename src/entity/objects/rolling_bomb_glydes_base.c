#include "audio_state.h"
#include "callbacks.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "effects_small.h"
#include "entity.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "mammoo.h"
#include "map_piece.h"
#include "scalar_types.h"
#include "scene_objects.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "object_state_dispatch.h"
#include "entity_dispatch.h"
#include "sound_names.h"
#include "entity_allocators.h"

/* 0x800F2AF4 */
void RollingBomb_GlydesBase_RollForward(SceneObject *self)
{
    ShortVector position;
    RollingBombData *data = ROLLING_BOMB_DATA(self);
    self->rotation.pitch += 256;
    position.x = self->position.components.x.parts.units;
    position.y = self->position.components.y.parts.units;
    position.z = self->position.components.z.parts.units;
    AddHitSphere(&position.x, &data->hit,
                 ((uint32_t)self->index << 24) | (HIT_CLASS_OBJECT | HIT_RECORD_ATTACKER_DIRECTION | 12),
                 (HIT_NO_DANGER_WARNING | HIT_ATTACK | 0x10));
    MoveEntityLocal((struct EntityBody *)self, 0, 0, -800);
    if (--data->soundTimer == 0xffff) {
        data->soundTimer = 9;
        PlaySoundAt(SOUND_ROLLING_BOMB_ROLL, &self->position.coordinates);
    }
}

/* 0x800F2A6C */
void RollingBomb_GlydesBase_DropToFloor(SceneObject *self)
{
    if (!self->phase) {
        self->phase++;
        self->velocity.y = 0;
    }
    self->rotation.pitch += 256;
    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y += 64, -800);
    if (!self->airborne) {
        self->step++;
    }
}

/* 0x800F2860 */
void UpdateRollingBomb_GlydesBase(SceneObject *self)
{
    ENTITY_HANDLER(self, g_rollingBombGlydesBaseStates, state)(self);
}

/* 0x800F289C */
void RollingBomb_GlydesBase_Init(SceneObject *self)
{
    RollingBombData *data = ROLLING_BOMB_DATA(self);
    EntityBody *owner = data->owner;
    if (!AttachEntityModelDefault(self)) {
        RemoveObject(self);
        return;
    }
    self->state++;
    self->position.coordinates = owner->position.coordinates;
    MoveEntityLocal((struct EntityBody *)self, 0, -3072, -1536);
    self->airborne = 1;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->collisionShape = &g_rollingBombCollisionShape;
    self->entityCollision = 0;
    ZeroWordRange(&data->hit.flags, &self->data.words[7]);
    data->hit.x = self->position.components.x.parts.units;
    data->hit.z = self->position.components.z.parts.units;
}

/* 0x800F2BAC */
void RollingBomb_GlydesBase_Explode(SceneObject *self)
{
    uint8_t *smoke;
    self->state++;
    smoke = CreateCommonModel();
    if (smoke) {
        MODEL_FIELDS(smoke, self, -20, 0x50, 5);
    }
}

/* 0x800F296C */
void RollingBomb_GlydesBase_MoveUntilHit(SceneObject *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];
    uint32_t collision;
    RollingBombData *data = ROLLING_BOMB_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    g_rollingBombGlydesBaseRollSteps[self->step](self);
    if (data->hit.flags & 0xff0000) {
        ENTITY_START_STATE(self, 2);
    } else if (TestEntityMapCollision(self) < 0) {
        collision = MoveEntityWithMapCollision((EntityBody *)self);
        if (collision & COLLISION_WALL) {
            ENTITY_START_STATE(self, 2);
        } else if (collision & (COLLISION_FLOOR | COLLISION_CEILING)) {
            self->airborne = 0;
        }
    }
    data->hit.flags = 0;
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    AddShadow((EntityBody *)self, 80, 256, 0);
}
