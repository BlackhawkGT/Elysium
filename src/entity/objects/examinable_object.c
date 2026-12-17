#include "callbacks_entity.h"
#include "common_unit_work.h"
#include "dialogue_event.h"
#include "entity.h"
#include "event_scene.h"
#include "examinable_object_states.h"
#include "fixed_point.h"
#include "flag_names.h"
#include "game_functions.h"
#include "game_globals.h"
#include "game_macros.h"
#include "geetz_wingtip_trail_work.h"
#include "map_piece.h"
#include "models_misc.h"
#include "player.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "struct_copies.h"

/* 0x800EA3A8 */
void UpdateExaminableObject(Model *self)
{
    ShortVector center;
    ModelHitData *hitResult = MODEL_HIT_DATA(self);
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_examinableObjectStates[self->state](self);
    if ((self->flags & ENTITY_ACTIVE) != 0) {
        center.x = self->position.components.x.parts.units;
        center.y = self->position.components.y.parts.units - 64;
        center.z = self->position.components.z.parts.units;
        hitResult->hit.flags = 0;
        hitResult->hit.x = self->previousPosition.x.parts.units;
        hitResult->hit.z = self->previousPosition.z.parts.units;
        AddHitSphere(&center.x, &hitResult->hit, (uint32_t)self->index << 24 | 0x480008,
                     HIT_NO_DANGER_WARNING | HIT_TOUCH);
        QueueCollisionProbe(self, 1, -1, 0);
        AddShadow((struct EntityBody *)self, 64, 256, 0);
    }
}

/* 0x800EA578 */
void ExaminableObject_ShowTextAndBounceWhenHit(Model *self)
{
    uint16_t floorHeight;
    uint16_t gameFlag;
    int result;
    ShortVector position;
    ModelHitData *data = MODEL_HIT_DATA(self);
    switch (self->step) {
        case 0:
            gameFlag = self->spawn.values.spawnValue2;
            if (self->spawn.values.spawnValue2 != -1 && (result = IsGameFlagSet(gameFlag)) != 0 &&
                (data->hit.flags & HIT_KNOCKDOWN) != 0) {
                self->step = 2;
            }
            result = IsPlayerExaminingEntity(self);
            if (result != 0 && g_dialogueEvent.active == 0) {
                /* This position is filled in, but the dialogue does not use it. */
                position.x = self->position.components.x.parts.units;
                position.y = self->position.components.y.parts.units;
                position.z = self->position.components.z.parts.units;
                BeginDialogueAtPosition(0, 0, 0x12, 0, (uint16_t)self->spawn.values.spawnValue);
                self->step = 1;
                return;
            }
            break;
        case 1:
            if (g_dialogueEvent.active == 0) {
                self->step = 0;
                return;
            }
            break;
        case 2:
            self->velocity.y = -320;
            self->step++;
        case 3:
        case 4:
            self->position.components.y.value += self->velocity.y * 4096;
            self->velocity.y += 64;
            result = TestEntityMapCollision(self);
            if (result < 0) {
                floorHeight = GetEntityFloorHeight(self);
                self->position.components.y.parts.units = floorHeight;
                if (self->step == 4) {
                    self->step = 0;
                    return;
                }
                self->velocity.y = -160;
                self->step++;
            }
    }
}

/* 0x800EA4D4 */
void ExaminableObject_Init(Model *self)
{
    uint16_t floorHeight;
    int attached;
    attached = AttachEntityModelVariant(self, &self->variant);
    if (attached == 0) {
        RemoveModel(self);
        return;
    }
    ZeroWordRange(&self->data, &self->data.words[3]);
    self->life = 1;
    self->maxLife = 1;
    *(uint32_t *)&self->velocity = 0;
    *(uint32_t *)&self->velocity.z = 0;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->collisionShape = &g_examinableObjectCollisionShape;
    self->extraCollisionShapes = g_examinableObjectExtraCollisionShapes;
    self->extraCollisionShapeCount = 1;
    self->airborne = 0;
    self->onEntity = 0;
    self->groundEntity = 0;
    self->touchedEntity = 0;
    floorHeight = GetEntityFloorHeight(self);
    self->position.components.y.parts.units = floorHeight;
    ENTITY_START_STATE(self, 1);
}

/* 0x800EF728 */
CollisionShape g_examinableObjectCollisionShape = { -16, 16, -16, 0, -16, 16 };

/* 0x800EF734 */
CollisionCylinder g_examinableObjectExtraCollisionShapes[1] = { { 0, 0, 0, 16, -64, 64 } };
