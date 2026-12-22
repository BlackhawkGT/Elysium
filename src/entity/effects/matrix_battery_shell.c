#include "angles.h"
#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "drache_ships.h"
#include "drill_bon.h"
#include "effect_functions.h"
#include "entity.h"
#include "entity_allocators.h"
#include "entity_animation_functions.h"
#include "entity_helpers.h"
#include "entity_views.h"
#include "event_scene.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "frame_counter.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "main_resource_sound_dispatch.h"
#include "models_misc.h"
#include "player.h"
#include "player_record.h"
#include "player_views.h"
#include "position_math_functions.h"
#include "scalar_types.h"
#include "scene_entity_functions.h"
#include "scene_objects.h"
#include "sound_names.h"
#include "state_tables.h"
#include "struct_copies.h"
#include "units.h"
#include "world_units.h"

/* 0x800F4114 */
CollisionShape g_matrixBatteryShellCollisionShape = { -32, 32, -32, 32, -32, 32 };

/* 0x800F4130 */
uint16_t g_matrixBatteryShellGravities[4] = { 32, 32, 0, 32 };

/* 0x800EE518 */
Unit *MatrixBatteryShell_SpawnSmokePuffAhead(SceneObject *self)
{
    Unit *puff;
    LongVector ahead;
    puff = CreateCommonUnit();
    if (puff != 0) {
        ahead = RotateVectorYXZ(&self->rotation, 0, 0, 1024);
        puff->flags = 1;
        puff->type = 0;
        puff->variant = 3;
        puff->spawnFlags |= 2;
        puff->position.x = (self->position.components.x.value + ahead.x) >> 16;
        puff->position.y = (self->position.components.y.value + ahead.y) >> 16;
        puff->position.z = (self->position.components.z.value + ahead.z) >> 16;
        puff->spawn.values.spawnValue = 192;
    }
    return puff;
}

/* 0x800EDEF0 */
void MatrixBatteryShell_Init(SceneObject *self)
{
    uint8_t oldFlags;
    LongVector rotationOutput;
    if (AttachEntityModelDefault(self) == 0) {
        RemoveObject(self);
        return;
    }
    oldFlags = self->flags;
    self->maxLife = 255;
    self->life = 255;
    self->flags = oldFlags | ENTITY_VISIBLE;
    self->collisionShape = &g_matrixBatteryShellCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    self->airborne = 1;
    self->onEntity = 0;
    ZeroWordRange(&self->data, &self->data.words[7]);
    switch (self->variant) {
        case 0:
        case 1:
            MatrixBatteryShell_SpawnAttachedSmokeTrail(self);
            break;
        case 2:
            rotationOutput = RotateVectorYXZ(&self->rotation, 0, 0, self->velocity.z);
            self->velocity.y = rotationOutput.y >> 12;
            MatrixBatteryShell_SpawnAttachedSmokeTrail(self);
            break;
        case 3:
            break;
    }
    self->acceleration.y = g_matrixBatteryShellGravities[self->variant];
    MATRIX_BATTERY_SHELL_DATA(self)->targetX = self->spawn.values.spawnValue;
    MATRIX_BATTERY_SHELL_DATA(self)->targetZ = self->spawn.values.spawnValue2;
    PlaySoundAt(SOUND_MATRIX_BATTERY_FIRE, &self->position.coordinates);
    ENTITY_START_STATE(self, 1);
}

/* 0x800F2254 */
void AddFlameSprite(SceneObject *self, uint32_t width, int height, uint32_t color, uint32_t command)
{
    uint32_t *packet = g_nextEffectPacket;
    packet[1] = color;
    packet[3] = command;
    packet[2] =
        *(uint16_t *)&self->position.components.x.parts.units | (uint32_t)self->position.components.y.parts.units << 16;
    packet[4] = *(uint16_t *)&self->position.components.z.parts.units | 0x10000;
    packet[0] = 0x4000;
    packet[5] = width | (uint32_t)height << 16;
    g_nextEffectPacket = packet + 6;
}

/* 0x800EE200 */
void MatrixBatteryShell_ExplodeAlongPath(SceneObject *self)
{
    /* Dead code - this stack space is never used. */
    uint8_t unused[8];
    int framesLeft;
    Model *explosion;
    uint8_t spawnFlags;
    MatrixBatteryShellData *data;
    data = MATRIX_BATTERY_SHELL_DATA(self);
    if (self->step == 0) {
        data->frames = 3;
        self->velocity.z = (uint32_t)(uint16_t)self->velocity.z << 2;
        if ((self->mapCollision & COLLISION_WALL) != 0) {
            self->velocity.z = 0;
        }
        data->size = 320;
        self->step = 1;
        self->flags ^= ENTITY_VISIBLE;
    }
    explosion = CreateCommonModel();
    if (explosion != 0) {
        spawnFlags = explosion->spawnFlags;
        explosion->flags = 1;
        explosion->type = 7;
        explosion->variant = 0;
        explosion->spawnFlags = spawnFlags | 2;
        explosion->position = self->position;
        explosion->spawn.values.spawnValue = data->size;
        explosion->spawn.values.spawnValue2 = 64;
    }
    MoveEntityLocal((EntityBody *)self, 0, self->velocity.y, self->velocity.z);
    MatrixBatteryShell_MoveWithCollision(self);
    if (self->position.components.y.value < self->previousPosition.y.value) {
        self->velocity.y = 0;
        self->velocity.z = 0;
    }
    data->size -= 80;
    framesLeft = data->frames - 1;
    data->frames = framesLeft;
    if ((signed char)framesLeft == 0) {
        RemoveObject(self);
    }
}

