#include "angles.h"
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
#include "item_pickup_states.h"
#include "item_pickup_work.h"
#include "player.h"
#include "random.h"
#include "scalar_types.h"
#include "state_tables.h"
#include "struct_copies.h"

/* 0x800ED5E4 */
void ItemPickup_FallAndBounce(Model *self)
{
    int result;
    uint32_t collision;
    uint8_t *contact = self->data.bytes;
    MoveEntityLocal((struct EntityBody *)self, 0, self->velocity.y, self->velocity.z);
    self->velocity.y += 64;
    self->rotation.pitch += ANGLE_45;
    if ((*contact & 2) != 0) {
        if (self->phase == 0) {
            self->velocity.y = -(self->velocity.y >> 1);
            self->rotation.pitch = 0;
            ENTITY_START_PHASE(self, 1);
        } else {
            self->step = 1;
            ENTITY_RESET_PHASE(self);
        }
    }
    *contact = 0;
    result = TestEntityMapCollision(self);
    if (result < 0) {
        collision = MoveEntityWithMapCollision((struct EntityBody *)self);
        if ((collision & COLLISION_WALL) != 0) {
            *contact = 1;
        }
        result = ReflectAnglesOnCollision(&self->rotation, collision);
        if (result != 0) {
            *contact |= 2;
        }
    }
}

/* 0x800ED4D4 */
void ItemPickup_WaitForPickup(Model *self)
{
    EntityPosition spot;

    g_itemPickupSteps[self->step](self);
    if (g_playerCarryFlags == 0 && (g_player.airborne | g_player.wasAirborne) == 0) {
        spot = self->position.coordinates;
        spot.y.parts.units +=
            g_itemPickupRanges[(self->variant * ITEM_PICKUP_RANGE_STRIDE) | ITEM_PICKUP_HEIGHT_OFFSET];
        if ((unsigned)GetDistance3D(&spot, &g_player.position.coordinates) <
            (unsigned)(int)g_itemPickupRanges[self->variant * ITEM_PICKUP_RANGE_STRIDE]) {
            SetGameFlag(*(uint16_t *)&self->spawn.values.spawnValue);
            BeginDialogueWithEntity((EntityBody *)self, 0x20000, 0, (signed char)self->spawn.settings.spawnSetting4);
            RemoveModel(self);
        }
    }
}

/* 0x800ED6D0 */
void ItemPickup_BobAndSpin(Model *self)
{
    signed char framesLeft;
    short pitch;
    short baseHeight;
    BobbingPickupData *data = BOBBING_PICKUP_DATA(self);
    switch (self->phase) {
        case 0:
            self->rotation.pitch &= ANGLE_MASK;
            data->bobPhase = 32;
            baseHeight = self->position.components.y.parts.units;
            data->frames = 8;
            data->baseHeight = baseHeight;
            ENTITY_START_PHASE(self, 1);
        case 1:
            data->baseHeight--;
            framesLeft = --data->frames;
            if (framesLeft == 0) {
                ENTITY_START_PHASE(self, 2);
            }
            break;
    }
    self->position.components.y.parts.units = ((short)g_sinTable64[data->bobPhase] >> 8) + data->baseHeight;
    data->bobPhase = data->bobPhase + 1U & 0x3f;
    if (*(signed char *)&self->spawn.settings.spawnSetting3 < 0) {
        return;
    }
    if (*(signed char *)&self->spawn.settings.spawnSetting3 > 1) {
        return;
    }
    if (self->rotation.pitch != 0) {
        pitch = self->rotation.pitch + ANGLE_45;
        self->rotation.pitch = pitch;
        if (pitch > ANGLE_MASK) {
            self->rotation.pitch = 0;
            return;
        }
    } else {
        self->rotation.heading += 128;
    }
}

/* 0x800F3F78 in DAT/ST2BT.BIN, 0x800FE92C in DAT/ST3BT.BIN */
void (*g_itemPickupSteps[2])(Model *self) = { ItemPickup_FallAndBounce, ItemPickup_BobAndSpin };

/* 0x800ED384 */
void ItemPickup_Init(Model *self)
{
    if (!AttachEntityModelVariant(self, &self->variant)) {
        RemoveModel(self);
        return;
    }
    self->engineFlags |= ENGINE_KEEP_ON_AREA_CHANGE;
    self->rotation.roll = 0;
    self->rotation.pitch = 0;
    self->velocity.y = -768;
    self->velocity.z = -64;
    self->pitchSpeed = ANGLE_45;
    *(int16_t *)&self->pitchAcceleration = -16;
    self->airborne = 1;
    self->onEntity = 0;
    self->collisionShape = &g_scatteredPieceCollisionShape;
    self->extraCollisionShapes = 0;
    self->extraCollisionShapeCount = 0;
    ZeroWordRange(&self->data, &self->data.words[3]);
    ENTITY_START_STATE(self, 1);
    switch (*(signed char *)&self->spawn.settings.spawnSetting3) {
        case 0:
            self->rotation.heading = ((int16_t)NEXT_RANDOM2() & 0x1f) << 7;
            break;
        case 1:
            self->rotation.heading = ((int16_t)NEXT_RANDOM2() & 0x1f) << 7;
            self->step = 1;
            break;
        case 2:
            self->rotation.roll = ANGLE_90;
            self->step = 1;
            break;
    }
}

/* 0x800ED2D4 */
void UpdateItemPickup(Model *self)
{
    self->previousPosition = self->position.coordinates;
    SAVE_PREVIOUS_FACING(self);
    self->wasAirborne = self->airborne;
    self->wasOnEntity = self->onEntity;
    g_itemPickupStates[self->state](self);
    if (self->flags & ENTITY_ACTIVE)
        AddShadow((struct EntityBody *)self, 32, 256, 0);
}

/* 0x800F3F70 in DAT/ST2BT.BIN, 0x800FE924 in DAT/ST3BT.BIN */
void (*g_itemPickupStates[2])(Model *self) = { ItemPickup_Init, ItemPickup_WaitForPickup };
