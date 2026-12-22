#include "callbacks.h"
#include "callbacks_entity.h"
#include "effect_functions.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_helpers.h"
#include "entity_state_dispatch.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "game_records.h"
#include "geetz_wingtip_trail_work.h"
#include "hit_record.h"
#include "janfoden_bomb.h"
#include "life_and_energy.h"
#include "map_piece.h"
#include "player.h"
#include "player_struct.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "scene_objects.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "weapon_functions.h"
#include "world_functions.h"

/* 0x800FB948 */
uint32_t JanfodenBomb_MoveWithShadow(SceneObject *self)
{
    HoverGustaffLockOnData *data = HOVER_GUSTAFF_LOCK_ON_DATA(self);
    /* Dead code - this stack space is never used. */
    uint8_t unused[16];

    if ((data->hit.flags & 0xff0000) != 0 || (TestEntityMapCollision((EntityBody *)self) < 0 &&
                                              (MoveEntityWithMapCollision((EntityBody *)self) &
                                               (COLLISION_WALL | COLLISION_FLOOR | COLLISION_CEILING)) != 0)) {
        ENTITY_START_STATE(self, 2);
        return 1;
    }
    data->hit.flags = 0;
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    AddShadow((EntityBody *)self, 80, 256, 0);
    return 0;
}

/* 0x80107048 */
CollisionShape g_janfodenBombCollisionShapes[4] = {
    { -40, 40, -40, 40, -40, 40 },
    { -72, 72, -72, 72, -72, 72 },
    { 0, 0, 0, 96, -192, 0 },
    { 0, 0, 0, 144, -192, 0 },
};

/* 0x800FB8C0 */
void JanfodenBomb_RunFlightSteps(SceneObject *self)
{
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    if (JanfodenBomb_MoveWithShadow(self) == 0) {
        g_janfodenBombFlightSteps[self->step](self);
    }
}

/* 0x800FB9E4 */
void JanfodenBomb_Fly(SceneObject *self)
{
    PaddedShortVector center;
    center.x = self->position.components.x.parts.units;
    center.y = self->position.components.y.parts.units;
    center.z = self->position.components.z.parts.units;
    AddHitSphere(&center.x, &HOVER_GUSTAFF_LOCK_ON_DATA(self)->hit, ((uint32_t)self->index << 24) | 0x40000c,
                 HIT_NO_DANGER_WARNING | HIT_ATTACK | 20);
    self->velocity.y += 64;
    MoveEntityLocal((EntityBody *)self, self->velocity.x, self->velocity.y, self->velocity.z);
}

/* 0x800FBA68 */
void JanfodenBomb_Defeat(SceneObject *self)
{
    Model *explosion;
    self->state = 3;
    CountEnemyDefeat();
    explosion = CreateCommonModel();
    if (explosion) {
        explosion->flags = 1;
        explosion->type = 7;
        explosion->variant = 0;
        explosion->spawnFlags |= 2;
        explosion->position.components.x.parts.units = self->position.components.x.parts.units;
        explosion->position.components.y.parts.units = self->position.components.y.parts.units - 20;
        explosion->position.components.z.parts.units = self->position.components.z.parts.units;
        explosion->spawn.values.spawnValue = 200;
        explosion->spawn.values.spawnValue2 = 20;
    }
}

/* 0x800FB768 */
void JanfodenBomb_Init(SceneObject *self)
{
    int distance;
    int speed;
    EntityPosition *playerPosition;
    HoverGustaffLockOnData *data = HOVER_GUSTAFF_LOCK_ON_DATA(self);
    if (AttachEntityModelVariant(self, &self->variant) == 0) {
        RemoveObject(self);
        return;
    }
    self->state++;
    self->flags |= ENTITY_VISIBLE;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->collisionShape = &g_janfodenBombCollisionShapes[self->variant];
    ZeroWordRange(data, &self->data.words[7]);
    speed = 1440;
    data->hit.x = self->position.components.x.parts.units;
    data->hit.z = self->position.components.z.parts.units;
    playerPosition = &g_player.position.coordinates;
    distance = GetDistance3D(&self->position.coordinates, playerPosition);
    if (distance > 2047) {
        distance = 2047;
    }
    self->velocity.x = 0;
    distance = 8 - (distance >> 8);
    speed = speed / distance;
    speed += 480;
    self->velocity.z = -speed;
    self->velocity.y = CalcArcSpeedY(&self->position.coordinates, playerPosition, speed, 64, -1);
}

extern SceneObjectFunc g_janfodenBombStates[];

/* 0x800FB72C */
void UpdateJanfodenBomb(SceneObject *self)
{
    ENTITY_HANDLER(self, g_janfodenBombStates, state)(self);
}