/* 0x800EE334 */
void MatrixBatteryShell_ExplodeOnImpact(SceneObject *self)
{
    Model *spawnedModel;
    SceneObject *spawnedObject;
    spawnedModel = CreateCommonModel();
    if (spawnedModel != 0) {
        spawnedModel->flags = 1;
        spawnedModel->spawnFlags |= 2;
        spawnedModel->type = 7;
        spawnedModel->variant = 0;
        spawnedModel->position = self->position;
        spawnedModel->spawn.values.spawnValue = 256;
        spawnedModel->spawn.values.spawnValue2 = 16;
    }
    spawnedObject = CreateStageObject();
    if (spawnedObject != 0) {
        spawnedObject->flags = 1;
        spawnedObject->type = 3;
        spawnedObject->variant = 6;
        spawnedObject->spawn.settings.spawnSetting = 1;
        spawnedObject->spawn.settings.spawnSetting2 = 0;
        spawnedObject->spawnFlags |= 2;
        spawnedObject->position = self->position;
    }
    spawnedObject = CreateStageObject();
    if (spawnedObject != 0) {
        spawnedObject->flags = 1;
        spawnedObject->type = 3;
        spawnedObject->spawnFlags |= 2;
        spawnedObject->variant = 6;
        spawnedObject->spawn.settings.spawnSetting = 1;
        spawnedObject->spawn.settings.spawnSetting2 = 1;
        spawnedObject->position = self->position;
    }
    RemoveObject(self);
}

/* 0x800EE458 */
int MatrixBatteryShell_MoveWithCollision(SceneObject *self)
{
    int result = 0;
    if (TestEntityMapCollision(self) < 0) {
        result = MoveEntityWithMapCollision((EntityBody *)self);
        if (result < 0)
            self->position.coordinates = self->previousPosition;
    }
    self->mapCollision = result;
    return result;
}

/* 0x800EE4C0 */
Model *MatrixBatteryShell_SpawnAttachedSmokeTrail(void *owner)
{
    Model *model = CreateCommonModel();
    if (model) {
        model->flags = 1;
        model->type = 6;
        model->spawnFlags |= SPAWN_LATE_UPDATE;
        model->variant = 3;
        model->spawn.owner = owner;
    }
    return model;
}

/* 0x800EE008 */
void MatrixBatteryShell_FlyInArc(SceneObject *self)
{
    EntityPosition *position;
    MatrixBatteryShellData *data;
    uint32_t value;
    int mapHits;
    int distance;
    ShortVector point;
    EntityPosition target = {0}; /* original stack */

    self->rotation.roll += 64;
    self->velocity.y += self->acceleration.y;
    data = (MatrixBatteryShellData *)&self->data;
    MoveEntityLocal((EntityBody *)self, 0, self->velocity.y, self->velocity.z);
    if (self->variant != 3) {
        position = &self->position.coordinates;
        value = GetPitchTo(&self->previousPosition, position);
        self->rotation.pitch = (short)value + ANGLE_180;
        if (self->variant == 0 && data->warningPlayed == 0) {
            distance = GetDistanceXZ(&g_player.position.coordinates, position);
            if (distance < 6000) {
                target.x.parts.units = data->targetX;
                target.z.parts.units = data->targetZ;
                distance = GetDistanceXZ(&target, position);
                if ((distance << 4) / -self->velocity.z < 45) {
                    PlaySoundAlways(SOUND_MATRIX_BATTERY_SHELL_INCOMING);
                    data->warningPlayed = 1;
                }
            }
        }
    } else {
        if ((g_frameCounter & 3) == 0 && self->velocity.y < 0) {
            MatrixBatteryShell_SpawnSmokePuffAhead(self);
        }
    }
    value = TestEntityMapCollision(self);
    if ((int)value < 0) {
        QueueMapPieceHit(value, 0xff);
        mapHits = MatrixBatteryShell_MoveWithCollision(self);
        self->mapCollision = mapHits;
        ENTITY_START_STATE(self, 3);
        return;
    }
    data->hit.flags = 0;
    data->hit.x = self->previousPosition.x.parts.units;
    data->hit.z = self->previousPosition.z.parts.units;
    point.x = self->position.components.x.parts.units;
    point.y = self->position.components.y.parts.units;
    point.z = self->position.components.z.parts.units;
    AddHitSphere(&point.x, &data->hit, (uint32_t)self->index << 24 | 0xc00020,
                 g_entityStats[0x14]->attackDamage | HIT_ATTACK);
}

/* 0x800EDE6C */
void UpdateMatrixBatteryShell(SceneObject *self)
{
    self->previousPosition = self->position.coordinates;
    SCENE_OBJECT_DATA(self)->facing.previous = SCENE_OBJECT_DATA(self)->facing.current;
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_matrixBatteryShellStates[self->state](self);
}
